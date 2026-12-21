// minimal_smoke.S -- bare-minimum smoke test: print 'H' via UART, then SIMCTL
    .section .text.init
    .globl _start
_start:
    li      t0, 0x10000000          // UART base
1:  li      t2, 0x10000005          // LSR
    lbu     t3, 0(t2)
    andi    t3, t3, 0x20            // THRE?
    bnez    t3, 2f
    j       1b
2:  li      t1, 'H'
    sb      t1, 0(t0)               // THR
    li      t0, 0x40000000          // SIMCTL
    li      t1, 0x55555555
    sw      t1, 0(t0)
3:  j       3b