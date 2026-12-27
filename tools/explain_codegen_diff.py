#!/usr/bin/env python3
"""Explain ARM/Thumb codegen differences. Diagnostic only, not a linked-image check.

  python3 tools/explain_codegen_diff.py old.o new.o --symbol func
  python3 tools/explain_codegen_diff.py retail.bin candidate.o --mode thumb --candidate-symbol func
  python3 tools/explain_codegen_diff.py target.dis candidate.lst --json

Inputs: ARM ELF, one raw function (.bin), objdump -drzl text, or a single
assembly listing. Use exact object symbols. ARM_OBJDUMP overrides GNU objdump.
Source hints come from debug lines, .loc or listing comments like '; 42: x++;'.
Groups are hypotheses, not proof of equivalent data flow. A reordered instruction
can also have different registers. Exit 0: no observed differences, 1: diff, 2: error.
"""
import argparse
from collections import defaultdict, deque
from dataclasses import asdict, dataclass
from difflib import SequenceMatcher
import json
from pathlib import Path
import re
import subprocess

from build_paths import tool_path


@dataclass
class Instruction:
    index: int
    address: int | None
    encoding: str
    instruction: str
    source: str
    relocation: str = ''


LABEL = re.compile(r'^[0-9a-fA-F]+ <(.+)>:$')
ADDRESS = re.compile(r'^(?:0x)?([\da-f]+):\s*(.*)$', re.I)
LISTING_ADDRESS = re.compile(r'^([\da-f]{8})\s+([\da-f]{4,8}\s+.+)$', re.I)
ENCODING = re.compile(r'^(?:[\da-f]{8}|[\da-f]{4}(?:\s+[\da-f]{4})?)\s+', re.I)
LOCATION = re.compile(r'^(.+:\d+)(?: \(discriminator \d+\))?$')
COMMENT = re.compile(r'^(?:;|@|//)\s*(?:line\s+)?(\d+\s*:.*)$', re.I)
REGISTER = re.compile(r'\br(?:1[0-2]|\d)\b')
ALIASES = {'ip': 'r12', 'fp': 'r11', 'sl': 'r10', 'sb': 'r9',
           'r13': 'sp', 'r14': 'lr', 'r15': 'pc'}


def parse(text, symbol=None):
    """Keep addresses and line hints attached to instructions through alignment."""
    rows = []
    source = ''
    active = not symbol
    found = False
    name = None
    for line in text.splitlines():
        line = line.strip()
        label = LABEL.match(line)
        if label:
            if '+0x' in label[1] or label[1].startswith(('.L', '$')):
                continue
            name = label[1]
            active = not symbol or name == symbol
            if active and found:
                raise ValueError('multiple functions; select a unique symbol')
            found |= active
            source = ''
            continue
        if not active or not line or 'file format ' in line:
            continue
        match = ADDRESS.match(line) or LISTING_ADDRESS.match(line)
        hint = COMMENT.match(line) or (not match and LOCATION.match(line))
        if hint:
            source = hint[1]
            continue
        if line.endswith(':'):
            continue
        loc = re.match(r'^\.loc\s+(\d+)\s+(\d+)', line)
        if loc:
            source = f'file {loc[1]}:{loc[2]}'
            continue
        address = None
        if match:
            address, line = int(match[1], 16), match[2]
            if line.startswith('R_ARM_'):
                if not rows or rows[-1].address != address:
                    raise ValueError(f'orphan relocation at {address:#x}')
                rows[-1].relocation = ' '.join(line.split())
                continue
        encoded = ENCODING.match(line)
        encoding = ''
        if encoded:
            encoding = ''.join(encoded[0].split()).lower()
            line = line[encoded.end():]
        line = re.split(r'@|;|//', line, maxsplit=1)[0].strip()
        if not line or (address is None and line.startswith('.')):
            continue
        if not re.match(r'^[a-zA-Z.][\w.]*($|\s)', line):
            raise ValueError(f'unrecognized instruction: {line!r}')
        # A raw blob names itself .data; an object uses its function name.
        # Don't report a different operand just because those labels differ.
        if name and line.endswith('>'):
            target, _, label = line.rpartition(' <')
            if label == name + '>' or label.startswith(name + '+0x'):
                line = target
        rows.append(Instruction(len(rows), address, encoding, ' '.join(line.split()), source))
    if not rows:
        raise ValueError(f'no instructions for {symbol!r}' if symbol else 'no instructions')
    return rows


def load(path, symbol, mode):
    with path.open('rb') as stream:
        elf = stream.read(4) == b'\x7fELF'
    if not elf and path.suffix != '.bin':
        return parse(path.read_text(), symbol)
    cmd = [tool_path('objdump'), '-z', '-marmv5te', '-M', 'reg-names-std']
    if mode == 'thumb':
        cmd.extend(['-M', 'force-thumb'])
    if elf:
        cmd.extend(['-rl', f'--disassemble={symbol}' if symbol else '-d'])
    else:
        if symbol:
            raise ValueError('raw .bin input has no symbols; select only the ELF side')
        cmd.extend(['-D', '-b', 'binary'])
    result = subprocess.run([*cmd, str(path.resolve())], text=True, capture_output=True)
    if result.returncode:
        raise ValueError(result.stderr.strip() or f'objdump failed on {path}')
    return parse(result.stdout, symbol)


def signature(row):
    """Compare operands, not spacing, ABI register spelling or objdump annotations."""
    op, _, args = row.instruction.partition(' ')
    # Linker relocations supersede synthetic labels printed for unresolved calls.
    # Without one, preserve a named destination (including its case).
    args, _, label = args.partition(' <')
    args = re.sub(r'\b\w+\b', lambda m: ALIASES.get(m[0], m[0]), args.lower())
    args = re.sub(r'#(-?0x[\da-f]+)\b', lambda m: '#' + str(int(m[1], 16)), args)
    args = re.sub(r'\s*([,\[\]{}!])\s*', r'\1', args)
    return op.lower(), args, row.relocation or label


def shape(key):
    op, args, relocation = key
    # Keep repeated uses of a register distinct from two independent registers.
    names = {}
    return op, REGISTER.sub(lambda m: f'%{names.setdefault(m[0], len(names))}', args), relocation


def align(target, candidate):
    """Anchor unchanged spans first, then recover moves and same-shape edits."""
    if target == candidate:
        indices = range(len(target))
        return indices, indices
    pairs = {}
    used = set()
    spans = SequenceMatcher(None, target, candidate, autojunk=False).get_opcodes()
    for tag, a, end, b, _ in spans:
        if tag == 'equal':
            for i in range(a, end):
                pairs[i] = b + i - a
                used.add(pairs[i])
    # Pair duplicate leftovers in occurrence order, never reusing a candidate row.
    for key in (lambda s: s, shape, lambda s: s[0]):
        available = defaultdict(deque)
        for j, value in enumerate(candidate):
            if j not in used:
                available[key(value)].append(j)
        for i, value in enumerate(target):
            if i not in pairs:
                choices = available.get(key(value))
                if choices:
                    pairs[i] = choices.popleft()
                    used.add(pairs[i])
    # Don't turn an isolated opcode substitution into two unrelated changes.
    for tag, a, end, b, stop in spans:
        if tag == 'replace':
            remaining = (j for j in range(b, stop) if j not in used)
            for i, j in zip((i for i in range(a, end) if i not in pairs), remaining):
                pairs[i] = j
                used.add(j)
    return pairs, used


def explain(target, candidate):
    left, right = list(map(signature, target)), list(map(signature, candidate))
    pairs, used = align(left, right)
    groups = defaultdict(list)
    # A shift caused by an insertion is not a reorder. Only count instructions
    # crossing another matched instruction in either direction.
    moved = set()
    for order, sign in ((range(len(left)), 1), (reversed(range(len(left))), -1)):
        high = -len(right)
        for i in order:
            if i in pairs:
                value = sign * pairs[i]
                if value < high:
                    moved.add(i)
                high = max(high, value)
    for i, before in enumerate(target):
        if i not in pairs:
            groups['removed'].append(dict(target=asdict(before)))
            continue
        j = pairs[i]
        after = candidate[j]
        if i not in moved and left[i] == right[j] and (
                not before.encoding or not after.encoding or before.encoding == after.encoding):
            continue
        diff = dict(target=asdict(before), candidate=asdict(after))
        if i in moved:
            groups['scheduling'].append(diff)
        if left[i] != right[j]:
            if left[i][0] != right[j][0]:
                groups['opcode'].append(diff)
            elif shape(left[i]) == shape(right[j]):
                registers = zip(REGISTER.findall(left[i][1]), REGISTER.findall(right[j][1]))
                diff['registers'] = {a: b for a, b in registers if a != b}
                groups['register_allocation'].append(diff)
            else:
                groups['operand'].append(diff)
        elif before.encoding and after.encoding and before.encoding != after.encoding:
            groups['encoding'].append(diff)
    for j, after in enumerate(candidate):
        if j not in used:
            groups['added'].append(dict(candidate=asdict(after)))
    report = dict(identical=not groups, target_instructions=len(target),
                  candidate_instructions=len(candidate), groups=dict(groups))
    report['suggestions'] = guidance(report)
    return report


GUIDANCE = {
    'opcode': ('instruction/operator choice differs', ('expression', 'helper', 'loop')),
    'operand': ('operand or literal shape differs', ('expression', 'helper', 'declarations')),
    'register_allocation': ('register assignment differs', ('declarations', 'statements')),
    'scheduling': ('independent instruction order differs', ('statements', 'declarations')),
    'encoding': ('same operation uses a different encoding', ('expression', 'declarations')),
    'removed': ('target has an extra instruction/block', ('loop', 'statements', 'helper')),
    'added': ('candidate has an extra instruction/block', ('loop', 'statements', 'helper')),
}


def guidance(report):
    """Turn diff groups into suggested source-edit families for search_variants."""
    groups = report.get('groups', {})
    out = []
    for name, (reason, rules) in GUIDANCE.items():
        if groups.get(name):
            out.append(dict(group=name, count=len(groups[name]), reason=reason,
                            search_rules=list(rules)))
    return out


def from_bytes(data, base=0, mode='arm', reloc_offsets=()):
    """Disassemble raw ARM/Thumb bytes into Instruction rows for diff guidance.

    Requires the optional capstone module. Relocation instruction offsets are
    normalized to a placeholder so branch target spelling does not dominate a
    register/scheduling comparison; those sites still need linked verification.
    """
    try:
        from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM, CS_MODE_THUMB
    except ImportError as error:
        raise ValueError('capstone is required for raw instruction diff guidance') from error
    dis = Cs(CS_ARCH_ARM, CS_MODE_THUMB if mode == 'thumb' else CS_MODE_ARM)
    relocs = set(reloc_offsets)
    rows = []
    for ins in dis.disasm(bytes(data), base):
        instruction = f'{ins.mnemonic} {ins.op_str}'.strip()
        if ins.address - base in relocs:
            instruction = f'{ins.mnemonic} <reloc>'
        rows.append(Instruction(len(rows), ins.address, ins.bytes.hex(), instruction, ''))
    return rows


def from_raw_pair(target, candidate, target_rels=(), candidate_rels=(), mode='arm'):
    """Explain two raw byte ranges as instruction streams (capstone-backed)."""
    rel = set(candidate_rels) | set(target_rels)
    return explain(from_bytes(target, 0, mode, rel), from_bytes(candidate, 0, mode, rel))


def display(row):
    if not row:
        return '-'
    location = f"#{row['index']}" if row['address'] is None else f"{row['address']:#x}"
    return ' '.join(filter(None, (location, row['encoding'], row['instruction'],
                                 row['relocation'], row['source'])))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('target', type=Path)
    parser.add_argument('candidate', type=Path)
    parser.add_argument('--symbol', help='exact symbol on both sides')
    parser.add_argument('--target-symbol')
    parser.add_argument('--candidate-symbol')
    parser.add_argument('--mode', choices=('arm', 'thumb'), help='raw mode (default ARM); thumb forces Thumb decoding')
    parser.add_argument('--listing', type=Path, help='annotated candidate listing, in instruction order')
    parser.add_argument('--json', action='store_true')
    args = parser.parse_args()
    try:
        target = load(args.target, args.target_symbol or args.symbol, args.mode)
        candidate = load(args.candidate, args.candidate_symbol or args.symbol, args.mode)
        if args.listing:
            listing = parse(args.listing.read_text())
            if len(listing) != len(candidate) or any(signature(a)[:2] != signature(b)[:2]
                                                     for a, b in zip(listing, candidate)):
                raise ValueError('listing does not match candidate instruction stream')
            for row, hint in zip(candidate, listing):
                row.source = hint.source or row.source
    except (OSError, ValueError) as error:
        parser.error(str(error))
    report = explain(target, candidate)
    if args.json:
        print(json.dumps(report, indent=2))
    else:
        print(f"{'IDENTICAL' if report['identical'] else 'DIFF'}: {len(target)} target / {len(candidate)} candidate instructions")
        for name, changes in report['groups'].items():
            print(f"{name.replace('_', ' ')} ({len(changes)}):")
            for change in changes:
                renames = ', '.join(f'{a}->{b}' for a, b in change.get('registers', {}).items())
                print(f"  {display(change.get('target'))}  =>  {display(change.get('candidate'))}  {renames}".rstrip())
        for item in report.get('suggestions', []):
            print(f"suggest {item['group']} -> {', '.join(item['search_rules'])} ({item['reason']})")
    return int(not report['identical'])


if __name__ == '__main__':
    raise SystemExit(main())
