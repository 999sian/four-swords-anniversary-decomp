#!/usr/bin/env python3
"""Check every filed row's SIZE and CARVE COVERAGE against dsd's own tables.

**Carve coverage is the second, newer check and it matters more than it looks.**
`make link-src SWAP=<unit>.o --expect-bytes N` proves *something* was compared; it does not prove
*your* bytes were. `dsd/arm9/delinks.txt` carves a `.text` extent per unit, and for many units that
extent does not cover the MATCH functions in the unit's own source -- measured on one slice, 38 of 57
rows sat outside their own extent. Swapping a 14-function object for a 2-function delink then reports
a clean `0 differing byte(s)` either way, and `--expect-bytes` is satisfied by the in-bounds
functions alone. That is strictly worse than a vacuous pass: some things are genuinely tested and the
report does not say which.

The check is mechanical: for every MATCH row, `carve_start <= addr and addr + size <= carve_end`.

    python3 tools/placement.py                 # all rows
    python3 tools/placement.py docs/decomp/s05_b2.tsv
    python3 tools/placement.py --check         # non-zero exit on any mismatch

**This is a placement claim, not a byte claim.** A row can have the right size and be wrong
throughout; a row can have the wrong size and be perfectly placed. The two failure modes are
independent and `tools/verify_matches.py` is untouched by this.

Why it is worth having anyway: `dsd/arm9/symbols.txt` comes from the image, not from any agent.
It is the only check in the project that validates a filed number against something its author did
not produce, and it costs one join rather than a recompile. It catches the class where a NEAR row's
size is a guess or a stale number rather than a measurement - which matters because the unclosed-NEAR
population is the largest single group of remaining work.

It also previews the carve: `carve.py` takes its bounds from symbols.txt, so a row whose size
disagrees with the table is a row whose carve boundary will be wrong.
"""
import argparse
import pathlib
import re
import sys
from collections import defaultdict

ROOT = pathlib.Path(__file__).resolve().parent.parent
DECOMP = ROOT / 'docs/decomp'
SYM = re.compile(r'(\S+)\s+kind:function\((\w+),size=(0x[0-9a-f]+)[^)]*\)\s+addr:(0x[0-9a-f]+)')


# The ARM9i autoload image is mapped at 0x021870C0 and has its own symbol table. A tsv does not
# record which module a row belongs to, so infer it from the address: below this line is arm9.
ARM9I_BASE = 0x021870C0


def module_for(addr):
    return 'arm9i' if addr >= ARM9I_BASE else 'arm9'


def table(module='arm9'):
    out = {}
    f = ROOT / f'dsd/{module}/symbols.txt'
    if not f.is_file():
        return out
    for line in f.read_text().splitlines():
        m = SYM.match(line)
        if m:
            out[int(m.group(4), 16)] = (int(m.group(3), 16), m.group(2), m.group(1))
    return out


def tables():
    """Both modules, merged. An address exists in exactly one."""
    out = {}
    out.update(table('arm9'))
    out.update(table('arm9i'))
    return out


ROM_MARK = re.compile(r'//\s*rom:\s*(0x[0-9a-fA-F]+)', re.I)


def unit_functions():
    """source path -> sorted list of the addresses its `// rom:` directives name.

    The per-row CARVE check asks "is this row inside the extent declared for the file its source
    column names". That is necessary and not sufficient: a tsv can name a source while that source
    has grown functions the extent never covered, and every row then passes while the unit is
    under-carved. Measured: an extent cut when a file held 7 functions, left behind when it held 24,
    with 17 rows outside -- and the row check reported clean.
    """
    out = defaultdict(list)
    for f in sorted((ROOT / 'src').rglob('*.cpp')):
        try:
            for m in ROM_MARK.finditer(f.read_text(errors='ignore')):
                out[str(f.relative_to(ROOT))].append(int(m.group(1), 16))
        except OSError:
            continue
    return {k: sorted(v) for k, v in out.items()}


def rows(paths):
    for t in paths:
        for ln, line in enumerate(t.read_text().splitlines(), 1):
            p = line.split('\t')
            if len(p) < 5 or p[4].strip() not in ('MATCH', 'NEAR'):
                continue
            # The tsv size column is DECIMAL (e.g. "20"); symbols.txt is hex ("size=0x14").
            # Parsing the tsv column as hex made every row look 0xc bytes too big and produced
            # 4065 phantom mismatches out of 4518 rows. The gate's own dsd_symbols returns decimal,
            # which is the cross-check: 0x020c7e28 -> ('arm', 20) against the tsv's "20".
            try:
                yield t, ln, int(p[0], 16), p[1], int(p[2]), p[4].strip()
            except ValueError:
                continue


_SRC_OF_TSV = {}


def _row_source(paths, t):
    """The source path a claim file's rows name, read once and cached.

    The carve table is keyed by source path (delinks.txt lists `src/regions/foo.cpp:`), while a
    claim row names its source in column 5, so the two have to be joined on that string.
    """
    key = str(t)
    if key not in _SRC_OF_TSV:
        # rows() does not yield the source column, so read it here. A tsv naming several sources
        # (a promoted unit's file plus its siblings) has no single carve extent, so it is skipped
        # rather than guessed at.
        srcs = set()
        for line in t.read_text().splitlines():
            f = line.split('\t')
            if len(f) >= 6 and f[4].strip() in ('MATCH', 'NEAR') and f[5].strip().endswith(('.c', '.cpp')):
                srcs.add(f[5].strip())
        _SRC_OF_TSV[key] = sorted(srcs)[0] if len(srcs) == 1 else None
    return _SRC_OF_TSV[key]


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('tsv', nargs='*', help='claim files; default every docs/decomp/*.tsv')
    ap.add_argument('--module', default='arm9')
    ap.add_argument('--check', action='store_true', help='exit non-zero on any mismatch')
    a = ap.parse_args()

    tab = tables()
    _cur_source = [None]
    paths = [pathlib.Path(p) for p in a.tsv] or sorted(DECOMP.glob('*.tsv'))

    carves = {}
    for line in (ROOT / f'dsd/{a.module}/delinks.txt').read_text().splitlines():
        m = re.match(r'\s*\.text\s+start:(0x[0-9a-f]+) end:(0x[0-9a-f]+)', line)
        if m:
            carves[_cur_source[0]] = (int(m.group(1), 16), int(m.group(2), 16))
        if line.strip().endswith('.cpp:') or line.strip().endswith('.c:'):
            _cur_source[0] = line.strip().rstrip(':')

    n = mism = absent = outside = nrows = unchecked = undercarved = 0
    by_file = defaultdict(int)
    unitfns = unit_functions()
    covered_units = set()
    # Scope the unit check to the sources the tsvs under test actually name, so a single-file run
    # does not print a tree-wide diagnostic it was not asked for.
    # rows() yields (t, lineno, addr, name, size, status) -- the SOURCE is column 5 of the file and
    # is not in that tuple, so it has to be read straight from the line (as _row_source does).
    in_scope = set()
    for t in paths:
        try:
            for line in t.read_text().splitlines():
                f = line.split('\t')
                if len(f) >= 6 and f[4].strip() in ('MATCH', 'NEAR') and f[5].strip().endswith(('.c', '.cpp')):
                    in_scope.add(f[5].strip())
        except OSError:
            continue
    for t, ln, addr, name, size, status in rows(paths):
        n += 1
        if addr not in tab:
            absent += 1
            continue
        rom, isa, _sym = tab[addr]
        # Carve coverage. `make link-src --expect-bytes N` proves SOMETHING was compared, not that
        # YOUR bytes were: a byte count can be satisfied by the in-bounds functions alone. Measured
        # on one slice, 38 of 57 rows sat outside their own unit's .text extent, so swapping a
        # 14-function object for a 2-function delink reports 0 differing bytes either way.
        if status == 'MATCH':
            nrows += 1
            ext = carves.get(_row_source(paths, t))
            if ext is None:
                # SKIPPED, not passed. A unit with no delink entry has no extent to compare against,
                # and `link-src` would refuse to run on it at all. Silence here is the tool's normal
                # output, so a clean row and an unchecked row are indistinguishable from one line.
                unchecked += 1
                by_file['NO-EXTENT:' + t.name] = by_file.get('NO-EXTENT:' + t.name, 0) + 1
            if ext and not (ext[0] <= addr and addr + rom <= ext[1]):
                outside += 1
                by_file['OUTSIDE-CARVE:' + t.name] = by_file.get('OUTSIDE-CARVE:' + t.name, 0) + 1
                print(f'CARVE {t.name}:{ln}  {addr:#010x} {name[:32]:34} row is {rom} B at '
                      f'{addr:#x}-{addr + rom:#x}, outside the unit\'s carve {ext[0]:#x}-{ext[1]:#x}'
                      f'  -- link-src would NOT compare these bytes')
        if rom != size:
            mism += 1
            by_file[t.name] += 1
            extra = '  <-- a MATCH row: the gate OVERRIDES this column with dsd, so it can drift silently' \
                if status == 'MATCH' else ''
            print(f'SIZE  {t.name}:{ln}  {addr:#010x} {name[:32]:34} row says {size} (0x{size:x}), '
                  f'symbols.txt says {rom} (0x{rom:x})  (diff {size - rom:+d})  [{status}]{extra}')
    # Unit-level check: does the declared extent actually cover the source's own function list?
    for src_rel, ext in carves.items():
        if src_rel not in unitfns or (in_scope and src_rel not in in_scope):
            continue
        addrs = unitfns[src_rel]
        inside = [a for a in addrs if ext[0] <= a < ext[1]]
        if addrs and len(inside) < len(addrs):
            undercarved += 1
            covered_units.add(src_rel)
            lo, hi = addrs[0], addrs[-1]
            print(f'UNIT  {src_rel}: extent {ext[0]:#x}-{ext[1]:#x} covers {len(inside)} of '
                  f'{len(addrs)} // rom: functions (span {lo:#x}-{hi:#x}) '
                  f'-- carve.py from-tsv would carve a partial unit')
    if undercarved:
        print(f'--- {undercarved} unit(s) carved narrower than their own source function list')
    print(f'--- {n} rows checked, {mism} size mismatch(es), {absent} not in either symbol table, '
          f'{outside} of {nrows} MATCH rows OUTSIDE their unit\'s carve extent, '
          f'{unchecked} SKIPPED (their unit has no declared extent - link-src would not run)')
    if mism:
        print('    ' + ', '.join(f'{k}:{v}' for k, v in sorted(by_file.items(), key=lambda kv: -kv[1])[:12]))
    if mism and a.check:
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
