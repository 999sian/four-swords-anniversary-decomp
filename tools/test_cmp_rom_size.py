#!/usr/bin/env python3
"""The ROM comparator must reject equal-prefix images with different sizes."""
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CMP = ROOT / "tools/cmp_rom.py"


def compare(image, rom):
    return subprocess.run([sys.executable, str(CMP), str(image), str(rom)],
                          cwd=ROOT, capture_output=True, text=True)


def main():
    with tempfile.TemporaryDirectory(prefix="cmp-rom-size-") as temp:
        image, rom = Path(temp) / "image.bin", Path(temp) / "rom.bin"

        image.write_bytes(b"\x01")
        rom.write_bytes(b"\x01\x00")
        result = compare(image, rom)
        assert result.returncode == 1
        assert "size differs:" in result.stdout and "byte-identical" not in result.stdout

        rom.write_bytes(b"\x01")
        result = compare(image, rom)
        assert result.returncode == 0 and "byte-identical" in result.stdout

        rom.write_bytes(b"\x02")
        result = compare(image, rom)
        assert result.returncode == 1 and "first difference" in result.stdout

    print("PASS: size mismatch rejected; identical and differing images remain distinguished")


if __name__ == "__main__":
    main()
