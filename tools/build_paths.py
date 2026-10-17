#!/usr/bin/env python3
"""Checkout-derived temporary paths shared by Makefile and compiler helpers."""
import argparse
import hashlib
import os
import shutil
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DSD_DEFAULT = ROOT / "build/tools/ds-decomp/target/release-fast/dsd"

def dsd_path():
    return Path(os.environ.get("DSD", DSD_DEFAULT))
TOOL_CANDIDATES = {
    "objcopy": ("arm-none-eabi-objcopy", "arm-linux-gnueabi-objcopy", "llvm-objcopy"),
    "objdump": ("arm-none-eabi-objdump", "arm-linux-gnueabi-objdump"),
}


def scratch_dir(*parts):
    base = Path(os.environ.get("K4SCRATCH", ROOT / "build/scratch"))
    if not base.is_absolute():
        base = ROOT / base
    path = base.joinpath(*parts)
    path.mkdir(parents=True, exist_ok=True)
    return path

def temp_scratch_dir(*parts, root=ROOT):
    """Scratch space for compiler paths that cannot contain checkout spaces."""
    path = temp_root(root).joinpath("scratch", *parts)
    path.mkdir(parents=True, exist_ok=True)
    return path


def temp_root(root=ROOT):
    root = Path(root).resolve()
    base = Path(tempfile.gettempdir())
    if any(ch.isspace() for ch in str(base)):
        raise RuntimeError(f"temporary directory path contains whitespace: {base}; set TMPDIR to a path without spaces")
    digest = hashlib.sha256(os.fsencode(root)).hexdigest()[:16]
    path = base / f"four-swords-{digest}"
    path.mkdir(parents=True, exist_ok=True)
    _symlink(path / "shell", root / "tools/locked_shell.py")
    return path


def aliases(root=ROOT):
    base = temp_root(root)
    return {name: base / name for name in ("root", "bin", "src", "shell")}


def _symlink(link, target):
    target = Path(target).resolve()
    if link.is_symlink():
        if link.resolve() == target:
            return
        link.unlink()
    elif link.exists():
        raise RuntimeError(f"refusing to replace non-symlink build path: {link}")
    link.symlink_to(target, target_is_directory=True)


def wire(root=ROOT):
    root = Path(root).resolve()
    paths = aliases(root)
    for name, target in (("root", root), ("bin", root / "tools/bin"), ("src", root / "src")):
        _symlink(paths[name], target)
    return paths


def tool_path(name):
    env_name = "ARM_OBJDUMP" if name == "objdump" else "OBJCOPY"
    override = os.environ.get(env_name)
    if override:
        return override
    candidates = TOOL_CANDIDATES[name]
    for candidate in candidates:
        found = shutil.which(candidate)
        if found:
            return found
    return candidates[0]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("action", choices=("temp-root", "wire", "tool"))
    parser.add_argument("value", nargs="?")
    parser.add_argument("--root", default=str(ROOT))
    args = parser.parse_args()
    try:
        if args.action == "temp-root":
            print(temp_root(args.root))
        elif args.action == "wire":
            wire(args.root)
        else:
            if args.value not in TOOL_CANDIDATES:
                parser.error("tool must be objcopy or objdump")
            print(tool_path(args.value))
    except RuntimeError as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
