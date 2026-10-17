"""Generic Nitro "binary file" container (NNS G2D NCLR/NCGR/NSCR/NCER/NANR, NFTR, ...) and the
`subtask*.cmp` offset-table container.

Nitro file:
    +0  4s  magic (stored reversed: 'RGCN' = NCGR, 'RLCN' = NCLR, 'RCSN' = NSCR, 'RECN' = NCER,
                   'RNAN' = NANR, 'RTFN' = NFTR)
    +4  u16 byte-order mark (0xfeff written LE => bytes ff fe)
    +6  u16 version (minor, major)  e.g. 0x0101
    +8  u32 file size
    +c  u16 header size (0x10)
    +e  u16 block count
    then blocks: 4s tag (reversed), u32 block size (incl. 8-byte header), payload.
The blocks must tile [header size, file size) exactly.
"""
import struct
from dataclasses import dataclass

from . import lz


class NitroError(ValueError):
    pass


KINDS = {b'RGCN': 'NCGR', b'RLCN': 'NCLR', b'RCSN': 'NSCR', b'RECN': 'NCER', b'RNAN': 'NANR', b'RTFN': 'NFTR'}


@dataclass
class Nitro:
    magic: bytes
    version: int
    blocks: list  # [(tag, payload bytes)]

    @property
    def kind(self):
        return KINDS.get(self.magic, self.magic.decode('ascii', 'replace'))


def parse(data: bytes, pad: int = 0) -> Nitro:
    """`pad` = number of trailing zero bytes tolerated after the size field (subtask entries are
    4-byte aligned)."""
    if len(data) < 16:
        raise NitroError('too short')
    magic, bom, ver, size, hdr, nblocks = struct.unpack_from('<4sHHIHH', data, 0)
    if bom != 0xFEFF:
        raise NitroError(f'bad BOM {bom:#x}')
    if not 0 <= len(data) - size <= pad or any(data[size:]):
        raise NitroError(f'file size field {size} != {len(data)}')
    data = data[:size]
    pos, blocks = hdr, []
    for _ in range(nblocks):
        tag, bsize = struct.unpack_from('<4sI', data, pos)
        if bsize < 8 or pos + bsize > len(data):
            raise NitroError(f'block {tag!r} size {bsize} out of range at {pos:#x}')
        blocks.append((tag, data[pos + 8:pos + bsize]))
        pos += bsize
    if pos != len(data):
        raise NitroError(f'{len(data) - pos} unexplained bytes after last block')
    return Nitro(magic, ver, blocks)


def split_offset_table(data: bytes):
    """`subtask*.cmp` payload: u32 offsets, first = table byte length, last = end of data.
    Returns the list of entry byte strings (len(table)-1 entries)."""
    first = struct.unpack_from('<I', data, 0)[0]
    if first % 4 or first < 8 or first > len(data):
        raise NitroError(f'bad first offset {first:#x}')
    offs = struct.unpack_from(f'<{first // 4}I', data, 0)
    if offs[-1] != len(data) or any(a > b for a, b in zip(offs, offs[1:])):
        raise NitroError('offset table not monotone / does not end at EOF')
    return [data[a:b] for a, b in zip(offs, offs[1:])]


def load_cmp(data: bytes):
    """Decompress a `subtask*.cmp` (LZ11) and split it; returns [Nitro]. The LZ stream must be
    consumed exactly (up to the 4-byte pad)."""
    raw, used = lz.decompress(data)
    if len(data) - used > 3 or any(data[used:]):
        raise NitroError(f'{len(data) - used} unexplained trailing bytes after LZ stream')
    out = [parse(e, pad=3) for e in split_offset_table(raw)]
    for n in out:
        validate(n)
    return out


def validate(n: Nitro):
    """Check the payload structure of NCGR / NCLR / NSCR against their own size fields.

    NCGR RAHC: u16 tilesY, u16 tilesX (0xffff = linear), u32 depth (3=4bpp, 4=8bpp), u32 pad,
               u32 mapping, u32 data_size, u32 data_offset(=0x18), data. data_size = tilesY*tilesX*(32|64).
    NCLR TTLP: u32 depth (3/4), u32 pad, u32 data_size, u32 data_offset(=0x10), BGR555 colours.
    NSCR NRCS: u16 width_px, u16 height_px, u32 mode, u32 data_size (= w*h/64*2), u16 map entries.
    """
    b = dict(n.blocks)
    if n.kind == 'NCGR':
        p = b[b'RAHC']
        ty, tx, depth, _, _, size, off = struct.unpack_from('<HHIIIII', p, 0)
        if off != 0x18 or len(p) != 0x18 + size or (ty != 0xFFFF and size != ty * tx * (32 if depth == 3 else 64)):
            raise NitroError('NCGR size fields inconsistent')
    elif n.kind == 'NCLR':
        p = b[b'TTLP']
        _, _, size, off = struct.unpack_from('<IIII', p, 0)
        if off != 0x10 or len(p) != 0x10 + size:
            raise NitroError('NCLR size fields inconsistent')
    elif n.kind == 'NSCR':
        p = b[b'NRCS']
        w, h, _, size = struct.unpack_from('<HHII', p, 0)
        if len(p) != 12 + size or size != w * h // 64 * 2:
            raise NitroError('NSCR size fields inconsistent')
