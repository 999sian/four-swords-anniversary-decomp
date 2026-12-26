#!/usr/bin/env python3
"""Audit tracked source; generated/ignored files never inflate semantic coverage.

Counts physical C/C++ definitions, not declarations or commented code. ADS
function counts use the PAL model; PROC/shared-tail labels are recorded separately. ARM9 coverage uses
DSD function extents (including pools), clipped to physical .text and explicitly
routed executable spans; overlapping bytes count once. Inline assembly makes its containing function nonsemantic.
Assembly macro definitions and function invocations are counted separately;
tracked headers contribute a conservative direct/transitive macro dependency graph.
Long hex tables means numeric-only initializers with >=16 hexadecimal literals.
A // semantic-data: NAME -- evidence marker exempts only that named declaration,
and remains visible in semantic_data_tables; it requires an understood typed lookup. It is not a legal
assessment. Raw assembly words include literal pools: source syntax cannot reliably
separate a pool word from an encoded instruction without disassembling ROMs.
"""
import argparse
import bisect
import collections
import hashlib
import json
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parent.parent
MODELS = {'pal': 'arm9', 'usa': 'arm9_usa', 'jpn': 'arm9_jpn'}
LEX = re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'')
SIGNATURE = re.compile(r'([\w:~]+)\s*\([^;{}]*\)\s*(?:const\s*)?(?:noexcept\s*)?\{')
ASM = re.compile(r'\b(?:asm|__asm|__asm__)\b')
INCLUDE = re.compile(r'^\s*#\s*include\s*[<"](romasm/[^>"\n]+)[>"]', re.M)
WORD = re.compile(r'(?im)^\s*(?:[\w.$]+\s*:\s*)?(dcd|dcw)\s+([^\n]+)')
FUNCTION = re.compile(r'^(\S+) kind:function\((arm|thumb),size=(0x[\da-fA-F]+)(?:,unknown)?\).*addr:(0x[\da-fA-F]+)')
SECTION = re.compile(r'^\s+\.text\s+start:(0x[\da-fA-F]+)\s+end:(0x[\da-fA-F]+)')
CONTROLS = {'if', 'while', 'for', 'switch', 'catch', 'sizeof', 'alignof'}
SOURCE_SUFFIXES = {'.c', '.cpp', '.h', '.hpp', '.s'}
DIRECTIVE = re.compile(r'^[ \t]*#(?:[^\n]*\\\n)*[^\n]*', re.M)


def mask_source(text):
    """Keep offsets/newlines while hiding comments and quoted strings."""
    return LEX.sub(lambda m: ''.join('\n' if c == '\n' else ' ' for c in m[0]), text)


def mask_comments(text):
    return LEX.sub(lambda m: ''.join('\n' if c == '\n' else ' ' for c in m[0])
                   if m[0].startswith(('//', '/*')) else m[0], text)


def macro_definitions(text):
    code = mask_source(text).replace('\\\n', ' ')
    return re.findall(r'^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)(?:\([^)]*\))?[ \t]+([^\n]*)', code, re.M)


def assembly_macros(texts):
    # ponytail: token graph ignores preprocessing scope; preprocess if conservative exclusions become costly.
    definitions = [item for text in texts for item in macro_definitions(text)]
    names = {name for name, body in definitions if ASM.search(body)}
    while True:
        expanded = names | {name for name, body in definitions
                            if names.intersection(re.findall(r'\b[A-Za-z_]\w*\b', body))}
        if expanded == names:
            return names
        names = expanded


def brace_pairs(code):
    stack, pairs = [], {}
    for i, c in enumerate(code):
        if c == '{':
            stack.append(i)
        elif c == '}' and stack:
            pairs[stack.pop()] = i
    return pairs


def operands(text):
    # Commas inside REGW(...) select one word rather than emitting three words.
    depth, count = 0, 1
    for c in text:
        depth += (c == '(') - (c == ')')
        if c == ',' and depth == 0:
            count += 1
    return count


def scan_source(path, text, asm_macros=None):
    """Source facts only: no byte guesses from instruction line lengths."""
    code = mask_source(text)
    result = {'path': path, 'definitions': [], 'asm_functions': 0,
              'inline_asm_blocks': 0, 'fallback_functions': 0,
              'asm_macro_definitions': 0, 'asm_macro_invocations': 0,
              'raw_asm_words': 0, 'raw_asm_word_bytes': 0,
              'hex_tables': [], 'semantic_data_tables': [], 'tracked_instruction_bodies': 0,
              'rom_directives': {m[2]: int(m[1], 16) for m in re.finditer(
                  r'//\s*(?:\d+\.\s*)?rom:\s*(0x[\da-fA-F]+)\s+(\S+)', text)}}
    if Path(path).suffix.lower() == '.s':
        code = re.sub(r';[^\n]*', '', text)
        exports = re.findall(r'^\s*EXPORT\s+\|?([^\s|]+)', code, re.M | re.I)
        procs = re.findall(r'^\s*(\S+)\s+PROC\b', code, re.M | re.I)
        result['assembly_exports'] = exports
        result['assembly_proc_entries'] = len(procs)
        # PROC entries are source definitions; aliases/EXPORT declarations are not.
        result['asm_functions'] = len(procs)
        generated = re.findall(r'^\s*(?:#\s*include\s*[<\"]|INCLUDE\s+)(romasm/[^>\"\s]+)', code, re.M | re.I)
        result['fallback_functions'] = len(generated)
        lines = [line for line in code.splitlines() if line.strip() and not re.match(
            r'^\s*(?:AREA|EXPORT|IMPORT|INCLUDE|END|ALIGN|ARM|THUMB|#)\b', line, re.I)]
        result['tracked_instruction_bodies'] = len(procs) or int(bool(lines))
    else:
        result['assembly_macro_names'] = [name for name, body in macro_definitions(text) if ASM.search(body)]
        result['asm_macro_definitions'] = len(result['assembly_macro_names'])
        if asm_macros is None:
            asm_macros = assembly_macros([text])
        # A directive can contain parentheses/braces and must not resemble C code.
        parse_code = DIRECTIVE.sub(lambda m: ''.join('\n' if c == '\n' else ' ' for c in m[0]), code)
        pairs = brace_pairs(parse_code)
        end = -1
        for match in SIGNATURE.finditer(parse_code):
            start = match.end() - 1
            if match.start() <= end or match[1] in CONTROLS or start not in pairs:
                continue
            end = pairs[start]
            previous = max(parse_code.rfind(';', 0, match.start()),
                           parse_code.rfind('}', 0, match.start()),
                           parse_code.rfind('{', 0, match.start()))
            header = parse_code[previous + 1:start]
            body = parse_code[start + 1:end]
            original_body = mask_comments(text[start + 1:end])
            fallback = bool(INCLUDE.search(original_body))
            asm_function = bool(ASM.search(header))
            inline_count = len(re.findall(
                r'\b(?:asm|__asm|__asm__)\s*(?:(?:volatile|__volatile__?)\s*)?[{(]', body))
            macro_count = sum(name in asm_macros for name in re.findall(r'\b[A-Za-z_]\w*\b', body))
            fallback = fallback and not (body.strip() if asm_function else inline_count or macro_count)
            kind = 'fallback' if fallback else 'asm' if asm_function else 'inline_asm' if inline_count or macro_count else 'semantic'
            item = {'name': match[1], 'line': text.count('\n', 0, match.start()) + 1,
                    'kind': kind, 'start': match.start(), 'end': end + 1,
                    'body_start': start + 1, 'body_end': end, 'signature_start': previous + 1}
            directives = re.findall(r'//\s*(?:\d+\.\s*)?rom:\s*(0x[\da-fA-F]+)', text[previous + 1:match.start()])
            if directives:
                item['rom_address'] = int(directives[-1], 16)
            result['definitions'].append(item)
            result['asm_functions'] += asm_function and not fallback
            result['inline_asm_blocks'] += inline_count
            result['asm_macro_invocations'] += macro_count
            result['fallback_functions'] += fallback
            result['tracked_instruction_bodies'] += (asm_function or inline_count > 0 or macro_count > 0) and not fallback
        for start, end in sorted(pairs.items()):
            header = parse_code[max(0, start - 300):start]
            if not re.search(r'=\s*$', header):
                continue
            body = code[start + 1:end]
            literals = re.findall(r'\b0x[\da-fA-F]+[uUlL]*\b', body)
            remainder = re.sub(r'\b(?:0x[\da-fA-F]+|\d+)[uUlL]*\b', '', body)
            if len(literals) >= 16 and not re.search(r'[^\s,{}+\-]', remainder):
                finding = {'line': text.count('\n', 0, start) + 1,
                           'hex_literals': len(literals)}
                declaration = re.search(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)+\s*=\s*$', header)
                prefix = text[max(text.rfind(';', 0, start), text.rfind('}', 0, start)) + 1:start]
                markers = dict(re.findall(r'//\s*semantic-data:\s*([A-Za-z_]\w*)\s+--\s*([^\n]+)', prefix))
                if declaration and declaration[1] in markers:
                    finding.update(name=declaration[1], evidence=markers[declaration[1]])
                    result['semantic_data_tables'].append(finding)
                else:
                    result['hex_tables'].append(finding)
    for match in WORD.finditer(code):
        count = operands(match[2])
        result['raw_asm_words'] += count
        result['raw_asm_word_bytes'] += count * (4 if match[1].lower() == 'dcd' else 2)
    result['semantic_definitions'] = sum(d['kind'] == 'semantic' for d in result['definitions'])
    return result


def union_bytes(ranges):
    size, right = 0, -1
    for lo, hi in sorted(ranges):
        size += max(0, hi - max(lo, right))
        right = max(right, hi)
    return size


def read_model(contents, model):
    units, physical, current = {}, {}, None
    for line in contents[f'dsd/{model}/delinks.txt'].splitlines():
        if line and not line[0].isspace() and line.endswith(':'):
            current = line[:-1]
            units[current] = []
            physical[current] = []
        match = SECTION.match(line)
        if match and current:
            units[current].append(tuple(int(n, 16) for n in match.groups()))
        span = re.match(r'^\s+(\.\w+)\s+start:(0x[\da-fA-F]+)\s+end:(0x[\da-fA-F]+)', line)
        if span and current:
            physical[current].append((span[1], int(span[2], 16), int(span[3], 16)))
    functions = []
    for line in contents[f'dsd/{model}/symbols.txt'].splitlines():
        match = FUNCTION.match(line)
        if match and int(match[3], 16):
            functions.append({'name': match[1], 'mode': match[2],
                              'size': int(match[3], 16), 'address': int(match[4], 16)})
    registry = json.loads(contents.get('dsd/arm9/source_layout.json', '{"routes":[]}'))['routes']
    if registry:
        from region_port import Sym
        from source_layout import project, source_spans, symbols_by_name
        symbols = [Sym(name, kind, args, int(address, 16)) for name, kind, args, address in re.findall(
            r'(?m)^(\S+) kind:(\w+)\(([^)]*)\) addr:0x([\da-fA-F]+)$',
            contents[f'dsd/{model}/symbols.txt'])]
        by_name = symbols_by_name(symbols)
        for route in project(registry, physical, by_name):
            span = route['lo'], route['hi']
            if route['section'] == '.text':
                units[route['owner']].remove(span)
            if route.get('kind', 'code' if route['section'] == '.text' else 'data') == 'code':
                for source, lo, hi in source_spans(route, by_name):
                    units.setdefault(source, []).append((lo, hi))
    return units, functions


def ledger_names(contents):
    """Read claim-shaped rows; name inventories have fewer than six columns."""
    names = collections.defaultdict(set)
    for path, text in contents.items():
        if not path.startswith('docs/decomp/') or not path.endswith('.tsv'):
            continue
        for line in text.splitlines():
            fields = line.split('\t')
            if len(fields) >= 6 and fields[4] in ('MATCH', 'NEAR') and re.fullmatch(r'0x[\da-fA-F]+', fields[0]):
                names[fields[5], int(fields[0], 16)].add(fields[1])
    return names


def cpp_source_name(name):
    """Decode only the length-prefixed name portion of Itanium ABI names."""
    if not name.startswith('_Z'):
        return name
    encoded, parts = name[2:], []
    if encoded.startswith('N'):
        encoded = encoded[1:].lstrip('KV')
    while encoded:
        match = re.match(r'(\d+)', encoded)
        if not match:
            if parts and encoded.startswith(('C1', 'C2', 'C3')):
                parts.append(parts[-1])
            elif parts and encoded.startswith(('D0', 'D1', 'D2')):
                parts.append('~' + parts[-1])
            break
        length = int(match[1])
        encoded = encoded[len(match[1]):]
        parts.append(encoded[:length])
        encoded = encoded[length:]
    return '::'.join(parts) or name


def coverage(contents, scans, region, names):
    units, functions = read_model(contents, MODELS[region])
    pal_units, pal_functions = read_model(contents, MODELS['pal'])
    pal_addresses = {f['name']: f['address'] for f in pal_functions}
    ownership = sorted((lo, hi, path) for path, ranges in units.items() for lo, hi in ranges)
    starts = [lo for lo, _, _ in ownership]
    # A routed constructor belongs to its emitting TU, but its body and
    # instruction classification live in the header. Match the named section
    # and constructor as well as the emitter's exact ABI symbol and PAL address.
    header_ctors = collections.defaultdict(list)
    for header, facts in scans.items():
        if not header.endswith(('.h', '.hpp')):
            continue
        for d in facts['definitions']:
            if d['name'] != '__declspec':
                continue
            signature = contents[header][d['signature_start']:d['body_start']]
            match = re.search(r'#pragma section (\w+) begin\s+inline __declspec\(noinline\)\s+(\w+)::\2\(\)', signature)
            if match:
                header_ctors['.' + match[1], match[2]].append(d)
    routed_ctors = {}
    for route in json.loads(contents.get('dsd/arm9/source_layout.json', '{"routes":[]}'))['routes']:
        symbol = route.get('start', {}).get('symbol', '')
        if symbol.endswith(('C1Ev', 'C2Ev')):
            for part in route['inputs']:
                routed_ctors[part['source'], symbol] = header_ctors[part['section'], cpp_source_name(symbol).split('::')[-1]]
    rows, byte_ranges = [], collections.defaultdict(list)
    file_ranges = collections.defaultdict(lambda: collections.defaultdict(list))
    files = collections.defaultdict(lambda: collections.Counter())
    for function in functions:
        address = function['address']
        index = bisect.bisect_right(starts, address) - 1
        if index < 0 or address >= ownership[index][1]:
            continue
        lo, hi, path = ownership[index]
        scan = scans.get(path)
        kind = 'untracked'
        inferred_from_unit = False
        if scan:
            if Path(path).suffix.lower() == '.s':
                kind = 'fallback' if scan['fallback_functions'] and not scan['tracked_instruction_bodies'] else 'asm'
            else:
                pal_address = pal_addresses.get(function['name'], address)
                primary_names = {function['name'], cpp_source_name(function['name'])}
                aliases = names.get((path, pal_address), set())
                # A legacy ledger alias may now name a different physical function.
                # Exact names retain conditional/ABI copies; secondary aliases must
                # not override a definition's independently known ROM address.
                candidates = [d for d in scan['definitions']
                              if d.get('rom_address') == pal_address or d['name'] in primary_names
                              or (d['name'] in aliases and d.get('rom_address') is None)]
                if scan['rom_directives'].get(function['name']) == pal_address:
                    candidates.extend(routed_ctors.get((path, function['name']), ()))
                if candidates:
                    # Conditional definitions may differ by region: conservatively
                    # retain assembly classification if any branch uses instructions.
                    kinds = {d['kind'] for d in candidates}
                    kind = next((k for k in ('asm', 'inline_asm', 'fallback', 'semantic') if k in kinds))
                elif scan['definitions'] and all(d['kind'] == 'semantic' for d in scan['definitions']) and not scan['raw_asm_words']:
                    kind = 'semantic'
                    inferred_from_unit = True
                else:
                    kind = 'unknown'
        end = min(address + function['size'], hi)
        row = dict(function, path=path, kind=kind, extent_bytes=end - address)
        if inferred_from_unit:
            row['inferred_from_unit'] = True
        rows.append(row)
        byte_ranges[kind].append((address, end))
        files[path][kind + '_functions'] += 1
        file_ranges[path][kind].append((address, end))
    # Resolve overlaps conservatively so semantic bytes never include asm extents.
    boundaries = sorted({p for ranges in byte_ranges.values() for r in ranges for p in r})
    events = collections.defaultdict(collections.Counter)
    for kind, ranges in byte_ranges.items():
        for lo, hi in ranges:
            events[lo][kind] += 1
            events[hi][kind] -= 1
    active, totals = collections.Counter(), collections.Counter()
    for index, lo in enumerate(boundaries[:-1]):
        active.update(events[lo])
        kind = next((k for k in ('asm', 'inline_asm', 'fallback', 'unknown', 'untracked', 'semantic') if active[k] > 0), None)
        if kind:
            totals[kind] += boundaries[index + 1] - lo
    for path, ranges_by_kind in file_ranges.items():
        excluded = []
        for kind in ('asm', 'inline_asm', 'fallback', 'unknown', 'untracked', 'semantic'):
            ranges = ranges_by_kind.get(kind, [])
            files[path][kind + '_bytes'] = union_bytes(excluded + ranges) - union_bytes(excluded)
            excluded += ranges
    counts = collections.Counter(r['kind'] for r in rows)
    denominator_bytes = sum(totals.values())
    return {'functions': len(rows), 'function_extent_bytes': denominator_bytes,
            'text_bytes': union_bytes([(lo, hi) for ranges in units.values() for lo, hi in ranges]),
            'counts_by_kind': dict(counts), 'bytes_by_kind': dict(totals),
            'semantic_function_percent': 100 * counts['semantic'] / len(rows) if rows else 0,
            'semantic_byte_percent': 100 * totals['semantic'] / denominator_bytes if denominator_bytes else 0,
            'files': dict(files), 'function_details': rows}


def arm7_coverage(contents, scans, registry):
    """Inventory function extents; a native extent is its object (code plus trailing pool)."""
    native={r['address']:r for r in registry}
    rows=[];ranges=collections.defaultdict(list);starts=[];inventory_ends={}
    for line in contents.get('docs/decomp/w3_arm7.tsv','').splitlines():
        fields=line.split('\t')
        if len(fields)<6 or not re.fullmatch(r'[\da-fA-F]{8}',fields[0]):continue
        starts.append(int(fields[0],16))
        if fields[2] not in ('arm','thumb'):continue
        address,size=int(fields[0],16),int(fields[1]);row=native.get(address)
        kind,path='raw',None
        if row:
            # Inventory sizes omit literal pools and some merge neighbours; the linked object decides.
            if row['name']!=fields[4] or row['mode']!=fields[2]:
                raise ValueError(f'ARM7 native extent differs inventory at {address:#x}')
            path=row['source'];inventory_ends[address]=address+size;size=row['size']
            definitions=[d for d in scans.get(path,{}).get('definitions',[]) if d['name']==row['name']]
            if definitions:
                kind=next((k for k in ('asm','inline_asm','fallback','semantic') if any(d['kind']==k for d in definitions)),'untracked')
        rows.append(dict(address=address,size=size,name=row['name'] if row else fields[4],mode=fields[2],path=path,kind=kind))
        ranges[kind].append((address,address+size))
    if not set(native).issubset({r['address'] for r in rows}):raise AssertionError('ARM7 native address absent original inventory')
    starts.sort()
    for row in native.values():
        end=row['address']+row['size'];following=starts[bisect.bisect_right(starts,row['address']):][:1]
        if following and following[0]<end:raise ValueError(f'ARM7 native extent overlaps next inventory row at {row["address"]:#x}')
        # Bytes an oversized inventory row claimed before the next row stay in the denominator.
        limit=min([inventory_ends[row['address']]]+following)
        if end<limit:ranges['raw'].append((end,limit))
    denominator=union_bytes([r for extents in ranges.values() for r in extents])
    excluded=[r for kind,extents in ranges.items() if kind!='semantic' for r in extents]
    semantic=union_bytes(excluded+ranges['semantic'])-union_bytes(excluded)
    counts=collections.Counter(r['kind'] for r in rows)
    # Entry candidates and startup boundaries remain unresolved; a row count cannot certify completeness.
    return dict(functions=len(rows),inventory_functions=len(rows),function_inventory_complete=False,
                inventory_completeness_reason='Function-entry candidates and startup coverage are not fully classified.',
                registered_functions=len(native),native_functions=counts['semantic'],native_function_bytes=semantic,
                function_extent_bytes=denominator,image_bytes=0x25860,counts_by_kind=dict(counts),
                bytes_by_kind=dict(semantic=semantic,remaining=denominator-semantic),
                semantic_function_percent=100*counts['semantic']/len(rows) if rows else 0,
                semantic_byte_percent=100*semantic/denominator if denominator else 0,
                native_image_byte_percent=100*semantic/0x25860,function_details=rows)


def native_image_coverage(scans, registry, image_bytes, inventory_text=None):
    """Report native image ownership, plus ARM7i function-inventory coverage when supplied."""
    rows, native_ranges = [], []
    for row in registry:
        definitions = [d for d in scans.get(row['source'], {}).get('definitions', []) if d['name'] == row['name']]
        kind = next((k for k in ('asm', 'inline_asm', 'fallback', 'semantic') if any(d['kind'] == k for d in definitions)), 'untracked')
        rows.append(dict(row, kind=kind))
        if kind == 'semantic':
            native_ranges.append((row['offset'], row['offset'] + row['size']))
    native = union_bytes(native_ranges)

    inventory = []
    if inventory_text is not None:
        lines = inventory_text.splitlines()
        if not lines or lines[0].split('\t') != ['address', 'size', 'mode', 'name']:
            raise ValueError('invalid ARM7i function inventory columns')
        segments = ((0x03040000, 0x03043f50), (0x02f88000, 0x02fcd79c))
        previous = 0
        for line in lines[1:]:
            fields = line.split('\t')
            if len(fields) != 4:
                raise ValueError(f'invalid ARM7i function inventory row: {line!r}')
            try:
                address, size = int(fields[0], 0), int(fields[1], 0)
            except ValueError as exc:
                raise ValueError(f'invalid ARM7i function inventory row: {line!r}') from exc
            mode, name = fields[2:]
            if address <= previous or size <= 0 or mode not in ('arm', 'thumb') or not name:
                raise ValueError(f'invalid ARM7i function inventory row: {line!r}')
            if not any(lo <= address and address + size <= hi for lo, hi in segments):
                raise ValueError(f'ARM7i function extent outside autoloads: {line!r}')
            inventory.append(dict(address=address, size=size, mode=mode, name=name))
            previous = address

    inventory_addresses = {r['address'] for r in inventory}
    covered = [r for r in inventory if any(n['kind'] == 'semantic' and n['address'] == r['address'] for n in rows)]
    inventory_ranges = [(r['address'], r['address'] + r['size']) for r in inventory]
    covered_ranges = [(r['address'], r['address'] + r['size']) for r in covered]
    inventory_bytes = union_bytes(inventory_ranges)
    covered_bytes = union_bytes(covered_ranges)
    missing_native = sum(r['kind'] == 'semantic' and r['address'] not in inventory_addresses for r in rows)
    complete = bool(inventory) and missing_native == 0
    return dict(native_functions=sum(r['kind'] == 'semantic' for r in rows), registered_functions=len(rows),
                native_function_bytes=native, image_bytes=image_bytes, remaining_image_bytes=image_bytes-native,
                native_image_byte_percent=100*native/image_bytes, function_inventory_complete=complete,
                function_inventory_functions=len(inventory), function_inventory_bytes=inventory_bytes,
                function_inventory_native_functions=len(covered), function_inventory_native_bytes=covered_bytes,
                function_inventory_remaining_functions=len(inventory)-len(covered),
                function_inventory_remaining_bytes=inventory_bytes-covered_bytes,
                function_inventory_unmatched_native_functions=missing_native,
                function_inventory_function_percent=100*len(covered)/len(inventory) if inventory else 0,
                function_inventory_byte_percent=100*covered_bytes/inventory_bytes if inventory_bytes else 0,
                function_details=rows)


def audit(contents):
    sources = {path: text for path, text in contents.items() if Path(path).suffix.lower() in SOURCE_SUFFIXES}
    asm_macros = assembly_macros(text for path, text in sources.items() if Path(path).suffix.lower() != '.s')
    scans = {path: scan_source(path, text, asm_macros) for path, text in sources.items()}
    pal_units, pal_functions = read_model(contents, MODELS['pal'])
    from link_arm7 import native_functions
    arm7_registry=native_functions(text=contents.get('dsd/arm7/native_functions.tsv','source\tname\tindex\taddress\tsize\tmode\n'))
    arm7i_registry = native_functions(text=contents.get('dsd/arm7i/native_functions.tsv', 'source\tname\tindex\taddress\tsize\tcompiler\n'), module='arm7i')
    arm9i_registry = native_functions(text=contents.get('dsd/arm9i/native_functions.tsv', 'source\tname\tindex\taddress\tsize\tcompiler\n'), module='arm9i')
    symbols = {f['name']: f for f in pal_functions}
    addresses = {f['address']: f for f in pal_functions}
    all_source_ranges = collections.defaultdict(list)
    names = ledger_names(contents)
    for path, scan in scans.items():
        scan['modeled_owner'] = path in pal_units
        ranges = collections.defaultdict(list)
        unresolved = 0
        processor_native = path.startswith(('src/arm7/', 'src/arm7i/', 'src/arm9i/'))
        path_symbols = {r['name']: r for r in arm7_registry+arm7i_registry+arm9i_registry if r['source'] == path} if processor_native else symbols
        path_addresses = {r['address']: r for r in path_symbols.values()} if processor_native else addresses
        if Path(path).suffix.lower() == '.s':
            owned = [f for f in ([] if processor_native else pal_functions) if any(lo <= f['address'] < hi for lo, hi in pal_units.get(path, []))]
            entries = owned or [path_symbols[n] for n in scan['assembly_exports'] if n in path_symbols]
            if scan['tracked_instruction_bodies']:
                scan['asm_functions'] = len(entries) or scan['assembly_proc_entries']
                scan['tracked_instruction_bodies'] = len(entries) or scan['tracked_instruction_bodies']
                ranges['asm'] += [(f['address'], f['address'] + f['size']) for f in entries]
            elif scan['fallback_functions']:
                ranges['fallback'] += [(f['address'], f['address'] + f['size']) for f in entries]
        else:
            aliases = {alias: addr for (p, addr), values in names.items() if p == path for alias in values}
            for definition in scan['definitions']:
                name = definition['name']
                addr = scan['rom_directives'].get(name, definition.get('rom_address', aliases.get(name)))
                function = path_addresses.get(addr) if addr is not None else path_symbols.get(name)
                if function:
                    definition['rom_address'] = function['address']
                    definition['rom_size'] = function['size']
                    ranges[definition['kind']].append((function['address'], function['address'] + function['size']))
                else:
                    unresolved += 1
        scan['source_extent_bytes_by_kind'] = {k: union_bytes(v) for k, v in ranges.items()}
        scan['definitions_without_rom_extent'] = unresolved
        for kind, extents in ranges.items():
            all_source_ranges[kind] += extents
    fields = ('asm_functions', 'inline_asm_blocks', 'asm_macro_definitions', 'asm_macro_invocations', 'fallback_functions', 'raw_asm_words',
              'raw_asm_word_bytes', 'tracked_instruction_bodies', 'semantic_definitions')
    totals = {key: sum(scan[key] for scan in scans.values()) for key in fields}
    totals['hex_tables'] = sum(len(s['hex_tables']) for s in scans.values())
    totals['semantic_data_tables'] = sum(len(s['semantic_data_tables']) for s in scans.values())
    totals['hex_table_literals'] = sum(t['hex_literals'] for s in scans.values() for t in s['hex_tables'])
    totals['source_extent_bytes_by_kind'] = {k: union_bytes(v) for k, v in all_source_ranges.items()}
    totals['definitions_without_rom_extent'] = sum(s['definitions_without_rom_extent'] for s in scans.values())
    regions = {region: coverage(contents, scans, region, names) for region in MODELS}
    return {'schema_version': 1, 'scope': 'all git-tracked C/C++/headers/ADS; ARM9 modeled / ARM7 inventory function coverage and ARM7i/ARM9i image ownership',
            'method': __doc__, 'source_sha256': hashlib.sha256(json.dumps(contents, sort_keys=True).encode()).hexdigest(),
            'totals': totals, 'files': scans, 'regions': regions, 'arm7': arm7_coverage(contents, scans, arm7_registry), 'arm7i': native_image_coverage(scans, arm7i_registry, 0x49710, contents.get('dsd/arm7i/functions.tsv')), 'arm9i': native_image_coverage(scans, arm9i_registry, 0x4794)}


def linked_image(image, retail, rows=None):
    """Measure final bytes, not the relocation-masked score or source provenance."""
    if not retail or len(image) != len(retail):
        raise ValueError(f'invalid image lengths: built {len(image)}, retail {len(retail)}')
    differences = bytearray(a != b for a, b in zip(image, retail)) if image != retail else bytearray()
    count = differences.count(1)
    result = dict(size=len(retail), differing_bytes=count,
                  similarity_percent=100 * (len(retail) - count) / len(retail))
    if rows is not None:
        from cmp_rom import BASE
        unmatched, ranges = [], []
        for row in rows:
            start = row['address'] - BASE
            lo, hi = max(0, start), min(len(image), start + row['extent_bytes'])
            if hi <= lo:
                continue
            hits = differences.count(1, lo, hi)
            if hits:
                unmatched.append(dict(name=row['name'], address=row['address'], kind=row['kind'],
                                      differing_bytes=hits))
                ranges.append((lo, hi))
        # Overlapping function extents can share the same differing byte.
        for lo, hi in ranges:
            differences[lo:hi] = bytes(hi - lo)
        result.update(unmatched=unmatched, outside_function_bytes=differences.count(1))
    return result


def regional_images(root, region, rows):
    build = root / 'build'
    twl = root / 'extract_twl'
    if region != 'pal':
        build /= region
        twl /= region
    extract = root / ('extract' if region == 'pal' else 'extract_' + region)
    layout = json.loads((build / 'link-src/source-layout.json').read_text())
    if layout['requested'] or not layout['sources']:
        raise ValueError(f'{region}: full link-src required, not a scoped swap')
    images = {}
    for cpu in ('arm9', 'arm7', 'arm9i', 'arm7i'):
        binary = cpu + '.bin'
        folder = build / 'link-src/build' if cpu == 'arm9' else build / cpu
        original = twl if cpu.endswith('i') else extract / cpu
        images[cpu] = linked_image((folder / binary).read_bytes(), (original / binary).read_bytes(),
                                   rows if cpu == 'arm9' else None)
    objects = (build / 'link-src/objects.txt').read_text().splitlines()
    images['arm9']['original_objects'] = [p for p in objects if 'delinks' in Path(p).parts]
    return images


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--json', action='store_true', help='machine-readable complete report')
    parser.add_argument('--summary-only', action='store_true')
    parser.add_argument('--linked', action='store_true',
                        help='also compare existing full regional processor builds to retail images')
    parser.add_argument('--check', action='store_true', help='fail if tracked instructions/long hex tables remain')
    parser.add_argument('--snapshot', type=Path, help='audit an earlier JSON path-to-source snapshot')
    args = parser.parse_args()
    if args.snapshot:
        contents = json.loads(args.snapshot.read_text())
    else:
        paths = subprocess.check_output(['git', 'ls-files', '-z'], cwd=ROOT).decode().split('\0')
        contents = {p: (ROOT / p).read_text() for p in paths if p and (ROOT / p).is_file() and
                    (Path(p).suffix.lower() in SOURCE_SUFFIXES or
                     ((p.startswith('dsd/') or p.startswith('docs/decomp/')) and Path(p).suffix.lower() in ('.txt', '.tsv')))}
    for model in MODELS.values():
        for filename in ('delinks.txt', 'symbols.txt'):
            path = f'dsd/{model}/{filename}'
            if path not in contents:
                contents[path] = (ROOT / path).read_text()
    registry = ROOT / 'dsd/arm9/source_layout.json'
    if not args.snapshot and registry.exists():
        contents['dsd/arm9/source_layout.json'] = registry.read_text()
    report = audit(contents)
    if args.linked:
        if args.snapshot:
            parser.error('--linked requires the current checkout, not a source snapshot')
        try:
            report['linked_images'] = {
                region: regional_images(ROOT, region, data['function_details'])
                for region, data in report['regions'].items()
            }
        except (OSError, ValueError, KeyError) as exc:
            parser.error(str(exc))
    if args.json:
        print(json.dumps(report, indent=2, sort_keys=True))
    else:
        print(report['scope'])
        print('Tracked source:', ', '.join(f'{k}={v:,}' if isinstance(v, int) else f'{k}={v}' for k, v in report['totals'].items()))
        for region, data in report['regions'].items():
            print(f"{region.upper()}: asm extent bytes {data['bytes_by_kind'].get('asm', 0):,}; semantic functions {data['counts_by_kind'].get('semantic', 0):,}/{data['functions']:,} "
                  f"({data['semantic_function_percent']:.2f}%); semantic extent bytes "
                  f"{data['bytes_by_kind'].get('semantic', 0):,}/{data['function_extent_bytes']:,} "
                  f"({data['semantic_byte_percent']:.2f}%); kinds={data['counts_by_kind']}")
        a7 = report['arm7']
        print(f"ARM7: semantic native functions {a7['native_functions']}/{a7['functions']} ({a7['semantic_function_percent']:.2f}%); semantic function bytes {a7['bytes_by_kind']['semantic']}/{a7['function_extent_bytes']} ({a7['semantic_byte_percent']:.2f}%); registered {a7['registered_functions']}; full image {a7['image_bytes']} bytes")
        a7i = report['arm7i']
        print(f"ARM7i: semantic native functions {a7i['function_inventory_native_functions']}/{a7i['function_inventory_functions']}; semantic function bytes {a7i['function_inventory_native_bytes']}/{a7i['function_inventory_bytes']} ({a7i['function_inventory_byte_percent']:.2f}%); full-image native bytes {a7i['native_function_bytes']}/{a7i['image_bytes']}")
        a9i = report['arm9i']
        print(f"ARM9i: {a9i['native_functions']} native functions; {a9i['native_function_bytes']}/{a9i['image_bytes']} complete image bytes ({a9i['native_image_byte_percent']:.2f}%); full function inventory unknown")
        for region, data in report['regions'].items():
            inferred = sum(bool(row.get('inferred_from_unit')) for row in data['function_details'])
            if inferred:
                print(f"{region.upper()}: {inferred} C/C++ entries inferred from the unit, not a named definition")
        if args.linked:
            print('Existing linked images (includes assembly and original objects; not C/C++ coverage):')
            for region, images in report['linked_images'].items():
                for cpu, image in images.items():
                    print(f"{region.upper()} {cpu.upper()}: {image['similarity_percent']:.5f}% similar, "
                          f"{image['differing_bytes']}/{image['size']} differing bytes")
                arm9 = images['arm9']
                print(f"  ARM9: {len(arm9['unmatched'])} differing function extents; "
                      f"{arm9['outside_function_bytes']} differences outside modeled functions")
                print('  ARM9 original objects: ' + (', '.join(arm9['original_objects']) or 'none'))
        if not args.summary_only:
            print('\nFile | modeled owner | asm definitions | inline blocks | asm macro definitions/invocations | fallback definitions | raw words | hex tables | semantic data tables | PAL asm extent bytes | PAL semantic/extent bytes')
            for path, scan in sorted(report['files'].items()):
                if not scan['definitions'] and not any(scan[k] for k in ('tracked_instruction_bodies', 'asm_macro_definitions', 'raw_asm_words', 'hex_tables', 'semantic_data_tables')):
                    continue
                modeled = report['regions']['pal']['files'].get(path, {})
                print(f"{path} | {scan['modeled_owner']} | {scan['asm_functions']} | {scan['inline_asm_blocks']} | "
                      f"{scan['asm_macro_definitions']}/{scan['asm_macro_invocations']} | {scan['fallback_functions']} | "
                      f"{scan['raw_asm_words']} | {len(scan['hex_tables'])} | {len(scan['semantic_data_tables'])} | {scan['source_extent_bytes_by_kind'].get('asm', 0)} | {modeled.get('semantic_bytes', 0)}/{sum(v for k,v in modeled.items() if k.endswith('_bytes'))}")
        for path, scan in sorted(report['files'].items()):
            for finding in scan['semantic_data_tables']:
                print(f"Semantic data evidence: {path}:{finding['line']} {finding['name']}: {finding['evidence']}")
        print('\nByte denominator: union of nonzero ARM9 modeled function extents, clipped to physical .text and registered executable spans; pools included. '
              'Unknown and ignored/generated functions remain in the denominator. No match claim is inferred.')
    return int(args.check and bool(any(report['totals'][k] for k in ('tracked_instruction_bodies', 'asm_macro_definitions', 'raw_asm_words', 'hex_tables')) or report['arm7']['bytes_by_kind']['remaining'] or report['arm7i']['remaining_image_bytes'] or report['arm9i']['remaining_image_bytes']))


if __name__ == '__main__':
    raise SystemExit(main())
