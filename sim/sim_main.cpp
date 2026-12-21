// -----------------------------------------------------------------------------
// sim_main.cpp -- Verilator testbench for the MySoft RV32IMA SoC
//
// Usage:
//   Vsoc --kernel <Image.bin> [--dtb <file.dtb> [--dtb-addr 0xADDR]]
//        [--max-cycles N]
//
//   * Images are loaded word-by-word through the SoC debug port while the
//     CPU is held in reset.
//   * stdin (non-blocking) is fed to the UART RX with backpressure; UART TX
//     goes to stdout.
//   * Simulation ends when the guest writes 0x55555555 to SIMCTL
//     (0x40000000) -- the init's `exit` command does this -- or when the
//     cycle watchdog fires.
// -----------------------------------------------------------------------------
#include "Vsoc.h"
#include "verilated.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <poll.h>
#include <fcntl.h>
#include <unistd.h>

static Vsoc *top;
static vluint64_t sim_cycles = 0;

static void tick(void)
{
    top->clk = 1; top->eval();
    top->clk = 0; top->eval();
    sim_cycles++;
}

static void load_image(const char *path, uint32_t addr)
{
    FILE *f = fopen(path, "rb");
    if (!f) { fprintf(stderr, "[sim] cannot open %s\n", path); exit(2); }
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *buf = (unsigned char *)malloc(sz ? sz : 1);
    if (fread(buf, 1, sz, f) != (size_t)sz) {
        fprintf(stderr, "[sim] short read on %s\n", path); exit(2);
    }
    fclose(f);

    for (long off = 0; off < sz; off += 4) {
        uint32_t w = 0;
        for (int b = 0; b < 4 && off + b < sz; b++)
            w |= (uint32_t)buf[off + b] << (8 * b);
        top->dbg_addr  = addr + (uint32_t)off;
        top->dbg_wdata = w;
        top->dbg_we    = 1;
        tick();
        top->dbg_we = 0;
    }
    free(buf);
    fprintf(stderr, "[sim] loaded %s: %ld bytes @ 0x%08x\n", path, sz, addr);
}

int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    top = new Vsoc;

    const char *kernel = nullptr;
    const char *dtb    = nullptr;
    uint32_t dtb_addr  = 0x81F00000;
    uint64_t max_cycles = 4000000000ULL;

    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--kernel") && i + 1 < argc)      kernel   = argv[++i];
        else if (!strcmp(argv[i], "--dtb") && i + 1 < argc)    dtb      = argv[++i];
        else if (!strcmp(argv[i], "--dtb-addr") && i + 1 < argc)
            dtb_addr = (uint32_t)strtoul(argv[++i], nullptr, 0);
        else if (!strcmp(argv[i], "--max-cycles") && i + 1 < argc)
            max_cycles = strtoull(argv[++i], nullptr, 0);
        else {
            fprintf(stderr, "unknown arg: %s\n", argv[i]);
            return 2;
        }
    }

    // Initial state; hold the CPU in reset.
    top->clk = 0;
    top->rst_n = 0;
    top->boot_a0 = 0;                 // hartid
    top->boot_a1 = dtb_addr;          // DTB pointer
    top->rx_stb_in = 0;
    top->rx_byte_in = 0;
    top->dbg_we = 0;
    top->dbg_addr = 0;
    top->dbg_wdata = 0;
    top->eval();

    for (int i = 0; i < 4; i++) tick();          // reset cycles

    if (kernel) load_image(kernel, 0x80000000);
    if (dtb)    load_image(dtb, dtb_addr);

    top->rst_n = 1;
    top->eval();

    // Non-blocking stdin -> UART RX ring
    fcntl(0, F_SETFL, fcntl(0, F_GETFL) | O_NONBLOCK);
    static unsigned char rxq[4096];
    int rxhead = 0, rxtail = 0;

    while (!top->sim_finish && sim_cycles < max_cycles) {
        // Refill the ring from stdin if possible.
        for (;;) {
            int used = (rxhead - rxtail + 4096) & 4095;
            if (used >= 4096) break;
            struct pollfd p = { 0, POLLIN, 0 };
            if (poll(&p, 1, 0) <= 0) break;
            ssize_t n = read(0, rxq + rxhead, 4096 - rxhead);
            if (n <= 0) {
                if (n < 0) break;                 // EAGAIN etc.
                break;
            }
            rxhead = (rxhead + (int)n) & 4095;
        }

        // Feed one byte per cycle into the UART (backpressure via rx_full).
        if (!top->rx_full && rxhead != rxtail) {
            top->rx_stb_in  = 1;
            top->rx_byte_in = rxq[rxtail];
            rxtail = (rxtail + 1) & 4095;
        } else {
            top->rx_stb_in = 0;
        }

        // Drain UART TX to stdout.
        if (top->tx_stb_out) {
            putchar(top->tx_byte_out);
            fflush(stdout);
        }

        tick();
    }

    if (top->sim_finish) {
        fprintf(stderr, "[sim] guest requested finish after %llu cycles\n",
                (unsigned long long)sim_cycles);
        fflush(stdout);
        return 0;
    }
    fprintf(stderr, "[sim] WATCHDOG: %llu cycles exceeded without finish\n",
            (unsigned long long)sim_cycles);
    fflush(stdout);
    return 3;
}