bits 16

MBR_LOAD_ADDR           equ 0x7C00
MBR_RELOC_ADDR          equ 0x0600
MBR_PARTITION_TABLE     equ MBR_RELOC_ADDR + 446

section .entry

global start

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, MBR_LOAD_ADDR
    sti

    cld
    mov si, MBR_LOAD_ADDR
    mov di, MBR_RELOC_ADDR
    mov cx, 256
    rep movsw

    jmp 0:.reloc

.reloc:
    cli
    hlt