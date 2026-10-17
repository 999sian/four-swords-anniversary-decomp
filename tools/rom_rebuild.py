#!/usr/bin/env python3
"""Reassemble the complete ROM from source-linked code and tracked ROM assets.

Usage:
  python3 tools/rom_rebuild.py capture ORIG.nds [--region pal|usa|jpn]
  python3 tools/rom_rebuild.py [build] [--region pal|usa|jpn]
      [--arm9 F] [--arm7 F] [--arm9i F] [--arm7i F] [--blob F] [--orig ORIG.nds] [--out DIR]

`capture` imports the NDS/TWL header (including the original RSA signature),
banner, non-load bytes, and NitroFS payloads into `rom_assets/<region>/`;
it also writes the legacy `extract_raw/` capture. The checked-in TSV manifest
records every file's original offset, size, and SHA-256. KMSG and pat.bin use
structured JSON sources; other payloads are stored as exact binary assets.

`build` consumes that manifest plus linked ARM9/ARM7/ARM9i/ARM7i images.
It regenerates FNT/FAT, layout fields, CRCs, HMACs, digest tables, and
modcrypt ciphertext. The RSA signature at 0xF80 is carried verbatim from the
tracked header template when its signed bytes are unchanged; otherwise it is
cleared because the Nintendo private key is unavailable. `--orig` is optional
and only enables the byte-for-byte comparison oracle.
"""
import argparse, hashlib, hmac, struct, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import twl  # crc16, modcrypt, modcrypt_key, verify: project's oracle
import rom_assets


REGIONS = {
    "pal": (b"KQ9V", "extract", "extract_twl", "extract_raw", "build"),
    "usa": (b"KQ9E", "extract_usa", "extract_twl/usa", "extract_raw/usa", "build/usa"),
    "jpn": (b"KQ9J", "extract_jpn", "extract_twl/jpn", "extract_raw/jpn", "build/jpn"),
}
SECTOR, BLOCK = 0x400, 32
 


def al(x, a): return (x + a - 1) // a * a
def p32(b, o, v): struct.pack_into("<I", b, o, v)


def region_paths(region):
    _, extract, twldir, raw, builddir = REGIONS[region]
    return tuple(ROOT / p for p in (extract, twldir, raw, builddir))


def check_region(data, region, label):
    expected = REGIONS[region][0]
    if len(data) < 0x1000 or data[0x0C:0x10] != expected:
        sys.exit("%s: expected %s region gamecode %s, got %r" %
                 (label, region, expected.decode(), data[0x0C:0x10]))


def capture(orig, region="pal"):
    if not orig:
        sys.exit("capture requires an original .nds")
    r = Path(orig).read_bytes()
    check_region(r, region, str(orig))
    _, _, raw, _ = region_paths(region)
    arm9_offset = twl.u32(r, 0x20)
    banner_offset, banner_size = twl.u32(r, 0x68), twl.u32(r, 0x208)
    if not 0x1000 <= arm9_offset <= len(r) or banner_offset + banner_size > len(r):
        sys.exit("%s: invalid ARM9/banner offsets" % orig)
    raw.mkdir(parents=True, exist_ok=True)
    (raw / "banner.bin").write_bytes(r[banner_offset:banner_offset + banner_size])
    (raw / "nonload_1000_3FFF.bin").write_bytes(r[0x1000:arm9_offset])
    manifest, count, size = rom_assets.capture_from_rom(r, region, ROOT)
    print("captured %s source assets: %d files, %d bytes; manifest %s" %
          (region, count, size, manifest.relative_to(ROOT)))




def build(arm9, arm7, dec9, dec7, blob, region="pal"):
    """Return (ROM bytes, layout dict, HMAC key) for the selected region."""
    source = rom_assets.load_manifest(region, ROOT)
    hdr = bytearray(source["blocks"]["header"]["data"])
    check_region(hdr, region, f"rom_assets/{region}/header.bin")
    nonload = source["blocks"]["nonload"]["data"]
    banner = source["blocks"]["banner"]["data"]
    files = [entry["name"] for entry in source["files"]]
    blobs = [entry["data"] for entry in source["files"]]

    expected_blob = source["blob"]
    if len(blob) != expected_blob["size"] or hashlib.sha256(blob).hexdigest() != expected_blob["sha256"]:
        sys.exit(f"{region}: source .blob input differs from rom_assets/{region}/manifest.tsv")
    if len(arm9) < len(blob):
        sys.exit(f"{region}: ARM9 image is shorter than source .blob")
    arm9 = bytearray(arm9)
    arm9[:len(blob)] = blob
    if len(nonload) != twl.u32(hdr, 0x20) - 0x1000:
        sys.exit(f"{region}: source manifest non-load area does not match header ARM9 offset")

    # ---- layout (512-aligned NTR; retain the regional TWL alignment residue) ----
    L = {}
    L["arm9"] = twl.u32(hdr, 0x20); a9end = L["arm9"] + len(arm9)
    L["arm7"] = al(a9end, 0x200); a7end = L["arm7"] + len(arm7)
    fnt = bytearray(struct.pack("<IHH", 8, 0, 1))
    for n in files:
        fnt += bytes([len(n)]) + n.encode()
    fnt += b"\0"
    L["fnt"] = al(a7end, 0x200)
    L["fat"] = al(L["fnt"] + len(fnt), 0x200)
    L["banner"] = al(L["fat"] + 8 * len(files), 0x200)
    fat, pos = bytearray(), al(L["banner"] + len(banner), 0x200)
    L["files"] = pos
    for b in blobs:
        fat += struct.pack("<II", pos, pos + len(b)); pos = al(pos + len(b), 0x200)
    fend = struct.unpack_from("<I", fat, len(fat) - 4)[0]     # end of the last file (unaligned)
    for kind, actual in (("fnt", (L["fnt"], len(fnt))),
                         ("fat", (L["fat"], len(fat)))):
        if actual != source["layout"][kind]:
            sys.exit(f"{region}: generated {kind.upper()} layout {actual} differs from manifest {source['layout'][kind]}")
    if L["banner"] != source["blocks"]["banner"]["start"]:
        sys.exit(f"{region}: generated banner offset differs from manifest")
    for (start, end), expected in zip(struct.iter_unpack("<II", fat), source["files"]):
        if (start, end) != (expected["start"], expected["end"]):
            sys.exit(f"{region}: generated FAT range for {expected['name']} differs from manifest")
    L["ntr_end"] = al(fend, SECTOR)
    # sector/block table sizes depend on the TWL length, which depends only on the payload sizes
    a9i_len, a9i_pad = len(dec9), al(len(dec9), 16)
    twl_rel_a7i = al(a9i_pad, 0x800)
    twl_len = al(twl_rel_a7i + len(dec7), 0x800)
    L["digest_start"] = twl.u32(hdr, 0x1E0)
    nsec = (L["ntr_end"] - L["digest_start"]) // SECTOR + twl_len // SECTOR
    nblk = -(-nsec // BLOCK)
    L["stab"], L["stab_len"] = L["ntr_end"], nblk * BLOCK * 20
    L["btab"], L["btab_len"] = al(L["stab"] + L["stab_len"], 0x200), nblk * 20
    L["ntr_size"] = al(L["btab"] + L["btab_len"], 0x200)
    twl_alignment = twl.u32(hdr, 0x1C0) % 0x800
    L["twl"] = twl_start = al(L["ntr_size"] - twl_alignment, 0x800) + twl_alignment
    L["arm9i"], L["arm7i"] = twl_start, twl_start + twl_rel_a7i
    L["total"] = twl_start + twl_len
    L["twl_len"], L["nsec"] = twl_len, nsec

    # ---- body ----
    plain = bytearray(b"\xff" * L["total"])          # every gap in the original is 0xFF
    plain[0:0x1000] = hdr
    plain[0x1000:L["arm9"]] = nonload
    plain[L["arm9"]:a9end] = arm9
    plain[L["arm7"]:a7end] = arm7
    plain[L["fnt"]:L["fnt"] + len(fnt)] = fnt
    plain[L["fat"]:L["fat"] + len(fat)] = fat
    plain[L["banner"]:L["banner"] + len(banner)] = banner
    for (s, e), b in zip(struct.iter_unpack("<II", bytes(fat)), blobs):
        plain[s:e] = b
    plain[L["arm9i"]:L["arm9i"] + a9i_len] = dec9
    plain[L["arm7i"]:L["arm7i"] + len(dec7)] = dec7

    # ---- header fields (layout) ----
    for off, v in [(0x20, L["arm9"]), (0x2C, len(arm9)), (0x30, L["arm7"]), (0x3C, len(arm7)), (0x40, L["fnt"]), (0x44, len(fnt)),
                   (0x48, L["fat"]), (0x4C, len(fat)), (0x68, L["banner"]), (0x80, L["ntr_size"]),
                   (0x1C0, L["arm9i"]), (0x1CC, a9i_len), (0x1D0, L["arm7i"]), (0x1DC, len(dec7)),
                   (0x1E0, L["digest_start"]), (0x1E4, L["ntr_end"] - L["digest_start"]), (0x1E8, twl_start), (0x1EC, twl_len),
                   (0x1F0, L["stab"]), (0x1F4, L["stab_len"]), (0x1F8, L["btab"]), (0x1FC, L["btab_len"]),
                   (0x208, len(banner)), (0x210, L["total"]),
                   (0x220, L["arm9i"]), (0x224, a9i_pad), (0x228, L["arm7i"]), (0x22C, al(len(dec7), 16))]:
        p32(plain, off, v)
    struct.pack_into("<H", plain, 0x6C, twl.crc16(plain[0x4000:0x8000]))            # secure-area CRC over stored bytes
    _, hk = twl.find_hmac_key(plain)
    if hk is None or hk not in arm9:
        sys.exit(f"{region}: linked ARM9 does not contain its header-authenticated HMAC key")
    H = lambda data: hmac.new(hk, data, hashlib.sha1).digest()
    for label, data, offset in (
            ("ARM9", arm9, 0x300), ("ARM7", arm7, 0x314), ("banner", banner, 0x33C),
            ("ARM9i", dec9, 0x350), ("ARM7i", dec7, 0x364)):
        if H(data) != hdr[offset:offset + 20]:
            sys.exit(f"{region}: {label} source input does not match manifest header HMAC")
    # ---- HMACs ----
    plain[0x300:0x314] = H(arm9)
    plain[0x314:0x328] = H(arm7)
    plain[0x33C:0x350] = H(banner)
    plain[0x350:0x364] = H(dec9)
    plain[0x364:0x378] = H(dec7)
    plain[0x3A0:0x3B4] = H(arm9[0x4000:])
    # ---- digest tree (NTR from stored bytes, TWL from PLAINTEXT, so hash before modcrypt) ----
    offs = list(range(L["digest_start"], L["ntr_end"], SECTOR)) + list(range(twl_start, twl_start + twl_len, SECTOR))
    stab = b"".join(H(bytes(plain[o:o + SECTOR])) for o in offs).ljust(L["stab_len"], b"\0")
    btab = b"".join(H(stab[i * BLOCK * 20:(i + 1) * BLOCK * 20]) for i in range(nblk))
    plain[L["stab"]:L["stab"] + len(stab)] = stab
    plain[L["btab"]:L["btab"] + len(btab)] = btab
    plain[0x328:0x33C] = H(btab)
    struct.pack_into("<H", plain, 0x15E, twl.crc16(plain[:0x15E]))
    if plain[:0xE00] != hdr[:0xE00]:
        plain[0xF80:0x1000] = b"\0" * 0x80
    # ---- modcrypt (key needs the final header: 0x350 + game code; IVs = 0x300 / 0x314) ----
    rom = bytearray(plain)
    key = twl.modcrypt_key(plain)
    a9 = twl.modcrypt(bytes(plain[L["arm9i"]:L["arm9i"] + a9i_pad]), key, bytes(plain[0x300:0x310]))
    a7 = twl.modcrypt(bytes(plain[L["arm7i"]:L["arm7i"] + al(len(dec7), 16)]), key, bytes(plain[0x314:0x324]))
    rom[L["arm9i"]:L["arm9i"] + a9i_pad] = a9
    rom[L["arm7i"]:L["arm7i"] + len(a7)] = a7
    return bytes(rom), L, hk


# ---------------- attribution of differing bytes ----------------
HDR_FIELDS = [
    (0x00, 12, "header: title"), (0x0C, 4, "header: game code"), (0x20, 8, "header: ARM9 rom off/entry"),
    (0x28, 8, "header: ARM9 load/size"), (0x30, 16, "header: ARM7 off/entry/load/size"), (0x40, 16, "header: FNT/FAT off+size"),
    (0x68, 4, "header: banner offset"), (0x6C, 2, "header: secure-area CRC16"), (0x80, 4, "header: NTR ROM size"),
    (0x15C, 2, "header: logo CRC16"), (0x15E, 2, "header: header CRC16"),
    (0x1C0, 0x20, "header: ARM9i/ARM7i rom off/load/size"), (0x1E0, 0x2C, "header: digest region/table offsets+sizes"),
    (0x208, 4, "header: banner size"), (0x210, 4, "header: total ROM size"), (0x220, 16, "header: modcrypt areas"),
    (0x300, 20, "HMAC-SHA1 0x300 ARM9 (with secure area)"), (0x314, 20, "HMAC-SHA1 0x314 ARM7"),
    (0x328, 20, "HMAC-SHA1 0x328 digest master"), (0x33C, 20, "HMAC-SHA1 0x33C banner"),
    (0x350, 20, "HMAC-SHA1 0x350 ARM9i"), (0x364, 20, "HMAC-SHA1 0x364 ARM7i"), (0x3A0, 20, "HMAC-SHA1 0x3A0 ARM9 minus 0x4000"),
    (0xF80, 0x80, "RSA-SHA1 signature 0xF80 (private key unknown)"),
]


def attribute(o, L):
    if o < 0x1000:
        for s, n, name in HDR_FIELDS:
            if s <= o < s + n:
                return name
        return "header: other 0x%X" % (o & ~0xF)
    regs = [(0x1000, 0x4000, "non-load area 0x1000..0x3FFF"), (0x4000, 0x4800, "ARM9 secure area (first 0x800)"),
            (0x4800, L["arm7"], "ARM9 code/data"), (L["arm7"], L["fnt"], "ARM7"), (L["fnt"], L["fat"], "FNT"),
            (L["fat"], L["banner"], "FAT"), (L["banner"], L["files"], "banner"), (L["files"], L["ntr_end"], "files"),
            (L["stab"], L["btab"], "digest sector table"), (L["btab"], L["ntr_size"], "digest block table"),
            (L["ntr_size"], L["arm9i"], "pad NTR->TWL"), (L["arm9i"], L["arm7i"], "ARM9i (modcrypt)"),
            (L["arm7i"], L["total"], "ARM7i (modcrypt)")]
    for a, b, n in regs:
        if a <= o < b:
            return n
    return "beyond rebuilt layout"


def diff(a, b, L):
    """Return (n_differing_bytes incl. length mismatch, [(start, end, name)])."""
    n = min(len(a), len(b))
    runs, o = [], 0
    while o < n:
        if a[o:o + 4096] == b[o:o + 4096]:
            o += 4096
            continue
        for k in range(o, min(o + 4096, n)):
            if a[k] != b[k]:
                name = attribute(k, L)
                if runs and runs[-1][1] == k and runs[-1][2] == name:
                    runs[-1][1] = k + 1
                else:
                    runs.append([k, k + 1, name])
        o += 4096
    if len(a) != len(b):
        runs.append([n, max(len(a), len(b)), "length mismatch (%#x vs %#x)" % (len(a), len(b))])
    return sum(e - s for s, e, _ in runs), runs


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("cmd", nargs="?", default="build", choices=["build", "capture"])
    ap.add_argument("orig_pos", nargs="?", help="capture: original .nds")
    ap.add_argument("--arm9", default=None)
    ap.add_argument("--arm7", default=None)
    ap.add_argument("--arm9i", default=None)
    ap.add_argument("--arm7i", default=None)
    ap.add_argument("--blob", default=None)
    ap.add_argument("--orig", default=None, help="comparison-only original dump")
    ap.add_argument("--region", choices=REGIONS, default="pal")
    ap.add_argument("--out", default=None)
    a = ap.parse_args()

    extract, twldir, _, builddir = region_paths(a.region)
    if a.cmd == "capture":
        return capture(a.orig_pos or a.orig, a.region)
    orig = Path(a.orig).read_bytes() if a.orig else None
    if orig is not None:
        check_region(orig, a.region, str(a.orig))

    paths = {
        "arm9": (a.arm9, builddir / "link-src/build/arm9.bin", extract / "arm9/arm9.bin"),
        "arm7": (a.arm7, builddir / "arm7/arm7.bin", extract / "arm7/arm7.bin"),
        "arm9i": (a.arm9i, builddir / "arm9i/arm9i.bin", twldir / "arm9i.bin"),
        "arm7i": (a.arm7i, builddir / "arm7i/arm7i.bin", twldir / "arm7i.bin"),
        "blob": (a.blob, builddir / "blob/secure_area.bin", None),
    }
    inputs = {}
    selected = {}
    for name, (explicit, source_path, fallback) in paths.items():
        path = Path(explicit) if explicit else source_path
        if not path.is_file() and explicit is None and fallback is not None:
            path = fallback
            print(f"WARNING: {name} uses extraction fallback {path}")
        if not path.is_file():
            sys.exit(f"{name} input does not exist: {path}")
        inputs[name] = path.read_bytes()
        selected[name] = path
    rom, L, hk = build(inputs["arm9"], inputs["arm7"], inputs["arm9i"],
                       inputs["arm7i"], inputs["blob"], a.region)
    out = Path(a.out) if a.out else builddir / "rom"; out.mkdir(parents=True, exist_ok=True)
    (out / "four_swords.nds").write_bytes(rom)
    (out / "four_swords.dsi").write_bytes(rom)      # same image: a DSiWare .nds and its .dsi name
    print("source inputs %s -> %s/four_swords.{nds,dsi} (%#x bytes) sha1 %s" %
          (", ".join(f"{name}={path}" for name, path in selected.items()),
           out, len(rom), hashlib.sha1(rom).hexdigest()))

    # independent oracle: tools/twl.py checks from the rebuilt bytes alone
    key = twl.modcrypt_key(rom)
    d9 = twl.modcrypt(rom[L["arm9i"]:L["arm9i"] + twl.u32(rom, 0x224)], key, rom[0x300:0x310])
    d7 = twl.modcrypt(rom[L["arm7i"]:L["arm7i"] + twl.u32(rom, 0x22C)], key, rom[0x314:0x324])
    res = twl.verify(bytes(rom), hk, d9, d7)
    bad = [k for k, v in res.items() if not v]
    print("twl.py verify: %d/%d checks OK%s" % (len(res) - len(bad), len(res), "" if not bad else "  FAILED: %s" % bad))
    rc = 2 if bad else 0
    tmpl = (ROOT / "rom_assets" / a.region / "header.bin").read_bytes()
    print("RSA-SHA1 0xF80: %s" %
          ("carried verbatim; header[0:0xE00] identical to signed original -> signature still valid" if rom[:0xE00] == tmpl[:0xE00] else
           "cleared; header[0:0xE00] CHANGED vs signed original (private key unknown, not regenerable)"))

    if orig is not None:
        n, runs = diff(rom, orig, L)
        print("\ncompare vs %s: %d differing bytes in %d range(s)" % (a.orig, n, len(runs)))
        for s, e, name in runs[:60]:
            print("  0x%07X..0x%07X  %6d B  %s" % (s, e, e - s, name))
        if len(runs) > 60:
            print("  ... %d more ranges" % (len(runs) - 60))
        by = {}
        for s, e, name in runs:
            by[name] = by.get(name, 0) + e - s
        for name, c in sorted(by.items(), key=lambda kv: -kv[1]):
            print("  total %8d B  %s" % (c, name))
        if n == 0:
            print("byte-identical to the original dump")
        else:
            rc = rc or 3
    return rc


if __name__ == "__main__":
    sys.exit(main())
