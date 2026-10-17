#!/usr/bin/env python3
"""Find functions that dispatch through a computed jump table.

    python3 tools/find_switches.py            # all sites, grouped, with match status
    python3 tools/find_switches.py --unmatched # only functions with no MATCH claim yet
    python3 tools/find_switches.py --detail 0x020227b4

Why this matters: a function that dispatches through `add pc, pc, rN, lsl #2` (or
`ldr pc, [pc, rN, lsl #2]`) cannot be matched from source alone, because the jump table has to exist
in the translation unit as a C array or the literal pool differs. So these functions stay unmatched
no matter how good the C is, and the fix is to emit the table, not to keep permuting the body.

The ARM encodings (data-processing ADD with Rd=Rn=PC and an lsl #2 operand, and the LDR form) are
matched on the low 28 bits so the condition field is ignored - the compiler emits these under
several conditions (`addls`, `addcs`, ...). Both are Thumb-mode-free: only ARM functions are reported.
"""
import argparse
import bisect
import collections
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE = 0x02004000
TEXT = (0x02004800, 0x020C8DE0)
MASK = 0x0FFFF0FF
ADD_PC = 0x008FF000   # add<cond> pc, pc, rN, lsl #2
LDR_PC = 0x079F10A0   # ldr<cond> pc, [pc, rN, lsl #2]


def arm9():
    return (ROOT / 'extract/arm9/arm9.bin').read_bytes()


def functions():
    out = []
    for line in (ROOT / 'dsd/arm9/symbols.txt').read_text().splitlines():
        m = re.match(r'(\S+) kind:function\((arm|thumb),size=(0x[0-9a-f]+)\) addr:(0x[0-9a-f]+)',
                     line)
        if m:
            out.append((int(m[4], 16), int(m[3], 16), m[1], m[2]))
    return sorted(out)


def claimed():
    out = set()
    for tsv in (ROOT / 'docs/decomp').glob('*.tsv'):
        for line in tsv.read_text().splitlines():
            f = line.split('\t')
            if f and f[0].startswith('0x') and len(f) > 4 and f[4] == 'MATCH':
                out.add(int(f[0], 16))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--unmatched', action='store_true', help='only functions with no MATCH claim')
    ap.add_argument('--detail', type=lambda s: int(s, 16), help='show the sites inside one function')
    a = ap.parse_args()
    data, (ts, te) = arm9(), TEXT
    funcs = functions()
    addrs = [f[0] for f in funcs]

    def fn_of(addr):
        i = bisect.bisect_right(addrs, addr) - 1
        return funcs[i] if i >= 0 and addrs[i] <= addr < addrs[i] + funcs[i][1] else None

    sites = []
    for off in range(0, len(data) - 4, 4):
        addr = BASE + off
        if not ts <= addr < te:
            continue
        m = struct.unpack_from('<I', data, off)[0] & MASK
        if m == ADD_PC:
            sites.append((addr, 'add'))
        elif m == LDR_PC:
            sites.append((addr, 'ldr'))

    if a.detail is not None:
        f = fn_of(a.detail)
        if not f or f[0] != a.detail:
            print(f'0x{a.detail:08x} is not a function start')
            return 1
        end = f[0] + f[1]
        here = next((sa for sa, _ in sites if f[0] <= sa < end), None)
        arms = 0
        if here is not None:          # the table starts at site+8, not at the function start
            for k in range(2, 66):
                q = here + 4 * k
                if q >= end:
                    break
                v = struct.unpack_from('<I', data, q - BASE)[0]
                if ((v & 0xFF000000) == 0xEA000000 or (v & 0x0FFF8000) == 0x08BD8000
                        or v == 0xE12FFF1E):
                    arms += 1
                else:
                    break
        print(f'{f[2]} 0x{f[0]:08x} size 0x{f[1]:x} ({f[3]})')
        for addr, kind in sites:
            if f[0] <= addr < end:
                w = struct.unpack_from('<I', data, addr - BASE)[0]
                # the table address is PC+8+offset at the following literal slot; print raw words
                print(f'  site 0x{addr:08x} {kind}  insn=0x{w:08x}')
        # The table proper starts at site+8: site+4 holds the out-of-range default arm, so
        # printing from site+4 makes every entry look one slot early.
        print('  table entries (from site+8; site+4 is the out-of-range default arm):')
        for addr, kind in sites:
            if f[0] <= addr < end:
                for k in range(2, 2 + arms):
                    q = addr + 4 * k
                    if q < end:
                        v = struct.unpack_from('<I', data, q - BASE)[0]
                        form = ('b' if (v & 0xFF000000) == 0xEA000000
                                else 'pop (empty case)' if (v & 0x0FFF8000) == 0x08BD8000
                                else 'bx lr (empty case, leaf)' if v == 0xE12FFF1E else '?')
                        print(f'    0x{q:08x}: 0x{v:08x}  {form}')
                break
        return 0

    by_fn = collections.defaultdict(list)
    for addr, kind in sites:
        f = fn_of(addr)
        if f and f[3] == 'arm':
            by_fn[f[0]].append((addr, kind))
    cl = claimed()
    un = sorted(a for a in by_fn if a not in cl)
    if a.unmatched:
        by_fn = {k: v for k, v in by_fn.items() if k in un}
        un = sorted(by_fn)
    size = {f[0]: f[1] for f in funcs}
    name = {f[0]: f[2] for f in funcs}
    total = sum(size[x] for x in un)
    print(f'{len(sites)} dispatch site(s) in {len(by_fn)} ARM function(s); '
          f'{len(un)} without a MATCH claim, holding {total} bytes of code')
    for addr in sorted(un, key=lambda x: -size[x]):
        kinds = sorted({k for _, k in by_fn[addr]})
        print(f'  0x{addr:08x} {name[addr]:28} 0x{size[addr]:5x} B  '
              f'{len(by_fn[addr])} site(s) {"/".join(kinds)}')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
