#!/usr/bin/env python3
"""Repair `dsd/arm9/relocs.txt` entries that dsd cannot express, using dsd's own hints.

Symptom (any `make verify` / `make delink` after a carve):

    [ERROR] No symbol found for relocation from 0x0208a4e8 in ARM9 main to 0x02085935 in ARM9 main
    [ERROR] Perhaps you want to reference the symbol fn_02085934 with 'to:0x02085934 add:0x1' instead?

A relocation may target the *interior* of a symbol (a Thumb pointer stored as `addr+1`, a string
inside a data block, a table entry).  dsd wants the enclosing symbol plus an `add:` delta, so this
tool rewrites exactly those lines and re-runs the delink until it is clean, then re-runs
`make verify` and restores the file if the relink stops being byte-identical.

usage: python3 tools/fix_relocs.py [--dry-run]
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REL = ROOT / "dsd/arm9/relocs.txt"
ERR = re.compile(r"No symbol found for relocation from (0x[0-9a-f]+) in \S+ \S+ to (0x[0-9a-f]+)")
HINT = re.compile(r"reference the symbol (\S+) with 'to:(0x[0-9a-f]+) add:(0x[0-9a-f]+)'")


def delink():
    r = subprocess.run(["make", "-s", "delink"], cwd=ROOT, capture_output=True, text=True)
    return r.returncode, r.stdout + r.stderr


def main():
    dry = "--dry-run" in sys.argv
    old = REL.read_text()
    fixes = {}
    for _ in range(12):
        rc, log = delink()
        if rc == 0:
            break
        hints = dict(HINT.findall(log))
        n = 0
        for from_a, to_a in ERR.findall(log):
            if to_a not in hints:
                continue
            sym, base, add = hints[to_a]
            fixes[int(from_a, 16)] = (int(base, 16), int(add, 16), sym)
            n += 1
        if not n:
            print("delink still failing with an unrecognised error:")
            print("\n".join(l for l in log.splitlines() if "ERROR" in l)[:600])
            REL.write_text(old)
            sys.exit(1)
        if dry:
            for f, (b, a, s) in sorted(fixes.items()):
                print(f"  from:{f:#010x} -> to:{b:#010x} add:{a:#x}  ({s})")
            REL.write_text(old)
            return
        lines = []
        for l in REL.read_text().splitlines():
            m = re.match(r"from:(0x[0-9a-f]+) kind:(\S+) to:0x[0-9a-f]+(?: add:0x[0-9a-f]+)? module:(\S+)", l)
            if m and int(m.group(1), 16) in fixes:
                b, a, _s = fixes[int(m.group(1), 16)]
                l = f"from:{m.group(1)} kind:{m.group(2)} to:{b:#x} add:{a:#x} module:{m.group(3)}"
            lines.append(l)
        REL.write_text("\n".join(lines) + "\n")
    else:
        print("gave up after 12 rounds")
        REL.write_text(old)
        sys.exit(1)
    print(f"{len(fixes)} relocation(s) rewritten: " +
          ", ".join(f"{f:#x}->{b:#x}+{a:#x}" for f, (b, a, _s) in sorted(fixes.items())))
    r = subprocess.run(["make", "-s", "verify"], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        REL.write_text(old)
        print("verify FAILED after the reloc rewrite, relocs.txt restored")
        print((r.stdout + r.stderr)[-400:])
        sys.exit(1)
    print((r.stdout + r.stderr).strip().splitlines()[-2])


if __name__ == "__main__":
    main()
