bits 16

MBR_LOAD_ADDR       equ 0x7C00
MBR_RELOC_ADDR      equ 0x0600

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

section .partitions

attributes:     db 0
chs_start:      times 3 db 0
type:           db 0
chs_end:        times 3 db 0
lba:            dd 0
size:           dd 0