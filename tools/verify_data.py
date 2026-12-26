#!/usr/bin/env python3
"""Compile and prove explicit data claims; compare resolved pointers without masks.

This complements complete regional source links. The reviewed understood_bytes
column is not inferred from matching bytes. Only named R_ARM_ABS32 references
whose offsets and resolved values agree with the original model are supported.
"""
import argparse
import csv
import hashlib
import json
import struct
from pathlib import Path

from elftools.elf.elffile import ELFFile
from build_paths import temp_scratch_dir, wire
from codegen_matrix import compile_obj, source_include_flags
from gen_data_unit import BASE, REGIONS, SYM_RE, data_relocations, load_model, parse_units
from verify_matches import VERSION, flags_for
from source_layout import Layout, WEAK

ROOT = Path(__file__).resolve().parents[1]


def pointer_targets(model, required=None):
    targets = {}
    for line in (model['model'] / 'symbols.txt').read_text().splitlines():
        match = SYM_RE.match(line)
        if match:
            name, kind, arguments, address = match.groups()
            if required is not None and name not in required:
                continue
            value = int(address, 16)
            if kind in ('function', 'label') and arguments:
                value |= int(arguments.split(',')[0] == 'thumb')
            if name in targets and targets[name] != value:
                raise ValueError(f'{name}: ambiguous pointer target')
            targets[name] = value
    return targets


def original_pointers(model, address, size):
    offset = address - BASE
    if size <= 0 or offset < 0 or offset + size > len(model['rom']):
        raise ValueError('data claim outside original ROM bounds')
    end = address + size
    # The generator checks words beginning inside the range; a strict claim must
    # also reject a relocation beginning outside it but covering its first bytes.
    if any(site < address and site + 4 > address
           for site, kind, target, addend in model['relocs']):
        raise ValueError('original relocation partially overlaps data claim')
    return data_relocations(model, address, end, model['rom'][offset:offset + size])


def resolve_pointers(body, references, expected, targets):
    if references.keys() != expected.keys():
        raise ValueError('compiled and original pointer relocation offsets differ')
    resolved = bytearray(body)
    for offset, (kind, name, addend) in references.items():
        if kind != 2 or offset < 0 or offset & 3 or offset + 4 > len(body):
            raise ValueError(f'unsupported data relocation at +0x{offset:x}')
        if name not in targets:
            raise ValueError(f'{name}: unknown pointer target')
        value = (targets[name] + addend) & 0xffffffff
        target, original_addend = expected[offset]
        if value != target + original_addend:
            raise ValueError(f'{name}: resolved pointer differs at +0x{offset:x}')
        struct.pack_into('<I', resolved, offset, value)
    return bytes(resolved)


def data_symbol(path, name, size, model=None, address=None):
    with path.open('rb') as stream:
        elf = ELFFile(stream)
        symtab = elf.get_section_by_name('.symtab')
        symbols = symtab.get_symbol_by_name(name) if symtab else None
        if not symbols or len(symbols) != 1:
            raise ValueError(f'{name}: missing or ambiguous symbol')
        symbol = symbols[0]
        if symbol['st_info']['type'] != 'STT_OBJECT' or symbol['st_info']['bind'] not in WEAK | {'STB_GLOBAL'}:
            raise ValueError(f'{name}: not a global/weak data object')
        index = symbol['st_shndx']
        if not isinstance(index, int):
            raise ValueError(f'{name}: no initialized section')
        section = elf.get_section(index)
        start = symbol['st_value']
        if (section['sh_type'] != 'SHT_PROGBITS' or not section['sh_flags'] & 2
                or section['sh_flags'] & 4 or symbol['st_size'] != size
                or start + size > section['sh_size']):
            raise ValueError(f'{name}: incorrect initialized extent or section')
        body = section.data()[start:start + size]
        references = {}
        for relocation_section in elf.iter_sections():
            if relocation_section['sh_type'] not in ('SHT_REL', 'SHT_RELA'):
                continue
            if relocation_section['sh_info'] != index:
                continue
            for relocation in relocation_section.iter_relocations():
                offset = relocation['r_offset']
                if offset < start + size and offset + 4 > start:
                    if model is None:
                        raise ValueError(f'{name}: relocated data needs resolved-pointer proof')
                    offset -= start
                    if offset < 0 or offset + 4 > size or offset in references:
                        raise ValueError(f'{name}: overlapping or duplicate data relocation')
                    symbols = elf.get_section(relocation_section['sh_link'])
                    target = symbols.get_symbol(relocation['r_info_sym']).name
                    addend = (relocation['r_addend'] if relocation_section['sh_type'] == 'SHT_RELA'
                              else struct.unpack_from('<I', body, offset)[0])
                    references[offset] = (relocation['r_info_type'], target, addend)
        if model is None:
            return body
        if address is None:
            raise ValueError(f'{name}: no linked address for pointer proof')
        expected = original_pointers(model, address, size)
        required = {reference[1] for reference in references.values()}
        return resolve_pointers(body, references, expected,
                                pointer_targets(model, required) if references else {})


def compare_bytes(actual, expected):
    if len(actual) != len(expected):
        raise ValueError(f'data size differs: {len(actual)} != {len(expected)}')
    if actual != expected:
        offset = next(i for i, (a, b) in enumerate(zip(actual, expected)) if a != b)
        raise ValueError(f'data byte differs at +0x{offset:x}')


def claim_extent(model, units, claim, *, allow_relocations=False, layout=None):
    source, size = claim['source'], int(claim['bytes'])
    understood = int(claim['understood_bytes'])
    symbols = model['by_name'].get(claim['symbol'], [])
    if len(symbols) != 1 or symbols[0][1] != 'data' or not 0 <= understood <= size:
        raise ValueError(f'invalid data claim: {claim}')
    address = symbols[0][2]
    owners = [name for name, sections in units.items() if '.data' in sections
              and address < sections['.data'][1] and sections['.data'][0] < address + size]
    route = layout.by_owner.get((owners[0], '.data')) if layout and len(owners) == 1 else None
    if route:
        owned = route['kind'] == 'data' and route['lo'] <= address < address + size <= route['hi'] and \
                any(item['source'] == source for item in route['inputs'])
    else:
        lo, hi = units.get(source, {}).get('.data', (0, 0))
        owned = owners == [source] and lo <= address < address + size <= hi
    if size <= 0 or not owned:
        raise ValueError(f'{source}: claim outside uniquely owned initialized data')
    if not allow_relocations and any(site < address + size and site + 4 > address
                                    for site, kind, target, addend in model['relocs']):
        raise ValueError(f'{source}: original ROM relocation needs resolved-pointer proof')
    return address, size


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--region', choices=REGIONS, help='default: all three regions')
    parser.add_argument('--claims', type=Path, default=ROOT / 'tools/semantic_data.tsv')
    parser.add_argument('--json', action='store_true')
    args = parser.parse_args()
    with args.claims.open() as stream:
        claims = list(csv.DictReader(stream, delimiter='\t'))
    if not claims:
        raise ValueError('no data claims')
    paths = wire(ROOT)
    scratch = temp_scratch_dir('verify-data')
    results = []
    for region in (args.region,) if args.region else REGIONS:
        model = load_model(region)
        units = parse_units(model['model'] / 'delinks.txt')
        layout = Layout(model['model'], ROOT / 'dsd/arm9/source_layout.json', ROOT / 'dsd/arm9')
        objects, ranges = {}, []
        for claim in claims:
            source = Path(claim['source'])
            address, size = claim_extent(model, units, claim, allow_relocations=True, layout=layout)
            if any(address < end and start < address + size for start, end in ranges):
                raise ValueError(f'{region}: overlapping data claims')
            ranges.append((address, address + size))
            if source not in objects:
                obj = scratch / f'{region}-{len(objects)}.o'
                flags = flags_for(source, region) + ' ' + source_include_flags(region)
                ok, message = compile_obj(VERSION, paths['root'] / source, flags, obj, scratch)
                if not ok:
                    raise ValueError(f'{source}: compiler failed: {message}')
                objects[source] = obj
            actual = data_symbol(objects[source], claim['symbol'], size, model, address)
            compare_bytes(actual, model['rom'][address - BASE:address - BASE + size])
            results.append(dict(region=region, **claim, address=address, result='MATCH',
                                resolved_pointer_count=sum(address <= r[0] < address + size
                                                           for r in model['relocs']),
                                source_sha256=hashlib.sha256((ROOT / source).read_bytes()).hexdigest()))
    expected_count = len(claims) * (1 if args.region else len(REGIONS))
    assert len(results) == expected_count
    if args.json:
        print(json.dumps(results, indent=2))
    else:
        print(f'VERIFIED {len(results)}/{expected_count} exact initialized-data claims')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
