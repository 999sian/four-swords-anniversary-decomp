#!/usr/bin/env python3
"""Name ROM functions in dsd/arm9/symbols.txt after the *compiled* symbols that reproduce them.

`objdiff` pairs target and base functions by symbol name, so a unit whose source has been
written but whose ROM functions are still called `func_0209be84` reports zero matched
functions even when every byte is right.  This tool closes that gap:

  * read every `MATCH` row from docs/decomp/*.tsv (skipping `src/trivial/gen`, whose files are
    batches of unrelated one-off functions that do not correspond to a ROM translation unit),
  * compile the row's source with the pinned flags,
  * find the object function whose bytes reproduce the ROM function at that address (same
    relocation masking as tools/verify_matches.py) and take its symbol name,
  * rewrite the leading name of that address's entry in symbols.txt.

Names are cosmetic: they never move a byte.  `make verify` is re-run afterwards and the edits
are rolled back if the relink stops being identical.

usage: python3 tools/name_matches.py [--apply]
"""
import collections
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import verify_matches as vm  # noqa: E402
from codegen_matrix import elf_func, ensure_ccbin, rom_func  # noqa: E402

SYM = ROOT / 'dsd/arm9/symbols.txt'
SYM_RE = re.compile(r'^(\S+)(\s+kind:function\((?:arm|thumb),size=0x[0-9a-f]+\)\s+addr:0x(?:[0-9a-f]+))')
SKIP = ('src/trivial/gen/',)


def collect():
    rows = []
    for t in sorted((ROOT / 'docs/decomp').glob('*.tsv')):
        for line in t.read_text().splitlines():
            f = line.split('\t')
            if len(f) < 6 or not f[0].startswith('0x') or f[4].strip().upper() != 'MATCH':
                continue
            if any(f[5].startswith(s) for s in SKIP):
                continue
            rows.append({'addr': f[0], 'size': f[2], 'mode': f[3], 'source': f[5]})
    return rows


def object_names(src_rel, addrs):
    """{addr: symbol name} for every row of one source whose bytes appear in the object."""
    src = ROOT / src_rel
    if not src.is_file():
        return {}
    tmp = Path(tempfile.mkdtemp(prefix='nm-', dir='/tmp'))
    try:
        for f in src.parent.glob('*'):
            if f.is_file():
                shutil.copy(f, tmp / f.name)
        (tmp / 'src').mkdir(exist_ok=True)
        for f in (ROOT / 'src').glob('*.h'):
            shutil.copy(f, tmp / 'src' / f.name)
        flags = f'{vm.flags_for(src)} -i {tmp} -i {tmp}/src'
        obj = tmp / 'o.o'
        ok, msg = vm.compile_obj(vm.VERSION, tmp / src.name, flags, obj, tmp)
        if not ok:
            print(f'  compile failed: {src_rel}: {(msg or "").splitlines()[-1][:70]}')
            return {}
        bodies = collections.defaultdict(list)
        for name, _ in vm.object_functions(obj):
            try:
                body, rels, _ = elf_func(obj, name)
            except Exception:
                continue
            bodies[(body, tuple(sorted(rels.items())))].append(name)
        rom_syms = vm.dsd_symbols()
        iw = vm.interworking_sites()
        out = {}
        # Byte-identical bodies are indistinguishable, so pair them in order: the compiler emits
        # them in source order and so does the ROM, so the k-th address takes the k-th name.
        for addr in sorted(addrs):
            size = rom_syms.get(addr, ('arm', 0))[1]
            rom, thumb = rom_func(addr, size)
            extra = [s - addr for s in iw if addr <= s < addr + size]
            for (body, rels), names in bodies.items():
                if not names or len(body) != len(rom):
                    continue
                a = vm.masked_with_extra(body, dict(rels), thumb, extra)
                b = vm.masked_with_extra(rom, dict(rels), thumb, extra)
                if a == b:
                    out[addr] = names.pop(0)
                    break
        return out
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def main():
    rows = collect()
    by_src = collections.defaultdict(list)
    for r in rows:
        by_src[r['source']].append(int(r['addr'], 16))
    ensure_ccbin()
    mapping, used = {}, collections.Counter()
    for src_rel, addrs in sorted(by_src.items()):
        hit = object_names(src_rel, addrs)
        for a, n in hit.items():
            if a in mapping and mapping[a] != n:
                used[mapping[a]] += 1
                continue
            mapping[a] = n
    # a name that two addresses both claim cannot disambiguate anything: keep the first, drop the rest
    dup = {a for a, n in mapping.items() if sum(1 for x in mapping.values() if x == n) > 1}
    mapping = {a: n for a, n in mapping.items() if a not in dup}
    print(f'{len(mapping)} function(s) named from compiled sources '
          f'({len(dup)} byte-identical duplicates left as-is)')

    lines = SYM.read_text().splitlines()
    changed, seen = 0, set()
    out = []
    for l in lines:
        m = SYM_RE.match(l)
        if m and int(m.group(2).split('addr:')[1], 16) in mapping:
            a = int(m.group(2).split('addr:')[1], 16)
            new = mapping[a]
            if new != m.group(1):
                if new in seen:
                    out.append(l)
                    continue
                l = new + m.group(2)
                changed += 1
        if m:
            seen.add(l.split()[0])
        out.append(l)
    print(f'{changed} symbol name(s) rewritten in {SYM.relative_to(ROOT)}')
    if '--apply' not in sys.argv:
        print('(dry run; pass --apply to write)')
        return
    old = SYM.read_text()
    SYM.write_text('\n'.join(out) + '\n')
    r = subprocess.run(['make', '-s', 'verify'], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        SYM.write_text(old)
        print('verify FAILED after renaming, symbols.txt restored')
        print((r.stdout + r.stderr)[-400:])
        sys.exit(1)
    print((r.stdout + r.stderr).strip().splitlines()[-2])


if __name__ == '__main__':
    main()
