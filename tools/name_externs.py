#!/usr/bin/env python3
"""Name ROM symbols in dsd/arm9/symbols.txt from the `// 0xADDR` comments next to the extern
declarations in src/ (the sources already record where every SDK/neighbour function lives).

Why this exists: `make link-src` swaps a compiled object for its delinked twin, and the compiled
object imports its neighbours by *source* name.  A neighbour whose ROM symbol is still called
`func_0209b700` is therefore undefined at link time, and the swap dies with

    Undefined : "Pack_Offset"

Naming the address after the source removes exactly that failure.  Only renames and only where
the address is already a symbol dsd knows about, so nothing can move; `make verify` is re-run and
the file restored if the relink stops being byte-identical.

usage: python3 tools/name_externs.py [--apply]
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SYM = ROOT / "dsd/arm9/symbols.txt"
# `extern "C" void* Heap_Alloc(u32 size, int align);   // 0x0208e164`
EXTERN = re.compile(r"^[^/]*\b(\w+)\s*[;(].*?//\s*0x([0-9a-f]{7,8})\s*$")
SYM_RE = re.compile(r"^(\S+)\s+(kind:\S+)\s+addr:(0x[0-9a-f]+)")
SEC_RE = re.compile(r"^\s+(\.\w+)\s+start:(0x[0-9a-f]+)\s+end:(0x[0-9a-f]+)")
FILE_RE = re.compile(r"^([^\s#][^:]*):$")


def carved_ranges():
    """Addresses owned by a carved delink unit — those keep the names their own source produced
    (tools/name_matches.py), so an extern comment from a *different* file must not rename them."""
    out, cur = [], None
    for line in (ROOT / "dsd/arm9/delinks.txt").read_text().splitlines():
        if m := FILE_RE.match(line):
            cur = m.group(1)
        elif cur and (m := SEC_RE.match(line)):
            out.append((int(m.group(2), 16), int(m.group(3), 16)))
    return out


def harvest():
    out = {}
    for f in sorted(list(ROOT.glob("src/**/*.h")) + list(ROOT.glob("src/**/*.c")) +
                    list(ROOT.glob("src/**/*.cpp"))):
        for line in f.read_text(errors="replace").splitlines():
            if line.lstrip().startswith("//"):
                continue
            m = EXTERN.match(line)
            if m and not m.group(1).startswith(("func_", "data_", "Cls_")):
                out.setdefault(int(m.group(2), 16), m.group(1))
    return out


def main():
    want = harvest()
    carved = carved_ranges()
    skipped = [a for a in want if any(lo <= a < hi for lo, hi in carved)]
    want = {a: n for a, n in want.items() if a not in skipped}
    lines = SYM.read_text().splitlines()
    have = {}
    for i, l in enumerate(lines):
        if m := SYM_RE.match(l):
            have[int(m.group(3), 16)] = i
    taken = {l.split()[0] for l in lines}
    renamed = 0
    for addr, name in sorted(want.items()):
        i = have.get(addr)
        if i is None or name in taken:
            continue
        cur = lines[i].split()[0]
        if cur == name:
            continue
        lines[i] = name + lines[i][len(cur):]
        taken.discard(cur)
        taken.add(name)
        renamed += 1
    print(f"{len(want)} extern address(es) in the gap, {renamed} symbol name(s) to rewrite "
          f"({len(skipped)} inside a carved unit, left to that unit's own source)")
    if "--apply" not in sys.argv:
        print("(dry run; pass --apply to write)")
        return
    old = SYM.read_text()
    SYM.write_text("\n".join(lines) + "\n")
    r = subprocess.run(["make", "-s", "verify"], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        SYM.write_text(old)
        print("verify FAILED after renaming, symbols.txt restored")
        print((r.stdout + r.stderr)[-400:])
        sys.exit(1)
    print((r.stdout + r.stderr).strip().splitlines()[-2])


if __name__ == "__main__":
    main()
