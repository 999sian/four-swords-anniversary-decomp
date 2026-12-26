#!/usr/bin/env -S uv run --script
# /// script
# dependencies = ["unicorn>=2.1,<3"]
# ///
"""Compare ARM946E-S leaf functions on explicit inputs, not a proof of equivalence.

  python tools/emu.py --addr 0x020119bc --hex 000020e01eff2fe1 --args 77
  python tools/emu.py --original 01607047 --mode thumb --hex 01607047 \
      --args 0x02200000,42 --mem 0x02200000:00000000 --returns 0

Each case starts fresh. Only code (including literal pools), declared buffers
and a private 64 KiB stack are accessible. External calls, unresolved object
relocations, faults and instruction exhaustion are errors, never matches.
Exit: 0 same observed results, 1 difference, 2 invalid/inconclusive run.
"""
import argparse
import os
from pathlib import Path
import shutil
import struct
import sys

import codegen_matrix as cm
from verify_matches import dsd_symbols

SP = 0x03000000
STOP = 0x04000000


def number(s):
    return int(s, 0)


def arguments(s):
    words = [number(x) for x in s.split(',')]
    if len(words) > 4 or any(not -(1 << 31) <= x < 1 << 32 for x in words):
        raise ValueError('expected up to four 32-bit arguments')
    return [x & 0xffffffff for x in words]


def buffer(s):
    addr, data = s.split(':', 1)
    return number(addr), bytes.fromhex(data)


def load(a):
    if a.original is not None:
        original = a.original
        mode = a.mode
    else:
        mod = a.module or cm.module_for_addr(a.addr)
        mode, size = dsd_symbols(mod).get(a.addr, (None, None))
        size = a.size if a.size is not None else size
        if not size or size < 0 or a.addr < cm.module(mod)['base']:
            raise ValueError('invalid ROM span; supply --size for an unknown function')
        original, _ = cm.rom_func(a.addr, size, mod)
        if len(original) != size:
            raise ValueError('function extends past extracted image')
        mode = a.mode or mode
    if not mode:
        raise ValueError('supply --mode for raw or unknown functions')
    if a.obj:
        if not a.sym:
            raise ValueError('--obj requires --sym (exact ELF name)')
        code, rels, name = cm.elf_func(a.obj, a.sym, len(original))
        if name != a.sym:
            raise ValueError(f'no exact symbol {a.sym}; found {name}')
        if rels:
            raise ValueError('unresolved relocations; supply linked function bytes with --bin')
    else:
        code = a.bin.read_bytes() if a.bin else a.hex
    return original, code, mode == 'thumb'


def execute(uc, addr, code, thumb, args, buffers, limit, returns):
    from unicorn import arm_const as arm
    cpu = uc.Uc(uc.UC_ARCH_ARM, uc.UC_MODE_THUMB if thumb else uc.UC_MODE_ARM)
    cpu.ctl_set_cpu_model(arm.UC_CPU_ARM_946)
    regions = [(SP - 65536, SP)]
    cpu.mem_map(SP - 65536, 65536)
    cpu.mem_map(STOP, 4096)
    pages = {STOP}
    for base, data in [(addr, code), *buffers]:
        end = base + len(data)
        if not data or base < 0 or end > 1 << 32:
            raise ValueError('empty or out-of-range memory span')
        if any(base < hi and end > lo for lo, hi in regions) or base <= STOP < end:
            raise ValueError('overlapping memory spans or reserved stack/return address')
        regions.append((base, end))
        for page in range(base & ~4095, end, 4096):
            if page not in pages:
                cpu.mem_map(page, 4096)
                pages.add(page)
        cpu.mem_write(base, data)

    def instruction(cpu, pc, size, _):
        if not addr <= pc < pc + size <= addr + len(code):
            raise ValueError(f'execution left function at {pc:#010x}')

    def access(cpu, kind, at, size, value, _):
        if kind == uc.UC_MEM_WRITE and at < addr + len(code) and at + size > addr:
            raise ValueError(f'write to code at {at:#010x}')
        if not any(lo <= at and at + size <= hi for lo, hi in regions):
            raise ValueError(f'access outside declared memory at {at:#010x}')

    cpu.hook_add(uc.UC_HOOK_CODE, instruction)
    cpu.hook_add(uc.UC_HOOK_MEM_READ | uc.UC_HOOK_MEM_WRITE, access)
    for i, word in enumerate(args):
        cpu.reg_write(arm.UC_ARM_REG_R0 + i, word)
    cpu.reg_write(arm.UC_ARM_REG_SP, SP)
    cpu.reg_write(arm.UC_ARM_REG_LR, STOP | thumb)
    try:
        cpu.emu_start(addr | thumb, STOP, count=limit)
    except uc.UcError as e:
        raise ValueError(f'{e} at PC={cpu.reg_read(arm.UC_ARM_REG_PC):#010x}') from e
    if cpu.reg_read(arm.UC_ARM_REG_PC) != STOP:
        raise ValueError(f'no return within {limit} instructions')
    result = {f'r{i}': cpu.reg_read(arm.UC_ARM_REG_R0 + i)
              for i in (*range(returns), *range(4, 12))}
    result['sp'] = cpu.reg_read(arm.UC_ARM_REG_SP)
    return result, [cpu.mem_read(base, len(data)) for base, data in buffers]


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--addr', type=number, help='ROM function address or raw code base')
    p.add_argument('--module', choices=cm.MODULES)
    p.add_argument('--size', type=number, help='override ROM byte count')
    p.add_argument('--mode', choices=['arm', 'thumb'], help='default: ROM symbol mode')
    p.add_argument('--original', type=bytes.fromhex, help='original hex bytes instead of ROM')
    candidate = p.add_mutually_exclusive_group(required=True)
    candidate.add_argument('--obj', type=Path, help='relocatable CodeWarrior object')
    candidate.add_argument('--bin', type=Path, help='raw reconstructed function file')
    candidate.add_argument('--hex', type=bytes.fromhex, help='reconstructed hex bytes')
    p.add_argument('--sym', help='exact object symbol')
    p.add_argument('--args', type=arguments, action='append', metavar='R0[,R1,R2,R3]',
                   help='repeat for multiple cases; unspecified registers start at zero')
    p.add_argument('--mem', type=buffer, action='append', default=[], metavar='ADDRESS:HEX',
                   help='initialize and compare a buffer, repeatable')
    p.add_argument('--returns', type=int, choices=[0, 1, 2], default=1,
                   help='return words from r0 (default 1); always compare r4-r11 and sp')
    p.add_argument('--limit', type=number, default=10000, help='instruction budget per execution')
    a = p.parse_args()
    if a.addr is None:
        if a.original is None:
            p.error('supply --addr or --original')
        a.addr = cm.ROM_BASE
    if not 0 < a.limit <= 0xffffffff:
        p.error('invalid instruction budget')
    try:
        import unicorn as uc
    except ModuleNotFoundError:
        if not shutil.which('uv') or os.environ.get('UV_RUN_RECURSION_DEPTH'):
            p.error('install unicorn>=2.1,<3 in a virtual environment or install uv')
        os.execvp('uv', ['uv', 'run', '--script', *sys.argv])
    context = ''
    try:
        original, code, thumb = load(a)
        if a.addr % (2 if thumb else 4):
            p.error('misaligned entry address')
        failed = False
        for index, args in enumerate(a.args or [[]], 1):
            outputs = []
            for side, body in [('original', original), ('candidate', code)]:
                context = f'case {index} {side}: '
                outputs.append(execute(uc, a.addr, body, thumb, args, a.mem, a.limit, a.returns))
            (left, before), (right, after) = outputs
            diffs = [f'{reg}: {value:#010x} != {right[reg]:#010x}'
                     for reg, value in left.items() if value != right[reg]]
            for (base, _), x, y in zip(a.mem, before, after):
                if x != y:
                    i = next(i for i in range(len(x)) if x[i] != y[i])
                    diffs.append(f'mem[{base + i:#010x}]: {x[i]:#04x} != {y[i]:#04x}')
            result = ' '.join(f'r{i}={left[f"r{i}"]:#010x}' for i in range(a.returns))
            print(f'case {index}:', 'DIFF ' + '; '.join(diffs) if diffs else f'MATCH {result}')
            failed |= bool(diffs)
        return int(failed)
    except (ValueError, OSError, LookupError, struct.error, StopIteration, uc.UcError) as e:
        p.error(context + (str(e) or 'invalid object'))


if __name__ == '__main__':
    sys.exit(main())
