#!/usr/bin/env python3
"""Assemble the maintained secure-area stubs, preserve private data, and KEY1-encrypt.

The generated secure_area.s remains the encrypted DATA transport expected by Make.
No executable bytes are copied from a ROM: secure_stubs.s owns all 17 reviewed
Thumb SVC bodies; secure_layout.tsv owns their regional placement. Only the exact
complement of those bodies and the deterministic encryObj marker is retained as
private data. A known local ARM7 BIOS is required; set ARM7_BIOS or pass --bios.
"""
import argparse
import csv
import hashlib
import io
import json
import os
import struct
from pathlib import Path

import rom_assets
from decrypt_secure import (BIOS_KEY_OFFSET, BIOS_KEY_SIZE, ENCRY_OBJ,
                            KNOWN_BIOS_SHA1, Blowfish, decrypt_secure_area)

ROOT = Path(__file__).resolve().parent.parent
REGIONS = {
    "pal": "extract/arm9/arm9.bin",
    "usa": "extract_usa/arm9/arm9.bin",
    "jpn": "extract_jpn/arm9/arm9.bin",
}
BASE, SIZE = 0x02004000, 0x800
SOURCE = ROOT / "src/blob/secure_stubs.s"
LAYOUT = ROOT / "src/blob/secure_layout.tsv"
SERVICES = (0, 3, 4, 5, 6, 9, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21)
# Batch30's independently decrypted and reviewed secure-area layouts.
PLAINTEXT_SHA256 = {
    "pal": "8500a05b31e27d3433a33b71105a146508a2434fed56e4febb3fe2ece126eb1a",
    "usa": "a27881584454b263cbdbd82203a7c89c8ec7b662788ccf807f4b8b2153c6e390",
    "jpn": "5b9a080f71f63c4c6d26c0086e787d04d38cff71de74c20e63858f4f5bd5a031",
}


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def load_layout(path=LAYOUT):
    with path.open(encoding="utf-8", newline="") as stream:
        reader = csv.DictReader(stream, delimiter="\t")
        if reader.fieldnames != ["symbol", "service", *REGIONS]:
            raise ValueError("secure layout: unexpected columns")
        rows = list(reader)
    if len(rows) != len(SERVICES):
        raise ValueError("secure layout: expected exactly 17 reviewed SVC stubs")
    for row, service in zip(rows, SERVICES):
        if None in row or any(value is None for value in row.values()):
            raise ValueError("secure layout: incomplete or excess columns")
        if (row["symbol"] != f"secure_svc_{service:02x}"
                or int(row["service"], 0) != service):
            raise ValueError("secure layout: unexpected symbol/service/order")
        for region in REGIONS:
            row[region] = int(row[region], 0) - BASE
            if row[region] & 1 or not 8 <= row[region] <= SIZE - 4:
                raise ValueError(f"secure layout: {region} stub outside aligned code bounds")
    for region in REGIONS:
        offsets = sorted(row[region] for row in rows)
        if any(a + 4 > b for a, b in zip(offsets, offsets[1:])):
            raise ValueError(f"secure layout: overlapping {region} code")
    return rows


def assemble_stubs(work_dir, layout):
    """Use the existing pinned ADS assembler contract; never encode instructions here."""
    from build_paths import wire
    from codegen_matrix import compile_obj
    from elftools.elf.elffile import ELFFile

    work_dir.mkdir(parents=True, exist_ok=True)
    paths = wire(ROOT)
    obj = work_dir / "secure_stubs.o"
    # Use the no-space checkout alias, including for an explicitly spaced checkout.
    source = paths["root"] / SOURCE.relative_to(ROOT)
    aliased_obj = paths["root"] / obj.relative_to(ROOT)
    ok, message = compile_obj("dsi/1.2p1", source, "", aliased_obj, paths["root"])
    if not ok:
        raise ValueError(f"secure stub assembly failed: {message}")
    elf = ELFFile(io.BytesIO(obj.read_bytes()))
    if elf.elfclass != 32 or not elf.little_endian or elf["e_machine"] != "EM_ARM":
        raise ValueError("secure stubs: expected ELF32 little-endian ARM object")
    sections = list(elf.iter_sections())
    code = elf.get_section_by_name(".secure_stubs")
    if code is None or code["sh_type"] != "SHT_PROGBITS" or code["sh_flags"] != 6:
        raise ValueError("secure stubs: expected read-only executable section")
    if code["sh_size"] != 4 * len(layout):
        raise ValueError("secure stubs: expected exactly 68 instruction bytes")
    if any(s["sh_size"] and s["sh_flags"] & 2 and s.name != code.name for s in sections):
        raise ValueError("secure stubs: unexpected additional allocated section")
    index = next(i for i, s in enumerate(sections) if s.name == code.name)
    if any(s["sh_type"] in ("SHT_REL", "SHT_RELA") and s["sh_info"] == index
           and s.num_relocations() for s in sections):
        raise ValueError("secure stubs: position-independent bodies must have no relocations")
    symbols = elf.get_section_by_name(".symtab")
    if symbols is None:
        raise ValueError("secure stubs: missing symbol table")
    for i, row in enumerate(layout):
        matches = symbols.get_symbol_by_name(row["symbol"]) or []
        if (len(matches) != 1 or matches[0]["st_shndx"] != index
                or (matches[0]["st_value"] & ~1) != i * 4
                or matches[0]["st_info"]["bind"] != "STB_GLOBAL"):
            raise ValueError(f"secure stubs: unexpected placement of {row['symbol']}")
    return code.data()


def data_spans(layout, region):
    """The reviewed non-executable gaps, excluding both marker and complete stubs."""
    start = len(ENCRY_OBJ)
    for row in sorted(layout, key=lambda row: row[region]):
        end = row[region]
        yield start, end
        start = end + 4
    yield start, SIZE


def capture_padding(plain, layout, region):
    if len(plain) != SIZE:
        raise ValueError("secure area: expected 0x800 plaintext bytes")
    return b"".join(plain[lo:hi] for lo, hi in data_spans(layout, region))


def rebuild_plaintext(stubs, padding, layout, region):
    if len(stubs) != 4 * len(layout) or len(padding) != SIZE - 8 - len(stubs):
        raise ValueError("secure area: incorrect instruction or private data length")
    plain = bytearray(SIZE)
    plain[:8] = ENCRY_OBJ
    cursor = 0
    for lo, hi in data_spans(layout, region):
        plain[lo:hi] = padding[cursor:cursor + hi - lo]
        cursor += hi - lo
    for i, row in enumerate(layout):
        offset = row[region]
        plain[offset:offset + 4] = stubs[4 * i:4 * i + 4]
    return bytes(plain)


def encrypt_prefix(bios, gamecode, plain):
    if len(plain) != SIZE or plain[:8] != ENCRY_OBJ:
        raise ValueError("secure area: invalid plaintext size or marker")
    key = bios[BIOS_KEY_OFFSET:BIOS_KEY_OFFSET + BIOS_KEY_SIZE]
    if len(key) != BIOS_KEY_SIZE:
        raise ValueError("ARM7 BIOS is too small for the KEY1 tables")
    encrypted = bytearray(plain)
    # Inverse of decrypt_secure_area(..., 'dsrom'): level 3, then level 2.
    Blowfish(key, gamecode, 3).encrypt(encrypted, 0, SIZE)
    Blowfish(key, gamecode, 2).encrypt(encrypted, 0, 8)
    return bytes(encrypted)


def generate(bios_path, work_dir):
    try:
        bios = bios_path.read_bytes()
    except OSError as exc:
        raise ValueError("cannot read local private ARM7 BIOS") from exc
    if hashlib.sha1(bios).hexdigest() not in KNOWN_BIOS_SHA1:
        raise ValueError("ARM7 BIOS is not one of decrypt_secure.py's known private dumps")
    work_dir = work_dir.resolve()
    if not work_dir.is_relative_to(ROOT / "build"):
        raise ValueError("--work-dir must be inside this checkout's build directory")
    layout = load_layout()
    stubs = assemble_stubs(work_dir, layout)
    images, proof = [], {}
    for region, relative in REGIONS.items():
        manifest = rom_assets.load_manifest(region, ROOT)
        gamecode = manifest["blocks"]["header"]["data"][0x0c:0x10]
        if gamecode != rom_assets.REGION_CODES[region]:
            raise ValueError(f"{region}: unexpected regional KEY1 game code")
        seed = int.from_bytes(gamecode, "little")
        with (ROOT / relative).open("rb") as stream:
            original = stream.read(SIZE)
        if len(original) != SIZE or sha256(original) != manifest["blob"]["sha256"]:
            raise ValueError(f"{relative}: .blob size/hash differs from regional manifest")
        reference = bytes(decrypt_secure_area(bios, seed, original, "dsrom"))
        if reference[:8] != ENCRY_OBJ or sha256(reference) != PLAINTEXT_SHA256[region]:
            raise ValueError(f"{region}: plaintext differs from the independently reviewed layout")
        padding = capture_padding(reference, layout, region)
        plain = rebuild_plaintext(stubs, padding, layout, region)
        if plain != reference:
            raise ValueError(f"{region}: static assembled stubs do not match reviewed plaintext")
        blob = encrypt_prefix(bios, seed, plain)
        if blob != original:
            raise ValueError(f"{region}: KEY1 reconstruction differs from original stored prefix")
        images.append(blob)
        (work_dir / f"{region}-padding.bin").write_bytes(padding)
        (work_dir / f"{region}-plain.bin").write_bytes(plain)
        (work_dir / f"{region}-encrypted.bin").write_bytes(blob)
        proof[region] = {
            "gamecode": gamecode.decode("ascii"),
            "instruction_bytes": len(stubs), "private_data_bytes": len(padding),
            "deterministic_marker_bytes": 8,
            "padding_sha256": sha256(padding), "plaintext_sha256": sha256(plain),
            "encrypted_sha256": sha256(blob),
            "plaintext_exact": True, "encrypted_prefix_exact": True,
            "stubs": [{"symbol": row["symbol"], "address": f"{BASE + row[region]:#010x}",
                       "size": 4} for row in layout],
        }

    out = [
        "; Generated by tools/gen_blob_unit.py: encrypted DATA, not instruction source.",
        "; Instructions: src/blob/secure_stubs.s; placement: src/blob/secure_layout.tsv.",
        "; Only private non-executable gaps come from the decrypted regional inputs.",
        "; Static assembled plaintext and encrypted 0x800-byte prefix checked exactly.",
        "; Stored range: 0x02004000..0x02004800 (0x800 bytes).",
        " MACRO", " REGW $pal, $usa, $jpn", " IF REGION_PAL", " DCD $pal",
        " ELSE", " IF REGION_USA", " DCD $usa", " ELSE", " DCD $jpn",
        " ENDIF", " ENDIF", " MEND", " AREA |.blob|, DATA, READWRITE, ALIGN=2",
    ]
    differing = 0
    for offset in range(0, SIZE, 4):
        values = [struct.unpack_from("<I", image, offset)[0] for image in images]
        if values[0] == values[1] == values[2]:
            out.append(f" DCD {values[0]:#010x}")
        else:
            out.append(" REGW " + ", ".join(f"{value:#010x}" for value in values))
            differing += 1
    out.append(" END")
    report = {"source_sha256": sha256(SOURCE.read_bytes()),
              "layout_sha256": sha256(LAYOUT.read_bytes()),
              "assembled_stubs_sha256": sha256(stubs), "regions": proof}
    (work_dir / "proof.json").write_text(json.dumps(report, indent=2) + "\n")
    return "\n".join(out) + "\n", differing


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", default="src/blob/secure_area.s")
    parser.add_argument("--bios", type=Path, default=os.environ.get("ARM7_BIOS"),
                        help="local private ARM7 BIOS (or set ARM7_BIOS)")
    parser.add_argument("--work-dir", type=Path, default=ROOT / "build/blob-source",
                        help="private assembly/data/proof directory under build/")
    parser.add_argument("--force", action="store_true")
    args = parser.parse_args()
    if args.bios is None:
        parser.error("--bios or ARM7_BIOS is required to rebuild secure-area instructions")
    output = Path(args.out)
    if not output.is_absolute():
        output = ROOT / output
    if output.exists() and not args.force:
        parser.error(f"refusing overwrite {output}; pass --force")
    try:
        source, differing = generate(args.bios, args.work_dir)
    except (OSError, ValueError, KeyError, struct.error) as exc:
        parser.error(str(exc))
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(source)
    print(f"wrote {output}: {SIZE:#x} bytes, {differing}/{SIZE // 4} regional encrypted words; "
          "17 static SVC stubs/region; plaintext and encrypted prefixes exact")


if __name__ == "__main__":
    main()
