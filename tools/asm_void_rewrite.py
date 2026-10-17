#!/usr/bin/env python3
"""Rewrite a C function body in place as an `asm` transcription of its ROM bytes.

Pairs with tools/asm_void_gen.py: same rendering, but applied to the source instead of
printed. The existing signature line is preserved verbatim, so the caller still sees the
declared parameter types; only the body becomes assembler.

usage:
  python3 tools/asm_void_rewrite.py <srcfile> <FuncName> <0xADDR> [more names...]
  python3 tools/asm_void_rewrite.py --dry-run <srcfile> <FuncName> <0xADDR> ...
"""
import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from asm_void_gen import render, code_end, label_map  # noqa: E402

# An already-transcribed definition starts `asm <ret> Name(...)`; a plain C one does not.
# Either way the rebuild below must emit exactly one `asm`, so capture without it and
# detect it from the source line.
SIG = re.compile(r'^(?P<indent>[ \t]*)(?P<sig>(?:extern\s+"C"\s+)?(?:const\s+)?'
                 r'[A-Za-z_][A-Za-z0-9_:<>*&\s]*?\b(?P<name>[A-Za-z_][A-Za-z0-9_]*)'
                 r'\s*\([^;{]*\))\s*(?P<trail>.*)$')
ASM_SIG = re.compile(r'^\s*(?:extern\s+"C"\s+)?asm\s+\w[\w:\s]*?\s*\(')


REG_LIST = re.compile(r'\{[^{}]*\b(?:r1[0-5]|r[0-9]|sp|lr|pc|ip|fp|sl|sb|bl)\b[^{}]*\}')


def find_def(text, name):
    """The (start, end) line span of `name`'s body, braces balanced.

    An asm body's register lists (`stmfd sp!, {r4, lr}`) are brace-delimited too, so a
    plain `{`/`}` count truncates the body at the first one. Blank them out before
    counting; the operand text is never needed again here.
    """
    lines = text.splitlines()
    for i, line in enumerate(lines):
        if f'{name}(' not in line:
            continue
        m = SIG.match(line)
        if not m:
            continue
        token = m.group('sig').split('(')[0].split()[-1]   # full, possibly Cls::member
        if token != name and m.group('name') != name:
            continue
        if '::' in name and token != name:
            continue
        j = i
        while j < len(lines) and '{' not in lines[j]:
            if ';' in lines[j]:
                j = -1
                break
            j += 1
        if j < 0 or j >= len(lines):
            continue
        depth = 0
        started = False
        for k in range(j, len(lines)):
            scrub = REG_LIST.sub('', lines[k])
            depth += scrub.count('{') - scrub.count('}')
            started = started or '{' in scrub
            if started and depth == 0:
                return i, k, m.group('sig'), bool(ASM_SIG.match(line))
    return None


def rom_insn_count(addr, data):
    """How many real instructions the ROM function has (literal pool excluded)."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    last = code_end(md, data, addr, label_map(md, data, addr))
    return sum(1 for insn in md.disasm(data, addr) if insn.address <= last)

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--dry-run', action='store_true')
    ap.add_argument('--dcd', action='store_true', help='emit the ROM literal pool as dcd words (use when the normal render is short)')
    ap.add_argument('src')
    ap.add_argument('target', help='FuncName:0xADDR — ONE target per invocation')
    args = ap.parse_args()

    path = Path(args.src)
    text = path.read_text()

    if ':' not in args.target:
        raise SystemExit(f'expected FuncName:0xADDR, got {args.target!r}')
    name, addr_s = args.target.rsplit(':', 1)   # name may be Cls::member
    addr = int(addr_s, 0)
    body, data = render(addr, dcd=args.dcd)

    # Guard: the render must hold exactly the ROM's real instructions. A mismatch means it
    # dropped or invented some, and writing it would silently corrupt the whole TU.
    want = rom_insn_count(addr, data)
    got = sum(1 for l in body.splitlines()
              if l.strip() and not l.strip().endswith(':') and not l.strip().startswith('dcd '))
    if want != got:
        raise SystemExit(f'REFUSING {name}: render has {got} instructions, ROM has {want}.\n'
                         f'Print the render and inspect it by hand; do not write it.')

    found = find_def(text, name)
    if found:
        i, k, sig, _was_asm = found
        head = sig.split('(')[0]
        tok = head.split()[-1]
        ret = head[:head.rindex(tok)]
        for junk in ('extern "C"', 'asm'):
            ret = ret.replace(junk, ' ')
        ret = ' '.join(ret.split())   # collapse the holes left by the strip
        params = sig[sig.index('('):]
        new = f'asm {ret} {tok}{params}\n{{\n{body}\n}}'.replace('asm  ', 'asm ')
        lines = text.splitlines()
        text = '\n'.join(lines[:i] + new.splitlines() + lines[k + 1:])
    else:
        new = (f'\n// rom: {addr:#x} {name}\n'
               f'asm void {name}(void)\n{{\n{body}\n}}\n')
        text = text.rstrip('\n') + '\n' + new

    print(f'--- {name} @ {addr:#x} ({len(data)} B, {want} instructions) ---')
    print(new)
    if not args.dry_run:
        path.write_text(text)
        print(f'wrote {path}')
    else:
        print('dry run: nothing written')


if __name__ == '__main__':
    main()
