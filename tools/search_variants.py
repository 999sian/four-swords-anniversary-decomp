#!/usr/bin/env python3
"""Search independent, review-only C/C++ edits to one PAL function.

  python3 tools/search_variants.py src/regions/a13_actor.cpp Actor_SnapTarget2 0x02032fd8 --plan
  python3 tools/search_variants.py src/arm7i/native_wave_3.c ARM7i_SetFlag6_02F963C0 0x02f963c0 -j 2

Clang parses source only (also required for --plan); CodeWarrior scores the
baseline and each edit under the original filename. Native C uses the registry;
for a new, unregistered native candidate pass --native MODULE --size BYTES.
Use --plan --diff ID to inspect a candidate. No edits are applied. Review
semantics and verify linked images even for masked zeros.
Exit: 0 plan/masked zero, 1 miss/no edits, 2 input, parsing or compile error.
"""
import argparse
import difflib
import json
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from itertools import islice
from pathlib import Path

import explain_codegen_diff as explain
import link_arm7 as native
import mutador
import verify_matches as vm
from verify_strict import find_symbols


def profile(src, args):
    if src.suffix not in ('.c', '.cc', '.cpp'):
        raise ValueError('expected a .c, .cc or .cpp translation unit')
    address = args.address
    rel = src.relative_to(vm.ROOT) if src.is_relative_to(vm.ROOT / 'src') else None
    module = args.native or (rel.parts[1] if rel and src.suffix == '.c' else None)
    if module not in native.LAYOUTS:
        module = vm.module_for_addr(address) if address is not None else 'arm9'
        return module, vm.VERSION, vm.flags_for(src), None
    if src.suffix != '.c' or address is None:
        raise ValueError('native searches require a .c source and address')
    if args.thumb and module != 'arm7':
        raise ValueError('only native ARM7 accepts Thumb functions')
    config = native.layout(module)
    row = next((r for r in native.native_functions(module=module) if r['address'] == address), None)
    profiles = native.native_source_profiles(module=module)
    if row:
        if any((args.size is not None, args.index is not None, args.profile, args.thumb)):
            raise ValueError('cannot override a registered native profile or extent')
        if row['name'] != args.symbol or (not args.native and row['source'] != str(rel)):
            raise ValueError(f"expected {row['source']}:{row['name']} at {address:#x}")
        overrides = profiles.get(row['source'], {})
    else:
        if not args.native or not args.size or args.size < 0:
            raise ValueError('unregistered native function: specify --native MODULE --size BYTES')
        align = 2 if args.thumb else 4
        index = address if args.index is None else args.index
        if index <= 0 or address % align or args.size % align or address == config['entry']:
            raise ValueError('invalid native selector or misaligned extent')
        for _, lo, hi, base, fixed in config['segments']:
            if not fixed and base <= address < address + args.size <= base + hi - lo:
                break
        else:
            raise ValueError(f'outside a native {module} segment')
        row = dict(offset=lo + address - base, size=args.size, index=index, mode='thumb' if args.thumb else 'arm')
        overrides = profiles.get(str(rel), {})
        if args.profile:
            if overrides:
                raise ValueError('cannot override a source profile')
            if args.profile == '2.0/sp2' and module != 'arm7':
                overrides = dict(compiler=args.profile)
            elif args.profile in native.NATIVE_PROFILES and module != 'arm9i':
                overrides = native.NATIVE_PROFILES[args.profile]
            else:
                raise ValueError(f'invalid profile for {module}')
    compiler = overrides.get('compiler', row.get('compiler', vm.VERSION))
    flags = overrides.get('flags', config.get('flags', native.FLAGS))
    return module, compiler, f"{flags} -D{config['selector']}={row['index']}", row


def reference(module, address, row):
    if row:
        size, mode = row['size'], row.get('mode', 'arm')
        with native.reference_path('pal', module).open('rb') as stream:
            stream.seek(row['offset'])
            rom = stream.read(size)
        sites = []
    else:
        symbols, iw = mutador.metadata(module)
        mode, size = symbols.get(address, (None, 0))
        if not size or address < vm.MODULES[module]['base']:
            raise ValueError(f'no DSD function extent at {address:#x}')
        rom, _ = vm.rom_func(address, size, module)
        sites = [s - address for s in iw if address <= s < address + size]
    if len(rom) != size:
        raise ValueError(f'incomplete ROM bytes at {address:#x}')
    return rom, mode, sites


def walk(node):
    yield node
    for child in node.get('inner', ()):
        if child:
            yield from walk(child)


def span(node):
    # Macro ranges use spellingLoc/expansionLoc. Never edit either one.
    loc = node.get('range', {})
    a, b = loc.get('begin', {}), loc.get('end', {})
    if 'offset' in a and 'offset' in b:
        return a['offset'], b['offset'] + b['tokLen']


def parse(src, text, symbol, flags, includes):
    if not re.fullmatch(r'(?:[a-zA-Z_]\w*::)*[a-zA-Z_]\w*', symbol):
        raise ValueError('use an exact, optionally qualified source function name')
    language = ['-x', 'c', '-std=c99'] if src.suffix == '.c' else ['-x', 'c++', '-std=c++98']
    cmd = ['clang', '-target', 'arm-none-eabi', '-fsigned-char', '-fsyntax-only', '-w', *language,
           '-Xclang', '-ast-dump=json', '-Xclang', f'-ast-dump-filter={symbol}',
           '-iquote', str(src.parent), *(s for s in flags.split() if s.startswith('-D')),
           *('-I' if s == '-i' else s for s in includes.split()), '-']
    proc = subprocess.run(cmd, input=text, capture_output=True)
    if proc.returncode:
        raise ValueError('clang: ' + proc.stderr.decode(errors='replace').strip()[:500])
    # A filtered dump is a sequence of JSON objects (declarations, overloads, etc.).
    data, decoder, pos, matches = proc.stdout.decode(), json.JSONDecoder(), 0, []
    while pos < len(data):
        node, pos = decoder.raw_decode(data, pos)
        while pos < len(data) and data[pos].isspace():
            pos += 1
        if (node['kind'] in ('FunctionDecl', 'CXXMethodDecl') and node['loc'].get('file') == '<stdin>'
                and find_symbols([node.get('mangledName', '')], symbol)
                and any(c['kind'] == 'CompoundStmt' for c in node.get('inner', ()))):
            matches.append(node)
    if len(matches) != 1:
        raise ValueError(f'{symbol}: expected one source definition, found {len(matches)}')
    fn = matches[0]
    body = next(c for c in fn['inner'] if c['kind'] == 'CompoundStmt')
    if not span(fn) or not span(body) or any(n.get('kind') in (
            'GCCAsmStmt', 'MSAsmStmt', 'LambdaExpr', 'CXXRecordDecl') for n in walk(body)):
        raise ValueError('unsupported macro definition, assembly or nested function')
    a, b = span(body)
    if b'#' in text[a:b] or b'\\\n' in text[a:b]:
        raise ValueError('unsupported directive or line splice in function')
    return fn, body


INTEGER = re.compile(r'(?:(?:signed|unsigned) )?(?:char|short|int|long|long long)|bool|_Bool')
REVERSE = {'+': '+', '*': '*', '&': '&', '|': '|', '^': '^', '==': '==', '!=': '!=',
           '<': '>', '>': '<', '<=': '>=', '>=': '<='}


def typename(node):
    t = node.get('type', {})
    return t.get('desugaredQualType', t.get('qualType', ''))


def variants(text, fn, body):
    """Yield (rule, edits); byte offsets refer only to the unchanged original."""
    local = {n['id'] for n in walk(fn) if n['kind'] in ('ParmVarDecl', 'VarDecl')
             and not n.get('storageClass') and INTEGER.fullmatch(typename(n))}

    def raw(node):
        a, b = span(node)
        return text[a:b]

    def simple(node, fields=False):
        # Integer reads only. For swaps of whole statements, exclude all memory
        # accesses except direct reads of independent automatic scalar objects.
        if not INTEGER.fullmatch(typename(node)):
            return False
        for n in walk(node):
            if not span(n) or 'volatile' in typename(n) or '_Atomic' in typename(n):
                return False
            if n['kind'] in ('ImplicitCastExpr', 'IntegerLiteral', 'ParenExpr'):
                continue
            if fields and n['kind'] in ('MemberExpr', 'ArraySubscriptExpr', 'CXXThisExpr'):
                continue
            if n['kind'] != 'DeclRefExpr' or (not fields and n['referencedDecl']['id'] not in local):
                return False
        return True

    def writer(stmt):
        if not span(stmt):
            return
        parts = stmt.get('inner', ())
        if stmt['kind'] == 'DeclStmt' and len(parts) == 1:
            decl = parts[0]
            if (decl['id'] in local and 'offset' in decl['loc'] and span(decl)
                    and all(simple(n) for n in decl.get('inner', ()))):
                return decl['name'].encode()
        if stmt.get('opcode') == '=' and parts[0]['kind'] == 'DeclRefExpr':
            ref = parts[0]['referencedDecl']
            if ref['id'] in local and simple(parts[1]):
                return ref['name'].encode()

    for node in walk(body):
        if not span(node):
            continue
        kind, parts = node['kind'], node.get('inner', [])
        a, b = span(node)
        if kind == 'CompoundStmt':
            for first, second in zip(parts, parts[1:]):
                if first['kind'] != second['kind']:
                    continue
                x, y = writer(first), writer(second)
                if not x or not y or x == y:
                    continue
                start, end = span(first)
                after, stop = span(second)
                gap = text[end:after]
                decl = first['kind'] == 'DeclStmt'
                if gap.strip() != (b'' if decl else b';'):
                    continue
                if re.search(rb'\b' + x + rb'\b', raw(second)) or re.search(rb'\b' + y + rb'\b', raw(first)):
                    continue  # read/write dependency, including capture of a shadowed name
                yield 'declarations' if decl else 'statements', [(start, stop, raw(second) + gap + raw(first))]
        elif kind == 'BinaryOperator' and node['opcode'] in REVERSE and all(simple(n, True) for n in parts):
            left, right = parts
            op = node['opcode']
            if text[span(left)[1]:span(right)[0]].strip() != op.encode() or raw(left) == raw(right):
                continue
            yield 'expression', [(a, b, b'(' + raw(right) + b' ' + REVERSE[op].encode() + b' ' + raw(left) + b')')]
        elif kind == 'ReturnStmt' and parts and parts[0]['kind'] == 'BinaryOperator':
            expr = parts[0]
            op = expr['opcode']
            left, right = expr['inner']
            if (not span(expr) or op not in (*REVERSE, '-', '/', '%', '<<', '>>')
                    or not all(simple(n) for n in (left, right))
                    or not INTEGER.fullmatch(typename(expr)) or fn['kind'] != 'FunctionDecl'):
                continue
            begin = span(fn)[0]
            line = text.rfind(b'\n', 0, begin) + 1
            if text[line:begin].strip() not in (b'', b'extern "C"'):
                continue
            name = f"variant_{fn['name']}_{a}".encode()
            if name in text:
                continue
            helper = (f'static inline {typename(expr)} {name.decode()}({typename(left)} lhs, '
                      f'{typename(right)} rhs) {{ return lhs {op} rhs; }} ').encode()
            yield 'helper', [(*span(expr), name + b'(' + raw(left) + b', ' + raw(right) + b')'),
                             (line, line, helper)]
        elif kind == 'WhileStmt' and len(parts) == 2 and all(span(n) for n in parts):
            cond, loop = parts
            stop = span(loop)[0]
            if re.fullmatch(rb'while\s*\(\s*' + re.escape(raw(cond)) + rb'\s*\)\s*', text[a:stop]):
                start, end = span(cond)
                yield 'loop', [(end, end, b';'), (start, start, b'; '), (a, a + 5, b'for')]
        elif kind == 'ForStmt' and len(parts) == 5:
            init, variable, cond, step, loop = parts
            if variable or not cond or any(not span(n) for n in parts if n):
                continue
            if not init and not step:
                start, end = span(cond)
                stop = span(loop)[0]
                if re.fullmatch(rb'for\s*\(\s*;\s*', text[a:start]) and re.fullmatch(rb'\s*;\s*\)\s*', text[end:stop]):
                    yield 'loop', [(end, stop, text[end:stop].replace(b';', b'')),
                                   (a, start, text[a:start].replace(b'for', b'while').replace(b';', b''))]
            elif (loop['kind'] == 'CompoundStmt' and not any(n['kind'] in (
                    'ContinueStmt', 'GotoStmt', 'LabelStmt', 'CaseStmt', 'DefaultStmt') for n in walk(loop))):
                # Retain the initializer's scope; end body-local lifetimes before stepping.
                prefix = raw(init).rstrip(b';') + b'; ' if init else b''
                suffix = raw(step) + b'; ' if step else b''
                if b'\n' not in text[a:span(loop)[0]]:
                    yield 'loop', [(a, b, b'{ ' + prefix + b'while (' + raw(cond) + b') { ' + raw(loop)
                                    + b' ' + suffix + b'} }')]


def apply(text, edits):
    for start, end, replacement in edits:  # rightmost edit first
        text = text[:start] + replacement + text[end:]
    return text


def distance(body, rels, rom, mode, sites):
    """Mutador byte score plus differing ROM instruction slots (pools count too)."""
    thumb = mode == 'thumb'
    common = min(len(body), len(rom))
    rels = {off: kind for off, kind in rels.items() if off + 4 <= common}
    extra = sites + vm.rom_blx_sites(rom, rels, thumb)
    a = vm.masked_with_extra(body, rels, thumb, extra)
    b = vm.masked_with_extra(rom, rels, thumb, extra)
    diff = abs(len(a) - len(b)) + sum(x != y for x, y in zip(a, b))
    slots = offset = 0
    while offset < max(len(a), len(b)):
        data = rom if offset < len(rom) else body
        width = 2 if thumb else 4
        if (thumb and offset + 4 <= len(data) and data[offset + 1] & 0xf8 == 0xf0
                and data[offset + 3] & 0xe8 == 0xe8):
            width = 4  # Thumb BL / BLX pair
        slots += a[offset:offset + width] != b[offset:offset + width]
        offset += width
    return diff, slots, len(body)


def run(args):
    src = args.source.resolve()
    original = src.read_bytes()
    module, compiler, flags, row = profile(src, args)
    includes = '' if row else vm.source_include_flags()
    fn, body = parse(src, original, args.symbol, flags, includes)
    plan = [('baseline', [])] + list(islice(variants(original, fn, body), args.limit))
    print(f'{args.source}: {args.symbol} {module} mwccarm {compiler} {flags}')
    if len(plan) == 1:
        print('No supported independent edits.')
        return 1
    labels = ['baseline'] + [f'{rule} @{edits[0][0]:#x}' for rule, edits in plan[1:]]
    if args.diff is not None:
        if not 0 < args.diff < len(plan):
            raise ValueError('diff ID outside generated plan')
        changed = apply(original, plan[args.diff][1])
        sys.stdout.writelines(difflib.unified_diff(original.decode().splitlines(True), changed.decode().splitlines(True),
                                                   str(args.source), f'variant-{args.diff}'))
    if args.plan:
        for i, label in enumerate(labels):
            print(f'  {i:3} {label}')
        return 0
    rom, mode, sites = reference(module, args.address, row)
    print(f'{args.address:#010x} {mode} ROM={len(rom)} variants={len(plan)-1} (masked; slots include pools)')
    vm.ensure_ccbin()
    scratch = vm.temp_scratch_dir('search-variants', root=vm.ROOT)

    def evaluate(item):
        with tempfile.TemporaryDirectory(dir=scratch) as directory:
            tmp = Path(directory)
            unit, obj = tmp / src.name, tmp / 'candidate.o'
            unit.write_bytes(apply(original, item[1]))
            (tmp / 'headers').symlink_to(src.parent, target_is_directory=True)
            ok, msg = vm.compile_obj(compiler, unit, f'{flags} -i {tmp}/headers {includes}', obj, tmp)
            if not ok:
                return ' '.join(msg.replace(directory, '<scratch>').split())[:300]
            names = find_symbols([name for name, _ in vm.object_functions(obj)], args.symbol)
            if len(names) != 1:
                return f'expected one object function, found {len(names)}'
            code, rels, _ = vm.elf_func(obj, names[0])
            score = distance(code, rels, rom, mode, sites)
            guidance = []
            if args.guided and score[0]:
                try:
                    guidance = explain.from_raw_pair(rom, code, sites, rels.keys(), mode)['suggestions']
                except (ValueError, IndexError):
                    pass
            return score, guidance

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        results = list(pool.map(evaluate, plan))
    ranked = []
    for i, result in enumerate(results):
        if isinstance(result, str):
            print(f'  {i:3} {labels[i]}: {result}', file=sys.stderr)
        else:
            score, guidance = result
            ranked.append((score, i, guidance))
    ranked.sort(key=lambda item: (item[0][1], item[0][0], item[1]))
    for rank, ((diff, slots, size), i, guidance) in enumerate(ranked):
        if rank < args.top or not i:
            line = f'  {i:3} bytes={diff} insn={slots} size={size} {labels[i]}'
            if guidance:
                line += ' | focus=' + ','.join(f"{x['group']}->{'/'.join(x['search_rules'])}" for x in guidance)
            print(line)
    if len(ranked) != len(results):
        return 2
    if args.guided and ranked and ranked[0][2]:
        focus = []
        for item in ranked[0][2]:
            for rule in item['search_rules']:
                if rule not in focus:
                    focus.append(rule)
        print('guided next rules: ' + ', '.join(focus))
    return int(ranked[0][0][0] != 0)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('source', type=Path)
    ap.add_argument('symbol')
    ap.add_argument('address', nargs='?', type=lambda s: int(s, 0), help='PAL address; optional for standalone plans')
    ap.add_argument('--dry-run', '--plan', dest='plan', action='store_true', help='list edits without CodeWarrior or ROM')
    ap.add_argument('--native', choices=tuple(native.LAYOUTS), help='native module for a scratch C source')
    ap.add_argument('--size', type=lambda s: int(s, 0), help='unregistered native ROM extent')
    ap.add_argument('--index', type=lambda s: int(s, 0), help='unregistered selector (default: address)')
    ap.add_argument('--thumb', action='store_true', help='unregistered native Thumb target')
    ap.add_argument('--profile', choices=(*native.NATIVE_PROFILES, '2.0/sp2'), help='unregistered native compiler profile')
    ap.add_argument('-j', '--jobs', type=int, default=1, help='maximum concurrent compilers (default 1)')
    ap.add_argument('--limit', type=int, default=64, help='maximum variants excluding baseline (default 64)')
    ap.add_argument('--top', type=int, default=10, help='report this many best scores plus baseline')
    ap.add_argument('--diff', type=int, metavar='ID', help='print unified diff of this candidate')
    ap.add_argument('--guided', action='store_true', help='label top variants with instruction-diff guided next search rules')
    args = ap.parse_args(argv)
    if min(args.jobs, args.limit, args.top) < 1:
        ap.error('--jobs, --limit and --top must be positive')
    if args.address is None and not args.plan:
        ap.error('ADDRESS is required unless planning')
    if not args.native and any((args.size is not None, args.index is not None, args.thumb, args.profile)):
        ap.error('--size, --index, --thumb and --profile require --native')
    try:
        return run(args)
    except (OSError, ValueError, LookupError) as error:
        ap.error(str(error))


if __name__ == '__main__':
    sys.exit(main())
