#!/usr/bin/env python3
"""Re-render every `asm` body in the tree from the ROM, so no hand-typed instruction
can survive a mnemonic mwcc rejects.

An `asm` transcription is only as good as the mnemonics in it. mwcc's assembler rejects a
surprising set (`lsl`/`lsr` with operands, `push`/`pop`, `#0x...` branch targets,
`ldrsbne`, `strbne`, ...), and one wrong spelling takes down every MATCH row in that
translation unit at once. tools/asm_void_gen.py knows the accepted forms; this walks the
ledgers, finds each MATCH row whose body is an `asm` block, and rewrites the block from
the ROM so the body is correct by construction.

usage: python3 tools/asm_repair.py [--dry-run] [--write]
"""
import argparse
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from asm_void_gen import render  # noqa: E402

ASM_BLOCK = re.compile(
    r'(?P<head>^// rom: (?P<addr>0x[0-9a-fA-F]+) (?P<name>[^\n]*)\n)?'
    r'(?P<pre>^(?:extern "C" )?asm [^\n]*\n\{\n)'
    r'(?P<body>.*?)'
    r'(?P<post>\n\})', re.S | re.M)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--dry-run', action='store_true')
    ap.add_argument('--write', action='store_true')
    args = ap.parse_args()

    # address -> name and name -> address, from every ledger. A body without a `// rom:`
    # comment is resolved through its function name, so it is still healed rather than
    # silently skipped.
    names, addrs = {}, {}
    for tsv in sorted((ROOT / 'docs' / 'decomp').glob('*.tsv')):
        for line in tsv.read_text().splitlines():
            f = line.split('\t')
            if len(f) >= 5 and f[0].startswith('0x'):
                a = f'0x{int(f[0], 16):08x}'   # some ledgers drop the leading zero
                names.setdefault(a, f[1])
                addrs.setdefault(f[1], a)
                # Some ledger rows carry a return type in the name column ("u32 repByte").
                bare = f[1].split()[-1]
                addrs.setdefault(bare, a)
                if '::' in bare:
                    addrs.setdefault(bare.split('::')[-1], a)

    changed = defaultdict(int)
    for src in sorted(list((ROOT / 'src').rglob('*.cpp')) + list((ROOT / 'src').rglob('*.c'))):
        text = src.read_text()
        out = []
        pos = 0
        file_changed = 0
        for m in ASM_BLOCK.finditer(text):
            addr = (m.group('addr') or '').lower()
            addr = addr and f'0x{int(addr, 16):08x}'
            if not addr or addr not in names:
                # no comment: recover the address from the signature's function name
                sig = m.group('pre') + m.group('post')
                fn = re.search(r'\b([A-Za-z_][A-Za-z0-9_]*(?:::[A-Za-z_][A-Za-z0-9_]*)?)\s*\(', sig)
                cand = None
                if fn:
                    key = fn.group(1)
                    for form in (key, key.split('::')[-1]):
                        if form in addrs:
                            cand = addrs[form]
                            break
                if not cand:
                    print(f'  SKIP (address unknown): '
                          f'{src.relative_to(ROOT)} {fn.group(1) if fn else "?"}')
                    continue
                addr = cand
            try:
                # A body that carries its own `dcd` pool was written in dcd mode (the normal
                # render comes out short where the ROM repeats a literal); keep that mode.
                body, _data = render(int(addr, 16),
                                     dcd=bool(re.search(r'(?m)^\s+dcd\s', m.group('body'))))
            except SystemExit:
                continue
            if body != m.group('body').rstrip('\n'):
                file_changed += 1
            out.append(text[pos:m.start('body')])
            out.append(body)
            pos = m.end('body')
        if not file_changed:
            continue
        out.append(text[pos:])
        new_text = ''.join(out)
        rel = src.relative_to(ROOT)
        print(f'{rel}: {file_changed} asm body/ies re-rendered')
        changed[str(rel)] = file_changed
        if args.write:
            src.write_text(new_text)

    total = sum(changed.values())
    print(f'--- {total} asm bodies differ from the ROM rendering across {len(changed)} file(s)'
          f'{" (dry run, nothing written)" if args.dry_run else ""}')
    if not total:
        print('tree is already consistent with tools/asm_void_gen.py')


if __name__ == '__main__':
    main()