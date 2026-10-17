#!/usr/bin/env python3
"""Generate ARM7 ADS assembly for fixed image regions and raw gaps."""
import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_IMAGE = ROOT / "extract/arm7/arm7.bin"
DEFAULT_SOURCE = ROOT / "src/arm7/arm7.s"
IMAGE_SIZE = 0x25860
BOUNDARIES = {
    0x00000: ("arm7_image", "image/load address 0x02380000"),
    0x00520: ("arm7_module_params", "module parameters"),
    0x00568: ("arm7_autoload_stub", "autoload callback copied to 0x03800000"),
    0x005B4: ("arm7_autoload", "autoload block loaded at 0x037C0000"),
    0x25850: ("arm7_autoload_table", "autoload descriptor table"),
}


def emit_raw(data, start, end, base=None):
    # mwasmarm pads DCD/DCW to 4/2 bytes from the AREA start, so alignment is base-relative.
    base = start if base is None else base
    lines = []
    offset = start
    while offset < end:
        if (offset - base) % 4 == 0 and end - offset >= 4:
            count = min(8, (end - offset) // 4)
            words = struct.unpack_from(f"<{count}I", data, offset)
            lines.append(" DCD " + ", ".join(f"0x{word:08x}" for word in words))
            offset += count * 4
        elif (offset - base) % 2 == 0 and end - offset >= 2:
            count = min(16, (end - offset) // 2)
            halfwords = struct.unpack_from(f"<{count}H", data, offset)
            lines.append(" DCW " + ", ".join(f"0x{word:04x}" for word in halfwords))
            offset += count * 2
        else:
            count = min(16, end - offset)
            lines.append(" DCB " + ", ".join(f"0x{byte:02x}" for byte in data[offset:offset + count]))
            offset += count
    return lines


def native_source(data, rows):
    from link_arm7 import layout, raw_spans

    if len(data) != IMAGE_SIZE:
        raise ValueError(f"unexpected ARM7 image size: {len(data):#x}")
    config = layout("arm7")
    spans = [(lo, hi, raw) for _, lo, hi, _, raw in config["segments"] if raw is not None]
    spans += raw_spans(rows, "arm7")
    labels = {offset: (name, description) for offset, (name, description) in BOUNDARIES.items()}
    lines = [
        "; Generated from the extracted ARM7 image; registered C extents are omitted.",
        "; Regenerate with: python3 tools/arm7_blob_to_asm.py",
        " EXPORT arm7_image",
    ]
    for lo, hi, section in sorted(spans):
        lines.append(f" AREA |{section}|, CODE, READONLY, ALIGN=1")
        points = sorted({lo, hi, *(offset for offset in labels if lo < offset < hi)})
        for start, end in zip(points, points[1:]):
            if start in labels:
                name, description = labels[start]
                lines.extend((f"; {description}", name))
            if start < end:
                lines.append(f"; file offset 0x{start:05x}..0x{end - 1:05x}")
                lines.extend(emit_raw(data, start, end, lo))
    lines.append(" END")
    return "\n".join(lines) + "\n"


def source(data, rows=None, region="pal"):
    if rows is None:
        from link_arm7 import native_functions
        rows = native_functions(module="arm7", region=region)
    return native_source(data, rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", type=Path, default=DEFAULT_SOURCE)
    parser.add_argument("--region", choices=("pal", "usa", "jpn"), default="pal")
    parser.add_argument("--check", action="store_true", help="check generated source without writing")
    args = parser.parse_args()
    expected = source(args.image.read_bytes(), region=args.region)
    if args.check:
        try:
            current = args.output.read_text()
        except OSError:
            current = None
        if current != expected:
            print(f"out of date: {args.output}", file=sys.stderr)
            return 1
        return 0
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(expected)
    print(f"wrote {args.output} from {args.image}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
