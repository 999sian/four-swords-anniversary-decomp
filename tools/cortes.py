#!/usr/bin/env python3
"""Review PAL ARM9 repairs. Default: inspect the cleanup-actions boundary.

Patch requests print a unified diff to stdout, diagnostics to stderr. Nothing
is applied. Review source references and verify the link in a scratch checkout.

  python tools/cortes.py --merge-cleanup > cleanup.patch
  python tools/cortes.py --rename 0x0200b714 func_0200b714 __cweh_ExecuteCleanupActions
  python tools/cortes.py --vtable 0x02126a40 ntmv_m2d_Page
"""
import argparse
import difflib
import re
import sys

from apply_names import ROOT, DSD_IN, parse_syms, sanitize

SYMS = DSD_IN / 'symbols.txt'
HEAD, TAIL, END = 0x0200b714, 0x0200bf40, 0x0200bf48


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def symbol(syms, addr):
    hits = [s for s in syms if s.addr == addr]
    require(len(hits) == 1, f'expected one symbol at {addr:#010x}, found {len(hits)}')
    return hits[0]


def patch(path, before, after):
    name = path.relative_to(ROOT).as_posix()
    for line in difflib.unified_diff(before.splitlines(True), after.splitlines(True),
                                     'a/' + name, 'b/' + name):
        yield line if line.endswith('\n') else line + '\n\\ No newline at end of file\n'


def renames(syms, pairs):
    taken = {s.name for s in syms}
    changes = {}
    for sym, new in pairs:
        if sym.name == new:
            continue
        require(re.fullmatch('[A-Za-z_][A-Za-z_0-9]*', sym.name) and new and sanitize(new) == new,
                f'expected linker identifiers: {sym.name} -> {new}')
        require(sum(s.name == sym.name for s in syms) == 1, f'ambiguous name: {sym.name}')
        require(new not in taken, f'name in use: {new}')
        changes[sym.name] = new
        taken.add(new)
    if not changes:
        print('Names already match.', file=sys.stderr)
        return
    # DSD references are by address; compiled source and layout anchors use names.
    paths = [SYMS, DSD_IN / 'lcf_aliases.txt', DSD_IN / 'data_boundaries.tsv',
             DSD_IN / 'source_layout.json', DSD_IN / 'delinks.txt']
    paths.extend(sorted(p for p in (ROOT / 'src').rglob('*')
                        if p.suffix.lower() in {'.c', '.cpp', '.s', '.h', '.hpp', '.inc'}))
    token = re.compile(r'\b(' + '|'.join(changes) + r')\b')
    clash = re.compile(r'\b(' + '|'.join(changes.values()) + r')\b')
    for path in paths:
        raw = path.read_bytes()
        if not any(name.encode() in raw for name in (*changes, *changes.values())):
            continue
        text = raw.decode()
        require(not clash.search(text), f'proposed name already referenced in {path}')
        yield from patch(path, text, token.sub(lambda m: changes[m[0]], text))


def vtable(syms, addr, name):
    import rtti
    vt = next((c for c in rtti.classes.values() if c['vt'] == addr), None)
    if vt is None:
        vt = next((v for v in rtti.rttiless() if v['vt'] == addr and v['confirmed']), None)
    require(vt and vt['slots'] and all(map(rtti.is_fn_ptr, vt['slots'])),
            'expected a confirmed vtable header with valid ARM/Thumb entries (not the address point)')
    header, point = symbol(syms, addr), symbol(syms, addr + 8)
    require(header.kind == point.kind == 'data', 'vtable header/address point must be data')
    require(name and sanitize(name) == name, 'use a linker-safe class name')
    print(f'{header.name} at {addr:#010x}; {point.name} at +8; {len(vt["slots"])} slots', file=sys.stderr)
    return renames(syms, [(header, name + '__vtable'), (point, name + '__vptr')])


def cleanup(syms, merge):
    import rtti
    head = symbol(syms, HEAD)
    merged = head.opts == 'arm,size=0x834'
    require(head.kind == 'function' and symbol(syms, END).kind == 'function',
            'unexpected ARM9 function boundaries')
    if merged:
        require(not any(TAIL <= s.addr < END for s in syms), 'symbol inside cleanup epilogue')
    else:
        tail = symbol(syms, TAIL)
        require(head.opts == 'arm,size=0x82c' and tail.kind == 'function' and tail.opts == 'arm,size=0x8',
                'unexpected cleanup split')
    require([rtti.w(a) for a in (HEAD, HEAD + 4, TAIL - 4, TAIL, TAIL + 4)] ==
            [0xe92d4ff0, 0xe24dd0a4, 0xeafffdf9, 0xe28dd0a4, 0xe8bd8ff0],
            'unexpected cleanup frame, back edge or epilogue in PAL image')
    print(f'{head.name}: matching 0xa4 frame; back edge at 0x0200bf3c, epilogue at +0x82c, '
          f'next entry {END:#010x}.', file=sys.stderr)
    for line in (DSD_IN / 'relocs.txt').read_text().splitlines():
        m = re.search(r'to:(0x\w+)(?: add:(-?0x\w+))?', line)
        require(m, f'unparsed relocation: {line}')
        target = int(m[1], 16)
        require(not any(TAIL <= a < END for a in (target, target + int(m[2] or '0', 16))),
                f'tail referenced: {line}')
    if merged:
        print('Already one 0x834-byte function. No DSD relocation targets the epilogue.', file=sys.stderr)
        return
    print('No DSD relocation targets the tail. Keep split unless reviewed.', file=sys.stderr)
    if not merge:
        return
    require((head.name, tail.name) == ('func_0200b714', 'func_0200bf40'), 'symbol names changed')
    edits = {
        SYMS: [(head.line + '\n' + tail.line, head.line.replace('0x82c', '0x834'))],
        ROOT / 'src/carve/g_0200b1c8.cpp': [
            ('void func_0200bf40(void);\n', ''),
            ('    b _L200b728\n}\n// rom: 0x200bf40 __cweh_ExecuteCleanupActions_tail\n'
             'extern "C" asm void func_0200bf40(void)\n{\n', '    b _L200b728\n')],
        ROOT / 'docs/decomp/jump_tables.tsv': [('func_0200b714\t0x0200b714\t0x082c\t',
                                                'func_0200b714\t0x0200b714\t0x0834\t')],
    }
    ledger = ROOT / 'docs/decomp/r13_sdk.tsv'
    rows = ledger.read_text().splitlines(True)
    pair = ''.join(row for row in rows if row.startswith(('0x0200b714\t', '0x0200bf40\t')))
    require(pair.count('\tMATCH\t') == 2 and pair.startswith('0x0200b714\t__cweh_ExecuteCleanupActions\t2092\t')
            and '\n0x0200bf40\t__cweh_ExecuteCleanupActions_tail\t8\t' in pair, 'unexpected SDK ledger rows')
    edits[ledger] = [(pair, '0x0200b714\t__cweh_ExecuteCleanupActions\t2100\tarm\tUNVERIFIED\t'
                      'src/carve/g_0200b1c8.cpp\tmerged asm; verify both original spans before claiming MATCH\n')]
    for path, replacements in edits.items():
        before = after = path.read_text()
        for old, new in replacements:
            require(after.count(old) == 1, f'stale or ambiguous input: {path}')
            after = after.replace(old, new)
        yield from patch(path, before, after)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    action = parser.add_mutually_exclusive_group()
    action.add_argument('--rename', nargs=3, metavar=('ADDRESS', 'OLD', 'NEW'), help='review a symbol and its references')
    action.add_argument('--vtable', nargs=2, metavar=('HEADER', 'CLASS'), help='name a confirmed table and its +8 address point')
    action.add_argument('--merge-cleanup', action='store_true', help='propose joining the two cleanup asm blocks')
    args = parser.parse_args()
    try:
        syms = parse_syms(SYMS)
        if args.rename:
            addr, old, new = args.rename
            sym = symbol(syms, int(addr, 0))
            require(sym.name == old, f'expected {old}, found {sym.name}')
            diff = renames(syms, [(sym, new)])
        elif args.vtable:
            diff = vtable(syms, int(args.vtable[0], 0), args.vtable[1])
        else:
            diff = cleanup(syms, args.merge_cleanup)
        # Never emit a partial patch if a later file fails a precondition.
        sys.stdout.write(''.join(diff))
    except (ValueError, OSError) as error:
        parser.error(str(error))


if __name__ == '__main__':
    main()
