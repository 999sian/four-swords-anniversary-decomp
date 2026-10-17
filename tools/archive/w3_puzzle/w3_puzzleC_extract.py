#!/usr/bin/env python3
"""Cut ONE `// rom:` function (plus the file's non-rom preamble) out of an owning source.

usage: python3 tools/w3_puzzleC_extract.py SRC ADDR [-o OUT] [--others proto|drop|body]

`// rom: 0xADDR NAME` marks the definition that follows (its leading comment block travels with it).
Every OTHER rom-marked definition is replaced by a prototype (`proto`, default: its signature up to
`{`), removed (`drop`) or kept (`body`).  Non-rom chunks (structs, statics, helpers, data) are kept
verbatim, in order.  This is the TU-context lever in one command: does the function still compile to
the same bytes when it is the only rom function in its translation unit?
"""
import argparse, re, sys
from pathlib import Path

ROM = re.compile(r'^\s*//\s*rom:\s*(0x[0-9a-fA-F]+)\s+(\S+)')


def chunks(text):
    """[(kind, [lines])]: kind 'fn' for a brace-delimited top-level definition, else 'other'.

    A definition's chunk runs from the first line after the previous chunk ends, so the `// rom:`
    line and any comment block above the function belong to it.
    """
    lines = text.split('\n')
    out, cur, depth = [], [], 0
    in_block = False
    for ln in lines:
        code = ln
        # strip comments/strings well enough for brace counting
        s, i, res = code, 0, []
        while i < len(s):
            if in_block:
                j = s.find('*/', i)
                if j < 0:
                    i = len(s)
                else:
                    in_block = False
                    i = j + 2
                continue
            if s.startswith('/*', i):
                in_block = True
                i += 2
                continue
            if s.startswith('//', i):
                break
            if s[i] in '"\'':
                q = s[i]
                j = i + 1
                while j < len(s) and s[j] != q:
                    j += 2 if s[j] == '\\' else 1
                i = j + 1
                continue
            res.append(s[i])
            i += 1
        code = ''.join(res)
        had_depth = depth
        depth += code.count('{') - code.count('}')
        cur.append(ln)
        if had_depth == 0 and depth == 0 and ('}' in code and '{' in code or code.strip().endswith(';')):
            # one-line definition, declaration, or struct closer
            kind = 'fn' if '{' in code and re.search(r'\)\s*(const\s*)?\{', code) else 'other'
            out.append((kind, cur)); cur = []
        elif had_depth > 0 and depth == 0:
            head = '\n'.join(cur)
            first_brace = head.find('{')
            pre = head[:first_brace]
            kind = 'fn' if re.search(r'\)\s*(const\s*)?$', re.sub(r'//[^\n]*', '', pre).rstrip()) and not re.search(r'\b(struct|class|union|enum|namespace)\b[^()]*$', pre) else 'other'
            out.append((kind, cur)); cur = []
        elif depth == 0 and not code.strip() and cur == [ln]:
            out.append(('other', cur)); cur = []
    if cur:
        out.append(('other', cur))
    # attach the comment block (incl. `// rom:` lines) directly above a definition to it
    merged = []
    for kind, ls in out:
        if kind == 'fn':
            pre = []
            while merged and merged[-1][0] == 'other' and len(merged[-1][1]) == 1 and merged[-1][1][0].lstrip().startswith('//'):
                pre.insert(0, merged.pop()[1][0])
            ls = pre + ls
        merged.append((kind, ls))
    return merged


def signature(chunk_lines):
    txt = '\n'.join(chunk_lines)
    b = txt.find('{')
    head = txt[:b]
    # drop comment lines and `// rom:` lines
    head = '\n'.join(l for l in head.split('\n') if not l.strip().startswith('//'))
    return head.rstrip() + ';'


def extract(text, addr, others='proto'):
    want = f'0x{addr:08x}'
    out, found = [], False
    for kind, ls in chunks(text):
        rom = next((ROM.match(l) for l in ls if ROM.match(l)), None)
        if kind == 'fn' and rom:
            if int(rom.group(1), 16) == addr:
                out.append('\n'.join(ls)); found = True
            elif others == 'proto':
                out.append(signature(ls))
            elif others == 'body':
                out.append('\n'.join(ls))
        else:
            out.append('\n'.join(ls))
    if not found:
        raise SystemExit(f'no rom-marked function definition for {want}')
    return '\n'.join(out) + '\n'


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('src'); ap.add_argument('addr', type=lambda s: int(s, 0))
    ap.add_argument('-o'); ap.add_argument('--others', default='proto', choices=['proto', 'drop', 'body'])
    a = ap.parse_args()
    t = extract(Path(a.src).read_text(), a.addr, a.others)
    (open(a.o, 'w') if a.o else sys.stdout).write(t)


if __name__ == '__main__':
    main()
