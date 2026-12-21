bits 16

section .text

global start

start:
    mov si, msg_hello
    call print

;
; Prints the message at ds:si and halts
;
print:
    lodsb
    or al, al
    jz .halt
    mov ah, 0x0E                ; int 10h, ah = 0E: print character in tty mode
    mov bh, 0                   ; page number
    int 10h
    jmp print

.halt:
    cli
    hlt
    jmp .halt

section .rodata

msg_hello: db 'Hello from loader!', 13, 10, 0