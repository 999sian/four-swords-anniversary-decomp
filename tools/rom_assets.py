#!/usr/bin/env python3
"""Capture and load byte-exact source assets used by rom_rebuild.py."""
import csv
import hashlib
import json
import struct
from pathlib import Path

from formats import kmsg, patbin

REGION_CODES = {"pal": b"KQ9V", "usa": b"KQ9E", "jpn": b"KQ9J"}
FORMAT = "four-swords-rom-source"
VERSION = "1"


def u32(data, offset):
    return struct.unpack_from("<I", data, offset)[0]


def fnt_bytes(names):
    out = bytearray(struct.pack("<IHH", 8, 0, 1))
    for name in names:
        encoded = name.encode("ascii")
        if not 1 <= len(encoded) <= 0x7f or "/" in name or "\\" in name:
            raise ValueError(f"unsupported NitroFS root filename: {name!r}")
        out.append(len(encoded))
        out.extend(encoded)
    out.append(0)
    return bytes(out)


def _fnt_files(rom, fnt_offset, fnt_size, fat_offset, fat_size):
    fnt = rom[fnt_offset:fnt_offset + fnt_size]
    fat = rom[fat_offset:fat_offset + fat_size]
    if len(fnt) != fnt_size or fnt_size < 9 or len(fat) != fat_size or fat_size % 8:
        raise ValueError("invalid NitroFS FNT/FAT bounds")
    entries_offset, first_file_id, directory_count = struct.unpack_from("<IHH", fnt)
    if (entries_offset, first_file_id, directory_count) != (8, 0, 1):
        raise ValueError("only the single-root NitroFS layout is supported")

    names, pos = [], entries_offset
    while pos < len(fnt) and fnt[pos]:
        length = fnt[pos]
        pos += 1
        if length & 0x80:
            raise ValueError("nested NitroFS directories are not supported")
        end = pos + length
        if end > len(fnt):
            raise ValueError("truncated NitroFS filename")
        names.append(fnt[pos:end].decode("ascii"))
        pos = end
    if pos >= len(fnt) or any(fnt[pos + 1:]) or fnt_bytes(names) != fnt:
        raise ValueError("NitroFS FNT is not the expected flat bytewise-sorted table")
    if names != sorted(names) or len(names) != fat_size // 8:
        raise ValueError("NitroFS FNT order/count does not match FAT")

    files = []
    for file_id, name in enumerate(names):
        start, end = struct.unpack_from("<II", fat, file_id * 8)
        if start > end or end > len(rom):
            raise ValueError(f"invalid NitroFS range for {name}: {start:#x}..{end:#x}")
        files.append((file_id, name, start, end, bytes(rom[start:end])))
    return files


def _json_bytes(value):
    return (json.dumps(value, ensure_ascii=False, indent=2) + "\n").encode("utf-8")


def _structured_source(name, payload):
    if name.endswith(".kmsg"):
        archive = kmsg.Kmsg.parse(payload)
        messages = []
        for message_id, languages in archive.messages.items():
            messages.append({
                "id": message_id,
                "languages": [
                    {"slot": slot, "tokens": [token if isinstance(token, str) else list(token) for token in tokens]}
                    for slot, tokens in sorted(languages.items())
                ],
            })
        return "kmsg-json", f"files/{name}.json", _json_bytes({
            "format": "KMSG", "version": archive.version,
            "reserved": archive.reserved, "messages": messages,
        })
    if name == "pat.bin":
        archive = patbin.parse(payload)
        return "pat-json", f"files/{name}.json", _json_bytes({
            "format": "PAT", "pool_start": archive.pool_start,
            "tail": archive.tail.hex(), "entries": archive.entries,
            "records": [[[item.x, item.y, item.flags, item.tile, item.pal]
                         for item in record.items] for record in archive.records],
        })
    return "binary", f"files/{name}", payload


def _from_structured_source(kind, path):
    source = json.loads(path.read_text(encoding="utf-8"))
    if kind == "kmsg-json":
        if source.get("format") != "KMSG":
            raise ValueError(f"{path}: expected KMSG source")
        messages = {}
        for item in source["messages"]:
            message_id = item["id"]
            if message_id in messages:
                raise ValueError(f"{path}: duplicate message id {message_id}")
            languages = {}
            for entry in item["languages"]:
                slot = entry["slot"]
                if slot in languages:
                    raise ValueError(f"{path}: duplicate language slot {slot}")
                languages[slot] = [token if isinstance(token, str) else tuple(token)
                                   for token in entry["tokens"]]
            messages[message_id] = languages
        return kmsg.Kmsg(messages, source["version"], source["reserved"]).serialize()
    if kind == "pat-json":
        if source.get("format") != "PAT":
            raise ValueError(f"{path}: expected PAT source")
        records = [patbin.Record([patbin.Item(*item) for item in record])
                   for record in source["records"]]
        archive = patbin.PatBin(source["entries"], records, source["pool_start"],
                                bytes.fromhex(source["tail"]))
        return archive.pack()
    raise ValueError(f"unsupported payload source kind: {kind}")


def _write_asset(root, relative, payload):
    path = root / relative
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(payload)
    return hashlib.sha256(payload).hexdigest()


def capture_from_rom(rom, region, repo_root):
    if region not in REGION_CODES or len(rom) < 0x1000 or rom[0x0c:0x10] != REGION_CODES[region]:
        raise ValueError(f"ROM does not match region {region}")
    arm9_offset = u32(rom, 0x20)
    banner_offset, banner_size = u32(rom, 0x68), u32(rom, 0x208)
    fnt_offset, fnt_size = u32(rom, 0x40), u32(rom, 0x44)
    fat_offset, fat_size = u32(rom, 0x48), u32(rom, 0x4c)
    if not 0x1000 <= arm9_offset <= len(rom) or banner_offset + banner_size > len(rom):
        raise ValueError("invalid NDS ARM9/banner bounds")
    if fnt_offset + fnt_size > len(rom) or fat_offset + fat_size > len(rom):
        raise ValueError("invalid NitroFS FNT/FAT bounds")

    files = _fnt_files(rom, fnt_offset, fnt_size, fat_offset, fat_size)
    asset_root = Path(repo_root) / "rom_assets" / region
    asset_root.mkdir(parents=True, exist_ok=True)

    header = bytes(rom[:0x1000])
    nonload = bytes(rom[0x1000:arm9_offset])
    banner = bytes(rom[banner_offset:banner_offset + banner_size])
    block_rows = []
    for name, start, end, payload, relative in (
        ("header", 0, 0x1000, header, "header.bin"),
        ("nonload", 0x1000, arm9_offset, nonload, "nonload_1000_3fff.bin"),
        ("banner", banner_offset, banner_offset + banner_size, banner, "banner.bin"),
    ):
        digest = _write_asset(asset_root, relative, payload)
        block_rows.append(("block", name, hex(start), hex(end), len(payload), digest, relative))

    file_rows = []
    for file_id, name, start, end, payload in files:
        kind, relative, source = _structured_source(name, payload)
        _write_asset(asset_root, relative, source)
        file_rows.append(("file", file_id, name, hex(start), hex(end), len(payload),
                          hashlib.sha256(payload).hexdigest(), kind, relative))

    blob = bytes(rom[arm9_offset:arm9_offset + 0x800])
    if len(blob) != 0x800:
        raise ValueError("ROM is truncated in ARM9 .blob range")
    manifest = asset_root / "manifest.tsv"
    with manifest.open("w", encoding="utf-8", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        writer.writerow(("format", FORMAT, VERSION))
        writer.writerow(("region", region))
        writer.writerows(block_rows)
        writer.writerow(("layout", "fnt", hex(fnt_offset), fnt_size))
        writer.writerow(("layout", "fat", hex(fat_offset), fat_size))
        writer.writerow(("blob", "arm9", "0x4000", "0x4800", len(blob),
                         hashlib.sha256(blob).hexdigest()))
        writer.writerows(file_rows)
    return manifest, len(files), sum(row[5] for row in file_rows)


def _asset_path(root, relative):
    path = Path(relative)
    if path.is_absolute() or ".." in path.parts:
        raise ValueError(f"asset path must stay under manifest directory: {relative!r}")
    return root / path


def load_manifest(region, repo_root):
    asset_root = Path(repo_root) / "rom_assets" / region
    rows = list(csv.reader((asset_root / "manifest.tsv").open(encoding="utf-8", newline=""),
                           delimiter="\t"))
    if not rows or rows[0] != ["format", FORMAT, VERSION] or len(rows) < 3 or rows[1] != ["region", region]:
        raise ValueError(f"{asset_root}/manifest.tsv: unsupported format or region")

    blocks, layout, files, blob = {}, {}, [], None
    for row in rows[2:]:
        if row[0] == "block" and len(row) == 7:
            _, name, start, end, size, digest, relative = row
            if name in blocks:
                raise ValueError(f"{asset_root}/manifest.tsv: duplicate block {name}")
            data = _asset_path(asset_root, relative).read_bytes()
            if len(data) != int(size) or hashlib.sha256(data).hexdigest() != digest:
                raise ValueError(f"{relative}: size/SHA-256 does not match manifest")
            blocks[name] = {"start": int(start, 0), "end": int(end, 0), "data": data}
        elif row[0] == "layout" and len(row) == 4:
            _, name, offset, size = row
            if name in layout:
                raise ValueError(f"{asset_root}/manifest.tsv: duplicate layout {name}")
            layout[name] = (int(offset, 0), int(size, 0))
        elif row[0] == "blob" and len(row) == 6:
            _, name, start, end, size, digest = row
            if blob is not None or name != "arm9":
                raise ValueError(f"{asset_root}/manifest.tsv: unexpected blob row")
            blob = {"start": int(start, 0), "end": int(end, 0),
                    "size": int(size, 0), "sha256": digest}
        elif row[0] == "file" and len(row) == 9:
            _, file_id, name, start, end, size, digest, kind, relative = row
            path = _asset_path(asset_root, relative)
            payload = path.read_bytes() if kind == "binary" else _from_structured_source(kind, path)
            size, start, end = int(size), int(start, 0), int(end, 0)
            if len(payload) != size or end - start != size or hashlib.sha256(payload).hexdigest() != digest:
                raise ValueError(f"{name}: source size/SHA-256/range does not match manifest")
            files.append({"id": int(file_id), "name": name, "start": start, "end": end,
                          "data": payload})
        else:
            raise ValueError(f"{asset_root}/manifest.tsv: invalid row {row!r}")

    if set(blocks) != {"header", "nonload", "banner"} or set(layout) != {"fnt", "fat"} or blob is None:
        raise ValueError(f"{asset_root}/manifest.tsv: missing required source rows")
    header = blocks["header"]["data"]
    if len(header) != 0x1000 or u32(header, 0x20) != blocks["nonload"]["end"]:
        raise ValueError("header/non-load manifest boundary mismatch")
    if (blocks["header"]["start"], blocks["header"]["end"]) != (0, 0x1000):
        raise ValueError("invalid header manifest range")
    if (blocks["nonload"]["start"], blocks["nonload"]["end"]) != (0x1000, u32(header, 0x20)):
        raise ValueError("invalid non-load manifest range")
    if (blocks["banner"]["start"], blocks["banner"]["end"]) != (
            u32(header, 0x68), u32(header, 0x68) + u32(header, 0x208)):
        raise ValueError("banner/header manifest boundary mismatch")
    if layout["fnt"] != (u32(header, 0x40), u32(header, 0x44)) or \
            layout["fat"] != (u32(header, 0x48), u32(header, 0x4c)):
        raise ValueError("FNT/FAT manifest layout does not match header")
    if blob != {"start": 0x4000, "end": 0x4800, "size": 0x800, "sha256": blob["sha256"]}:
        raise ValueError("invalid ARM9 .blob manifest range")
    names = [file["name"] for file in files]
    if [file["id"] for file in files] != list(range(len(files))) or names != sorted(names):
        raise ValueError("manifest NitroFS files must have sequential IDs and sorted root names")
    if len(fnt_bytes(names)) != layout["fnt"][1] or 8 * len(files) != layout["fat"][1]:
        raise ValueError("manifest NitroFS file list does not match recorded FNT/FAT sizes")
    return {"blocks": blocks, "layout": layout, "files": files, "blob": blob}
