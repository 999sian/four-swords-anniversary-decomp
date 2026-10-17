"""pat.bin: DS OBJ (sprite) "pattern" tables of Four Swords Anniversary Edition.

Layout (all little-endian, all pointers are ABSOLUTE FILE OFFSETS; the game adds
them to the load address of the whole file, buffer pointer at 0x02171e1c):

  0x0000  u32 table[N]      N = table[0] / 4 (183). table[i] = file offset of
                            pointer array i. table[0] == 4*N, strictly ascending.
  ....    array i           u32 ptr[]; arrays 0..N-2 span table[i]..table[i+1]
                            (length implicit in the table); the last array has 9
                            pointers and ends at the first zero word.
  ....    zero padding      up to pool_start (0x43ff, only 1 byte below the 0x4400
                            boundary; byte 0x43ff is already the first record).
  pool    record*           u8 count; count * 5-byte item. Byte-aligned, no gaps,
                            deduplicated, ordered by first reference.
  tail    0xff * (0..3)     pads the file to a multiple of 4.
Item (5 bytes): s8 x, s8 y, u8 flags, u8 tile, u8 pal.
  flags: bits0-1 tile bits 8-9, bit2 H-flip, bit3 V-flip, bits4-5 OBJ size,
         bits6-7 OBJ shape (NDS OAM attr0[15:14] / attr1[15:14]).
  pal:   bit7 = override palette with bits0-3 (else 0); bits4-6 always 0.
"""
import struct
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

# (width, height) in pixels, indexed [shape][size]; from ARM9 tables 0x02117fd0/4
_A, _B, _SQ = (16, 32, 32, 64), (8, 8, 16, 32), (8, 16, 32, 64)
OBJ_SIZES = (
    tuple((s, s) for s in _SQ),       # shape 0 square
    tuple(zip(_A, _B)),               # shape 1 wide
    tuple(zip(_B, _A)),               # shape 2 tall
)


@dataclass
class Item:
    x: int
    y: int
    flags: int
    tile: int
    pal: int

    @property
    def tile_hi(self): return self.flags & 3
    @property
    def hflip(self): return bool(self.flags & 4)
    @property
    def vflip(self): return bool(self.flags & 8)
    @property
    def size(self): return (self.flags >> 4) & 3
    @property
    def shape(self): return self.flags >> 6
    @property
    def pal_override(self): return bool(self.pal & 0x80)
    @property
    def palette(self): return self.pal & 0xF
    @property
    def size_px(self): return OBJ_SIZES[self.shape][self.size]

    def pack(self): return struct.pack('<bbBBB', self.x, self.y, self.flags, self.tile, self.pal)


@dataclass
class Record:
    items: list

    def pack(self): return bytes([len(self.items)]) + b''.join(i.pack() for i in self.items)


@dataclass
class PatBin:
    entries: list                 # entries[i] = list of indices into records
    records: list                 # pool order
    pool_start: int
    tail: bytes = b''
    table_size: int = 0

    def pack(self):
        n = len(self.entries)
        offs, o = [], 4 * n
        for e in self.entries:
            offs.append(o)
            o += 4 * len(e)
        if o > self.pool_start:
            raise ValueError('arrays overrun pool_start')
        rec_off, p = [], self.pool_start
        for r in self.records:
            rec_off.append(p)
            p += 1 + 5 * len(r.items)
        out = bytearray(struct.pack('<%dI' % n, *offs))
        for e in self.entries:
            out += struct.pack('<%dI' % len(e), *[rec_off[i] for i in e])
        out += bytes(self.pool_start - len(out))
        for r in self.records:
            out += r.pack()
        return bytes(out) + self.tail


def _shape_ok(it):
    if it.shape == 3:
        raise ValueError('OBJ shape 3 is prohibited')
    if it.pal & 0x70 or (not it.pal_override and it.pal):
        raise ValueError('unexpected pal byte %#x' % it.pal)


def parse(d):
    d = bytes(d)
    if len(d) < 8 or len(d) % 4:
        raise ValueError('bad size')
    first = struct.unpack_from('<I', d, 0)[0]
    if first % 4 or first < 4 or first > len(d):
        raise ValueError('bad table size')
    n = first // 4
    t = list(struct.unpack_from('<%dI' % n, d, 0))
    if any(a >= b for a, b in zip(t, t[1:])) or t[-1] + 4 > len(d):
        raise ValueError('offset table not ascending')
    # pointer arrays
    arrays = []
    for i in range(n - 1):
        arrays.append(list(struct.unpack_from('<%dI' % ((t[i + 1] - t[i]) // 4), d, t[i])))
    last, o = [], t[-1]
    while o + 4 <= len(d):
        v = struct.unpack_from('<I', d, o)[0]
        if v == 0:
            break
        last.append(v)
        o += 4
    arrays.append(last)
    if any(0 in a for a in arrays) or not all(arrays):
        raise ValueError('zero/empty pointer array')
    pool_start = min(min(a) for a in arrays)
    if any(d[o:pool_start]):
        raise ValueError('non-zero padding before pool')
    if pool_start < o:
        raise ValueError('pool overlaps arrays')
    # pool: sequential records, must tile the region exactly
    records, starts, p = [], {}, pool_start
    while p < len(d):
        c = d[p]
        end = p + 1 + 5 * c
        if end > len(d):
            break                       # remaining bytes = tail
        items = []
        for k in range(c):
            it = Item(*struct.unpack_from('<bbBBB', d, p + 1 + 5 * k))
            _shape_ok(it)
            items.append(it)
        starts[p] = len(records)
        records.append(Record(items))
        p = end
    tail = d[p:]
    if len(tail) > 3 or tail.strip(b'\xff'):
        raise ValueError('unexplained trailing bytes %r' % tail)
    for a in arrays:
        for v in a:
            if v not in starts:
                raise ValueError('pointer %#x is not a record start' % v)
    if {v for a in arrays for v in a} != set(starts):
        raise ValueError('unreferenced record in pool')
    pb = PatBin([[starts[v] for v in a] for a in arrays], records, pool_start, bytes(tail), n)
    if pb.pack() != d:
        raise ValueError('round-trip mismatch')
    # first-reference ordering (pool is emitted in order of first use)
    seen = []
    for e in pb.entries:
        for i in e:
            if i not in seen:
                seen.append(i)
    if seen != list(range(len(records))):
        raise ValueError('pool not in first-use order')
    return pb


def selfcheck():
    d = (Path(ROOT) / 'extract/files/pat.bin').read_bytes()
    pb = parse(d)
    assert pb.pack() == d
    assert len(pb.entries) == 183 and len(pb.entries[182]) == 9
    assert len(pb.records) == 2659 and pb.pool_start == 0x43ff and pb.tail == b'\xff\xff\xff'
    assert sum(len(e) for e in pb.entries) > 0
    return len(pb.entries), len(pb.records), sum(len(r.items) for r in pb.records)


if __name__ == '__main__':
    print(selfcheck())
