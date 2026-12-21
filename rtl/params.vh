// -----------------------------------------------------------------------------
// params.vh -- MySoft RV32IMA SoC parameters
//
// Memory map mirrors QEMU `virt` so standard Linux DTs/drivers work unchanged:
//   CLINT  0x02000000   PLIC 0x0C000000   UART(16550) 0x10000000   RAM 0x80000000
//
// CPU is RV32IMA: base I + M (mul/div) + A (LR/SC/AMO).  No C, no F/D.
// The Linux kernel is built with CONFIG_RISCV_ISA_C=n / CONFIG_FPU=n, and the
// userspace init is a freestanding -nostdlib binary, so nothing emits C/F/D.
// -----------------------------------------------------------------------------
`ifndef PARAMS_VH
`define PARAMS_VH

// ---- Memory map (QEMU virt compatible) ----
`define BASE_RAM        32'h8000_0000
`define RAM_SIZE_BYTES  32'd33_554_432       // 32 MiB
`define BASE_CLINT      32'h0200_0000
`define BASE_PLIC       32'h0C00_0000
`define BASE_UART       32'h1000_0000

// ---- PLIC ----
`define N_SOURCES       32                   // interrupt sources (1 used: UART=10)

// ---- CLINT ----
// mtime is a 64-bit counter incremented every `CLINT_mtime_inc` CPU cycles.
// The kernel arms the next tick TIMEBASE_HZ/HZ mtime ticks out, so the gap
// between timer interrupts is (TIMEBASE_HZ/HZ)*CLINT_mtime_inc CPU cycles.
// On a slow soft-core the timer handler + __schedule() can burn ~1e5 cycles,
// so a short tick livelocks schedule() (boot hangs right after the clocksource
// switch).  inc=1600 + HZ=100 => a 1,000,000-cycle tick (~10x margin) and a
// 100 MHz "CPU" to the kernel; the 32-bit `time` CSR also wraps much later.
`define CLINT_mtime_inc 1600                   // mtime += 1 every 1600 cycles
`define TIMEBASE_HZ     62_500               // advertised to the kernel

// ---- UART (16550) ----
`define UART_FIFO_DEPTH 16

// ---- CPU ----
`define MISA_VALUE      32'h4000_1101        // MXL=32, I(bit8) M(bit12) A(bit0)
`define MBUS_AWIDTH     32
`define MBUS_DWIDTH     32

`endif
