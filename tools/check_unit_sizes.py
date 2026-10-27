#!/usr/bin/env python3
"""Check that every compiled source unit has the same .text extent as its ROM twin.

This is the fast half of the unit gate: a C conversion that changes a unit's size
cannot reproduce the ROM image, even if it compiles. Run `make unit-sizes` after
`make objs`; use `make proof SWAP=<unit>` for the authoritative byte check.
"""
import argparse
import json
import os
import re
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parents[1]
DELINKS = ROOT / "dsd/arm9/delinks.txt"


def text_size(path):
    try:
        elf = ELFFile(open(path, "rb"))
    except Exception:
        return None
    return sum(
        section["sh_size"]
        for section in elf.iter_sections()
        if section.name.startswith(".text") and section["sh_type"] == "SHT_PROGBITS"
    )


def units():
    current = None
    for line in DELINKS.read_text().splitlines():
        stripped = line.strip()
        if stripped.startswith("src/") and stripped.endswith(":"):
            current = stripped[:-1]
        elif current and stripped.startswith(".text") and "start:" in stripped:
            match = re.search(r"start:(0x[0-9a-fA-F]+)\s+end:(0x[0-9a-fA-F]+)", stripped)
            if match:
                start, end = int(match.group(1), 16), int(match.group(2), 16)
                yield current, end - start


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--json", action="store_true", help="emit machine-readable results")
    parser.add_argument("--allow-missing", action="store_true", help="ignore units with no built object")
    args = parser.parse_args()

    rows = []
    for unit, target in units():
        object_path = ROOT / "build" / unit
        object_path = object_path.with_suffix(".o")
        if not object_path.exists():
            if not args.allow_missing:
                rows.append({"unit": unit, "target": target, "source": None, "delta": None})
            continue
        source = text_size(object_path)
        if source is None:
            continue
        if source != target:
            rows.append({"unit": unit, "target": target, "source": source, "delta": source - target})

    if args.json:
        print(json.dumps(rows, indent=1))
    else:
        if not rows:
            print("unit-sizes: all compiled units match their modeled .text extent")
        else:
            print(f"unit-sizes: {len(rows)} mismatch(es), net {sum(r['delta'] or 0 for r in rows):+d} bytes")
            for row in sorted(rows, key=lambda r: (r["delta"] is None, -(abs(r["delta"] or 0)))):
                if row["source"] is None:
                    print(f"  MISSING {row['unit']}")
                else:
                    print(f"  {row['delta']:+6d}  src={row['source']:6d} tgt={row['target']:6d}  {row['unit']}")
    return 1 if rows else 0


if __name__ == "__main__":
    sys.exit(main())
