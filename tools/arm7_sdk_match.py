#!/usr/bin/env python3
"""Byte-match pret/pokediamond's ARM7 NitroSDK C sources against extract/arm7/arm7.bin.

For every function of every `arm7/lib/src/*.c` (K4SDK checkout, sparse: arm7, include, include-mw)
compile it with a compiler x flag matrix, mask relocation words (ABS32 literal-pool symbols,
bl/b targets) and search arm7.bin for the masked bytes.  Every hit is a *proof* that arm7.bin
contains that SDK function compiled by that compiler.  Output TSV, one row per (source function,
address) hit:  addr  size  name  src  version  flags  ncand

 python3 tools/arm7_sdk_match.py --out build/scratch/w3_arm7/sdk_hits.tsv [--src OS_thread.c ...]

Nothing here uses dsd; the search is a plain regex over the raw image.
"""
import argparse
import os
import pathlib
import re
import subprocess
import sys
import tempfile
import concurrent.futures as cf

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import temp_scratch_dir, tool_path
from codegen_matrix import compile_obj, elf_func, masked, ensure_ccbin, versions  # noqa: E402

IMG = ROOT / 'extract/arm7/arm7.bin'
# file offset -> RAM: crt0 part 0x0..0x568 at 0x02380000, autoload block 0x5b4.. at 0x037C0000
def ram(off):
    return 0x02380000 + off if off < 0x568 else 0x037C0000 + off - 0x5b4

SDK = pathlib.Path(os.environ.get('K4SDK', '~/Documents/decomp-refs/pd')).expanduser()
_COMMON = ('-c -sym on -proc arm7tdmi -msgstyle gcc -gccinc -fp soft -lang c99 -Cpp_exceptions off '
           '-inline on,noauto -i include -ir include-mw -interworking -DFS_IMPLEMENT -enum int')
INC = {'arm7': '-ir arm7/lib/include',
       'arm9': '-ir arm9/lib/MSL_C/include -ir arm9/lib/libnns/include -ir arm9/lib/NitroSDK/include'}
FLAGS = {'pret': '-O4,s', 'pret_p': '-O4,p'}
SRCDIR = {'arm7': 'arm7/lib/src', 'arm9': 'arm9/lib/NitroSDK/src'}
VERS = ['1.2/sp2p3', '1.2/sp4', '2.0/base', '2.0/sp2', 'dsi/1.1', 'dsi/1.2', 'dsi/1.2p1', 'dsi/1.3p1']


def func_names(obj):
    out = subprocess.run([tool_path("objdump"), "-t", str(obj)], capture_output=True, text=True).stdout
    return [m.group(1) for line in out.splitlines()
            if (m := re.search(r'\sF\s+\S+\s+[0-9a-f]{8}\s+(\S+)$', line)) and not m.group(1).startswith('$')]


def one(job):
    tree, src, ver, fname = job
    tmp = tempfile.mkdtemp(prefix="a7m-", dir=temp_scratch_dir())
    obj = pathlib.Path(tmp) / 'o.o'
    ok, msg = compile_obj(ver, f'{SRCDIR[tree]}/{src}', f'{_COMMON} {INC[tree]} {FLAGS[fname]}', obj, SDK)
    res = []
    if ok:
        img = IMG.read_bytes()
        for n in func_names(obj):
            try:
                body, rels, _ = elf_func(obj, n)
            except Exception:
                continue
            if len(body) < 12:
                continue
            m = masked(body, rels, False)
            wild = set()
            for off, t in rels.items():   # ABS32 = whole word; ARM bl/b = 24-bit displacement only
                wild.update(range(off, off + (4 if t == 2 else 3)))
            regex = b''.join(b'.' if i in wild else re.escape(bytes([b])) for i, b in enumerate(m))
            hits = [mm.start() for mm in re.finditer(regex, img, re.S) if mm.start() % 4 == 0]
            for h in hits:
                res.append((ram(h), len(body), n, f'{tree}/{src}', ver, fname, len(hits)))
    import shutil
    shutil.rmtree(tmp, ignore_errors=True)
    return res, (None if ok else msg.splitlines()[-1][:80] if msg else '?'), job


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', type=pathlib.Path, required=True)
    ap.add_argument('--tree', choices=['arm7', 'arm9'], default='arm7')
    ap.add_argument('--src', nargs='*')
    ap.add_argument('--vers', nargs='*', default=VERS)
    ap.add_argument('-j', type=int, default=8)
    a = ap.parse_args()
    ensure_ccbin()
    srcs = a.src or sorted(p.name for p in (SDK / SRCDIR[a.tree]).glob('*.c'))
    jobs = [(a.tree, s, v, f) for s in srcs for v in a.vers for f in FLAGS]
    rows, fails = [], []
    with cf.ThreadPoolExecutor(a.j) as ex:
        for res, err, job in ex.map(one, jobs):
            rows += res
            if err:
                fails.append((job, err))
    rows = sorted(set(rows))
    a.out.parent.mkdir(parents=True, exist_ok=True)
    with open(a.out, 'w') as f:
        for r in rows:
            f.write('\t'.join([f'{r[0]:08x}', str(r[1]), r[2], r[3], r[4], r[5], str(r[6])]) + '\n')
    addrs = {r[0] for r in rows}
    print(f'{len(jobs)} compiles ({len(fails)} failed), {len(rows)} hit rows, {len(addrs)} distinct addresses')
    for job, err in fails[:12]:
        print('  compile fail', job, err)


if __name__ == '__main__':
    main()
