import sys
import os
from ctypes import LittleEndianStructure, c_uint8, c_uint16, c_uint32, sizeof
from pathlib import Path
from io import SEEK_SET

import sh

from utils import *


DISK_SIZE_MB = 250

SECTOR_SIZE = 512
PARTITION_ACTIVE = 0x80

MBR_BOOT_SIGNATURE = 0xAA55

PROJ_DIR = os.environ['PROJ_DIR']

PARTITION_TYPES = {
    'fat12': 0x01,
    'fat16': 0x0E,
    'fat32': 0x0C,
}


class CHSAddress(LittleEndianStructure):
    _pack_ = 1
    _layout_ = 'ms'
    _fields_ = [
        ('head', c_uint8),
        ('sector', c_uint8, 6),
        ('cylinder_high', c_uint8, 2),
        ('cylinder_low', c_uint8)
    ]

class PartitionEntry(LittleEndianStructure):
    _pack_ = 1
    _layout_ = 'ms'
    _fields_ = [
        ('attributes', c_uint8),
        ('chs_start', CHSAddress),
        ('type', c_uint8),
        ('chs_end', CHSAddress),
        ('lba_start', c_uint32),
        ('size', c_uint32)
    ]
    

class MBR(LittleEndianStructure):
    _pack_ = 1
    _layout_ = 'ms'
    _fields_ = [
        ('boot_code', c_uint8 * 440),
        ('disk_singnature', c_uint32),
        ('reserved', c_uint16),
        ('partitions', PartitionEntry * 4),
        ('boot_signature', c_uint16)
    ]


def create_fs(target: str, reserved_sectors=0, offset=0):
    run('mkfs.fat',
        '-F', 16,
        '-n', 'OSDEV',
        '-R', reserved_sectors,
        f'--offset={offset}',
        target)


def read_mbr(target: str) -> MBR:
    with open(target, 'rb') as ftarget:
        return MBR.from_buffer_copy(ftarget.read(sizeof(MBR)))


def write_mbr(target: str, mbr: MBR):
    with open(target, 'r+b') as ftarget:
        ftarget.write(bytes(mbr))


def lba_to_chs(lba: int, total_sectors: int) -> CHSAddress:
    sectors = 63
    heads = 16
    
    while heads < 255 and total_sectors > 1024 * heads * sectors:
        heads = min(heads * 2, 255)
        
    last_cylinder = min(1023, total_sectors // (heads * sectors) - 1)
    cylinder = lba // (heads * sectors)
    
    if cylinder > last_cylinder:
        cylinder, head, sector = last_cylinder, heads - 1, sectors
    else:
        head = (lba // sectors) % heads
        sector = lba % sectors + 1

    return CHSAddress(head=head,
                      sector=sector,
                      cylinder_high=cylinder >> 8,
                      cylinder_low=cylinder & 0xFF)


def create_partition(target: str, start: int, fs: str):
    total_sectors = os.path.getsize(target) // SECTOR_SIZE
    end = total_sectors - 1
    
    mbr = read_mbr(target)
    mbr.disk_signature = int.from_bytes(os.urandom(4), 'little')
    mbr.reserved = 0
    mbr.partitions[0] = PartitionEntry(attributes=PARTITION_ACTIVE,
                                       chs_start=lba_to_chs(start, total_sectors),
                                       type=PARTITION_TYPES[fs],
                                       chs_end=lba_to_chs(end, total_sectors),
                                       lba_start=start,
                                       size=end - start + 1)
    
    for i in range(1, 4):
        mbr.partitions[i] = PartitionEntry()
    mbr.boot_signature = MBR_BOOT_SIGNATURE
    write_mbr(target, mbr)


def install_mbr(target: str, mbr: str):
    with open(mbr, 'rb') as fmbr:
        with os.fdopen(os.open(target, os.O_WRONLY | os.O_CREAT), 'wb+') as ftarget:
            ftarget.seek(0, SEEK_SET)
            ftarget.write(fmbr.read())


def install_loader(target: str, loader: str, offset=0):
    with open(loader, 'rb') as floader:
        with os.fdopen(os.open(target, os.O_WRONLY | os.O_CREAT), 'wb+') as ftarget:
            ftarget.seek(offset * SECTOR_SIZE, SEEK_SET)
            ftarget.write(floader.read())


target = sys.argv[1]
partition_offset = 2048

run('dd',
    'if=/dev/zero',
    f'of={target}',
    f'bs={DISK_SIZE_MB}M',
    'count=1')

install_mbr(target, f'{PROJ_DIR}/build/mbr.bin')

install_loader(target, f'{PROJ_DIR}/build/loader.bin', 1)

create_partition(target, partition_offset, 'fat16')

loader_sectors = (os.path.getsize(f'{PROJ_DIR}/build/loader.bin') + SECTOR_SIZE - 1) // SECTOR_SIZE
loader_sectors_offset = find_symbol_in_map_file(f'{PROJ_DIR}/build/mbr.map', 'loader_sectors')
loader_sectors_offset -= 0x600

with os.fdopen(os.open(target, os.O_WRONLY | os.O_CREAT), 'wb+') as ftarget:
    ftarget.seek(loader_sectors_offset, SEEK_SET)
    ftarget.write(loader_sectors.to_bytes(2, 'little'))

create_fs(target, 1, partition_offset)

entries = [str(p) for p in Path(f'{PROJ_DIR}/image/root/').iterdir()]
run('mcopy', '-i', f'{target}@@{partition_offset * SECTOR_SIZE}', '-s', *entries, '::/')