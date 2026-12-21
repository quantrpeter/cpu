# MySoft — a hand-written RV32IMA soft-core CPU + SoC that boots Linux

A from-scratch 32-bit RISC-V implementation: custom Verilog RTL for the CPU and
all SoC peripherals (no existing soft-core), simulated with Verilator, booting a
real Linux kernel and providing an interactive UART shell.

```
MySoft RV32IMA nommu Linux -- shell
Linux (none) 6.18.70 #1 ... riscv32
mysoft# uname
Linux (none) 6.18.70 #1 Mon Dec 21 2026 riscv32
mysoft# amo
...
Result: 6/6 ALL PASSED
mysoft# exit
Halting.
```

## What's implemented

**CPU (`rtl/cpu.v`)** — RV32IMA, single-issue, multi-cycle FSM:
- **I**: full base integer ISA (no compressed extension by design).
- **M**: `mul/mulh/mulhsu/mulhu/div/divu/rem/remu` with RISC-V edge-case
  semantics (div-by-zero → `-1`/`rs1`; `INT_MIN/-1` → `INT_MIN`/`0`).
- **A**: all AMOs (`amoadd/amoswap/amoand/amoor/amin/max/amax/umin/umax`) plus
  `lr.w`/`sc.w`. Reservation is cleared only when a store touches the reserved
  word; failed `sc` writes `rd=1`.
- **Privilege**: M-mode + U-mode only (no S-mode/OpenSBI). No PMP.
- Traps taken only at instruction boundaries; `mepc` uses the architectural
  next-PC (the jump *target* for `jal`/`jalr`/taken branches) so an interrupt
  landing on a control-flow instruction never drops the jump.
- `misa = 0x40001101` (I + M + A).

**SoC (`rtl/soc.v` + peripherals)** — memory map mirrors QEMU `virt`:

| Region        | Address      | Notes                              |
|---------------|--------------|------------------------------------|
| RAM           | `0x80000000` | 32 MB                              |
| CLINT         | `0x02000000` | mtime / mtimecmp (timer + IPI)     |
| PLIC          | `0x0C000000` | UART = source 10                   |
| UART 16550    | `0x10000000` | console (`ttyS0`)                  |
| SIMCTL        | `0x40000000` | write `0x55555555` → sim exits 0   |
| DTB           | `0x81F00000` | loaded by the simulator            |

`CLINT_mtime` increments every 1600 CPU cycles with `timebase-frequency =
62500`, giving the kernel a clean 10 ms tick at `HZ=100`.

## Build & run

Toolchain: `riscv32-linux-musl-gcc` 11.2.1 (bundled under
`software/riscv32-linux-musl-cross/bin`, added to `PATH` by the Makefile).
Host `gcc` (for `gen_init_cpio`), `dtc`, and Verilator are also required.

```sh
make cpu-test     # build + run the bare-metal CPU test suite (passes)
make initramfs    # build the initramfs (/init shell + /dev/console)
make linux        # build the Linux kernel (embeds initramfs) -> build/Image
make dtb          # compile board/mysoft.dts -> build/soc.dtb
make sim          # build the Verilator simulator (obj_dir/Vsoc)
```

Boot Linux interactively (type into the terminal; `exit` halts cleanly):

```sh
./obj_dir/Vsoc --kernel build/Image --dtb build/soc.dtb --max-cycles 4000000000
```

Or drive it automatically (waits for the shell, runs `uname/info/amo/help/exit`):

```sh
python3 tools/linux_shell_test.py --timeout 600
```

## Kernel configuration

`board/mysoft_defconfig` — Linux 6.18.70, tuned for this core:
`CONFIG_RISCV_ISA_C=n`, no FPU, no MMU (`riscv,none`), `RISCV_M_MODE=y`
(no OpenSBI), `HZ=100`, initramfs embedded uncompressed, forced cmdline
`console=ttyS0,115200 earlycon=uart8250,mmio,0x10000000`.

## The shell

`/init` is a single static binary (no libc, raw syscalls) providing a
built-in shell plus a small demo filesystem packed into the initramfs
(`/etc`, `/home/user`, `/var/log`, `/tmp`; `/proc` is mounted at boot).

| Command | Purpose |
|---|---|
| `echo [args...]` | print arguments (`-n` supported) |
| `pwd` | print working directory |
| `cd [dir]` | change directory (no arg → `/`) |
| `ls [-a] [path...]` | list directory, sorted, `/` on dirs |
| `cat file...` | print file contents |
| `head [-n N] file...` | first N lines (default 10) |
| `tail [-n N] file...` | last N lines (default 10, seeks from EOF) |
| `grep [-i] [-n] pat file...` | fixed-string search (not a regex) |
| `find [path...] [-name pat]` | recursive list (`*`/`?` globs) |
| `wc file...` | lines, words, bytes |
| `whoami` | user name (via `getuid`) |
| `mkdir dir...` | create directories |
| `rm [-r] path...` | remove files/dirs (`-r` recursive) |
| `cp src dst` | copy a file |
| `mv old new` | rename/move |
| `touch file...` | create empty files |
| `uname` / `info` | kernel info / memory & uptime |
| `amo` | AMO + LR/SC self-test (6 checks) |
| `help` / `exit` | command list / halt the simulation |

The shell splits on spaces; there is no quoting, pipes, or globbing.
Whole-file commands (`grep`, `tail`) handle up to 256 KB; `tail` seeks
from the end of file so it works on larger files too.

## Layout

```
rtl/            CPU + SoC Verilog (cpu.v, soc.v, clint.v, plic.v, uart16550.v, params.vh)
sim/            Verilator top-level (UART stdin/stdout, SIMCTL exit, watchdog)
test/           bare-metal CPU test (cpu_test.c, start.S, linker script)
board/          mysoft_defconfig, mysoft.dts
sw/initramfs/   /init shell (20 commands) + rootfs/ demo tree + gen_init_cpio
tools/          linux_shell_test.py (event-driven boot/shell driver)
software/       Linux 6.18.70 + cross toolchain
build/          outputs (Image, soc.dtb, initramfs.cpio, cpu_test.bin)
```

## Verified

- Bare-metal CPU test: **PASS** (`make cpu-test`).
- Linux boot: clean, no warnings/panics; reaches an interactive shell.
- Userspace A-extension exercise (`amo` command): **6/6 ALL PASSED**
  (amoadd/amoswap/amoor/amoand + basic and reservation-broken LR/SC).
- Clean shutdown via SIMCTL (simulator exits 0).