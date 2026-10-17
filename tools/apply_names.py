#!/usr/bin/env python3
"""Merge docs/names/*.txt proposals into a dsd symbols.txt (by ADDRESS).

    python3 tools/apply_names.py            # merge only
    python3 tools/apply_names.py --verify   # merge + delink/lcf/link byte-neutrality experiment

Reads   dsd/arm9/symbols.txt (never modified) and docs/names/*.txt
Writes  dsd_names/arm9/symbols.txt   merged symbols (scratch dsd config, see docs/NAMING.md)
        dsd_names/apply_report.txt   applied / unchanged / skipped / conflicting, with reasons

Policy, sanitization and re-run instructions: docs/NAMING.md.
"""
import argparse, collections, os, re, shutil, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from build_paths import aliases, dsd_path, scratch_dir, temp_scratch_dir, wire

DSD_IN = ROOT / "dsd/arm9"
DSD_OUT = ROOT / "dsd_names/arm9"
NAMES = os.environ.get("APPLY_NAMES_DIR", f"{ROOT}/docs/names")  # override only for experiments
CONF = {"high": 0, "medium": 1, "low": 2}
# tier: lower wins. Same tier -> higher confidence wins. Same tier and confidence -> unresolved, neither applied.
TIER = {"assert": 0, "wm_api": 0, "rtti": 1, "string": 2, "structural": 3, "placeholder": 4}

SYM_RE = re.compile(r"^(\S+) kind:(function|label|data|bss)(?:\(([^)]*)\))?\s+addr:(0x[0-9a-fA-F]+)")
PROP_A = re.compile(r"^(\S+) kind:(function|data|bss|label)(?:\(([^)]*)\))?\s+addr:(0x[0-9a-fA-F]+)\s*(?:#\s*(.*))?$")
PROP_B = re.compile(r"^(0x[0-9a-fA-F]+)\s+(\S+)\s+(high|medium|low)\b\s*(.*)$")
PLACEHOLDER_DSD = re.compile(r"^(func|data)_[0-9a-f]{8}(_unk)?$|^\.L_|^_[0-9a-f]{8}$")
PLACEHOLDER_PROP = re.compile(r"Cls_[0-9a-fA-F]{6,8}|^(MainMode|SubMode)\d\d")


def sanitize(name):
    """Linker-safe identifier [A-Za-z_][A-Za-z0-9_]*: '::' -> '_' (dropped before '__'), '~' -> 'dtor_', other illegal chars -> '_'."""
    n = re.sub(r"[^A-Za-z0-9_]", "_", re.sub(r"::(?!__)", "_", name).replace("::", "").replace("~", "dtor_"))
    return "_" + n if n[0].isdigit() else n


class Sym:
    def __init__(self, line):
        m = SYM_RE.match(line)
        self.line, self.name, self.kind, self.opts, self.addr = line, m[1], m[2], m[3] or "", int(m[4], 16)
        self.thumb = "thumb" in self.opts.split(",")

    def renamed(self, new):
        return new + self.line[len(self.name):]


def parse_syms(path):
    return [Sym(l.rstrip("\n")) for l in open(path) if SYM_RE.match(l)]


class Prop:
    def __init__(self, addr, raw, conf, src, kind, opts, where):
        self.addr, self.raw, self.conf, self.kind, self.opts, self.where = addr, raw, conf, kind, opts, where
        self.name = sanitize(raw)
        self.placeholder = bool(PLACEHOLDER_PROP.search(raw))
        self.src = src
        self.tier = TIER["placeholder" if self.placeholder else src]
        self.key = (self.tier, CONF[conf])

    def size(self):
        m = re.search(r"size=(0x[0-9a-f]+)", self.opts)
        return int(m[1], 16) if m else None


def parse_proposals(warn):
    props = []
    for fn in sorted(os.listdir(NAMES)):
        if not fn.endswith(".txt"):
            continue
        section = ""
        for no, line in enumerate(open(f"{NAMES}/{fn}"), 1):
            line = line.rstrip("\n")
            where = f"{fn}:{no}"
            if line.startswith("# ----"):
                section = line
                continue
            if not line.strip() or line.startswith("#"):
                continue
            if fn == "string_anchors.txt":
                m = PROP_B.match(line)
                if not m:
                    warn.append(f"{where}: unparseable line")
                    continue
                addr, raw, conf = int(m[1], 16), m[2], m[3]
                kind, opts = None, ""
                src = "assert" if "assert" in section else "wm_api" if raw.startswith("WM_") else "string"
            else:
                m = PROP_A.match(line)
                if not m:
                    warn.append(f"{where}: unparseable line")
                    continue
                raw, kind, opts, addr, cm = m[1], m[2], m[3] or "", int(m[4], 16), m[5] or ""
                c = re.search(r"conf=(high|medium|med|low)\b", cm) or re.search(r",\s*(high|medium|low)\b", cm)
                if not c:
                    warn.append(f"{where}: no confidence tag, assuming low")
                conf = {"med": "medium"}.get(c[1], c[1]) if c else "low"
                src = "rtti" if fn == "rtti_symbols.txt" else "structural"
            props.append(Prop(addr, raw, conf, src, kind, opts, where))
    return props


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--min-conf", choices=list(CONF), default="low", help="drop proposals below this confidence")
    ap.add_argument("--verify", action="store_true", help="run the delink/lcf/link byte-neutrality experiment")
    ap.add_argument("--in-place", action="store_true",
                    help="write merged names into dsd/arm9/symbols.txt itself (backing up symbols.txt.orig, reading from it)")
    args = ap.parse_args()

    global DSD_OUT
    src_syms = f"{DSD_IN}/symbols.txt"
    if args.in_place:
        DSD_OUT = DSD_IN
        orig = f"{DSD_IN}/symbols.txt.orig"
        if not os.path.exists(orig):
            shutil.copy(src_syms, orig)  # pristine dsd names; the merge always reads from here
        src_syms = orig

    warn, applied, unchanged, skipped, conflicts = [], [], [], [], []
    syms = parse_syms(src_syms)
    by_addr = {s.addr: s for s in syms}
    order = sorted(by_addr)
    assert order == [s.addr for s in syms], "dsd symbols.txt is expected to be address-sorted"
    data_lo, data_hi = None, None
    for l in open(f"{DSD_IN}/delinks.txt"):
        m = re.match(r"\s*\.data\s+start:(0x[0-9a-f]+)\s+end:(0x[0-9a-f]+)", l)
        if m:
            data_lo, data_hi = int(m[1], 16), int(m[2], 16)
            break  # module-level section comes first; per-file .data entries follow
    assert data_lo, "no .data section in delinks.txt"

    props = [p for p in parse_proposals(warn) if CONF[p.conf] <= CONF[args.min_conf]]

    def containing(addr):
        lo, hi = 0, len(order)
        while lo < hi:
            mid = (lo + hi) // 2
            if order[mid] <= addr:
                lo = mid + 1
            else:
                hi = mid
        return by_addr[order[lo - 1]] if lo else None

    # 1. address normalisation (odd Thumb pointers) and per-address resolution
    cands = collections.defaultdict(list)
    for p in props:
        if p.addr & 1:
            t = by_addr.get(p.addr - 1)
            if t and t.thumb and t.kind == "function":
                p.addr -= 1
            elif p.kind == "function":
                skipped.append((p, "odd function address but no Thumb function symbol at addr-1"))
                continue  # odd data addresses (byte strings) are legitimate and kept as-is
        cands[p.addr].append(p)

    resolved = {}
    for addr, cs in sorted(cands.items()):
        cs.sort(key=lambda p: p.key)
        best = [p for p in cs if p.key == cs[0].key]
        if len({p.name for p in best}) > 1:
            conflicts.append((addr, "unresolved tie, nothing applied", cs))
            continue
        resolved[addr] = best[0]
        if len({p.name for p in cs}) > 1:
            conflicts.append((addr, f"kept {best[0].name}", cs))

    # 2. decide what each address does
    plan = {}  # addr -> (Prop, existing Sym or None)
    for addr, p in resolved.items():
        s = by_addr.get(addr)
        is_func = p.kind == "function"
        if s:
            if s.kind == "label":
                skipped.append((p, f"dsd symbol {s.name} is a label")); continue
            if s.kind == "bss" or (p.kind and (s.kind == "function") != is_func):
                skipped.append((p, f"kind mismatch: proposal {p.kind}, dsd {s.kind}({s.opts})")); continue
            if not p.kind and s.kind == "bss":
                skipped.append((p, "dsd symbol is bss")); continue
            if not PLACEHOLDER_DSD.match(s.name):
                (unchanged if s.name == p.name else skipped).append(
                    (p, "already named by dsd") if s.name == p.name else (p, f"dsd already has real name {s.name}"))
                continue
            if s.kind == "function" and p.size() is not None and f"size={p.size():#x}" not in s.opts:
                warn.append(f"{p.where}: {p.name} size {p.size():#x} != dsd {s.name}({s.opts}); dsd wins")
            plan[addr] = (p, s)
        else:
            c = containing(addr)
            if is_func:
                skipped.append((p, f"not a symbol start (inside {c.name if c else '?'}); function names are never guessed onto non-starts"))
            elif not (data_lo <= addr < data_hi):
                skipped.append((p, "data address outside .data (code region)"))
            elif not c or c.kind != "data" or c.opts != "any":
                skipped.append((p, f"inside non-splittable symbol {c.name if c else '?'}"))
            else:
                plan[addr] = (p, None)

    # 3. name collisions: winner (strictly best key) keeps the plain name, everyone else gets _<addr8>
    taken = collections.Counter(s.name for s in syms if s.addr not in plan)
    groups = collections.defaultdict(list)
    for addr, (p, _) in plan.items():
        groups[p.name].append(p)
    final = {}
    for name, ps in groups.items():
        ps.sort(key=lambda p: (p.key, p.addr))
        clash = taken[name] > 0
        for i, p in enumerate(ps):
            plain_ok = not clash and (len(ps) == 1 or (i == 0 and ps[0].key < ps[1].key))
            final[p.addr] = name if plain_ok else f"{name}_{p.addr:08x}"
            if not plain_ok:
                conflicts.append((p.addr, f"name collision on {name}: suffixed -> {final[p.addr]}", [p]))

    # 4. write merged symbols
    out = []
    for s in syms:
        if s.addr in plan and plan[s.addr][1] is not None:
            out.append(s.renamed(final[s.addr]))
        else:
            out.append(s.line)
        # new data symbols slot in after the last symbol whose address is below them
    new = {a: f"{final[a]} kind:data(any) addr:{a:#010x}" for a, (p, s) in plan.items() if s is None}
    merged = [(s.addr, 0, l) for s, l in zip(syms, out)] + [(a, 1, l) for a, l in new.items()]
    merged.sort(key=lambda t: t[:2])
    os.makedirs(DSD_OUT, exist_ok=True)
    for f in ("delinks.txt", "relocs.txt"):  # keep the scratch config in step with dsd/ (config.yaml is hand-edited, never copied)
        if DSD_OUT != DSD_IN:
            shutil.copy(f"{DSD_IN}/{f}", f"{DSD_OUT}/{f}")
    with open(f"{DSD_OUT}/symbols.txt", "w") as f:
        f.writelines(l + "\n" for _, _, l in merged)

    # 5. report
    stats = collections.Counter()
    for addr, (p, s) in plan.items():
        stats[(p.src + ("/placeholder" if p.placeholder else ""), "new-data" if s is None else s.kind, p.conf)] += 1
    with open(f"{ROOT}/dsd_names/apply_report.txt", "w") as f:
        w = lambda *a: print(*a, file=f)
        w(f"# apply_names report: {len(props)} proposals -> {len(plan)} applied "
          f"({sum(1 for a,(p,s) in plan.items() if s)} renames, {len(new)} new data symbols), "
          f"{len(unchanged)} unchanged, {len(skipped)} skipped, {len(conflicts)} conflict/collision entries")
        w("\n## counts (source, target kind, confidence)")
        for k, v in sorted(stats.items()):
            w(f"{v:6d}  {k[0]:22s} {k[1]:9s} {k[2]}")
        w("\n## warnings"); [w(x) for x in warn]
        w("\n## conflicts / collisions")
        for addr, why, cs in conflicts:
            w(f"{addr:#010x}  {why}")
            for p in cs:
                w(f"    {p.name:60s} {p.src:10s} {p.conf:6s} {p.where}")
        w("\n## skipped")
        for p, why in sorted(skipped, key=lambda t: t[0].addr):
            w(f"{p.addr:#010x}  {p.raw}  [{p.src} {p.conf} {p.where}]: {why}")
        w("\n## unchanged (dsd already had this name)")
        for p, _ in unchanged:
            w(f"{p.addr:#010x}  {p.raw}")
        w("\n## applied: addr  old -> new  [source conf]  (qualified name if sanitized)")
        for addr, (p, s) in sorted(plan.items()):
            q = f"  <{p.raw}>" if p.raw != final[addr] else ""
            w(f"{addr:#010x}  {s.name if s else '(new data)'} -> {final[addr]}  [{p.src}{'/placeholder' if p.placeholder else ''} {p.conf}]{q}")
    print(open(f"{ROOT}/dsd_names/apply_report.txt").readline().rstrip())
    for k, v in sorted(stats.items()):
        print(f"{v:6d}  {k[0]:22s} {k[1]:9s} {k[2]}")
    print(f"wrote {DSD_OUT}/symbols.txt, dsd_names/apply_report.txt")
    if args.verify:
        assert not args.in_place, "--verify is the scratch-config experiment; use `make verify` after --in-place"
        verify(f"{DSD_OUT}/symbols.txt", set(final.values()))


# ---- byte-neutrality experiment -------------------------------------------------------------------------
DSD = str(dsd_path())


def get_ccbin():
    return aliases(ROOT)["bin"]


def run(cmd, cwd, **kw):
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, **kw)
    return r


def link(symtext, tag, link_root):
    """delink + lcf + mwldarm using dsd_names/arm9/config.yaml; returns linked arm9.bin bytes and ELF bytes."""
    open(f"{DSD_OUT}/symbols.txt", "w").write(symtext)
    cfg = f"{link_root}/dsd_names/arm9/config.yaml"
    shutil.copy(f"{ROOT}/extract/arm9/arm9.bin", f"{ROOT}/build_names/build/arm9.bin")
    for sub in ("delink", "lcf"):
        r = run([DSD, sub, "-c", cfg], link_root)
        assert r.returncode == 0, f"dsd {sub} failed: {r.stderr[-400:]}"
    work = str(temp_scratch_dir(f"apply_names_{tag}", root=ROOT))
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(f"{work}/build")
    objs = open(f"{ROOT}/build_names/objects.txt").read().split()
    ccbin = get_ccbin()
    r = run([f"{ccbin}/wibo", f"{ccbin}/mwccarm/2.0/sp1p5/mwldarm.exe", "-main", "Entry",
             f"{link_root}/build_names/arm9.lcf"] + [o.strip('"') for o in objs], work)
    assert r.returncode == 0, f"mwldarm failed: {r.stdout[-600:]}"
    return open(f"{work}/build/arm9.bin", "rb").read(), open(f"{work}/a.out.elf", "rb").read()


def diff_count(a, b):
    return sum(x != y for x, y in zip(a, b)) + abs(len(a) - len(b))


def verify(merged, names):
    paths = wire(ROOT)
    link_root = str(paths["root"])
    rom = open(f"{ROOT}/extract/arm9/arm9.bin", "rb").read()
    merged_txt = open(merged).read()
    base_bin, base_elf = link(open(f"{DSD_IN}/symbols.txt").read(), "base", link_root)
    mrg_bin, mrg_elf = link(merged_txt, "merged", link_root)
    in_elf = sum(1 for n in names if b"\0" + n.encode() + b"\0" in mrg_elf)
    print(f"baseline arm9.bin vs ROM : {diff_count(base_bin, rom)} differing bytes (sizes {len(base_bin)}/{len(rom)})")
    print(f"merged   arm9.bin vs ROM : {diff_count(mrg_bin, rom)} differing bytes (sizes {len(mrg_bin)}/{len(rom)})")
    print(f"merged   vs baseline     : {diff_count(mrg_bin, base_bin)} differing bytes")
    print(f"applied names present in linked ELF strtab: {in_elf}/{len(names)}")


if __name__ == "__main__":
    main()
