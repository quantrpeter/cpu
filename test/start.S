// start.S -- entry + trap handler for the bare-metal CPU test
    .section .text.init
    .globl _start
_start:
    li      sp, 0x81000000
    call    run_tests
    // reached when run_tests returns: poke SIMCTL to end the simulation
    li      t0, 0x40000000
    li      t1, 0x55555555
    sw      t1, 0(t0)
1:  j       1b

// -----------------------------------------------------------------------------
// Trap handler: saves all registers, calls trap_dispatch (C), restores, mret.
// mtvec is programmed by the test; direct mode.
// -----------------------------------------------------------------------------
    .align 2
    .globl trap_handler
trap_handler:
    addi    sp, sp, -128
    sw      ra,   0(sp)
    sw      gp,   4(sp)
    sw      tp,   8(sp)
    sw      t0,  12(sp)
    sw      t1,  16(sp)
    sw      t2,  20(sp)
    sw      s0,  24(sp)
    sw      a0,  28(sp)
    sw      a1,  32(sp)
    sw      a2,  36(sp)
    sw      a3,  40(sp)
    sw      a4,  44(sp)
    sw      a5,  48(sp)
    sw      a6,  52(sp)
    sw      a7,  56(sp)
    sw      s1,  60(sp)
    sw      s2,  64(sp)
    sw      s3,  68(sp)
    sw      s4,  72(sp)
    sw      s5,  76(sp)
    sw      s6,  80(sp)
    sw      s7,  84(sp)
    sw      s8,  88(sp)
    sw      s9,  92(sp)
    sw      s10, 96(sp)
    sw      s11, 100(sp)
    sw      t3,  104(sp)
    sw      t4,  108(sp)
    sw      t5,  112(sp)
    sw      t6,  116(sp)
    call    trap_dispatch
    lw      ra,   0(sp)
    lw      gp,   4(sp)
    lw      tp,   8(sp)
    lw      t0,  12(sp)
    lw      t1,  16(sp)
    lw      t2,  20(sp)
    lw      s0,  24(sp)
    lw      a0,  28(sp)
    lw      a1,  32(sp)
    lw      a2,  36(sp)
    lw      a3,  40(sp)
    lw      a4,  44(sp)
    lw      a5,  48(sp)
    lw      a6,  52(sp)
    lw      a7,  56(sp)
    lw      s1,  60(sp)
    lw      s2,  64(sp)
    lw      s3,  68(sp)
    lw      s4,  72(sp)
    lw      s5,  76(sp)
    lw      s6,  80(sp)
    lw      s7,  84(sp)
    lw      s8,  88(sp)
    lw      s9,  92(sp)
    lw      s10, 96(sp)
    lw      s11, 100(sp)
    lw      t3,  104(sp)
    lw      t4,  108(sp)
    lw      t5,  112(sp)
    lw      t6,  116(sp)
    addi    sp, sp, 128
    mret