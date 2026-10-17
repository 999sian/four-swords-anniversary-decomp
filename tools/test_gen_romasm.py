#!/usr/bin/env python3
"""Check metadata-driven regional assembly generation without game ROM bytes."""
import csv
import json
import tempfile
from pathlib import Path

from gen_romasm import BASE, FIELDS, REGIONS, ROOT, generate


def main():
    scratch = ROOT / "build/scratch"
    scratch.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="romasm-test-", dir=scratch) as temp:
        root = Path(temp)
        recipe = root / "recipes.tsv"
        rows = [dict(zip(FIELDS, ["unit", "entry", hex(BASE), "8", hex(BASE + 2), "4",
                                  "0", "0", "thumb", "ads", json.dumps([
                                      {"name": ".L_pool", "pal": 4, "usa": 2, "mode": "data"}
                                  ])]))]

        def save():
            with recipe.open("w", newline="") as file:
                writer = csv.DictWriter(file, fieldnames=FIELDS, delimiter="\t")
                writer.writeheader()
                writer.writerows(rows)

        for i, region in enumerate(REGIONS):
            image = root / ("extract" if region == "pal" else f"extract_{region}") / "arm9/arm9.bin"
            image.parent.mkdir(parents=True)
            image.write_bytes(bytes(range(i * 16, i * 16 + 16)))
        save()
        assert generate(recipe, REGIONS, root) == 2
        pal = root / "build/romasm/pal/romasm/unit/entry.inc"
        usa = root / "build/romasm/usa/romasm/unit/entry.inc"
        assert "DCI 0x0100" in pal.read_text() and "DCD 0x07060504" in pal.read_text()
        assert "EXPORT |.L_pool|" in pal.read_text()
        assert "DCI 0x1312" in usa.read_text() and "DCW 0x1514" in usa.read_text()
        assert not (root / "build/romasm/jpn/romasm/unit/entry.inc").exists()
        assert (root / "build/romasm/pal/.stamp").exists()
        assert "romasm/unit/entry.inc\t" in (root / "build/romasm/pal/manifest.tsv").read_text()

        rows[0]["format"] = "mwcc"
        save()
        generate(recipe, ("pal",), root)
        assert "_L_pool:" in pal.read_text() and "EXPORT" not in pal.read_text()

        good = pal.read_text()
        for field, bad in [("pal_size", "18"), ("pal_address", hex(BASE - 2)),
                           ("unit", "../escape"), ("labels", '[{"name":"x","pal":9}]')]:
            previous = rows[0][field]
            rows[0][field] = bad
            save()
            try:
                generate(recipe, ("pal",), root)
            except (ValueError, KeyError):
                pass
            else:
                raise AssertionError(f"accepted invalid {field}")
            assert pal.read_text() == good
            rows[0][field] = previous
        rows.clear()
        save()
        assert generate(recipe, REGIONS, root) == 0 and not pal.exists() and not usa.exists()
    print("PASS: exact regional slices, labels, bounds, absent regions and stale includes")


if __name__ == "__main__":
    main()
