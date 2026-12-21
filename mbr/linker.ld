ENTRY(start)
OUTPUT_FORMAT("binary")
addr = 0x600;

SECTIONS
{
    . = addr;

    .entry  : { *(.entry) }
    .text   : { *(.text) }
    .data   : { *(.data) }
    .rodata : { *(.rodata) }

    ASSERT(. <= addr + 440, "mbr is bigger than 510 bytes, it doesn't fit in the boot sector")
}