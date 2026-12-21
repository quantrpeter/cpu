// -----------------------------------------------------------------------------
// soc.v -- MySoft RV32IMA SoC top (own design)
//
//   CPU  + 32 MiB byte-addressable RAM + CLINT + SiFive-style PLIC +
//   16550 UART, memory-mapped exactly like QEMU `virt` so the standard
//   Linux drivers and device tree work unchanged:
//
//     0x0200_0000  CLINT   (64 KiB)
//     0x0C00_0000  PLIC    (4 MiB window, regs up to 0x200FFF)
//     0x1000_0000  UART    (16550, 8 registers)
//     0x4000_0000  SIMCTL  (sim-control: write 0x55555555 -> sim_finish)
//     0x8000_0000  RAM     (32 MiB)
//
// Extra simulation aids (not part of the "real" SoC contract):
//   * dbg_we/dbg_addr/dbg_wdata/dbg_rdata: word-granular RAM preload port
//     for the testbench (used to load kernel + initramfs + DTB).
//   * sim_finish: sticky flag set by a SIMCTL magic write; the init's
//     `exit` shell command pokes it to end the simulation cleanly.
//   * rx_stb_in/rx_byte_in + tx_stb_out/tx_byte_out: UART console I/O.
// -----------------------------------------------------------------------------
`include "params.vh"

module soc (
    input  wire        clk,
    input  wire        rst_n,

    // Boot register init (a0=hartid, a1=DTB address)
    input  wire [31:0] boot_a0,
    input  wire [31:0] boot_a1,

    // Debug/preload port (word granularity, RAM only)
    input  wire        dbg_we,
    input  wire [31:0] dbg_addr,
    input  wire [31:0] dbg_wdata,
    output wire [31:0] dbg_rdata,

    // Simulation control
    output wire        sim_finish,

    // UART console
    input  wire        rx_stb_in,
    input  wire [7:0]  rx_byte_in,
    output wire        rx_full,
    output wire        tx_stb_out,
    output wire [7:0]  tx_byte_out
);

    // ------------------------------------------------------------------
    // CPU <-> bus
    // ------------------------------------------------------------------
    wire        mem_req, mem_we;
    wire [31:0] mem_addr, mem_wdata;
    wire [3:0]  mem_wstrb, mem_be;
    wire        mem_rvalid;
    wire [31:0] mem_rdata;

    wire        msip, mtip, meip;
    wire [63:0] mtime;

    wire        uart_irq;

    // ------------------------------------------------------------------
    // Address decode
    // ------------------------------------------------------------------
    wire is_ram   = (mem_addr[31:25] == 7'h40);              // 0x80000000-0x81FFFFFF
    wire is_clint = (mem_addr[31:16] == 16'h0200);           // 0x02000000-0x0200FFFF
    wire is_plic  = (mem_addr[31:22] == 10'h030);            // 0x0C000000-0x0C3FFFFF
    wire is_uart  = (mem_addr[31:16] == 16'h1000);           // 0x10000000-0x1000FFFF
    wire is_simctl= (mem_addr[31:16] == 16'h4000);           // 0x40000000-0x4000FFFF

    // ------------------------------------------------------------------
    // RAM (byte-addressable via write strobes)
    // ------------------------------------------------------------------
    localparam integer RAM_WORDS = `RAM_SIZE_BYTES / 4;      // 8 Mi words
    reg [31:0] ram [0:RAM_WORDS-1];

    always @(posedge clk) begin
        if (mem_req && mem_we && is_ram) begin
            if (mem_wstrb[0]) ram[mem_addr[24:2]][7:0]   <= mem_wdata[7:0];
            if (mem_wstrb[1]) ram[mem_addr[24:2]][15:8] <= mem_wdata[15:8];
            if (mem_wstrb[2]) ram[mem_addr[24:2]][23:16] <= mem_wdata[23:16];
            if (mem_wstrb[3]) ram[mem_addr[24:2]][31:24] <= mem_wdata[31:24];
        end
        // testbench preload (word writes)
        if (dbg_we && (dbg_addr[31:25] == 7'h40))
            ram[dbg_addr[24:2]] <= dbg_wdata;
    end

    assign dbg_rdata = ram[dbg_addr[24:2]];

    // ------------------------------------------------------------------
    // SIMCTL register
    // ------------------------------------------------------------------
    reg sim_finish_reg;
    always @(posedge clk) begin
        if (!rst_n)
            sim_finish_reg <= 1'b0;
        else if (mem_req && mem_we && is_simctl && (mem_wdata == 32'h5555_5555))
            sim_finish_reg <= 1'b1;
    end
    assign sim_finish = sim_finish_reg;

    // ------------------------------------------------------------------
    // Peripherals
    // ------------------------------------------------------------------
    wire [31:0] clint_rdata, plic_rdata, uart_rdata;

    clint u_clint (
        .clk(clk), .rst_n(rst_n),
        .mem_rvalid(), .mem_addr(mem_addr), .mem_req(mem_req),
        .mem_we(mem_we), .mem_wstrb(mem_wstrb), .mem_wdata(mem_wdata),
        .mem_rdata(clint_rdata),
        .msip(msip), .mtip(mtip), .mtime(mtime)
    );

    wire [31:0] plic_sources = {21'd0, uart_irq, 10'd0};   // source 10 = UART

    plic #(.N_SOURCES(`N_SOURCES)) u_plic (
        .clk(clk), .rst_n(rst_n),
        .mem_rvalid(), .mem_addr(mem_addr), .mem_req(mem_req),
        .mem_we(mem_we), .mem_wstrb(mem_wstrb), .mem_wdata(mem_wdata),
        .mem_rdata(plic_rdata),
        .irq_sources(plic_sources),
        .meip(meip)
    );

    uart16550 u_uart (
        .clk(clk), .rst_n(rst_n),
        .mem_rvalid(), .mem_addr(mem_addr), .mem_req(mem_req),
        .mem_we(mem_we), .mem_wstrb(mem_wstrb), .mem_wdata(mem_wdata),
        .mem_be(mem_be),
        .mem_rdata(uart_rdata),
        .rx_stb_in(rx_stb_in), .rx_byte_in(rx_byte_in), .rx_full(rx_full),
        .tx_stb_out(tx_stb_out), .tx_byte_out(tx_byte_out),
        .irq(uart_irq)
    );

    // ------------------------------------------------------------------
    // Read mux (unmapped -> 0; each peripheral gates its own rdata)
    // ------------------------------------------------------------------
    reg [31:0] rdata_mux;
    always @(*) begin
        if (is_ram)      rdata_mux = ram[mem_addr[24:2]];
        else if (is_clint) rdata_mux = clint_rdata;
        else if (is_plic)  rdata_mux = plic_rdata;
        else if (is_uart)  rdata_mux = uart_rdata;
        else               rdata_mux = 32'd0;
    end
    assign mem_rdata  = rdata_mux;
    assign mem_rvalid = mem_req && !mem_we;

    // ------------------------------------------------------------------
    // CPU
    // ------------------------------------------------------------------
    cpu u_cpu (
        .clk(clk), .rst_n(rst_n),
        .mem_req(mem_req), .mem_addr(mem_addr), .mem_we(mem_we),
        .mem_wstrb(mem_wstrb), .mem_wdata(mem_wdata), .mem_be(mem_be),
        .mem_rvalid(mem_rvalid), .mem_rdata(mem_rdata),
        .msip(msip), .mtip(mtip), .meip(meip), .mtime(mtime),
        .boot_a0(boot_a0), .boot_a1(boot_a1),
        .debug_finish()                    // unused; sim ends via SIMCTL
    );

endmodule
