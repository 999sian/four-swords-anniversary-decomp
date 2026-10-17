#!/usr/bin/env python3
"""Decrypt an NDS ARM9 secure area (KEY1 Blowfish), keyed from the ARM7 BIOS.

Mirrors ds-rom's implementation exactly (lib/src/crypto/blowfish.rs + Arm9::decrypt), so the
result matches what `dsd rom extract --arm7-bios <bios>` would produce.

The BIOS is not part of this repository; pass it with --bios. A correct decryption turns the
first 8 bytes into the literal `encryObj`.

usage:
  python3 tools/decrypt_secure.py --bios <biosnds7.bin> --rom <game.nds> [-o out.bin]
"""
import argparse
import hashlib
import struct
import sys
from pathlib import Path

M32 = 0xFFFFFFFF
SECURE_AREA_SIZE = 0x4000
SECURE_AREA_ID = bytes([0xFF, 0xDE, 0xFF, 0xE7, 0xFF, 0xDE, 0xFF, 0xE7])
ENCRY_OBJ = b'encryObj'
BIOS_KEY_OFFSET = 0x30
BIOS_KEY_SIZE = 0x1048
KNOWN_BIOS_SHA1 = {  # from zeldaret/ph INSTALL.md
    '6ee830c7f552c5bf194c20a2c13d5bb44bdb5c03',
    '24f67bdea115a2c847c8813a262502ee1607b7df',
}


class Blowfish:
    """ds-rom's Blowfish: 18 subkeys + 4x256 sbox taken verbatim from the BIOS key blob."""

    def __init__(self, key: bytes, seed: int, level: int):
        p = struct.unpack_from('<18I', key, 0)
        s = struct.unpack_from('<1024I', key, 18 * 4)
        self.p = list(p)
        self.s = [list(s[i * 256:(i + 1) * 256]) for i in range(4)]

        c0, c1, c2 = seed & M32, (seed >> 1) & M32, (seed << 1) & M32
        c0, c1, c2 = self._apply_code(c0, c1, c2)
        if level >= 2:
            c0, c1, c2 = self._apply_code(c0, c1, c2)
        if level >= 3:
            c1 = (c1 << 1) & M32
            c2 >>= 1
            c0, c1, c2 = self._apply_code(c0, c1, c2)

    def _f(self, x):
        s = self.s
        t = s[0][(x >> 24) & 0xFF]
        t = (t + s[1][(x >> 16) & 0xFF]) & M32
        t ^= s[2][(x >> 8) & 0xFF]
        return (t + s[3][x & 0xFF]) & M32

    def _encrypt_block(self, left, right):
        x, y = right, left
        for i in range(16):
            tmp = x ^ self.p[i]
            x = y ^ self._f(tmp)
            y = tmp
        return x ^ self.p[16], y ^ self.p[17]

    def _decrypt_block(self, left, right):
        x, y = right, left
        for i in range(17, 1, -1):
            tmp = x ^ self.p[i]
            x = self._f(tmp) ^ y
            y = tmp
        return x ^ self.p[1], y ^ self.p[0]

    def _apply_code(self, c0, c1, c2):
        c1, c2 = self._encrypt_block(c1, c2)
        c0, c1 = self._encrypt_block(c0, c1)
        for i in range(9):
            self.p[2 * i] ^= int.from_bytes(c0.to_bytes(4, 'little'), 'big')
            self.p[2 * i + 1] ^= int.from_bytes(c1.to_bytes(4, 'little'), 'big')
        s0 = s1 = 0
        for i in range(9):
            s0, s1 = self._encrypt_block(s0, s1)
            self.p[2 * i], self.p[2 * i + 1] = s1, s0
        for i in range(4):
            for j in range(0x80):
                s0, s1 = self._encrypt_block(s0, s1)
                self.s[i][2 * j], self.s[i][2 * j + 1] = s1, s0
        return c0, c1, c2

    def _encrypt_block_rev(self, left, right):
        """The data-direction encrypt: the block function driven by the REVERSED subkey schedule.

        `_decrypt_block` walks `p` from 17 down to 0; `_encrypt_block` walks it 0 up to 17. Standard
        Blowfish's D_K is E_K with the key schedule reversed, so the inverse of the data-decrypt loop
        is the same loop with the two ends of `p` exchanged. Hence: encrypt == decrypt's block
        function, run against `p[::-1]`.
        """
        p = self.p[::-1]
        x, y = right, left
        for i in range(17, 1, -1):
            tmp = x ^ p[i]
            x = self._f(tmp) ^ y
            y = tmp
        return x ^ p[1], y ^ p[0]

    def decrypt(self, data: bytearray, offset: int = 0, length: int = None):
        """Decrypt in place. `data` must be the real buffer (slices would copy!)."""
        end = len(data) if length is None else offset + length
        for o in range(offset, end - 7, 8):
            left, right = struct.unpack_from('<II', data, o)
            left, right = self._decrypt_block(left, right)
            struct.pack_into('<II', data, o, left, right)

    def encrypt(self, data: bytearray, offset: int = 0, length: int = None):
        """Encrypt in place - the inverse of `decrypt`, and the missing half of a rebuild.

        The ROM rebuild path needs this: the secure area can be opened but not closed again, so
        `extract/` is a one-way trip. Round trip is the acceptance test and it is exact:
        `encrypt(decrypt(x)) == x`.
        """
        end = len(data) if length is None else offset + length
        for o in range(offset, end - 7, 8):
            left, right = struct.unpack_from('<II', data, o)
            left, right = self._encrypt_block_rev(left, right)
            struct.pack_into('<II', data, o, left, right)


def decrypt_secure_area(bios: bytes, gamecode: int, enc: bytes, order: str) -> bytearray:
    key = bios[BIOS_KEY_OFFSET:BIOS_KEY_OFFSET + BIOS_KEY_SIZE]
    area = bytearray(enc[:SECURE_AREA_SIZE])
    if order == 'dsrom':      # ds-rom: level 2 on the first block, then level 3 on 0x800
        Blowfish(key, gamecode, 2).decrypt(area, 0, 8)
        Blowfish(key, gamecode, 3).decrypt(area, 0, 0x800)
    else:                     # GBATEK order: level 3 on 0x800, then level 2 on the first block
        Blowfish(key, gamecode, 3).decrypt(area, 0, 0x800)
        Blowfish(key, gamecode, 2).decrypt(area, 0, 8)
    return area


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--bios', required=True, type=Path)
    ap.add_argument('--rom', required=True, type=Path)
    ap.add_argument('-o', '--out', type=Path, help='write the whole decrypted 0x4000-byte secure area')
    args = ap.parse_args()

    bios = args.bios.read_bytes()
    sha = hashlib.sha1(bios).hexdigest()
    print(f'BIOS {args.bios.name}: {len(bios)} bytes, sha1 {sha} '
          f'({"known good" if sha in KNOWN_BIOS_SHA1 else "UNKNOWN — not a verified dump"})')
    if len(bios) < BIOS_KEY_OFFSET + BIOS_KEY_SIZE:
        sys.exit('BIOS too small to hold the Blowfish tables')

    rom = args.rom.read_bytes()
    gamecode = struct.unpack_from('<I', rom, 0x0C)[0]
    arm9_off, arm9_size = struct.unpack_from('<II', rom, 0x20)
    print(f'game code {rom[0xC:0x10].decode("ascii", "replace")} = {gamecode:#010x}, '
          f'ARM9 {arm9_off:#x}+{arm9_size:#x}')

    enc = rom[arm9_off:arm9_off + SECURE_AREA_SIZE]
    good = None
    for order in ('dsrom', 'gbatek'):
        area = decrypt_secure_area(bios, gamecode, enc, order)
        first = bytes(area[:8])
        zeros = area[8:0x800].count(0)
        ok = first == ENCRY_OBJ
        print(f'order {order:6}: first 8 bytes {first!r} -> {ENCRY_OBJ!r}: {"OK" if ok else "no"}; '
              f'zero bytes in 0x008-0x800 = {zeros}')
        if ok:
            good = area
    if good is None:
        sys.exit('neither order produced `encryObj`: BIOS key or game code is wrong')

    if args.out:
        good[0:8] = SECURE_AREA_ID  # ds-rom's convention for a decrypted secure area
        args.out.write_bytes(bytes(good))
        print(f'wrote {args.out} ({len(good):#x} bytes, first block replaced by the ds-rom secure-area id)')


if __name__ == '__main__':
    main()
