#!/usr/bin/env python3
"""Generate an mwcc `asm` function transcription of a ROM function.

The C++ frontend will not emit some of the ROM's shapes (paired block stores, loads into
PC, contiguous-register copies) at any source spelling, so those rows are closed by
transcribing the ROM directly. This reads the ROM bytes, disassembles them, rewrites the
mnemonics into the forms mwcc's assembler accepts, and prints a paste-ready `asm` block.

usage: python3 tools/asm_void_gen.py 0x02016af4 [0x02018dec ...]

Reference: the accepted-mnemonic table below was probed against every installed mwcc
version; see the managed skill mwcc-arm9-asm-void-matching.
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from codegen_matrix import rom_func  # noqa: E402

import capstone  # noqa: E402

# Conditions mwcc writes at the END of the base mnemonic.
CONDS = ('eq', 'ne', 'cs', 'hs', 'cc', 'lo', 'mi', 'pl', 'vs', 'vc',
         'hi', 'ls', 'ge', 'lt', 'gt', 'le', 'al')

# Ghidra/objdump -> mwcc for the block load/store forms. mwcc wants ldm<cond><fd|ia>.
BLOCK = {'ldmia': 'ldmia', 'ldmfd': 'ldmfd', 'ldmdb': 'ldmdb', 'ldmib': 'ldmib'}
for _c in CONDS:
    BLOCK[f'ldm{_c}'] = f'ldm{_c}ia'
    BLOCK[f'ldm{_c}a'] = f'ldm{_c}ia'
    BLOCK[f'ldm{_c}ia'] = f'ldm{_c}ia'
    BLOCK[f'ldm{_c}f'] = f'ldm{_c}fd'
    BLOCK[f'ldm{_c}fd'] = f'ldm{_c}fd'
    BLOCK[f'ldm{_c}d'] = f'ldm{_c}fd'
    BLOCK[f'ldm{_c}db'] = f'ldm{_c}fd'
    BLOCK[f'stm{_c}'] = f'stm{_c}ia'
    BLOCK[f'stm{_c}a'] = f'stm{_c}ia'
    BLOCK[f'stm{_c}ia'] = f'stm{_c}ia'
    BLOCK[f'stm{_c}f'] = f'stm{_c}fd'
    BLOCK[f'stm{_c}fd'] = f'stm{_c}fd'
    BLOCK[f'stm{_c}d'] = f'stm{_c}fd'
    BLOCK[f'stm{_c}db'] = f'stm{_c}fd'
    # load/store byte and halfword: mwcc puts the condition before the size letter.
    for _size in ('b', 'h'):
        for _form in (f'ldr{_c}{_size}', f'str{_c}{_size}'):
            _base = _form[:3]  # ldr / str
            BLOCK[_form] = f'{_base}{_c}{_size}'
        for _form in (f'ldrs{_c}b', f'ldrsh{_c}', f'ldrbt{_c}', f'ldrbt{_c}'):
            pass
    BLOCK[f'ldrs{_c}b'] = f'ldr{_c}sb'
    BLOCK[f'ldrsb{_c}'] = f'ldr{_c}sb'
    BLOCK[f'strb{_c}'] = f'str{_c}b'
    BLOCK[f'ldrb{_c}'] = f'ldr{_c}b'
    BLOCK[f'strh{_c}'] = f'str{_c}h'
    BLOCK[f'ldrh{_c}'] = f'ldr{_c}h'
    BLOCK[f'ldrsh{_c}'] = f'ldr{_c}sh'
    BLOCK[f'ldrsb{_c}'] = f'ldr{_c}sb'
    BLOCK[f'ldrsh{_c}'] = f'ldr{_c}sh'
    BLOCK[f'ldrsh{_c}'] = f'ldr{_c}sh'
    BLOCK[f'ldr{_c}sb'] = f'ldr{_c}sb'

# capstone prints push/pop for the stmfd/ldmia idioms; mwcc's assembler takes only the
# block form, with the condition between `ldm` and the mode letter.
# mwcc's assembler has no bare shift mnemonics; the ARM shifted-register form is spelled
# `mov rd, rn, lsl #n` (identical encoding).
SHIFTS = {'lsl': 'lsl', 'lsr': 'lsr', 'asr': 'asr', 'ror': 'ror'}

REGS = r'(?:r(?:1[0-5]|[0-9])|sp|lr|pc|ip|fp|sl|sb|bl)'

# A literal-pool word decodes as an ARM instruction but is data. Exactly two shapes show
# up in this ROM: the data-processing `and...` form with two immediates, and a halfword/
# doubleword store with a negative pre-decrement offset. Keep this predicate TIGHT: a
# broader match silently drops real loads and stores (it ate `ldr r1, [r1]` and
# `str r2, [sp]` once already).
# The last instruction that returns control to the caller. Everything after it in the ROM
# function is literal-pool data, so its address is the structural cut-off.
RETURN_TO_PC = re.compile(
    r'bx(?:' + '|'.join(CONDS) + r')?\s+(?:lr|pc|ip|r\d+)'
    # capstone prints the push/pop idiom with no base at all: `pop {r3, r4, r5, pc}`.
    r'|(?:ldm|pop)(?:' + '|'.join(CONDS) + r')?(?:ia|db|fd|ib)?'
    r'\s*(?:sp!\s*,)?\s*\{[^}]*\bpc\b[^}]*\}')

SUBS_PC = re.compile(r'(?:subs|movs)\w*\s+pc,')
UNCOND_RET = re.compile(r'bx\s+(?:lr|pc|ip|r\d+)|(?:ldm|pop)(?:ia|db|fd|ib|da|ea|ed|fa)?\s*(?:sp!\s*,)?\s*\{[^}]*\bpc\b[^}]*\}')


def is_terminator(insn):
    """Control never falls through this instruction: an unconditional return, an unconditional
    `b`, or an exception return. (Conditional returns fall through, so they are not.)"""
    text = insn.mnemonic + ' ' + insn.op_str
    return bool(UNCOND_RET.fullmatch(text) or insn.mnemonic == 'b' or SUBS_PC.match(text))


PC_LDR = re.compile(r'ldr\w*\s+\w+,\s*\[pc(?:,\s*#(-?)(0x[0-9a-f]+|\d+))?\]')


def pool_slots(md, data, addr):
    """Addresses of the words the function loads with a pc-relative `ldr rX, [pc, #n]`."""
    slots = set()
    for insn in md.disasm(data, addr):
        m = PC_LDR.fullmatch(insn.mnemonic + ' ' + insn.op_str)
        if m:
            off = int(m.group(2), 0) if m.group(2) else 0
            slots.add(insn.address + 8 + (-off if m.group(1) else off))
    return slots


def code_end(md, data, addr, labels=None):
    """Address of the last real instruction; the trailing literal pool is everything after it.

    The pool is the maximal run of words at the END of the function that code loads through a
    pc-relative `ldr` (or that decode as the telltale pool shapes). Structural cues (a return, a
    branch) are NOT used: a body may contain dead code after an infinite loop, a jump table of
    `b` entries with no labels, or a pool word that happens to decode as `b`.
    """
    slots = pool_slots(md, data, addr)
    insns = {i.address: i for i in md.disasm(data, addr)}
    a = addr + len(data) - 4
    while a >= addr:
        i = insns.get(a)
        if a in slots or i is None or POOL_WORD.fullmatch(i.mnemonic + ' ' + i.op_str):
            a -= 4
        else:
            break
    return a


POOL_WORD = re.compile('|'.join((
    r'\w+\s+' + REGS + r',\s*' + REGS + r',\s*#\d+,\s*#\d+',            # andseq rX, rY, #a, #b
    r'str\w*\s+' + REGS + r',\s*\[' + REGS + r',\s*#-\w+\]',            # streq rX, [rY, #-k]
    r'str\w*\s+' + REGS + r',\s*\[' + REGS + r'\],\s*#-\w+\]?',         # streq rX, [rY], #-k
    r'str\w*\s+' + REGS + r',\s*' + REGS + r',\s*\[' + REGS + r'\],\s*-' + REGS,  # strdeq
)))

# mwcc's assembler rejects `fp` and `sl` as operands (`undefined identifier 'fp'`),
# while `sb`, `lr`, `ip`, `sp`, `pc` are fine. Canonicalise the two it refuses.
REG_CANON = {'fp': 'r11', 'sl': 'r10'}


def canon_regs(s):
    for alias, real in REG_CANON.items():
        s = re.sub(rf'\b{alias}\b', real, s)
    return s

# mwcc's assembler takes branch targets as labels, never as `#0x...` addresses.
def label_map(md, data, addr):
    """Every address a branch inside the function targets -> a label name."""
    labels = {}
    for insn in md.disasm(data, addr):
        for grp in re.findall(r'#(0x[0-9a-f]+|[0-9a-f]+)', insn.op_str):
            t = int(grp, 16)
            if addr <= t < addr + len(data):
                labels[t] = f'_L{t:x}'
    return labels

# A bare `ldm rn, {..}` / `stm rn, {..}` (no mode letter) is a parse error in mwcc. ARM's
# default for these is increment-after (IA), which is what a post-indexed write wants.
BLOCK['ldm'] = 'ldmia'
BLOCK['stm'] = 'stmia'
BLOCK['ldm'] = 'ldmia'
BLOCK['stm'] = 'stmia'
BLOCK['push'] = 'stmfd'
BLOCK['pop'] = 'ldmia'
for _c in CONDS:
    BLOCK[f'pop{_c}'] = f'ldm{_c}fd'


# mnemonics mwcc's assembler rejects outright: leave the comment for a human to resolve.
UNSUPPORTED = ('mls', 'movw', 'movt', 'ldrd', 'strd', 'bkpt', 'smlawb', 'smlawt', 'smuad',
               'smusd', 'usad8', 'qadd', 'qsub', 'sxtab', 'sxtah', 'uxtab', 'uxtah',
               'srsda', 'setend', 'nop')


def symbol_map():
    """ROM address -> dsd symbol name, for resolving `bl` and literal-pool words."""
    import bisect
    dsd = Path(__file__).resolve().parent.parent / 'dsd'
    pairs = []
    # arm9 and arm9i ranges are disjoint, and arm9i code calls into arm9: resolve against both.
    for path in (dsd / 'arm9' / 'symbols.txt', dsd / 'arm9i_full' / 'autoload_0' / 'symbols.txt'):
        if not path.exists():
            continue
        for line in path.read_text().splitlines():
            m = re.search(r'\b(\S+) kind:\S+.*addr:(0x[0-9a-f]+)', line)
            if m:
                pairs.append((int(m.group(2), 16), m.group(1)))
    pairs.sort()
    return [p[0] for p in pairs], [p[1] for p in pairs]


_ADDRS, _NAMES = symbol_map()


def name_for(word):
    if _ADDRS:
        import bisect
        i = bisect.bisect_left(_ADDRS, word)
        if i < len(_ADDRS) and _ADDRS[i] == word:
            return _NAMES[i]
    return None


def pool_symbol(data, pc_off):
    """The word a pc-relative literal load points at, as a hex constant."""
    if pc_off + 4 > len(data):
        return None
    return int.from_bytes(data[pc_off:pc_off + 4], 'little')


def render(addr, size=None, literal_base=None, dcd=False):
    data, thumb = rom_func(addr, size)
    if thumb:
        raise SystemExit(f'{addr:#x} is thumb; this only handles ARM')
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    md.detail = False
    labels = label_map(md, data, addr)
    # Cut the literal pool structurally: everything past the LAST return-to-PC is data.
    # Default to the end of the function so a return-less body is not emptied out.
    last_return = code_end(md, data, addr, labels)
    lines = []
    for insn in md.disasm(data, addr):
        if insn.address in labels:
            lines.append(labels[insn.address] + ':')
        mnem, ops = insn.mnemonic, insn.op_str
        if mnem.startswith(('push', 'pop')):
            # capstone drops the base; mwcc's block form needs it spelled out.
            ops = f'sp!, {ops}'
        mnem = BLOCK.get(mnem, mnem)
        # mwcc has no bare shift mnemonic, conditioned or not. Both forms become
        # `mov[cond] rd, rn, <shift> <amount>`, which assembles to the same encoding.
        mshift = re.fullmatch(
            r'(lsl|lsr|asr|ror)(s?)(' + '|'.join(CONDS) + r')?'
            r'\s+(\w+),\s*(\w+),\s*(#\w+|\w+)', f'{mnem} {ops}')
        if mshift and mshift.group(1) in SHIFTS:
            text = (f'mov{mshift.group(3) or ""}{mshift.group(2)} {mshift.group(4)}, '
                    f'{mshift.group(5)}, {mshift.group(1)} {mshift.group(6)}')
        else:
            text = f'{mnem} {ops}'.strip()
        # likewise no bare `rrx`: `rrx[s][cond] rd, rn` is `mov[cond][s] rd, rn, rrx`.
        mrrx = re.fullmatch(r'rrx(s?)(' + '|'.join(CONDS) + r')?\s+(\w+),\s*(\w+)', text)
        if mrrx:
            text = f'mov{mrrx.group(2) or ""}{mrrx.group(1)} {mrrx.group(3)}, {mrrx.group(4)}, rrx'
        # capstone writes a flag-setting conditional data-processing op as <op>s<cond>
        # (`subsge`); mwcc's assembler wants <op><cond>s (`subges`). One rule for all of them.
        text = re.sub(
            r'^(and|eor|sub|rsb|add|adc|sbc|rsc|orr|bic|mov|mvn|mul|mla)s('
            + '|'.join(CONDS) + r')(?=\s)', r'\1\2s', text)
        # capstone puts the addressing mode BEFORE the condition (`stmibeq`, `ldmdane`); mwcc
        # wants the condition first (`stmeqib`, `ldmnedb`... via the ia/ib/da/db suffix).
        text = re.sub(r'^(ldm|stm)(ib|da|db|ia)(' + '|'.join(CONDS) + r')(?=\s)',
                      r'\1\3\2', text)
        text = re.sub(r'\b(apsr|apsr_nzcvq)\b', 'cpsr', text)   # mwcc names it cpsr
        text = canon_regs(text)
        if re.match(r'm(?:cr|rc)\s', text):
            # mwcc takes every coprocessor immediate bare: `mcr p15, 0, r0, c7, c0, 0`.
            # A `#` on any of them is a parse error, so drop them all on this instruction.
            text = re.sub(r'#(?=\s*\w+,?\s*$)', '', text)
            text = re.sub(r'#(\w+)', r'\1', text)
        note = ''
        if mnem.split('.')[0] in UNSUPPORTED:
            note = '  // UNSUPPORTED by mwcc - hand-fix'
        # pc-relative literal loads: mwcc wants `ldr[cond] rX, =SYM`, not a bare pool
        # address. Both `ldr rX, [0xADDR]` and `ldr rX, [pc, #n]` spellings occur.
        m = re.fullmatch(r'ldr(' + '|'.join(CONDS) + r')?\s+(\w+),\s*'
                         r'\[(0x[0-9a-f]+|\d+)\]', text)
        if m is None:
            m = re.fullmatch(r'ldr(' + '|'.join(CONDS) + r')?\s+(\w+),\s*\[pc,\s*#(0x[0-9a-f]+|\d+)\]',
                             text)
            if m:
                pc = insn.address + 8 + int(m.group(3), 0)
                m = re.fullmatch(r'ldr(\w*)\s+(\w+),\s*\[(0x[0-9a-f]+)\]',
                                 f'ldr{m.group(1) or ""} {m.group(2)}, [0x{pc:x}]')
        if dcd and m is None:
            m3 = re.fullmatch(r'ldr(' + '|'.join(CONDS) + r')?\s+(\w+),\s*\[pc,\s*#(0x[0-9a-f]+|\d+)\]', text)
            if m3:
                pass   # already in the form mwcc takes verbatim
        if m and dcd:
            tgt = int(m.group(3), 0)
            text = f'ldr{m.group(1) or ""} {m.group(2)}, [pc, #{tgt - insn.address - 8:#x}]'
        if m and not dcd:
            word = pool_symbol(data, int(m.group(3), 0) - addr)
            if word is not None:
                sym = name_for(word)
                text = f'ldr{m.group(1) or ""} {m.group(2)}, ={sym if sym else format(word, "#x")}'
        # branch-to-subroutine: resolve to the dsd symbol when one exists. `bl` may carry a
        # condition (`bleq`, `blls`, ...); only the register form `blx rN` is unspellable.
        m = re.fullmatch(r'(bl|blx)(' + '|'.join(CONDS) + r')?\s*#?(0x[0-9a-f]+)', text)
        if m:
            sym = name_for(int(m.group(3), 0))
            if sym:
                # `blx <sym>` ICEs mwcc's register allocator, so emit `bl <sym>`. That is not a
                # loss: mwccarm only ever emits `bl`, and mwldarm rewrites it to `blx` at an
                # ARM->Thumb call site. verify_matches/verify_strict mask exactly those
                # sites (dsd relocs.txt kind arm_call_thumb), so `bl` in the object against
                # `blx` in the ROM is the EXPECTED, passing state - the same way the
                # existing 2,500+ interworking calls verify. `blx <reg>` is different: it
                # assembles as-is and is left alone.
                text = f'bl{m.group(2) or ""} {sym}'
        # Any remaining absolute branch: an in-function target becomes a local label, an
        # out-of-function target becomes its dsd symbol. mwcc accepts neither `#0x...`.
        m = re.fullmatch(r'(b\w*|blx?)\s*#?(0x[0-9a-f]+)', text)
        if m:
            tgt = int(m.group(2), 0)
            if tgt in labels:
                text = f'{m.group(1)} {labels[tgt]}'
            else:
                # An out-of-function target dsd has no symbol for (e.g. 0x01ff8020, outside
                # the ARM9 symbol table). Name it the way the project already does so
                # asm_fix_decls can declare it, instead of leaving a `#0x...` mwcc rejects.
                sym = name_for(tgt) or f'func_{tgt:08x}'
                text = f'{m.group(1)} {sym}'
        # Literal-pool words: mwcc emits its own pool, so a decoded pool word must go.
        # Decide structurally, not by mnemonic shape — pattern-matching the mnemonic ate
        # real loads and stores once already, and missed `andeq r0,r0,r0,lsl #8`.
        if insn.address > last_return and insn.address not in labels:
            continue
        lines.append(f'    {text}{note}')
    if dcd:
        # Emit the ROM's literal pool verbatim. mwcc merges identical `=const` slots, which
        # leaves a function 4 bytes short wherever the ROM keeps the same value twice.
        pool_start = last_return + 4
        for off in range(pool_start - addr, len(data) - len(data) % 4, 4):
            lines.append(f'    dcd {int.from_bytes(data[off:off + 4], "little"):#x}')
    return '\n'.join(lines), data


def main():
    import argparse
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--size', type=int, default=None,
                    help='byte count, for addresses dsd/symbols.txt does not list')
    ap.add_argument('--dcd', action='store_true', help='emit the ROM literal pool as dcd words')
    ap.add_argument('addrs', nargs='+')
    args = ap.parse_args()
    for arg in args.addrs:
        addr = int(arg, 0)
        body, data = render(addr, args.size, dcd=args.dcd)
        print(f'// {addr:#x}  ({len(data)} bytes)')
        print(body)
        print()


if __name__ == '__main__':
    main()
