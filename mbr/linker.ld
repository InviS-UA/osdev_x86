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

    .partitions 0x7BE : {
        *(.partitions);
        partitions_start = .;
    }

    ASSERT(. <= 0x7FE, "mbr is bigger than 510 bytes, it doesn't fit in the boot sector")

    .footer 0x7FE : { SHORT(0xAA55) }

    .bss    : { *(.bss) }
}