bits 16

MBR_LOAD_ADDR           equ 0x7C00
MBR_RELOC_ADDR          equ 0x0600
MBR_PARTITION_TABLE     equ MBR_RELOC_ADDR + 446

section .text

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
    mov [drive_number], dl

    mov ax, [loader_sectors]
    test ax, ax

    jz .read_error

    mov [dap.count], ax

    mov si, dap
    mov ah, 0x42
    mov dl, [drive_number]
    int 13h
    jc .read_error

    mov si, MBR_PARTITION_TABLE
    mov dl, [drive_number]

    jmp 0:MBR_LOAD_ADDR

.read_error:
    mov si, msg_read_failed
    jmp error

;
; Prints the message at ds:si and halts
;
error:
    lodsb
    or al, al
    jz .halt
    mov ah, 0x0E                ; int 10h, ah = 0E: print character in tty mode
    mov bh, 0                   ; page number
    int 10h
    jmp error

.halt:
    cli
    hlt
    jmp .halt

section .data

dap:
    .size:      db 10h
                db 0
    .count:     dw 1
    .offset:    dw MBR_LOAD_ADDR
    .segment:   dw 0
    .lba        dq 1

drive_number:   db 0

global loader_sectors

loader_sectors: dw 0

section .rodata

msg_read_failed:    db 'MBR: read failed!', 13, 10, 0