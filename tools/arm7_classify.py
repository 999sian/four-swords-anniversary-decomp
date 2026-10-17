#!/usr/bin/env python3
"""Classify every function of extract/arm7/arm7.bin as SDK-proven / SDK-named / SDK-cluster / unidentified
and write docs/decomp/w3_arm7.tsv (+ print the quantified split).

  python3 tools/arm7_classify.py --funcs build/scratch/w3_arm7/a7/ghidra_funcs.tsv \
        --hits build/scratch/w3_arm7/sdk_hits7.tsv build/scratch/w3_arm7/sdk_hits9.tsv [--check]

  --funcs  ExportArm7.java output (tools/ghidra, see docs/ARM7.md "Ghidra project")
  --hits   tools/arm7_sdk_match.py output(s)
  --check  do not write; fail if docs/decomp/w3_arm7.tsv differs from what would be written

Classes (strongest first; only the first is a proof, the rest are labelled inference):
  sdk-proven    the masked bytes equal a function compiled from pret/pokediamond's NitroSDK source
                (>= 32 bytes, entry-aligned, size within a pool word), i.e. this function *is* SDK code
  sdk-named     named in docs/ARM7.md section 6 from SDK code shape / register / SWI evidence
  sdk-cluster   unnamed but inside an address range docs/ARM7.md section 2 assigns to an SDK library
  unidentified  inside a range the doc marks unidentified (I2C-attached TWL devices)
  custom        never assigned; expected count 0
"""
import argparse
import collections
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
DOC = ROOT / 'docs/ARM7.md'
OUT = ROOT / 'docs/decomp/w3_arm7.tsv'
# Ghidra "functions" that are data: literal-pool/table words that decode as code. Evidence is a reader
# that uses the address as a *data pointer* (ldr rX,=addr then load) rather than a call target.
NOT_CODE = {0x037dbf84: 'I2C device table; only referenced as a literal by I2Ci_SelectDevice 037de3a8 and 037de66c'}
HDR = '# addr\tsize\tmode\tclass\tname\tevidence\n'


def doc_names():
    names, in_tab = {}, False
    for l in DOC.read_text().splitlines():
        if l.startswith('# address name confidence'):
            in_tab = True
            continue
        if in_tab:
            if l.startswith('```'):
                break
            a, n, c = l.split()
            names[int(a, 16)] = (n, c)
    return names


def doc_clusters():
    """[(lo, hi, label, identified)] from the section 2 table + the crt0 rows of section 1."""
    out = [(0x02380000, 0x0238056C, 'crt0 + helpers', True)]
    for l in DOC.read_text().splitlines():
        m = re.match(r'\| (.+?) \| (0x[0-9A-Fa-f]+)-(0x[0-9A-Fa-f]+) \| (\d+|-) \|', l)
        if m and m.group(4) != '-':
            out.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1).replace('*', ''),
                        'unidentified' not in l.split('|')[5].lower() and 'I2C-attached' not in m.group(1)))
    return out


def load_hits(paths, gh):
    best = collections.defaultdict(set)
    for p in paths:
        for l in pathlib.Path(p).read_text().splitlines():
            a, sz, name, src, ver, fl, nc = l.split('\t')
            a, sz, nc = int(a, 16), int(sz), int(nc)
            if a in gh and sz >= 32 and 0 <= sz - gh[a] <= 4:
                best[a].add((name, src, ver, fl))
    return best


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--funcs', type=pathlib.Path, required=True)
    ap.add_argument('--hits', nargs='+', required=True)
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    F = []
    for l in a.funcs.read_text().splitlines():
        r = l.split('\t')
        F.append((int(r[0], 16), int(r[1]), 'thumb' if r[2] == 'T' else 'arm'))
    F.sort()
    gh = {f[0]: f[1] for f in F}
    hits = load_hits(a.hits, gh)
    names, clusters = doc_names(), doc_clusters()
    rows, stat = [], collections.OrderedDict((k, [0, 0]) for k in
                                             ('sdk-proven', 'sdk-named', 'sdk-cluster', 'unidentified', 'custom'))
    per = collections.defaultdict(lambda: [0, 0, 0, 0])   # cluster -> funcs, bytes, proven funcs, proven bytes
    for addr, size, mode in F:
        if addr in NOT_CODE:
            rows.append((addr, size, 'data', 'data', f'DATA_{addr:08x}', NOT_CODE[addr]))
            continue
        if addr in hits:
            h = sorted(hits[addr])
            cls, name = 'sdk-proven', h[0][0]
            comp = sorted({f'{v}[{fl}]' for _, _, v, fl in h})
            ev = f'byte-identical to {h[0][1]}:{h[0][0]} (masked relocs); compilers {",".join(comp)}'
        elif addr in names:
            cls, name = 'sdk-named', names[addr][0]
            ev = f'shape/register/SWI evidence, confidence {names[addr][1]} (docs/ARM7.md s6)'
        else:
            name = f'FUN_{addr:08x}'
            cl = next((c for c in clusters if c[0] <= addr < c[1]), None)
            if cl and cl[3]:
                cls, ev = 'sdk-cluster', f'inside {cl[2]!r} range (docs/ARM7.md s2)'
            elif cl:
                cls, ev = 'unidentified', f'inside {cl[2]!r} range, no library identified'
            else:
                cls, ev = 'custom', 'not inside any identified SDK range'
        rows.append((addr, size, mode, cls, name, ev))
        cl = next((c[2] for c in clusters if c[0] <= addr < c[1]), '(outside)')
        per[cl][0] += 1
        per[cl][1] += size
        if cls == 'sdk-proven':
            per[cl][2] += 1
            per[cl][3] += size
        stat[cls][0] += 1
        stat[cls][1] += size
    text = HDR + ''.join(f'{r[0]:08x}\t{r[1]}\t{r[2]}\t{r[3]}\t{r[4]}\t{r[5]}\n' for r in rows)
    rows_code = [r for r in rows if r[3] != 'data']
    tf, tb = len(rows_code), sum(r[1] for r in rows_code)
    print(f'{tf} functions, {tb} bytes')
    for k, (n, b) in stat.items():
        print(f'  {k:13} {n:4} funcs {n / tf * 100:5.1f}%  {b:7} bytes {b / tb * 100:5.1f}%')
    print(f'  (+{len(rows) - tf} Ghidra pseudo-functions that are data, excluded)')
    print(f'{"cluster":44} funcs  bytes proven-funcs proven-bytes')
    for k, (n, b, pn, pb) in per.items():
        print(f'{k[:44]:44} {n:5} {b:6} {pn:6} {pb:10}')
    if a.check:
        cur = OUT.read_text() if OUT.exists() else ''
        print('check:', 'OK' if cur == text else 'DIFFERS')
        sys.exit(0 if cur == text else 1)
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text(text)
    print('wrote', OUT.relative_to(ROOT))


if __name__ == '__main__':
    main()
