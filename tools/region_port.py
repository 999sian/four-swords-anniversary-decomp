#!/usr/bin/env python3
"""Port the PAL ARM9 dsd model (dsd/arm9) onto the USA or JPN ARM9.

 python3 tools/region_port.py --region usa|jpn [--dsd DSD] # write dsd/arm9_<r>/
 python3 tools/region_port.py --region pal|usa|jpn --extract ORIG.nds --dsd DSD
     # unpack only (PAL is extraction-only); run again without --extract to port

`--extract` writes `extract/` for PAL or `extract_<r>/` for USA/JPN,
`extract_twl/`, and `extract_raw/` local outputs.
dsd/arm9_<r>/{config.yaml,delinks.txt,symbols.txt,relocs.txt,lcf_aliases.txt}: the PAL TU list, TU
order and symbol names at the region's own addresses.  It is a pure function of dsd/arm9 and the
two ARM9 images; never edit its output.

  functions  masked-body search (relocation sites, pool pointers and outward branches masked).
             Unique hits in address order (longest increasing subsequence) anchor the map; the
             rest are confirmed at a mapped neighbour's shift or at the address the region's own
             mapped call sites name.  Placed regional callers refine uncertain boundaries when
             their relocation call sequences align between confirmed callees.  A function that
             nothing confirms is regional code: PAL name and TU, the region's own extent,
             relocations decoded from its own bytes.
  relocs     every PAL site moves with its function (or aligned data word); its target is
             DECODED from the regional bytes, and all references to one PAL symbol must agree.
  data/bss   symbols move to the decoded targets of their references, else by a masked word
             alignment of .data (bss: by the pointers that reference it); a symbol neither
             proves keeps its PAL name only if its bytes are identical, else it gets dsd's
             default data_XXXXXXXX name at its own address.

Self-check (any failure aborts before writing): every relocation decodes to its stated target and
resolves to a symbol; every mapped function equals PAL outside relocation sites, except unrelocated
pointer/branch words whose PAL target translates to the regional one; TU sections are ascending,
in PAL order, and start/end on symbol boundaries.
"""
import argparse
import bisect
import collections
import csv
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import dsd_path # noqa: E402
import rom_rebuild  # noqa: E402  REGIONS: gamecode + extract/twl/raw/build dirs per region
import twl  # noqa: E402

BASE = 0x02004000
PAL = ROOT / 'dsd/arm9'
TCM = ((0x01ff8000, 0x02000000), (0x02fe0000, 0x03000000))  # autoload targets: same in every region
# Bits of a reference unit that do NOT depend on its target (kept by the masked comparisons).
KEEP = {'load': 0, 'ptr': 0, 'arm_call': 0xff000000, 'arm_branch': 0xff000000,
        'arm_call_thumb': 0xfe000000, 'thumb_call': 0xf800f800, 'thumb_call_arm': 0xf800f800}
SEARCH_LIMIT = 64   # needle occurrences beyond which a body is too common to anchor on
GRAM = 8            # words per .data alignment anchor


# ---------------------------------------------------------------- model files
class Sym:
    __slots__ = ('name', 'kind', 'args', 'addr')

    def __init__(self, name, kind, args, addr):
        self.name, self.kind, self.args, self.addr = name, kind, args, addr

    @property
    def mode(self):
        return self.args.split(',')[0]

    @property
    def size(self):
        return int(self.args.split(',')[1][5:], 16)

    def moved(self, addr, size=None):
        args = self.args
        if size is not None:
            parts = args.split(',')
            parts[1] = f'size={size:#x}'
            args = ','.join(parts)
        return Sym(self.name, self.kind, args, addr)

    def line(self):
        return f'{self.name} kind:{self.kind}({self.args}) addr:0x{self.addr:08x}'


class Rel:
    __slots__ = ('site', 'kind', 'to', 'add', 'module')

    def __init__(self, site, kind, to, add, module):
        self.site, self.kind, self.to, self.add, self.module = site, kind, to, add, module

    def line(self):
        add = f' add:{self.add:#x}' if self.add else ''
        return f'from:0x{self.site:08x} kind:{self.kind} to:0x{self.to:08x}{add} module:{self.module}'


def load_symbols(path):
    out = []
    for line in path.read_text().splitlines():
        if line.strip():
            m = re.fullmatch(r'(\S+) kind:(\w+)\(([^)]*)\) addr:0x([0-9a-f]+)', line.strip())
            if not m:
                sys.exit(f'{path}: unparsed symbol line: {line}')
            out.append(Sym(m[1], m[2], m[3], int(m[4], 16)))
    return out


def load_relocs(path):
    out = []
    for line in path.read_text().splitlines():
        if line.strip():
            m = re.fullmatch(r'from:0x([0-9a-f]+) kind:(\w+) to:0x([0-9a-f]+)'
                             r'(?: add:(-?0x[0-9a-f]+))? module:(\w+)', line.strip())
            if not m:
                sys.exit(f'{path}: unparsed relocation line: {line}')
            out.append(Rel(int(m[1], 16), m[2], int(m[3], 16), int(m[4] or '0', 16), m[5]))
    return out


def load_delinks(path):
    """(module sections {name: [start, end, kind, align]}, [(tu, [(section, start, end)])])."""
    chunks = re.split(r'(?m)^([^ #\n][^\n]*):\n', path.read_text())
    head = {m[1]: [int(m[2], 16), int(m[3], 16), m[4], int(m[5])] for m in re.finditer(
        r'(?m)^\s+(\.\w+)\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+) kind:(\w+) align:(\d+)\s*$',
        chunks[0])}
    tus = []
    for name, body in zip(chunks[1::2], chunks[2::2]):
        secs = [(m[1], int(m[2], 16), int(m[3], 16)) for m in re.finditer(
            r'(?m)^\s+(\.\w+)\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)\s*$', body)]
        if len(secs) != len([ln for ln in body.splitlines() if ln.strip()]):
            sys.exit(f'{path}: unparsed section line in {name}')
        tus.append((name, secs))
    return head, tus


def load_data_boundaries(path):
    """Optional named .data ownership endpoints, independent of runtime addresses."""
    roles, definitions = {}, {}
    if not path.exists():
        return roles, definitions
    with path.open(newline='') as stream:
        rows = csv.DictReader(stream, delimiter='\t')
        if rows.fieldnames != ['source', 'endpoint', 'symbol', 'anchor', 'offset']:
            raise ValueError(f'{path}: invalid data-boundary header')
        for row in rows:
            if None in row or any(value is None or not value for value in row.values()):
                raise ValueError(f'{path}: incomplete data-boundary row')
            role = row['source'], row['endpoint']
            offset = int(row['offset'], 0)
            definition = row['anchor'], offset
            if row['endpoint'] not in ('start', 'end') or offset < 0:
                raise ValueError(f'{path}: invalid endpoint or offset')
            if role in roles:
                raise ValueError(f'{path}: duplicate TU endpoint {role}')
            name = row['symbol']
            if name in definitions and definitions[name] != definition:
                raise ValueError(f'{path}: conflicting boundary definition {name}')
            roles[role], definitions[name] = name, definition
    if any(anchor in definitions for anchor, _ in definitions.values()):
        raise ValueError(f'{path}: boundary anchors must be ordinary symbols')
    return roles, definitions


def fxhash64(data):
    """dsd's module hash: fxhash64 of a Rust byte slice (length, then little-endian words)."""
    mask = (1 << 64) - 1
    value = 0
    for word in [len(data), *(w for (w,) in struct.iter_unpack('<Q', data[:len(data) & ~7]))]:
        value = (((value << 5 | value >> 59) & mask) ^ word) * 0x517cc1b727220a95 & mask
    if len(data) & 7:
        sys.exit('ARM9 image length is not a multiple of 8')
    return f'{value:016x}'


# ---------------------------------------------------------------- images and instructions
class Image:
    def __init__(self, data, arm9i):
        self.d, self.end = data, BASE + len(data)
        # _start_ModuleParams: autoload list, list end, autoload start, static bss start, end
        params = struct.unpack_from('<5I', data, 0xfe4)
        if params[1] != self.end:
            sys.exit('unexpected ARM9 module parameters (autoload list end != image end)')
        self.static_bss_end = params[4]
        entry = (twl.autoload_entries(arm9i) or [None])[0]
        if not entry or entry[0] != self.static_bss_end:
            sys.exit('ARM9i autoload does not start at the ARM9 static bss end')
        self.arm9i = (entry[0], entry[0] + entry[1] + entry[3])   # ARM9i payload + its bss

    def u32(self, a):
        return struct.unpack_from('<I', self.d, a - BASE)[0]

    def u16(self, a):
        return struct.unpack_from('<H', self.d, a - BASE)[0]

    def get(self, a, n):
        return self.d[a - BASE:a - BASE + n]

    def addr_like(self, v):
        return BASE <= v <= self.arm9i[1] or any(lo <= v < hi for lo, hi in TCM)


def sext(v, bits):
    return v - (1 << bits) if v >> (bits - 1) & 1 else v


def arm_kind(w):
    """Relocation kind of an ARM b/bl/blx-immediate word, else None."""
    if w >> 25 & 7 != 5:
        return None
    if w >> 28 == 0xf:
        return 'arm_call_thumb'
    return 'arm_call' if w >> 24 & 1 else 'arm_branch'


def thumb_kind(hi, lo):
    if hi >> 11 != 0x1e:
        return None
    return {0x1f: 'thumb_call', 0x1d: 'thumb_call_arm'}.get(lo >> 11)


def decode(img, site, kind):
    """The address the word or branch at `site` refers to."""
    if kind in ('load', 'ptr'):
        return img.u32(site)
    if kind.startswith('arm_'):
        w = img.u32(site)
        t = site + 8 + 4 * sext(w & 0xffffff, 24)
        return t + 2 * (w >> 24 & 1) if w >> 28 == 0xf else t
    hi, lo = img.u16(site), img.u16(site + 2)
    t = site + 4 + sext((hi & 0x7ff) << 12 | (lo & 0x7ff) << 1, 23)
    return t & ~3 if lo >> 11 == 0x1d else t


def site_kind(img, site, kind):
    """What the bytes at `site` actually encode, in relocation-kind terms."""
    if kind == 'load':
        return 'load'
    if kind.startswith('arm_'):
        return arm_kind(img.u32(site))
    return thumb_kind(img.u16(site), img.u16(site + 2))


def units_of(img, a, size, mode, rels):
    """{offset: (kind, relocated)}: the position-dependent units inside a function.

    Relocated units are the model's relocation sites.  Unrelocated ones are the aligned words
    holding image addresses (literal pools, including the neighbour's pool that dsd counts as
    the start of this function) and the b/bl/blx immediates that leave the function."""
    out = {s - a: (rels[s].kind, True) for s in rels.sites(a, a + size)}
    busy = {off + k for off in out for k in range(4)}
    step = 4 if mode == 'arm' else 2
    off = 0
    while off + 2 <= size:       # a pointer word may run past a mis-sized Thumb "function"
        if off in busy:
            off += step
        elif (a + off) % 4 == 0 and img.addr_like(img.u32(a + off)):
            out[off] = ('ptr', False)
            off += 4
        elif (off + 4 <= size
              and (k := (arm_kind(img.u32(a + off)) if mode == 'arm' else
                         thumb_kind(img.u16(a + off), img.u16(a + off + 2))))
              and not a <= decode(img, a + off, k) < a + size):
            out[off] = (k, False)
            off += 4
        else:
            off += step
    return out


def unit_bits(kind, off, size):
    """Mask (as an int over the function bytes) of a unit's target-dependent bits."""
    n = min(4, size - off)
    return ((0xffffffff ^ KEEP[kind]) & ((1 << 8 * n) - 1)) << 8 * off


class Relocs:
    def __init__(self, rels):
        self.by = {r.site: r for r in rels}
        self.order = sorted(self.by)

    def __getitem__(self, site):
        return self.by[site]

    def sites(self, lo, hi):
        return self.order[bisect.bisect_left(self.order, lo):bisect.bisect_left(self.order, hi)]


def lis(items):
    """Longest strictly increasing subsequence of items[n][1] (items ordered by [0])."""
    tails, tail_idx, prev = [], [], [None] * len(items)
    for n, (_, v) in enumerate(items):
        k = bisect.bisect_left(tails, v)
        if k == len(tails):
            tails.append(v)
            tail_idx.append(n)
        else:
            tails[k], tail_idx[k] = v, n
        prev[n] = tail_idx[k - 1] if k else None
    out, n = [], tail_idx[-1] if tail_idx else None
    while n is not None:
        out.append(items[n])
        n = prev[n]
    return out[::-1]


# ---------------------------------------------------------------- the port
class Port:
    def __init__(self, region):
        _, extract, twldir, _, build = rom_rebuild.REGIONS[region]
        self.region, self.extract, self.build = region, extract, build
        self.model = ROOT / f'dsd/arm9_{region}'
        self.P = Image((ROOT / 'extract/arm9/arm9.bin').read_bytes(),
                       (ROOT / 'extract_twl/arm9i.bin').read_bytes())
        self.T = Image((ROOT / extract / 'arm9/arm9.bin').read_bytes(),
                       (ROOT / twldir / 'arm9i.bin').read_bytes())
        self.syms = load_symbols(PAL / 'symbols.txt')
        self.rels = load_relocs(PAL / 'relocs.txt')
        self.prel = Relocs(self.rels)
        self.head, self.tus = load_delinks(PAL / 'delinks.txt')
        from source_layout import project, read_routes, symbols_by_name
        routes = read_routes(ROOT / 'dsd/arm9/source_layout.json')
        project(routes, dict(self.tus), symbols_by_name(self.syms))
        self.routed_bss = {row['owner'] for row in routes if row['section'] == '.bss'}
        self.text = self.head['.text'][:2]
        self.data = self.head['.data'][:2]
        self.bss = self.head['.bss'][:2]
        self.boundary_roles, self.boundaries = load_data_boundaries(PAL / 'data_boundaries.tsv')
        self.validate_data_boundaries()
        if self.data[1] != self.P.end or self.text[1] != self.data[0]:
            sys.exit('unexpected PAL module sections')
        self.arm9i_shift = self.T.arm9i[0] - self.P.arm9i[0]
        if self.T.arm9i[1] - self.T.arm9i[0] != self.P.arm9i[1] - self.P.arm9i[0]:
            sys.exit('ARM9i layout differs between PAL and the region')
        self.notes = collections.Counter()
        self.conflicts = []

    def validate_data_boundaries(self):
        by_name = collections.defaultdict(list)
        for symbol in self.syms:
            by_name[symbol.name].append(symbol)
        units = dict(self.tus)
        for (source, endpoint), name in self.boundary_roles.items():
            anchor, offset = self.boundaries[name]
            markers, anchors = by_name[name], by_name[anchor]
            if (len(markers) != 1 or markers[0].kind != 'data' or markers[0].args != 'any'
                    or len(anchors) != 1 or anchors[0].kind != 'data'):
                raise ValueError(f'{name}: boundary and anchor must uniquely name data symbols')
            spans = [(lo, hi) for sec, lo, hi in units.get(source, []) if sec == '.data']
            if len(spans) != 1:
                raise ValueError(f'{source}: boundary requires one modeled .data span')
            value = spans[0][endpoint == 'end']
            if (anchors[0].addr + offset != markers[0].addr or markers[0].addr != value
                    or not self.data[0] <= anchors[0].addr < self.data[1]
                    or not self.data[0] <= value <= self.data[1]):
                raise ValueError(f'{source}: boundary does not equal PAL anchor + offset and TU endpoint')

    def map_data_boundaries(self, symbols):
        by_name = collections.defaultdict(list)
        for symbol in symbols:
            by_name[symbol.name].append(symbol)
        original = {s.name: s for s in self.syms}
        self.boundary_targets = {}
        for name, (anchor, offset) in self.boundaries.items():
            candidates = by_name[anchor]
            if len(candidates) != 1 or candidates[0].kind != 'data':
                raise ValueError(f'{name}: regional anchor is missing, renamed or ambiguous')
            value = candidates[0].addr + offset
            pal_anchor = original[anchor].addr
            if (self.dstatus.get(pal_anchor) not in ('referenced', 'aligned', 'identical') or len(self.pairs.get(pal_anchor, {})) > 1
                    or not self.tdata[0] <= candidates[0].addr < self.tdata[1]):
                raise ValueError(f'{name}: regional anchor is unproven, ambiguous or outside .data')
            if not self.tdata[0] <= value <= self.tdata[1]:
                raise ValueError(f'{name}: regional boundary outside .data')
            self.boundary_targets[name] = value
            symbols.append(original[name].moved(value))

    # ---- functions --------------------------------------------------------------------
    def map_functions(self):
        P, T = self.P, self.T
        self.fs = fs = sorted((s for s in self.syms if s.kind == 'function' and s.size),
                              key=lambda s: s.addr)
        self.fstart = [f.addr for f in fs]
        self.units = [units_of(P, f.addr, f.size, f.mode, self.prel) for f in fs]
        self.masks, self.want = [], []
        for f, u in zip(fs, self.units):
            m = (1 << 8 * f.size) - 1
            for off, (kind, _) in u.items():
                m &= ~unit_bits(kind, off, f.size)
            self.masks.append(m)
            self.want.append(int.from_bytes(P.get(f.addr, f.size), 'little') & m)
        anchors = []
        for i, f in enumerate(fs):
            hits = self.search(i)
            if hits and len(hits) == 1:
                anchors.append((i, hits[0]))
        self.mapped = dict(lis(anchors))
        self.notes['function anchors (unique masked body)'] = len(self.mapped)
        while True:
            self.fill()
            if not self.confirm_by_callers():
                break
        self.notes['functions mapped'] = len(self.mapped)

    def same(self, i, t):
        f = self.fs[i]
        return (BASE + 0x800 <= t and t + f.size <= self.T.end and
                int.from_bytes(self.T.get(t, f.size), 'little') & self.masks[i] == self.want[i])

    def search(self, i):
        f, m = self.fs[i], self.masks[i]
        keep = m.to_bytes(f.size, 'little')
        best, run_start, n = (0, 0), 0, 0
        for k, b in enumerate(keep + b'\0'):
            if b == 0xff:
                if not n:
                    run_start = k
                n += 1
            else:
                if n > best[1]:
                    best = (run_start, n)
                n = 0
        off, n = best
        if n < 4:
            return None
        body = self.P.get(f.addr, f.size)
        needle, d = body[off:off + n], self.T.d
        align = 2 if f.mode == 'thumb' else 4
        hits, pos, seen = [], d.find(needle), 0
        while pos != -1:
            seen += 1
            if seen > SEARCH_LIMIT:
                return None
            t = BASE + pos - off
            if t % align == 0 and self.same(i, t):
                hits.append(t)
            pos = d.find(needle, pos + 1)
        return hits

    def fill(self):
        """Confirm unmapped functions at a mapped neighbour's shift (masked equality)."""
        keys = sorted(self.mapped)
        changed = True
        while changed:
            changed = False
            for i in range(len(self.fs)):
                if i in self.mapped:
                    continue
                k = bisect.bisect_left(keys, i)
                lo, hi = (keys[k - 1] if k else None), (keys[k] if k < len(keys) else None)
                cands = {t for j in (lo, hi) if j is not None
                         for t in [self.fs[i].addr + self.mapped[j] - self.fs[j].addr]
                         if self.fits(i, t, lo, hi) and self.same(i, t)}
                if len(cands) == 1:
                    self.mapped[i] = cands.pop()
                    bisect.insort(keys, i)
                    changed = True

    def fits(self, i, t, lo=None, hi=None):
        if lo is None or hi is None:
            keys = sorted(self.mapped)
            k = bisect.bisect_left(keys, i)
            lo, hi = (keys[k - 1] if k else None), (keys[k] if k < len(keys) else None)
        return ((lo is None or t > self.mapped[lo]) and (hi is None or t < self.mapped[hi]))

    def pal_func_at(self, v):
        """Index of the PAL function containing address v (nearest start), else None."""
        k = bisect.bisect_right(self.fstart, v) - 1
        if k >= 0 and v < self.fs[k].addr + max(self.fs[k].size, 1):
            return k
        return None

    def references(self):
        """(pal_site, kind, pal_value, region_site, region_value, relocated) for every unit of
        every mapped function."""
        for i, t in self.mapped.items():
            f = self.fs[i]
            for off, (kind, relocated) in self.units[i].items():
                yield (f.addr + off, kind, decode(self.P, f.addr + off, kind), t + off,
                       decode(self.T, t + off, kind), relocated)

    def function_evidence(self, regional=False):
        """PAL function -> Counter(region start) named by confirmed references to its entry."""
        ev = collections.defaultdict(collections.Counter)
        refs = [(pv, tv) for _, _, pv, _, tv, _ in self.references()]
        if regional:
            refs.extend(self.regional_references())
        refs += [(pv, tv) for site, _, pv, _, tv in self.data_references() if site in self.prel.by]
        for pv, tv in refs:
            if (self.text[0] <= pv < self.text[1] and (j := self.pal_func_at(pv)) is not None
                    and pv - self.fs[j].addr in (0, 1)):
                ev[j][tv - (pv - self.fs[j].addr)] += 1
        return ev

    def confirm_by_callers(self):
        """Map unmapped functions at the (unanimous) address their mapped callers name."""
        new = 0
        for j, c in self.function_evidence().items():
            if j not in self.mapped and len(c) == 1:
                t = next(iter(c))
                if self.fits(j, t) and self.same(j, t):
                    self.mapped[j] = t
                    new += 1
        return new

    # ---- .data alignment ----------------------------------------------------------------
    def align_data(self):
        P, T = self.P, self.T
        lo, hi = self.data
        a = [-1 if P.addr_like(w) else w for (w,) in struct.iter_unpack('<I', P.get(lo, hi - lo))]
        b = [-1 if T.addr_like(w) else w
             for (w,) in struct.iter_unpack('<I', T.d[(self.text[0] - BASE):])]
        tb = self.text[0]      # region word index j is address tb + 4j

        def grams(x):
            seen = {}
            for i in range(len(x) - GRAM + 1):
                g = tuple(x[i:i + GRAM])
                seen[g] = -1 if g in seen else i
            return seen
        ga, gb = grams(a), grams(b)
        anchors = sorted((i, gb[g]) for g, i in ga.items() if i >= 0 and gb.get(g, -1) >= 0)
        segs = []                 # [pal_lo_idx, pal_hi_idx, shift_bytes], aligned spans
        for i, j in lis(anchors):
            s = tb + 4 * j - (lo + 4 * i)
            if segs and segs[-1][2] == s and i <= segs[-1][1]:
                segs[-1][1] = i + GRAM
            elif segs and segs[-1][2] == s:
                segs[-1][1] = i + GRAM       # same shift across an unanchored stretch
            else:
                segs.append([i, i + GRAM, s])

        def eq(i, s):
            j = (lo + 4 * i + s - tb) // 4
            return 0 <= j < len(b) and a[i] == b[j]
        # Grow every span over equal words; what stays between two shifts is a changed region.
        self.changed = []
        for n, seg in enumerate(segs):
            if n == 0:
                while seg[0] > 0 and eq(seg[0] - 1, seg[2]):
                    seg[0] -= 1
            if n + 1 < len(segs):
                nxt = segs[n + 1]
                while seg[1] < nxt[0] and eq(seg[1], seg[2]):
                    seg[1] += 1
                while nxt[0] > seg[1] and eq(nxt[0] - 1, nxt[2]):
                    nxt[0] -= 1
                x, y = lo + 4 * seg[1], lo + 4 * nxt[0]
                if x + seg[2] > y + nxt[2]:
                    sys.exit(f'.data alignment crosses itself at {x:#x}')
                self.changed.append((x, y, x + seg[2], y + nxt[2]))
            else:
                while seg[1] < len(a) and eq(seg[1], seg[2]):
                    seg[1] += 1
        if segs[0][0] != 0 or segs[-1][1] != len(a):
            sys.exit(f'.data alignment does not reach both section ends: {segs[0]} {segs[-1]}')
        self.dsegs = [(lo + 4 * i, lo + 4 * k, s) for i, k, s in segs]
        self.tdata = (lo + segs[0][2], hi + segs[-1][2])
        if self.tdata[1] != T.end:
            sys.exit(f'.data alignment ends at {self.tdata[1]:#x}, image ends at {T.end:#x}')
        self.dtok = (a, b, tb)
        self.notes['.data aligned spans'] = len(self.dsegs)
        self.notes['.data changed regions'] = len(self.changed)

    def dshift(self, v):
        """Shift of the aligned .data span holding PAL address v, else None (changed region)."""
        for lo, hi, s in self.dsegs:
            if lo <= v < hi:
                return s
        return None

    def data_words_equal(self, lo, hi, s):
        """Masked words of PAL [lo, hi) equal the region's at +s (pointers compare as pointers)."""
        a, b, tb = self.dtok
        for v in range(lo & ~3, hi, 4):
            i, j = (v - self.data[0]) // 4, (v + s - tb) // 4
            if not (0 <= i < len(a) and 0 <= j < len(b)) or a[i] != b[j]:
                return False
        return True

    def data_references(self):
        """(pal_site, 'load', pal_value, region_site, region_value) for aligned .data pointers."""
        if not hasattr(self, 'dsegs'):
            return
        P, T = self.P, self.T
        for lo, hi, s in self.dsegs:
            for v in range(lo, hi, 4):
                pw = P.u32(v)
                if P.addr_like(pw) and T.addr_like(tw := T.u32(v + s)):
                    yield v, 'load', pw, v + s, tw

    # ---- address evidence, bss, symbols -------------------------------------------------
    def collect_pairs(self):
        """PAL address -> Counter(region address) from the most reliable references naming it:
        relocated sites in mapped code, else relocated .data words, else unrelocated words
        (dsd also relocated some u16 tables in .data that merely look like pointers)."""
        tiers = [collections.defaultdict(collections.Counter) for _ in range(3)]
        for _, _, pv, _, tv, relocated in self.references():
            tiers[0 if relocated else 2][pv][tv] += 1
        for site, _, pv, _, tv in self.data_references():
            tiers[1 if site in self.prel.by else 2][pv][tv] += 1
        self.pairs = {}
        for tier in reversed(tiers):
            self.pairs.update(tier)

    def in_bss(self, v):
        return self.P.end <= v < self.P.static_bss_end

    def map_bss(self):
        pts = sorted((v, c.most_common(1)[0][0] - v) for v, c in self.pairs.items()
                     if self.in_bss(v))
        for v, c in self.pairs.items():
            if self.in_bss(v) and len(c) > 1:
                self.conflicts.append(f'bss {v:#x} referenced as {sorted(map(hex, c))}')
        self.bpts = pts
        self.notes['bss addresses referenced'] = len(pts)
        shifts = collections.Counter(s for _, s in pts)
        self.notes['bss shifts'] = ' '.join(f'{s:+#x}x{n}' for s, n in sorted(shifts.items()))

    def bmap(self, v):
        """(region address, proven) of a PAL bss address: referenced, or bracketed by two
        references with the same shift."""
        k = bisect.bisect_left(self.bpts, (v, -1 << 40))
        if k < len(self.bpts) and self.bpts[k][0] == v:
            return v + self.bpts[k][1], True
        lo = self.bpts[k - 1] if k else None
        hi = self.bpts[k] if k < len(self.bpts) else None
        near = lo or hi
        if near is None:
            return None, False
        return v + near[1], bool(lo and hi and lo[1] == hi[1])

    def xlate(self, v):
        """Region address of PAL address v, or None when the maps cannot say."""
        if self.text[0] <= v < self.text[1]:
            j = self.pal_func_at(v)
            if j in self.mapped:
                return v + self.mapped[j] - self.fs[j].addr
            if j is not None and j in self.rstart and v - self.fs[j].addr in (0, 1):
                return self.rstart[j] + v - self.fs[j].addr
            k = bisect.bisect_right(self.fstart, v)
            if j is None and 0 < k < len(self.fs) and k - 1 in self.mapped and k in self.mapped:
                s = self.mapped[k - 1] - self.fs[k - 1].addr     # a gap dsd left between two
                if s == self.mapped[k] - self.fs[k].addr:        # functions of one shift
                    return v + s
            return None
        if self.data[0] <= v < self.data[1]:
            if v in self.dsym:
                return self.dsym[v]
            s = self.dshift(v)
            return None if s is None else v + s
        if self.in_bss(v):
            t, proven = self.bmap(v)
            return t if proven else None
        if self.P.arm9i[0] <= v <= self.P.arm9i[1]:
            return v + self.arm9i_shift
        return v

    def map_data_symbols(self):
        """PAL data symbol address -> region address."""
        P, T = self.P, self.T
        datas = sorted({s.addr for s in self.syms if s.kind == 'data' and s.name not in self.boundaries})
        # Exact-address evidence: what the region's mapped references name for that address.
        self.dsym, self.dstatus = {}, {}
        for k, v in enumerate(datas):
            nxt = datas[k + 1] if k + 1 < len(datas) else None
            if self.data[0] <= v < self.data[1]:
                end = min(nxt or self.data[1], self.data[1])
                c = self.pairs.get(v)
                s = self.dshift(v)
                if c and len(c) == 1:
                    t, how = next(iter(c)), 'referenced'
                elif c:
                    t = v + s if s is not None and v + s in c else c.most_common(1)[0][0]
                    self.conflicts.append(f'data {v:#x} referenced as {sorted(map(hex, c))}; '
                                          f'took {t:#x}')
                    how = 'referenced'
                elif s is not None and self.data_words_equal(v, end, s):
                    t, how = v + s, 'aligned'
                else:
                    near = s if s is not None else self.near_dshift(v)
                    t = v + near
                    how = 'identical' if P.get(v, end - v) == T.get(t, end - v) else 'renamed'
            elif self.in_bss(v):
                t, proven = self.bmap(v)
                how = 'referenced' if v in self.pairs else ('bracketed' if proven else 'renamed')
            else:
                sys.exit(f'data symbol outside .data/.bss: {v:#x}')
            self.dsym[v], self.dstatus[v] = t, how
        self.resolve_data_collisions(datas)

    def resolve_data_collisions(self, datas):
        """Two PAL data symbols may not share a region address. Evidence conflicts come from
        words that merely look like pointers; the symbol with fewer references moves to its
        local shift instead (renamed), keeping the better-evidenced one."""
        owner = {}
        for v in datas:
            t = self.dsym[v]
            if t in owner:
                o = owner[t]
                w = lambda x: sum(self.pairs.get(x, {}).values())
                loser = v if w(v) < w(o) else o
                s = self.dshift(loser) if self.data[0] <= loser < self.data[1] else None
                if s is None:
                    s = self.near_dshift(loser) if self.data[0] <= loser < self.data[1] else 0
                self.dsym[loser], self.dstatus[loser] = loser + s, 'renamed'
                self.conflicts.append(f'data {v:#x} and {o:#x} both mapped to {t:#x}; '
                                      f'{loser:#x} -> {loser + s:#x}')
                if loser == o:
                    owner[t] = v
            else:
                owner[t] = v

    def near_dshift(self, v):
        """Shift of the nearest aligned span before v (for symbols in changed regions)."""
        best = None
        for lo, hi, s in self.dsegs:
            if lo <= v:
                best = s
        return best if best is not None else self.dsegs[0][2]

    # ---- strict check of mapped functions ---------------------------------------------
    def check_functions(self):
        """Classify mapped functions; ones that fail the strict check become regional."""
        self.rstart = {}
        self.fclass = {}
        bad = {}
        for i, t in sorted(self.mapped.items()):
            f = self.fs[i]
            m = (1 << 8 * f.size) - 1
            xl, why = 0, []
            for off, (kind, relocated) in self.units[i].items():
                if relocated:
                    m &= ~unit_bits(kind, off, f.size)
                    continue
                pb, tb = self.P.get(f.addr + off, 4), self.T.get(t + off, 4)
                if pb == tb:
                    continue
                pv, tv = decode(self.P, f.addr + off, kind), decode(self.T, t + off, kind)
                if self.xlate(pv) == tv and (kind == 'ptr' or
                                             site_kind(self.T, t + off, kind) == kind):
                    m &= ~unit_bits(kind, off, f.size)
                    xl += 1
                else:
                    why.append(f'+{off:#x} {kind} {pv:#x}->{tv:#x}')
            pa = int.from_bytes(self.P.get(f.addr, f.size), 'little') & m
            ta = int.from_bytes(self.T.get(t, f.size), 'little') & m
            if pa != ta:
                diff = (pa ^ ta).to_bytes(f.size, 'little')
                why.append(f'bytes differ at +{next(k for k, x in enumerate(diff) if x):#x}')
            if why:
                bad[i] = why
            else:
                self.fclass[i] = 'translated' if xl else 'identical'
                self.notes['unrelocated references translated'] += xl
        for i in bad:
            self.rstart[i] = self.mapped.pop(i)   # same start, but not the same function
        self.strict_failures = bad
        for c in self.fclass.values():
            self.notes[f'functions {c}'] += 1

    # ---- regional functions -----------------------------------------------------------
    def place_regional(self):
        """Region extents of every function without a confirmed body.  Its start is the one its
        referrers name, else the masked-word alignment that best fits its body between its placed
        neighbours (regional code is mostly the PAL code with a few changed words)."""
        fs, n = self.fs, len(self.fs)
        ev = self.function_evidence()
        self.placed = {i: 'same start' for i in self.rstart}
        for i in range(n):
            if i in self.mapped or not (c := ev.get(i)):
                continue
            if len(c) > 1:
                self.conflicts.append(f'{fs[i].name}: referrers name {sorted(map(hex, c))}')
            self.rstart[i], self.placed[i] = c.most_common(1)[0][0], 'referenced'
        self.rext = {}
        i = 0
        while i < n:
            if i in self.mapped:
                i += 1
                continue
            j = i
            while j + 1 < n and j + 1 not in self.mapped:
                j += 1
            lo, hi = i - 1, j + 1        # mapped neighbours (or the ends of .text)
            if lo < 0:
                sys.exit(f'{fs[i].name}: regional function with no mapped predecessor')
            floor = fs[lo].addr + fs[lo].size + self.mapped[lo] - fs[lo].addr
            end = (fs[j].addr + fs[j].size + self.mapped[hi] - fs[hi].addr if hi < n
                   else self.tdata[0] - (self.text[1] - fs[j].addr - fs[j].size))
            for k in range(i, j + 1):
                if k not in self.rstart:
                    ceil = next((self.rstart[m] for m in range(k + 1, j + 1) if m in self.rstart),
                                end)
                    self.rstart[k], self.placed[k] = self.best_fit(k, floor, ceil)
                floor = self.rstart[k] + 2
            for k in range(i, j + 1):
                nxt = self.rstart[k + 1] - (fs[k + 1].addr - fs[k].addr - fs[k].size) \
                    if k < j else end
                if nxt <= self.rstart[k]:
                    sys.exit(f'{fs[k].name}: empty regional extent at {self.rstart[k]:#x}')
                self.rext[k] = (self.rstart[k], nxt - self.rstart[k])
            i = j + 1
        self.refine_regional()
        placements = collections.Counter(self.placed[i].split()[0] for i in self.rext)
        self.notes['regional functions placed'] = ' '.join(
            f'{how}x{count}' for how, count in sorted(placements.items()))

    def regional_references(self):
        """Align direct relocation calls between unique, confirmed callee anchors.

        Use the same regional units as relocation emission, not PAL instruction offsets:
        regional callers can insert instructions or allocate different registers.  A gap is
        usable only when both sides have the same call kinds/count and every known callee agrees.
        Branches, pool words and references to interior labels never establish entry identity.
        """
        for i, (t, size) in self.rext.items():
            f = self.fs[i]
            pcalls = [(f.addr + off, kind, decode(self.P, f.addr + off, kind))
                      for off, (kind, _) in sorted(self.units[i].items())
                      if 'call' in kind and site_kind(self.P, f.addr + off, kind) == kind]
            tcalls = [(kind, decode(self.T, t + off, kind))
                      for off, (kind, _) in sorted(units_of(
                          self.T, t, size, f.mode, Relocs([])).items()) if 'call' in kind]
            identities, keys = [], []
            for site, kind, pv in pcalls:
                r = self.prel.by.get(site)
                j = self.pal_func_at(pv)
                mode = 'thumb' if kind in ('arm_call_thumb', 'thumb_call') else 'arm'
                if (r is None or r.module != 'main' or r.add or r.to != pv or j == i
                        or j is None or pv != self.fs[j].addr or self.fs[j].mode != mode):
                    j = None
                identities.append(j)
                keys.append((kind, self.mapped[j]) if j in self.mapped else None)
            pcount, tcount = collections.Counter(keys), collections.Counter(tcalls)
            target = {key: k for k, key in enumerate(tcalls) if tcount[key] == 1}
            anchors = [(k, target[key]) for k, key in enumerate(keys)
                       if key is not None and pcount[key] == 1 and key in target]
            if len(anchors) < 2 or lis(anchors) != anchors:
                continue
            for (a, b), (c, d) in zip(anchors, anchors[1:]):
                if c - a != d - b or any(
                        pcalls[p][1] != tcalls[q][0] or
                        (keys[p] is not None and keys[p] != tcalls[q])
                        for p, q in zip(range(a + 1, c), range(b + 1, d))):
                    continue
                for p, q in zip(range(a + 1, c), range(b + 1, d)):
                    j, (_, tv) = identities[p], tcalls[q]
                    if j is not None and not t <= tv < t + size:
                        yield self.fs[j].addr, tv

    def refine_regional(self):
        """Move only unanimous, unanchored starts; retain adjacent gaps and union ends."""
        for i, evidence in self.function_evidence(regional=True).items():
            if i not in self.rext or len(evidence) != 1:
                continue
            target = next(iter(evidence))
            start, size = self.rext[i]
            if target == start or target % (2 if self.fs[i].mode == 'thumb' else 4):
                continue
            end = start + size
            previous = self.rext.get(i - 1)
            gap = self.fs[i].addr - self.fs[i - 1].addr - self.fs[i - 1].size if i else 0
            if (not target < end or
                    (previous and target - gap <= previous[0]) or
                    (i - 1 in self.mapped and
                     target < self.mapped[i - 1] + self.fs[i - 1].size)):
                continue
            if previous:
                self.rext[i - 1] = (previous[0], target - gap - previous[0])
            self.rstart[i], self.rext[i] = target, (target, end - target)
            self.placed[i] = 'regional callers'

    def best_fit(self, i, lo, hi):
        """(start, how): the start in [lo, hi) where most masked words of PAL function i equal
        the region's bytes; the lowest start when no word does."""
        f = self.fs[i]
        align = 2 if f.mode == 'thumb' else 4
        mask, body = self.masks[i].to_bytes(f.size, 'little'), self.P.get(f.addr, f.size)
        words = [k for k in range(0, f.size - 3, 4) if any(mask[k:k + 4])]
        lo += -lo % align
        best = (0, lo)
        for t in range(lo, hi, align):
            got = self.T.get(t, f.size)
            score = sum(all((body[k + b] ^ got[k + b]) & mask[k + b] == 0 for b in range(4))
                        for k in words)
            if score > best[0]:
                best = (score, t)
        return best[1], f'aligned {best[0]}/{len(words)} words' if best[0] else 'next free'

    # ---- assembling the regional model ------------------------------------------------
    def build_symbols(self):
        fs = self.fs
        where = {}
        for i, t in self.mapped.items():
            where[id(fs[i])] = fs[i].moved(t)
        for i, (t, size) in self.rext.items():
            where[id(fs[i])] = fs[i].moved(t, size)
        out, dropped, renamed = [], [], []
        for s in self.syms:
            if s.name in self.boundaries:
                continue
            if s.kind == 'function' and s.size:
                out.append(where[id(s)])
            elif s.kind in ('function', 'label'):
                t = self.text_addr(s.addr)
                if t is None:
                    dropped.append(s.name)
                else:
                    out.append(s.moved(t))
            elif s.kind == 'data':
                t, how = self.dsym[s.addr], self.dstatus[s.addr]
                n = s.moved(t)   # keeps the PAL name: the shared source refers to it
                if how == 'renamed':
                    renamed.append(n)
                out.append(n)
            else:
                sys.exit(f'unknown symbol kind {s.kind}')
        solid = {s.addr for s in out if s.kind == 'data' and not any(s is r for r in renamed)}
        gone = [r for r in renamed if r.addr in solid]
        # Count the final pass, after collisions, not the provisional map used for xlate.
        self.notes.update(f'data symbols {how}' for how in self.dstatus.values())
        self.notes['data symbols dropped (subset of renamed)'] = len(gone)
        out[:] = [s for s in out if not any(s is g for g in gone)]
        renamed = [r for r in renamed if not any(r is g for g in gone)]
        keep = {s.name for s in out if not any(s is r for r in renamed)}
        for r in renamed:
            if r.name in keep:
                r.name += '_r'
            keep.add(r.name)
        self.dropped = dropped
        self.notes['labels/markers dropped (inside regional code)'] = len(dropped)
        self.map_data_boundaries(out)
        return out

    def text_addr(self, v):
        """Region address of a PAL text address that is not a sized function start."""
        if v < self.text[0]:
            # Secure-area contents differ by region; original decoded callers identify
            # referenced entry addresses even though the encrypted bytes cannot be matched.
            c = self.pairs.get(v)
            return next(iter(c)) if c and len(c) == 1 else (None if c else v)
        k = bisect.bisect_right(self.fstart, v) - 1
        if k < 0:
            return None
        if k in self.mapped:
            return v + self.mapped[k] - self.fs[k].addr
        c = self.pairs.get(v)
        return next(iter(c)) if c and len(c) == 1 else None

    def build_relocs(self, symbols):
        T = self.T
        target_by_source = collections.defaultdict(collections.Counter)
        out = []
        for i, t in self.mapped.items():
            f = self.fs[i]
            for site in self.prel.sites(f.addr, f.addr + f.size):
                r = self.prel[site]
                s2 = site + t - f.addr
                decoded = decode(T, s2, r.kind) - r.add
                target_by_source[r.to][decoded] += 1
                out.append(Rel(s2, r.kind, decoded, r.add, r.module))
        dropped = 0
        for r in self.rels:
            if self.data[0] <= r.site < self.data[1]:
                s = self.dshift(r.site)
                if s is not None and T.addr_like(T.u32(r.site + s)):
                    decoded = T.u32(r.site + s) - r.add
                    target_by_source[r.to][decoded] += 1
                    out.append(Rel(r.site + s, r.kind, decoded, r.add, r.module))
                else:
                    dropped += 1
            elif not self.text[0] <= r.site < self.text[1]:
                sys.exit(f'relocation site outside .text/.data: {r.line()}')
        for source, targets in target_by_source.items():
            if len(targets) > 1:
                self.notes['PAL relocation symbols split by regional references'] += 1
                self.conflicts.append(
                    f'relocation symbol {source:#x} decodes to '
                    f'{sorted(map(hex, targets))}; emitted per-site targets')
        self.notes['PAL .data relocations in changed regions (left unrelocated)'] = dropped
        self.notes['PAL text relocations inside regional functions (re-derived)'] = sum(
            len(self.prel.sites(self.fs[i].addr, self.fs[i].addr + self.fs[i].size))
            for i in self.rext)
        # Regional functions: their own outward branches and pool pointers.
        derived = 0
        for i, (t, size) in self.rext.items():
            for off, (kind, _) in units_of(T, t, size, self.fs[i].mode, Relocs([])).items():
                v = decode(T, t + off, kind)
                if kind == 'ptr':
                    if not (self.region_text(v) or self.tdata[0] <= v < self.tdata[1]):
                        continue      # bss/ARM9i pool words stay raw, as in the PAL model
                    kind = 'load'
                module = 'main' if self.region_text(v) or kind == 'load' else 'none'
                out.append(Rel(t + off, kind, v, 0, module))
                derived += 1
        self.notes['relocations derived from regional function bytes'] = derived
        out.sort(key=lambda r: r.site)
        for a, b in zip(out, out[1:]):
            if a.site == b.site:
                sys.exit(f'two relocations at {a.site:#x}')
        return self.resolve(out, symbols)

    def region_text(self, v):
        return self.text[0] <= v < self.tdata[0]

    def resolve(self, rels, symbols):
        """Give every main-module relocation a symbol dsd can resolve it to (exact symbol, or for
        loads a containing function); new targets get dsd's default names."""
        at = collections.defaultdict(list)
        for s in symbols:
            at[s.addr].append(s)
        funcs = sorted((s.addr, s.addr + s.size) for s in symbols
                       if s.kind == 'function' and s.size)
        starts = [a for a, _ in funcs]
        added = []
        taken = {s.name for s in symbols}
        for r in rels:
            if r.module != 'main':
                continue
            if r.kind == 'load':
                if at.get(r.to):
                    continue
                k = bisect.bisect_right(starts, r.to) - 1
                if self.region_text(r.to):
                    if k >= 0 and r.to < funcs[k][1]:
                        continue
                    sys.exit(f'load into .text outside any function: {r.line()}')
                nm = f'data_{r.to:08x}'
                if nm in taken:     # a PAL symbol of that name lives at another region address
                    nm += '_r'
                taken.add(nm)
                new = Sym(nm, 'data', 'any', r.to)
            else:
                want = 'thumb' if r.kind in ('arm_call_thumb', 'thumb_call') else 'arm'
                if any(s.kind in ('function', 'label') and s.mode == want for s in at.get(r.to, ())):
                    continue
                new = Sym(f'.L_{r.to:08x}', 'label', want, r.to)
            at[r.to].append(new)
            added.append(new)
        self.notes['symbols added for regional relocation targets'] = len(added)
        symbols.extend(added)
        return rels

    def build_delinks(self, symbols):
        fs = self.fs
        routed_bss = getattr(self, 'routed_bss', set())
        tstart = {f.addr: (self.mapped[i] if i in self.mapped else self.rext[i][0])
                  for i, f in enumerate(fs)}
        tend = {}
        for i, f in enumerate(fs):
            t, size = (self.mapped[i], f.size) if i in self.mapped else self.rext[i]
            tend.setdefault(f.addr + f.size, t + size)

        def text(v):
            if v == self.text[1]:
                return self.tdata[0]
            if v in tstart:
                return tstart[v]
            if v in tend:
                return tend[v]
            sys.exit(f'TU .text boundary {v:#x} is not a PAL function boundary')

        def data(v):
            if v == self.data[1]:
                return self.tdata[1]
            if v == self.data[0]:
                return self.tdata[0]
            if v in self.dsym:
                return self.dsym[v]
            sys.exit(f'TU .data boundary {v:#x} is not a PAL data symbol')

        def bss(v):
            if v == self.bss[0]:
                return self.T.end
            if v == self.bss[1]:
                return self.tbss_end
            target, proven = self.bmap(v)
            if not proven or (v in self.dsym and self.dsym[v] != target):
                sys.exit(f'semantic TU .bss boundary {v:#x} is not proven')
            return target
        pal_data = {s.addr: s for s in self.syms if s.kind == 'data' and s.name not in self.boundaries}
        bss_owners = {}
        semantic_ranges = []
        pad_path = 'src/data/bss_pad.s'
        for name, secs in self.tus:
            semantic = name in routed_bss or any(sec != '.bss' for sec, _, _ in secs)
            for sec, lo, hi in secs:
                if sec == '.bss':
                    if semantic:
                        semantic_ranges.append((bss(lo), bss(hi), name))
                    elif lo == self.bss[0] and lo not in pal_data:
                        pad_path = name
                    elif lo in pal_data:
                        bss_owners[pal_data[lo].name] = name
        semantic_ranges.sort()
        previous = self.T.end
        for lo, hi, name in semantic_ranges:
            if not (previous <= lo < hi <= self.tbss_end):
                sys.exit(f'overlapping or out-of-range semantic BSS owner {name}: {lo:#x}..{hi:#x}')
            previous = hi

        tus = []
        for name, secs in self.tus:
            semantic = name in routed_bss or any(sec != '.bss' for sec, _, _ in secs)
            out = []
            for sec, lo, hi in secs:
                if sec == '.bss':
                    if semantic:
                        out.append((sec, bss(lo), bss(hi)))
                    continue
                conv = {'.text': text, '.data': data}.get(sec)
                if conv is None:
                    sys.exit(f'{name}: unsupported section {sec}')
                def endpoint(value, role):
                    boundary = self.boundary_roles.get((name, role)) if sec == '.data' else None
                    return self.boundary_targets[boundary] if boundary else conv(value)
                out.append((sec, endpoint(lo, 'start'), endpoint(hi, 'end')))
            if out:
                tus.append((name, out))

        bss_symbols = sorted((s for s in symbols
                              if s.kind == 'data' and self.T.end <= s.addr < self.tbss_end),
                             key=lambda s: s.addr)
        at = {s.addr: s for s in bss_symbols}
        if len(at) != len(bss_symbols):
            sys.exit('overlapping target BSS symbols')
        target_only = 0
        boundaries = sorted({self.T.end, self.tbss_end, *at,
                             *(v for lo, hi, _ in semantic_ranges for v in (lo, hi))})
        for lo, hi in zip(boundaries, boundaries[1:]):
            if any(start <= lo and hi <= end for start, end, _ in semantic_ranges):
                continue
            sym = at.get(lo)
            if sym is None:
                if lo != self.T.end:
                    sys.exit(f'generated BSS gap at {lo:#x} needs a data symbol')
                name = pad_path
            else:
                name = bss_owners.get(sym.name, f'src/data/bss_{sym.name}.c')
                target_only += sym.name not in bss_owners
            tus.append((name, [('.bss', lo, hi)]))
        self.notes['target BSS data units'] = len(semantic_ranges) + sum(
            name != pad_path and name not in routed_bss and all(sec == '.bss' for sec, _, _ in secs)
            for name, secs in tus)
        self.notes['target-only BSS data units'] = target_only
        return tus

    def module_sections(self, rels):
        tops = [r.to + r.add for r in rels if r.to + r.add >= self.T.end]
        bss_end = (max(tops) + 32) & ~31 if tops else self.T.end
        self.tbss_end = bss_end
        dlo = self.tdata[0]
        return [('.blob', BASE, self.text[0], 'data', 4),
                ('.text', self.text[0], dlo, 'code', 32),
                ('.data', dlo, self.T.end, 'data', 32 if dlo % 32 == 0 else 4),
                ('.bss', self.T.end, bss_end, 'bss', 32)]

    def port_aliases(self, symbols):
        src = PAL / 'lcf_aliases.txt'
        if not src.exists():
            return None
        pal_at = {}
        for s in self.syms:
            if s.name not in self.boundaries:
                pal_at.setdefault(s.addr, s.name)
        reg_at = {s.name: s.addr for s in symbols}
        out, dropped = [], []
        for line in src.read_text().splitlines():
            m = re.fullmatch(r'(\s*)(\S+)\s*=\s*0x([0-9a-fA-F]+);(.*)', line)
            if not m:
                out.append(line)
                continue
            v = int(m[3], 16)
            name = pal_at.get(v & ~1)
            t = reg_at[name] | (v & 1) if name in reg_at else self.xlate(v)
            if t is None:
                dropped.append(m[2])
                continue
            out.append(f'{m[1]}{m[2]} = 0x{t:08x};{m[4]}')
        self.notes['lcf aliases dropped (untranslatable)'] = len(dropped)
        return '\n'.join(out) + '\n'

    # ---- self-check ---------------------------------------------------------------------
    def selfcheck(self, symbols, rels, sections, tus):
        T, errors = self.T, []
        routed_bss = getattr(self, 'routed_bss', set())
        for r in self.rels:     # the decoder itself, against the PAL model
            if decode(self.P, r.site, r.kind) != r.to + r.add or \
                    site_kind(self.P, r.site, r.kind) != r.kind:
                errors.append(f'PAL relocation does not decode: {r.line()}')
        self.notes['PAL relocations decoding to their target'] = len(self.rels) - len(errors)
        at = collections.defaultdict(list)
        for s in symbols:
            at[s.addr].append(s)
        funcs = sorted((s.addr, s.addr + s.size) for s in symbols if s.kind == 'function' and s.size)
        starts = [a for a, _ in funcs]
        ok = 0
        for r in rels:
            if site_kind(T, r.site, r.kind) != r.kind:
                errors.append(f'site does not hold a {r.kind}: {r.line()}')
            elif decode(T, r.site, r.kind) != r.to + r.add:
                errors.append(f'site decodes to {decode(T, r.site, r.kind):#x}: {r.line()}')
            elif r.module == 'main' and not at.get(r.to) and not (
                    r.kind == 'load' and (k := bisect.bisect_right(starts, r.to) - 1) >= 0
                    and r.to < funcs[k][1]):
                errors.append(f'no symbol resolves {r.line()}')
            else:
                ok += 1
        self.notes['region relocations decoding to their target'] = ok
        names = collections.Counter(s.name for s in symbols)
        errors += [f'duplicate symbol name {n}' for n, c in names.items() if c > 1]
        for addr, ss in at.items():
            datas = [s for s in ss if s.kind == 'data']
            ordinary = [s for s in datas if s.name not in self.boundaries]
            if len(ordinary) > 1 or any(self.boundary_targets[s.name] != addr
                                       for s in datas if s.name in self.boundaries):
                errors.append(f'{len(datas)} data symbols at {addr:#x}: {[s.name for s in datas]}')
        for (source, endpoint), name in self.boundary_roles.items():
            actual = [span[1 + (endpoint == 'end')] for unit, secs in tus if unit == source
                      for span in secs if span[0] == '.data']
            if actual != [self.boundary_targets[name]]:
                errors.append(f'{source}: regional {endpoint} differs from named boundary {name}')
        head = {n: (lo, hi) for n, lo, hi, _, _ in sections}
        for n, lo, hi, _, _ in sections:
            if lo > hi:
                errors.append(f'section {n} ends before it starts')
        pal_nonbss = [name for name, secs in self.tus
                      if any(sec != '.bss' for sec, _, _ in secs)]
        target_nonbss = [name for name, secs in tus
                         if any(sec != '.bss' for sec, _, _ in secs)]
        if target_nonbss != pal_nonbss:
            errors.append('non-BSS TU list/order differs from PAL')
        unit_names = collections.Counter(name for name, _ in tus)
        errors += [f'duplicate TU name {name}' for name, count in unit_names.items() if count > 1]
        generated_bss = [(lo, hi) for name, secs in tus if name not in routed_bss
                         and all(sec == '.bss' for sec, _, _ in secs) for _, lo, hi in secs]
        if generated_bss != sorted(generated_bss):
            errors.append('generated BSS TU list is not address-ordered')
        semantic_bounds = set()
        for name, secs in self.tus:
            if name not in routed_bss and not any(sec != '.bss' for sec, _, _ in secs):
                continue
            for sec, lo, hi in secs:
                if sec != '.bss':
                    continue
                mapped = []
                for value in (lo, hi):
                    if value == self.bss[0]:
                        target, proven = self.T.end, True
                    elif value == self.bss[1]:
                        target, proven = self.tbss_end, True
                    else:
                        target, proven = self.bmap(value)
                    if not proven or (value in self.dsym and self.dsym[value] != target):
                        errors.append(f'{name}: semantic BSS boundary {value:#x} is not proven')
                    mapped.append(target)
                actual = [(a, b) for unit, ss in tus if unit == name
                          for section, a, b in ss if section == '.bss']
                if actual != [tuple(mapped)]:
                    errors.append(f'{name}: semantic BSS owner differs from PAL')
                semantic_bounds.update(mapped)
        bss_ranges = sorted((lo, hi) for _, secs in tus for sec, lo, hi in secs if sec == '.bss')
        cursor = self.T.end
        for lo, hi in bss_ranges:
            if lo != cursor:
                errors.append(f'target .bss gap/overlap at {cursor:#x}..{lo:#x}')
            cursor = hi
        if cursor != self.tbss_end:
            errors.append(f'target .bss ends at {cursor:#x}, expected {self.tbss_end:#x}')
        fbound = {a for a, _ in funcs} | {e for _, e in funcs}
        dbound = {s.addr for s in symbols if s.kind == 'data'}
        last = {}
        for name, secs in tus:
            for sec, lo, hi in secs:
                slo, shi = head[sec]
                bounds = fbound if sec == '.text' else dbound | (semantic_bounds if sec == '.bss' else set())
                if not (slo <= lo < hi <= shi):
                    errors.append(f'{name} {sec} {lo:#x}..{hi:#x} outside {slo:#x}..{shi:#x}')
                if sec != '.bss' and lo < last.get(sec, 0):
                    errors.append(f'{name} {sec} starts below the previous TU')
                last[sec] = hi
                if lo not in bounds and lo != slo:
                    errors.append(f'{name} {sec} start {lo:#x} is not a symbol boundary')
                if hi not in bounds and hi != shi:
                    errors.append(f'{name} {sec} end {hi:#x} is not a symbol boundary')
                for a, e in funcs:   # dsd: the last symbol of a file section must end inside it
                    if sec == '.text' and lo <= a < hi < e:
                        errors.append(f'{name}: function at {a:#x} runs past its TU end {hi:#x}')
        return errors

    # ---- driver -------------------------------------------------------------------------
    def run(self):
        self.align_data()               # first: function evidence also reads .data vtables
        self.map_functions()
        self.collect_pairs()
        self.map_bss()
        self.rstart = {}
        self.map_data_symbols()
        self.check_functions()
        # Pairs from references inside functions that just became regional are not evidence.
        self.conflicts = []
        self.collect_pairs()
        self.map_bss()
        self.map_data_symbols()
        self.place_regional()
        symbols = self.build_symbols()
        rels = self.build_relocs(symbols)
        symbols.sort(key=lambda s: s.addr)
        # mwldarm encodes every blx with H=0; a call to a Thumb halfword at 2 mod 4 (H=1) can
        # only be kept by leaving the word unrelocated, which preserves the ROM bytes exactly.
        rels = [r for r in rels
                if not (r.kind == 'arm_call_thumb' and self.T.get(r.site, 4)[3] & 1)]
        sections = self.module_sections(rels)
        tus = self.build_delinks(symbols)
        aliases = self.port_aliases(symbols)
        errors = self.selfcheck(symbols, rels, sections, tus)
        return symbols, rels, sections, tus, aliases, errors

    def write(self, symbols, rels, sections, tus, aliases):
        self.model.mkdir(parents=True, exist_ok=True)
        head = ''.join(f'    {n:<12}start:0x{lo:08x} end:0x{hi:08x} kind:{k} align:{al}\n'
                       for n, lo, hi, k, al in sections)
        body = '\n'.join(f'{name}:\n' + ''.join(f'    {sec:<12}start:0x{lo:08x} end:0x{hi:08x}\n'
                                                for sec, lo, hi in secs) for name, secs in tus)
        (self.model / 'delinks.txt').write_text(head + '\n' + body)
        (self.model / 'symbols.txt').write_text(''.join(s.line() + '\n' for s in symbols))
        (self.model / 'relocs.txt').write_text(''.join(r.line() + '\n' for r in rels))
        alias = self.model / 'lcf_aliases.txt'
        if aliases is None:
            alias.unlink(missing_ok=True)
        else:
            alias.write_text(aliases)
        rel = f'../../{self.build}'
        (self.model / 'config.yaml').write_text(
            f'rom_config: ../../{self.extract}/config.yaml\nbuild_path: {rel}\n'
            f'delinks_path: {rel}/delinks\nmain_module:\n  name: main\n'
            f'  object: {rel}/build/arm9.bin\n  hash: {fxhash64(self.T.d)}\n'
            '  delinks: delinks.txt\n  symbols: symbols.txt\n  relocations: relocs.txt\n'
            'autoloads: []\noverlays: []\n')

    def report(self):
        print(f'region_port {self.region}: PAL {len(self.fs)} sized functions')
        for k, v in self.notes.items():
            print(f'  {k}: {v}')
        for c in self.conflicts:
            print(f'  CONFLICT {c}')
        print(f'  regional functions ({len(self.rext)}; PAL addr -> {self.region} addr, sizes):')
        for i, (t, size) in sorted(self.rext.items()):
            f = self.fs[i]
            why = self.strict_failures.get(i)
            print(f'    0x{f.addr:08x} -> 0x{t:08x}  {f.size:#7x} -> {size:#7x}  {f.name}  '
                  f'[{self.placed[i]}' + (f'; {why[0]}]' if why else ']'))


def extract(region, rom, dsd):
    """Unpack the regional original: extract_<r>/, extract_twl/<r>/, extract_raw/<r>/."""
    code, ext, twldir, _, _ = rom_rebuild.REGIONS[region]
    with open(rom, 'rb') as fh:
        if fh.read(16)[12:16] != code:
            sys.exit(f'{rom}: expected gamecode {code.decode()} for {region}')
    subprocess.run([dsd, 'rom', 'extract', '--rom', str(Path(rom).resolve()),
                    '--output-path', ext], cwd=ROOT, check=True)
    config = ROOT / ext / 'config.yaml'
    # dsd extract names TCM files even when this flat ARM9 has no split TCM binaries.
    text = config.read_text()
    for kind in ('itcm', 'dtcm'):
        if not (ROOT / ext / f'arm9/{kind}.bin').exists():
            text = re.sub(rf'(?m)^{kind}:\n  bin: [^\n]+\n  config: [^\n]+\n', '', text)
    config.write_text(text)
    r = subprocess.run([sys.executable, 'tools/twl.py', str(rom), '--out', twldir,
                        '--arm9', f'{ext}/arm9/arm9.bin'], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        sys.exit(f'tools/twl.py failed on {rom}:\n{r.stdout[-2000:]}{r.stderr}')
    rom_rebuild.capture(rom, region)


def settle(model, dsd):
    """dsd rejects some thumb 'functions' that are really literal-pool words once they sit at a
    new address (it accepts the PAL spelling of the same bytes). Demote each such function to an
    unknown, size-0 entry (as PAL already does for 0x0200457c) until dsd delinks cleanly."""
    dsd = dsd or str(dsd_path())
    sym = model / 'symbols.txt'
    region = model.name.split('_')[-1]
    dst = ROOT / 'build' / region / 'build' / 'arm9.bin'
    dst.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(ROOT / f'extract_{region}/arm9/arm9.bin', dst)
    demoted = []
    for _ in range(200):
        o = subprocess.run([dsd, 'delink', '-c', str(model / 'config.yaml')], capture_output=True,
                           text=True, cwd=ROOT)
        m = re.search(r'function (\S+) could not be analyzed', o.stdout + o.stderr)
        if not m:
            if o.returncode:
                sys.exit('dsd delink failed:\n' + (o.stdout + o.stderr)[-600:])
            break
        t = sym.read_text()
        t2 = re.sub(r'^(%s kind:function\((?:thumb|arm)),size=0x[0-9a-f]+\)' % re.escape(m[1]),
                    r'\1,size=0x0,unknown)', t, count=1, flags=re.M)
        if t2 == t:
            sys.exit(f'cannot demote {m[1]}')
        sym.write_text(t2)
        demoted.append(m[1])
    print(f'  demoted to unknown (dsd cannot analyze at the new address): {len(demoted)} {demoted}')


def region_rom(region):
    """Find the sole supplied root-level NDS image with the region's game code."""
    code = rom_rebuild.REGIONS[region][0]
    matches = []
    for path in ROOT.glob('*.nds'):
        try:
            if path.read_bytes()[12:16] == code:
                matches.append(path)
        except OSError:
            continue
    if len(matches) != 1:
        sys.exit(f'expected one supplied root .nds with game code {code.decode()}, found '
                 f'{len(matches)}; pass --extract ORIGINAL.nds')
    return matches[0]

def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument("--region", required=True, choices=list(rom_rebuild.REGIONS))
    ap.add_argument('--extract', metavar='ORIG.nds', help='unpack this original before porting')
    ap.add_argument('--dsd', help='dsd binary')
    a = ap.parse_args()
    dsd = a.dsd or str(dsd_path())
    if a.extract:
        extract(a.region, a.extract, dsd)
        return 0
    if a.region == "pal":
        ap.error("--region pal is only valid with --extract")

    _, ext, twldir, rawdir, _ = rom_rebuild.REGIONS[a.region]
    required = (ROOT / ext / 'arm9/arm9.bin', ROOT / twldir / 'arm9i.bin',
                ROOT / rawdir / 'banner.bin')
    if not all(path.is_file() for path in required):
        extract(a.region, region_rom(a.region), dsd)

    port = Port(a.region)
    symbols, rels, sections, tus, aliases, errors = port.run()
    port.report()
    if errors:
        print(f'SELF-CHECK FAILED ({len(errors)}):')
        for error in errors[:50]:
            print('  ' + error)
        return 1
    port.write(symbols, rels, sections, tus, aliases)
    settle(port.model, dsd)
    print(f'  wrote {port.model.relative_to(ROOT)}: {len(symbols)} symbols, {len(rels)} relocations, '
          f'{len(tus)} TUs; self-check passed')
    return 0


if __name__ == '__main__':
    sys.exit(main())
