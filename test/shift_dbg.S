# shift_dbg.S -- characterize shift operations on the CPU under test.
# Prints s0..s6 as 8-hex-digit values, then finishes via SIMCTL.
#
# Inputs:  a3 = -17 (0xFFFFFFEF), t1 = 3
# Expected (correct RV32IMA):
#   s0 = slli a3,3  = 0xFFFFFF78
#   s1 = slli a3,1  = 0xFFFFFFDE
#   s2 = slli a3,5  = 0xFFFFFDE0
#   s3 = slli a3,0  = 0xFFFFFFEF
#   s4 = sll  a3,t1 = 0xFFFFFF78
#   s5 = srai a3,2  = 0xFFFFFFFB
#   s6 = srli a3,2  = 0x3FFFFFFB
    .section .text.init
    .globl _start
_start:
    li      sp, 0x81000000
    li      a3, -17
    li      t1, 3

    slli    s0, a3, 3
    slli    s1, a3, 1
    slli    s2, a3, 5
    slli    s3, a3, 0
    sll     s4, a3, t1
    srai    s5, a3, 2
    srli    s6, a3, 2

    mv      a0, s0
    call    print_hex
    li      a1, 10
    call    putc
    mv      a0, s1
    call    print_hex
    li      a1, 10
    call    putc
    mv      a0, s2
    call    print_hex
    li      a1, 10
    call    putc
    mv      a0, s3
    call    print_hex
    li      a1, 10
    call    putc
    mv      a0, s4
    call    print_hex
    li      a1, 10
    call    putc
    mv      a0, s5
    call    print_hex
    li      a1, 10
    call    putc
    mv      a0, s6
    call    print_hex
    li      a1, 10
    call    putc

    li      a0, 0x40000000          # SIMCTL finish
    li      t1, 0x55555555
    sw      t1, 0(a0)
9:  j       9b

# ---------------------------------------------------------------------------
# print_hex: print a0 as 8 hex digits (clobbers t0,t1,t2)
print_hex:
    li      t0, 28
1:  srl     t1, a0, t0
    andi    t1, t1, 0xF
    li      t2, 10
    blt     t1, t2, 2f
    addi    t1, t1, 87              # 'a'-10
2:  addi    t1, t1, 48              # '0'
    mv      a1, t1
    call    putc
    addi    t0, t0, -4
    bgez    t0, 1b
    ret

# putc: print a1 (polls LSR.THRE)
putc:
    li      t3, 0x10000005
3:  lbu     t4, 0(t3)
    andi    t4, t4, 0x20
    bnez    t4, 4f
    j       3b
4:  li      t3, 0x10000000
    sb      a1, 0(t3)
    ret