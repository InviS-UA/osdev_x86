ENTRY(_start)
OUTPUT_FORMAT("binary")
addr = 0x7C00;

SECTIONS
{
    . = addr;

    .entry  : { *(.entry) }
    .text   : { *(.text) }
    .data   : { *(.data) }
    .rodata : { *(.rodata) }
    .bss    : { *(.bss) }
}