#!/usr/bin/env python3
"""Dump every unclaimed ROM function in a range, as one annotated disassembly.

usage: python3 tools/r2/disbatch.py 0x020a0000 0x020b0000 [--max N] [--min N]
"""
import sys, os, re, subprocess, tempfile
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from codegen_matrix import rom_func

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
mx = 400
mn = 0
if '--max' in sys.argv:
    mx = int(sys.argv[sys.argv.index('--max') + 1])
if '--min' in sys.argv:
    mn = int(sys.argv[sys.argv.index('--min') + 1])

pat = re.compile(r"kind:function\((arm|thumb),size=(0x[0-9a-f]+)\) addr:(0x[0-9a-f]+)$")
fns = []
for line in open(ROOT + '/dsd/arm9/symbols.txt'):
    m = pat.search(line)
    if m:
        a, s = int(m.group(3), 16), int(m.group(2), 16)
        if lo <= a < hi and mn <= s <= mx:
            fns.append((a, s))
fns.sort()

# pool words: for each function, the literal pool sits between the end of code and the next
# function; we just disassemble linearly and let the annotator mark data-looking words.
# unclaimed only: a MATCH row in any docs/decomp/*.tsv means the address is not ours
un = set()
for t in __import__('pathlib').Path(ROOT + '/docs/decomp').glob('*.tsv'):
    for line in t.read_text().splitlines():
        p = line.split('\t')
        if len(p) >= 5 and p[4].strip() == 'MATCH':
            try:
                un.add(int(p[0], 16))
            except ValueError:
                pass
fns = [(a, s) for a, s in fns if a not in un]


from codegen_matrix import rom_func
SCRATCH = os.path.join(tempfile.gettempdir(), 'r2batch-%d.bin' % os.getpid())
for a, s in fns:
    b, _ = rom_func(a, s)
    open(SCRATCH, 'wb').write(b)
    out = subprocess.run(['arm-none-eabi-objdump', '-D', '-b', 'binary', '-m', 'armv5t',
                          '--adjust-vma=%#x' % a, SCRATCH],
                         capture_output=True, text=True).stdout
    print(f'===== {a:#010x}  size {s} ({s//4} words)')
    for l in out.splitlines():
        if re.match(r'\s+[0-9a-f]+:\t', l):
            print('  ' + l.split('\t', 1)[1].replace('\t', '  '))
