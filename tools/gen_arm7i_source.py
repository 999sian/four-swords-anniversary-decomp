#!/usr/bin/env python3
"""Compose maintained ARM7i instructions and inventoried decrypted-image data."""

from pathlib import Path

from arm7_blob_to_asm import emit_static, static_parts

ROOT = Path(__file__).resolve().parents[1]
INPUTS = (
    ROOT / "extract_twl/arm7i.bin",
    ROOT / "extract_twl/usa/arm7i.bin",
    ROOT / "extract_twl/jpn/arm7i.bin",
)
OUTPUT = ROOT / "src/arm7i/arm7i.s"
STATIC_SOURCE = ROOT / "src/arm7i/static_gaps.inc"
IMAGE_SIZE = 0x49710


def native_source(data, rows):
    from link_arm7 import layout, raw_spans
    if len(data) != IMAGE_SIZE:
        raise ValueError("unexpected ARM7i image size")
    config = layout("arm7i")
    spans = [(lo, hi, raw) for name, lo, hi, base, raw in config["segments"] if raw is not None]
    spans += raw_spans(rows, "arm7i")
    parts = static_parts(STATIC_SOURCE)
    labels = {0: "arm7i_image", 4: "arm7i_autoload0", 0x3f54: "arm7i_autoload1", 0x496f0: "arm7i_ltd_table"}
    lines = ["; Maintained ARM7i instructions and inventoried data; native extents are excluded.",
             "; Regenerate with: python3 tools/gen_arm7i_source.py", " EXPORT arm7i_image"]
    for lo, hi, section in sorted(spans):
        lines.append(f" AREA |{section}|, CODE, READONLY, ALIGN=2")
        if lo in labels:
            lines.append(labels[lo])
        lines.extend(emit_static(data, lo, hi, lo, parts))
    lines.append(" END")
    return "\n".join(lines) + "\n"


def main():
    images = [path.read_bytes() for path in INPUTS]
    if any(len(image) != IMAGE_SIZE for image in images):
        raise SystemExit(f"expected three {IMAGE_SIZE:#x}-byte ARM7i images")
    if images[1:] != images[:1] * 2:
        raise SystemExit("PAL, USA, and JPN ARM7i images are not byte-identical")

    data = images[0]
    from link_arm7 import native_functions
    rows = native_functions(ROOT, module="arm7i")
    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    OUTPUT.write_text(native_source(data, rows))
    print(f"wrote {OUTPUT.relative_to(ROOT)} with {len(rows)} native extents excluded")


if __name__ == "__main__":
    main()
