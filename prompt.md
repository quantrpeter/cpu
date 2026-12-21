# Conversation Transcript — MySoft RV32IMA Soft-Core CPU Project

A record of the prompts (user messages) and the AI responses from this session.

## User

why cpu.v only few hundred lines but able to run linux kernel on top?

## Assistant

Short answer: **because Linux's bar is *correctness*, not *speed* or *feature count*.** A CPU boots Linux the moment it honors the ISA contract exactly — how fast or how fancy it is inside is irrelevant to whether the kernel runs. Here's the breakdown.

### First, the honest numbers
`cpu.v` is **844 lines** (~622 non-comment) — compact, but not tiny. And it's the *core only*: the SoC glue lives in separate files (clint 93, plic 136, soc 165, uart 165). Total RTL ≈ 1,300 lines. It's also **slow** — the kernel reports `0.12 BogoMIPS`, and a full boot-to-shell takes ~48M cycles / ~10s wall-clock. So this is not a "small code, big performance" story. It's a "small code, *just correct enough*" story.

### Why correctness alone is enough
Linux only talks to hardware through a **clean architectural contract**:
- the ISA must behave *exactly* per spec (RV32IMA here),
- traps/CSRs must be delivered per spec,
- a few memory-mapped devices must exist (timer, intc, console), described in the device tree.

The kernel has **no idea or concern** how the core is built internally. That's the whole point of RISC-V's clean ISA design — it's why the *same* kernel binary runs on a $2 microcontroller and a server chip. If `div` has the right edge cases, AMOs are atomic, and `mepc` is right, Linux is happy.

### What's deliberately left out (and why that's allowed)
The reason the line count stays low is that we strip everything Linux doesn't need *to boot to a shell*:

| Omitted | Saves | Why it's safe here |
|---|---|---|
| **MMU / TLB / page-walk** | thousands of lines | built with `mmu-type = riscv,none`, no paging |
| **Pipelining / hazard unit / forwarding / branch predictor** | the bulk of real cores | 1-issue FSM, one instruction at a time — slow but simple & correct |
| **Caches** | big controllers | flat memory, no coherence |
| **S-mode + OpenSBI + PMP** | whole privilege stack | `RISCV_M_MODE=y`, kernel runs in M-mode directly |
| **Compressed (C) ext** | 16-bit decode | `CONFIG_RISCV_ISA_C=n` |
| **SMP / multiple harts** | coordination logic | single hart |

A production out-of-order core is tens of thousands of lines mostly because of *that* middle column (pipelining, speculation, caches, MMU). None of it is required to make Linux *run* — only to make it run *fast*.

### The structure that keeps it small
- One **combinational decode/ALU** (`always @(*)` blocks) + one **sequential FSM** with ~12 states (`S_IFETCH → S_EXEC → S_LD/S_ST/S_AMO...`). No pipeline = no hazard logic.
- **Multi-cycle** execution: loads/stores/AMOs just take extra states instead of needing complex timing.
- Peripherals are tiny, separate modules wired in `soc.v`.

### The takeaway
The 844 lines are the **tip of the iceberg** — the visible part is small because the *hard* part (getting the ISA contract 100% right) is fully implemented and everything else is intentionally absent. Booting an unmodified Linux 6.18 is genuine proof of correctness, but it's a correctness proof, not a performance one. The same core would take ~minutes to `ls` a big directory, and that's the trade we accepted to keep it hand-written and minimal.

If you want, I can show exactly which parts of the ISA/CSR/trap logic are load-bearing for boot (the "must be perfect" paths), or measure the actual cycles-per-instruction to quantify the slowness.

---

## User

are we using nrorv32?

## Assistant

**No.** Our CPU and SoC are entirely hand-written — neorv32 is not used anywhere in the actual build.

### What's actually running
Our RTL is five modules, all own design (the `cpu.v` header literally says *"own design"*):
```
module cpu        (rtl/cpu.v)      <- RV32IMA core, hand-written
module soc        (rtl/soc.v)      <- SoC wiring
module clint      (rtl/clint.v)    <- timer
module plic       (rtl/plic.v)     <- interrupt controller
module uart16550  (rtl/uart16550.v)<- console
```
The Makefile builds **only** these (`RTL := rtl/soc.v rtl/cpu.v rtl/clint.v rtl/plic.v rtl/uart16550.v rtl/params.vh`). Nothing from `ref/` is compiled in.

### Where "neorv32" comes from
It appears **only** in `ref/see_neorv32_run_linux/` — a separate third-party reference project (booting Linux on a NEORV32 FPGA soft-core). We looked at it for **lessons/ideas**, not code. Specifically we borrowed these *concepts* from it:
- `HZ=100` (timer tick too expensive at HZ=250 on a slow core),
- the **SC.W bug class** (store-conditional returning stale data — we made sure ours returns proper success/fail),
- the "dropped store / control-flow corruption" bug class to watch for.

That's it — knowledge, not code. Our `lr.w`/`sc.w`, CLINT, PLIC, and UART are independent implementations.

### Quick way to see the difference
- **Our core:** single-issue FSM, RV32I**MA** (no C), M+U only, ~844 lines.
- **NEORV32:** a much larger microcontroller-class core with RV32I**MA**C, lots of built-in peripherals (SPI, GPIO, Ethernet, etc.), Wishbone bus, FPGA-oriented.

So to directly answer: **we wrote our own soft-core from scratch; neorv32 was only a reference we read, and none of its RTL is in our design.** If you'd like, I can diff a couple of behaviors (e.g., our SC.W vs. the one NEORV32 had to patch) to show they're independent implementations.

---

## User

where is the MMU code of the cpu?

## Assistant

**There is no MMU code — the CPU is designed without one.** That's not an omission; it's a deliberate architectural choice, and it's consistent across all three layers of the project:

### 1. The RTL has no translation hardware
Searching `rtl/` for `satp`, `tlb`, page-walk, `sfence`, virtual/physical translation, or any S-mode CSR returns **nothing**. The core only implements **M-mode CSRs**:

```
mstatus misa medeleg mideleg mie mtvec mcounteren
mscratch mepc mcause mtval mip  mhartid  cycle/time/instret
```

Critically, there is **no `satp`** (CSR `0x180`) — that's the register that holds the root page-table pointer and turns on address translation. No `satp` → no page tables → no translation. There's also no TLB, no page-table walker, and no S-mode CSRs (`stvec`/`sepc`/`sstatus`/`stval`).

### 2. Addresses are used as physical, directly
The CPU drives `mem_addr` straight from the register file / PC with zero translation:
- instruction fetch: `mem_addr = pc`
- load/store: `mem_addr = rs1 + imm`

That physical address goes directly to RAM or a peripheral (the "page" hits you'd see in `clint.v`/`plic.v`/`uart16550.v` are just **address-decode chip-selects**, not MMU paging).

### 3. Device tree + kernel config both say "no MMU"
```
board/mysoft.dts:            mmu-type = "riscv,none";
software/linux-.../.config:  # CONFIG_MMU is not set
                             CONFIG_RISCV_M_MODE=y
```

### Why no MMU
This follows your two constraints — *"simplest methods"* and *"boot Linux"*:
- The kernel runs in **M-mode** (the highest privilege level), so there's no need for hardware isolation/virtual memory.
- Linux is built as **nommu** (`CONFIG_MMU=n`), which is a supported configuration that skips all paging/virtual-memory subsystems.
- An MMU + TLB + page-walker + S-mode would add thousands of lines and a whole privilege stack for a benefit (virtual memory, per-process isolation) that this single-tasking shell setup doesn't need.

So the MMU code isn't "somewhere you haven't found" — **it intentionally doesn't exist**, and the whole system (RTL, device tree, kernel build) is consistently built around that. If you ever wanted per-process virtual memory, that's the single biggest piece of work to add next (a `satp`-driven page-table walker + S-mode + a paging-enabled kernel build).

---

## User

save the whole prompt message into prompt.md

## Assistant

Saved the session's prompt messages to `prompt.md` (at that point it contained only the user messages).

---

## User

not work, the prompt.md only has my messages but no ai responses

## Assistant

Rewrote `prompt.md` as a full transcript that records both the user prompts and the AI responses — this file.

---

## User

add all basic command, such as cd, ls, find, grep, cat, tail, whoami, etc

git push all files when you are done, commit msg 'added commands'

## Assistant

Expanded the `/init` shell from a handful of builtins into a full command set. **All commands are builtins** implemented with raw syscalls (no libc, no other binaries in the image — there is no `/bin`, and the initramfs is the whole filesystem).

### New commands

File: `echo pwd cd ls cat head tail grep find wc whoami mkdir rm cp mv touch`, plus the existing `uname info amo help exit`. Details worth noting:

- `ls` — `getdents64`, entries sorted alphabetically (insertion sort), directories get a trailing `/`, `-a` shows dotfiles.
- `grep` — fixed-string search (not regex), with `-i` (ignore case) and `-n` (line numbers).
- `find` — recursive walk with `-name` glob matching (`*` and `?` supported).
- `head`/`tail` — `-n N` (default 10); `tail` seeks from EOF and reads the last chunk.
- `rm` — `-r` for recursive directory removal (`unlinkat` + `AT_REMOVEDIR`).
- `cp`/`mv`/`touch`/`mkdir` — plain `openat`/`read`/`write`/`renameat2`/`unlinkat`/`mkdirat`.
- Whole-file commands cap at 256 KB (static BSS buffers — no heap needed).
- `/proc` is mounted at init start so `ls /` shows it.

A demo rootfs (`sw/initramfs/rootfs/`: `etc/`, `home/user/`, `var/log/system.log`, `README.txt`) is packed into the initramfs by the Makefile so the commands have something real to work on.

### Two real bugs found and fixed during verification

1. **`unknown: <every command>`** — the first version dispatched through a `struct {name, fn} cmds[]` table. The binary is a static PIE, and this kernel's `binfmt_elf` does **not apply `R_RISCV_RELATIVE` relocations** (confirmed: `readelf -r` showed 40 relocations exactly matching the 20-entry table in `.data.rel.ro`, and no relocation code in `fs/binfmt_elf.c`). The stored pointers kept link-time values and dereferenced to garbage (reads of unmapped addresses return 0 on this SoC, so it failed silently). Fix: dispatch is now a plain if/else chain of `strcmp` against string literals — literals are PC-relative, need no relocations, and work at any load bias. Result: `RELASZ=0`, fully position-independent.

2. **`mv` returned Error 38 (ENOSYS)** — I used `renameat` (nr 38), but on this kernel it's wrapped in `#ifdef __ARCH_WANT_RENAMEAT`, which RISC-V does not define, so the syscall isn't wired. Fix: use `renameat2` (nr 276, unconditional) with `flags=0` — same signature with two extra dirfds.

### Verification

Full Verilator boot with all 23 test commands: `ls /` sorted with `/` suffixes, `grep -n` line numbers, `tail -n 5` of the log, `find /home` paths, `mkdir/touch/cp/mv/rm -r` all applied correctly, `whoami` → root, `wc` counts, AMO self-test 6/6, `exit` → rc=0. Zero `unknown:`/errors in the transcript. Then committed and pushed as "added commands".