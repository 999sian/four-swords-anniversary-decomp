#!/usr/bin/env python3
"""Apply dsd_sigtest/sdk_name_fixes.tsv (addr, old, new) to a symbols.txt.

Default is a dry run.  The SDK-signatures task deliberately does NOT run this against
`dsd/arm9/symbols.txt` (its contract forbids writing there) - it is for whoever owns that
file.  Point it at a copy with --symbols for a trial.

  python3 dsd_sigtest/apply_name_fixes.py --symbols dsd/arm9/symbols.txt            # dry
  python3 dsd_sigtest/apply_name_fixes.py --symbols dsd/arm9/symbols.txt --write
  python3 dsd_sigtest/apply_name_fixes.py --symbols dsd_sigtest/arm9/symbols.txt --write   # scratch
"""
import argparse
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
FIXES = ROOT / "dsd_sigtest/sdk_name_fixes.tsv"
LINE = re.compile(r"^(\S+)(\s+kind:.*addr:0x([0-9a-f]+))$")


def load(path, only_p1):
    rows = []
    for line in pathlib.Path(path).read_text().splitlines():
        if line.startswith("#") or not line.strip():
            continue
        p = line.split("\t")
        if len(p) < 6 or p[5] not in ("P1", "P2"):
            continue
        if only_p1 and p[5] != "P1":
            continue
        rows.append((int(p[0], 16), p[1], p[2], p[5]))
    return rows


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--symbols", default=str(ROOT / "dsd/arm9/symbols.txt"))
    ap.add_argument("--fixes", default=str(FIXES))
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--only-p1", action="store_true", default=False)
    a = ap.parse_args()
    fixes = load(a.fixes, a.only_p1)
    lines = pathlib.Path(a.symbols).read_text().splitlines()
    pending = {addr: (old, new, prio) for addr, old, new, prio in fixes}
    applied, stale = [], []
    out = []
    for line in lines:
        m = LINE.match(line)
        if m:
            addr = int(m.group(3), 16)
            if addr in pending:
                old, new, prio = pending.pop(addr)
                if m.group(1) != old:
                    stale.append((addr, m.group(1), old, new))
                else:
                    applied.append((addr, old, new, prio))
                    line = new + m.group(2)
        out.append(line)
    for addr, (old, new, prio) in pending.items():
        stale.append((addr, None, old, new))
    for addr, old, new, prio in sorted(applied):
        print(f"{'WRITE' if a.write else 'DRY  '} {addr:#010x} {old} -> {new} [{prio}]")
    for addr, got, old, new in sorted(stale):
        print(f"SKIP {addr:#010x} current={got} expected={old} -> {new}")
    print(f"# {len(applied)} applied, {len(stale)} skipped, {len(fixes)} fix rows")
    if a.write and applied:
        # atomic: a failed or full-disk write must never leave a truncated symbols.txt behind
        # (R8: a `cp` that fails with ENOSPC still creates the destination, and an unguarded
        # second command then copies the empty file back over the original).
        tmp = pathlib.Path(a.symbols).with_suffix('.txt.tmp')
        tmp.write_text("\n".join(out) + "\n")
        tmp.replace(a.symbols)


if __name__ == "__main__":
    main()
