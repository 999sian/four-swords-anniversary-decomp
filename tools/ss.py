#!/usr/bin/env python3
"""Compile one PAL ARM9/ARM9i source and compare its functions with the ROM."""
import argparse
from collections import Counter
from pathlib import Path
import shutil
import tempfile

import codegen_matrix as cm
import pool_check as pool
import verify_matches as vm
import verify_strict as strict


def compile_unit(src, sizes):
    cm.ensure_ccbin()
    with tempfile.TemporaryDirectory(dir=vm.temp_scratch_dir('ss')) as tmp:
        work = Path(tmp)
        for f in src.parent.iterdir():
            if f.is_file() and (f == src or not vm.PROBE_RE.search(f.name)):
                shutil.copy(f, work)
        (work / 'src').mkdir()
        for f in (cm.ROOT / 'src').glob('*.h'):
            shutil.copy(f, work / 'src')
        flags = f'{vm.flags_for(src)} -i {work} -i {work}/src {cm.source_include_flags()}'
        obj = work / 'o.o'
        ok, msg = cm.compile_obj(vm.VERSION, work / src.name, flags, obj, work)
        if not ok:
            raise ValueError(f'compile failed: {msg}')
        return (strict.obj_funcs_with_relocs(obj, sizes), pool.func_reloc_symbols(obj, sizes),
                set(cm.asm_exports(obj)))


def targets(src, syms):
    # Include unfinished rows too: collect_rows intentionally drops everything but MATCH.
    path = src.relative_to(cm.ROOT).as_posix()
    rows = {}
    starts = {}
    for ledger in vm.claim_files():
        for line in ledger.read_text().splitlines():
            if path not in line or line.lstrip().startswith('#'):
                continue
            fields = line.split('\t', 6) if '\t' in line else line.split(maxsplit=6)
            if len(fields) < 6 or fields[5].strip() != path:
                continue
            row = dict(zip(('addr', 'name', 'size', 'mode', 'status', 'source', 'notes'), fields))
            addr, size, thumb = vm.resolve(row, syms)
            starts[int(row['addr'], 16)] = addr
            rows.setdefault(addr, (size, thumb, []))[2].append(row['name'])
    for addr, groups in strict.rom_directive_names(src).items():
        addr = starts.get(addr, addr)
        if addr not in rows:
            mode, size = syms.get(addr, ('arm', 0))
            rows[addr] = size, mode == 'thumb', []
        for names in groups:
            rows[addr][2].extend(names)
    return rows


def classify(body, rom, records, slots, resolve, thumb, extra):
    errors, notes = [], []
    n = min(len(body), len(rom))
    if len(body) != len(rom):
        errors.append('SIZE')
    rels = {o: t for o, (t, _, _) in records.items() if o + 4 <= n}
    mine, orig = (vm.masked_with_extra(b, rels, thumb, extra) for b in (body, rom))
    first = next((i for i in range(n) if mine[i] != orig[i]), None)
    if first is not None:
        errors.append('CODE')
        notes.append(f'first unmasked byte +0x{first:x}')
    for off, (kind, _, name) in sorted(records.items()):
        if kind != cm.R_ARM_ABS32:
            if kind not in pool.BRANCH_TYPES:
                errors.append('UNKNOWN-RELOC')
                notes.append(f'+0x{off:x} relocation {kind} {name}')
            continue
        sym, add = slots.get(off, (name, None))
        val = resolve(sym, add) if add is not None else None
        if val is None or off + 4 > n:
            errors.append('POOL-UNRESOLVED')
            notes.append(f'+0x{off:x} {sym} unresolved')
        else:
            val &= 0xffffffff
            word = int.from_bytes(rom[off:off+4], 'little')
            if word != val:
                errors.append('POOL-BIT' if word == val | 1 else 'POOL-DIFF')
            notes.append(f'+0x{off:x} {sym} obj={val:#010x} rom={word:#010x}')
    verdict = '+'.join(dict.fromkeys(errors)) or ('MASKED' if records or body != rom else 'EXACT')
    return verdict, notes


def run(src, dump):
    syms = vm.dsd_symbols() | vm.dsd_symbols('arm9i')
    names = vm.dsd_names() | vm.dsd_names('arm9i')
    resolve = pool.make_resolver(pool.load_namemap() | vm.dsd_all_syms('arm9i'), {})
    iw = vm.interworking_sites() | vm.interworking_sites('arm9i')
    rows = targets(src, syms)
    sizes = {name: size for size, _, aliases in rows.values() for name in aliases}
    if src.suffix.lower() == '.s':
        sizes.update({name: syms[a][1] for a, name in names.items() if a in syms})
    funcs, slots, labels = compile_unit(src, sizes)
    for addr, name in names.items():
        if name in funcs and addr in syms and addr not in rows:
            mode, size = syms[addr]
            rows[addr] = size, mode == 'thumb', [name]
    counts = Counter()
    used = set()
    images = {}
    for addr, (size, thumb, aliases) in sorted(rows.items()):
        mod = cm.module(cm.module_for_addr(addr))
        path = cm.ROOT / mod['rom']
        if path not in images:
            images[path] = path.read_bytes()
        start = addr - mod['base']
        rom = images[path][start:start+size] if start >= 0 else b''
        extra = [site - addr for site in iw if addr <= site < addr + size]
        candidates = []
        for alias in [*aliases, names.get(addr)]:
            if alias:
                candidates = [alias] if alias in funcs else strict.find_symbols(funcs, alias)
                if candidates:
                    break
        if not candidates and size:
            for fn, (body, records) in funcs.items():
                if fn in labels or fn in used or len(body) != len(rom):
                    continue
                rels = {o: r[0] for o, r in records.items()}
                if vm.masked_with_extra(body, rels, thumb, extra) == vm.masked_with_extra(rom, rels, thumb, extra):
                    candidates.append(fn)
        fn = candidates[0] if len(candidates) == 1 else None
        body, records = funcs.get(fn, (b'', {}))
        notes = []
        if size <= 0 or len(rom) != size:
            verdict = 'NO-ROM-EXTENT'
        elif not fn:
            verdict = 'AMBIGUOUS' if candidates else 'MISSING'
        elif fn in used:
            verdict = 'REUSED'
        else:
            verdict, notes = classify(body, rom, records, slots.get(fn, {}), resolve, thumb, extra)
        if fn:
            used.add(fn)
        counts[verdict] += 1
        label = fn or ','.join(candidates or aliases)
        print(f'{addr:#010x} {"thumb" if thumb else "arm"} {label} {verdict} obj={len(body)} rom={len(rom)}')
        for note in notes:
            print('  ', note)
        if dump:
            dump(addr, thumb, body, rom, records)
    for fn in sorted((funcs.keys() | labels) - used):
        counts['UNMAPPED'] += 1
        print(f'UNMAPPED {fn}')
        if dump and fn in funcs:
            body, records = funcs[fn]
            dump(0, None, body, b'', records)
    if not counts:
        raise ValueError('no function rows, ROM directives or compiled symbols')
    print(' '.join(f'{key}={count}' for key, count in counts.items()))
    return int(bool(counts.keys() - {'EXACT', 'MASKED'}))


def main(dump=None):
    parser = argparse.ArgumentParser(description=dump.__doc__ if dump else __doc__,
        epilog='Exit 0: exact or relocation-masked (not linked proof); 1: differences or incomplete; 2: error.')
    parser.add_argument('source', type=Path, help='source path, e.g. src/carve/g_0200aeac.cpp')
    src = (cm.ROOT / parser.parse_args().source).resolve()
    if not src.is_file() or src.suffix.lower() not in {'.c', '.cpp', '.s'}:
        parser.error(f'expected an existing .c, .cpp or .s file: {src}')
    try:
        return run(src, dump)
    except (ValueError, OSError) as exc:
        parser.error(str(exc))


if __name__ == '__main__':
    raise SystemExit(main())
