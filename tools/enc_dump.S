    .text
    .globl _start
_start:
    addi    x8, x2, 16
    addi    x9, x2, 1020
    lw      x9, 4(x8)
    lw      x10, 124(x9)
    sw      x9, 4(x8)
    sw      x10, 124(x9)
    slli    x9, x9, 3
    slli    x10, x10, 31
    addi    x2, x2, -32
    addi    x2, x2, 480
    lw      x9, 8(x2)
    lw      x10, 252(x2)
    sw      x9, 8(x2)
    sw      x10, 252(x2)
    jalr    x1, x9, 0
    jalr    x0, x9, 0
    mv      x9, x10
    add     x9, x10
    and     x9, x10
    or      x9, x10
    xor     x9, x10
    sub     x9, x10
    nop
    li      x9, 5
    lui     x9, 16
    addi    x9, x9, -1
    srli    x9, x9, 2
    srai    x10, x10, 3
    andi    x11, x11, 7
    beqz    x9, 1f
    bnez    x10, 1f
1:  j       2f
    jal     x1, 2f
2:  jr      x1
    jalr    x1, x9, 0
    ebreak
    mul     x9, x9, x10
    div     x9, x9, x10
    rem     x9, x9, x10
    amoadd.w x9, x10, (x11)
    amoxor.w x9, x10, (x11)
    amoswap.w x9, x10, (x11)
    amoand.w x9, x10, (x11)
    amoor.w x9, x10, (x11)
    amomin.w x9, x10, (x11)
    amominu.w x9, x10, (x11)
    amomax.w x9, x10, (x11)
    amomaxu.w x9, x10, (x11)
    lr.w    x9, (x11)
    sc.w    x9, x10, (x11)