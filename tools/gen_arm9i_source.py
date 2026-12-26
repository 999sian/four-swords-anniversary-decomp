#!/usr/bin/env python3
"""Compose regional ARM9i wrappers from inventoried data outside native code."""

import argparse
import struct
import sys
from pathlib import Path

from arm7_blob_to_asm import emit_static, static_parts

ROOT = Path(__file__).resolve().parents[1]
IMAGES = {
    "pal": ("extract_twl/arm9i.bin", 0x021870C0),
    "usa": ("extract_twl/usa/arm9i.bin", 0x021870A0),
    "jpn": ("extract_twl/jpn/arm9i.bin", 0x02187180),
}
OUTPUT_DIR = ROOT / "src/arm9i"
STATIC_SOURCE = OUTPUT_DIR / "static_gaps.inc"
IMAGE_SIZE = 0x4794
PAYLOAD_SIZE = 0x4780
LTD_SIZE = 16


def render(region, source, base, rows=None):
    if region not in IMAGES or base != IMAGES[region][1]:
        raise ValueError(f"unexpected ARM9i region/base: {region}")
    if len(source) != IMAGE_SIZE or len(source) % 4:
        raise ValueError(f"{region}: expected a {IMAGE_SIZE:#x}-byte word-aligned ARM9i image")
    entry = struct.unpack_from("<4I", source, IMAGE_SIZE - LTD_SIZE)
    if entry != (base, PAYLOAD_SIZE, base, 0x34420):
        raise ValueError(f"{region}: unexpected ARM9i LTD entry {entry!r}")
    if struct.unpack_from('<I', source, 0) != (0,):
        raise ValueError(f"{region}: unexpected ARM9i prefix")
    if rows is None:
        from link_arm7 import native_functions
        rows = native_functions(ROOT, module='arm9i', region=region)
    return native_source(region, source, base, rows)


def native_source(region, source, base, rows):
    from link_arm7 import layout, raw_spans
    config = layout('arm9i', region)
    spans = [(lo, hi, raw) for name, lo, hi, origin, raw in config['segments'] if raw is not None]
    spans += raw_spans(rows, 'arm9i', region)
    parts = static_parts(STATIC_SOURCE)
    labels = {0: 'arm9i_image', 4: 'arm9i_autoload0', 0x4784: 'arm9i_ltd_entry'}
    lines = ['; Inventoried regional ARM9i data; all executable extents are native source.',
             '; Regenerate with: python3 tools/gen_arm9i_source.py',
             ' EXPORT arm9i_image']
    for lo, hi, section in sorted(spans):
        lines.append(f' AREA |{section}|, CODE, READONLY, ALIGN=2')
        if lo in labels:
            lines.append(labels[lo])
        lines.extend(emit_static(source, lo, hi, lo, parts))
    lines.append(' END')
    return '\n'.join(lines) + '\n'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="check generated files without writing")
    args = parser.parse_args()
    failed = False
    from link_arm7 import native_functions
    for region, (source_path, base) in IMAGES.items():
        rows = native_functions(ROOT, module='arm9i', region=region)
        expected = render(region, (ROOT / source_path).read_bytes(), base, rows)
        output = OUTPUT_DIR / f"arm9i_{region}.s"
        if args.check:
            try:
                current = output.read_text()
            except OSError:
                current = None
            if current != expected:
                print(f"out of date: {output.relative_to(ROOT)}", file=sys.stderr)
                failed = True
        else:
            OUTPUT_DIR.mkdir(parents=True, exist_ok=True)
            output.write_text(expected)
            print(f"wrote {output.relative_to(ROOT)}")
    return int(failed)


if __name__ == "__main__":
    raise SystemExit(main())
