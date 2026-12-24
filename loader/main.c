#include <stdint.h>
#include "prf.h"

// typedef struct {
//     uint8_t attrs;
//     uint8_t chs_start[3];
//     uint8_t type;
//     uint8_t chs_end[3];
//     uint32_t lba;
//     uint32_t size;
// } __attribute__((packed)) mbr_entry;

void __attribute__((cdecl)) main(uint16_t boot_drive, void __far* partition)
{
    printf("[LOADER] boot_drive=%xh\r\n", boot_drive);
    // printf("[LOADER] detecting MBR partitions...\r\n");

    // mbr_entry __far* mbr = (mbr_entry __far*)partition;

    // for (int i = 0; i < 4; i++) {
    //     if (mbr->size != 0)
    //         printf(" partition %d: attrs=%x type=%x lba=%lu size=%lu (%lu kilobytes)\r\n",
    //             i + 1, mbr->attrs, mbr->type, mbr->lba, mbr->size, (unsigned long)((mbr->size * 512) / 1024));
        
    //     else
    //         printf(" partition %d: doesn't exist\r\n", i + 1);

    //     mbr += sizeof(mbr_entry);
    // }
}