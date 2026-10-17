#!/usr/bin/env python3
"""Rebuild dsd/arm7i/functions.tsv from Ghidra analysis of both ARM7i autoloads.

Ghidra auto-analysis is seeded with every ARM7i entry the ROM itself proves: unconditional ARM7
`bl` targets, ARM7/ARM7i pointer words whose target starts with an unconditional ARM instruction,
odd (Thumb) pointer words, and the native registry starts.  Only ROM bytes are read.

  python3 tools/arm7i_inventory.py [--partitions 10]   # GHIDRA=<install dir>
"""
import argparse
import os
import struct
import subprocess
import tempfile
from pathlib import Path

from link_arm7 import LAYOUTS, native_functions

ROOT = Path(__file__).resolve().parent.parent
GHIDRA = Path(os.environ.get('GHIDRA', Path.home() / '.local/opt/ghidra_12.1.4_PUBLIC'))
AUTOLOADS = ((0x03040000, 'extract_twl/arm7i_autoload0_03040000.bin'),
             (0x02f88000, 'extract_twl/arm7i_autoload1_02F88000.bin'))
INVENTORY = ROOT / 'dsd/arm7i/functions.tsv'
HEADER = 'address\tsize\tmode\tname\n'


def words(data):
    return ((offset, struct.unpack_from('<I', data, offset)[0]) for offset in range(0, len(data) - 3, 4))


def seeds(images, arm7, natives):
    """(ARM starts, Thumb starts) proven by calls/pointers in the ARM7 and ARM7i images."""
    def word_at(address):
        return next(struct.unpack_from('<I', data, address - base)[0]
                    for base, data in images if base <= address < base + len(data) - 3)

    inside = lambda address: any(base <= address < base + len(data) for base, data in images)
    arm7_segments = [(lo, hi, base) for name, lo, hi, base, fixed in LAYOUTS['arm7']['segments']]
    arm, thumb = set(natives), set()
    for offset, word in words(arm7):
        if word >> 24 == 0xeb:  # unconditional BL
            source = next(base + offset - lo for lo, hi, base in arm7_segments if lo <= offset < hi)
            target = source + 8 + (((word & 0xffffff) ^ 0x800000) - 0x800000) * 4
            if inside(target):
                arm.add(target)
    for data in [arm7] + [data for base, data in images]:
        for offset, word in words(data):
            if not inside(word & ~1):
                continue
            if word & 1:
                thumb.add(word & ~1)
            elif not word & 3 and word_at(word) >> 28 == 0xe:
                arm.add(word)
    return arm, thumb


def ghidra_export(path, base, seed_file, work):
    script = [str(GHIDRA / 'support/analyzeHeadless'), str(work), f'p{base:08x}', '-import', str(ROOT / path),
              '-processor', 'ARM:LE:32:v4t', '-loader', 'BinaryLoader', '-loader-baseAddr', hex(base),
              '-scriptPath', str(ROOT / 'tools/ghidra'), '-postScript', 'SeedArm7i.java', str(seed_file),
              '-postScript', 'ExportArm7i.java', str(work / f'{base:08x}.tsv'), '-deleteProject']
    subprocess.run(script, check=True, stdout=subprocess.DEVNULL)
    rows = {}
    for line in (work / f'{base:08x}.tsv').read_text().splitlines()[1:]:
        address, size, mode, name = line.split('\t')
        rows[int(address, 0)] = dict(address=int(address, 0), size=int(size), mode=mode)
    return rows


def merge(found, natives, images):
    """Native extents are authoritative; repair Ghidra's split of loops entered by `b test`."""
    rows = {a: r for a, r in found.items() if not any(n['address'] < a < n['address'] + n['size'] for n in natives)}
    for native in natives:
        rows[native['address']] = dict(address=native['address'], size=native['size'], mode='arm', name=native['name'])
    starts = sorted(rows)
    for address, following in zip(starts, starts[1:]):
        if address not in rows or rows[address]['mode'] != 'arm':
            continue
        row, base, data = rows[address], *next((b, d) for b, d in images if b <= address < b + len(d))
        word = struct.unpack_from('<I', data, address - base)[0]
        target = address + 8 + (((word & 0xffffff) ^ 0x800000) - 0x800000) * 4
        # `b following` over an unowned loop body that `following` branches back into: one function
        # whose entry jumps to its loop test (a tail call to an adjacent function never loops back).
        if row['size'] == 4 and word >> 24 == 0xea and target == following > address + 4 and following in rows:
            body = range(following, following + rows[following]['size'], 4)
            loop_words = (struct.unpack_from('<I', data, a - base)[0] for a in body if a + 4 <= base + len(data))
            if any(w >> 25 & 7 == 5 and a + 8 + (((w & 0xffffff) ^ 0x800000) - 0x800000) * 4 == address + 4
                   for a, w in zip(body, loop_words)):
                row['size'] = following + rows.pop(following)['size'] - address
    ordered = [rows[a] for a in sorted(rows)]
    # Ghidra bodies stop before trailing literal pools; compiled objects own them, so extend each ARM
    # function over the pc-relative `ldr` words it loads up to the next function start.
    for row, following in zip(ordered, ordered[1:] + [None]):
        if row['mode'] != 'arm' or row['address'] in {n['address'] for n in natives}:
            continue
        base, data = next((b, d) for b, d in images if b <= row['address'] < b + len(d))
        limit = following['address'] if following and following['address'] < base + len(data) else base + len(data)
        end = row['address'] + row['size']
        for address in range(row['address'], end, 4):
            word = struct.unpack_from('<I', data, address - base)[0]
            if word & 0x0f7f0000 == 0x051f0000:  # ldr rd, [pc, #+-imm12]
                literal = address + 8 + (word & 0xfff if word & 0x800000 else -(word & 0xfff))
                if end <= literal < limit:
                    row['size'] = max(row['size'], literal + 4 - row['address'])
    for row in ordered:
        row.setdefault('name', f'ARM7I_{row["address"]:08X}')
        if not any(base <= row['address'] and row['address'] + row['size'] <= base + len(data) for base, data in images):
            raise ValueError(f'ARM7i function outside autoloads: {row}')
    for a, b in zip(ordered, ordered[1:]):
        if a['address'] + a['size'] > b['address']:
            raise ValueError(f'overlapping ARM7i functions: {a} {b}')
    return ordered


def write_rows(path, rows):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(HEADER + ''.join(f"0x{r['address']:08x}\t{r['size']}\t{r['mode']}\t{r['name']}\n" for r in rows))


def partitions(rows, natives, count):
    """Split non-native functions into `count` address-contiguous slices of roughly equal bytes."""
    native = {r['address'] for r in natives}
    targets = [r for r in rows if r['address'] not in native]
    total, prefix, slices = sum(r['size'] for r in targets), 0, [[] for _ in range(count)]
    for row in targets:
        slices[min(count - 1, int((prefix + row['size'] / 2) * count / total))].append(row)
        prefix += row['size']
    return slices


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--partitions', type=int, help='also write build/agents/A7I_<n>.tsv work slices')
    args = parser.parse_args()
    images = [(base, (ROOT / path).read_bytes()) for base, path in AUTOLOADS]
    natives = native_functions(ROOT, module='arm7i')
    arm, thumb = seeds(images, (ROOT / 'extract/arm7/arm7.bin').read_bytes(), {r['address'] for r in natives})
    with tempfile.TemporaryDirectory(prefix='arm7i-ghidra-') as directory:
        work = Path(directory)
        seed_file = work / 'seeds.txt'
        seed_file.write_text(''.join(f'0x{a:08x} arm\n' for a in sorted(arm)) +
                             ''.join(f'0x{a:08x} thumb\n' for a in sorted(thumb)))
        found = {}
        for base, path in AUTOLOADS:
            found |= ghidra_export(path, base, seed_file, work)
    rows = merge(found, natives, images)
    write_rows(INVENTORY, rows)
    print(f'{INVENTORY.relative_to(ROOT)}: {len(rows)} functions / {sum(r["size"] for r in rows)} bytes')
    if args.partitions:
        for index, rows_slice in enumerate(partitions(rows, natives, args.partitions), 1):
            write_rows(ROOT / f'build/agents/A7I_{index}.tsv', rows_slice)
            print(f'A7I_{index}: {len(rows_slice)} functions / {sum(r["size"] for r in rows_slice)} bytes')


if __name__ == '__main__':
    main()
