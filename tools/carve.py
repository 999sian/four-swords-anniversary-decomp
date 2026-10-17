#!/usr/bin/env python3
"""Carve translation units out of dsd/arm9/delinks.txt, keeping the relink byte-identical.

 carve.py list units: path, text/data range, function count
 carve.py probe LO HI ranges data symbols exclusively owned by code refs
 carve.py PATH LO HI [--data auto|none|LO-HI] [--no-verify]
 append a text unit and optional auto-owned .data range
 carve.py add-data PATH LO HI [--no-verify] add a data-only unit
 carve.py rm PATH drop a unit
 carve.py from-tsv [--apply] / from-src [--apply] propose code units

Rules: one .text and one .data range per file; data-only files are allowed.
Existing .data ranges stay monotone in the delinks file and 4-byte aligned.
Text bounds are function boundaries; data bounds are data-symbol boundaries.
"""
import argparse, bisect, glob, re, subprocess, sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEL = ROOT / "dsd/arm9/delinks.txt"
SYM = ROOT / "dsd/arm9/symbols.txt"
REL = ROOT / "dsd/arm9/relocs.txt"
TSV = ROOT / "docs/decomp"
SYM_RE = re.compile(r"^(\S+) kind:(function|label|data|bss)(?:\(([^)]*)\))?\s+addr:(0x[0-9a-fA-F]+)")
SEC_RE = re.compile(r"^\s+(\.\w+)\s+start:(0x[0-9a-f]+)\s+end:(0x[0-9a-f]+)")
REL_RE = re.compile(r"from:(0x[0-9a-f]+) kind:\S+ to:(0x[0-9a-f]+)")


def hx(s):
    return int(s, 0)


# ---- delinks.txt ------------------------------------------------------------------------------
def parse_delinks():
    """-> (header lines, {path: {section: (lo, hi)}}) ; options (categories/complete) are not used here."""
    head, files, cur = [], {}, None
    for l in DEL.read_text().splitlines():
        if re.match(r"^[^\s#].*:$", l):
            cur = files.setdefault(l[:-1], {})
        elif cur is None:
            head.append(l)
        elif m := SEC_RE.match(l):
            cur[m[1]] = (hx(m[2]), hx(m[3]))
    while head and not head[-1].strip():
        head.pop()
    return head, files


def delinks_order(item, files):
    path, secs = item
    if ".text" in secs:
        return secs[".text"][0], 0, 0
    if set(secs) == {".bss"}:
        return 1 << 32, 1, secs[".bss"][0]
    lo, hi = secs[".data"]
    following = (v[".text"][0] for v in files.values()
                 if ".text" in v and ".data" in v and v[".data"][0] >= hi)
    return min(following, default=1 << 32), -1, lo


def write_delinks(head, files):
    out = list(head)
    for path, secs in sorted(files.items(), key=lambda item: delinks_order(item, files)):
        out += ["", f"{path}:"]
        out += [f"    {n:<11} start:{lo:#010x} end:{hi:#010x}" for n, (lo, hi) in secs.items()]
    DEL.write_text("\n".join(out) + "\n")


# ---- symbols / references ---------------------------------------------------------------------
class Ctx:
    def __init__(self, head):
        self.syms = []
        for l in SYM.read_text().splitlines():
            m = SYM_RE.match(l)
            if m:
                sz = re.search(r"size=(0x[0-9a-f]+)", m[3] or "")
                self.syms.append((hx(m[4]), m[2], hx(sz[1]) if sz else 0, m[1]))
        self.syms.sort()
        self.funcs = sorted(s[0] for s in self.syms if s[1] == "function")
        self.dlo, self.dhi = next((hx(m[2]), hx(m[3])) for l in head if (m := SEC_RE.match(l)) and m[1] == ".data")
        ds = [s for s in self.syms if self.dlo <= s[0] < self.dhi]
        self.starts = [s[0] for s in ds]
        self.ext = [(s[0], ds[i + 1][0] if i + 1 < len(ds) else self.dhi) for i, s in enumerate(ds)]
        self.refs = [[] for _ in ds]  # per data symbol: `from` addresses of everything pointing into it
        for l in REL.read_text().splitlines():
            m = REL_RE.match(l)
            if m and self.dlo <= (t := hx(m[2])) < self.dhi:
                self.refs[self.idx(t)].append(hx(m[1]))

    def idx(self, a):
        return bisect.bisect_right(self.starts, a) - 1 if self.dlo <= a < self.dhi else None

    def nfuncs(self, lo, hi):
        return bisect.bisect_left(self.funcs, hi) - bisect.bisect_left(self.funcs, lo)

    def probe(self, lo, hi):
        """Data symbol owned <=> >=1 reference and every reference comes from [lo,hi) or from owned data."""
        owned, changed = set(), True
        while changed:
            changed = False
            for i, rs in enumerate(self.refs):
                if i not in owned and rs and all(lo <= f < hi or self.idx(f) in owned for f in rs):
                    owned.add(i)
                    changed = True
        # unreferenced symbols sandwiched between owned ones (padding, unnamed tails)
        owned |= {i for i in range(1, len(self.refs) - 1) if not self.refs[i] and i - 1 in owned and i + 1 in owned}
        runs, run = [], None
        for i in sorted(owned):
            if run and i == run[1] + 1:
                run[1] = i
            else:
                run = [i, i]
                runs.append(run)
        res = []
        for a, b in runs:
            s, e = (self.ext[a][0] + 3) & ~3, self.ext[b][1] & ~3
            if e > s:
                res.append((s, e))
        return res


def verify():
    r = subprocess.run(["make", "-s", "verify"], cwd=ROOT, capture_output=True, text=True)
    return r.returncode == 0, r.stdout + r.stderr


def try_write(head, files, label):
    old = DEL.read_text()
    write_delinks(head, files)
    ok, log = verify()
    if not ok:
        DEL.write_text(old)
    print(("OK   " if ok else "FAIL ") + label + ("" if ok else f", reverted\n{log[-500:]}"))
    return ok


def fmt(secs):
    return ", ".join(f"{n} {s:#010x}-{e:#010x}" for n, (s, e) in secs.items())


# ---- from-tsv ---------------------------------------------------------------------------------
def tsv_units(ctx):
    """{source: [(addr, size)]} from every docs/decomp/*.tsv, then ranges that don't collide."""
    fn_size = {s[0]: s[2] for s in ctx.syms if s[1] == "function"}
    by_src = defaultdict(list)
    for f in sorted(glob.glob(str(TSV / "*.tsv"))):
        for line in open(f):
            c = line.rstrip("\n").split("\t")
            if len(c) < 6 or not c[0].startswith("0x") or not c[5].startswith("src/"):
                continue
            a = hx(c[0])
            if a in fn_size:  # dsd knows it as a function start; otherwise the row is not a whole function
                by_src[c[5]].append(a)
    rng = {}
    for src, addrs in by_src.items():
        lo = min(addrs)
        hi = max(a + fn_size[a] for a in addrs)
        rng[src] = (lo, hi, len(set(addrs)))
    return rng


def from_tsv(apply):
    head, files = parse_delinks()
    ctx = Ctx(head)
    rng = tsv_units(ctx)
    keep = {}
    # a unit is dropped when its range overlaps another unit's range or an already-carved file
    items = sorted(rng.items(), key=lambda kv: kv[1][:2])
    for src, (lo, hi, n) in items:
        clash = [o for o, (l2, h2, _) in rng.items() if o != src and l2 < hi and lo < h2]
        clash += [p for p, s in files.items() if p != src and s[".text"][0] < hi and lo < s[".text"][1]]
        if clash:
            print(f"skip {src:34} {lo:#010x}-{hi:#010x} {n:3d} fn: overlaps {', '.join(clash[:3])}")
        else:
            keep[src] = (lo, hi, n)
    # global monotone .data chain over kept + already carved units, weight = bytes:
    # state = end of the last chosen real range; value = (bytes, {unit: range}).
    units = sorted([(files[p][".text"][0], p) for p in files if p not in keep] +
                   [(v[0], k) for k, v in keep.items()])
    dp = {0: (0, {})}
    for _, p in units:
        cands = [None] + ctx.probe(keep[p][0], keep[p][1]) if p in keep else [files[p].get(".data")]
        nxt = {}
        for last, (w, ch) in dp.items():
            for c in cands:
                if c is None:
                    key, val = last, (w, ch)
                elif last <= c[0]:
                    key, val = c[1], (w + c[1] - c[0], {**ch, p: c})
                else:
                    continue
                if key not in nxt or nxt[key][0] < val[0]:
                    nxt[key] = val
        dp = nxt
    chosen = max(dp.values(), key=lambda v: v[0])[1]
    plan = []
    for src, (lo, hi, n) in sorted(keep.items(), key=lambda kv: kv[1][:2]):
        secs = {".text": (lo, hi)}
        if chosen.get(src):
            secs[".data"] = chosen[src]
        plan.append((src, secs, n))
        print(f"unit {src:34} {fmt(secs)}  {n} fn")
    if not apply:
        return
    for src, secs, _ in plan:
        files[src] = secs
        if not try_write(head, files, src):
            del files[src]


# ---- from-src ---------------------------------------------------------------------------------
SRC_RE = re.compile(r"//\s*rom:\s*(0x[0-9a-f]+)\s+(\S+)")


def src_owners():
    """{addr: source} for every `// rom: ADDR SYM` directive; a doubly-claimed addr is dropped."""
    claim = defaultdict(set)
    for f in sorted(glob.glob(str(ROOT / "src/**/*.c"), recursive=True) +
                    glob.glob(str(ROOT / "src/**/*.cpp"), recursive=True)):
        rel = str(Path(f).relative_to(ROOT))
        for l in open(f):
            if m := SRC_RE.search(l):
                claim[hx(m.group(1))].add(rel)
    dup = {a for a, s in claim.items() if len(s) > 1}
    return {a: next(iter(s)) for a, s in claim.items() if a not in dup}, dup


def src_runs(ctx):
    """[(source, lo, hi, nfn)] — maximal runs of functions *all* owned by one source and strictly
    adjacent (function[i].end == function[i+1].start).  Nothing else may fall inside."""
    owner, _ = src_owners()
    sz = {s[0]: s[2] for s in ctx.syms if s[1] == "function"}
    runs, cur = [], None
    for a in ctx.funcs:
        o = owner.get(a)
        end = a + sz.get(a, 0)
        if o and cur and cur[0] == o and cur[2] == a:
            cur[2], cur[3] = end, cur[3] + 1
            continue
        if cur:
            runs.append(cur)
        cur = [o, a, end, 1] if o else None
    if cur:
        runs.append(cur)
    return [(o, lo, cur_hi, n) for o, lo, cur_hi, n in runs]


def from_src(apply):
    head, files = parse_delinks()
    ctx = Ctx(head)
    runs = src_runs(ctx)
    best = {}
    for o, lo, hi, n in runs:
        if o not in best or (hi - lo) > (best[o][1] - best[o][0]):
            best[o] = (lo, hi, n)
    plan = []
    for o, (lo, hi, n) in sorted(best.items(), key=lambda kv: kv[1][0]):
        if o in files:
            # already carved: additive mode, never move a boundary an agent pinned by hand
            print(f"keep {o:30} {lo:#010x}-{hi:#010x} {n:3d} fn: already in delinks.txt")
            continue
        if any(s[".text"][0] < hi and lo < s[".text"][1] for p, s in files.items() if p != o):
            print(f"skip {o:30} {lo:#010x}-{hi:#010x} {n:3d} fn: overlaps an existing unit")
            continue
        extra = [r for r in runs if r[0] == o and r[1] != lo]
        if extra:
            print(f"note {o:30} other run(s) left in the gap: " +
                  ", ".join(f"{l:#x}-{h:#x} ({k} fn)" for _, l, h, k in extra))
        secs = {".text": (lo, hi)}
        prev = max((f[".data"][1] for f in files.values() if ".data" in f and f[".text"][0] < lo), default=0)
        nxt = min((f[".data"][0] for f in files.values() if ".data" in f and f[".text"][0] > lo), default=1 << 32)
        cand = [r for r in ctx.probe(lo, hi) if prev <= r[0] and r[1] <= nxt]
        if cand:
            secs[".data"] = max(cand, key=lambda r: r[1] - r[0])
        plan.append((o, secs, n))
    for o, secs, n in plan:
        print(f"unit {o:30} {fmt(secs)}  {n} fn")
    if not apply:
        return
    for o, secs, _ in plan:
        files[o] = secs
        if not try_write(head, files, f"{o}: {fmt(secs)}"):
            del files[o]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("probe"); p.add_argument("lo"); p.add_argument("hi")
    p = sub.add_parser("add"); p.add_argument("path"); p.add_argument("lo"); p.add_argument("hi")
    p.add_argument("--data", default="auto"); p.add_argument("--no-verify", action="store_true")
    p = sub.add_parser("add-data")
    p.add_argument("path"); p.add_argument("lo"); p.add_argument("hi")
    p.add_argument("--no-verify", action="store_true")
    p = sub.add_parser("rm"); p.add_argument("path")
    sub.add_parser("list")
    p = sub.add_parser("from-tsv"); p.add_argument("--apply", action="store_true")
    p = sub.add_parser("from-src"); p.add_argument("--apply", action="store_true")
    p = sub.add_parser("resize")
    p.add_argument("lo"); p.add_argument("hi")
    p.add_argument("--mode", default="arm", choices=["arm", "thumb"])
    p.add_argument("--apply", action="store_true")
    a = ap.parse_args()
    if a.cmd == "from-tsv":
        return from_tsv(a.apply)
    if a.cmd == "from-src":
        return from_src(a.apply)
    if a.cmd == "resize":
        return resize(hx(a.lo), hx(a.hi), a.mode, a.apply)
    head, files = parse_delinks()
    if a.cmd == "list":
        ctx = Ctx(head)
        for path, secs in files.items():
            if ".text" in secs:
                lo, hi = secs[".text"]
                print(f"{path:34} {ctx.nfuncs(lo, hi):4d} fn {fmt(secs)}")
            else:
                print(f"{path:34} data-only {fmt(secs)}")
        return
    if a.cmd == "rm":
        files.pop(a.path)
        return write_delinks(head, files)
    if a.cmd == "add-data":
        ctx = Ctx(head)
        lo, hi = hx(a.lo), hx(a.hi)
        if lo & 3 or hi & 3 or not ctx.dlo <= lo < hi <= ctx.dhi:
            sys.exit("data range must be increasing, 4-byte aligned, and inside .data")
        boundaries = {addr for addr, kind, _, _ in ctx.syms if kind == "data"}
        if (lo != ctx.dlo and lo not in boundaries) or (hi != ctx.dhi and hi not in boundaries):
            sys.exit("data range boundaries must be data symbols or module .data bounds")
        if a.path in files:
            sys.exit(f"{a.path} already in delinks.txt")
        if any(".data" in secs and lo < secs[".data"][1] and secs[".data"][0] < hi
               for secs in files.values()):
            sys.exit("data range overlaps an existing .data unit")
        files[a.path] = {".data": (lo, hi)}
        if a.no_verify:
            return write_delinks(head, files)
        if not try_write(head, files, f"{a.path}: {lo:#010x}-{hi:#010x}"):
            sys.exit(1)
        return
    ctx = Ctx(head)
    lo, hi = hx(a.lo), hx(a.hi)
    if a.cmd == "probe":
        for s, e in ctx.probe(lo, hi):
            print(f"  .data {s:#010x}-{e:#010x}  ({e - s:#x} bytes)")
        return
    for b in (lo, hi):
        if b not in ctx.funcs and b not in {s[0] for s in ctx.syms}:
            print(f"warning: {b:#x} is not a symbol boundary", file=sys.stderr)
    if a.path in files:
        sys.exit(f"{a.path} already in delinks.txt")
    secs = {".text": (lo, hi)}
    if a.data == "auto":
        prev = max((f[".data"][1] for f in files.values() if ".data" in f and f[".text"][0] < lo), default=0)
        nxt = min((f[".data"][0] for f in files.values() if ".data" in f and f[".text"][0] > lo), default=1 << 32)
        runs = [r for r in ctx.probe(lo, hi) if prev <= r[0] and r[1] <= nxt]
        if runs:
            secs[".data"] = max(runs, key=lambda r: r[1] - r[0])
    elif a.data != "none":
        d0, d1 = a.data.split("-")
        secs[".data"] = (hx(d0), hx(d1))
    files[a.path] = secs
    if a.no_verify:
        return write_delinks(head, files)
    if not try_write(head, files, f"{a.path}: {fmt(secs)}"):
        sys.exit(1)


def resize(lo, hi, mode, apply):
    """Materialise missing function entries for [lo,hi) from the Ghidra cache decomp/<lo>_<hi>.c.

    dsd derives a symbol's size from the next symbol's address, so inserting an entry in address
    order shrinks the lumpy parents automatically.  REFUSES (never warns) to insert where the
    address already carries any symbol: dsd rejects that with `multiple symbols at ...`, and that
    rejection is the only thing between a resize and a silently wrong symbol table.  Whether the
    occupying .L_ label or data_ default is real is a per-address call with evidence, not something
    this tool should guess -- see docs/PROGRESS.md, "The 92-address obstruction".
    """
    # The Ghidra cache is split into cluster-sized files, not one per window, so gather every
    # file whose declared range lies inside [lo,hi).
    starts = set()
    for f in sorted((ROOT / 'decomp').glob('0x*.c')):
        m = re.match(r'0x([0-9a-f]{8})_0x([0-9a-f]{8})', f.name)
        if not m:
            continue
        a, b = int(m.group(1), 16), int(m.group(2), 16)
        if a < lo or b > hi:
            continue
        starts |= {int(x, 16) for x in re.findall(r'==== \S+ @ (0x[0-9a-f]+)\s+size', f.read_text())}
    starts = sorted(starts)
    if not starts:
        sys.exit(f'no Ghidra cache covers 0x{lo:08x}-0x{hi:08x} -- regenerate decomp/ first')
    lines = (ROOT / 'dsd/arm9/symbols.txt').read_text().split('\n')
    occupied = {}
    for l in lines:
        m = re.match(r'(\S+) kind:\S+ addr:(0x[0-9a-f]+)', l)
        if m:
            occupied.setdefault(int(m.group(2), 16), []).append(m.group(1))
    add = [a for a in starts if a not in occupied]
    for a in starts:
        if a in occupied:
            print(f'refuse {a:#010x}: already carries {", ".join(occupied[a])}')
    print(f'{len(add)} entr(y/ies) to insert, {len(starts) - len(add)} refused, '
          f'of {len(starts)} Ghidra starts')
    if not add or not apply:
        return
    for a in sorted(add, reverse=True):
        line = f'func_{a:08x} kind:function({mode},size=0x0) addr:{a:#010x}'
        pos = len(lines)
        for i, l in enumerate(lines):
            m = re.match(r'\S+ kind:\S+ addr:(0x[0-9a-f]+)', l)
            if m and int(m.group(1), 16) > a:
                pos = i
                break
        lines.insert(pos, line)
    (ROOT / 'dsd/arm9/symbols.txt').write_text('\n'.join(lines))
    print('written; `make verify` is the only acceptance test for this')


if __name__ == "__main__":
    main()
