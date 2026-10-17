#!/usr/bin/env python3
"""Disassemble one ROM function. usage: python3 tools/r2/romdis.py 0x020a8198 [size]

The objdump scratch file is per-PID: a shared path makes concurrent runs read each other's
bytes and print a plausible disassembly of the wrong function.
"""
import sys, os, subprocess, tempfile
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..'))
from build_paths import scratch_dir, tool_path
from codegen_matrix import rom_func
a = int(sys.argv[1], 16)
s = int(sys.argv[2], 16) if len(sys.argv) > 2 else None
b, thumb = rom_func(a, s)
out = os.path.join(str(scratch_dir()), "r2dis-%d.bin" % os.getpid())
open(out, 'wb').write(b)
sys.stdout.write(subprocess.run(
    [tool_path("objdump"), "-D", "-b", "binary", "-m", "armv5t", "--adjust-vma=%#x" % a, out],
    capture_output=True, text=True).stdout)
