ENTRY(start)
OUTPUT_FORMAT("binary")
addr = 0x7C00;

SECTIONS
{
    . = addr;

    .text   : { *(.text) }
    .data   : { *(.data) }
    .rodata : { *(.rodata) }
}