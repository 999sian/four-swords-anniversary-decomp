#!/usr/bin/env python3
"""Generate one source unit per ARM9 BSS symbol from PAL/USA/JPN DSD models.

DSD data symbols have no explicit size; each ELF object occupies the interval
up to the next regional BSS symbol, semantic source owner, or end of .bss.
C byte arrays preserve that ELF size; one variable per generated unit avoids
CodeWarrior's global reordering.
"""
import argparse
import re
from pathlib import Path
from source_layout import read_routes

ROOT = Path(__file__).resolve().parent.parent
REGIONS = ("pal", "usa", "jpn")
PAD_UNIT = "src/data/bss_pad.s"
SYM_RE = re.compile(r"^(\S+) kind:(\w+)(?:\(([^)]*)\))?\s+addr:(0x[0-9a-fA-F]+)")
SEC_RE = re.compile(r"^\s+(\.\w+)\s+start:(0x[0-9a-fA-F]+)\s+end:(0x[0-9a-fA-F]+)(?:\s+kind:\w+\s+align:\d+)?\s*$")


def load_model(region):
    suffix = "" if region == "pal" else f"_{region}"
    root = ROOT / f"dsd/arm9{suffix}"
    sections, units, current = {}, {}, None
    for line in (root / "delinks.txt").read_text().splitlines():
        if line and not line[0].isspace() and line.endswith(":"):
            current = line[:-1]
            if current in units:
                raise ValueError(f"{root}: duplicate unit {current}")
            units[current] = {}
            continue
        match = SEC_RE.match(line)
        if match:
            name, lo, hi = match.groups()
            target = sections if current is None else units[current]
            if name in target:
                raise ValueError(f"{root}: duplicate {name} section")
            target[name] = (int(lo, 16), int(hi, 16))
    bss = sections.get(".bss")
    if not bss or bss[0] >= bss[1]:
        raise ValueError(f"{root}: missing or empty module .bss section")

    symbols = []
    for line in (root / "symbols.txt").read_text().splitlines():
        match = SYM_RE.match(line)
        if not match:
            continue
        name, kind, _, address = match.groups()
        address = int(address, 16)
        if kind == "data" and bss[0] <= address < bss[1]:
            if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", name):
                raise ValueError(f"unsupported C BSS symbol {name!r} in {region}")
            symbols.append((address, name))
    symbols.sort()
    if not symbols:
        raise ValueError(f"{root}: no data symbols inside .bss")
    if len({address for address, _ in symbols}) != len(symbols):
        raise ValueError(f"{root}: multiple BSS symbols share an address")
    if len({name for _, name in symbols}) != len(symbols):
        raise ValueError(f"{root}: duplicate BSS symbol name")
    return bss, units, symbols


def bss_units(models, routed=()):
    layouts = {}
    for region, (bss, all_units, symbols) in zip(REGIONS, models):
        units = {path: sections[".bss"] for path, sections in all_units.items() if ".bss" in sections}
        semantic = {path for path in units if set(all_units[path]) != {".bss"}} | set(routed)
        if not units:
            raise ValueError(f"{region}: no source-owned BSS units")

        # Mixed source units occur in text order. Generated BSS units must still
        # occur in address order, and the merged ranges must partition all BSS.
        generated = [(lo, hi, path) for path, (lo, hi) in units.items() if path not in semantic]
        if generated != sorted(generated):
            raise ValueError(f"{region}: BSS units are not address-ordered")
        regions = sorted((lo, hi, path) for path, (lo, hi) in units.items())
        semantic_starts = [units[path][0] for path in semantic]
        leading_end = min([symbols[0][0], *semantic_starts])
        cursor = bss[0]
        next_symbol = 0
        for lo, hi, path in regions:
            if lo != cursor or lo >= hi or hi > bss[1]:
                raise ValueError(f"{region}: BSS units do not partition .bss at {path}: {lo:#x}..{hi:#x}")
            if path in semantic:
                # The semantic source emits its own storage; consume its model
                # symbols without creating or overwriting a generated source.
                while next_symbol < len(symbols) and symbols[next_symbol][0] < hi:
                    if symbols[next_symbol][0] < lo:
                        raise ValueError(f"{region}: unowned BSS symbol before {path}")
                    next_symbol += 1
            elif path == PAD_UNIT:
                if lo != bss[0] or hi != leading_end:
                    raise ValueError(f"{region}: {PAD_UNIT} must cover only the leading BSS gap")
            else:
                if next_symbol >= len(symbols):
                    raise ValueError(f"{region}: unexpected BSS unit {path}")
                address, name = symbols[next_symbol]
                expected_path = f"src/data/bss_{name}.c"
                end = symbols[next_symbol + 1][0] if next_symbol + 1 < len(symbols) else bss[1]
                end = min([end, *(start for start in semantic_starts if start > lo)])
                if path != expected_path or (lo, hi) != (address, end):
                    raise ValueError(f"{region}: expected {expected_path} {address:#x}..{end:#x}, got {path} {lo:#x}..{hi:#x}")
                next_symbol += 1
            if path not in semantic:
                layouts.setdefault(path, {})[region] = (lo, hi, symbols, bss)
            cursor = hi
        if next_symbol != len(symbols) or cursor != bss[1]:
            raise ValueError(f"{region}: BSS units cover {next_symbol}/{len(symbols)} symbols and end at {cursor:#x}, expected {bss[1]:#x}")
        if (bss[0] < leading_end) != (PAD_UNIT in units):
            raise ValueError(f"{region}: leading BSS gap and {PAD_UNIT} disagree")
    return layouts


def emit_pad(region_layouts):
    sizes = [region_layouts[region][1] - region_layouts[region][0] if region_layouts.get(region) else 0
             for region in REGIONS]
    return "\n".join((
        "; Generated by tools/gen_bss_unit.py; leading BSS padding only.",
        " AREA |.bss|, NOINIT, READWRITE, ALIGN=5",
        " IF REGION_PAL", f" SPACE 0x{sizes[0]:x}",
        " ELSE", " IF REGION_USA", f" SPACE 0x{sizes[1]:x}",
        " ELSE", f" SPACE 0x{sizes[2]:x}", " ENDIF", " ENDIF", " END", "",
    ))


def emit_symbol(path, region_layouts):
    out = [f"/* Generated by tools/gen_bss_unit.py for {path}. */"]
    branches = [(region, layout) for region, layout in region_layouts.items() if layout is not None]
    for index, (region, (lo, hi, symbols, _)) in enumerate(branches):
        name = path.removeprefix("src/data/bss_").removesuffix(".c")
        if name not in {symbol for address, symbol in symbols if address == lo}:
            raise ValueError(f"{path}: no matching symbol at {lo:#x} in {region}")
        out.append(("#if" if index == 0 else "#elif") + f" REGION_{region.upper()}")
        out.append(f"unsigned char {name}[0x{hi - lo:x}];")
    out.extend(("#else", '#error "BSS unit compiled for a region where it is not owned"', "#endif", ""))
    return "\n".join(out)


def generate():
    models = [load_model(region) for region in REGIONS]
    routed = {r["owner"] for r in read_routes(ROOT / "dsd/arm9/source_layout.json") if r["section"] == ".bss"}
    layouts = bss_units(models, routed)
    paths = set(layouts)
    result = {}
    for path in paths:
        region_layouts = {region: layouts[path].get(region) for region in REGIONS}
        result[path] = emit_pad(region_layouts) if path == PAD_UNIT else emit_symbol(path, region_layouts)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--force", action="store_true", help="overwrite generated source files")
    args = parser.parse_args()
    try:
        sources = generate()
        existing = [path for path in sources if (ROOT / path).exists()]
        if existing and not args.force:
            raise ValueError(f"source exists; pass --force to regenerate: {', '.join(existing)}")
        for path, source in sorted(sources.items()):
            target = ROOT / path
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text(source)
            print(f"wrote {path}")
    except (OSError, ValueError) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
