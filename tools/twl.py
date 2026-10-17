#!/usr/bin/env python3
"""Parse and verify the DSi (TWL) header extension of a .nds, modcrypt-decrypt ARM9i/ARM7i.

usage: twl.py ROM [--out DIR] [--arm9 arm9.bin] [--syms dsd/arm9/symbols.txt]

Public sources only: GBATEK "DSi Cartridge Header" / "DSi Advanced Encryption Standard (AES)"
(key scrambler, modcrypt key/IV rules, HMAC-SHA1 + digest layout). The HMAC-SHA1 key is the 64
bytes stored inside the cart itself (GBATEK: "also stored in most DSi cartridges"); it is located
by its published prefix (21 06 C0 DE BA) and confirmed against a header HMAC. No BIOS/console
keys are used or needed for modcrypt on a cartridge title.
"""
import argparse, collections, hashlib, hmac, math, os, re, struct, sys
from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes

M128 = (1 << 128) - 1
KEY_SCRAMBLER_C = 0xFFFEFB4E295902582A680F5F1A4F3E79  # GBATEK DSi AES: Key=((X^Y)+C) ROL 42
HMAC_KEY_PREFIX = bytes.fromhex("2106c0deba")


def u32(b, o): return struct.unpack_from("<I", b, o)[0]
def u16(b, o): return struct.unpack_from("<H", b, o)[0]


def crc16(b):  # CRC-16/MODBUS, as used by NDS headers
    c = 0xFFFF
    for x in b:
        c ^= x
        for _ in range(8):
            c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
    return c


def entropy(b):
    n = len(b)
    return -sum(v / n * math.log2(v / n) for v in collections.Counter(b).values()) if n else 0.0


# (offset, size, name, decoder). decoder: 'x' hex, 'u' little-endian int, 's' ascii, 'z' hex (all-zero expected)
FIELDS = [
    (0x00, 12, "game title", "s"), (0x0C, 4, "game code", "s"), (0x10, 2, "maker code", "s"),
    (0x12, 1, "unit code (00 NDS, 02 NDS+DSi, 03 DSi)", "u"),
    (0x1C, 1, "DSi flags: b0 TWL region, b1 modcrypted, b2 debug key, b3 no-debug", "x"),
    (0x1D, 1, "DSi permit jump", "x"),
    (0x20, 4, "ARM9 ROM offset", "u"), (0x24, 4, "ARM9 entry", "u"), (0x28, 4, "ARM9 load", "u"), (0x2C, 4, "ARM9 size", "u"),
    (0x30, 4, "ARM7 ROM offset", "u"), (0x34, 4, "ARM7 entry", "u"), (0x38, 4, "ARM7 load", "u"), (0x3C, 4, "ARM7 size", "u"),
    (0x68, 4, "banner offset", "u"), (0x6C, 2, "secure-area CRC16 (ROM[4000..7FFF])", "u"),
    (0x80, 4, "NTR ROM size (excl. DSi area)", "u"),
    (0x88, 4, "ARM9 parameters table offset", "u"), (0x8C, 4, "ARM7 parameters table offset", "u"),
    (0x90, 2, "NTR region end /0x80000", "u"), (0x92, 2, "TWL region start /0x80000", "u"),
    (0x15C, 2, "logo CRC16", "u"), (0x15E, 2, "header CRC16 [0..15D]", "u"),
    (0x180, 4, "MBK1 (global)", "x"), (0x184, 4, "MBK2 (global)", "x"), (0x188, 4, "MBK3 (global)", "x"),
    (0x18C, 4, "MBK4 (global)", "x"), (0x190, 4, "MBK5 (global)", "x"),
    (0x194, 4, "MBK6 ARM9", "x"), (0x198, 4, "MBK7 ARM9", "x"), (0x19C, 4, "MBK8 ARM9", "x"),
    (0x1A0, 4, "MBK6 ARM7", "x"), (0x1A4, 4, "MBK7 ARM7", "x"), (0x1A8, 4, "MBK8 ARM7", "x"),
    (0x1AC, 3, "MBK9 (WRAM slot write protect)", "x"), (0x1AF, 1, "WRAMCNT", "x"),
    (0x1B0, 4, "region flags (b0 JPN b1 USA b2 EUR b3 AUS b4 CHN b5 KOR)", "x"),
    (0x1B4, 4, "access control", "x"), (0x1B8, 4, "ARM7 SCFG_EXT7", "x"),
    (0x1BF, 1, "flags (b0 DSi touchscreen mode, b1 EULA, b2 custom icon, b7 developer)", "x"),
    (0x1C0, 4, "ARM9i ROM offset", "u"), (0x1C8, 4, "ARM9i load address", "u"), (0x1CC, 4, "ARM9i size", "u"),
    (0x1D0, 4, "ARM7i ROM offset", "u"), (0x1D4, 4, "SD/MMC device list (ARM7 RAM)", "u"),
    (0x1D8, 4, "ARM7i load address", "u"), (0x1DC, 4, "ARM7i size", "u"),
    (0x1E0, 4, "digest NTR region offset", "u"), (0x1E4, 4, "digest NTR region length", "u"),
    (0x1E8, 4, "digest TWL region offset", "u"), (0x1EC, 4, "digest TWL region length", "u"),
    (0x1F0, 4, "digest sector-hashtable offset", "u"), (0x1F4, 4, "digest sector-hashtable length", "u"),
    (0x1F8, 4, "digest block-hashtable offset", "u"), (0x1FC, 4, "digest block-hashtable length", "u"),
    (0x200, 4, "digest sector size", "u"), (0x204, 4, "digest block sector count", "u"),
    (0x208, 4, "banner size", "u"),
    (0x20C, 1, "shared2/0000 size", "u"), (0x20D, 1, "shared2/0001 size", "u"), (0x20E, 1, "EULA version", "u"),
    (0x20F, 1, "use ratings", "u"), (0x210, 4, "total ROM size incl. DSi area", "u"),
    (0x214, 1, "shared2/0002 size", "u"), (0x215, 1, "shared2/0003 size", "u"),
    (0x216, 1, "shared2/0004 size", "u"), (0x217, 1, "shared2/0005 size", "u"),
    (0x218, 4, "ARM9i parameters table offset", "u"), (0x21C, 4, "ARM7i parameters table offset", "u"),
    (0x220, 4, "modcrypt area 1 offset", "u"), (0x224, 4, "modcrypt area 1 size", "u"),
    (0x228, 4, "modcrypt area 2 offset", "u"), (0x22C, 4, "modcrypt area 2 size", "u"),
    (0x230, 8, "title id (LE)", "id"), (0x238, 4, "public.sav size", "u"), (0x23C, 4, "private.sav size", "u"),
    (0x2F0, 16, "parental age ratings", "x"),
    (0x300, 20, "HMAC ARM9 (with secure area)", "x"), (0x314, 20, "HMAC ARM7", "x"),
    (0x328, 20, "HMAC digest master (block hashtable)", "x"), (0x33C, 20, "HMAC banner", "x"),
    (0x350, 20, "HMAC ARM9i (decrypted)", "x"), (0x364, 20, "HMAC ARM7i (decrypted)", "x"),
    (0x378, 20, "reserved (NDS-whitelist HMAC)", "z"), (0x38C, 20, "reserved (NDS-whitelist HMAC)", "z"),
    (0x3A0, 20, "HMAC ARM9 (without 16K secure area)", "x"),
    (0xF80, 128, "RSA-SHA1 signature over [0..DFF]", "x"),
]


def show_header(r):
    print("== header fields (offset size name = value)")
    for off, n, name, k in FIELDS:
        b = r[off:off + n]
        if k == "u": v = "0x%X" % int.from_bytes(b, "little")
        elif k == "s": v = repr(b.decode("ascii", "replace"))
        elif k == "id": v = "%016X (type %02X, %s)" % (int.from_bytes(b, "little"), b[4], "cart" if b[4] == 0 else "DSiWare" if b[4] == 4 else "?")
        elif k == "z": v = "zero" if not any(b) else "NON-ZERO " + b.hex()
        else: v = b.hex() if n <= 20 else b[:8].hex() + "..." + b[-4:].hex()
        print("0x%03X %3d  %-70s %s" % (off, n, name, v))
    acc = u32(r, 0x1B4)
    names = "common-key,slotB,slotC,SD,NAND,card-power,shared2,jpeg-launcher,NTR-card,SSL-cert,jpeg-user,photo-r,photo-w,SD-r,SD-w,save-r,save-w".split(",")
    print("access control bits:", [n for i, n in enumerate(names) if acc >> i & 1])
    print("modcrypt: header[1C].b1 =", r[0x1C] >> 1 & 1, "debug key select =", (r[0x1C] >> 2 | r[0x1BF] >> 7) & 1)


def find_hmac_key(r):
    i = -1
    while (i := r.find(HMAC_KEY_PREFIX, i + 1)) >= 0:
        k = r[i:i + 64]
        if hmac.new(k, r[u32(r, 0x68):u32(r, 0x68) + u32(r, 0x208)], hashlib.sha1).digest() == r[0x33C:0x350]:
            return i, k
    return None, None


def modcrypt_key(r):
    """key = ((KeyX ^ KeyY) + C) ROL 42; X="Nintendo"+gamecode+reversed gamecode, Y=HMAC_ARM9i[0:16]; all LE ints."""
    gc = r[0x0C:0x10]
    x = int.from_bytes(b"Nintendo" + gc + gc[::-1], "little")
    y = int.from_bytes(r[0x350:0x360], "little")
    v = ((x ^ y) + KEY_SCRAMBLER_C) & M128
    return (((v << 42) | (v >> 86)) & M128).to_bytes(16, "big")


def modcrypt(data, key, iv):
    """AES-128-CTR as the DSi hardware does it: IV, key and each 16-byte data block are byte-reversed,
    counter increments big-endian in that reversed domain (== little-endian in the wire domain)."""
    n = len(data) // 16 * 16
    rev = b"".join(data[i:i + 16][::-1] for i in range(0, n, 16))
    out = Cipher(algorithms.AES(key), modes.CTR(iv[::-1])).encryptor().update(rev)
    return b"".join(out[i:i + 16][::-1] for i in range(0, n, 16)) + data[n:]


def autoload_entries(img):
    """TWL SDK LTD autoload list = last 16*n bytes: {load addr, size, sinit addr, bss size}; payload = img[4:4+sum(size)]."""
    for n in (1, 2, 3, 4):
        ents = [struct.unpack_from("<4I", img, len(img) - 16 * n + 16 * i) for i in range(n)]
        if 4 + sum(e[1] for e in ents) == len(img) - 16 * n:
            return ents
    return None


def ok(b): return "OK  " if b else "FAIL"


def verify(r, hk, dec9, dec7):
    """Return {name: bool}. TWL-region digests are checked against the *decrypted* ARM9i/ARM7i."""
    H = lambda b: hmac.new(hk, b, hashlib.sha1).digest()
    res = {}
    res["logo CRC16 (0xC0..0x15B)"] = crc16(r[0xC0:0x15C]) == u16(r, 0x15C)
    res["header CRC16 (0..0x15D)"] = crc16(r[:0x15E]) == u16(r, 0x15E)
    res["secure-area CRC16 (ROM[0x4000..0x7FFF], as stored)"] = crc16(r[0x4000:0x8000]) == u16(r, 0x6C)
    a9o, a9s, a7o, a7s = u32(r, 0x20), u32(r, 0x2C), u32(r, 0x30), u32(r, 0x3C)
    res["HMAC 0x300 ARM9 (with secure area)"] = H(r[a9o:a9o + a9s]) == r[0x300:0x314]
    res["HMAC 0x314 ARM7"] = H(r[a7o:a7o + a7s]) == r[0x314:0x328]
    res["HMAC 0x3A0 ARM9 minus first 0x4000"] = H(r[a9o + 0x4000:a9o + a9s]) == r[0x3A0:0x3B4]
    res["HMAC 0x33C banner"] = H(r[u32(r, 0x68):u32(r, 0x68) + u32(r, 0x208)]) == r[0x33C:0x350]
    res["HMAC 0x350 ARM9i (decrypted)"] = H(dec9[:u32(r, 0x1CC)]) == r[0x350:0x364]
    res["HMAC 0x364 ARM7i (decrypted)"] = H(dec7[:u32(r, 0x1DC)]) == r[0x364:0x378]
    # digest tree: sector hashes over NTR then TWL region, block hashes over the sector table, master over the block table
    p = bytearray(r)
    p[u32(r, 0x1C0):u32(r, 0x1C0) + len(dec9)] = dec9
    p[u32(r, 0x1D0):u32(r, 0x1D0) + len(dec7)] = dec7
    sec, bsec = u32(r, 0x200), u32(r, 0x204)
    stab = bytes(p[u32(r, 0x1F0):u32(r, 0x1F0) + u32(r, 0x1F4)])
    offs = [o for base, ln in ((u32(r, 0x1E0), u32(r, 0x1E4)), (u32(r, 0x1E8), u32(r, 0x1EC))) for o in range(base, base + ln, sec)]
    bad = [i for i, o in enumerate(offs) if H(bytes(p[o:o + sec])) != stab[i * 20:i * 20 + 20]]
    res["digest sectors NTR+TWL (%d sectors of 0x%X)" % (len(offs), sec)] = not bad and not any(stab[len(offs) * 20:])
    btab = bytes(p[u32(r, 0x1F8):u32(r, 0x1F8) + u32(r, 0x1FC)])
    bl = bsec * 20
    res["digest blocks (%d blocks of %d sectors)" % (len(btab) // 20, bsec)] = all(
        H(stab[i * bl:(i + 1) * bl]) == btab[i * 20:i * 20 + 20] for i in range(len(btab) // 20))
    res["digest master 0x328 over block table"] = H(btab) == r[0x328:0x33C]
    return res


def call_targets(d, base):
    """(kind, pc, target) for BL/BLX(imm)/B in ARM words and BL/BLX pairs in Thumb halfwords."""
    for o in range(0, len(d) - 3, 4):
        w = u32(d, o)
        if w >> 28 == 0xF and (w >> 25) & 7 == 5: k, hb = "blx", (w >> 24 & 1) * 2
        elif w >> 28 != 0xF and (w >> 24) & 0xF in (0xA, 0xB): k, hb = "bl" if (w >> 24) & 1 else "b", 0
        else: continue
        off = (w & 0xFFFFFF) - ((w & 0x800000) << 1)
        yield "arm-" + k, base + o, base + o + 8 + off * 4 + hb
    for o in range(0, len(d) - 3, 2):
        h1, h2 = struct.unpack_from("<HH", d, o)
        if h1 >> 11 == 0x1E and h2 >> 11 in (0x1F, 0x1D):
            off = ((h1 & 0x7FF) << 12) | ((h2 & 0x7FF) << 1)
            off -= (off & 0x400000) << 1
            t = base + o + 4 + off
            yield ("thumb-bl", base + o, t) if h2 >> 11 == 0x1F else ("thumb-blx", base + o, t & ~3)


def analyse(r, dec9, dec7, arm9_path, syms_path, out):
    print("\n== ARM9i / ARM7i structure")
    for name, img, load in (("ARM9i", dec9, u32(r, 0x1C8)), ("ARM7i", dec7, u32(r, 0x1D8))):
        ents = autoload_entries(img[:u32(r, 0x1CC if name == "ARM9i" else 0x1DC)])
        print(name, "size 0x%X load 0x%08X, entropy %.2f bits/byte (plaintext)" % (len(img), load, entropy(img)))
        for e in ents or []:
            print("  autoload block: addr 0x%08X size 0x%X sinit 0x%08X bss 0x%X -> bss end 0x%08X" % (e[0], e[1], e[2], e[3], e[0] + e[1] + e[3]))
    ents9 = autoload_entries(dec9[:u32(r, 0x1CC)])
    if not (ents9 and os.path.exists(arm9_path)):
        return
    base = ents9[0][0] - 4          # image byte 0 sits 4 bytes below the first autoload payload byte
    a9 = open(arm9_path, "rb").read()
    print("ARM9i link address of image byte 0 = 0x%08X (payload byte 4 -> 0x%08X)" % (base, ents9[0][0]))
    names = {}
    if os.path.exists(syms_path):
        for l in open(syms_path):
            m = re.match(r"(\S+) kind:function.*addr:0x([0-9a-f]+)", l)
            if m: names[int(m.group(2), 16)] = m.group(1)
    if names:
        d = dec9[:u32(r, 0x1CC)]
        print("base test: ARM9i external branches landing on an ARM9 function start (dsd symbols), per assumed base")
        for b in (base, base + 4, base - 4, base + 2, base - 0x100, u32(r, 0x1C8)):
            hit = sum(1 for _, pc, t in call_targets(d, b) if 0x02004000 <= t < 0x02127600 and (t in names or (t & ~1) in names))
            print("  base 0x%08X: %d%s" % (b, hit, "   <== chosen" if b == base else ""))
    lo, hi = ents9[0][0], ents9[0][0] + ents9[0][1]
    print("\n== ARM9 (code+data) references into ARM9i payload 0x%08X..0x%08X" % (lo, hi))
    try:
        import capstone as cs
        arm, thm = cs.Cs(cs.CS_ARCH_ARM, cs.CS_MODE_ARM), cs.Cs(cs.CS_ARCH_ARM, cs.CS_MODE_THUMB)
    except ImportError:
        arm = thm = None
    by = collections.defaultdict(list)
    for k, pc, t in call_targets(a9, 0x02004000):
        if lo <= t < hi and pc < 0x020C8DE0 and k in ("arm-bl", "thumb-bl", "arm-blx", "thumb-blx"):  # code half only
            by[t].append((k, pc))
    rows = []
    for t in sorted(by):
        kinds = sorted({k for k, _ in by[t]})
        insn = ""
        if arm:
            mode = thm if kinds[0] in ("thumb-bl", "arm-blx") else arm  # BL from thumb stays thumb, BLX from ARM enters thumb
            insn = "; ".join("%s %s" % (i.mnemonic, i.op_str) for i in mode.disasm(dec9[t - base:t - base + 12], t, 3))
        rows.append((t, ",".join(kinds), " ".join("%08X" % pc for _, pc in by[t][:4]), len(by[t]), insn))
    for row in rows: print("  0x%08X %-16s x%-2d callers %s | %s" % (row[0], row[1], row[3], row[2], row[4]))
    print("  %d distinct call targets from ARM9 code, %d call sites" % (len(rows), sum(x[3] for x in rows)))
    if out:
        with open(os.path.join(out, "arm9_to_arm9i_calls.tsv"), "w") as f:
            f.write("target\tkinds\tncallers\tfirst_callers\tfirst_insns\n")
            for t, k, c, n, i in rows: f.write("0x%08X\t%s\t%d\t%s\t%s\n" % (t, k, n, c, i))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("rom"); ap.add_argument("--out")
    ap.add_argument("--arm9", default="extract/arm9/arm9.bin"); ap.add_argument("--syms", default="dsd/arm9/symbols.txt")
    a = ap.parse_args()
    r = open(a.rom, "rb").read()
    print("ROM %s  %d bytes (0x%X)  sha1 %s" % (a.rom, len(r), len(r), hashlib.sha1(r).hexdigest()))
    show_header(r)
    if not (r[0x12] & 2 and u32(r, 0x1CC)):
        sys.exit("no TWL region")
    ko, hk = find_hmac_key(r)
    print("\n== HMAC-SHA1 key: %s" % ("found in ROM at 0x%X (ARM9 file offset 0x%X): %s..." % (ko, ko - u32(r, 0x20), hk[:8].hex()) if hk else "NOT FOUND"))
    if not hk: sys.exit(1)
    key = modcrypt_key(r)
    print("== modcrypt: retail=%s, area1 0x%X+0x%X iv=HMAC[0x300], area2 0x%X+0x%X iv=HMAC[0x314]" % (
        not (r[0x1C] >> 2 & 1 or r[0x1BF] >> 7), u32(r, 0x220), u32(r, 0x224), u32(r, 0x228), u32(r, 0x22C)))
    print("   derived AES key (BE bytes as fed to AES) =", key.hex())
    c1, c2 = (u32(r, 0x220), u32(r, 0x224)), (u32(r, 0x228), u32(r, 0x22C))
    dec9 = modcrypt(r[c1[0]:c1[0] + c1[1]], key, r[0x300:0x310])
    dec7 = modcrypt(r[c2[0]:c2[0] + c2[1]], key, r[0x314:0x324])
    print("   entropy: ARM9i stored %.3f -> decrypted %.3f ; ARM7i stored %.3f -> decrypted %.3f" % (
        entropy(r[c1[0]:c1[0] + c1[1]]), entropy(dec9), entropy(r[c2[0]:c2[0] + c2[1]]), entropy(dec7)))
    print("\n== verification")
    res = verify(r, hk, dec9, dec7)
    for k, v in res.items(): print(" ", ok(v), k)
    print("  ----  RSA-SHA1 signature @0xF80: not verifiable here (public key lives in DSi ARM9 BIOS, not available)")
    print("  ----  ARM9 secure area: first 0x800 bytes entropy %.3f (%d bytes), next 0x800 %.3f; header offset 0x78 secure-disable = %s" % (
        entropy(r[0x4000:0x4800]), 0x800, entropy(r[0x4800:0x5000]), r[0x78:0x80].hex()))
    if a.out:
        os.makedirs(a.out, exist_ok=True)
        open(os.path.join(a.out, "twl_header.bin"), "wb").write(r[:0x1000])
        open(os.path.join(a.out, "arm9i.bin"), "wb").write(dec9[:u32(r, 0x1CC)])
        open(os.path.join(a.out, "arm7i.bin"), "wb").write(dec7[:u32(r, 0x1DC)])
        for name, img in (("arm9i", dec9[:u32(r, 0x1CC)]), ("arm7i", dec7[:u32(r, 0x1DC)])):
            p = 4
            for i, e in enumerate(autoload_entries(img) or []):
                open(os.path.join(a.out, "%s_autoload%d_%08X.bin" % (name, i, e[0])), "wb").write(img[p:p + e[1]]); p += e[1]
    analyse(r, dec9, dec7, a.arm9, a.syms, a.out)
    sys.exit(0 if all(res.values()) else 2)


if __name__ == "__main__":
    main()
