#!/usr/bin/env python3
"""Apply the evidence-based name overlay `docs/decomp/w3_names.tsv` to `dsd/arm9/symbols.txt`.

Every row names an already-MATCH function that dsd still calls `func_XXXXXXXX`/`data_XXXXXXXX`.
Renaming a symbol is cosmetic: it changes what the delinked objects *call* a function, never a
byte of the relinked image (docs/WORKFLOW.md invariant #2), and `tools/verify_matches.py` never
looks at names at all (it recompiles sources and compares bytes). So this pass cannot change
`make verify` or the MATCH set; `--verify` proves the byte-neutrality directly with a control.

Two scopes (the `scope` column of the overlay):
  * `safe`       — no source file imports the symbol's current `func_` name, so renaming keeps
                   `make link-src`/`make report` green as well. Applied by default.
  * `source-ref` — a carved unit's source still calls the function by its `func_` name; renaming
                   the symbol would leave that call undefined at link-src until the source adopts
                   the real name. Applied only with `--all`, which prints the affected units.

Rules (same spirit as tools/apply_name_tables.py):
  * a row is applied only when symbols.txt still has a generic `func_`/`data_` name at the
    address — a real name a sibling already gave is never overwritten;
  * a proposed name already used at another address is skipped (dsd would emit a duplicate);
  * kind/addr/size and the rest of the line are kept verbatim; only the name token changes.

usage:
  python3 tools/apply_names_w3.py                # dry run: report what safe rows would change
  python3 tools/apply_names_w3.py --all          # dry run incl. source-ref rows
  python3 tools/apply_names_w3.py --verify        # scratch relink byte-neutrality proof (+control)
  python3 tools/apply_names_w3.py --apply         # write dsd/arm9/symbols.txt + make verify, restore on fail
"""
import argparse
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from build_paths import aliases, dsd_path, scratch_dir, temp_scratch_dir, wire

SYM = ROOT / "dsd/arm9/symbols.txt"
OVERLAY = ROOT / "docs/decomp/w3_names.tsv"
DSD_DEFAULT = dsd_path()
SYM_RE = re.compile(r"^(\S+)(\s+kind:\S+\s+addr:(0x[0-9a-f]+).*)$")


def read_overlay():
    rows = []
    for i, line in enumerate(OVERLAY.read_text(errors="replace").splitlines(), 1):
        if not line.strip() or line.startswith("#"):
            continue
        f = line.split("\t")
        if len(f) < 5 or not f[0].startswith("0x"):
            continue
        rows.append((int(f[0], 16), f[1].strip(), f[2], f[3], f[4].strip()))  # addr,name,klass,conf,scope
    return rows


def plan(rows, use_all):
    """Return (new_lines, applied, log) computing the renames against the current symbols.txt."""
    lines = SYM.read_text().splitlines()
    idx, taken = {}, {}
    for k, l in enumerate(lines):
        if m := SYM_RE.match(l):
            idx[int(m.group(3), 16)] = k
            taken[m.group(1)] = int(m.group(3), 16)
    applied, log = [], []
    skip_scope = skip_named = skip_missing = skip_clash = 0
    for addr, name, klass, conf, scope in rows:
        if scope != "safe" and not use_all:
            skip_scope += 1
            continue
        k = idx.get(addr)
        if k is None:
            skip_missing += 1
            log.append(f"  no symbol at 0x{addr:08x} ({klass})")
            continue
        cur = lines[k].split()[0]
        if not cur.startswith(("func_", "data_")):
            skip_named += 1  # a real name already lives here (sibling named it); never clobber
            continue
        if name in taken and taken[name] != addr:
            skip_clash += 1
            log.append(f"  0x{addr:08x}: '{name}' already used by 0x{taken[name]:08x}")
            continue
        m = SYM_RE.match(lines[k])
        lines[k] = name + m.group(2)
        taken.pop(cur, None)
        taken[name] = addr
        applied.append((addr, cur, name, klass, scope))
    stats = dict(applied=len(applied), skip_scope=skip_scope, skip_named=skip_named,
                 skip_missing=skip_missing, skip_clash=skip_clash)
    return lines, applied, stats, log


def scratch_verify(new_lines, dsd):
    """Relink the pure delinked objects with the renamed symbols; must equal ROM and the
    baseline link byte for byte. A one-byte control proves the comparison is not vacuous."""
    S = temp_scratch_dir("W3.names", "hv_apply", root=ROOT)
    shutil.rmtree(S, ignore_errors=True)
    (S / "dsd/arm9").mkdir(parents=True)
    (S / "build/build").mkdir(parents=True)
    rom = (ROOT / "extract/arm9/arm9.bin").read_bytes()
    for f in ("delinks.txt", "relocs.txt"):
        shutil.copy(ROOT / "dsd/arm9" / f, S / "dsd/arm9" / f)
    (S / "build/build/arm9.bin").write_bytes(rom)
    paths = wire(ROOT)
    link_alias = paths["root"]
    bin_alias = paths["bin"]
    cfg_src = (ROOT / "dsd/arm9/config.yaml").read_text().splitlines()
    out = []
    for l in cfg_src:
        if l.startswith("rom_config:"):
            out.append(f"rom_config: {link_alias}/extract/config.yaml")
        elif l.startswith("build_path:"):
            out.append(f"build_path: {S}/build")
        elif l.startswith("delinks_path:"):
            out.append(f"delinks_path: {S}/build/delinks")
        elif "object:" in l:
            out.append(f"  object: {S}/build/build/arm9.bin")
        else:
            out.append(l)
    cfg = S / "dsd/arm9/config.yaml"
    cfg.write_text("\n".join(out) + "\n")
    ld = [f"{bin_alias}/wibo", f"{bin_alias}/mwccarm/dsi/1.2p1/mwldarm.exe"]

    def link(symtext):
        (S / "dsd/arm9/symbols.txt").write_text(symtext)
        for sub in ("delink", "lcf"):
            r = subprocess.run([str(dsd), sub, "-c", str(cfg)], capture_output=True, text=True)
            assert r.returncode == 0, f"dsd {sub}: {r.stderr[-300:]}"
        work = S / "build/ver"
        shutil.rmtree(work, ignore_errors=True)
        (work / "build").mkdir(parents=True)
        objs = sorted(str(p) for p in (S / "build/delinks").rglob("*.o"))
        r = subprocess.run(ld + ["-main", "_start", "-o", "ver.elf",
                                  f"{S}/build/arm9.lcf"] + objs, cwd=work, capture_output=True, text=True)
        assert r.returncode == 0, f"mwldarm: {r.stdout[-400:]}"
        return (work / "build/arm9.bin").read_bytes()

    base = link(SYM.read_text())
    renamed = link("\n".join(new_lines) + "\n")
    dc = lambda a, b: sum(x != y for x, y in zip(a, b)) + abs(len(a) - len(b))
    print(f"baseline relink vs ROM     : {dc(base, rom)} differing byte(s)")
    print(f"renamed  relink vs ROM     : {dc(renamed, rom)} differing byte(s)")
    print(f"renamed  relink vs baseline: {dc(renamed, base)} differing byte(s)")
    ctrl = bytearray(base); ctrl[0x100] ^= 0xFF
    print(f"control (1 byte flipped)   : {dc(bytes(ctrl), base)} differing byte(s)  <- comparison is live")
    ok = dc(renamed, rom) == 0 and dc(renamed, base) == 0 and dc(bytes(ctrl), base) == 1
    print("BYTE-NEUTRAL" if ok else "FAILED")
    return ok


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--all", action="store_true", help="include source-ref rows")
    ap.add_argument("--verify", action="store_true", help="scratch relink byte-neutrality proof")
    ap.add_argument("--apply", action="store_true", help="write dsd/arm9/symbols.txt + make verify")
    ap.add_argument("--dsd", default=str(DSD_DEFAULT))
    a = ap.parse_args()
    rows = read_overlay()
    new_lines, applied, stats, log = plan(rows, a.all)
    print(f"{len(rows)} overlay row(s): {stats['applied']} rename(s), "
          f"{stats['skip_scope']} source-ref held back, {stats['skip_named']} already named, "
          f"{stats['skip_missing']} unknown addr, {stats['skip_clash']} name clash")
    by = {}
    for _, _, _, klass, _ in applied:
        by[klass] = by.get(klass, 0) + 1
    print("  by evidence class:", ", ".join(f"{k}={v}" for k, v in sorted(by.items())))
    for l in log[:15]:
        print(l)
    if a.verify:
        sys.exit(0 if scratch_verify(new_lines, Path(a.dsd)) else 1)
    if a.apply:
        old = SYM.read_text()
        SYM.write_text("\n".join(new_lines) + "\n")
        r = subprocess.run(["make", "-s", "verify"], cwd=ROOT, capture_output=True, text=True)
        if r.returncode:
            SYM.write_text(old)
            print("make verify FAILED, symbols.txt restored:")
            print((r.stdout + r.stderr)[-400:])
            sys.exit(1)
        print((r.stdout + r.stderr).strip().splitlines()[-1])
    else:
        print("(dry run; --verify to prove byte-neutrality, --apply to write symbols.txt)")


if __name__ == "__main__":
    main()
