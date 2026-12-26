#!/usr/bin/env python3
"""Check all executable input bytes and complete registered physical placements.

This is the fast half of the unit gate: a C conversion that changes a unit's size
cannot reproduce the ROM image, even if it compiles. Run `make unit-sizes` after
`make objs`; use `make proof SWAP=<unit>` for the authoritative byte check.
"""
import argparse
import json
import sys
from pathlib import Path

from elftools.elf.elffile import ELFFile
from source_layout import Layout, Object, account

ROOT = Path(__file__).resolve().parents[1]


def text_size(path):
    with path.open("rb") as stream:
        elf = ELFFile(stream)
        size = 0
        for section in elf.iter_sections():
            if section["sh_flags"] & 6 == 6 and section["sh_size"]:
                alignment = max(1, section["sh_addralign"])
                size += (-size) % alignment + section["sh_size"]
        return size


def routed_checks(layout, build, allow_missing=False, root=ROOT):
    rows, verified, remaining = [], set(), set(layout.sources)
    targets = layout.executable_sizes()
    object_path = lambda source: (build / source).with_suffix(".o")
    while remaining:
        sources, owners = layout.select([min(remaining)], root)
        remaining.difference_update(sources)
        missing = [source for source in sources if not object_path(source).exists()]
        if missing:
            if not allow_missing:
                rows.extend(dict(unit=s, target=targets.get(s, 0), source=None, delta=None) for s in missing)
            elif len(missing) != len(sources):
                rows.append(dict(unit="<source-layout>", target=0, source=None, delta=None,
                                 error="partial registered closure; build missing: " + " ".join(missing)))
        else:
            try:
                objects = {source: Object(object_path(source).read_bytes()) for source in sources}
                account(layout, sources, owners, objects)
            except (ValueError, OSError) as error:
                rows.append(dict(unit="<source-layout>", target=0, source=None, delta=None, error=str(error)))
        verified.update(sources)
    return rows, verified


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--json", action="store_true", help="emit machine-readable results")
    parser.add_argument("--allow-missing", action="store_true", help="ignore units with no built object")
    parser.add_argument("--region", choices=("pal", "usa", "jpn"), default="pal")
    args = parser.parse_args()

    model = ROOT / "dsd" / ("arm9" if args.region == "pal" else f"arm9_{args.region}")
    build = ROOT / "build" / (args.region if args.region != "pal" else "")
    layout = Layout(model, ROOT / "dsd/arm9/source_layout.json", ROOT / "dsd/arm9")
    targets = layout.executable_sizes()
    rows, verified = routed_checks(layout, build, args.allow_missing)
    object_path = lambda source: (build / source).with_suffix(".o")
    for unit, target in targets.items():
        if unit in verified:
            continue
        path = object_path(unit)
        if not path.exists():
            if target and not args.allow_missing:
                rows.append(dict(unit=unit, target=target, source=None, delta=None))
            continue
        try:
            source = text_size(path)
            if source != target:
                rows.append(dict(unit=unit, target=target, source=source, delta=source-target))
        except (ValueError, OSError) as error:
            rows.append(dict(unit=unit, target=target, source=None, delta=None, error=str(error)))

    if args.json:
        print(json.dumps(rows, indent=1))
    else:
        if not rows:
            print("unit-sizes: all executable inputs and registered physical spans match (including named sections)")
        else:
            print(f"unit-sizes: {len(rows)} mismatch(es), net {sum(r['delta'] or 0 for r in rows):+d} bytes")
            for row in sorted(rows, key=lambda r: (r["delta"] is None, -(abs(r["delta"] or 0)))):
                if "error" in row:
                    print(f"  ERROR {row['unit']}: {row['error']}")
                elif row["source"] is None:
                    print(f"  MISSING {row['unit']}")
                else:
                    print(f"  {row['delta']:+6d}  src={row['source']:6d} tgt={row['target']:6d}  {row['unit']}")
    return 1 if rows else 0


if __name__ == "__main__":
    sys.exit(main())
