#!/usr/bin/env python3
"""Verify the `proven-byte` claims in docs/SDK_FUNCTIONS.md against the real SDK sources.

The table there records rows like

  0x200eec8<TAB>CP_SaveContext<TAB>0x40<TAB>arm<TAB>proven-byte<TAB>proven:byte-identical CP_context.c@dsi/1.2p1

meaning "compiling CP_context.c from pret/pokediamond's decompiled NitroSDK 3.2 with
dsi/1.2p1 reproduces the ROM's bytes at 0x0200EEC8". This script re-does that from scratch:
it compiles each named source file and requires that some function in the object reproduces the
ROM bytes at the claimed address (same masking rules as tools/verify_matches.py).

usage: python3 tools/verify_sdk.py [--sdk <dir>]
       --sdk defaults to build/sdk-ref/pd/arm9/lib/NitroSDK (a pret/pokediamond checkout)
"""
import argparse
import collections
import os
import pathlib
import re
import shutil
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from build_paths import scratch_dir, tool_path
import verify_matches as vm  # noqa: E402
from codegen_matrix import compile_obj, elf_func, masked  # noqa: E402

SCRATCH = scratch_dir()
SCRATCH.mkdir(parents=True, exist_ok=True)
def sdk_default(sub):
    """First existing pret/pokediamond checkout, or None.

    Checkout-local default is build/sdk-ref/pd; override with K4SDK.
    """
    k4sdk = os.environ.get('K4SDK')
    roots = [k4sdk,
             ROOT / 'build/sdk-ref/pd',
             scratch_dir('pd')]
    for r in roots:
        if not r:
            continue
        p = pathlib.Path(r).expanduser() / sub
        if p.is_dir():
            return p
    default_root = pathlib.Path(k4sdk).expanduser() if k4sdk else (ROOT / 'build/sdk-ref/pd')
    return default_root / sub
VERSION = 'dsi/1.2p1'
ROW = re.compile(r'^(0x[0-9a-f]+)\t(\S+)\t(0x[0-9a-f]+)\t(\w+)\tproven-byte\t'
                 r'proven:byte-identical (\S+?)@')


def rows():
    out = []
    for line in (ROOT / 'docs/SDK_FUNCTIONS.md').read_text().splitlines():
        m = ROW.match(line)
        if m:
            out.append({'addr': int(m.group(1), 16), 'name': m.group(2),
                        'size': int(m.group(3), 16), 'mode': m.group(4), 'src': m.group(5)})
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--sdk', type=pathlib.Path, default=sdk_default('arm9/lib/NitroSDK'))
    args = ap.parse_args()
    if not args.sdk.is_dir():
        sys.exit(f'SDK sources not found at {args.sdk}. Set K4SDK to a pret/pokediamond '
                 f'checkout (sparse: arm9/lib, include, include-mw) pinned to '
                 f'5bc4b1a3d8f100f77a4c64e59a0d544a0e29b3ec - see docs/SDK_FUNCTIONS.md 7.2.')

    all_rows = rows()
    if not all_rows:
        sys.exit('refusing to report: docs/SDK_FUNCTIONS.md contains no `proven-byte` rows. '
                 'An empty result here is a vacuous pass, not a clean one - check the table '
                 'was spliced in and that its rows still carry the proven-byte tier.')
    print(f'{len(all_rows)} proven-byte rows in docs/SDK_FUNCTIONS.md')
    # pokediamond builds its SDK sources from the repo root with relative recursive include
    # dirs and `-gccinc`; absolute -ir paths do not resolve. Two flag sets are checked:
    # the project's pinned flags (what our build uses) and pokediamond's own MWCFLAGS.
    lib = args.sdk.parent                       # <root>/arm9/lib
    repo = lib.parent.parent                    # <root>
    rel = lambda p: str(p.relative_to(repo))     # noqa: E731
    dirs = ' '.join(f'-ir {rel(d)}' for d in (lib / 'MSL_C' / 'include', lib / 'libnns' / 'include',
                                             args.sdk / 'include', repo / 'include-mw'))
    flagsets = {
        'pinned': (f'-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking '
                   f'-Cpp_exceptions off -RTTI off -ipa file -gccinc -i {rel(repo / "include")} {dirs}'),
        'pret': ('-c -O4,p -gccext,on -proc arm946e -msgstyle gcc -gccinc -ipa file -fp soft '
                 f'-lang c99 -Cpp_exceptions off -inline on,noauto -i {rel(repo / "include")} {dirs} '
                 '-interworking -DFS_IMPLEMENT -enum int'),
    }
    iw = vm.interworking_sites()
    syms = vm.dsd_symbols()

    by_src = collections.defaultdict(list)
    for r in all_rows:
        by_src[r['src']].append(r)

    ok, bad, skipped = [], [], []
    for src_name, group in sorted(by_src.items()):
        # NitroSDK sources live in <sdk>/src; the NitroSystem ones in <sdk>/../libnns/src
        src = next((q for q in (args.sdk / 'src' / src_name,
                                 args.sdk.parent / 'libnns' / 'src' / src_name) if q.is_file()), None)
        if src is None:
            skipped.extend((r, f'no such source: {src_name}') for r in group)
            continue
        tmp = pathlib.Path(tempfile.mkdtemp(prefix='vsdk-', dir=str(SCRATCH)))
        variants = []
        last = ''
        for setname, fs in flagsets.items():
            obj = tmp / f'{setname}.o'
            good, msg = compile_obj(VERSION, src.relative_to(repo), fs, obj, repo)
            if not good:
                last = msg.splitlines()[-1][:60] if msg else '?'
                continue
            bodies = {}
            for line in subprocess_symbols(obj):
                try:
                    body, rels, name = elf_func(obj, line)
                except Exception:
                    continue
                bodies.setdefault((body, tuple(sorted(rels.items()))), name)
            variants.append((setname, bodies))
        if not variants:
            skipped.extend((r, f'compile failed: {last}') for r in group)
            shutil.rmtree(tmp, ignore_errors=True)
            continue
        for r in group:
            mode, size = syms.get(r['addr'], (r['mode'], r['size']))
            thumb = mode == 'thumb' or r['mode'] == 'thumb'
            rom, thumb = vm.rom_func(r['addr'], size)
            hit, comparable = None, False
            for setname, bodies in variants:
                for (body, rels_items), name in bodies.items():
                    if len(body) != len(rom):
                        continue
                    # a function of the right size exists, so a later mismatch is a real
                    # comparison. Without this the gate reports "no candidate" and
                    # "compared and differs" identically (R7.R7B measured that in
                    # verify_matches.py; here it matters when a reference function has
                    # changed size between SDK generations, so nothing is comparable).
                    comparable = True
                    extra = [s - r['addr'] for s in iw if r['addr'] <= s < r['addr'] + size]
                    if vm.masked_with_extra(body, dict(rels_items), thumb, extra) == \
                            vm.masked_with_extra(rom, dict(rels_items), thumb, extra):
                        hit = f'{name} [{setname}]'
                        break
                if hit:
                    break
            if hit:
                ok.append((r, hit))
            else:
                bad.append((r, 'compared, differs' if comparable else
                            f'NO COMPARABLE CANDIDATE: no function of {len(rom)} bytes '
                            f'(0x{len(rom):x}) in {src_name} @ {VERSION}'))
        shutil.rmtree(tmp, ignore_errors=True)

    print(f'VERIFIED {len(ok)}/{len(all_rows)}  (failed {len(bad)}, skipped {len(skipped)})')
    for r, why in bad[:20]:
        print(f"  FAIL {r['addr']:#08x} {r['name']:28} {why}")
    for r, why in skipped[:20]:
        print(f"  SKIP {r['addr']:#08x} {r['name']:28} {why}")


def subprocess_symbols(obj):
    """Function symbol names in the object (mwccarm names sections generically)."""
    import subprocess
    objdump = tool_path('objdump')
    out = subprocess.run([str(objdump), '-t', str(obj)],
                         capture_output=True, text=True).stdout
    names = []
    for line in out.splitlines():
        m = re.search(r'\sF\s+\S+\s+([0-9a-f]{8})\s+(\S+)$', line)
        if m and not m.group(2).startswith('$'):
            names.append(m.group(2))
    return names


if __name__ == '__main__':
    main()
