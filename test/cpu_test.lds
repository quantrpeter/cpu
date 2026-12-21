/* Minimal linker script for the bare-metal CPU test (flat image @ 0x80000000) */
ENTRY(_start)

MEMORY
{
    RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 32M
}

SECTIONS
{
    . = 0x80000000;
    .text : {
        *(.text.init)
        *(.text*)
    } > RAM
    .rodata : { *(.rodata*) *(.srodata*) } > RAM
    .data : { *(.data*) *(.sdata*) } > RAM
    .bss (NOLOAD) : { *(.bss*) *(.sbss*) *(COMMON) } > RAM
    . = ALIGN(16);
    _stack_top = 0x81000000;
}