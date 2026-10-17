#!/usr/bin/env python3
"""Compare a relinked image with the ROM and say *which delink unit* every difference is in.

usage: python3 tools/cmp_rom.py IMAGE ROM

Used by `make link-src`: with a compiled translation unit swapped in for its delinked twin, the
image is expected to be byte-identical wherever that unit's functions are all matched, and to
differ only inside the units whose sources are still incomplete (an object of a different size
also shifts everything after it, which is why the tool reports the *first* difference too).
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE = 0x02004000
SEC = re.compile(r"^\s+(\.\w+)\s+start:(0x[0-9a-f]+)\s+end:(0x[0-9a-f]+)")
FILE = re.compile(r"^([^\s#][^:]*):$")


def units():
    out, cur = [], None
    for line in (ROOT / "dsd/arm9/delinks.txt").read_text().splitlines():
        if m := FILE.match(line):
            cur = m.group(1)
        elif cur and (m := SEC.match(line)):
            out.append((int(m.group(2), 16), int(m.group(3), 16), cur, m.group(1)))
    return out


def owner(addr, us):
    for lo, hi, name, sec in us:
        if lo <= addr < hi:
            return f"{name} {sec}"
    return "gap"


def main():
    img = Path(sys.argv[1]).read_bytes()
    rom = Path(sys.argv[2]).read_bytes()
    us = units()
    # `--expect-bytes N` makes "0 differing bytes" only meaningful when something was actually
    # swapped in. Without it a link that contributed nothing still prints "byte-identical",
    # which is a clean pass that cannot fail.
    expect = None
    args = sys.argv[3:]
    for i, a in enumerate(args):
        if a == '--expect-bytes' and i + 1 < len(args):
            expect = int(args[i + 1], 0)
    if len(img) != len(rom):
        print(f"size differs: image {len(img):#x} vs ROM {len(rom):#x}")
    n = min(len(img), len(rom))
    runs, start = [], None
    for i in range(n):
        if img[i] != rom[i]:
            if start is None:
                start = i
        elif start is not None:
            runs.append((start, i))
            start = None
    if start is not None:
        runs.append((start, n))
    total = sum(b - a for a, b in runs)
    print(f"image {len(img):#x} bytes vs ROM {len(rom):#x}: {total} differing byte(s) "
          f"in {len(runs)} run(s)")
    if not runs:
        if expect is not None and total < expect:
            print(f"VACUOUS: 0 differing bytes, but only {total} bytes were compared "
                  f"and {expect} were expected from the swapped unit(s). "
                  f"The unit is probably not a carved delinks unit, so the link never "
                  f"included it.")
            sys.exit(1)
        if len(img) != len(rom):
            return 1
        print("byte-identical")
        return 0
    print(f"first difference at {BASE + runs[0][0]:#010x} ({owner(BASE + runs[0][0], us)})")
    per = {}
    for a, b in runs:
        k = owner(BASE + a, us)
        per[k] = per.get(k, 0) + (b - a)
    for k, v in sorted(per.items(), key=lambda kv: -kv[1]):
        print(f"  {v:7d} bytes  {k}")
    return 1


if __name__ == "__main__":
    sys.exit(main())
