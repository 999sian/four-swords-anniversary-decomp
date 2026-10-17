"""Nintendo "Digital Manual" (ntmv::m2d) formats: NTLI, NTMC, NTPG and the NTTF texture.

All facts were read from the data and from the ARM9 loaders (0x020b4f00 NTPG, 0x020b8cbc NTMC,
0x020bf09c NTLI, 0x020b7578..0x020b76bc texel pickers, 0x020b5318 pane factory); see the
"ARM9:" notes below. Text marked [INFERENCE] is not proven by a loader.

Container (NTLI / NTMC / NTPG share it) - all little-endian:
    +0  char[4] magic   "NTLI" | "NTMC" | "NTPG" (the ARM9 compares it as a big-endian u32)
    +4  u16 bom         0xfeff   (bytes ff fe)
    +6  u16 version     0x0200   (bytes 00 02; ARM9 requires major=2, minor=0)
    +8  u32 file_size   == len(file)
    +12 u16 header_size 0x10
    +14 u16 nblocks
    +16 blocks, back to back to EOF:  char[4] tag, u32 size (incl. this 8 byte header), payload.
        The tag is the reversed-looking fourcc listed below (e.g. "nap1", the ARM9 compares BE).
        Every block size is a multiple of 4.

Blocks
    nap1  ASCII string pool  : u32 count, u32 off[count+1], strings.  off is relative to block+12
          (i.e. to the end of `count`), off[0] == 4*(count+1), off[count] == end of last NUL
          (block may be zero padded to 4).  NTPG: nttf texture names; NTMC: page names.
    txp1  UTF-16LE string pool: same layout, strings are NUL terminated, no padding needed.
    txl1  (NTPG only) u16 count, u16 pad(0), count * {u16 nap1 index, u16 0}.  Texture list;
          the ResourceAccessor loads "<base>/nttf/<name>".  Index in this list = "texture index".
    pag1  (NTPG) s16 width, s16 height, u16 colour (BGR555 background), u16 title txp1 index.
    pan1  (NTPG) root pane:   s16 x, s16 y, u16 w, u16 h
    pas1  (NTPG) u32 nchildren: the next nchildren panes are children of the previous pane
    pae1  (NTPG) (empty)   closes the innermost pas1
    pic1  (NTPG) pane header (8 bytes as pan1), u16 texture index, u8 flip mode, u8 pad(0)
    wnd1  (NTPG) pane header, u16 fill (BGR555 | 0x8000; bit15 clear = no fill), u8 n (0,1 or 4),
          u8 pad, n * {u16 texture index, u8 flip mode, u8 pad}
    txt1  (NTPG) pane header, u16 txp1 index, u16 nlines, s16 font_w, s16 font_h, s16 spacing,
          s16 line_gap, u16 colour, u8 align, u8 line_align, s16 margin_l, margin_r, margin_t,
          margin_b, then nlines * {s16 width, s16 height, s16 y_off, u16 nbytes}
    mtc1  (NTMC) u16 count, u16 pad, count*{u16 page nap (0xffff=none), u16 title txp,
          u16 short title txp, u16 nchild, u16 first child nap, u16 first child txp}
    mtl1  (NTLI) u16 count, u16 pad, count * 2 chars (language code, first char = second byte)

NTTF texture (arc/nttf/*, gpArc/nttf/*, data/nttf/wallpaper == data/texture/wallpaper.bnttf):
    +0 u16 width, +2 u16 height, +4 u8 format (4 = 8 bit indexed, 7 = 16 bit direct BGR555),
    +5 u8 flag (format 4: 1 = palette index 0 is transparent), +6 u16 palette entries (format 4),
    +8 8 zero bytes; then (format 4) BGR555 palette[ncol], then width*height u8 indices, row major,
    top row first, stride = width.  Format 7: width*height u16 directly.  No padding.
    ARM9: 0x020b75f0 Palette256TexelPicker, 0x020b7578 DirectTexelPicker, 0x020b7528 chooses by
    the format byte.  Format 7 never occurs in the shipped files.
"""
import os
import struct
import zlib
from dataclasses import dataclass, field

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))


class NtError(ValueError):
    pass


def _err(msg, *a):
    raise NtError(msg % a if a else msg)


_HDR = struct.Struct('<4sHHIHH')


def split_blocks(data, magic):
    """Validate the common header; return [(tag, payload)] (payload excludes the 8 byte block header)."""
    if len(data) < 16:
        _err('%s: truncated', magic)
    mg, bom, ver, size, hs, nb = _HDR.unpack_from(data, 0)
    if mg != magic.encode():
        _err('bad magic %r, expected %s', mg, magic)
    if bom != 0xFEFF or ver != 0x0200 or hs != 16:
        _err('%s: bad bom/version/header size %#x %#x %d', magic, bom, ver, hs)
    if size != len(data):
        _err('%s: size field %d != file size %d', magic, size, len(data))
    p, out = 16, []
    for _ in range(nb):
        if p + 8 > len(data):
            _err('%s: block header past EOF', magic)
        tag, bs = struct.unpack_from('<4sI', data, p)
        if bs < 8 or bs % 4 or p + bs > len(data):
            _err('%s: bad block %r size %d at %#x', magic, tag, bs, p)
        out.append((tag.decode('ascii'), data[p + 8:p + bs]))
        p += bs
    if p != len(data):
        _err('%s: %d unexplained trailing bytes', magic, len(data) - p)
    return out


def parse_pool(payload, wide):
    """nap1 (wide=False, ASCII) / txp1 (wide=True, UTF-16LE) string pool payload -> [str]."""
    if len(payload) < 8:
        _err('string pool too small')
    n = struct.unpack_from('<I', payload, 0)[0]
    if 4 + 4 * (n + 1) > len(payload):
        _err('string pool: offset table past end')
    off = struct.unpack_from('<%dI' % (n + 1), payload, 4)
    body = payload[4:]
    end = off[n]
    if off[0] != 4 * (n + 1) or end > len(body) or len(body) - end > 3 or any(body[end:]):
        _err('string pool: bad first/last offset or trailing bytes')
    unit = 2 if wide else 1
    out = []
    for i in range(n):
        a, b = off[i], off[i + 1]
        s = body[a:b]
        if b < a or len(s) < unit or len(s) % unit or any(s[-unit:]) or (wide and a % 2):
            _err('string pool: bad string %d', i)
        s = s[:-unit]
        out.append(s.decode('utf-16-le') if wide else s.decode('ascii'))
    return out


# ------------------------------------------------------------------------------ NTLI / NTMC
def parse_ntli(data):
    """-> ['en', 'fr', 'es', 'it', 'de'] (order = language index)."""
    bl = split_blocks(data, 'NTLI')
    if [t for t, _ in bl] != ['mtl1']:
        _err('NTLI: expected exactly one mtl1 block')
    p = bl[0][1]
    n = struct.unpack_from('<H', p, 0)[0]
    if p[2:4] != b'\0\0' or len(p) != (4 + 2 * n + 3) // 4 * 4 or any(p[4 + 2 * n:]):
        _err('NTLI: bad mtl1 size')
    return [chr(p[4 + 2 * i + 1]) + chr(p[4 + 2 * i]) for i in range(n)]


@dataclass
class TocEntry:
    page: object      # page name (file arc/ntpg/<lang>/<page>) or None (section has no page of its own)
    title: str
    short: str        # second string (identical to title in every shipped file)
    children: list    # [(page name, title)]


def parse_ntmc(data):
    """-> list[TocEntry]; the top-level table of contents of one language."""
    bl = split_blocks(data, 'NTMC')
    if [t for t, _ in bl] != ['nap1', 'txp1', 'mtc1']:
        _err('NTMC: unexpected block order')
    names, texts = parse_pool(bl[0][1], False), parse_pool(bl[1][1], True)
    p = bl[2][1]
    n = struct.unpack_from('<H', p, 0)[0]
    if p[2:4] != b'\0\0' or len(p) != 4 + 12 * n:
        _err('NTMC: bad mtc1 size')

    def nm(i):
        if i == 0xFFFF:
            return None
        if i >= len(names):
            _err('NTMC: page name index %d out of range', i)
        return names[i]

    def tx(i):
        if i >= len(texts):
            _err('NTMC: text index %d out of range', i)
        return texts[i]

    out = []
    for i in range(n):
        pg, t1, t2, nc, cn, ct = struct.unpack_from('<6H', p, 4 + 12 * i)
        out.append(TocEntry(nm(pg), tx(t1), tx(t2), [(nm(cn + k), tx(ct + k)) for k in range(nc) if cn + k != 0xFFFF]))
    return out


# ------------------------------------------------------------------------------ NTPG
@dataclass
class Pane:
    kind: str          # pan1 | pic1 | wnd1 | txt1
    x: int
    y: int
    w: int
    h: int
    children: list = field(default_factory=list)


@dataclass
class Picture(Pane):
    tex: int = 0       # index into Page.textures
    mode: int = 0      # flip mode, see FLIP_MODES


@dataclass
class Window(Pane):
    fill: int = 0      # BGR555|0x8000, or 0 for no fill
    frames: list = field(default_factory=list)   # [(texture index, flip mode)]: 0, 1 or 4 entries


@dataclass
class TextBox(Pane):
    text_index: int = 0
    text: str = ''
    font_w: int = 0
    font_h: int = 0       # 12 / 16 / 21: selects the small / medium / large font (ARM9 0x020b70c0)
    spacing: int = 0      # extra advance between glyphs  [INFERENCE from 0x020b6b3c]
    line_gap: int = 0     # added to every line height after the first (0x020b6cc4)
    color: int = 0        # BGR555
    align: int = 0        # low nibble: horizontal (0 left,1 centre,2 right); high nibble: vertical (0 top,1 mid,2 bottom)
    line_align: int = 0   # &3: 0 = as `align`, 1 left, 2 centre, 3 right
    margins: tuple = (0, 0, 0, 0)   # left, right, top, bottom
    lines: list = field(default_factory=list)   # [(width, height, y_off, nbytes)] pre-wrapped lines, nbytes of UTF-16 text


@dataclass
class Page:
    width: int
    height: int
    color: int
    title: str
    textures: list         # nttf names in texture-index order
    root: Pane
    strings: list          # txp1 pool
    names: list            # nap1 pool


# flip modes: ARM9 table at 0x02126c4c, 5 bytes {origin_x, origin_y, step_x, step_y, swap_axes}
FLIP_MODES = {0: 'none', 1: 'flip x', 2: 'flip y', 3: 'transpose + flip y', 4: 'flip x+y', 5: 'transpose + flip x'}


def _pane_header(p):
    return struct.unpack_from('<hhHH', p, 0)


def parse_ntpg(data):
    bl = split_blocks(data, 'NTPG')
    tags = [t for t, _ in bl]
    if tags[:2] != ['nap1', 'txp1'] or tags.count('pag1') != 1 or tags.count('txl1') > 1:
        _err('NTPG: unexpected block layout')
    names = parse_pool(bl[0][1], False)
    strings = parse_pool(bl[1][1], True)
    textures, page, root, stack, last = [], None, None, [], None
    ntex = 0
    for tag, p in bl[2:]:
        if tag == 'txl1':
            n = struct.unpack_from('<H', p, 0)[0]
            if p[2:4] != b'\0\0' or len(p) != 4 + 4 * n:
                _err('NTPG: bad txl1')
            for i in range(n):
                idx, z = struct.unpack_from('<HH', p, 4 + 4 * i)
                if idx >= len(names) or z:
                    _err('NTPG: bad txl1 entry %d', i)
                textures.append(names[idx])
            ntex = n
        elif tag == 'pag1':
            if len(p) != 8:
                _err('NTPG: bad pag1')
            page = struct.unpack('<hhHH', p)
            if page[3] >= len(strings):
                _err('NTPG: title index out of range')
        elif tag in ('pan1', 'pic1', 'wnd1', 'txt1'):
            x, y, w, h = _pane_header(p)
            if tag == 'pan1':
                if len(p) != 8:
                    _err('NTPG: bad pan1')
                pane = Pane(tag, x, y, w, h)
            elif tag == 'pic1':
                tex, mode, pad = struct.unpack_from('<HBB', p, 8)
                if len(p) != 12 or tex >= ntex or mode not in FLIP_MODES or pad:
                    _err('NTPG: bad pic1')
                pane = Picture(tag, x, y, w, h, tex=tex, mode=mode)
            elif tag == 'wnd1':
                fill, n, pad = struct.unpack_from('<HBB', p, 8)
                if len(p) != 12 + 4 * n or n not in (0, 1, 4) or pad or (fill and not fill & 0x8000):
                    _err('NTPG: bad wnd1')
                fr = []
                for i in range(n):
                    tex, mode, pad = struct.unpack_from('<HBB', p, 12 + 4 * i)
                    if tex >= ntex or mode not in FLIP_MODES or pad:
                        _err('NTPG: bad wnd1 frame')
                    fr.append((tex, mode))
                pane = Window(tag, x, y, w, h, fill=fill, frames=fr)
            else:
                pane = _parse_txt(p, x, y, w, h, strings)
            if last is None and root is None:
                root = pane
            elif not stack:
                _err('NTPG: pane outside the root pane')
            else:
                stack[-1][1].children.append(pane)
                stack[-1][2] -= 1
                if stack[-1][2] < 0:
                    _err('NTPG: more children than pas1 announced')
            last = pane
        elif tag == 'pas1':
            if len(p) != 4 or last is None:
                _err('NTPG: bad pas1')
            stack.append([last, last, struct.unpack('<I', p)[0]])
        elif tag == 'pae1':
            if p or not stack or stack[-1][2]:
                _err('NTPG: bad pae1 (children count mismatch)')
            stack.pop()
        else:
            _err('NTPG: unknown block %s', tag)
    if stack or page is None or root is None:
        _err('NTPG: unbalanced pas1/pae1 or missing pag1/pan1')
    return Page(page[0], page[1], page[2], strings[page[3]], textures, root, strings, names)


def _parse_txt(p, x, y, w, h, strings):
    (ti, nl, fw, fh, sp, lg, col, al, la, ml, mr, mt, mb) = struct.unpack_from('<HHhhhhHBBhhhh', p, 8)
    if len(p) != 32 + 8 * nl or ti >= len(strings) or la > 3:
        _err('NTPG: bad txt1')
    text = strings[ti]
    lines = [struct.unpack_from('<hhhH', p, 32 + 8 * i) for i in range(nl)]
    if sum(l[3] for l in lines) != len(text.encode('utf-16-le')):
        _err('NTPG: txt1 line byte counts (%d) != text length (%d)', sum(l[3] for l in lines), len(text.encode('utf-16-le')))
    return TextBox('txt1', x, y, w, h, text_index=ti, text=text, font_w=fw, font_h=fh, spacing=sp, line_gap=lg, color=col,
                   align=al, line_align=la, margins=(ml, mr, mt, mb), lines=lines)


def control_codes(text):
    """Split a txt1 string into ('ch', str) and ('color', bgr555) / ('image', texture index) /
    ('advance', px) items.  Codes (ARM9 0x020b69f4): U+0001 U+0004 n = draw texture n-1 of the
    page at the cursor; U+0002 U+0004 c = set colour c (bit 15 set); U+0003 U+0004 dx = move
    cursor right dx pixels.  U+0000 ends the text, U+000A ends the line."""
    u = [ord(c) for c in text]
    out, i = [], 0
    while i < len(u):
        c = u[i]
        if c in (1, 2, 3):
            if i + 2 >= len(u) or u[i + 1] != 4:
                _err('bad control sequence %d', c)
            arg = u[i + 2]
            out.append(('image', arg - 1) if c == 1 else ('color', arg & 0x7FFF) if c == 2 else ('advance', arg))
            i += 3
        elif c == 0 or c < 0x20 and c != 10:
            _err('unexpected control character %d', c)
        else:
            out.append(('ch', chr(c)))
            i += 1
    return out


# ------------------------------------------------------------------------------ NTTF
@dataclass
class Nttf:
    width: int
    height: int
    fmt: int
    transparent0: bool
    palette: list      # BGR555 values (format 4) or []
    pixels: bytes      # format 4: width*height indices; format 7: width*height little-endian u16

    def rgba(self):
        """-> bytes RGBA, row-major.  Format 4: alpha 0 for index 0 when transparent0; format 7 alpha from bit 15
        [INFERENCE: DirectTexelPicker returns the raw u16, whose bit 15 is the framebuffer 'opaque' bit]."""
        out = bytearray()
        pal = [bgr555(c) for c in self.palette]
        if self.fmt == 4:
            for v in self.pixels:
                r, g, b = pal[v]
                out += bytes((r, g, b, 0 if (v == 0 and self.transparent0) else 255))
        else:
            for i in range(0, len(self.pixels), 2):
                c = self.pixels[i] | self.pixels[i + 1] << 8
                out += bytes(bgr555(c) + (255 if c & 0x8000 else 0,))
        return bytes(out)


def bgr555(c):
    return tuple((c >> s & 31) * 255 // 31 for s in (0, 5, 10))


def parse_nttf(data):
    if len(data) < 16:
        _err('nttf: truncated')
    w, h, fmt, flag, nc = struct.unpack_from('<HHBBH', data, 0)
    if any(data[8:16]):
        _err('nttf: non-zero reserved header bytes')
    if fmt == 4:
        if flag > 1 or not 0 < nc <= 256 or len(data) != 16 + 2 * nc + w * h:
            _err('nttf: bad format-4 header/size (w=%d h=%d ncol=%d flag=%d len=%d)', w, h, nc, flag, len(data))
        pal = list(struct.unpack_from('<%dH' % nc, data, 16))
        px = data[16 + 2 * nc:]
        if max(px, default=0) >= nc or any(c & 0x8000 for c in pal):
            _err('nttf: pixel index outside palette / palette bit 15 set')
        return Nttf(w, h, fmt, bool(flag), pal, px)
    if fmt == 7:
        if flag or nc or len(data) != 16 + 2 * w * h:
            _err('nttf: bad format-7 header/size')
        return Nttf(w, h, fmt, False, [], data[16:])
    _err('nttf: unknown format %d', fmt)


# ------------------------------------------------------------------------------ PNG + rendering (proof tools)
def write_png(path, w, h, rgba):
    """Minimal RGBA PNG writer."""
    raw = b''.join(b'\0' + rgba[y * w * 4:(y + 1) * w * 4] for y in range(h))

    def chunk(t, d):
        c = struct.pack('>I', len(d)) + t + d
        return c + struct.pack('>I', zlib.crc32(t + d))

    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0)) +
                chunk(b'IDAT', zlib.compress(raw, 9)) + chunk(b'IEND', b''))


class Nftr:
    """Minimal NFTR reader (1/2 bpp glyphs, rotation 0) used only to draw text for the page proof."""

    def __init__(self, data):
        p = 16
        self.map = {}
        while p < len(data):
            tag, sz = struct.unpack_from('<4sI', data, p)
            b = data[p + 8:p + sz]
            if tag == b'FNIF':
                self.default = struct.unpack_from('<H', b, 2)[0]
            elif tag == b'PLGC':
                self.cw, self.ch, self.csize, self.base, self.maxw, self.bpp, self.rot = (
                    b[0], b[1], struct.unpack_from('<H', b, 2)[0], b[4], b[5], b[6], b[7])
                self.glyphs = b[8:]
            elif tag == b'HDWC':
                self.first, self.last = struct.unpack_from('<HH', b, 0)
                self.widths = b[8:]
            elif tag == b'PAMC':
                a, z, ty, _, nxt = struct.unpack_from('<HHHHI', b, 0)
                if ty == 0:
                    g = struct.unpack_from('<H', b, 12)[0]
                    for c in range(a, z + 1):
                        self.map[c] = g + c - a
                elif ty == 1:
                    for c in range(a, z + 1):
                        g = struct.unpack_from('<H', b, 12 + 2 * (c - a))[0]
                        if g != 0xFFFF:
                            self.map[c] = g
                elif ty == 2:
                    n = struct.unpack_from('<H', b, 12)[0]
                    for i in range(n):
                        c, g = struct.unpack_from('<HH', b, 14 + 4 * i)
                        self.map[c] = g
            p += sz

    def glyph(self, ch):
        g = self.map.get(ord(ch), self.default)
        left, gw, adv = struct.unpack_from('<bBb', self.widths, 3 * g)
        bits = self.glyphs[g * self.csize:(g + 1) * self.csize]
        rows = []
        n = 0
        mask = (1 << self.bpp) - 1
        for y in range(self.ch):
            row = []
            for x in range(self.cw):
                v = 0
                for _ in range(self.bpp):
                    v = v << 1 | (bits[n >> 3] >> (7 - (n & 7)) & 1)
                    n += 1
                row.append(v * 255 // mask)
            rows.append(row)
        return left, adv, rows


def render_page(page, textures, font=None):
    """Draw a parsed page (background, windows, pictures, text) -> (w, h, rgba).
    `textures` maps nttf name -> Nttf.  Window frame strips follow the clamp-sampling reading of ARM9
    0x020b5ec4/0x020b6158/0x020b786c [INFERENCE]; text uses `font` (an Nftr, 12 px) for every font size."""
    W, H = page.width, page.height
    img = bytearray(W * H * 4)
    r, g, b = bgr555(page.color)
    for i in range(W * H):
        img[4 * i:4 * i + 4] = bytes((r, g, b, 255))
    rgba = {}

    def tex(i):
        n = page.textures[i]
        if n not in rgba:
            rgba[n] = (textures[n], textures[n].rgba())
        return rgba[n]

    def put(x, y, c):
        if 0 <= x < W and 0 <= y < H and c[3]:
            img[4 * (y * W + x):4 * (y * W + x) + 3] = bytes(c[:3])

    def blit(ti, mode, x0, y0, sw, sh):
        """Fill the rect (x0,y0,sw,sh) from texture ti sampled with origin/step of flip `mode`, clamped."""
        t, px = tex(ti)
        tw, th = t.width, t.height
        ox, oy, sx, sy, swap = _MODES[mode]
        for dy in range(sh):
            for dx in range(sw):
                a, c = (dy, dx) if swap else (dx, dy)
                u = min(max(ox * (tw - 1) + sx * a, 0), tw - 1)
                v = min(max(oy * (th - 1) + sy * c, 0), th - 1)
                put(x0 + dx, y0 + dy, px[4 * (v * tw + u):4 * (v * tw + u) + 4])

    def draw(p, ax, ay):
        x, y = ax + p.x, ay + p.y
        if p.kind == 'pic1':
            t = textures[page.textures[p.tex]]
            blit(p.tex, p.mode, x, y, p.w, p.h)
        elif p.kind == 'wnd1':
            n = len(p.frames)
            if n == 4:
                top, right, left, bot = (textures[page.textures[f[0]]] for f in p.frames)
                il, ir, it, ib = left.width, right.width, top.height, bot.height
            elif n == 1:
                t = textures[page.textures[p.frames[0][0]]]
                il = ir = t.width
                it = ib = t.height
            else:
                il = ir = it = ib = 0
            if p.fill:
                c = bgr555(p.fill & 0x7FFF) + (255,)
                for yy in range(y + it, y + p.h - ib):
                    for xx in range(x + il, x + p.w - ir):
                        put(xx, yy, c)
            if n == 4:
                (t0, m0), (t1, m1), (t2, m2), (t3, m3) = p.frames
                blit(t0, m0, x, y, p.w - ir, it)
                blit(t1, m1, x + p.w - ir, y, ir, p.h - ib)
                blit(t3, m3, x + il, y + p.h - ib, p.w - il, ib)
                blit(t2, m2, x, y + it, il, p.h - it)
            elif n == 1:
                t0 = p.frames[0][0]
                blit(t0, 0, x, y, p.w - ir, it)
                blit(t0, 1, x + p.w - ir, y, ir, p.h - ib)
                blit(t0, 4, x + il, y + p.h - ib, p.w - il, ib)
                blit(t0, 2, x, y + it, il, p.h - it)
        elif p.kind == 'txt1' and font is not None:
            draw_text(p, x, y)
        for c in p.children:
            draw(c, x, y)

    def draw_text(p, x, y):
        ml, mr, mt, mb = p.margins
        gap = p.line_gap
        total_h = sum(l[1] for l in p.lines) + gap * max(len(p.lines) - 1, 0)
        maxw = max((l[0] for l in p.lines), default=0)
        fac = lambda v: v if v in (0, 1, 2) else 0
        yy = y + mt + (p.h - mt - mb - total_h) * fac(p.align >> 4) // 2
        xb = x + ml + (p.w - ml - mr - maxw) * fac(p.align & 15) // 2
        la = {0: fac(p.align & 15), 1: 0, 2: 1, 3: 2}[p.line_align & 3]
        u = list(p.text)
        col = bgr555(p.color) + (255,)
        pos = 0
        for (lw, lh, yo, nb) in p.lines:
            seg = u[pos:pos + nb // 2]
            pos += nb // 2
            cx = xb + (maxw - lw) * la // 2
            i = 0
            while i < len(seg):
                c = ord(seg[i])
                if c in (1, 2, 3):
                    arg = ord(seg[i + 2])
                    if c == 2:
                        col = bgr555(arg & 0x7FFF) + (255,)
                    elif c == 3:
                        cx += arg
                    else:
                        t, px = tex(arg - 1)
                        by = yy + yo + font.base - t.height
                        for v in range(t.height):
                            for uu in range(t.width):
                                put(cx + uu, by + v, px[4 * (v * t.width + uu):4 * (v * t.width + uu) + 4])
                        cx += t.width
                    i += 3
                    continue
                if c == 10:
                    break
                left, adv, rows = font.glyph(seg[i])
                for v, row in enumerate(rows):
                    for uu, a in enumerate(row):
                        if a > 127:
                            put(cx + left + uu, yy + yo + v + (lh - font.ch) // 2, col)
                cx += adv + p.spacing
                i += 1
            yy += lh + gap

    draw(page.root, 0, 0)
    return W, H, bytes(img)


_MODES = {0: (0, 0, 1, 1, 0), 1: (1, 0, -1, 1, 0), 2: (0, 1, 1, -1, 0), 3: (0, 1, 1, -1, 1), 4: (1, 1, -1, -1, 0), 5: (1, 0, -1, 1, 1)}


# ------------------------------------------------------------------------------ archives + selfcheck
def load_archives(root=None):
    import sys
    sys.path.insert(0, root or ROOT)
    from tools.formats import blz, narc
    root = root or ROOT
    rd = lambda n: open(os.path.join(root, 'extract', 'files', n), 'rb').read()
    return (dict(narc.parse(blz.decompress(rd('manpages_narc_eu.blz')))),
            dict(narc.parse(blz.decompress(rd('m2dres_narc.blz')))))


def selfcheck():
    """Parse every NTLI/NTMC/NTPG/NTTF of manpages_narc_eu.blz + m2dres_narc.blz and cross-check them."""
    man, res = load_archives()
    langs = parse_ntli(man['arc/ntli/langs'])
    assert langs == parse_ntli(man['gpArc/ntli/langs']) == ['en', 'fr', 'es', 'it', 'de'], langs
    tex = {p: parse_nttf(d) for p, d in man.items() if '/nttf/' in p}
    for p in ('data/nttf/wallpaper', 'data/texture/wallpaper.bnttf'):
        tex['m2dres/' + p] = parse_nttf(res[p])
    assert res['data/nttf/wallpaper'] == res['data/texture/wallpaper.bnttf']
    npg = ntc = 0
    used = set()
    for path, d in man.items():
        parts = path.split('/')
        if d[:4] == b'NTPG':
            base, lang = parts[0], parts[2]
            pg = parse_ntpg(d)
            npg += 1
            for n in pg.textures:
                assert '%s/nttf/%s' % (base, n) in tex, (path, n)
                used.add('%s/nttf/%s' % (base, n))
        elif d[:4] == b'NTMC':
            lang = parts[2]
            toc = parse_ntmc(d)
            ntc += 1
            for e in toc:
                for name in [e.page] + [c[0] for c in e.children]:
                    assert name is None or 'arc/ntpg/%s/%s' % (lang, name) in man, (path, name)
    assert npg == 85 and ntc == 5 and len(tex) == 132, (npg, ntc, len(tex))
    # all localisations share the same page names / tree
    tocs = [[(e.page, [c[0] for c in e.children]) for e in parse_ntmc(man['arc/ntmc/%s/manual' % l])] for l in langs]
    assert all(t == tocs[0] for t in tocs)
    return dict(pages=npg, tocs=ntc, textures=len(tex), unused_textures=sorted(set(k for k in tex if not k.startswith('m2dres')) - used))


def render_demo(path='/tmp/ntmanual_page_03_01.png', page='arc/ntpg/en/page_03_01'):
    """Render one manual page to a PNG (text is drawn with the 12 px font_ltn.nftr for every font size)."""
    man, _ = load_archives()
    base = page.split('/')[0]
    tex = {k.split('/', 2)[2]: parse_nttf(v) for k, v in man.items() if k.startswith(base + '/nttf/')}
    font = Nftr(open(os.path.join(ROOT, 'extract', 'files', 'font_ltn.nftr'), 'rb').read())
    w, h, px = render_page(parse_ntpg(man[page]), tex, font)
    write_png(path, w, h, px)
    return path


if __name__ == '__main__':
    print(selfcheck())
    print(render_demo())
