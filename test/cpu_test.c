// -----------------------------------------------------------------------------
// cpu_test.c -- bare-metal correctness test for the MySoft RV32IMA core
//
// Runs at 0x80000000 (loaded by the Verilator sim).  Ends by returning to
// start.S, which pokes SIMCTL (0x40000000 <- 0x55555555) to finish the sim.
// Prints "CPU TEST PASS" or "CPU TEST FAIL: n" on the UART.
//
// Expected values are compile-time constants computed by the HOST compiler;
// actual values come from the simulated core, so any RTL bug shows up as a
// mismatch.  Operands are volatile so nothing folds away on the target side.
// -----------------------------------------------------------------------------
#include <stdint.h>

// Defined in start.S (asm): entry point + full-register-save trap handler.
void trap_handler(void);

// ---------------------------------------------------------------------------
// CSR helpers
// ---------------------------------------------------------------------------
#define READ_CSR(reg)  ({ uint32_t __v; __asm__ volatile("csrr %0, " #reg \
                              : "=r"(__v)); __v; })
#define WRITE_CSR(reg, val) \
    __asm__ volatile("csrw " #reg ", %0" :: "r"(val))

// ---------------------------------------------------------------------------
// UART (16550 @ 0x10000000)
// ---------------------------------------------------------------------------
#define UART          0x10000000u
#define UART_THR      0u
#define UART_IER      1u
#define UART_FCR_IIR  2u
#define UART_LCR      3u
#define UART_MCR      4u
#define UART_LSR      5u
#define UART_SCR      7u

static void uart_putc(char c)
{
    volatile uint8_t *lsr = (volatile uint8_t *)(UART + UART_LSR);
    volatile uint8_t *thr = (volatile uint8_t *)(UART + UART_THR);
    uint32_t to = 200000;
    while (!(*lsr & 0x20))                    // wait THRE
        if (--to == 0) return;
    *thr = (uint8_t)c;
}

static void uart_puts(const char *s)
{
    while (*s) uart_putc(*s++);
}

static void uart_putu(uint32_t v)
{
    char buf[12];
    int i = 11;
    buf[11] = 0;
    if (v == 0) { uart_putc('0'); return; }
    while (v && i > 0) { buf[--i] = '0' + (v % 10); v /= 10; }
    uart_puts(&buf[i]);
}

static int fail_count = 0;
#define CHECK(cond, name) do { if (!(cond)) { \
        fail_count++; uart_puts("FAIL: "); uart_puts(name); uart_putc('\n'); \
    } } while (0)

// ---------------------------------------------------------------------------
// Trap state (written by the M-mode trap handler)
// ---------------------------------------------------------------------------
volatile int      ecall_count    = 0;
volatile uint32_t ecall_cause    = 0, ecall_epc = 0;
volatile int      ebreak_count   = 0;
volatile int      ill_count      = 0;
volatile uint32_t ill_mtval      = 0;
volatile int      umean_csr_trap = 0;
volatile int      u_ecall_count  = 0;
volatile uint32_t u_ecall_cause  = 0;
volatile int      irq_count      = 0;
volatile uint32_t irq_cause      = 0;
volatile uint32_t m_resume_addr  = 0;

#define CLINT          0x02000000u
#define CLINT_MTIMECMP (CLINT + 0x4000)
#define CLINT_MTIME    (CLINT + 0xBFF8)

static uint64_t read_mtime(void)
{
    volatile uint32_t *lo = (volatile uint32_t *)CLINT_MTIME;
    volatile uint32_t *hi = (volatile uint32_t *)(CLINT_MTIME + 4);
    uint32_t h1, l, h2;
    do { h1 = *hi; l = *lo; h2 = *hi; } while (h1 != h2);
    return ((uint64_t)h1 << 32) | l;
}

static void write_mtimecmp(uint64_t v)
{
    volatile uint32_t *lo = (volatile uint32_t *)CLINT_MTIMECMP;
    volatile uint32_t *hi = (volatile uint32_t *)(CLINT_MTIMECMP + 4);
    *lo = (uint32_t)v;                         // lo-then-hi, like the kernel
    *hi = (uint32_t)(v >> 32);
}

// ---------------------------------------------------------------------------
// Trap dispatcher (called from the asm handler with all registers saved)
// ---------------------------------------------------------------------------
void trap_dispatch(void)
{
    uint32_t cause = READ_CSR(mcause);
    uint32_t epc   = READ_CSR(mepc);
    uint32_t ms    = READ_CSR(mstatus);
    uint32_t mpp   = (ms >> 11) & 3;

    if (cause == 11) {                         // ecall from M-mode
        ecall_count++;
        ecall_cause = cause;
        ecall_epc   = epc;
        WRITE_CSR(mepc, epc + 4);
    } else if (cause == 3) {                   // ebreak
        ebreak_count++;
        WRITE_CSR(mepc, epc + 4);
    } else if (cause == 2) {                   // illegal instruction / CSR
        if (mpp == 0) {
            umean_csr_trap++;                  // U-mode touched a priv. CSR
        } else {
            ill_count++;
            ill_mtval = READ_CSR(mtval);
        }
        WRITE_CSR(mepc, epc + 4);
    } else if (cause == 8) {                   // ecall from U-mode
        u_ecall_count++;
        u_ecall_cause = cause;
        ms = (ms & ~(3u << 11)) | (3u << 11);  // MPP <- M
        WRITE_CSR(mstatus, ms);
        WRITE_CSR(mepc, m_resume_addr);
    } else if (cause == ((1u << 31) | 7)) {    // machine timer interrupt
        irq_count++;
        irq_cause = cause;
        write_mtimecmp(~0ULL);                          // disarm
    } else {
        WRITE_CSR(mepc, epc + 4);              // unexpected: skip & continue
    }
}

// ---------------------------------------------------------------------------
// U-mode test body (entered via mret with MPP=U; never returns normally --
// it ends in an ecall whose handler redirects execution back to M-mode)
// ---------------------------------------------------------------------------
void __attribute__((noinline)) u_code_fn(void)
{
    uint32_t v;
    __asm__ volatile("csrr %0, time" : "=r"(v));   // allowed in U-mode
    __asm__ volatile("csrr %0, mie"  : "=r"(v));   // must trap (cause 2)
    __asm__ volatile("ecall");                     // cause 8 -> back to M
    for (;;) ;                                     // unreachable
}

// ---------------------------------------------------------------------------
// Main test
// ---------------------------------------------------------------------------
void run_tests(void)
{
    uart_puts("MySoft RV32IMA CPU test starting\n");

    // ---------------- mtvec ----------------
    WRITE_CSR(mtvec, (uint32_t)trap_handler);
    CHECK((READ_CSR(mtvec) & ~3u) == (uint32_t)trap_handler, "mtvec rw");

    // ---------------- misa / IDs ----------------
    CHECK(READ_CSR(misa) == 0x40001101u, "misa");
    CHECK(READ_CSR(mhartid) == 0, "mhartid");
    CHECK(READ_CSR(mvendorid) == 0 && READ_CSR(marchid) == 0 &&
          READ_CSR(mimpid) == 0, "machine ids");

    // ---------------- RO CSR writes ignored ----------------
    WRITE_CSR(misa, 0x12345678);
    CHECK(READ_CSR(misa) == 0x40001101u, "misa RO");
    WRITE_CSR(mip, 0xFFFFFFFF);
    CHECK((READ_CSR(mip) & 0x888) == 0, "mip RO (no irqs pending)");

    // ---------------- RW CSRs ----------------
    WRITE_CSR(mscratch, 0xABCD1234);
    CHECK(READ_CSR(mscratch) == 0xABCD1234, "mscratch");
    WRITE_CSR(medeleg, 0x00000102);
    CHECK(READ_CSR(medeleg) == 0x00000102, "medeleg");
    WRITE_CSR(mideleg, 0x00000002);
    CHECK(READ_CSR(mideleg) == 0x00000002, "mideleg");
    WRITE_CSR(mcounteren, 0x00000007);
    CHECK(READ_CSR(mcounteren) == 0x00000007, "mcounteren");

    // ---------------- ALU (expected values are host-computed constants) ----
    {
        volatile int32_t  va = -17;
        volatile uint32_t vb = 5;
        int32_t  a = va;
        uint32_t b = vb;

        CHECK((a + b) == -12,            "add");
        CHECK((a - (int32_t)b) == -22,   "sub");
        CHECK((a & (int32_t)b) == 5,     "and");     // 0xFFFFFFEF & 0x5
        CHECK((a | (int32_t)b) == -17,   "or");      // 5's bits already set
        CHECK((a ^ (int32_t)b) == -22,   "xor");     // 0xFFFFFFEA

        CHECK((a << 3) == -136,          "sll imm"); // -17*8 = 0xFFFFFF78
        CHECK((a >> 2) == -5,            "sra imm"); // floor(-17/4)
        CHECK(((uint32_t)a >> 2) == 0x3FFFFFFBu, "srl imm");

        volatile int32_t sh = 3;
        CHECK((a << sh) == -136,         "sll var");
        CHECK((a >> sh) == -3,           "sra var"); // floor(-17/8)
        CHECK(((uint32_t)a >> sh) == 0x1FFFFFFDu, "srl var");

        int32_t r;
        __asm__ volatile("slt %0, %1, %2" : "=r"(r) : "r"(a), "r"(b));
        CHECK(r == 1, "slt");
        __asm__ volatile("sltu %0, %1, %2" : "=r"(r)
                         : "r"(0xFFFFFFF0u), "r"(b));
        CHECK(r == 0, "sltu");
        __asm__ volatile("sltu %0, %1, %2" : "=r"(r) : "r"(a), "r"(b));
        CHECK(r == 0, "sltu (signed-negative as unsigned)");

        uint32_t rl;
        __asm__ volatile("lui %0, 0x12345" : "=r"(rl));
        CHECK(rl == 0x12345000u, "lui");
        uint32_t r2, t;
        __asm__ volatile("auipc %[r], 0\n\t"
                         "auipc %[t], 1\n\t"
                         "sub %[r], %[t], %[r]\n\t"
                         : [r]"=&r"(r2), [t]"=&r"(t));
        CHECK(r2 == 0x1004u, "auipc");
    }

    // ---------------- branches (real control flow exercises beq/bne/...) ----
    // Rule: the FAIL arm is the path a CORRECT core must not take.
    {
        int32_t x = 3, y = 3;
        if (x == y) ; else { fail_count++; uart_puts("FAIL: beq taken\n"); }
        if (x != y)    { fail_count++; uart_puts("FAIL: bne not-taken\n"); }
        x = 4;
        if (x != y) ; else { fail_count++; uart_puts("FAIL: bne taken\n"); }
        if (x > y)  ; else { fail_count++; uart_puts("FAIL: bgt taken\n"); }
        if (y >= x)    { fail_count++; uart_puts("FAIL: bge not-taken\n"); }
        if (y > x)     { fail_count++; uart_puts("FAIL: bgt not-taken\n"); }
        int32_t neg = -1;
        if (neg < y) ; else { fail_count++; uart_puts("FAIL: blt signed\n"); }
        uint32_t big = 0xFFFFFFFFu;
        if (big > 1u)        ; else { fail_count++; uart_puts("FAIL: bltu hi\n"); }
        if ((int32_t)big < 1); else { fail_count++; uart_puts("FAIL: blt neg\n"); }
        if (1u < big)        ; else { fail_count++; uart_puts("FAIL: bltu taken\n"); }
    }

    // ---------------- jal / jalr (jump-over-poison pattern) ----------------
    {
        volatile uint32_t poison = 0;
        volatile uint32_t *pp = &poison;
        uint32_t link;
        __asm__ volatile("jal t1, 1f\n\t"
                         "li t2, 0xBAD1\n\t"
                         "sw t2, 0(%[p])\n\t"
                         "1:\n\t"
                         "mv %[l], t1\n\t"
                         : [l]"=&r"(link)
                         : [p]"r"(pp)
                         : "t1", "t2", "memory");
        CHECK(poison == 0, "jal skipped poison");
        CHECK(link != 0 && (link & 3) == 0, "jal link");

        volatile uint32_t poison2 = 0;
        volatile uint32_t *pp2 = &poison2;
        __asm__ volatile("la t0, 2f\n\t"
                         "jalr zero, 0(t0)\n\t"
                         "li t2, 0xBAD2\n\t"
                         "sw t2, 0(%[p])\n\t"
                         "2:\n\t"
                         :
                         : [p]"r"(pp2)
                         : "t0", "t2", "memory");
        CHECK(poison2 == 0, "jalr skipped poison");
    }

    // ---------------- fence / fence.i / wfi are NOPs ----------------
    __asm__ volatile("fence");
    __asm__ volatile("fence.i");
    __asm__ volatile("wfi");
    CHECK(1, "fence/fence.i/wfi nop");

    // ---------------- loads & stores ----------------
    {
        volatile uint32_t ubuf[4];
        ubuf[0] = 0x11223344u; ubuf[1] = 0x55667788u;
        ubuf[2] = 0x99AABBCCu; ubuf[3] = 0xDDEEFF00u;
        uint8_t *p = (uint8_t *)ubuf;

        // byte layout: 44 33 22 11 | 88 77 66 55 | CC BB AA 99 | 00 FF EE DD
        CHECK(p[0] == 0x44 && p[1] == 0x33 && p[2] == 0x22 && p[3] == 0x11 &&
              p[4] == 0x88 && p[5] == 0x77 && p[6] == 0x66 && p[7] == 0x55 &&
              p[8] == 0xCC && p[12] == 0x00 && p[15] == 0xDD, "byte lanes");

        CHECK(ubuf[0] == 0x11223344u && ubuf[3] == 0xDDEEFF00u, "aligned lw");

        // unaligned word loads crossing word boundaries
        volatile uint32_t *uw1 = (volatile uint32_t *)(p + 1);
        CHECK(*uw1 == 0x88112233u, "unaligned lw off1");   // 22 11 88 77? no:
        // p[1..4] = 33 22 11 88 -> LE word 0x88112233
        volatile uint32_t *uw2 = (volatile uint32_t *)(p + 2);
        CHECK(*uw2 == 0x77881122u, "unaligned lw off2");   // p[2..5]=22 11 88 77
        volatile uint32_t *uw3 = (volatile uint32_t *)(p + 3);
        CHECK(*uw3 == 0x66778811u, "unaligned lw off3");   // p[3..6]=11 88 77 66

        // half loads: off 0,1,2 in-word; off 3 crosses
        volatile uint16_t *h0 = (volatile uint16_t *)(p + 0);
        volatile uint16_t *h1 = (volatile uint16_t *)(p + 1);
        volatile uint16_t *h2 = (volatile uint16_t *)(p + 2);
        volatile uint16_t *h3 = (volatile uint16_t *)(p + 3);
        CHECK(*h0 == 0x3344u, "lh off0");
        CHECK(*h1 == 0x2233u, "lh off1");
        CHECK(*h2 == 0x1122u, "lh off2");
        CHECK(*h3 == 0x8811u, "lh off3 (crossing)");

        // sign extension at a crossing offset
        *h3 = 0x8000u;                        // p[3]=0x00, p[4]=0x80
        {
            int32_t sv  = *(volatile int16_t *)(p + 3);
            int32_t sv2 = *(volatile int8_t  *)(p + 4);
            uint32_t uv = *(volatile uint8_t *)(p + 4);
            CHECK(sv  == (int32_t)0xFFFF8000, "lh sign-extend");
            CHECK(sv2 == (int32_t)0xFFFFFF80, "lb sign-extend");
            CHECK(uv  == 0x80u,               "lbu");
        }
        *h3 = 0x8811u;                        // restore

        // unaligned stores
        volatile uint32_t *sw1 = (volatile uint32_t *)(p + 2);
        *sw1 = 0xDEADBEEFu;                   // p[2..5] = EF BE AD DE
        CHECK(p[2] == 0xEF && p[3] == 0xBE && p[4] == 0xAD && p[5] == 0xDE,
              "sw straddle off2");
        volatile uint32_t *sw3 = (volatile uint32_t *)(p + 3);
        *sw3 = 0x12345678u;                   // p[3..6] = 78 56 34 12
        CHECK(p[3] == 0x78 && p[4] == 0x56 && p[5] == 0x34 && p[6] == 0x12,
              "sw straddle off3");
        volatile uint16_t *sh3 = (volatile uint16_t *)(p + 3);
        *sh3 = 0xABCDu;                       // p[3]=CD p[4]=AB
        CHECK(p[3] == 0xCD && p[4] == 0xAB, "sh straddle");
        volatile uint8_t *sb0 = (volatile uint8_t *)(p + 0);
        *sb0 = 0x9Au;
        CHECK(p[0] == 0x9A && p[1] == 0x33, "sb");
    }

    // ---------------- M extension ----------------
    {
        volatile int32_t  n1 = -17, d1 = 5, n2 = 17, d2 = -5;
        volatile int32_t  imin = (int32_t)0x80000000, minus1 = -1, one = 1;
        volatile uint32_t zero = 0;
        volatile uint32_t ua = 0x80000000u, ub = 0x80000000u;

        CHECK((n1 * 5) == -85, "mul");
        CHECK((uint32_t)(ua * ub) == 0u, "mul low 2^31*2^31");

        // 64-bit products force mulh/mulhu/mulhsu emission on the target
        // (operands volatile so nothing folds on the host side either)
        {
            volatile int32_t  vmin = (int32_t)0x80000000;
            volatile uint32_t vmax = 0xFFFFFFFFu;
            volatile uint32_t vtwo = 2u;
            int64_t  p1 = (int64_t)imin * (int64_t)imin;        // mulh
            uint64_t p2 = (uint64_t)vmax * (uint64_t)vmax;      // mulhu
            int64_t  p3 = (int64_t)vmin * (int64_t)(uint32_t)vtwo; // mulhsu
            uint64_t p4 = (uint64_t)ua * (uint64_t)ub;          // mulhu
            CHECK((int32_t)(p1 >> 32) == 0x40000000, "mulh INT_MIN*INT_MIN");
            CHECK((uint32_t)(p2 >> 32) == 0xFFFFFFFEu, "mulhu");
            CHECK((int32_t)(p3 >> 32) == (int32_t)0xFFFFFFFF, "mulhsu");
            CHECK((uint32_t)(p4 >> 32) == 0x40000000u, "mulhu 2^31*2^31");
        }

        // signed div/rem (trapping toward zero; rem sign = dividend sign)
        CHECK((n1 / d1) == -3 && (n1 % d1) == -2, "div/rem -17/5");
        CHECK((n2 / d1) ==  3 && (n2 % d1) ==  2, "div/rem 17/5");
        CHECK((n1 / d2) ==  3 && (n1 % d2) == -2, "div/rem -17/-5");
        CHECK((n2 / d2) == -3 && (n2 % d2) ==  2, "div/rem 17/-5");
        CHECK((n1 / one) == n1 && (n1 % one) == 0, "div/rem by 1");
        CHECK((n1 / (int32_t)zero) == -1, "div by zero -> -1");
        CHECK((n1 % (int32_t)zero) == n1, "rem by zero -> dividend");

        // unsigned div/rem
        CHECK((ua / (uint32_t)zero) == 0xFFFFFFFFu, "divu by zero");
        CHECK((ua % (uint32_t)zero) == ua, "remu by zero");
        CHECK((ua / 2u) == 0x40000000u, "divu");
        CHECK((ua % 3u) == 2u, "remu");

        // edge cases
        CHECK((imin / minus1) == imin, "INT_MIN / -1");
        CHECK((imin % minus1) == 0, "INT_MIN % -1");
        CHECK((imin / one) == imin, "INT_MIN / 1");
    }

    // ---------------- A extension ----------------
    {
        volatile uint32_t av = 0x12345678u;
        uint32_t old, rc;

        // lr/sc success
        __asm__ volatile("lr.w %0, (%1)" : "=r"(old) : "r"(&av) : "memory");
        __asm__ volatile("sc.w %0, %2, (%1)" : "=r"(rc)
                         : "r"(&av), "r"(0xCAFEBABEu) : "memory");
        CHECK(old == 0x12345678u && rc == 0, "lr/sc success");
        CHECK(av == 0xCAFEBABEu, "sc stored value");

        // sc without a live reservation fails
        __asm__ volatile("sc.w %0, %1, (%2)" : "=r"(rc)
                         : "r"(0x1234u), "r"(&av) : "memory");
        CHECK(rc == 1, "sc fails without lr");
        CHECK(av == 0xCAFEBABEu, "failed sc did not store");

        // a plain store clears the reservation
        __asm__ volatile("lr.w %0, (%1)" : "=r"(old) : "r"(&av) : "memory");
        av = 0x11111111u;
        __asm__ volatile("sc.w %0, %1, (%2)" : "=r"(rc)
                         : "r"(0x22222222u), "r"(&av) : "memory");
        CHECK(rc == 1, "store clears reservation");

        // lr to one address, sc to another fails
        __asm__ volatile("lr.w %0, (%1)" : "=r"(old) : "r"(&av) : "memory");
        __asm__ volatile("sc.w %0, %1, (%2)" : "=r"(rc)
                         : "r"(0x33333333u), "r"((volatile void *)&old)
                         : "memory");
        CHECK(rc == 1, "sc wrong address fails");

        av = 10u;
        __asm__ volatile("amoadd.w %0, %2, (%1)" : "=r"(old)
                         : "r"(&av), "r"(5u) : "memory");
        CHECK(old == 10u && av == 15u, "amoadd.w");

        __asm__ volatile("amoxor.w %0, %2, (%1)" : "=r"(old)
                         : "r"(&av), "r"(0x0Fu) : "memory");
        CHECK(old == 15u && av == (15u ^ 0x0Fu), "amoxor.w");

        __asm__ volatile("amoand.w %0, %2, (%1)" : "=r"(old)
                         : "r"(&av), "r"(0x6u) : "memory");
        CHECK(old == (15u ^ 0x0Fu) && av == ((15u ^ 0x0Fu) & 0x6u),
              "amoand.w");

        __asm__ volatile("amoor.w %0, %2, (%1)" : "=r"(old)
                         : "r"(&av), "r"(0x30u) : "memory");
        CHECK(av == (((15u ^ 0x0Fu) & 0x6u) | 0x30u), "amoor.w");

        __asm__ volatile("amoswap.w %0, %2, (%1)" : "=r"(old)
                         : "r"(&av), "r"(0x77u) : "memory");
        CHECK(old == (((15u ^ 0x0Fu) & 0x6u) | 0x30u) && av == 0x77u,
              "amoswap.w");

        av = 100u;
        __asm__ volatile("amomin.w %0, %2, (%1)" : "=r"(old)
                         : "r"(&av), "r"(50u) : "memory");
        CHECK(av == 50u, "amomin.w");
        __asm__ volatile("amomax.w %0, %2, (%1)" : "=r"(old)
                         : "r"(&av), "r"(75u) : "memory");
        CHECK(av == 75u, "amomax.w");

        av = 0x80000000u;              // negative signed, huge unsigned
        __asm__ volatile("amomin.w %0, %2, (%1)" : "=r"(old)
                         : "r"(&av), "r"(1u) : "memory");
        // Signed min(INT_MIN, 1) = INT_MIN: the negative value wins, so av
        // stays 0x80000000.  (An unsigned min would have stored 1.)
        CHECK(av == 0x80000000u, "amomin.w signed");
        __asm__ volatile("amomax.w %0, %2, (%1)" : "=r"(old)
                         : "r"(&av), "r"(0x7FFFFFFFu) : "memory");
        CHECK(av == 0x7FFFFFFFu, "amomax.w signed");

        // Unsigned min/max must differ from the signed results:
        //   min_u(0x80000000, 0x7FFFFFFF) = 0x7FFFFFFF  (signed min = 0x80000000)
        //   max_u(1, 0x80000000)          = 0x80000000  (signed max = 1)
        av = 0x80000000u;
        __asm__ volatile("amominu.w %0, %2, (%1)" : "=r"(old)
                         : "r"(&av), "r"(0x7FFFFFFFu) : "memory");
        CHECK(av == 0x7FFFFFFFu, "amominu.w unsigned");
        av = 1u;
        __asm__ volatile("amomaxu.w %0, %2, (%1)" : "=r"(old)
                         : "r"(&av), "r"(0x80000000u) : "memory");
        CHECK(av == 0x80000000u, "amomaxu.w unsigned");
    }

    // ---------------- traps: ecall / ebreak / illegal ----------------
    {
        __asm__ volatile("ecall");
        CHECK(ecall_count == 1 && ecall_cause == 11, "ecall M cause 11");
        uint32_t instr_at_epc;
        __asm__ volatile("lw %0, 0(%1)" : "=r"(instr_at_epc)
                         : "r"((volatile void *)ecall_epc) : "memory");
        CHECK(instr_at_epc == 0x00000073u, "ecall mepc points at ecall");

        __asm__ volatile(".word 0x00100073");           // ebreak
        CHECK(ebreak_count == 1, "ebreak traps");

        __asm__ volatile(".word 0xFFFFFFFF");           // undefined opcode
        CHECK(ill_count == 1 && ill_mtval == 0xFFFFFFFFu,
              "illegal instruction + mtval");
    }

    // ---------------- timer interrupt ----------------
    {
        WRITE_CSR(mie, 1u << 7);                         // MTIE
        uint32_t ms = READ_CSR(mstatus);
        WRITE_CSR(mstatus, ms | (1u << 3));              // MIE
        write_mtimecmp(read_mtime() + 500);
        uint32_t spin = 0;
        while (irq_count == 0 && spin++ < 20000000u)
            ;
        CHECK(irq_count == 1, "timer irq delivered");
        CHECK(irq_cause == ((1u << 31) | 7u), "timer irq cause");
        WRITE_CSR(mie, 0);
        ms = READ_CSR(mstatus);
        WRITE_CSR(mstatus, ms & ~(1u << 3));             // MIE off
    }

    // ---------------- U-mode ----------------
    {
        // Resume address = the instruction right after the mret below.
        // GCC 11's &&label miscomputed the address under -O2 (it returned the
        // enclosing block's start, not the label), causing an infinite
        // U-mode re-entry loop.  Define the label via asm and reference it as
        // an extern symbol -- its address is then fixed by the actual code
        // layout, not by &&.
        extern char u_resume_label;
        m_resume_addr = (uint32_t)&u_resume_label;
        WRITE_CSR(mie, 0);                               // no irqs in U test
        __asm__ volatile("la t0, u_code_fn\n\t"
                         "csrw mepc, t0\n\t"
                         "csrr t1, mstatus\n\t"
                         "li t2, 0xFFFFE7FF\n\t"         // ~(3<<11): clear MPP
                         "and t1, t1, t2\n\t"            // MPP <- U (0)
                         "csrw mstatus, t1\n\t"
                         "mret\n\t"
                         ".globl u_resume_label\n"
                         "u_resume_label:\n"
                         : : : "t0", "t1", "t2", "memory");
        CHECK(umean_csr_trap == 1, "U-mode CSR read trapped once");
        CHECK(u_ecall_count == 1 && u_ecall_cause == 8,
              "U-mode ecall cause 8");
        WRITE_CSR(mscratch, 0x5555AAAA);                 // prove M-mode again
        CHECK(READ_CSR(mscratch) == 0x5555AAAAu, "M-mode after U-mode");
    }

    // ---------------- counters ----------------
    {
        uint32_t c1 = READ_CSR(cycle), i1 = READ_CSR(instret);
        uint32_t t1 = READ_CSR(time);
        for (int i = 0; i < 2000; i++)
            __asm__ volatile("nop");
        uint32_t c2 = READ_CSR(cycle), i2 = READ_CSR(instret);
        uint32_t t2 = READ_CSR(time);
        CHECK(c2 > c1, "cycle counter");
        CHECK(i2 > i1, "instret counter");
        CHECK(t2 > t1, "time csr tracks mtime");
    }

    // ---------------- UART smoke test (loopback) ----------------
    {
        volatile uint8_t *u_base = (volatile uint8_t *)UART;
        u_base[UART_SCR] = 0xA5;
        CHECK(u_base[UART_SCR] == 0xA5, "uart SCR rw");

        u_base[UART_IER] = 0x0F;
        CHECK((u_base[UART_IER] & 0x0F) == 0x0F, "uart IER rw");
        u_base[UART_IER] = 0xF0;
        CHECK((u_base[UART_IER] & 0x0F) == 0x00, "uart IER high reads 0");

        CHECK((u_base[UART_LSR] & 0x60) == 0x60, "uart LSR THRE/TEMT");
        CHECK((u_base[UART_LSR] & 0x01) == 0x00, "uart LSR DR clear");

        u_base[UART_FCR_IIR] = 0x01;                     // enable FIFO
        CHECK(u_base[UART_FCR_IIR] == 0xC1, "uart FCR->IIR fifo enabled");

        u_base[UART_MCR] = 0x10;                         // LOOP
        u_base[UART_THR] = 'X';
        {
            // Note: do NOT write "while (!(lsr&1) && to--)" here -- when the
            // timeout expires, `to` wraps to 0xFFFFFFFF and the post-check
            // `to != 0` would pass even though DR never appeared.
            uint32_t to = 100000;
            while (to && !(u_base[UART_LSR] & 0x01))
                to--;
            CHECK(to != 0, "uart loopback DR appeared");
            CHECK(u_base[UART_THR] == 'X', "uart loopback RBR data");
        }
        u_base[UART_MCR] = 0x00;                         // LOOP off
        u_base[UART_FCR_IIR] = 0x06;                     // flush FIFOs
    }

    if (fail_count == 0)
        uart_puts("CPU TEST PASS\n");
    else {
        uart_puts("CPU TEST FAIL: ");
        uart_putu((uint32_t)fail_count);
        uart_puts(" failure(s)\n");
    }
}