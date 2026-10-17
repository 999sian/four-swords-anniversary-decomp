#!/usr/bin/env python3
"""Report ARM9 translation-unit source classes, ROM extents, and optional link checks.

Default mode is static and does not build. `--check-links` runs an isolated
`make link-src SWAP=<unit>` for every source-backed unit in each regional model.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from threading import Event
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
REGIONS = ("pal", "usa", "jpn")
MODELS = {"pal": "arm9", "usa": "arm9_usa", "jpn": "arm9_jpn"}
FILE_RE = re.compile(r"^([^\s#][^:]*):\s*$")
SECTION_RE = re.compile(r"^\s+(\.\w+)\s+start:(0x[0-9a-fA-F]+)\s+end:(0x[0-9a-fA-F]+)")


def load_ads_registry():
    generated = set()
    for line in (ROOT / "tools/generated_units.txt").read_text().splitlines():
        fields = line.split()
        if len(fields) == 2 and fields[0] == "ads":
            generated.add(fields[1])
    return generated


def load_model(region):
    path = ROOT / "dsd" / MODELS[region] / "delinks.txt"
    if not path.is_file():
        raise FileNotFoundError(f"missing {path}; generate regional models with tools/region_port.py")

    units = {}
    current = None
    for line in path.read_text().splitlines():
        header = FILE_RE.match(line)
        if header:
            current = header.group(1)
            if current in units:
                raise ValueError(f"{path}: duplicate unit {current}")
            units[current] = {"text": 0, "data": 0, "bss": 0}
            continue

        section = SECTION_RE.match(line)
        if section and current:
            name, start, end = section.groups()
            lo, hi = int(start, 16), int(end, 16)
            if hi < lo:
                raise ValueError(f"{path}: reversed {name} range in {current}")
            if name in (".text", ".data", ".bss"):
                units[current][name[1:]] += hi - lo

    if not units:
        raise ValueError(f"{path}: no translation units found")
    return units


def classify(unit, generated):
    path = ROOT / unit
    if not path.is_file():
        return "no source"
    if path.suffix == ".c":
        return "C compiled"
    if path.suffix == ".cpp":
        return "C++ compiled"
    if path.suffix == ".s":
        if unit in generated or unit == "src/data/bss_pad.s" or unit.startswith("src/carve_data/auto_data_"):
            return "generated ADS"
        return "ASM transcription"
    return "other source"


def check_region(region, units, kinds, cancel):
    results = {}
    total = sum(kinds[unit] != "no source" for unit in units)
    completed = 0

    for unit in sorted(units):
        if cancel.is_set():
            raise KeyboardInterrupt
        if kinds[unit] == "no source":
            results[unit] = "NO SOURCE"
            continue

        command = ["make", "-s", "link-src", f"REGION={region}", f"SWAP={unit}"]
        try:
            run = subprocess.run(command, cwd=ROOT, capture_output=True, text=True)
        except OSError as exc:
            results[unit] = "ERROR"
            print(f"[{region}] {unit}: {exc}", file=sys.stderr)
            continue

        if run.returncode < 0:
            cancel.set()
            raise KeyboardInterrupt
        if cancel.is_set():
            raise KeyboardInterrupt
        output = run.stdout + run.stderr
        exact_image = (run.returncode == 0 and "byte-identical" in output
                       and "size differs:" not in output)
        has_file_bytes = units[unit]["text"] + units[unit]["data"] > 0
        status = "PASS" if exact_image and has_file_bytes else \
                 "BSS ONLY" if exact_image and units[unit]["bss"] else \
                 "NO ROM BYTES" if exact_image else "FAIL"
        results[unit] = status
        completed += 1
        if status not in ("PASS", "BSS ONLY", "NO ROM BYTES"):
            detail = next((line.strip() for line in output.splitlines()
                           if "ERROR" in line or "size differs:" in line
                           or "first difference" in line or "Error" in line),
                          f"make exited {run.returncode}")
        elif completed % 25 == 0 or completed == total:
            print(f"[{region}] checked {completed}/{total} source units", file=sys.stderr)

    return results


def size(unit_data, section):
    return unit_data[section] if unit_data else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check-links", action="store_true",
                        help="run an isolated source-swap link check for every source-backed unit")
    parser.add_argument("--summary-only", action="store_true",
                        help="print aggregate counts and byte totals without the per-unit table")
    args = parser.parse_args()

    models = {region: load_model(region) for region in REGIONS}
    generated = load_ads_registry()
    units = sorted(set().union(*(model.keys() for model in models.values())))
    kinds = {unit: classify(unit, generated) for unit in units}
    links = {region: {} for region in REGIONS}

    cancel = Event()
    if args.check_links:
        with ThreadPoolExecutor(max_workers=len(REGIONS)) as pool:
            jobs = {region: pool.submit(check_region, region, models[region], kinds, cancel)
                    for region in REGIONS}
            try:
                links = {region: jobs[region].result() for region in REGIONS}
            except KeyboardInterrupt:
                cancel.set()
                raise
    else:
        for region in REGIONS:
            links[region] = {
                unit: "—" if unit not in models[region] else
                "NO SOURCE" if kinds[unit] == "no source" else "NOT RUN"
                for unit in units
            }

    print(f"ARM9 units: {len(units)} across PAL/USA/JPN")
    for region in REGIONS:
        source_units = [unit for unit in models[region] if kinds[unit] != "no source"]
        c_units = sum(kinds[unit] in ("C compiled", "C++ compiled") for unit in source_units)
        asm_units = sum(kinds[unit] == "ASM transcription" for unit in source_units)
        ads_units = sum(kinds[unit] == "generated ADS" for unit in source_units)
        text_bytes = sum(size(models[region][unit], "text") for unit in source_units)
        data_bytes = sum(size(models[region][unit], "data") for unit in source_units)
        counts = {status: sum(value == status for value in links[region].values())
                  for status in ("PASS", "BSS ONLY", "NO ROM BYTES", "FAIL", "ERROR", "NO SOURCE", "NOT RUN")}
        print(f"{region.upper()}: {len(models[region])} units; {len(source_units)} with source "
              f"(C/C++ {c_units}, ASM transcription {asm_units}, generated ADS {ads_units}); "
              f"source-backed DSD ranges .text={text_bytes:,} B .data={data_bytes:,} B; "
              f"link status PASS={counts['PASS']} BSS_ONLY={counts['BSS ONLY']} "
              f"NO_ROM_BYTES={counts['NO ROM BYTES']} FAIL={counts['FAIL']} ERROR={counts['ERROR']} "
              f"NO_SOURCE={counts['NO SOURCE']} NOT_RUN={counts['NOT RUN']}")

    if not args.summary_only:
        print("\n| Unit | Source kind | PAL .text | PAL .data | USA .text | USA .data | JPN .text | JPN .data | PAL link | USA link | JPN link |")
        print("|---|---|---:|---:|---:|---:|---:|---:|---|---|---|")
        for unit in units:
            sizes = [models[region].get(unit) for region in REGIONS]
            byte_columns = [f"{size(data, section):,}" if data else "—"
                            for data in sizes for section in ("text", "data")]
            statuses = [links[region].get(unit, "—") for region in REGIONS]
            print(f"| `{unit}` | {kinds[unit]} | " + " | ".join(byte_columns + statuses) + " |")

    if args.check_links and any(status in ("FAIL", "ERROR", "NO ROM BYTES")
                                for region in REGIONS for status in links[region].values()):
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
