#!/usr/bin/env python3
"""Generate ignored regional ROM instruction includes from metadata-only recipes.

TSV columns: unit, name, pal_address, pal_size, usa_address, usa_size,
jpn_address, jpn_size, mode (arm|thumb), format (mwcc|ads), labels.
Labels are an optional JSON list of {name, pal, usa, jpn, mode, export};
regional values are byte offsets, mode defaults to the recipe's mode and may
also be data. A 0/0 extent means that region has no implementation.

MWCC includes contain only an asm function body (DCD and single-byte DCB; this
compiler has no DCW directive). Its labels are local: external
entries require explicit linker aliases, since MWCC does not support EXPORT.
ADS shells own AREA/END; their includes export the recipe name and labels and
use DCI for code words to preserve the assembler's ARM/Thumb mapping symbols.
The output is build/romasm/<region>/romasm/<unit>/<name>.inc.
"""
import argparse
import csv
import hashlib
import json
import re
from pathlib import Path, PurePosixPath

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x02004000  # Same ARM9 extraction base as gen_data_unit.py.
REGIONS = ("pal", "usa", "jpn")
FIELDS = ["unit", "name", *[f"{r}_{k}" for r in REGIONS for k in ("address", "size")],
          "mode", "format", "labels"]


def number(value):
    return int(value, 0) if isinstance(value, str) else int(value)


def symbol(name, ads=False):
    if not isinstance(name, str) or not re.fullmatch(r"[A-Za-z_.$][A-Za-z0-9_.$]*", name):
        raise ValueError(f"invalid label name: {name!r}")
    return f"|{name}|" if ads and "." in name else name


def read_recipes(path):
    with path.open(encoding="utf-8", newline="") as source:
        reader = csv.DictReader((line for line in source if line.strip() and not line.startswith("#")),
                                delimiter="\t")
        if reader.fieldnames != FIELDS:
            raise ValueError(f"{path}: expected TSV header {' '.join(FIELDS)}")
        rows = list(reader)
    seen = set()
    for row in rows:
        if None in row or any(v is None for v in row.values()):
            raise ValueError(f"{path}: wrong number of TSV fields")
        unit = PurePosixPath(row["unit"])
        if (not row["unit"] or unit.is_absolute() or ".." in unit.parts
                or unit.as_posix() != row["unit"] or row["unit"] == "."
                or not re.fullmatch(r"[A-Za-z0-9_./-]+", row["unit"])):
            raise ValueError(f"invalid unit path: {row['unit']!r}")
        symbol(row["name"])
        key = row["unit"], row["name"]
        if key in seen:
            raise ValueError(f"duplicate recipe: {key}")
        seen.add(key)
        if row["mode"] not in ("arm", "thumb") or row["format"] not in ("mwcc", "ads"):
            raise ValueError(f"{key}: mode must be arm|thumb and format mwcc|ads")
        for region in REGIONS:
            address, size = (number(row[f"{region}_{k}"]) for k in ("address", "size"))
            if not (address == size == 0) and (address <= 0 or size <= 0):
                raise ValueError(f"{key}: invalid {region} extent")
            alignment = 4 if row["mode"] == "arm" else 2
            if address % alignment or size % 2:
                raise ValueError(f"{key}: unaligned {region} extent")
        labels = json.loads(row["labels"] or "[]")
        if not isinstance(labels, list):
            raise ValueError(f"{key}: labels must be a JSON list")
        names = set()
        for label in labels:
            if not isinstance(label, dict) or set(label) - {"name", *REGIONS, "mode", "export"}:
                raise ValueError(f"{key}: invalid label metadata")
            symbol(label.get("name"))
            if label["name"] in names:
                raise ValueError(f"{key}: duplicate label {label['name']}")
            names.add(label["name"])
            if label.get("mode", row["mode"]) not in ("arm", "thumb", "data"):
                raise ValueError(f"{key}: invalid label mode")
            if "export" in label and not isinstance(label["export"], bool):
                raise ValueError(f"{key}: label export must be boolean")
            if row["format"] == "mwcc" and label.get("export", False):
                raise ValueError(f"{key}: MWCC labels are local; use an explicit linker alias")
            for region in REGIONS:
                size = number(row[f"{region}_size"])
                if not size:
                    continue
                offset = number(label[region])
                mode = label.get("mode", row["mode"])
                alignment = {"arm": 4, "thumb": 2, "data": 1}[mode]
                if not 0 <= offset <= size or (number(row[f"{region}_address"]) + offset) % alignment:
                    raise ValueError(f"{key}: invalid {region} offset for {label['name']}")
                if label["name"] == row["name"] and offset:
                    raise ValueError(f"{key}: recipe name must label its start")
        row["labels"] = labels
    return rows


def render(row, region, image):
    address, size = (number(row[f"{region}_{k}"]) for k in ("address", "size"))
    start = address - BASE
    if start < 0 or start + size > len(image):
        raise ValueError(f"{row['unit']}/{row['name']}: {region} extent is outside extracted ARM9")
    data = image[start:start + size]
    ads = row["format"] == "ads"
    labels = [(number(label[region]), label) for label in row["labels"]]
    if ads and not any(label["name"] == row["name"] for _, label in labels):
        labels.append((0, {"name": row["name"], "mode": row["mode"]}))
    at = {}
    for offset, label in labels:
        at.setdefault(offset, []).append(label)
    for offset, entries in at.items():
        if len({label.get("mode", row["mode"]) for label in entries}) > 1:
            raise ValueError(f"conflicting label modes at offset {offset}")
    lines = [f"{';' if ads else '//'} Generated by tools/gen_romasm.py; local ROM required."]
    if ads:
        lines.extend(f"        EXPORT {symbol(label['name'], True)}" for _, label in labels
                     if label.get("export", True))
        lines.append(f"        CODE{16 if row['mode'] == 'thumb' else 32}")
    mode = row["mode"]
    boundaries = sorted({0, size, *at})
    for index, offset in enumerate(boundaries):
        for label in at.get(offset, []):
            new_mode = label.get("mode", row["mode"])
            if new_mode != mode and new_mode != "data" and ads:
                lines.append(f"        CODE{16 if new_mode == 'thumb' else 32}")
            mode = new_mode
            name = symbol(label["name"], ads) if ads else label["name"].replace(".", "_")
            lines.append(name + ("" if ads else ":"))
        if index == len(boundaries) - 1:
            break
        end = boundaries[index + 1]
        while offset < end:
            width = 4 if not ads or mode == "arm" or mode == "data" else 2
            while width > end - offset or (address + offset) % width:
                width //= 2
            if not ads and width == 2:
                width = 1
            if ads and mode != "data":
                if width != (4 if mode == "arm" else 2):
                    raise ValueError(f"code span ends mid-instruction at offset {offset}")
                directive = "DCI"
            else:
                directive = {1: "DCB", 2: "DCW", 4: "DCD"}[width]
            word = int.from_bytes(data[offset:offset + width], "little")
            lines.append(f"        {directive} 0x{word:0{width * 2}x}")
            offset += width
    return "\n".join(lines) + "\n"


def generate(recipes, regions, root=ROOT):
    rows = read_recipes(recipes)
    outputs = {}
    for region in regions:
        active = [row for row in rows if number(row[f"{region}_size"])]
        extract = "extract" if region == "pal" else f"extract_{region}"
        image = (root / extract / "arm9/arm9.bin").read_bytes() if active else b""
        directory = root / "build/romasm" / region / "romasm"
        for row in active:
            path = directory / row["unit"] / f"{row['name']}.inc"
            if not path.resolve().is_relative_to((root / "build/romasm").resolve()):
                raise ValueError(f"output path escapes build/romasm: {path}")
            outputs[path] = render(row, region, image)
    # Validate all recipes and extents before writing any generated payload.
    for path, text in outputs.items():
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")
    for region in regions:
        directory = root / "build/romasm" / region
        for old in (directory / "romasm").rglob("*.inc"):
            if old not in outputs:
                old.unlink()
        directory.mkdir(parents=True, exist_ok=True)
        manifest = "path\tsha256\n" + "".join(
            f"{path.relative_to(directory).as_posix()}\t{hashlib.sha256(text.encode()).hexdigest()}\n"
            for path, text in sorted(outputs.items()) if path.is_relative_to(directory))
        (directory / "manifest.tsv").write_text(manifest, encoding="utf-8")
        (directory / ".stamp").touch()
    return len(outputs)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--recipes", type=Path, default=ROOT / "tools/romasm_recipes.tsv")
    parser.add_argument("--region", choices=(*REGIONS, "all"), default="all")
    args = parser.parse_args()
    try:
        count = generate(args.recipes, REGIONS if args.region == "all" else (args.region,))
    except (ValueError, KeyError, OSError) as error:
        parser.error(str(error))
    print(f"Generated {count} regional ROM assembly includes")


if __name__ == "__main__":
    main()
