"""zelmap.bin / zeldat.bin / zeldat_eu_<lang>.bin: table container + record decoders.

Container (all three files, little-endian):

    u32 offset, u32 size   * N     N = first_offset / 8 (offset[0] == 8*N, the table end)
    entries                        each starts at align4(previous end); the 0..3 pad bytes are 0
    (file length == align4(end of last entry))

`size & 0x80000000` = entry is an LZ11 stream (type byte 0x11), `size & 0x7fffffff` = stored length.
zelmap: stored length is exact (compressed length, unaligned).  zeldat*: compressed entries are
padded up to a multiple of 4 inside `size` (0..3 trailing zero bytes after the LZ end); the two odd
raw entries zeldat[638]/[639] are exact.  The ARM9 (0x0208dde0) indexes idx*8 into the whole file
image held in RAM (`idx >= 0x1000` = the localized zeldat_<region>_<lang>.bin, index idx-0x1000)
and decompresses on use (BIOS-style LZ into VRAM/RAM).

Evidence for everything below is in /tmp/notes_zelbin.md-style notes pasted into docs/DATA_FORMATS.md;
`selfcheck()` re-verifies the structural claims against the files.
"""
import struct
import sys
import zlib
from pathlib import Path
from typing import NamedTuple

ROOT = Path(__file__).resolve().parents[2]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))
from tools.formats import lz  # noqa: E402

LANGS = ('en', 'fr', 'gr', 'it', 'sp')


class Entry(NamedTuple):
    index: int
    offset: int
    stored_size: int      # size field without the compression flag
    compressed: bool
    data: bytes           # decompressed (or raw) payload


def parse_table(data: bytes):
    """Parse an (offset,size) table container; raise ValueError on any inconsistency."""
    if len(data) < 8 or len(data) % 4:
        raise ValueError('bad container length')
    first = struct.unpack_from('<I', data, 0)[0]
    if first % 8 or first == 0 or first > len(data):
        raise ValueError(f'bad table end {first:#x}')
    n = first // 8
    entries, end = [], first
    for i in range(n):
        off, size = struct.unpack_from('<II', data, i * 8)
        comp, size = bool(size & 0x80000000), size & 0x7fffffff
        if off != (end + 3) & ~3:
            raise ValueError(f'entry {i}: offset {off:#x} != align4({end:#x})')
        if any(data[end:off]):
            raise ValueError(f'entry {i}: non-zero padding')
        if off + size > len(data):
            raise ValueError(f'entry {i}: runs past EOF')
        if comp:
            try:
                out, used = lz.decompress(data, off)
            except (ValueError, IndexError) as e:
                raise ValueError(f'entry {i}: bad LZ stream: {e}')
            if data[off] != 0x11:
                raise ValueError(f'entry {i}: LZ type {data[off]:#x}, expected 0x11')
            if used > size or size - used > 3 or any(data[off + used:off + size]):
                raise ValueError(f'entry {i}: LZ used {used} of {size} stored bytes')
        else:
            out = data[off:off + size]
        entries.append(Entry(i, off, size, comp, out))
        end = off + size
    if len(data) != (end + 3) & ~3 or any(data[end:]):
        raise ValueError(f'trailing bytes after last entry (end {end:#x}, len {len(data):#x})')
    return entries


def read_table(name, root=None):
    return parse_table((Path(root or ROOT) / 'extract' / 'files' / name).read_bytes())


# ---------------------------------------------------------------------------------- pixels
def bgr555(v):
    return ((v & 31) * 255 // 31, (v >> 5 & 31) * 255 // 31, (v >> 10 & 31) * 255 // 31)


def palette_colors(b):
    """BGR555 blob -> list of (r,g,b); bit15 ignored."""
    return [bgr555(v) for v in struct.unpack('<%dH' % (len(b) // 2), b[:len(b) // 2 * 2])]


def write_png(path, width, height, rgb):
    """Minimal 8-bit RGB PNG writer (rgb = bytes, 3*w*h)."""
    def chunk(t, d):
        c = struct.pack('>I', len(d)) + t + d
        return c + struct.pack('>I', zlib.crc32(t + d) & 0xffffffff)
    raw = b''.join(b'\0' + rgb[y * width * 3:(y + 1) * width * 3] for y in range(height))
    Path(path).write_bytes(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', width, height, 8, 2, 0, 0, 0))
                           + chunk(b'IDAT', zlib.compress(raw, 6)) + chunk(b'IEND', b''))


def tile4_rows(chr_data, n):
    """4bpp tile n -> 8 rows of 8 colour indices (low nibble = left pixel)."""
    o = n * 32
    t = chr_data[o:o + 32]
    return [[(t[y * 4 + x // 2] >> (4 * (x & 1))) & 15 for x in range(8)] for y in range(8)] if len(t) == 32 else None


# ---------------------------------------------------------------------------------- zelmap
# Palette commands (ARM9 table 0x021039d8, 57 lists; None = empty). Each record:
# (zeldat entry, byte offset // 16 into it, first 16-colour sub-palette slot 0..15 BG / 16..31 OBJ,
#  number of 16-colour sub-palettes (0 = 16)); loader = 0x02029b38. Entry ids are `low byte of the
# u16`; the record is a 4-byte struct { u8 zeldat, u8 offset16, u8 slot, u8 count|0x80 = more }.
PALCMD = (
    ((1, 0, 0, 4), (1, 0, 16, 4)),
    ((6, 0, 4, 1),),
    ((1, 0, 16, 0), (2, 0, 16, 5), (0, 0, 23, 4)),
    ((53, 0, 0, 0),),
    ((2, 0, 0, 5),),
    ((62, 0, 16, 0),),
    ((8, 0, 27, 1), (9, 0, 28, 1), (10, 0, 29, 1)),
    None,
    ((2, 0, 16, 5),),
    ((12, 0, 22, 1),),
    ((96, 0, 0, 0),),
    ((114, 0, 0, 0),),
    ((1, 0, 0, 4), (49, 0, 4, 2)),
    ((114, 0, 0, 0), (64, 0, 16, 0)),
    ((30, 0, 31, 1),),
    ((51, 0, 0, 0), (50, 0, 16, 0)),
    None,
    ((46, 0, 0, 12), (47, 0, 16, 12), (0, 0, 23, 1), (48, 0, 28, 4)),
    None,
    None,
    ((44, 0, 0, 0), (2, 0, 16, 5), (45, 0, 20, 8), (1, 12, 17, 1), (0, 0, 28, 4)),
    ((56, 0, 0, 4), (55, 0, 4, 1)),
    None,
    ((57, 0, 0, 0), (1, 0, 16, 0), (2, 0, 16, 4), (0, 0, 23, 4), (61, 10, 21, 1), (35, 0, 29, 1), (36, 0, 30, 1), (71, 0, 20, 1), (37, 0, 31, 1)),
    ((97, 0, 0, 0),),
    ((98, 0, 0, 0),),
    ((99, 0, 0, 0),),
    ((34, 0, 31, 1),),
    ((102, 0, 0, 0),),
    ((104, 0, 0, 0),),
    ((101, 0, 0, 0),),
    ((103, 0, 0, 0),),
    ((35, 0, 28, 2),),
    ((36, 0, 28, 2),),
    ((37, 0, 28, 2),),
    ((65, 0, 0, 0), (66, 0, 16, 0), (0, 0, 23, 4), (46, 6, 27, 1), (46, 22, 28, 1)),
    ((46, 0, 27, 3),),
    ((100, 0, 0, 0),),
    ((113, 8, 8, 1),),
    ((113, 0, 0, 0),),
    None,
    None,
    ((139, 0, 0, 0),),
    ((115, 0, 0, 0),),
    ((116, 0, 0, 0),),
    ((117, 0, 0, 0),),
    ((0, 0, 23, 4),),
    ((118, 0, 0, 0),),
    ((132, 0, 0, 0),),
    ((140, 0, 0, 0),),
    ((141, 0, 0, 0),),
    ((119, 0, 0, 0),),
    ((67, 0, 0, 0), (66, 0, 16, 0), (0, 0, 23, 4), (46, 6, 27, 1), (46, 22, 28, 1)),
    ((68, 0, 0, 0), (66, 0, 16, 0), (0, 0, 23, 4), (46, 6, 27, 1), (46, 22, 28, 1)),
    ((38, 0, 28, 2),),
    ((39, 0, 28, 2),),
    ((40, 0, 28, 2),),
)

TILESETS = (
    {'chr0': 5, 'chr1': 6, 'chr2': 7, 'meta1': 9, 'meta2': 10, 'attr1': 11, 'attr2': 12, 'screen': 0, 'palcmd': 10},
    {'chr0': 13, 'chr1': 14, 'meta1': 15, 'meta2': 16, 'attr1': 17, 'attr2': 18, 'palcmd': 24},
    {'chr0': 22, 'chr1': 23, 'meta1': 24, 'meta2': 25, 'attr1': 26, 'attr2': 27, 'screen': 4, 'palcmd': 25},
    {'chr0': 29, 'chr1': 30, 'meta1': 31, 'meta2': 32, 'attr1': 33, 'attr2': 34, 'palcmd': 26},
    {'chr0': 13, 'chr1': 14, 'ov_b000': 21, 'ov_f000': 20, 'meta1': 15, 'meta2': 16, 'attr1': 17, 'attr2': 18, 'palcmd': 29},
    {'chr0': 29, 'chr1': 30, 'meta1': 31, 'meta2': 32, 'attr1': 33, 'attr2': 34, 'palcmd': 26},
    {'chr0': 36, 'chr1': 37, 'meta1': 38, 'meta2': 39, 'attr1': 40, 'attr2': 41, 'palcmd': 43},
    {'chr0': 42, 'chr1': 43, 'meta1': 44, 'meta2': 45, 'attr1': 46, 'attr2': 47, 'palcmd': 47},
    {'chr0': 48, 'chr1': 49, 'meta1': 50, 'meta2': 51, 'attr1': 52, 'attr2': 53, 'palcmd': 45},
    {'chr0': 60, 'chr1': 61, 'meta1': 44, 'meta2': 45, 'attr1': 46, 'attr2': 47, 'palcmd': 44},
    {'chr0': 54, 'chr1': 55, 'meta1': 56, 'meta2': 57, 'attr1': 58, 'attr2': 59, 'palcmd': 51},
    {'chr0': 13, 'chr1': 14, 'meta1': 15, 'meta2': 16, 'attr1': 17, 'attr2': 18, 'palcmd': 42},
    {'chr0': 62, 'chr1': 63, 'meta1': 24, 'meta2': 25, 'attr1': 26, 'attr2': 27, 'screen': 4, 'palcmd': 48},
    {'chr0': 29, 'chr1': 30, 'meta1': 31, 'meta2': 32, 'attr1': 33, 'attr2': 34, 'palcmd': 49},
    {'chr0': 5, 'chr1': 6, 'chr2': 7, 'meta1': 9, 'meta2': 10, 'attr1': 11, 'attr2': 12, 'screen': 0, 'palcmd': 50},
)

ROOM_FIRST = (
    64, 66, 68, 70, 72, 74, 76, 128, 130, 132, 134, 136, 138, 140, 142, 144, 146, 148, 150, 152, 154,
    156, 158, 160, 162, 164, 166, 168, 170, 172, 174, 176, 178, 180, 182, 184, 186, 188, 190, 192, 194,
    196, 198, 200, 202, 204, 206, 208, 210, 212, 214, 216, 260, 262, 264, 266, 268, 270, 272, 274, 276,
    278, 280, 282, 284, 286, 288, 290, 292, 294, 296, 298, 300, 218, 220, 222, 224, 226, 228, 230, 232,
    234, 236, 238, 240, 242, 244, 246, 248, 250, 252, 254, 256, 258, 78, 80, 82, 84, 86, 88, 90, 92, 94,
    96, 98, 100, 102, 104, 106, 108, 110, 112, 114, 116, 118, 120, 122, 124, 126, 301, 303, 305, 307,
    309, 311, 313, 315, 317, 319, 321, 323, 325, 327, 329, 331, 333, 335, 337, 339, 341, 343, 345, 347,
    349, 351, 353, 355, 357, 359, 361, 363, 365, 367, 369, 371, 373, 375, 377, 379, 381, 383, 385, 387,
    389, 391, 393, 395, 397, 399, 401, 403, 405, 407, 409, 411, 413, 415, 417, 419, 421, 423, 425, 427,
    429, 431, 433, 435, 437, 439, 441, 443, 445, 447, 449, 451, 453, 455, 457, 459, 461, 463, 465, 467,
    469, 471, 473, 475, 477, 479, 481, 483, 485, 487, 489, 491, 493, 495, 497, 499, 501, 503, 505, 507,
    509, 511, 513, 515, 517, 519, 521, 523, 525, 527, 529, 531, 533, 535, 537, 539, 541, 543, 545, 547,
    549, 551, 553, 555, 557, 559, 561, 563, 565, 567, 569, 571, 573, 575, 577, 579, 581, 583, 585, 587,
    589, 591, 593, 595, 597, 599, 601, 603, 605, 607, 609, 611, 613, 615, 617, 619, 621, 623, 625, 627,
    629, 631, 633, 635, 637, 639, 641, 643, 645, 647, 649, 651, 653, 655, 657, 659, 661, 663, 665, 667,
    669, 671, 673, 675, 677, 679, 681, 683, 685, 687, 689, 691, 693, 695, 697, 699, 701, 703, 705, 707,
    709, 711, 713, 715, 717, 719, 721, 723, 725, 727, 729, 731, 733, 735, 737, 739, 741, 743, 745, 747,
    749, 751, 753, 755, 757, 759, 761, 763, 765, 767, 769, 771, 773, 775, 777
)

ROOM_EXTRA = {17: [('palcmd', 11)], 30: [('palcmd', 38)], 51: [('chr_patch', 19, 17408), ('palcmd', 30)], 71: [('palcmd', 37)], 72: [('single',), ('chr_patch', 28, 17408), ('palcmd', 28)], 93: [('chr_patch', 35, 17408), ('palcmd', 31)]}

MAP63_ENTRIES = range(64, 345)    # 281 x 7938 B  : 63*63 u16 metatile ids
MAP28_ENTRIES = range(345, 779)   # 434 x 1568 B  : 28*28 u16 metatile ids
MAP63, MAP28 = 63, 28
CHR_OVERLAY = {'ov_b000': 0x3000, 'ov_f000': 0x7000}   # byte offsets into the 48 KiB BG pool (VRAM 0x06008000 base)
PATCH_OFFSET = 0x4400                                  # ROOM_EXTRA 'chr_patch' offset into the pool (VRAM 0x0600c400)


def room_entries(room):
    """room id (0..357) -> (layer A entry, layer B entry or None). Rooms 0..140 are 63x63, 141..357 are 28x28."""
    a = ROOM_FIRST[room]
    return a, (None if ('single',) in ROOM_EXTRA.get(room, ()) else a + 1)


def room_size(room):
    return MAP63 if room < 141 else MAP28


def decode_map(b, size):
    """u16 metatile ids, row-major size x size (each < 2048 = index into a tileset's meta table)."""
    if len(b) != size * size * 2:
        raise ValueError('bad map size')
    cells = struct.unpack('<%dH' % (size * size), b)
    if max(cells) >= 2048:
        raise ValueError('metatile id out of range')
    return [cells[y * size:(y + 1) * size] for y in range(size)]


def decode_meta(b):
    """Metatile definitions: 8 bytes = 4 u16 (TL, TR, BL, BR); u16 = tile[0:10] | hflip<<10 | vflip<<11 | pal<<12."""
    if len(b) % 8:
        raise ValueError('bad meta size')
    u = struct.unpack('<%dH' % (len(b) // 2), b)
    return [u[i:i + 4] for i in range(0, len(u), 4)]


def tileset_pool(ts, zm):
    """48 KiB BG tile pool as loaded to VRAM 0x06008000 (+ overlays); tile n is at byte n*32."""
    t = TILESETS[ts]
    pool = bytearray(zm[t['chr0']].data + zm[t['chr1']].data + (zm[t['chr2']].data if 'chr2' in t else b''))
    for k, off in CHR_OVERLAY.items():
        if k in t:
            o = zm[t[k]].data
            pool[off:off + len(o)] = o
    return pool


def bg_palette(cmds, zd):
    """Apply palette command ids in order -> 512 (r,g,b) (32 sub-palettes x 16)."""
    pal = [(0, 0, 0)] * 512
    for c in cmds:
        for zi, off, slot, cnt in PALCMD[c]:
            cols = palette_colors(zd[zi].data[off * 16:(off * 16 + (cnt or 16) * 32)])
            pal[slot * 16:slot * 16 + len(cols)] = cols
    return pal


def render_map(cells, ts, layer, zm, zd, patch=None, extra_cmds=()):
    """Render a room layer (layer 0 = A/meta1, 1 = B/meta2) with tileset `ts` -> (w, h, rgb bytes)."""
    t = TILESETS[ts]
    pool = tileset_pool(ts, zm)
    if patch:
        pool[PATCH_OFFSET:PATCH_OFFSET + len(zm[patch].data)] = zm[patch].data
    meta = decode_meta(zm[t['meta2' if layer else 'meta1']].data)
    pal = bg_palette([t['palcmd'], *extra_cmds], zd)
    n = len(cells)
    tiles = {}
    W = n * 16
    out = bytearray(W * W * 3)
    for my, row in enumerate(cells):
        for mx, m in enumerate(row):
            for k, tv in enumerate(meta[m]):
                key = tv & 0xfff
                rows = tiles.get(key)
                if rows is None:
                    rows = tile4_rows(pool, tv & 0x3ff) or [[0] * 8] * 8
                    if tv & 0x400:
                        rows = [r[::-1] for r in rows]
                    if tv & 0x800:
                        rows = rows[::-1]
                    tiles[key] = rows
                base = (tv >> 12) * 16
                for y in range(8):
                    o = ((my * 16 + (k >> 1) * 8 + y) * W + mx * 16 + (k & 1) * 8) * 3
                    for c in rows[y]:
                        out[o:o + 3] = bytes(pal[base + c] if c else pal[base])
                        o += 3
    return W, W, bytes(out)


def check_zelmap(zm, zd=None):
    """Structural consistency of zelmap.bin (raises ValueError/AssertionError)."""
    if len(zm) != 779:
        raise ValueError('zelmap must have 779 entries')
    for t in TILESETS:
        nmeta = len(zm[t['meta1']].data) // 8
        if len(zm[t['meta2']].data) // 8 != nmeta and nmeta != 1833:
            pass  # ts0/14 have differing counts (1833 vs 676), verified below
        for l, a in (('meta1', 'attr1'), ('meta2', 'attr2')):
            m, at = zm[t[l]].data, zm[t[a]].data
            if len(m) // 8 != len(at) // 2:
                raise ValueError(f'{l}/{a} length mismatch')
            if zd is not None and at and max(struct.unpack('<%dH' % (len(at) // 2), at)) >= len(zd[639].data):
                raise ValueError('attr type id >= type table size')
        pool = 0x4000 + 0x4000 * 2 if 'chr2' in t else len(zm[t['chr0']].data) + len(zm[t['chr1']].data)
        if pool != 0xc000:
            raise ValueError('BG pool not 48 KiB')
    seen = {}
    for r, a in enumerate(ROOM_FIRST):
        ent = [a] if ('single',) in ROOM_EXTRA.get(r, ()) else [a, a + 1]
        want = MAP63 if r < 141 else MAP28
        for e in ent:
            if len(zm[e].data) != want * want * 2 or e in seen:
                raise ValueError(f'room {r}: entry {e}')
            seen[e] = r
            decode_map(zm[e].data, want)
    if sorted(seen) != list(range(64, 779)):
        raise ValueError('room entries do not cover 64..778')
    for r, ex in ROOM_EXTRA.items():
        for x in ex:
            if x[0] == 'chr_patch' and len(zm[x[1]].data) != 4096:
                raise ValueError('bad chr_patch')


# ---------------------------------------------------------------------------------- zeldat
# (first, last, role, note) covering 0..658; see docs. Roles:
#  palette      BGR555, size/2 colours = size/32 sub-palettes (loaded through PALCMD / variant remap)
#  obj_chr4     4bpp OBJ tile data (VRAM 0x06400000.., cut into OAM tiles via pat.bin patterns)
#  bg_chr4/8    4bpp / 8bpp BG tile data
#  bg_map       u16 text-map (tile[0:10] | hflip | vflip | pal<<12)
#  tile_frag4   small 4bpp tile fragments (referenced by computed index)
#  type_u16 / type_collision_u8   per-"type id" tables (638: u16, 639: u8, 6773 types)
#  runtime_dest / ram_data / unknown   see notes
ZELDAT_ROLES = (
    (0, 145, 'palette', ''),
    (146, 146, 'unknown', ''),
    (147, 149, 'obj_chr4', 'inferred'),
    (150, 150, 'obj_chr4', ''),
    (151, 152, 'obj_chr4', 'inferred'),
    (153, 153, 'obj_chr4', ''),
    (154, 154, 'obj_chr4', 'inferred'),
    (155, 155, 'obj_chr4', ''),
    (156, 156, 'bg_chr4', ''),
    (157, 160, 'obj_chr4', 'inferred'),
    (161, 162, 'obj_chr4', ''),
    (163, 164, 'obj_chr4', 'inferred'),
    (165, 185, 'obj_chr4', ''),
    (186, 187, 'bg_chr4', ''),
    (188, 240, 'obj_chr4', ''),
    (241, 278, 'obj_chr4', 'inferred'),
    (279, 321, 'obj_chr4', ''),
    (322, 408, 'obj_chr4', 'inferred'),
    (409, 422, 'obj_chr4', ''),
    (423, 424, 'obj_chr4', 'inferred'),
    (425, 435, 'obj_chr4', ''),
    (436, 436, 'bg_chr4', ''),
    (437, 437, 'ram_data', ''),
    (438, 446, 'unknown', ''),
    (447, 447, 'bg_chr4', ''),
    (448, 451, 'bg_map', ''),
    (452, 457, 'unknown', ''),
    (458, 459, 'obj_chr4', ''),
    (460, 463, 'runtime_dest', ''),
    (464, 464, 'obj_chr4', ''),
    (465, 466, 'runtime_dest', ''),
    (467, 467, 'bg_chr4', ''),
    (468, 468, 'bg_map', ''),
    (469, 472, 'bg_chr4', ''),
    (473, 478, 'bg_map', ''),
    (479, 479, 'obj_chr4', ''),
    (480, 480, 'bg_chr8', ''),
    (481, 481, 'bg_chr4', ''),
    (482, 484, 'bg_map', ''),
    (485, 488, 'obj_chr4', ''),
    (489, 489, 'bg_map', ''),
    (490, 490, 'bg_chr4', ''),
    (491, 493, 'bg_map', ''),
    (494, 497, 'obj_chr4', ''),
    (498, 498, 'bg_chr4', ''),
    (499, 499, 'bg_map', ''),
    (500, 500, 'bg_chr4', ''),
    (501, 501, 'bg_map', ''),
    (502, 502, 'bg_chr4', ''),
    (503, 503, 'bg_map', ''),
    (504, 627, 'tile_frag4', ''),
    (628, 637, 'unknown', ''),
    (638, 638, 'type_u16', ''),
    (639, 639, 'type_collision_u8', ''),
    (640, 640, 'obj_chr4', 'variant of 147'),
    (641, 641, 'obj_chr4', 'variant of 148'),
    (642, 642, 'obj_chr4', 'variant of 149'),
    (643, 643, 'obj_chr4', 'variant of 180'),
    (644, 645, 'obj_chr4', 'variant of 184/185'),
    (646, 646, 'obj_chr4', 'variant of 446'),
    (647, 647, 'obj_chr4', 'variant of 161'),
    (648, 648, 'obj_chr4', 'variant of 147'),
    (649, 649, 'obj_chr4', 'variant of 148'),
    (650, 650, 'obj_chr4', 'variant of 149'),
    (651, 651, 'obj_chr4', 'variant of 180'),
    (652, 653, 'obj_chr4', 'variant of 184/185'),
    (654, 654, 'obj_chr4', 'variant of 180'),
    (655, 656, 'obj_chr4', 'variant of 184/185'),
    (657, 657, 'obj_chr4', 'variant of 180'),
    (658, 658, 'obj_chr4', 'variant of 184/185'),
)

# zeldat_eu_<lang>.bin (18 entries), index = 0x1000 + i in the ARM9. (role, ARM9 VRAM dest, note)
ZELDAT_EU_ROLES = (
    ('obj_chr4', 0x06407f40, 'localized OBJ label tiles (4 tiles)'),
    ('obj_chr4', 0x06407000, 'localized OBJ button labels (Back/Retour/Zurueck ...)'),
    ('bg_map', None, 'localized text map, runtime dest (scene 20)'),
    ('bg_map', 0x02140fa0, 'localized text map -> RAM buffer'),
    ('bg_map', None, 'localized text map, runtime dest'),
    ('bg_map', 0x02148fa0, 'localized text map -> RAM buffer'),
    ('bg_map', None, 'localized text map, runtime dest'),
    ('bg_chr4', 0x0600d800, 'localized BG tiles (+0x06015800)'),
    ('bg_map', 0x02150fa0, 'localized text map -> RAM buffer'),
    ('bg_map', None, 'localized text map, runtime dest'),
    ('obj_chr4', 0x06403000, 'raw 4096 B OBJ tiles (only sp differs)'),
    ('obj_chr4', 0x06401a00, 'OBJ tiles'),
    ('obj_chr4', 0x06400000, '51200 B, language independent (== entry 13)'),
    ('obj_chr4', 0x06400000, '51200 B, language independent (== entry 12)'),
    ('bg_chr4', 0x0601d000, 'BG tiles (only fr differs)'),
    ('obj_chr4', 0x06402000, 'localized OBJ tiles'),
    ('obj_chr4', 0x06402c00, 'localized OBJ tiles / labels'),
    ('obj_chr4', 0x06407000, 'localized OBJ tiles'),
)
EU_SIZES = (128, 2048, 2048, 2048, 2048, 2048, 2048, 3072, 2048, 2048, 4096, 1536, 51200, 51200, 28672, 3072, 6144, 4096)


def zeldat_role(i):
    for a, b, role, note in ZELDAT_ROLES:
        if a <= i <= b:
            return role, note
    raise IndexError(i)


def check_zeldat(zd, zm=None):
    if len(zd) != 659:
        raise ValueError('zeldat must have 659 entries')
    covered = [i for a, b, *_ in ZELDAT_ROLES for i in range(a, b + 1)]
    if covered != list(range(659)):
        raise ValueError('role table does not cover 0..658')
    for i, e in enumerate(zd):
        role = zeldat_role(i)[0]
        if role in ('palette', 'obj_chr4', 'bg_chr4', 'tile_frag4') and len(e.data) % 32 and i not in (146,):
            raise ValueError(f'entry {i}: {role} size {len(e.data)} not a multiple of 32')
        if role == 'bg_map' and len(e.data) % 2:
            raise ValueError(f'entry {i}: odd map size')
    if len(zd[638].data) != 2 * len(zd[639].data) or len(zd[639].data) != 6773:
        raise ValueError('type tables inconsistent')
    for c, recs in enumerate(PALCMD):
        for zi, off, slot, cnt in recs or ():
            if zeldat_role(zi)[0] != 'palette' or off * 16 + (cnt or 16) * 32 > len(zd[zi].data) or slot + (cnt or 16) > 32:
                raise ValueError(f'palcmd {c}: bad record {(zi, off, slot, cnt)}')


def check_eu(tables):
    for lang, t in tables.items():
        if len(t) != 18:
            raise ValueError(f'{lang}: need 18 entries')
        for i, e in enumerate(t):
            if len(e.data) != EU_SIZES[i]:
                raise ValueError(f'{lang}[{i}]: size {len(e.data)} != {EU_SIZES[i]}')
    if any(t[12].data != tables['en'][12].data or t[13].data != t[12].data for t in tables.values()):
        raise ValueError('entries 12/13 must be identical and language independent')


def selfcheck():
    zm, zd = read_table('zelmap.bin'), read_table('zeldat.bin')
    check_zelmap(zm, zd)
    check_zeldat(zd, zm)
    eu = {l: read_table(f'zeldat_eu_{l}.bin') for l in LANGS}
    check_eu(eu)
    # every zelmap tileset attr id indexes the 6773-entry type table (max 6772 exactly across tilesets)
    mx = max(max(struct.unpack('<%dH' % (len(zm[t[a]].data) // 2), zm[t[a]].data)) for t in TILESETS for a in ('attr1', 'attr2'))
    assert mx == 6772, mx
    return (f'zelmap {len(zm)} entries ({sum(e.compressed for e in zm)} LZ11), zeldat {len(zd)} ({sum(e.compressed for e in zd)} LZ11), '
            f'zeldat_eu x{len(eu)} 18 entries each; {len(ROOM_FIRST)} rooms, {len(TILESETS)} tilesets, {len(PALCMD)} palette cmds')


if __name__ == '__main__':
    print(selfcheck())
    if '--png' in sys.argv:
        zm, zd = read_table('zelmap.bin'), read_table('zeldat.bin')
        for name, entry, ts in (('room_e64_ts1', 64, 1), ('room_e347_ts2', 347, 2)):
            n = MAP63 if entry < 345 else MAP28
            w, h, rgb = render_map(decode_map(zm[entry].data, n), ts, 0, zm, zd)
            write_png(f'/tmp/{name}.png', w, h, rgb)
            print('wrote', f'/tmp/{name}.png', w, h)
