bits 16

section .entry

extern main

global _start

_start:
    cli

    mov [boot_drive], dl
    mov [partition_off], si
    mov [partition_seg], ds

    mov ax, ds
    mov ss, ax
    mov sp, 0x7C00
    mov bp, sp

    sti

    mov ax, 0x0003
    int 10h

    mov dx, [partition_seg]
    shl edx, 16
    mov dx, [partition_off]
    push edx

    xor dx, dx
    mov dl, [boot_drive]
    push dx

    call main

.halt:
    cli
    hlt
    jmp .halt

boot_drive:         db 0

partition_off:      dw 0
partition_seg:      dw 0