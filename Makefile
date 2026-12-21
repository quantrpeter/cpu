# -----------------------------------------------------------------------------
# MySoft RV32IMA -- build & run
#
#   make cpu-test     build + run the bare-metal CPU test on Verilator
#   make sim          build the Verilator SoC simulator (obj_dir/Vsoc)
#   make run KERNEL=... DTB=...   boot the Linux kernel
# -----------------------------------------------------------------------------

TOP      := soc
RTL      := rtl/soc.v rtl/cpu.v rtl/clint.v rtl/plic.v rtl/uart16550.v rtl/params.vh
VFLAGS   := --cc --exe --build -j 0 -Wall -Wno-DECLFILENAME \
            -Wno-UNUSEDSIGNAL -Wno-PINCONNECTEMPTY \
            -Irtl --top-module $(TOP) -CFLAGS "-O2"
SIM_SRC  := sim/sim_main.cpp

CROSS    ?= riscv32-linux-musl-
QEMU     := qemu-system-riscv32

# Prepend the bundled cross toolchain so `make` works without manual PATH setup.
TOOLCHAIN_DIR := $(CURDIR)/software/riscv32-linux-musl-cross/bin
export PATH := $(TOOLCHAIN_DIR):$(PATH)

.PHONY: all sim cpu-test run clean

all: sim

sim: obj_dir/Vsoc
obj_dir/Vsoc: $(RTL) $(SIM_SRC)
	verilator $(VFLAGS) $(RTL) $(SIM_SRC) -o Vsoc

# ---- bare-metal CPU test ----------------------------------------------------
TEST_SRC := test/cpu_test.c test/start.S
TEST_BIN := build/cpu_test.bin

test/cpu_test.elf: $(TEST_SRC) test/cpu_test.lds
	@mkdir -p build
	$(CROSS)gcc -nostdlib -nostartfiles -ffreestanding -fno-builtin \
	    -fno-pie -no-pie \
	    -march=rv32ima -mabi=ilp32 -O2 -T test/cpu_test.lds \
	    -Wl,-Map,build/cpu_test.map -o test/cpu_test.elf $(TEST_SRC) -e _start

build/cpu_test.bin: test/cpu_test.elf
	@mkdir -p build
	$(CROSS)objcopy -O binary test/cpu_test.elf $@

cpu-test: build/cpu_test.bin sim
	@echo "=== running bare-metal CPU test ==="
	./obj_dir/Vsoc --kernel build/cpu_test.bin --max-cycles 200000000
	@echo "=== CPU test done ==="

# ---- Linux: initramfs (/init + /dev/console) ------------------------------
LINUX_DIR   := software/linux-6.18.70
INITRAMFS   := build/initramfs.cpio
INIT_SRC    := sw/initramfs/init.c
GEN_CPIO    := sw/initramfs/gen_init_cpio

# init is a Linux userspace binary: static-PIE, -march=rv32ima (NO 'c': our
# CPU has no compressed extension).  Built with the musl Linux toolchain.
sw/initramfs/init: $(INIT_SRC)
	$(CROSS)gcc -nostdlib -nostartfiles -fpie -mcmodel=medany \
	    -fno-plt -static -Wl,-pie -Wl,--no-dynamic-linker \
	    -Os -fno-stack-protector -fno-builtin -Wall \
	    -march=rv32ima -mabi=ilp32 \
	    -o $@ $< -e _start
	$(CROSS)strip $@

$(GEN_CPIO): $(LINUX_DIR)/usr/gen_init_cpio.c
	gcc -o $@ $<

# Demo filesystem tree packed into the initramfs (gives ls/cat/grep/find
# something to work on).  No spaces in names -- the filelist below is
# line-based.  `find` walks pre-order, so parent dirs precede children.
ROOTFS_DIR  := sw/initramfs/rootfs
ROOTFS_SRCS := $(shell find $(ROOTFS_DIR) -type f 2>/dev/null)

# Uncompressed newc cpio (kernel unpacks raw cpio directly -- no decompressor).
$(INITRAMFS): sw/initramfs/init $(GEN_CPIO) $(ROOTFS_SRCS)
	@mkdir -p build
	@{ printf 'dir /dev 0755 0 0\n'; \
	   printf 'nod /dev/console 0600 0 0 c 5 1\n'; \
	   printf 'dir /proc 0555 0 0\n'; \
	   printf 'dir /tmp 0755 0 0\n'; \
	   printf 'file /init sw/initramfs/init 0755 0 0\n'; \
	   find $(ROOTFS_DIR) -mindepth 1 | while read -r p; do \
	       if [ -d "$$p" ]; then \
	           printf 'dir %s 0755 0 0\n' "$${p#$(ROOTFS_DIR)}"; \
	       else \
	           printf 'file %s %s 0644 0 0\n' "$${p#$(ROOTFS_DIR)}" "$$p"; \
	       fi; \
	   done; } > build/filelist.txt
	$(GEN_CPIO) build/filelist.txt > $@
	@rm -f build/filelist.txt

initramfs: $(INITRAMFS)

# ---- Linux: device tree -----------------------------------------------------
build/soc.dtb: board/mysoft.dts
	@mkdir -p build
	dtc -I dts -O dtb -o $@ $<

dtb: build/soc.dtb

# ---- Linux: kernel ----------------------------------------------------------
# Requires the initramfs to exist first (CONFIG_INITRAMFS_SOURCE embeds it).
linux: $(INITRAMFS) dtb
	@$(MAKE) -C $(LINUX_DIR) ARCH=riscv CROSS_COMPILE=$(CROSS) olddefconfig
	@$(MAKE) -C $(LINUX_DIR) ARCH=riscv CROSS_COMPILE=$(CROSS) -j$(shell nproc)
	@cp $(LINUX_DIR)/arch/riscv/boot/Image build/Image
	@echo "=== kernel built: build/Image ($$(stat -c%s build/Image) bytes) ==="

# ---- Linux boot -------------------------------------------------------------
KERNEL ?= build/Image
DTB    ?= build/soc.dtb
MAXCYC ?= 4000000000
run: sim
	./obj_dir/Vsoc --kernel $(KERNEL) --dtb $(DTB) --max-cycles $(MAXCYC)

boot: sim linux
	@echo "=== booting Linux on MySoft RV32IMA ==="
	./obj_dir/Vsoc --kernel $(KERNEL) --dtb $(DTB) --max-cycles $(MAXCYC)

clean:
	rm -rf obj_dir build/cpu_test.* build/Image build/soc.dtb build/initramfs.cpio \
	       test/*.elf test/*.bin test/*.map sw/initramfs/init sw/initramfs/gen_init_cpio