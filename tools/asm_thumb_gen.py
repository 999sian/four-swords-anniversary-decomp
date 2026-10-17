#!/usr/bin/env python3
"""Scratch: render a ROM Thumb function as an mwcc `asm` body (for `#pragma thumb on`).

mwcc's Thumb assembler takes the UNSUFFIXED mnemonics (add/sub/mov/lsl...) and picks the
16-bit flag-setting encoding; `adds`/`lsls` are rejected. Code is found by recursive
descent from the entry plus every dsd symbol / reloc target inside the extent; every other
byte is emitted verbatim (`dcd` for aligned words as raw values, like asm_void_gen --dcd;
else `dcb`).

usage: asm_thumb_gen.py 0xADDR [Name] [--code=0xA,0xB]   -> prints `// rom:` + asm block
  --code: the real code starts (e.g. table-only handler entries) seeded INSTEAD of 0xADDR, for a
          dsd entry that starts on literal-pool words
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from codegen_matrix import rom_func  # noqa: E402
from asm_void_gen import name_for, _ADDRS, _NAMES  # noqa: E402
import capstone  # noqa: E402

RELOCS = {}
for l in (ROOT / 'dsd/arm9/relocs.txt').read_text().splitlines():
    m = re.match(r'from:(0x[0-9a-f]+) kind:(\w+) to:(0x[0-9a-f]+)', l)
    if m:
        RELOCS[int(m[1], 16)] = (m[2], int(m[3], 16))

REGS = {'sb': 'r9', 'sl': 'r10', 'fp': 'r11', 'ip': 'r12'}
SFLAG = {'adds', 'subs', 'movs', 'lsls', 'lsrs', 'asrs', 'rors', 'ands', 'orrs', 'eors',
         'bics', 'mvns', 'muls', 'negs', 'adcs', 'sbcs'}
COND = ('eq', 'ne', 'hs', 'lo', 'cs', 'cc', 'mi', 'pl', 'vs', 'vc', 'hi', 'ls', 'ge',
        'lt', 'gt', 'le')


def regs(s):
    for a, b in REGS.items():
        s = re.sub(rf'\b{a}\b', b, s)
    return s


def sym_or_off(t):
    n = name_for(t)
    if n:
        return n
    import bisect
    i = bisect.bisect_right(_ADDRS, t) - 1
    return f'{_NAMES[i]}+{t - _ADDRS[i]:#x}'


def render(addr, name, size=None, code=None):
    data, thumb = rom_func(addr, size)
    assert thumb or size, 'not thumb'  # size-0 dsd entries carry no mode
    end = addr + len(data)
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)

    def one(a):
        return next(md.disasm(data[a - addr:a - addr + 4], a, 1), None)

    seeds = list(code or [addr]) + [a for a in _ADDRS if addr < a < end]
    seeds += [t & ~1 for f, (k, t) in RELOCS.items()
              if addr < (t & ~1) < end and (k != 'load' or t & 1)]
    code, pool, labels = {}, set(), set()
    stack = list(seeds)
    while stack:
        a = stack.pop()
        while addr <= a < end and a not in code and not any(p <= a < p + 4 for p in pool):
            i = one(a)
            if i is None or a + i.size > end:
                break
            code[a] = i
            m, o = i.mnemonic, i.op_str
            if '[pc' in o:
                pa = ((a + 4) & ~3) + int(re.search(r'#(0x[0-9a-f]+|\d+)\]', o)[1], 0)
                pool.add(pa)
            if m in ('bl', 'blx') and o.startswith('#') and addr <= int(o[1:], 16) < end:
                labels.add(int(o[1:], 16))
                stack.append(int(o[1:], 16))
            if (m == 'b' or m[1:] in COND) and o.startswith('#'):
                t = int(o[1:], 16)
                if addr <= t < end:
                    labels.add(t)
                    stack.append(t)
                if m == 'b':
                    break
            if m in ('bx', 'pop') and ('pc' in o or m == 'bx'):
                break
            if m == 'mov' and o.startswith('pc'):
                break
            a += i.size
    for a in labels:
        if a not in code:
            raise SystemExit(f'{name}: label {a:#x} not on decoded code')
    out = [f'// rom: {addr:#010x} {name}', f'asm void {name}(void)', '{']
    a = addr
    while a < end:
        if a in labels:
            out.append(f'_L{a:x}:')
        if a in code:
            i = code[a]
            out.append('    ' + insn(i, addr, end, data))
            a += i.size
            continue
        if a % 4 == 0 and a + 4 <= end and not any(b in code for b in range(a, a + 4)):
            w = int.from_bytes(data[a - addr:a - addr + 4], 'little')
            out.append(f'    dcd {w:#x}')  # raw, as asm_void_gen --dcd
            a += 4
            continue
        out.append(f'    dcb {data[a - addr]:#x}')
        a += 1
    out.append('}')
    return '\n'.join(out)


def insn(i, addr, end, data):
    m, o = i.mnemonic, regs(i.op_str)
    if m.startswith('b') and (m in ('b', 'bl', 'blx') or m[1:] in COND) and o.startswith('#'):
        t = int(o[1:], 16)
        if m in ('bl', 'blx') and not addr <= t < end:
            # mwcc only emits `bl`; a ROM `blx` is masked only where relocs.txt lists it
            if name_for(t) and (m == 'bl' or i.address in RELOCS):
                return f'bl {name_for(t)}'
            # no symbol at the target: mwcc rejects `bl sym+off`, keep the ROM encoding
            b = data[i.address - addr:i.address - addr + 4]
            return '\n    '.join(f'dcb {x:#x}' for x in b) + f'  // {m} {t:#x}'
        if addr <= t < end:
            return f'{"bl" if m == "blx" else m} _L{t:x}'
        if m != 'b':
            # mwcc rejects a conditional branch to a label outside the asm body ("illegal
            # operand"): keep the ROM halfword
            b = data[i.address - addr:i.address - addr + 2]
            return '\n    '.join(f'dcb {x:#x}' for x in b) + f'  // {m} {sym_or_off(t)}'
        return f'{m} {sym_or_off(t)}'
    ops = [x.strip() for x in o.split(',')] if '{' not in o else None
    if m == 'movs' and ops and len(ops) == 2 and not ops[1].startswith('#'):
        return f'lsl {ops[0]}, {ops[1]}, #0'
    if m == 'muls' and ops and len(ops) == 3 and ops[0] == ops[2]:
        return f'mul {ops[0]}, {ops[1]}'
    if m == 'negs' or m == 'rsbs':
        return f'neg {ops[0]}, {ops[1]}'
    if m in SFLAG:
        m = m[:-1]
    if m == 'stm':
        m = 'stmia'
    if m == 'ldm':
        m = 'ldmia'
    if m == 'svc':
        return f'swi {o.lstrip("#")}'
    return f'{m} {o}'.strip()


if __name__ == '__main__':
    code = [int(x, 0) for o in sys.argv[1:] if o.startswith('--code=') for x in o[7:].split(',')]
    argv = [o for o in sys.argv[1:] if not o.startswith('--code=')]
    a = int(argv[0], 0)
    print(render(a, argv[1] if len(argv) > 1 else name_for(a) or f'func_{a:08x}', code=code))
