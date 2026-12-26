#!/usr/bin/env python3
"""Secure-area code/data separation and KEY1 reconstruction; no private BIOS needed."""
import hashlib
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import gen_blob_unit as generator
from decrypt_secure import BIOS_KEY_OFFSET, BIOS_KEY_SIZE, decrypt_secure_area


# Independent expected Thumb SVC/BX encodings, only a test oracle, never build input.
STUBS = bytes.fromhex(
    "00df7047 03df7047 04df7047 05df7047 06df7047 09df7047 0bdf7047 0cdf7047 "
    "0ddf7047 0edf7047 0fdf7047 10df7047 11df7047 12df7047 13df7047 14df7047 15df7047"
)
SYNTHETIC_BIOS = bytes(range(256)) * ((BIOS_KEY_OFFSET + BIOS_KEY_SIZE + 255) // 256)


def reference_plaintext(layout, region):
    plain = bytearray(range(256)) * 8
    plain[:8] = b"encryObj"
    for i, row in enumerate(layout):
        offset = row[region]
        plain[offset:offset + 4] = STUBS[i * 4:i * 4 + 4]
    return bytes(plain)


class SecureSource(unittest.TestCase):
    def setUp(self):
        self.layout = generator.load_layout()

    def test_padding_owns_no_marker_or_code_bytes(self):
        for region in generator.REGIONS:
            with self.subTest(region=region):
                plain = reference_plaintext(self.layout, region)
                padding = generator.capture_padding(plain, self.layout, region)
                poisoned = bytearray(plain)
                poisoned[:8] = b"badmagic"
                code = set()
                for row in self.layout:
                    lo = row[region]
                    poisoned[lo:lo + 4] = b"BAD!"
                    code.update(range(lo, lo + 4))
                data = [offset for lo, hi in generator.data_spans(self.layout, region)
                        for offset in range(lo, hi)]
                self.assertEqual(len(data), 1972)
                self.assertEqual(len(set(data)), 1972)
                self.assertFalse(set(data) & (code | set(range(8))))
                self.assertEqual(set(data) | code | set(range(8)), set(range(2048)))
                self.assertEqual(generator.capture_padding(poisoned, self.layout, region), padding)
                self.assertEqual(generator.rebuild_plaintext(STUBS, padding, self.layout, region), plain)
                changed = bytes([STUBS[0] ^ 1]) + STUBS[1:]
                rebuilt = generator.rebuild_plaintext(changed, padding, self.layout, region)
                self.assertNotEqual(rebuilt, plain)
                self.assertEqual(generator.capture_padding(rebuilt, self.layout, region), padding)

    def test_invalid_lengths_are_rejected(self):
        for region in generator.REGIONS:
            for size in (0, 2047, 2049):
                with self.assertRaisesRegex(ValueError, "plaintext bytes"):
                    generator.capture_padding(bytes(size), self.layout, region)
            for code, data in ((STUBS[:-1], bytes(1972)), (STUBS, bytes(1971)),
                               (STUBS, bytes(1973))):
                with self.assertRaisesRegex(ValueError, "length"):
                    generator.rebuild_plaintext(code, data, self.layout, region)

    def test_layout_rejects_unknown_services_bad_bounds_and_overlaps(self):
        original = generator.LAYOUT.read_text()
        rows = original.splitlines()
        invalid = [original.replace("\t0x00\t", "\t0x01\t", 1),
                   original.replace("0x0200444a", "0x0200444b", 1),
                   original.replace("0x0200444a", "0x02004000", 1),
                   original.replace("0x0200444a", "0x02004800", 1),
                   original.replace("0x0200444a", "0x020046b8", 1),
                   original.replace("symbol\tservice", "symbol\tunknown", 1),
                   "\n".join(rows[:-1]) + "\n", original + rows[1] + "\n",
                   original.replace(rows[1], rows[1].rsplit("\t", 1)[0], 1),
                   original.replace(rows[1], rows[1] + "\textra", 1)]
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "layout.tsv"
            for text in invalid:
                path.write_text(text)
                with self.subTest(text=text), self.assertRaises(ValueError):
                    generator.load_layout(path)

    def test_key1_rebuild_order_all_regions(self):
        for region, gamecode in generator.rom_assets.REGION_CODES.items():
            with self.subTest(region=region):
                plain = reference_plaintext(self.layout, region)
                seed = int.from_bytes(gamecode, "little")
                encrypted = generator.encrypt_prefix(SYNTHETIC_BIOS, seed, plain)
                self.assertNotEqual(encrypted, plain)
                self.assertEqual(bytes(decrypt_secure_area(SYNTHETIC_BIOS, seed, encrypted, "dsrom")), plain)
        for bios, plain in ((b"", plain), (SYNTHETIC_BIOS, plain[:-1]),
                            (SYNTHETIC_BIOS, bytes(2048))):
            with self.assertRaises(ValueError):
                generator.encrypt_prefix(bios, seed, plain)

    def test_generation_rejects_static_code_mismatch_and_preserves_output(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            bios = root / "synthetic.bin"
            bios.write_bytes(SYNTHETIC_BIOS)
            plains, manifests = {}, {}
            for region, relative in generator.REGIONS.items():
                plain = reference_plaintext(self.layout, region)
                gamecode = generator.rom_assets.REGION_CODES[region]
                encrypted = generator.encrypt_prefix(SYNTHETIC_BIOS, int.from_bytes(gamecode, "little"), plain)
                path = root / relative
                path.parent.mkdir(parents=True)
                path.write_bytes(encrypted)
                plains[region] = generator.sha256(plain)
                manifests[region] = {"blocks": {"header": {"data": bytes(12) + gamecode}},
                                     "blob": {"sha256": generator.sha256(encrypted)}}
            with patch.object(generator, "ROOT", root), \
                    patch.object(generator, "KNOWN_BIOS_SHA1", {hashlib.sha1(SYNTHETIC_BIOS).hexdigest()}), \
                    patch.object(generator, "PLAINTEXT_SHA256", plains), \
                    patch.object(generator.rom_assets, "load_manifest", side_effect=lambda r, _: manifests[r]), \
                    patch.object(generator, "assemble_stubs", return_value=STUBS) as assemble:
                work = root / "build/source"
                work.mkdir(parents=True)
                generator.generate(bios, work)
                self.assertEqual((work / "pal-padding.bin").stat().st_size, 1972)
                proof = (work / "proof.json").read_bytes()
                assemble.return_value = bytes([STUBS[0] ^ 1]) + STUBS[1:]
                with self.assertRaisesRegex(ValueError, "static assembled stubs"):
                    generator.generate(bios, work)
                self.assertEqual((work / "proof.json").read_bytes(), proof)
                with self.assertRaisesRegex(ValueError, "work-dir"):
                    generator.generate(bios, root / "outside-build")
            with self.assertRaisesRegex(ValueError, "known private dumps"):
                generator.generate(bios, root / "build/source")
            with self.assertRaisesRegex(ValueError, "cannot read local private"):
                generator.generate(root / "missing", root / "build/source")


if __name__ == "__main__":
    unittest.main()
