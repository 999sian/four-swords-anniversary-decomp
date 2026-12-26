#!/usr/bin/env python3
"""Report build and setup prerequisites without changing the checkout."""
import importlib.util
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
errors = 0


def report(label, ok, detail, required=True):
    global errors
    state = "OK" if ok else ("MISSING" if required else "OPTIONAL")
    print(f"{state:8} {label}: {detail}")
    if required and not ok:
        errors += 1


def executable(value):
    if not value:
        return None
    path = Path(value)
    if path.is_absolute() or "/" in value:
        candidate = path if path.is_absolute() else ROOT / path
        return str(candidate) if candidate.is_file() and os.access(candidate, os.X_OK) else None
    return shutil.which(value)


def check_command(label, name, required=True):
    found = shutil.which(name)
    report(label, bool(found), found or f"install {name}", required)
    return found


def main():
    version = sys.version_info
    report("Python", version >= (3, 10), f"{version.major}.{version.minor}.{version.micro} (requires >=3.10)")
    for package, module, required in (
        ("capstone", "capstone", True),
        ("cryptography", "cryptography", True),
        ("pyelftools", "elftools", True),
    ):
        report(package, importlib.util.find_spec(module) is not None,
               f"Python package {package} from requirements.txt", required=required)

    dsd = os.environ.get("DSD", str(ROOT / "build/tools/ds-decomp/target/release-fast/dsd"))
    resolved_dsd = executable(dsd)
    report("dsd", resolved_dsd is not None, resolved_dsd or f"not executable: {dsd}; run make setup")

    wibo = ROOT / "tools/bin/wibo"
    report("wibo", wibo.is_file() and os.access(wibo, os.X_OK), str(wibo) if wibo.is_file() else "run make setup")
    mwcc = ROOT / "tools/bin/mwccarm/dsi/1.2p1"
    missing_mw = [name for name in ("mwccarm.exe", "mwasmarm.exe", "mwldarm.exe") if not (mwcc / name).is_file()]
    report("CodeWarrior dsi/1.2p1", not missing_mw,
           str(mwcc) if not missing_mw else f"missing {', '.join(missing_mw)}; proprietary tools must be supplied")
    for version in ("1.2/sp4", "2.0/sp2"):
        compiler = ROOT / "tools/bin/mwccarm" / version / "mwccarm.exe"
        report(f"CodeWarrior {version}", compiler.is_file(), str(compiler))

    objcopy = executable(os.environ.get("OBJCOPY", "arm-none-eabi-objcopy"))
    report("ARM objcopy", objcopy is not None,
           objcopy or "install arm-none-eabi-binutils or set OBJCOPY to an equivalent executable")
    objdump = executable(os.environ.get("ARM_OBJDUMP", "arm-none-eabi-objdump"))
    report("ARM objdump", objdump is not None,
           objdump or "install arm-none-eabi-binutils or set ARM_OBJDUMP to an ARM-capable GNU objdump", required=False)
    report("objdiff", executable(str(ROOT / "tools/bin/objdiff")) is not None,
           "tools/bin/objdiff (needed only for make report)", required=False)

    for command in ("git", "cargo", "rustc"):
        check_command(f"setup tool {command}", command, required=False)

    for region, env_name, default in (
        ("PAL", "ROM_PAL", "Zelda-_Four_Swords-Anniversary_Edition-Nintendo (EUR).nds"),
        ("USA", "ROM_USA", "Legend of Zelda, The - Four Swords Anniversary Edition (USA) (En,Fr,Es).nds"),
        ("JPN", "ROM_JPN", "00000001.nds"),
    ):
        rom = Path(os.environ.get(env_name, default))
        if not rom.is_absolute():
            rom = ROOT / rom
        report(f"{region} ROM", rom.is_file(), f"{rom} (optional; required by make assets/rom-rebuild)", required=False)

    if errors:
        print(f"doctor: {errors} required prerequisite(s) missing", file=sys.stderr)
        return 1
    print("doctor: required prerequisites are available")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
