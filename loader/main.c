#include <stdint.h>
#include "x86.h"

void puts(const char* str) {
    while (*str) {
        x86_video_wrt_tty(*str, 0);
        str++;
    }
}

void __attribute__((cdecl)) main(uint16_t boot_drive, void __far* partition) {
    puts("Hello from loader!\r\n");
}