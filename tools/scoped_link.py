#!/usr/bin/env python3
"""Compile and link just one ARM9 TU (plus its registered layout closure) or native slot.

  python3 tools/scoped_link.py src/regions/a13_actor.cpp --region pal
  python3 tools/scoped_link.py --module arm7i ARM7i_WriteLittle16
  python3 tools/scoped_link.py --module arm9i 0x021870e0 --candidate try.c --patch try.patch

Native targets are registry names or PAL addresses. Candidates are complete replacement
sources, compiled privately; --patch writes a new unified source diff only on success.
Uses the extracted images, generated regional models/includes and local MW tools, not
cached objects. Exit 0: scoped pass, 1: mismatch, 2: input/build error. A scoped pass
cannot prove incoming references, neighboring units or the complete regional links.
"""
import argparse
import csv
import difflib
import io
import re
import struct
import subprocess
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path

from elftools.common.exceptions import ELFError
from elftools.elf.elffile import ELFFile

import arm9_interworking as iw
import codegen_matrix as cm
import link_arm7 as native
import region_port as port
import source_layout as sl
import verify_matches as vm
from build_paths import temp_scratch_dir, wire

ROOT = cm.ROOT
REGIONS = ('pal', 'usa', 'jpn')


@dataclass
class Span:
    address: int
    size: int
    offset: int | None  # BSS has a RAM extent but no image bytes.
    clauses: list[str]


def compile_unit(work, source, candidate, version, flags):
    root = wire(ROOT)['root']
    path = root / source
    if candidate is not None:
        flags = f'-i {path.parent} {flags}'
        path = work / path.name
        path.write_bytes(candidate)
    obj = work / path.with_suffix('.o').name
    ok, message = cm.compile_obj(version, path, flags, obj, root)
    if not ok:
        raise ValueError(f'{source}: {message}')
    return obj


def arm9_scope(work, region, source, candidate):
    info = cm.module('arm9' if region == 'pal' else f'arm9-{region}')
    model = ROOT / info['dsd']
    layout = sl.Layout(model)
    sources, owners = layout.select([source])
    if source not in sources:
        raise ValueError(f'{source} is a physical owner; select its emitting source: {sources}')
    thumbs, arms = iw.thumb_symbols(model), iw.arm_symbols(model)
    link = wire(ROOT)['root']
    includes = [link / 'src', *sorted((link / 'src').glob('*/')), *sorted((link / 'src').glob('*/*/'))]
    flags = f'{vm.BASE_FLAGS} -RTTI off -gccinc -DREGION_{region.upper()}=1' + ''.join(f' -i {p}' for p in includes)
    compiled = {}
    for unit in sources:
        extra = f' -i {link}/build/private/{region}' if unit == 'src/state/c6_Screen10.cpp' else ''
        obj = compile_unit(work, unit, candidate if unit == source else None, vm.VERSION, flags + extra)
        if unit.startswith('src/carve_data/') and unit.endswith('.s'):
            from gen_data_unit import trim_object
            trim_object(obj, unit, region)
        data = obj.read_bytes()
        if not unit.endswith('.s'):
            data = iw.annotate(data, thumbs, arms)[0]
        compiled[unit] = data
    # As in source_layout.prepare, only routed objects need the section-rewriting
    # validator. Ordinary ADS objects may contain mwld's R_ARM_THM_XPC22.
    routed = {i['source'] for r in layout.routes if r['owner'] in owners for i in r['inputs']}
    routed.update(r['owner'] for r in layout.routes if r['owner'] in owners and r['owner'] in compiled)
    names, checks, substitutions = sl.account(layout, sources, owners, {s: sl.Object(compiled[s]) for s in routed})
    objects = {Path(s).with_suffix('.o').name: sl.rename_sections(data, names[s]) if names.get(s) else data
               for s, data in compiled.items()}
    if len(objects) != len(sources):
        raise ValueError('duplicate object basenames')
    spans = []
    for owner in owners:
        for section, lo, hi in layout.units[owner]:
            if section not in sl.KINDS:
                raise ValueError(f'unsupported ARM9 section {section}')
            key = f'{Path(owner).stem}.o({section})'
            spans.append(Span(lo, hi - lo, None if section == '.bss' else lo - info['base'],
                              substitutions.get(key, [key])))
    symbols = layout.symbols or sl.symbols_by_name(port.load_symbols(model / 'symbols.txt'))
    aliases = {name: sym.addr for name, sym in symbols.items()}
    for name, value, odd in re.findall(r'^(\S+) = (0x[\da-fA-F]+)(\|1)?;', (model / 'lcf_aliases.txt').read_text(), re.M):
        aliases[name] = int(value, 0) | bool(odd)
    return objects, spans, aliases, checks, ROOT / info['rom'], port.Relocs(port.load_relocs(model / 'relocs.txt'))


def native_row(module, target, region):
    rows = native.native_functions(module=module, region=region)
    shift = native.ARM9I_BASES[region] - native.ARM9I_BASES['pal'] if module == 'arm9i' else 0
    address = int(target, 0) + shift if target.lower().startswith('0x') else None
    row = next((r for r in rows if r['name'] == target or r['address'] == address), None)
    if not row:
        raise ValueError(f'no registered {module} function {target!r} (use exact name or PAL address)')
    if module == 'arm7i':
        with (ROOT / 'dsd/arm7i/functions.tsv').open() as stream:
            modes = {int(r['address'], 0): r['mode'] for r in csv.DictReader(stream, delimiter='\t')}
    elif module == 'arm9i':
        modes = {a + shift: mode for a, (mode, _) in vm.dsd_symbols(module).items()}
    if module != 'arm7':
        for r in rows:
            r['mode'] = modes[r['address']]
    return row, rows


def native_scope(work, region, module, target, candidate):
    row, rows = native_row(module, target, region)
    source, name, address = row['source'], row['name'], row['address']
    config = native.layout(module, region)
    profile = native.native_source_profiles(ROOT, module).get(source, {})
    version = profile.get('compiler', row.get('compiler', vm.VERSION))
    flags = profile.get('flags', config.get('flags', native.FLAGS)) + f" -D{config['selector']}={row['index']}"
    if module == 'arm9i':
        flags += f" -i {wire(ROOT)['src']}/arm9i"
    obj = compile_unit(work, source, candidate, version, flags)
    data = obj.read_bytes()
    elf = ELFFile(io.BytesIO(data))
    symbols = list(elf.get_section_by_name('.symtab').iter_symbols())
    allocated = [i for i, s in enumerate(elf.iter_sections()) if s['sh_flags'] & 2 and s['sh_size']]
    defined = [s for s in symbols if s['st_shndx'] in allocated and s['st_info']['bind'] == 'STB_GLOBAL']
    if len(allocated) != 1 or len(defined) != 1 or defined[0].name != name or \
            defined[0]['st_info']['type'] != 'STT_FUNC' or sl.symbol_value(defined[0]):
        raise ValueError(f'{name}: expected one native function and no other storage')
    index = allocated[0]
    text = elf.get_section(index)
    if text.name != '.text' or not text['sh_flags'] & 4 or text['sh_size'] != defined[0]['st_size']:
        raise ValueError(f'{name}: native function does not own the whole text section')
    thumb = any(s.name == '$t' and s['st_shndx'] == index and not s['st_value'] for s in symbols)
    if thumb != (row['mode'] == 'thumb'):
        raise ValueError(f'{name}: expected {row["mode"]} mode')
    if thumb and address % 4 and text['sh_addralign'] == 4:
        # Same halfword placement correction as link_arm7.link; no text changes.
        data = bytearray(data)
        struct.pack_into('<I', data, elf['e_shoff'] + index * elf['e_shentsize'] + 32, 2)
    modes = native.module_externals(module, region)
    aliases = native.linker_aliases(ROOT / f'dsd/{module}/lcf_aliases.txt')
    if aliases.keys() & modes.keys() or any(r['name'] in modes or r['name'] in aliases for r in rows):
        raise ValueError('native alias shadows a registered symbol')
    if module != 'arm9i':
        modes.update(native.arm_aliases(modes, aliases))
    modes.update({r['name']: (r['mode'], r['address']) for r in rows})
    thumbs = {s: a for s, (k, a) in modes.items() if k == 'thumb'}
    arms = {s: a for s, (k, a) in modes.items() if k == 'arm'}
    if module == 'arm9i':
        data = iw.annotate(data, thumbs, arms)[0]
    elif crossing := native.mode_crossing_calls(data, thumbs, arms):
        raise ValueError(f'ARMv4T relocation across ARM/Thumb: {crossing}')
    aliases.update({s: a for s, (_, a) in modes.items()})
    span = Span(address, row['size'], row['offset'], [f'{obj.name}(.text)'])
    checks = [dict(symbol=name, address=address, size=text['sh_size'], local=False)]
    return ({obj.name: native.thumb_pointer_addends(data, set(thumbs))}, [span], aliases, checks,
            native.reference_path(region, module), None)


def inputs(objects, spans, aliases):
    """Collect only live relocations (native -sym on also emits debug RELA tables)."""
    defined, undefined, references = set(), set(), []
    clauses = {c for span in spans for c in span.clauses}
    for filename, data in objects.items():
        elf = ELFFile(io.BytesIO(data))
        symbols = list(elf.get_section_by_name('.symtab').iter_symbols())
        anchors = {}
        for symbol in symbols:
            index = symbol['st_shndx']
            if not symbol.name or symbol.name.startswith('$') or symbol['st_info']['type'] == 'STT_SECTION':
                continue
            if symbol['st_info']['bind'] != 'STB_LOCAL':
                (undefined if index == 'SHN_UNDEF' else defined).add(symbol.name)
            if isinstance(index, int):
                anchors.setdefault(index, symbol)
        for section in elf.iter_sections():
            if section['sh_flags'] & 2 and section['sh_size'] and f'{filename}({section.name})' not in clauses:
                raise ValueError(f'{filename}: unplaced allocated section {section.name}')
            if section['sh_type'] not in ('SHT_REL', 'SHT_RELA') or not section['sh_size']:
                continue
            index = section['sh_info']
            if not elf.get_section(index)['sh_flags'] & 2:
                continue
            if index not in anchors:
                raise ValueError(f'{filename}: cannot locate relocation section #{index}')
            anchor = anchors[index]
            for rel in section.iter_relocations():
                kind = rel['r_info_type']
                if kind:
                    target = symbols[rel['r_info_sym']].name
                    references.append((anchor.name, rel['r_offset'] - sl.symbol_value(anchor),
                                       f'type={kind} {target} add={rel.entry.get("r_addend", "implicit")}'))
    missing = undefined - defined - aliases.keys()
    if missing:
        raise ValueError(f'unresolved relocation symbols: {sorted(missing)}')
    return {s: aliases[s] for s in sorted(undefined - defined)}, references


def bind_labels(data, labels):
    """ADS imports .L names that mwld's LCF grammar cannot spell. Give just those
    undefined symbols their regional SHN_ABS values; leave all relocations intact."""
    table = ELFFile(io.BytesIO(data)).get_section_by_name('.symtab')
    output = bytearray(data)
    for index, symbol in enumerate(table.iter_symbols()):
        if symbol['st_shndx'] == 'SHN_UNDEF' and symbol.name in labels:
            entry = table['sh_offset'] + index * table['sh_entsize']
            struct.pack_into('<I', output, entry + 4, labels[symbol.name])
            struct.pack_into('<H', output, entry + 14, 0xfff1)
    return output


def link(work, objects, spans, aliases, checks):
    """One fixed memory per noncontiguous span; no gap objects or whole ROM link."""
    if not spans or any(s.size <= 0 for s in spans):
        raise ValueError('empty physical scope')
    externals, references = inputs(objects, spans, aliases)
    labels = {s: v for s, v in externals.items() if s.startswith('.')}
    script = ['MEMORY {', *(f' M{i} : ORIGIN = {s.address:#010x}' for i, s in enumerate(spans)), '}', 'SECTIONS {']
    script.extend(f' {name} = {address:#010x};' for name, address in externals.items() if name not in labels)
    for i, span in enumerate(spans):
        script += [f' .slot{i} : {{ ALIGNALL(1);', *span.clauses, f' }} > M{i}']
    (work / 'scope.lcf').write_text('\n'.join([*script, '}\n']))
    (work / 'no-entry.args').write_text('-main ""\n')
    for filename, data in objects.items():
        (work / filename).write_bytes(bind_labels(data, labels) if labels else data)
    result = subprocess.run([cm.CCBIN / 'wibo', cm.CCBIN / f'mwccarm/{vm.VERSION}/mwldarm.exe',
                             '@no-entry.args', '-nodead', '-o', 'scope.elf', 'scope.lcf', *objects],
                            cwd=work, text=True, capture_output=True, errors='replace')
    if result.returncode:
        raise ValueError(result.stdout + result.stderr)
    path = work / 'scope.elf'
    if checks:
        sl.verify_link({'checks': checks}, path)
    with path.open('rb') as stream:
        elf = ELFFile(stream)
        locations, markers = {}, {}
        for symbol in elf.get_section_by_name('.symtab').iter_symbols():
            if isinstance(symbol['st_shndx'], int):
                address = sl.symbol_value(symbol)
                locations.setdefault(symbol.name, set()).add(address)
                if symbol.name in ('$a', '$t', '$d'):
                    markers[address] = symbol.name
        sites = {}
        for anchor, delta, description in references:
            if len(locations.get(anchor, ())) != 1:
                raise ValueError(f'ambiguous or missing relocation anchor: {anchor}')
            sites[next(iter(locations[anchor])) + delta] = description
        loads = {s['p_vaddr']: s for s in elf.iter_segments() if s['p_type'] == 'PT_LOAD'}
        if set(loads) != {s.address for s in spans}:
            raise ValueError('linked addresses differ from scope')
        pieces = []
        for span in spans:
            segment = loads[span.address]
            if span.offset is None:
                if segment['p_filesz'] or segment['p_memsz'] != span.size:
                    raise ValueError(f'BSS placement differs at {span.address:#x}')
            elif segment['p_filesz'] != segment['p_memsz']:
                raise ValueError(f'uninitialized storage at {span.address:#x}')
            pieces.append(segment.data())
    return pieces, sites, markers


@dataclass
class LinkedBytes:
    address: int
    data: bytes

    def u16(self, site):
        return struct.unpack_from('<H', self.data, site - self.address)[0]

    def u32(self, site):
        return struct.unpack_from('<I', self.data, site - self.address)[0]


def compare(span, got, want, sites, markers, model):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM, CS_MODE_THUMB
    base = span.address
    if len(want) != span.size:
        raise ValueError(f'incomplete target at {base:#x}')
    bad = {}
    for site, description in sites.items():
        off = site - base
        if 0 <= off < max(len(got), len(want)) and got[off:off+4] != want[off:off+4]:
            bad[site] = description
    if model is not None:
        image = LinkedBytes(base, got)
        for site in model.sites(base, base + span.size):
            rel = model[site]
            if site + 4 > base + len(got) or port.site_kind(image, site, rel.kind) != rel.kind or \
                    port.decode(image, site, rel.kind) != rel.to + rel.add:
                bad[site] = f'{bad.get(site, "")} expected {rel.kind} -> {rel.to + rel.add:#010x}'
    for site, detail in sorted(bad.items()):
        print(f'  relocation mismatch {site:#010x}: {detail}')
    diff = abs(len(got) - len(want)) + sum(a != b for a, b in zip(got, want))
    print(f'  {base:#010x} linked={len(got)} target={span.size} differing_bytes={diff} relocation_mismatches={len(bad)}')
    if diff:
        decoders = {'$a': Cs(CS_ARCH_ARM, CS_MODE_ARM), '$t': Cs(CS_ARCH_ARM, CS_MODE_THUMB)}
        mode, off = '$d', 0
        while off < max(len(got), len(want)):
            site = base + off
            mode = markers.get(site, mode)
            def instruction(data):
                if mode != '$d':
                    ins = next(decoders[mode].disasm(data[off:off+4], site), None)
                    if ins:
                        return ins.size, f'{ins.mnemonic} {ins.op_str}'
                return (2 if mode == '$t' else 4), ''
            size, expected = instruction(want)
            actual_size, actual = instruction(got)
            a, b = got[off:off+actual_size], want[off:off+size]
            if got[off:off+size] != b:
                print(f'    {site:#010x} {a.hex() or "-"} {actual} | {b.hex() or "-"} {expected}')
            off += size
    return not diff and not bad


def verify(work, region, module, target, candidate):
    scope = arm9_scope(work, region, target, candidate) if module == 'arm9' else \
        native_scope(work, region, module, target, candidate)
    objects, spans, aliases, checks, reference, model = scope
    pieces, sites, markers = link(work, objects, spans, aliases, checks)
    passed = True
    with reference.open('rb') as stream:
        for span, got in zip(spans, pieces, strict=True):
            if span.offset is None:
                print(f'  {span.address:#010x} BSS extent={span.size} (no ROM payload)')
                continue
            stream.seek(span.offset)
            passed &= compare(span, got, stream.read(span.size), sites, markers, model)
    print(f'{region} {module} {target}: {"PASS" if passed else "FAIL"} ({len(sites)} object relocations)')
    return passed


def write_patch(path, source, before, after):
    if before == after:
        raise ValueError('candidate is unchanged')
    lines = difflib.diff_bytes(difflib.unified_diff, before.splitlines(True), after.splitlines(True),
                               f'a/{source}'.encode(), f'b/{source}'.encode())
    with path.open('xb') as stream:
        for line in lines:
            stream.write(line)
            if not line.endswith(b'\n'):
                stream.write(b'\n\\ No newline at end of file\n')


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('target', help='ARM9 src/path or native symbol / PAL 0xaddress')
    parser.add_argument('--module', choices=('arm9', *native.LAYOUTS), default='arm9')
    parser.add_argument('--region', choices=(*REGIONS, 'all'), default='all')
    parser.add_argument('--candidate', type=Path)
    parser.add_argument('--patch', type=Path)
    args = parser.parse_args(argv)
    if args.patch and not args.candidate:
        parser.error('--patch requires --candidate')
    if args.module == 'arm9' and (not args.target.startswith('src/') or '..' in Path(args.target).parts):
        parser.error('ARM9 target must be a modeled src/ path')
    print('Scoped check only: parent must still run full regional verification.', file=sys.stderr)
    try:
        candidate = args.candidate.read_bytes() if args.candidate else None
        if args.patch:
            source = args.target if args.module == 'arm9' else native_row(args.module, args.target, 'pal')[0]['source']
            before = (ROOT / source).read_bytes()
        passed = True
        for region in REGIONS if args.region == 'all' else (args.region,):
            with tempfile.TemporaryDirectory(dir=temp_scratch_dir('scoped-link')) as directory:
                passed &= verify(Path(directory), region, args.module, args.target, candidate)
        if passed and args.patch:
            write_patch(args.patch, source, before, candidate)
        return int(not passed)
    except (ValueError, OSError, ELFError, KeyError) as error:
        print(f'scoped-link FAIL: {error}', file=sys.stderr)
        return 2


if __name__ == '__main__':
    sys.exit(main())
