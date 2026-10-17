#!/usr/bin/env python3
"""Automated decomp-permuter runner for CodeWarrior ARM (mwccarm via wibo).

Usage:
  python3 tools/permute.py <SRC.cpp> <FUNCTION_NAME> [--addr ADDR] [--size N] [--timeout SECS]
"""
import argparse
import os
import shutil
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import aliases, scratch_dir, temp_scratch_dir, wire
from codegen_matrix import rom_func, ensure_ccbin
from verify_matches import dsd_symbols

PERMUTER_DIR = ROOT / 'tools/permuter'
paths = wire(ROOT)
CCBIN = paths['bin']
MWCC = CCBIN / 'mwccarm/dsi/1.2p1/mwccarm.exe'
WIBO = CCBIN / 'wibo'

def main():
    parser = argparse.ArgumentParser(description="Permute a function to match ROM bytes")
    parser.add_argument("src", help="Path to source file (e.g. src/regions/r1h.cpp)")
    parser.add_argument("func", help="Function name to match (e.g. R1h_SndPop)")
    parser.add_argument("--addr", help="ROM address (hex, e.g. 0x0201b678)")
    parser.add_argument("--size", type=int, help="ROM function size in bytes")
    parser.add_argument("--timeout", type=int, default=60, help="Permuter run deadline in seconds (default: 60)")
    parser.add_argument("-j", "--threads", type=int, default=os.cpu_count() or 4, help="Worker threads")
    args = parser.parse_args()

    ensure_ccbin()
    src_path = ROOT / args.src
    if not src_path.exists():
        sys.exit(f"Error: source file {src_path} not found")

    # Resolve address and size if not given
    syms = dsd_symbols('arm9')
    addr = int(args.addr, 16) if args.addr else None
    size = args.size

    if addr is None:
        for a, (name, s) in syms.items():
            if name == args.func or args.func in name:
                addr = a
                if size is None:
                    size = s
                break

    if addr is None or size is None:
        sys.exit(f"Error: could not find symbol '{args.func}' in dsd symbols. Pass --addr and --size.")

    raw, thumb = rom_func(addr, size)

    scratch_base = temp_scratch_dir("permute", root=ROOT)
    scratch = Path(tempfile.mkdtemp(prefix=f"perm_{args.func}_", dir=str(scratch_base)))
    print(f"==> Scratch directory: {scratch}")
    try:
        # 1. Generate target.o with .inst directives
        mode = '.thumb\n.syntax unified' if thumb else '.arm'
        words = [struct.unpack_from('<I', raw, i)[0] for i in range(0, len(raw), 4)]
        asm = f".text\n{mode}\n.globl {args.func}\n.type {args.func}, %function\n{args.func}:\n"
        asm += '\n'.join(f"  .inst {w:#010x}" for w in words) + '\n'
        (scratch / "target.s").write_text(asm)
        subprocess.run(['arm-none-eabi-as', '-o', str(scratch / "target.o"), str(scratch / "target.s")], check=True)

        # 2. Generate compile.sh
        paths = wire(ROOT)
        inc_link = paths['src']
        inc_dirs = [inc_link] + sorted(inc_link.glob('*/'))
        inc_flags = ' '.join(f"-i {d}" for d in inc_dirs)
        compile_sh = f"""#!/bin/bash
{WIBO} {MWCC} \\
  -c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking \\
  -Cpp_exceptions off -ipa file -lang c++ -RTTI on \\
  {inc_flags} \\
  -o "$3" "$1" 2>/dev/null
"""
        (scratch / "compile.sh").write_text(compile_sh)
        (scratch / "compile.sh").chmod(0o755)

        # 3. Generate settings.toml
        settings = f"""func_name = "{args.func}"
compiler_type = "mwcc"
"""
        (scratch / "settings.toml").write_text(settings)

        # 4. Prepare base.c (copy local headers so cpp finds them)
        for h in src_path.parent.glob("*.h"):
            shutil.copy(h, scratch / h.name)
        for h in (ROOT / "src").glob("*.h"):
            shutil.copy(h, scratch / h.name)
        content = src_path.read_text()
        all_text = content + '\n' + '\n'.join(h.read_text(errors='ignore') for h in scratch.glob('*.h'))
        struct_names = set(re.findall(r'\bstruct\s+([A-Za-z0-9_]+)\s*\{', all_text))
        typedefs = '\n'.join(f'typedef struct {s} {s};' for s in struct_names) + '\n'
        (scratch / "base.c").write_text(typedefs + content)

        # 5. Run permuter
        cmd = [
            'uv', 'run', '--with', 'toml', 'python',
            str(PERMUTER_DIR / 'permuter.py'), str(scratch),
            f'-j{args.threads}', '--stop-on-zero'
        ]
        print(f"==> Launching permuter for {args.func} ({size} bytes, timeout {args.timeout}s)...")
        res = subprocess.run(cmd, cwd=scratch, timeout=args.timeout)
        sys.exit(res.returncode)
    except subprocess.TimeoutExpired:
        print(f"\n==> Permuter reached {args.timeout}s timeout. Check {scratch} for best candidates.")
    except KeyboardInterrupt:
        print(f"\n==> Stopped. Scratch files kept at {scratch}")


if __name__ == '__main__':
    main()
