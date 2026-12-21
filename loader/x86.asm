bits 16

global x86_video_wrt_tty
x86_video_wrt_tty:
    push bp
    mov bp, sp

    push bp

    mov al, [bp + 4]
    mov bh, [bp + 6]
    mov ah, 0Eh
    int 10h

    pop bp

    mov sp, bp
    pop bp
    ret