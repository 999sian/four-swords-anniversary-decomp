#!/usr/bin/env python3
"""Exercise real ELF section routing, regional anchors, coverage and weak equality."""
import copy
import json
import struct
import tempfile
from pathlib import Path

from source_layout import Layout, Object, account, prepare, rename_sections
import check_unit_sizes


def elf_object(records, relocation=None):
    """Build an ELF32/ARM fixture, including real symbol/RELA tables (no compiler)."""
    strings = bytearray(b'\0')
    symbols = [bytes(16)]
    ordered = sorted(enumerate(records, 4), key=lambda value: value[1].get('bind', 1) != 0)
    symbol_indices = {}
    for index, record in ordered:
        symbol_indices[record['symbol']] = len(symbols)
        name = len(strings)
        strings.extend(record['symbol'].encode() + b'\0')
        size = record.get('symbol_size', record['size'])
        info = record.get('bind', 1) * 16 + (2 if record['flags'] & 4 else 1)
        symbols.append(struct.pack('<IIIBBH', name, record.get('value', 0), size, info, 0, index))
    first_global = 1 + sum(r.get('bind', 1) == 0 for r in records)
    sections = [('', 0, 0, b'', 0, 0, 0, 0), ('.shstrtab', 3, 0, b'', 0, 0, 1, 0),
                ('.strtab', 3, 0, bytes(strings), 0, 0, 1, 0),
                ('.symtab', 2, 0, b''.join(symbols), 2, first_global, 4, 16)]
    for record in records:
        data = record.get('data', bytes([record.get('fill', 0x34)]) * record['size'])
        sections.append((record['name'], 8 if record.get('bss') else 1, record['flags'], data, 0, 0,
                         record.get('align', 4), 0))
    if relocation:
        section, offset, target, kind, *addends = relocation
        data = struct.pack('<IIi', offset, symbol_indices[target] * 256 + kind, addends[0] if addends else 0)
        sections.append(('.rela.data', 4, 0, data, 3, section, 4, 12))
    names = bytearray(b'\0')
    offsets = []
    for name, *_ in sections:
        offsets.append(len(names))
        names.extend(name.encode() + b'\0')
    sections[1] = ('.shstrtab', 3, 0, bytes(names), 0, 0, 1, 0)
    result = bytearray(bytes(52))
    headers = []
    for n, (_, kind, flags, data, link, info, align, entsize) in enumerate(sections):
        result.extend(bytes((-len(result)) % max(1, align)))
        position = len(result)
        if kind != 8:
            result.extend(data)
        headers.append(struct.pack('<10I', offsets[n], kind, flags, 0, position, len(data),
                                   link, info, align, entsize))
    result.extend(bytes((-len(result)) % 4))
    shoff = len(result)
    result.extend(b''.join(headers))
    ident = b'\x7fELF\x01\x01\x01' + bytes(9)
    struct.pack_into('<16sHHIIIIIHHHHHH', result, 0, ident, 1, 40, 1, 0, 0, shoff, 0,
                     52, 0, 0, 40, len(sections), 1)
    return bytes(result)


def rejected(call):
    try:
        call()
    except ValueError:
        return
    raise AssertionError('accepted invalid input')


def main():
    # Thumb atoms can end on a halfword while the next input still requires word alignment.
    with tempfile.TemporaryDirectory() as directory:
        path = Path(directory) / 'thumb-alignment.o'
        path.write_bytes(elf_object([
            dict(name='.text', symbol='thumb_a', size=18, flags=6),
            dict(name='.data', symbol='table', size=8, flags=3),
            dict(name='.text', symbol='thumb_b', size=2, flags=6),
            dict(name='.text', symbol='arm_c', size=4, flags=6),
        ]))
        assert check_unit_sizes.text_size(path) == 28

    records = [dict(name='.text', symbol='ordinary', size=4, flags=6),
               dict(name='.manual_ctor', symbol='ctor', size=4, flags=6, bind=13),
               dict(name='.data', symbol='table_a', size=4, flags=3),
               dict(name='.data', symbol='table_b', size=4, flags=3),
               dict(name='.ctor', symbol='.p__sinit_owner', size=4, flags=3, bind=0),
               dict(name='.init', symbol='__sinit_owner', size=4, flags=6, bind=0),
               dict(name='.bss', symbol='storage', size=4, flags=3, bss=True)]
    data = elf_object(records, (6, 0, 'ordinary', 2))
    obj = Object(data)
    index = obj.select({'symbol': 'table_b'})
    rejected(lambda: obj.select({'section': '.data'}))
    renamed = Object(rename_sections(data, {index: '.unique_table'}))
    assert renamed.select({'symbol': 'table_b'}) == index
    assert renamed.sections[index].name == '.unique_table'
    assert len(obj.sections) == len(renamed.sections)
    assert all(a.data() == b.data() for n, (a, b) in enumerate(zip(obj.sections, renamed.sections)) if n != 1)
    partial = copy.deepcopy(records)
    partial[2]['symbol_size'] = 2
    compound = Object(elf_object(partial))
    assert compound.sections[compound.select({'symbol': 'table_a'})]['sh_size'] == 4
    for offset in (1, 2):
        partial[2]['value'] = offset
        rejected(lambda: Object(elf_object(partial)).select({'symbol': 'table_a'}))
    rejected(lambda: Object(elf_object(records, (6, 3, 'ordinary', 2))))
    rejected(lambda: Object(elf_object(records, (6, 0, 'ordinary', 99))))

    with tempfile.TemporaryDirectory(prefix='source-layout-') as directory:
        root = Path(directory)
        pal = root / 'pal'
        regional = root / 'regional'
        build = root / 'build'
        source = 'src/owner.cpp'
        (root / source).parent.mkdir(parents=True)
        (root / source).touch()
        spans = [('src/owner.cpp', '.text', 0x1000, 0x1004, 'ordinary'),
                 ('src/neighbor.s', '.text', 0x1004, 0x1008, 'neighbor'),
                 ('src/ctor.s', '.text', 0x1008, 0x100c, 'ctor'),
                 ('src/table_b.s', '.data', 0x2000, 0x2004, 'table_b'),
                 ('src/table_a.s', '.data', 0x2004, 0x2008, 'table_a'),
                 ('src/registration.s', '.data', 0x2008, 0x200c, 'registration'),
                 ('src/startup.s', '.data', 0x200c, 0x2010, 'startup'),
                 ('src/storage.s', '.bss', 0x3000, 0x3004, 'storage')]
        routes = []
        for owner, section, lo, hi, symbol in spans[2:]:
            selector = {'section': '.ctor'} if symbol == 'registration' else \
                       {'section': '.init'} if symbol == 'startup' else {'symbol': symbol}
            route = dict(owner=owner, section=section, start={'symbol': symbol},
                         end={'symbol': symbol, 'offset': hi-lo}, inputs=[dict(source=source, **selector)])
            if symbol == 'startup':
                route['kind'] = 'code'  # Executable startup lives inside physical ROM .data.
            routes.append(route)
        manifest = root / 'layout.json'
        manifest.write_text(json.dumps({'routes': routes}))
        for model, shifts in [(pal, {'.text': 0, '.data': 0, '.bss': 0}),
                              (regional, {'.text': 0x40, '.data': 0x80, '.bss': 0xc0})]:
            model.mkdir()
            head = ''.join(f'    {s} start:{a+shifts[s]:#x} end:{b+shifts[s]:#x} kind:{k} align:4\n'
                           for s, a, b, k in [('.text', 0x1000, 0x1010, 'code'),
                                              ('.data', 0x2000, 0x2010, 'data'),
                                              ('.bss', 0x3000, 0x3004, 'bss')])
            body = ''.join(f'{u}:\n    {s} start:{a+shifts[s]:#x} end:{b+shifts[s]:#x}\n\n'
                           for u, s, a, b, _ in spans)
            symbols = ''.join(f'{name} kind:data(any) addr:{a+shifts[s]:#010x}\n'
                              for _, s, a, _, name in spans)
            (model / 'delinks.txt').write_text(head + '\n' + body)
            (model / 'symbols.txt').write_text(symbols)
        layout = Layout(pal, manifest, pal)
        sources, owners = layout.select([source], root)
        assert sources == [source] and 'src/neighbor.s' not in owners
        assert layout.executable_sizes()[source] == 12  # Includes .manual_ctor AND .init.
        assert sum(sum(s.values()) for s in layout.source_sizes().values()) == sum(b-a for _, _, a, b, _ in spans)
        projected = Layout(regional, manifest, pal)
        assert projected.routes[0]['lo'] == 0x1048 and projected.routes[1]['lo'] == 0x2080
        stale = root / 'stale-regional'
        stale.mkdir()
        (stale / 'delinks.txt').write_text((pal / 'delinks.txt').read_text().split('src/ctor.s:')[0])
        assert Layout(stale, manifest, pal, selection=True).select([source], root) == (sources, owners)
        absent = root / 'not-generated-regional'
        assert Layout(absent, manifest, pal, selection=True).select([source], root) == (sources, owners)
        assert not absent.exists()  # Selecting prerequisites never generates a model.
        try:
            Layout(absent, manifest, pal)
        except FileNotFoundError:
            pass
        else:
            raise AssertionError('placement accepted an absent regional model')
        names, checks, substitutions = account(layout, sources, owners, {source: obj})
        assert names[source][obj.select({'symbol': 'table_a'})] != names[source][index]
        assert any(row['symbol'] == '__sinit_owner' and row['address'] == 0x200c for row in checks)
        assert any(row['symbol'] == '.p__sinit_owner' and row['address'] == 0x2008 for row in checks)
        hidden = Object(elf_object(records + [dict(name='.hidden_exec', symbol='unexpected', size=4, flags=6)]))
        rejected(lambda: account(layout, sources, owners, {source: hidden}))
        larger = copy.deepcopy(records)
        larger[1]['size'] = 8
        rejected(lambda: account(layout, sources, owners, {source: Object(elf_object(larger))}))
        duplicate = copy.deepcopy(layout)
        duplicate.routes[-1]['inputs'] = duplicate.routes[0]['inputs']
        rejected(lambda: account(duplicate, sources, owners, {source: obj}))
        overlap = copy.deepcopy(layout)
        overlap.units['src/overlap.s'] = [('.data', 0x2000, 0x2004)]
        from source_layout import project
        rejected(lambda: project(overlap.routes, overlap.units, overlap.symbols))
        object_path = build / Path(source).with_suffix('.o')
        object_path.parent.mkdir(parents=True)
        object_path.write_bytes(data)
        from check_unit_sizes import routed_checks, text_size
        from gen_data_unit import generate
        from gen_bss_unit import bss_units
        from verify_data import claim_extent, data_symbol
        from audit_public import read_model
        assert text_size(object_path) == 12
        contents = {'dsd/arm9/delinks.txt': (pal / 'delinks.txt').read_text(),
                    'dsd/arm9/symbols.txt': (pal / 'symbols.txt').read_text(),
                    'dsd/arm9/source_layout.json': manifest.read_text()}
        provider_ranges, modeled_functions = read_model(contents, 'arm9')
        assert sum(b-a for a, b in provider_ranges[source]) == 12
        assert modeled_functions == []  # Routing does not manufacture semantic/function claims.
        rejected(lambda: generate(0x2000, 0x2004, 'src/table_b.s', routes))
        bss_models = [((0x3000, 0x3004), {'src/storage.s': {'.bss': (0x3000, 0x3004)}},
                       [(0x3000, 'storage')])] * 3
        assert bss_units(bss_models, {'src/storage.s'}) == {}
        physical_units = {u: {s: (a, b) for s, a, b in ss} for u, ss in layout.units.items()}
        claim = dict(source=source, symbol='table_a', bytes='4', understood_bytes='0')
        claim_model = dict(by_name={'table_a': [('table_a', 'data', 0x2004)]}, relocs=[])
        assert claim_extent(claim_model, physical_units, claim, layout=layout) == (0x2004, 4)
        rejected(lambda: claim_extent(claim_model, physical_units, dict(claim, source='src/table_a.s'),
                                      layout=layout))
        weak_data = build / 'weak-data.o'
        weak_data.write_bytes(elf_object([dict(name='.data', symbol='weak_vt', size=4, flags=3, bind=13)]))
        assert data_symbol(weak_data, 'weak_vt', 4) == bytes([0x34]) * 4
        delinks = build / 'delinks/src'
        delinks.mkdir(parents=True)
        for unit, *_ in spans:
            (delinks / Path(unit).with_suffix('.o').name).write_bytes(data)
        lcf = root / 'arm9.lcf'
        lcf.write_text('\n'.join(f'        {Path(u).stem}.o({s})' for u, s, *_ in spans) + '\n')
        output = build / 'link-src'
        report = prepare(layout, build, output, lcf, [source], root)
        object_list = (output / 'objects.txt').read_text().splitlines()
        assert str(delinks / 'neighbor.o') in object_list
        assert len(object_list) == 2 and report['physical_owners'] == owners
        assert (output / 'arm9.lcf').read_text().count('neighbor.o(.text)') == 1

        # A vtable TU can emit a thunk between two functions owned by another TU.
        mixed = copy.deepcopy(layout)
        mixed.units = {source: [('.text', 0x1000, 0x100c)]}
        mixed_route = dict(owner=source, section='.text', kind='code',
                           start={'symbol': 'ordinary'}, end={'symbol': 'ctor', 'offset': 4},
                           inputs=[dict(source=source, symbol='ordinary'),
                                   dict(source='src/vtable.cpp', symbol='neighbor'),
                                   dict(source=source, symbol='ctor')])
        mixed.routes = project([mixed_route], mixed.units, mixed.symbols)
        assert mixed.executable_sizes() == {source: 8, 'src/vtable.cpp': 4}
        assert mixed.source_sizes()[source]['.text'] == 8
        mixed_contents = contents.copy()
        mixed_contents['dsd/arm9/delinks.txt'] = f'{source}:\n    .text start:0x1000 end:0x100c\n'
        mixed_contents['dsd/arm9/source_layout.json'] = json.dumps({'routes': [mixed_route]})
        assert read_model(mixed_contents, 'arm9')[0] == {
            source: [(0x1000, 0x1004), (0x1008, 0x100c)], 'src/vtable.cpp': [(0x1004, 0x1008)]}

        # Both real ELF weak sections remain inputs; only normal mwld may coalesce them.
        weak = Object(elf_object([dict(name='.text', symbol='D1', size=4, flags=6, bind=13)]))
        weak_layout = copy.deepcopy(layout)
        weak_layout.units = {'src/dtor.s': [('.text', 0x1000, 0x1004)]}
        route = dict(owner='src/dtor.s', section='.text', kind='code', lo=0x1000, hi=0x1004,
                     inputs=[{'source': s, 'symbol': 'D1'} for s in ('src/a.cpp', 'src/b.cpp')])
        weak_layout.routes = [route]
        assert weak_layout.executable_sizes()['src/a.cpp'] == 4
        assert 'src/b.cpp' not in weak_layout.source_sizes()
        weak_layout.by_owner = {('src/dtor.s', '.text'): route}
        weak_names, weak_checks, clauses = account(weak_layout, ['src/a.cpp', 'src/b.cpp'],
                                                  ['src/dtor.s'], {'src/a.cpp': weak, 'src/b.cpp': weak})
        assert len(clauses['dtor.o(.text)']) == 2
        assert len({r['address'] for r in weak_checks}) == 1
        weak_layout.sources = {'src/a.cpp', 'src/b.cpp'}
        for path in weak_layout.sources:
            (root / path).touch()
        assert routed_checks(weak_layout, build, allow_missing=True, root=root)[0] == []
        (build / 'src/a.o').write_bytes(weak.data)
        incomplete = routed_checks(weak_layout, build, allow_missing=True, root=root)[0]
        assert incomplete
        (build / 'src/b.o').write_bytes(weak.data)
        assert routed_checks(weak_layout, build, allow_missing=True, root=root)[0] == []
        changed = Object(elf_object([dict(name='.text', symbol='D1', size=4, flags=6, bind=13, fill=0x35)]))
        rejected(lambda: account(weak_layout, ['src/a.cpp', 'src/b.cpp'], ['src/dtor.s'],
                                 {'src/a.cpp': weak, 'src/b.cpp': changed}))
        same_bytes = [dict(name='.text', symbol='D1', size=4, flags=6, bind=13)]
        reloc_a = Object(elf_object(same_bytes, (4, 0, 'D1', 2, 0)))
        reloc_b = Object(elf_object(same_bytes, (4, 0, 'D1', 2, 4)))
        rejected(lambda: account(weak_layout, ['src/a.cpp', 'src/b.cpp'], ['src/dtor.s'],
                                 {'src/a.cpp': reloc_a, 'src/b.cpp': reloc_b}))
        self_owned = copy.deepcopy(layout)
        self_owned.units = {source: [('.bss', 0x3000, 0x3004)]}
        self_route = dict(owner=source, section='.bss', kind='bss', lo=0x3000, hi=0x3004,
                          inputs=[{'source': source, 'symbol': 'storage'}])
        self_owned.routes, self_owned.by_owner = [self_route], {(source, '.bss'): self_route}
        self_owned.sources = {source}
        assert self_owned.select([source], root) == ([source], [source])
        storage = Object(elf_object([dict(name='.bss', symbol='storage', size=4, flags=3, bss=True)]))
        account(self_owned, [source], [source], {source: storage})
        assert self_owned.source_sizes()[source]['.bss'] == 4
        # A routed physical owner may still compile its other, implicit sections.
        implicit = copy.deepcopy(layout)
        implicit.units = {'src/b.cpp': [('.text', 0x1000, 0x1004), ('.data', 0x2000, 0x2004)]}
        route = dict(owner='src/b.cpp', section='.data', kind='data', lo=0x2000, hi=0x2004,
                     inputs=[{'source': 'src/a.cpp', 'symbol': 'table'}])
        implicit.routes, implicit.by_owner = [route], {('src/b.cpp', '.data'): route}
        table = Object(elf_object([dict(name='.data', symbol='table', size=4, flags=3)]))
        body = [dict(name='.text', symbol='body', size=4, flags=6)]
        account(implicit, ['src/a.cpp', 'src/b.cpp'], ['src/b.cpp'],
                {'src/a.cpp': table, 'src/b.cpp': Object(elf_object(body))})
        extra = Object(elf_object(body + [dict(name='.hidden', symbol='extra', size=4, flags=6)]))
        rejected(lambda: account(implicit, ['src/a.cpp', 'src/b.cpp'], ['src/b.cpp'],
                                 {'src/a.cpp': table, 'src/b.cpp': extra}))
    print('source-layout: ELF routing/coverage/region/weak checks PASS')


if __name__ == '__main__':
    main()
