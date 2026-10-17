"""Regression: adding initialized data must preserve existing BSS-only owners."""
from pathlib import Path
from tempfile import TemporaryDirectory
import carve


def main():
    units = {
        "tail.c": {".bss": (0x400, 0x420)},
        "code.cpp": {".text": (0x100, 0x120), ".data": (0x220, 0x240)},
        "table.c": {".data": (0x200, 0x220)},
        "last_table.s": {".data": (0x240, 0x260)},
        "pad.s": {".bss": (0x300, 0x400)},
    }
    original = carve.DEL
    try:
        (carve.ROOT / 'build').mkdir(exist_ok=True)
        with TemporaryDirectory(dir=carve.ROOT / 'build') as directory:
            carve.DEL = Path(directory) / "delinks.txt"
            carve.write_delinks([], units)
            _, actual = carve.parse_delinks()
            assert actual == units
            assert list(actual) == ["table.c", "code.cpp", "last_table.s", "pad.s", "tail.c"]
    finally:
        carve.DEL = original
    print("carve data/BSS ordering regression: PASS")


if __name__ == "__main__":
    main()
