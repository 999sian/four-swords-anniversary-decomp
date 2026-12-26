#!/usr/bin/env python3
"""Route whole compiled input sections through the normal DSD ARM9 source link.

Optional dsd/arm9/source_layout.json contains {"routes": [...]} entries:
  {"owner": "src/layout/ctor.s", "section": ".text",
   "start": {"symbol": "NativeCtor"},
   "end": {"symbol": "NativeCtor", "offset": 16},
   "inputs": [{"source": "src/owner.cpp", "section": ".native_ctor"}]}
An input selects exactly one whole allocated section, by unique section name or
by a defining symbol at its start (including every trailing object in that atom).
Endpoints resolve by canonical symbol name
in PAL and the generated regional model; each route must exactly fill its
physical owner's modeled section. Repeated weak inputs may coalesce only when
their complete bytes, definitions and symbolic relocations agree.
"""
import argparse
import hashlib
import io
import json
import re
import struct
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / 'dsd/arm9/source_layout.json'
WEAK = {'STB_WEAK', 'STB_LOPROC'}  # 13 is CodeWarrior's weak binding.
KINDS = {'.text': 'code', '.data': 'data', '.bss': 'bss'}

def symbol_value(symbol):
    return symbol['st_value'] & ~1 if symbol['st_info']['type'] == 'STT_FUNC' else symbol['st_value']



def read_routes(path=MANIFEST):
    if not path.exists():
        return []
    data = json.loads(path.read_text())
    if not isinstance(data, dict) or set(data) != {'routes'} or not isinstance(data['routes'], list):
        raise ValueError(f'{path}: expected {{"routes": [...]}}')
    for row in data['routes']:
        required = {'owner', 'section', 'start', 'end', 'inputs'}
        if set(row) not in (required, required | {'kind'}) or \
                not re.fullmatch(r'\.\w+', row['section']) or row.get('kind', 'data') not in KINDS.values():
            raise ValueError(f'{path}: invalid route: {row}')
        for source in [row['owner'], *(v.get('source', '') for v in row['inputs'])]:
            p = Path(source)
            if not source.startswith('src/') or p.as_posix() != source or '..' in p.parts or \
                    re.search(r'\s|[()*?]', source) or p.suffix not in ('.c', '.cpp', '.s'):
                raise ValueError(f'{path}: invalid source/owner path {source!r}')
        if not row['inputs']:
            raise ValueError(f'{path}: empty route inputs')
        for value in row['inputs']:
            if set(value) not in ({'source', 'section'}, {'source', 'symbol'}):
                raise ValueError(f'{path}: input needs source and exactly one section/symbol selector')
    return data['routes']


def symbols_by_name(symbols):
    out = {}
    for symbol in symbols:
        if symbol.name in out:
            raise ValueError(f'duplicate model symbol {symbol.name}')
        out[symbol.name] = symbol
    return out


def endpoint(spec, symbols):
    if not isinstance(spec, dict) or set(spec) not in ({'symbol'}, {'symbol', 'offset'}):
        raise ValueError(f'invalid symbolic endpoint {spec!r}')
    offset = spec.get('offset', 0)
    if type(offset) is not int or offset < 0 or spec['symbol'] not in symbols:
        raise ValueError(f'unresolved symbolic endpoint {spec!r}')
    symbol = symbols[spec['symbol']]
    if symbol.kind == 'function' and offset > symbol.size:
        raise ValueError(f'endpoint exceeds modeled function {spec["symbol"]}')
    return symbol.addr + offset


def project(routes, units, symbols):
    """Resolve one canonical registry against either PAL or a regional model."""
    projected, seen = [], set()
    for route in routes:
        key = route['owner'], route['section']
        if key in seen:
            raise ValueError(f'duplicate physical route {key}')
        seen.add(key)
        lo, hi = endpoint(route['start'], symbols), endpoint(route['end'], symbols)
        expected = [(a, b) for section, a, b in units.get(route['owner'], []) if section == route['section']]
        if lo >= hi or expected != [(lo, hi)]:
            raise ValueError(f'{key}: symbolic span {lo:#x}..{hi:#x} differs from physical owner {expected}')
        for owner, spans in units.items():
            for section, a, b in spans:
                if (owner, section) != key and a < hi and lo < b:
                    raise ValueError(f'{key}: overlaps {owner} {section} {a:#x}..{b:#x}')
        projected.append(dict(route, lo=lo, hi=hi))
    return projected


def source_spans(route, symbols):
    """Split a physical span at emitter changes, counting coalesced symbols once."""
    source, lo = route['inputs'][0]['source'], route['lo']
    seen = set()
    for item in route['inputs']:
        name = item.get('symbol')
        if name is not None:
            if name in seen:
                continue
            seen.add(name)
        if item['source'] == source:
            continue
        if name not in symbols or not lo < symbols[name].addr < route['hi']:
            raise ValueError(f'{route["owner"]}: no modeled boundary for emitter change at {item}')
        boundary = symbols[name].addr
        yield source, lo, boundary
        source, lo = item['source'], boundary
    yield source, lo, route['hi']


class Layout:
    def __init__(self, model, manifest=MANIFEST, pal=None, selection=False):
        from region_port import load_delinks, load_symbols
        self.model = Path(model)
        self.routes = read_routes(Path(manifest))
        canonical = Path(pal) if pal else ROOT / 'dsd/arm9'
        model_path = self.model / 'delinks.txt'
        selection_from_pal = selection and not model_path.is_file()
        self.sections, rows = load_delinks(canonical / 'delinks.txt' if selection_from_pal else model_path)
        self.units = dict(rows)
        if len(self.units) != len(rows):
            raise ValueError('duplicate physical unit')
        self.symbols = {}
        if selection and self.routes:
            # Make selects prerequisites before regenerating regional models.
            # Selection uses paths only; prepare still validates both full layouts.
            pal_rows = rows if selection_from_pal else load_delinks(canonical / 'delinks.txt')[1]
            self.units = {**dict(pal_rows), **self.units}
        elif self.routes:
            self.symbols = symbols_by_name(load_symbols(self.model / 'symbols.txt'))
            _, pal_rows = load_delinks(canonical / 'delinks.txt')
            project(self.routes, dict(pal_rows), symbols_by_name(load_symbols(canonical / 'symbols.txt')))
            self.routes = project(self.routes, self.units, self.symbols)
            for route in self.routes:
                route.setdefault('kind', self.sections[route['section']][2])
        self.by_owner = {(r['owner'], r['section']): r for r in self.routes}
        self.sources = {i['source'] for r in self.routes for i in r['inputs']}

    def select(self, requested, root=ROOT):
        """Close source selection over every physical owner touched by an emitter."""
        owners, sources = set(), set()
        requested = list(requested) or sorted({u for u in self.units if (root / u).is_file()} | self.sources)
        for unit in requested:
            if unit not in self.units and unit not in self.sources:
                raise ValueError(f'{unit} is not a modeled unit or registered source; refusing vacuous swap')
            if unit in self.units:
                owners.add(unit)
            if unit in self.sources:
                sources.add(unit)
        while True:
            old = owners.copy(), sources.copy()
            for owner in sorted(owners):
                for section, _, _ in self.units[owner]:
                    route = self.by_owner.get((owner, section))
                    if route:
                        sources.update(i['source'] for i in route['inputs'])
                    else:
                        sources.add(owner)
            for source in sources:
                if source in self.units:
                    owners.add(source)
                owners.update(r['owner'] for r in self.routes if any(i['source'] == source for i in r['inputs']))
            if old == (owners, sources):
                break
        for source in sources:
            if not (root / source).is_file():
                raise ValueError(f'missing source {source}; split/reassign its remaining physical sections')
        return sorted(sources), sorted(owners)

    def source_sizes(self):
        """Account physical bytes once under their actual source, not a placeholder."""
        sizes = {u: {k: sum(b-a for s, a, b in spans if s == k) for k in self.sections}
                 for u, spans in self.units.items()}
        for route in self.routes:
            sizes[route['owner']][route['section']] -= route['hi'] - route['lo']
            for source, lo, hi in source_spans(route, self.symbols):
                sizes.setdefault(source, dict.fromkeys(self.sections, 0))[route['section']] += hi - lo
        return {u: s for u, s in sizes.items() if any(s.values())}

    def executable_sizes(self):
        sizes = {u: sum(b-a for s, a, b in spans if self.sections[s][2] == 'code')
                 for u, spans in self.units.items()}
        for route in self.routes:
            size = route['hi'] - route['lo']
            if self.sections[route['section']][2] == 'code':
                sizes[route['owner']] -= size
            if route['kind'] == 'code':
                for source, lo, hi in source_spans(route, self.symbols):
                    sizes[source] = sizes.get(source, 0) + hi - lo
        return sizes


class Object:
    def __init__(self, data):
        from elftools.elf.elffile import ELFFile
        self.data = data
        self.elf = ELFFile(io.BytesIO(data))
        if self.elf.elfclass != 32 or not self.elf.little_endian or self.elf['e_machine'] != 'EM_ARM' or \
                self.elf['e_type'] != 'ET_REL':
            raise ValueError('expected relocatable little-endian ARM ELF32')
        self.sections = list(self.elf.iter_sections())
        table = self.elf.get_section_by_name('.symtab')
        if table is None:
            raise ValueError('missing ELF symbol table')
        self.symbols = list(table.iter_symbols())
        symbol_index = next(n for n, s in enumerate(self.sections) if s.name == '.symtab')
        self.allocated = {n for n, s in enumerate(self.sections) if s['sh_flags'] & 2 and s['sh_size']}
        for n in self.allocated:
            section = self.sections[n]
            if section['sh_type'] not in ('SHT_PROGBITS', 'SHT_NOBITS') or \
                    (section['sh_type'] == 'SHT_NOBITS' and section['sh_flags'] & 4):
                raise ValueError(f'unsupported allocated section {section.name}: {section["sh_type"]}')
        for section in self.sections:
            if section['sh_type'] not in ('SHT_REL', 'SHT_RELA'):
                continue
            if section['sh_link'] != symbol_index:
                raise ValueError('relocation does not use the preserved ELF symbol table')
            if section['sh_info'] not in self.allocated:
                if section['sh_size']:
                    raise ValueError('relocation targets an unallocated/empty section')
                continue
            target = self.sections[section['sh_info']]
            for reloc in section.iter_relocations():
                if reloc['r_info_type'] not in (0, 1, 2, 3, 10, 28, 29) or \
                        reloc['r_offset'] + 4 > target['sh_size'] or reloc['r_info_sym'] >= len(self.symbols):
                    raise ValueError(f'unsupported/out-of-bounds relocation in {target.name}')

    def definitions(self, index):
        return [s for s in self.symbols if s['st_shndx'] == index and s.name and
                not s.name.startswith('$') and s['st_info']['type'] != 'STT_SECTION']

    def select(self, spec):
        if 'section' in spec:
            found = [n for n in self.allocated if self.sections[n].name == spec['section']]
        else:
            symbols = [s for s in self.symbols if s.name == spec['symbol'] and isinstance(s['st_shndx'], int)]
            if len(symbols) != 1:
                raise ValueError(f'not one defined input symbol: {spec}')
            symbol = symbols[0]
            found = [symbol['st_shndx']]
            if found[0] not in self.allocated or symbol_value(symbol) or \
                    symbol['st_info']['type'] == 'STT_SECTION' or \
                    not 0 < symbol['st_size'] <= self.sections[found[0]]['sh_size']:
                raise ValueError(f'symbol does not identify a whole allocated section at its start: {spec}')
        if len(found) != 1:
            raise ValueError(f'not one allocated input section: {spec}; use its unique whole-section symbol')
        return found[0]

    def fingerprint(self, index):
        section = self.sections[index]
        definitions = self.definitions(index)
        if not definitions or any(s['st_info']['bind'] not in WEAK for s in definitions):
            return None
        relocs = []
        for relsec in self.sections:
            if relsec['sh_type'] in ('SHT_REL', 'SHT_RELA') and relsec['sh_info'] == index:
                for reloc in relsec.iter_relocations():
                    symbol = self.symbols[reloc['r_info_sym']]
                    if not symbol.name or symbol['st_info']['type'] == 'STT_SECTION' or \
                            (symbol['st_info']['bind'] == 'STB_LOCAL' and symbol['st_shndx'] != index):
                        raise ValueError('cannot establish weak equality for anonymous/external-local relocation')
                    relocs.append((reloc['r_offset'], reloc['r_info_type'], symbol.name,
                                   reloc.entry.get('r_addend'), relsec['sh_type']))
        return (section['sh_type'], section['sh_flags'], section['sh_addralign'], section['sh_size'],
                section.data() if section['sh_type'] != 'SHT_NOBITS' else b'',
                tuple(sorted((s.name, s['st_value'], s['st_size'], s['st_info']['bind'],
                              s['st_info']['type'], tuple(s['st_other'].values())) for s in definitions)),
                tuple(sorted(relocs)))


def rename_sections(data, names):
    """Change only sh_name and shstrtab metadata; retain every section and index."""
    before = Object(data)
    if not names:
        return data
    strings_index = before.elf['e_shstrndx']
    strings = bytearray(before.sections[strings_index].data())
    output = bytearray(data)
    for index, name in sorted(names.items()):
        if index not in before.allocated or not re.fullmatch(r'\.[A-Za-z0-9_]+', name):
            raise ValueError('invalid allocated section rename')
        offset = len(strings)
        strings.extend(name.encode('ascii') + b'\0')
        struct.pack_into('<I', output, before.elf['e_shoff'] + index * before.elf['e_shentsize'], offset)
    header = before.elf['e_shoff'] + strings_index * before.elf['e_shentsize']
    struct.pack_into('<II', output, header + 16, len(output), len(strings))
    output.extend(strings)
    after = Object(bytes(output))
    for n, section in enumerate(before.sections):
        updated = after.sections[n]
        if n == strings_index:
            continue
        if section.data() != updated.data() or any(section[k] != updated[k] for k in section.header if k != 'sh_name'):
            raise ValueError('section rename changed ELF bytes/semantics')
        if updated.name != names.get(n, section.name):
            raise ValueError('section rename readback mismatch')
    return bytes(output)


def account(layout, sources, owners, objects):
    """Build actual input selections and prove complete allocated-byte coverage."""
    active = [r for r in layout.routes if r['owner'] in owners]
    touched = {i['source'] for r in active for i in r['inputs']}
    touched.update(r['owner'] for r in active if r['owner'] in sources)
    if not touched <= set(sources):
        raise ValueError('registered source missing from compiled selection')
    assigned, placements, names = {}, [], {s: {} for s in touched}
    for route in active:
        selected = []
        for spec in route['inputs']:
            source = spec['source']
            obj = objects[source]
            index = obj.select(spec)
            if (source, index) in assigned:
                raise ValueError(f'input section selected twice: {source} #{index}')
            assigned[source, index] = route['owner'], route['section']
            selected.append((source, index))
        placements.append((route, selected))
    for owner in owners:
        for section, lo, hi in layout.units[owner]:
            if (owner, section) in layout.by_owner:
                continue
            if owner not in touched:
                continue  # Unregistered source swaps retain their existing linker behavior.
            selected = [(owner, n) for n in sorted(objects[owner].allocated)
                        if objects[owner].sections[n].name == section and (owner, n) not in assigned]
            for value in selected:
                assigned[value] = owner, section
            placements.append((dict(owner=owner, section=section, lo=lo, hi=hi), selected))
    for source in touched:
        missing = objects[source].allocated - {n for s, n in assigned if s == source}
        if missing:
            raise ValueError(f'{source}: unplaced allocated sections ' + ', '.join(
                f'#{n} {objects[source].sections[n].name} ({objects[source].sections[n]["sh_size"]}B)' for n in sorted(missing)))
    checks, substitutions = [], {}
    for route, selected in placements:
        cursor, fingerprints, clauses, slots = route['lo'], {}, [], {}
        # Give a routed group a unique name only when normal named sections cannot select it.
        explicit = 'inputs' in route
        simple = len(selected) == 1 and sum(s.name == objects[selected[0][0]].sections[selected[0][1]].name
                     for s in objects[selected[0][0]].sections) == 1
        name = None if not explicit or simple else '.source_layout_' + hashlib.sha256(
            f'{route["owner"]}:{route["section"]}'.encode()).hexdigest()[:16]
        for source, index in selected:
            obj, section = objects[source], objects[source].sections[index]
            expected = route.get('kind', layout.sections[route['section']][2])
            actual = 'bss' if section['sh_type'] == 'SHT_NOBITS' else 'code' if section['sh_flags'] & 4 else 'data'
            if expected != actual:
                raise ValueError(f'{source}: input kind {actual} differs from {route["section"]}')
            fingerprint = obj.fingerprint(index)
            coalesced = fingerprint is not None and fingerprint in fingerprints
            address = fingerprints[fingerprint] if coalesced else cursor
            if address % max(1, section['sh_addralign']):
                raise ValueError(f'{source}: placement needs unowned alignment padding at {address:#x}')
            if not coalesced:
                cursor += section['sh_size']
                if fingerprint is not None:
                    fingerprints[fingerprint] = address
            slot = slots.setdefault(address, len(slots))
            input_name = f'{name}_{slot}' if name else section.name
            if input_name != section.name:
                names[source][index] = input_name
            clause = f'{Path(source).stem}.o({input_name})'
            if clause not in clauses:
                clauses.append(clause)
            definitions = obj.definitions(index)
            if not any(symbol_value(s) == 0 for s in definitions):
                raise ValueError(f'{source}: routed section lacks a checkable definition at its start')
            checks.extend(dict(source=source, symbol=s.name, address=address + symbol_value(s),
                               size=s['st_size'], weak=s['st_info']['bind'] in WEAK,
                               local=s['st_info']['bind'] == 'STB_LOCAL') for s in definitions)
        if cursor != route['hi']:
            raise ValueError(f'{route["owner"]} {route["section"]}: compiled extent {cursor-route["lo"]} '
                             f'!= modeled {route["hi"]-route["lo"]}; no gaps/extra ABI copies allowed')
        key = f'{Path(route["owner"]).stem}.o({route["section"]})'
        substitutions[key] = clauses
    return names, checks, substitutions


def prepare(layout, build, output, lcf, requested, root=ROOT, overrides=None):
    sources, owners = layout.select(requested, root)
    active = any(r['owner'] in owners for r in layout.routes)
    paths = {s: (overrides or {}).get(s, build / Path(s).with_suffix('.o')) for s in sources}
    touched = {i['source'] for r in layout.routes if r['owner'] in owners for i in r['inputs']}
    touched.update(r['owner'] for r in layout.routes if r['owner'] in owners and r['owner'] in sources)
    objects = {s: Object(paths[s].read_bytes()) for s in touched}
    names, checks, substitutions = account(layout, sources, owners, objects) if active else ({}, [], {})
    script = lcf.read_text()
    for key, clauses in substitutions.items():
        pattern = re.compile(r'(?m)^([ \t]*)' + re.escape(key) + r'[ \t]*$')
        if len(pattern.findall(script)) != 1:
            raise ValueError(f'expected one generated LCF clause {key}')
        script = pattern.sub(lambda m: '\n'.join(m[1] + value for value in clauses), script)
    output.mkdir(parents=True, exist_ok=True)
    linked = []
    for source, path in paths.items():
        if names.get(source):
            destination = output / 'objects' / Path(source).with_suffix('.o')
            destination.parent.mkdir(parents=True, exist_ok=True)
            destination.write_bytes(rename_sections(objects[source].data, names[source]))
            linked.append(destination)
        else:
            linked.append(path)
    basenames = [p.name for p in linked]
    originals = [p for p in sorted((build / 'delinks').rglob('*.o'))
                 if p.relative_to(build / 'delinks').with_suffix('').as_posix() not in
                 {str(Path(o).with_suffix('')) for o in owners}]
    basenames += [p.name for p in originals]
    if len(basenames) != len(set(basenames)):
        raise ValueError('source/delink object basenames are not unique')
    (output / 'arm9.lcf').write_text(script)
    (output / 'objects.txt').write_text('\n'.join(str(p) for p in [*originals, *linked]) + '\n')
    report = dict(requested=requested, sources=sources, physical_owners=owners,
                  renamed_sections={s: {str(k): v for k, v in n.items()} for s, n in names.items() if n},
                  checks=checks)
    (output / 'source-layout.json').write_text(json.dumps(report, indent=2) + '\n')
    print('source-swap compiled scope: ' + ' '.join(sources))
    if active:
        print('source-swap physical scope: ' + ' '.join(owners))
    return report


def verify_link(report, path):
    from elftools.elf.elffile import ELFFile
    with path.open('rb') as stream:
        elf = ELFFile(stream)
        table = elf.get_section_by_name('.symtab')
        if table is None:
            raise ValueError('linked ELF lacks symbols for placement verification')
        symbols = {}
        for symbol in table.iter_symbols():
            if isinstance(symbol['st_shndx'], int):
                symbols.setdefault(symbol.name, set()).add((symbol_value(symbol), symbol['st_size']))
        for row in report['checks']:
            actual = symbols.get(row['symbol'], set())
            matching = any(a == row['address'] and size in (0, row['size']) for a, size in actual)
            if not matching or (not row['local'] and {a for a, _ in actual} != {row['address']}):
                raise ValueError(f'linked placement differs for {row["symbol"]}: {actual}, expected {row["address"]:#x}')
    print(f'source-layout: {len(report["checks"])} emitted definitions at their modeled addresses')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=('sources', 'select', 'project', 'prepare', 'verify', 'inspect'))
    parser.add_argument('--model', type=Path, default=ROOT / 'dsd/arm9')
    parser.add_argument('--pal', type=Path)
    parser.add_argument('--manifest', type=Path, default=MANIFEST)
    parser.add_argument('--build', type=Path, default=Path('build'))
    parser.add_argument('--output', type=Path)
    parser.add_argument('--lcf', type=Path)
    parser.add_argument('--swap', nargs='*', default=[])
    parser.add_argument('--object', type=Path)
    parser.add_argument('--symbol')
    parser.add_argument('--section')
    parser.add_argument('--elf', type=Path)
    args = parser.parse_args()
    if args.command == 'sources':
        print(' '.join(sorted({i['source'] for r in read_routes(args.manifest) for i in r['inputs']})))
    elif args.command == 'inspect':
        if not args.object or bool(args.symbol) == bool(args.section):
            parser.error('inspect needs --object and exactly one --symbol/--section')
        obj = Object(args.object.read_bytes())
        n = obj.select({'symbol': args.symbol} if args.symbol else {'section': args.section})
        renamed = rename_sections(obj.data, {n: '.source_layout_inspect'})
        if args.output:
            args.output.write_bytes(renamed)
        print(json.dumps(dict(section=n, name=obj.sections[n].name, size=obj.sections[n]['sh_size'],
                              allocated_bytes=sum(obj.sections[i]['sh_size'] for i in obj.allocated),
                              metadata_only=True)))
    elif args.command == 'verify':
        if not args.output or not args.elf:
            parser.error('verify needs --output and --elf')
        verify_link(json.loads((args.output / 'source-layout.json').read_text()), args.elf)
    else:
        layout = Layout(args.model, args.manifest, args.pal, selection=args.command == 'select')
        if args.command == 'select':
            print(' '.join(layout.select(args.swap)[0]))
        elif args.command == 'project':
            print(json.dumps(layout.routes, indent=2))
        else:
            if not args.output or not args.lcf:
                parser.error('prepare needs --output and --lcf')
            prepare(layout, args.build, args.output, args.lcf, args.swap)
    return 0


if __name__ == '__main__':
    try:
        sys.exit(main())
    except (ValueError, OSError, KeyError) as error:
        sys.exit(f'source-layout: {error}')
