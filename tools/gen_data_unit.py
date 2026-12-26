#!/usr/bin/env python3
"""Generate a region-aware ADS .data unit for one PAL ARM9 data range.

Usage: python3 tools/gen_data_unit.py LO HI src/data/unit.s
The unit must already own exactly that .data range in dsd/arm9/delinks.txt.
"""
import argparse
import io
import re
import struct
from collections import defaultdict
from pathlib import Path
from region_port import load_data_boundaries
from source_layout import read_routes

ROOT = Path(__file__).resolve().parent.parent
BASE = 0x02004000
REGIONS = ("pal", "usa", "jpn")
SYM_RE = re.compile(r"^(\S+) kind:(function|label|data|bss)(?:\(([^)]*)\))?\s+addr:(0x[0-9a-fA-F]+)")
SEC_RE = re.compile(r"^\s+(\.\w+)\s+start:(0x[0-9a-fA-F]+) end:(0x[0-9a-fA-F]+)")
REL_RE = re.compile(r"from:(0x[0-9a-fA-F]+) kind:(\w+) to:(0x[0-9a-fA-F]+)(?: add:(0x[0-9a-fA-F]+))?")


def load_model(region):
    suffix = "" if region == "pal" else f"_{region}"
    extract = "extract" if region == "pal" else f"extract_{region}"
    model = ROOT / f"dsd/arm9{suffix}"
    if not (model / "symbols.txt").exists():
        raise ValueError(f"missing {model}; generate regional models with tools/region_port.py first")
    sections, symbols, relocs = {}, [], []
    for line in (model / "delinks.txt").read_text().splitlines():
        m = SEC_RE.match(line)
        if m and m[1] not in sections:
            sections[m[1]] = (int(m[2], 16), int(m[3], 16))
    by_addr, by_name = defaultdict(list), defaultdict(list)
    for line in (model / "symbols.txt").read_text().splitlines():
        m = SYM_RE.match(line)
        if m:
            symbol = (m[1], m[2], int(m[4], 16))
            symbols.append(symbol)
            by_addr[symbol[2]].append(symbol)
            by_name[symbol[0]].append(symbol)
    for line in (model / "relocs.txt").read_text().splitlines():
        m = REL_RE.match(line)
        if m:
            relocs.append((int(m[1], 16), m[2], int(m[3], 16), int(m[4], 16) if m[4] else 0))
    return {
        "name": region, "model": model, "boundaries": load_data_boundaries(ROOT / "dsd/arm9/data_boundaries.tsv")[1], "sections": sections, "symbols": symbols,
        "by_addr": by_addr, "by_name": by_name, "relocs": relocs,
        "rom": (ROOT / extract / "arm9/arm9.bin").read_bytes(),
    }


def asm_name(name):
    if "|" in name:
        raise ValueError(f"unsupported assembler symbol name: {name!r}")
    return name if re.fullmatch(r"[A-Za-z_$][A-Za-z0-9_$]*", name) else f"|{name}|"


def primary_symbol(model, address):
    candidates = model["by_addr"].get(address, ())
    if not candidates:
        return None
    priority = {"function": 0, "data": 1, "bss": 2, "label": 3}
    return min(candidates, key=lambda s: (s[0] in model.get("boundaries", {}), priority[s[1]], s[0]))[0]

def target_symbol(model, address):
    name = primary_symbol(model, address)
    if name is not None:
        return name, 0
    if address & 1:
        name = primary_symbol(model, address & ~1)
        if name is not None:
            return name, 1
    return None, 0

def pointer_symbol(model, value):
    name = primary_symbol(model, value & ~1)
    if name is not None:
        return name, value & 1
    return target_symbol(model, value)


def map_boundary(pal, models, address, *, end=False):
    if end and address == pal["sections"][".data"][1]:
        return [m["sections"][".data"][1] for m in models]
    if not end and address == pal["sections"][".data"][0]:
        return [m["sections"][".data"][0] for m in models]
    names = [n for n, kind, addr in pal["symbols"] if addr == address and kind == "data"]
    for name in sorted(names, key=lambda n: (n.startswith("data_"), n)):
        mapped = []
        for model in models:
            found = model["by_name"].get(name, ())
            if len(found) != 1 or found[0][1] != "data":
                break
            mapped.append(found[0][2])
        if len(mapped) == len(models):
            return mapped
    raise ValueError(f"boundary {address:#010x} needs a data symbol name present in all regions")


def parse_units(path):
    units, current = {}, None
    for line in path.read_text().splitlines():
        if line and not line[0].isspace() and line.endswith(":"):
            current = line[:-1]
            if current in units:
                raise ValueError(f"{path}: duplicate TU {current}")
            units[current] = {}
        elif current is not None:
            m = SEC_RE.match(line)
            if m:
                if m[1] in units[current]:
                    raise ValueError(f"{path}: duplicate section {m[1]} in {current}")
                units[current][m[1]] = (int(m[2], 16), int(m[3], 16))
    return units


def image_bounds(model):
    return model["sections"][".blob"][0], model["sections"][".bss"][1]


def labels_in(model, lo, hi):
    labels = defaultdict(list)
    seen = {}
    for name, kind, address in model["symbols"]:
        if lo <= address < hi and kind in ("data", "label"):
            if name in seen and seen[name] != address:
                raise ValueError(f"symbol {name} occurs at multiple addresses in {model['name']} range")
            seen[name] = address
            labels[address].append(name)
    return {address: sorted(set(names)) for address, names in labels.items()}


def data_relocations(model, lo, hi, data):
    relocs = {}
    for site, kind, target, add in model["relocs"]:
        if lo <= site < hi:
            if kind not in ("load", "ptr") or site & 3 or site + 4 > hi:
                raise ValueError(f"unsupported .data relocation at {site:#010x}: {kind}")
            offset = site - lo
            if offset in relocs:
                raise ValueError(f"duplicate relocation at {site:#010x}")
            word = struct.unpack_from("<I", data, offset)[0]
            if word != target + add:
                raise ValueError(f"relocation bytes disagree at {site:#010x}")
            relocs[offset] = (target, add)
    return relocs


def emit_region(model, lo, hi, other_models, bounds, pointer_offsets):
    data = model["rom"][lo - BASE:hi - BASE]
    pointer_offsets = {offset for offset in pointer_offsets if offset + 4 <= len(data)}
    labels = labels_in(model, lo, hi)
    relocs = data_relocations(model, lo, hi, data)
    label_offsets = {address - lo: names for address, names in labels.items()}
    imports = set()
    exports = {name for names in labels.values() for name in names}

    out = [f"        IMPORT {asm_name(n)}" for n in sorted(imports)]
    out.extend(f"        EXPORT {asm_name(n)}" for n in sorted(exports))
    special = set(relocs) | pointer_offsets
    position = 0
    while position < len(data):
        out.extend(asm_name(n) for n in label_offsets.get(position, ()))
        if ((position in relocs or position in pointer_offsets)
                and (lo & 3 or any(position < offset < position + 4 for offset in label_offsets))):
            for byte_offset in range(position, position + 4):
                if byte_offset != position:
                    out.extend(asm_name(n) for n in label_offsets.get(byte_offset, ()))
                values = [other["rom"][start - BASE + byte_offset]
                          if byte_offset < end - start else 0
                          for other, (start, end) in zip(other_models, bounds)]
                out.append("        REGWB " + ", ".join(f"{v:#x}" for v in values))
            position += 4
            continue
        if position in relocs:
            target, add = relocs[position]
            if lo <= (target & ~1) < hi:
                name, tag = target_symbol(model, target)
                if name is None:
                    raise ValueError(f"no internal symbol for relocation target {target:#010x}")
                addend = add + tag
                expr = asm_name(name) + (f" + {addend:#x}" if addend else "")
                out.append(f"        DCD {expr}")
            else:
                values = [struct.unpack_from("<I", other["rom"], start - BASE + position)[0]
                          if position + 4 <= end - start else 0
                          for other, (start, end) in zip(other_models, bounds)]
                out.append("        REGW " + ", ".join(f"{v:#x}" for v in values))
            position += 4
            continue
        if position in pointer_offsets:
            value = struct.unpack_from("<I", data, position)[0]
            name, tag = pointer_symbol(model, value)
            if name and lo <= (value & ~1) < hi:
                expr = asm_name(name) + (f" + {tag}" if tag else "")
                out.append(f"        DCD {expr}")
            else:
                values = [struct.unpack_from("<I", other["rom"], start - BASE + position)[0]
                          if position + 4 <= end - start else 0
                          for other, (start, end) in zip(other_models, bounds)]
                out.append("        REGW " + ", ".join(f"{v:#x}" for v in values))
            position += 4
            continue
        end = min(position + 16, len(data))
        upcoming = [offset for offset in (*special, *label_offsets) if position < offset < end]
        if upcoming:
            end = min(upcoming)
        values = ", ".join(f"0x{byte:02x}" for byte in data[position:end])
        out.append(f"        DCB {values}")
        position = end
    return out, len(relocs), sum(offset not in relocs for offset in pointer_offsets)


def generate(lo, hi, unit, routes=None):
    routes = read_routes(ROOT / "dsd/arm9/source_layout.json") if routes is None else routes
    if any(r["owner"] == unit and r["section"] == ".data" for r in routes):
        raise ValueError(f"{unit}: registered compiled source owns this span; refusing duplicate raw ADS")
    models = [load_model(region) for region in REGIONS]
    pal = models[0]
    if lo >= hi:
        raise ValueError("LO and HI must be increasing addresses")
    if not pal["sections"][".data"][0] <= lo < hi <= pal["sections"][".data"][1]:
        raise ValueError("range must lie in the PAL module .data section")
    if parse_units(ROOT / "dsd/arm9/delinks.txt").get(unit, {}).get(".data") != (lo, hi):
        raise ValueError(f"{unit} must own .data {lo:#010x}-{hi:#010x} in dsd/arm9/delinks.txt")
    bounds = []
    for model in models:
        sections = parse_units(model["model"] / "delinks.txt").get(unit, {})
        if ".data" not in sections:
            raise ValueError(f"{unit} has no modeled .data owner in {model['name']}")
        bounds.append(sections[".data"])
    if any(start & 3 != lo & 3 for start, _ in bounds):
        raise ValueError("regional start addresses must have equal modulo-4 alignment")
    for region, model, (start, end) in zip(REGIONS, models, bounds):
        if start >= end or not model["sections"][".data"][0] <= start < end <= model["sections"][".data"][1]:
            raise ValueError(f"{region} translated range is not a valid .data span")

    # Unrelocated words pointing into the loaded image must not retain PAL values.
    lengths = [end - start for start, end in bounds]
    pointer_offsets = set()
    for offset in range((-lo) & 3, max(lengths) - 3, 4):
        words = []
        for model, (start, end) in zip(models, bounds):
            if offset + 4 > end - start:
                words.append(None)
            else:
                words.append(struct.unpack_from("<I", model["rom"], start - BASE + offset)[0])
        points = [word is not None and image_bounds(model)[0] <= (word & ~1) < image_bounds(model)[1]
                  for word, model in zip(words, models)]
        if any(points):
            pointer_offsets.add(offset)

    out = [f"; Generated by tools/gen_data_unit.py for PAL range {lo:#010x}-{hi:#010x}.",
           "; Relocation words are symbolic; unrelocated pointers use regional REGW.",
           "; REGWB byte slices preserve pointer words with a symbol inside the word.",
           "        MACRO", "        REGWB $pal, $usa, $jpn", "        IF REGION_PAL",
           "        DCB $pal", "        ELSE", "        IF REGION_USA", "        DCB $usa",
           "        ELSE", "        DCB $jpn", "        ENDIF", "        ENDIF", "        MEND",
           "        MACRO", "        REGW $pal, $usa, $jpn", "        IF REGION_PAL",
           "        DCD $pal", "        ELSE", "        IF REGION_USA", "        DCD $usa",
           "        ELSE", "        DCD $jpn", "        ENDIF", "        ENDIF", "        MEND",
           f"        AREA |.data|, DATA, READWRITE, ALIGN={0 if lo & 3 else 2}"]
    counts = []
    for index, (region, model, (start, end)) in enumerate(zip(REGIONS, models, bounds)):
        if index == 0:
            out.append(f"        IF REGION_{region.upper()}")
        else:
            out.extend(("        ELSE", f"        IF REGION_{region.upper()}"))
        body, nrel, nptr = emit_region(model, start, end, models, bounds, pointer_offsets)
        out.extend(body)
        counts.append((nrel, nptr))
    out.extend(("        ENDIF", "        ENDIF", "        ENDIF", "        END"))
    return "\n".join(out) + "\n", bounds, counts


def trim_object(path, unit, region):
    """Remove only mwasm's proven zero end padding from a raw data owner."""
    from elftools.elf.elffile import ELFFile

    if not unit.startswith("src/carve_data/") or not unit.endswith(".s"):
        raise ValueError("object trimming requires a src/carve_data .s owner")
    model = load_model(region)
    sections = parse_units(model["model"] / "delinks.txt").get(unit, {})
    if set(sections) != {".data"}:
        raise ValueError(f"{unit} must be a modeled data-only owner in {region}")
    start, end = sections[".data"]
    if not model["sections"][".data"][0] <= start < end <= model["sections"][".data"][1]:
        raise ValueError(f"{unit} has an invalid modeled .data span")
    expected = end - start
    path = Path(path)
    raw = path.read_bytes()
    elf = ELFFile(io.BytesIO(raw))
    if (elf.elfclass != 32 or not elf.little_endian
            or elf["e_machine"] != "EM_ARM" or elf["e_type"] != "ET_REL"
            or elf["e_shentsize"] != 40):
        raise ValueError("object trimming requires an ELF32 little-endian ARM relocatable object")
    data_sections = [(i, section) for i, section in enumerate(elf.iter_sections())
                     if section.name == ".data"]
    if len(data_sections) != 1:
        raise ValueError("object must contain exactly one .data section")
    index, data = data_sections[0]
    if data["sh_type"] != "SHT_PROGBITS" or data["sh_flags"] & 6 != 2:
        raise ValueError("object .data must be allocated non-executable PROGBITS")
    if any(section["sh_flags"] & 2 and section["sh_size"] and i != index
           for i, section in enumerate(elf.iter_sections())):
        raise ValueError("object contains another allocated section")
    actual = data["sh_size"]
    if actual == expected:
        return 0  # Aligned owners and previously normalized objects need no change.
    if actual != ((expected + 3) & ~3) or not 0 < actual - expected <= 3:
        raise ValueError(f"object .data size {actual} does not match modeled size {expected} plus word padding")
    payload = data.data()
    if len(payload) != actual or any(payload[expected:]):
        raise ValueError("object .data has missing or nonzero end padding")
    for section in elf.iter_sections():
        if section["sh_type"] in ("SHT_SYMTAB", "SHT_DYNSYM"):
            for symbol in section.iter_symbols():
                if symbol["st_shndx"] != index:
                    continue
                # mwasm sizes its section descriptor to the original padded
                # section. It is metadata, not a named object in the tail.
                if (symbol["st_info"]["type"] == "STT_SECTION"
                        and symbol["st_value"] == 0 and symbol["st_size"] in (0, actual)):
                    continue
                if (symbol["st_value"] >= expected
                        or symbol["st_value"] + symbol["st_size"] > expected):
                    raise ValueError(f"symbol {symbol.name!r} touches discarded .data padding")
        if section["sh_type"] in ("SHT_REL", "SHT_RELA") and section["sh_info"] == index:
            for relocation in section.iter_relocations():
                if relocation["r_offset"] + 4 > expected:
                    raise ValueError("relocation touches discarded .data padding")
    field = elf["e_shoff"] + index * elf["e_shentsize"] + 20
    if field + 4 > len(raw) or struct.unpack_from("<I", raw, field)[0] != actual:
        raise ValueError("invalid .data section size field")
    # Leave payload, offsets, symbols, relocations and every other header intact.
    with path.open("r+b") as stream:
        stream.seek(field)
        stream.write(struct.pack("<I", expected))
    return actual - expected


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("lo", nargs="?", type=lambda s: int(s, 0))
    parser.add_argument("hi", nargs="?", type=lambda s: int(s, 0))
    parser.add_argument("unit", nargs="?", help=".s path registered in dsd/arm9/delinks.txt")
    parser.add_argument(
        "--all", action="store_true",
        help="generate every data-only src/carve_data unit listed in dsd/arm9/delinks.txt",
    )
    parser.add_argument("-o", "--out", help="output path (default: unit path)")
    parser.add_argument("-f", "--force", action="store_true", help="replace existing source files")
    parser.add_argument("--trim-object", metavar="PATH", help="normalize checked raw-owner assembler end padding")
    parser.add_argument("--source", help="modeled src/carve_data .s owner for --trim-object")
    parser.add_argument("--region", choices=REGIONS, default="pal", help="object region (default: pal)")
    args = parser.parse_args()

    if args.trim_object:
        if not args.source or args.all or args.out or args.force or any(
                value is not None for value in (args.lo, args.hi, args.unit)):
            parser.error("--trim-object requires --source and does not accept generation arguments")
        try:
            removed = trim_object(args.trim_object, args.source, args.region)
            if removed:
                print(f"normalized {args.trim_object}: removed {removed} zero .data padding bytes")
        except (OSError, ValueError, KeyError, struct.error) as exc:
            parser.error(str(exc))
        return
    if args.source or args.region != "pal":
        parser.error("--source and --region require --trim-object")

    routes = read_routes(ROOT / "dsd/arm9/source_layout.json")
    routed = {(r["owner"], r["section"]) for r in routes}
    if args.all:
        if any(value is not None for value in (args.lo, args.hi, args.unit)) or args.out:
            parser.error("--all does not accept LO, HI, UNIT, or --out")
        selected = [
            (path, sections[".data"])
            for path, sections in parse_units(ROOT / "dsd/arm9/delinks.txt").items()
            if path.startswith("src/carve_data/") and set(sections) == {".data"}
            and (path, ".data") not in routed
        ]
        if not selected:
            parser.error("no data-only src/carve_data units found in dsd/arm9/delinks.txt")
    else:
        if None in (args.lo, args.hi, args.unit):
            parser.error("provide LO HI UNIT or use --all")
        selected = [(args.unit, (args.lo, args.hi))]

    try:
        for unit, (lo, hi) in selected:
            output = Path(args.out or unit)
            if not output.is_absolute():
                output = ROOT / output
            if output.exists() and not args.force:
                raise ValueError(f"refusing overwrite {output}; pass --force")
            source, bounds, counts = generate(lo, hi, unit, routes)
            output.parent.mkdir(parents=True, exist_ok=True)
            output.write_text(source)
            ranges = ", ".join(
                f"{name}={start:#x}-{end:#x}" for name, (start, end) in zip(REGIONS, bounds)
            )
            print(f"wrote {output}: {ranges}; relocations/REGW " + ", ".join(
                f"{counts[i][0]}/{counts[i][1]} {REGIONS[i]}" for i in range(3)
            ))
    except (OSError, ValueError, KeyError, struct.error) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
