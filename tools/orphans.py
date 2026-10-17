#!/usr/bin/env python3
"""Find functions that were WRITTEN but never CLAIMED.

    python3 tools/orphans.py            # every orphan, grouped by source
    python3 tools/orphans.py --check    # non-zero exit if any exist

Why this exists. `tools/verify_matches.py` reads MATCH rows, so it can only ever tell you that a
*claimed* function still compiles correctly. A `// rom: 0x...` directive in a source with no
corresponding row in any docs/decomp/*.tsv is invisible to it: the function is written, it may even
be byte-exact, and nothing in the workflow will ever look at it again. The claim table is the
project's index of what has been established, and a directive with no row is a hole in the index.

The dangerous direction is directive-without-row. A row without a directive is usually benign - the
note says the address is claimed elsewhere, or the function moved into a sibling file.

This is the same shape as `tools/rowcount.py`: a subject count the gate cannot supply for itself.
"""
import argparse
import pathlib
import re
import sys
from collections import defaultdict

ROOT = pathlib.Path(__file__).resolve().parent.parent
SRC = ROOT / 'src'
DECOMP = ROOT / 'docs/decomp'
ROM_MARK = re.compile(r'//\s*rom:\s*(0x[0-9a-fA-F]+)')


def directives():
    """address -> [source paths declaring it]"""
    out = defaultdict(list)
    for f in sorted(SRC.rglob('*.cpp')) + sorted(SRC.rglob('*.h')):
        try:
            text = f.read_text(errors='ignore')
        except OSError:
            continue
        for m in ROM_MARK.finditer(text):
            out[int(m.group(1), 16)].append(str(f.relative_to(ROOT)))
    return out


def claimed():
    """address -> [claim files]"""
    out = defaultdict(list)
    for t in sorted(DECOMP.glob('*.tsv')):
        for line in t.read_text().splitlines():
            p = line.split('\t')
            if len(p) >= 5 and p[4].strip() in ('MATCH', 'NEAR'):
                try:
                    out[int(p[0], 16)].append(t.name)
                except ValueError:
                    pass
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--check', action='store_true', help='exit non-zero if any orphan exists')
    a = ap.parse_args()

    dirs = directives()
    rows = claimed()
    orphans = {addr: srcs for addr, srcs in dirs.items() if addr not in rows}

    by_src = defaultdict(list)
    for addr, srcs in sorted(orphans.items()):
        for s in srcs:
            by_src[s].append(addr)

    for src, addrs in sorted(by_src.items(), key=lambda kv: -len(kv[1])):
        print(f'{len(addrs):4}  {src}')
        for addr in addrs[:12]:
            print(f'        {addr:#010x}')
        if len(addrs) > 12:
            print(f'        ... and {len(addrs) - 12} more')

    print(f'--- {len(dirs)} functions written, {len(rows)} claimed, '
          f'{len(orphans)} written but never claimed, in {len(by_src)} source file(s)')
    if orphans and a.check:
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
