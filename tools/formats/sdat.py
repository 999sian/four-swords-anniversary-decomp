"""SDAT (Nitro sound archive) container check + `knife_sound.bin` (DtLk "datalink") parser.

SDAT: "SDAT" u16 bom(0xfeff) u16 ver(0x100) u32 file_size u16 hdr_size(0x40) u16 nblocks(4)
      then u32 {offset, size} for SYMB, INFO, FAT (tag "FAT "), FILE. Blocks tile the file.
      FAT block: 8-byte block header, u32 count, count * {u32 abs_offset, u32 size, u64 0}.

DtLk (`knife_sound.bin`), verified against ARM9 DatalinkReader (0x020a6278 validate, 0x020a6304 crc):
      +0  'DtLk'  +4 u8 major=1  +5 u8 minor=1  +6 u16 n_entries  +8 u32 total_size
      +c  u16 crc16 (reflected poly 0x8408, init 0xffff, xorout 0xffff) over [0x10+8*n, total_size)
      +e  u16 (0x0040, unknown)  +10 n * {u32 offset (rel. to +0x10), u32 size}  then payloads.
"""
import struct
from dataclasses import dataclass


class SdatError(ValueError):
    pass


def parse_sdat(data: bytes):
    """Validate the SDAT layout; returns {'blocks': {name: (off, size)}, 'files': [(off, size)]}."""
    magic, bom, ver, size, hdr, nblocks = struct.unpack_from('<4sHHIHH', data, 0)
    if magic != b'SDAT' or bom != 0xFEFF or nblocks != 4:
        raise SdatError('bad SDAT header')
    if size != len(data):
        raise SdatError(f'size field {size} != {len(data)}')
    offs = struct.unpack_from('<8I', data, 16)
    blocks = dict(zip(('SYMB', 'INFO', 'FAT ', 'FILE'), zip(offs[0::2], offs[1::2])))
    pos = hdr
    for name, (off, bsize) in blocks.items():
        own = struct.unpack_from('<I', data, off + 4)[0] if off + 8 <= len(data) else -1
        # the header's SYMB size is one less than the block's own size field in this archive
        if off != pos or data[off:off + 4] != name.encode() or own - bsize not in (0, 1):
            raise SdatError(f'block {name} not where the header says ({off:#x})')
        pos += own
    if pos != len(data):
        raise SdatError(f'{len(data) - pos} unexplained bytes after FILE block')
    fat_off = blocks['FAT '][0]
    count = struct.unpack_from('<I', data, fat_off + 8)[0]
    if blocks['FAT '][1] != 12 + 16 * count:
        raise SdatError('FAT size mismatch')
    file_off, file_size = blocks['FILE']
    files = []
    for i in range(count):
        off, sz = struct.unpack_from('<II', data, fat_off + 12 + 16 * i)
        if sz and not (file_off + 16 <= off and off + sz <= file_off + file_size):
            raise SdatError(f'FAT entry {i} outside FILE block')
        files.append((off, sz))
    return {'blocks': blocks, 'files': files, 'n_files_field': struct.unpack_from('<I', data, file_off + 8)[0]}


def crc16(b: bytes) -> int:
    c = 0xFFFF
    for x in b:
        c ^= x
        for _ in range(8):
            c = (c >> 1) ^ 0x8408 if c & 1 else c >> 1
    return c ^ 0xFFFF


@dataclass
class WaveRecord:
    loop_start: int   # +0 (0 for the title track) - inferred
    samples: int      # +4: == .wave byte size for 8-bit tracks, 2*size-8 for the tri_* (4-bit) tracks
    chunk: int        # +8  0x4000
    chunk2: int       # +c  0x8000
    flags: int        # +10 u32: low byte 0x68..0x7f (volume?), byte 3 = 0 (8-bit) or 2 (4-bit)
    channel: int      # name[0]: 1 then 0 - inferred (two streams per file)
    name: str         # name[1:], e.g. '\\zelda_tit.wave'


def parse_datalink(data: bytes):
    magic, major, minor, n, size, crc = struct.unpack_from('<4sBBHIH', data, 0)
    if magic != b'DtLk' or (major, minor) != (1, 1):
        raise SdatError('bad DtLk header')
    if size != len(data):
        raise SdatError(f'size {size} != {len(data)}')
    if crc16(data[16 + 8 * n:]) != crc:
        raise SdatError('DtLk CRC mismatch')
    entries = [struct.unpack_from('<II', data, 16 + 8 * i) for i in range(n)]
    out, pos = [], 16 + 8 * n
    for off, sz in entries:
        if not 0 <= 16 + off - pos < 16:  # entries are 16-byte aligned; gap bytes are 00/ff filler
            raise SdatError('DtLk entries overlap or gap >= 16')
        out.append(data[16 + off:16 + off + sz])
        pos = 16 + off + sz
    if any(data[pos:]):
        raise SdatError('non-zero trailing bytes in DtLk')
    return {'entries': out, 'trailing_zero_bytes': len(data) - pos, 'waves': _wave_records(out[3])}


def _wave_records(blob: bytes):
    if len(blob) % 0x30:
        raise SdatError('DtLk wave table size not a multiple of 0x30')
    recs = []
    for i in range(0, len(blob), 0x30):
        a, b, c, d, f = struct.unpack_from('<5I', blob, i)
        name = blob[i + 0x15:i + 0x30].split(b'\0')[0].decode('ascii')
        recs.append(WaveRecord(a, b, c, d, f, blob[i + 0x14], name))
    return recs
