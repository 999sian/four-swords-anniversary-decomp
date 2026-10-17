#!/usr/bin/env python3
"""Compile one ARM7i native block and compare it with its ROM function.

  python3 tools/arm7i_diff.py src/arm7i/native_wave_3.c 0x02f88208 [--compiler 2.0/sp2] [--name SYMBOL]

The function extent comes from dsd/arm7i/functions.tsv and the block is selected with
-DARM7I_FUNCTION=<address>, as tools/link_arm7.py does.  Relocated words (calls, pool words) are
masked, so a MATCH here still needs the linked three-region image proof.
"""
import argparse
import tempfile
from pathlib import Path

from capstone import CS_ARCH_ARM, CS_MODE_ARM, CS_MODE_THUMB, Cs

from arm7i_inventory import AUTOLOADS, INVENTORY, ROOT
from build_paths import temp_scratch_dir
from codegen_matrix import compile_obj, elf_func, ensure_ccbin
from link_arm7 import FLAGS


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('source', type=Path)
    parser.add_argument('address', type=lambda text: int(text, 0))
    parser.add_argument('--compiler', default='dsi/1.2p1', choices=('dsi/1.2p1', '2.0/sp2'))
    parser.add_argument('--name', help='symbol to cut (default: the only compiled function)')
    parser.add_argument('--index', type=lambda text: int(text, 0), help='ARM7I_FUNCTION selector (default: address)')
    args = parser.parse_args()
    rows = {int(f[0], 0): (int(f[1]), f[2]) for f in (line.split('\t') for line in INVENTORY.read_text().splitlines()[1:])}
    if args.address not in rows:
        raise SystemExit(f'{args.address:#010x} is not a function start in {INVENTORY.relative_to(ROOT)}')
    size, mode = rows[args.address]
    base, path = next((b, p) for b, p in AUTOLOADS if b <= args.address < b + (ROOT / p).stat().st_size)
    rom = (ROOT / path).read_bytes()[args.address - base:args.address - base + size]
    ensure_ccbin()
    with tempfile.TemporaryDirectory(dir=temp_scratch_dir('arm7i-diff')) as directory:
        obj = Path(directory) / 'function.o'
        selector = args.address if args.index is None else args.index
        ok, message = compile_obj(args.compiler, args.source.resolve(), FLAGS + f' -DARM7I_FUNCTION={selector}', obj, ROOT)
        if not ok:
            raise SystemExit(message)
        body, relocations, name = elf_func(obj, args.name)
    disassembler = Cs(CS_ARCH_ARM, CS_MODE_THUMB if mode == 'thumb' else CS_MODE_ARM)
    step = 2 if mode == 'thumb' else 4
    text = lambda data, offset: next((f'{i.mnemonic} {i.op_str}' for i in disassembler.disasm(data[offset:offset + 4], args.address + offset)), data[offset:offset + step].hex())
    same = len(body) == size
    for offset in range(0, max(len(body), size), step):
        masked = offset in relocations or offset - 2 in relocations and mode == 'thumb'
        equal = body[offset:offset + step] == rom[offset:offset + step]
        same &= equal or masked
        mine = text(body, offset) if offset < len(body) else '-'
        theirs = text(rom, offset) if offset < size else '-'
        print(f'{args.address + offset:08x}  {mine:38} | {theirs}{"" if equal else "  (reloc)" if masked else "  <<"}')
    print(f'{name}: {len(body)}/{size} bytes, {args.compiler}: {"MATCH (relocations masked)" if same else "MISMATCH"}')
    return 0 if same else 1


if __name__ == '__main__':
    raise SystemExit(main())
