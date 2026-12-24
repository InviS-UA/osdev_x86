#include <stdint.h>
#include "prf.h"

void __attribute__((cdecl)) main(uint16_t boot_drive, void __far* partition)
{
    printf("[LOADER] boot_drive=%xh\r\n", boot_drive);
}