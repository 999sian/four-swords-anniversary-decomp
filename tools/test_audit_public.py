#!/usr/bin/env python3
"""Minimal source-audit regression: python3 tools/test_audit_public.py."""
from audit_public import scan_source, union_bytes, cpp_source_name, coverage, audit, MODELS


def main():
    code = '''// asm void ignored() { dcd 0xe12fff1e }
/* void ignored2() { asm { nop } } */
extern "C" asm void declared();
extern "C" {
// rom: 0x02005000 real
asm void real() {
    stmfd sp!, {r4,lr}
    dcd REGW(0x12345678, 0x12345670, 0x12345660), 0xe12fff1e
    dcw 0x4770
}
int semantic() { const char* s = "asm { dcd 0x1234 }"; if (*s) { return 1; } return 0; }
int hybrid() { asm { nop } asm { nop } return 0; }
asm void fallback() {
#include "romasm/test/fallback.inc"
}
}
'''
    result = scan_source('src/test.cpp', code)
    assert [d['name'] for d in result['definitions']] == ['real', 'semantic', 'hybrid', 'fallback']
    assert [d['kind'] for d in result['definitions']] == ['asm', 'semantic', 'inline_asm', 'fallback']
    assert result['asm_functions'] == 1 and result['inline_asm_blocks'] == 2
    assert result['tracked_instruction_bodies'] == 2 and result['fallback_functions'] == 1
    assert result['raw_asm_words'] == 3 and result['raw_asm_word_bytes'] == 10
    assert result['definitions'][0]['rom_address'] == 0x02005000
    assert 'stmfd' in code[result['definitions'][0]['body_start']:result['definitions'][0]['body_end']]
    values = ','.join(f'0x{n:02x}' for n in range(16))
    result = scan_source('src/data.c', 'const unsigned char data[]={' + values + '};')
    assert len(result['hex_tables']) == 1
    result = scan_source('src/data.c', '// semantic-data: amplitudes -- measured gain lookup\nconst unsigned char amplitudes[]={' + values + '};')
    assert not result['hex_tables'] and result['semantic_data_tables'][0]['name'] == 'amplitudes'
    result = scan_source('src/data.c', '// semantic-data: different -- unrelated marker\nconst unsigned char raw[]={' + values + '};')
    assert len(result['hex_tables']) == 1 and not result['semantic_data_tables']
    result = scan_source('src/data.c', 'const Record data[]={ {Named,0x1}, {Other,0x2} };')
    assert not result['hex_tables']
    result = scan_source('src/a.s', '; fake PROC\n EXPORT alias\nreal PROC\n DCW 0x4770\n ENDP\n')
    assert result['asm_functions'] == 1 and result['raw_asm_word_bytes'] == 2
    assert union_bytes([(1, 10), (2, 6), (10, 12), (15, 20)]) == 16
    assert cpp_source_name('_ZN9SoundData8openFileEPKc') == 'SoundData::openFile'
    assert cpp_source_name('_ZN9SoundDataD1Ev') == 'SoundData::~SoundData'
    # Overlaps, missing source and byte pools must not disappear from coverage.
    contents = {'dsd/arm9/delinks.txt': 'src/test.cpp:\n    .text start:0x100 end:0x120\n',
                'dsd/arm9/symbols.txt': 'real kind:function(arm,size=0x10) addr:0x100\nsemantic kind:function(arm,size=0x10) addr:0x108\n'}
    result = coverage(contents, {'src/test.cpp': scan_source('src/test.cpp', code)}, 'pal', {})
    assert result['function_extent_bytes'] == 24
    assert result['bytes_by_kind'] == {'asm': 16, 'semantic': 8}
    assert result['counts_by_kind'] == {'asm': 1, 'semantic': 1}
    assert result['files']['src/test.cpp']['semantic_bytes'] == 8
    unit = 'src/test.cpp'
    rows = coverage(contents, {unit: scan_source(unit, 'int real() { return 1; }')}, 'pal', {})['function_details']
    assert 'inferred_from_unit' not in rows[0] and rows[1]['inferred_from_unit'] is True
    # A routed inline constructor retains its header's classification. A
    # same-named constructor from an unrelated section cannot substitute.
    ctor = '_ZN3BoxC1Ev'
    header = 'src/box.h'
    fixture = {
        unit: f'asm void unrelated() {{ nop }}\n// rom: 0x100 {ctor}\n',
        'dsd/arm9/delinks.txt': 'src/route.s:\n    .text start:0x100 end:0x110\n',
        'dsd/arm9/symbols.txt': f'{ctor} kind:function(arm,size=0x10) addr:0x100\n',
        'dsd/arm9/source_layout.json': '{"routes":[{"owner":"src/route.s","section":".text",'
            '"start":{"symbol":"_ZN3BoxC1Ev"},"end":{"symbol":"_ZN3BoxC1Ev","offset":16},'
            '"inputs":[{"source":"src/test.cpp","section":".box"}]}]}',
    }
    for section, body, kind in [('box', '', 'semantic'), ('box', 'asm { nop }', 'inline_asm'), ('other', '', 'unknown')]:
        fixture[header] = f'#pragma section {section} begin\ninline __declspec(noinline) Box::Box() {{ {body} }}'
        scans = {p: scan_source(p, fixture[p]) for p in (unit, header)}
        row = coverage(fixture, scans, 'pal', {})['function_details'][0]
        assert row['kind'] == kind and 'inferred_from_unit' not in row
    result = scan_source('src/generated.s', 'AREA text,CODE\nEXPORT real\nINCLUDE romasm/a/unit.inc\nEND\n')
    assert result['fallback_functions'] == 1 and result['tracked_instruction_bodies'] == 0
    fallback_contents = {'src/generated.s': 'AREA text,CODE\nEXPORT real\nINCLUDE romasm/a/unit.inc\nEND\n'}
    for model in MODELS.values():
        fallback_contents[f'dsd/{model}/delinks.txt'] = 'src/generated.s:\n    .text start:0x100 end:0x110\n'
        fallback_contents[f'dsd/{model}/symbols.txt'] = 'real kind:function(thumb,size=0x10) addr:0x100\n'
    generated_audit = audit(fallback_contents)
    assert generated_audit['totals']['source_extent_bytes_by_kind'] == {'fallback': 16}
    assert generated_audit['regions']['pal']['bytes_by_kind'] == {'fallback': 16}
    assert generated_audit['totals']['tracked_instruction_bodies'] == 0
    result = scan_source('src/comment.cpp', 'int f() { /*\n#include \"romasm/a/f.inc\"\n*/ return 0; }')
    assert result['fallback_functions'] == 0 and result['semantic_definitions'] == 1
    result = scan_source('src/intrinsic.c', '''
int mode() { int result; __asm("mrs %0, cpsr" : "=r"(result)); return result; }
int barrier() { __asm__ __volatile__("nop"); return 0; }
''')
    assert result['inline_asm_blocks'] == 2 and result['semantic_definitions'] == 0
    macros = '#define READ(v) __asm { mrc p15, 0, v, c6, c0, 0 }\n#define INDIRECT(v) READ(v)\n'
    result = scan_source('tools/local.cpp', macros + 'int f() { int v; INDIRECT(v); return v; }')
    assert result['asm_macro_definitions'] == 1 and result['asm_macro_invocations'] == 1
    assert result['inline_asm_blocks'] == 0 and result['tracked_instruction_bodies'] == 1
    assert result['definitions'][0]['kind'] == 'inline_asm'
    contents = {'src/ops.h': macros, 'src/cross.cpp': '#include "ops.h"\nint f() { int v; INDIRECT(v); return v; }',
                'tools/outside.cpp': 'asm void outside() { nop }',
                'tools/fixture.s': 'AREA text,CODE\nfixture PROC\nNOP\nENDP\nEND\n'}
    for model in MODELS.values():
        contents[f'dsd/{model}/delinks.txt'] = 'src/cross.cpp:\n    .text start:0x100 end:0x110\n'
        contents[f'dsd/{model}/symbols.txt'] = 'f kind:function(arm,size=0x10) addr:0x100\n'
    result = audit(contents)
    assert result['totals']['asm_macro_definitions'] == 1 and result['totals']['asm_macro_invocations'] == 1
    assert result['totals']['asm_functions'] == 2 and result['totals']['tracked_instruction_bodies'] == 3
    assert not result['files']['tools/fixture.s']['modeled_owner']
    assert result['regions']['pal']['counts_by_kind'] == {'inline_asm': 1}
    assert result['regions']['pal']['bytes_by_kind'] == {'inline_asm': 16}
    result = scan_source('src/multiline.c', '#define READ(v) \\\n __asm { mrc p15, 0, v, c6, c0, 0 }\nint f() { int v; READ(v); return v; }')
    assert result['asm_macro_definitions'] == 1 and result['asm_macro_invocations'] == 1
    assert result['inline_asm_blocks'] == 0 and result['semantic_definitions'] == 0
    result = scan_source('src/mixed.cpp', 'asm void mixed() {\n#include "romasm/a/mixed.inc"\n nop\n}')
    assert result['fallback_functions'] == 0 and result['tracked_instruction_bodies'] == 1
    result = scan_source('src/continued.cpp', '#define CONDITION(v) \\\n if ((v)) { (v)++; }\nint actual() { return 1; }')
    assert [d['name'] for d in result['definitions']] == ['actual']
    result = scan_source('src/numbered.cpp', '// 12. rom: 0x02005000 named\nint named() { return 1; }')
    assert result['rom_directives'] == {'named': 0x02005000}
    assert result['definitions'][0]['rom_address'] == 0x02005000
    contents = {
        'src/aliases.cpp': '// rom: 0x100 native\nint native() { return 1; }\n'
                           '// rom: 0x110 trampoline\nasm void trampoline() { nop }\n',
        'docs/decomp/aliases.tsv': '0x100\ttrampoline\t16\tarm\tMATCH\tsrc/aliases.cpp\tlegacy name\n'
                                   '0x110\tnative\t16\tarm\tMATCH\tsrc/aliases.cpp\tlegacy name\n',
    }
    for model in MODELS.values():
        contents[f'dsd/{model}/delinks.txt'] = 'src/aliases.cpp:\n    .text start:0x100 end:0x120\n'
        contents[f'dsd/{model}/symbols.txt'] = ('native kind:function(arm,size=0x10) addr:0x100\n'
                                               'trampoline kind:function(arm,size=0x10) addr:0x110\n')
    result = audit(contents)
    assert result['regions']['pal']['counts_by_kind'] == {'semantic': 1, 'asm': 1}
    assert result['regions']['pal']['bytes_by_kind'] == {'semantic': 16, 'asm': 16}
    # Same-named regional alternatives remain conservative despite differing tags.
    contents['src/aliases.cpp'] = ('// rom: 0x100 native\nint native() { return 1; }\n'
                                  '// rom: 0x200 native\nasm int native() { nop }\n')
    result = audit(contents)
    assert result['regions']['pal']['function_details'][0]['kind'] == 'asm'
    assert result['regions']['pal']['counts_by_kind'] == {'asm': 1, 'unknown': 1}
    # Identical ARM7/ARM9 names must resolve in their own processor inventory.
    contents = {'src/nine.c': 'asm void Shared() { nop }',
                'src/arm7/native.c': 'int Shared() { return 0; }\nint Unregistered() { return 1; }',
                'dsd/arm7/native_functions.tsv': 'source\tname\tindex\taddress\tsize\tmode\nsrc/arm7/native.c\tShared\t1\t0x037c5518\t24\tarm\n',
                'docs/decomp/w3_arm7.tsv': '037c5518\t20\tarm\tsdk\tShared\tevidence\n037c5600\t16\tarm\tsdk\tOther\tevidence\n037c5700\t40\tdata\tdata\tData\tevidence\n'}
    for model in MODELS.values():
        contents[f'dsd/{model}/delinks.txt'] = 'src/nine.c:\n    .text start:0x100 end:0x120\n'
        contents[f'dsd/{model}/symbols.txt'] = 'Shared kind:function(arm,size=0x10) addr:0x100\nUnregistered kind:function(arm,size=0x10) addr:0x110\n'
    result = audit(contents)
    assert result['files']['src/arm7/native.c']['definitions_without_rom_extent'] == 1
    definition = result['files']['src/arm7/native.c']['definitions'][0]
    assert (definition['rom_address'], definition['rom_size']) == (0x037c5518, 24)
    assert result['regions']['pal']['counts_by_kind'] == {'asm': 1, 'unknown': 1}
    assert result['arm7']['functions'] == 2 and result['arm7']['function_extent_bytes'] == 40
    assert result['arm7']['registered_functions'] == 1 and result['arm7']['native_functions'] == 1
    assert result['arm7']['counts_by_kind'] == {'semantic': 1, 'raw': 1}
    assert result['arm7']['bytes_by_kind'] == {'semantic': 24, 'remaining': 16}
    assert not result['arm7']['function_inventory_complete']
    # A native extent may cover its trailing pool, never the next inventory row.
    overlapping = dict(contents, **{'docs/decomp/w3_arm7.tsv': '037c5518\t20\tarm\tsdk\tShared\tevidence\n037c552c\t16\tarm\tsdk\tOther\tevidence\n'})
    try:audit(overlapping)
    except ValueError:pass
    else:raise AssertionError('ARM7 native extent over the next function accepted')
    # Oversized inventory rows: a shorter native keeps the uncovered bytes as remaining.
    shorter = dict(contents, **{'dsd/arm7/native_functions.tsv': 'source\tname\tindex\taddress\tsize\tmode\nsrc/arm7/native.c\tShared\t1\t0x037c5518\t12\tarm\n'})
    assert audit(shorter)['arm7']['bytes_by_kind'] == {'semantic': 12, 'remaining': 24}
    del contents['docs/decomp/w3_arm7.tsv']
    try:audit(contents)
    except AssertionError:pass
    else:raise AssertionError('native ARM7 registry without inventory accepted')
    # ARM7i uses physical ownership, with a full image denominator while inventory is incomplete.
    contents['docs/decomp/w3_arm7.tsv'] = '037c5518\t20\tarm\tsdk\tShared\tevidence\n'
    contents['src/arm7i/native_leaf.c'] = 'int Shared() { return 2; }\nasm void Raw() { nop }'
    contents['dsd/arm7i/native_functions.tsv'] = ('source\tname\tindex\taddress\tsize\tcompiler\n'
        'src/arm7i/native_leaf.c\tShared\t1\t0x03040000\t24\tdsi/1.2p1\n'
        'src/arm7i/native_leaf.c\tRaw\t2\t0x02f88000\t16\t2.0/sp2\n')
    contents['dsd/arm7i/functions.tsv'] = ('address\tsize\tmode\tname\n'
                                           '0x02f88000\t16\tarm\tRaw\n'
                                           '0x03040000\t24\tarm\tShared\n')
    result = audit(contents)
    assert result['files']['src/arm7i/native_leaf.c']['definitions'][0]['rom_address'] == 0x03040000
    assert result['regions']['pal']['counts_by_kind'] == {'asm': 1, 'unknown': 1}
    assert result['arm7']['bytes_by_kind']['semantic'] == 24
    assert result['arm7i']['native_functions'] == 1 and result['arm7i']['native_function_bytes'] == 24
    assert result['arm7i']['remaining_image_bytes'] == 0x49710-24
    assert result['arm7i']['function_inventory_complete']
    assert result['arm7i']['function_inventory_functions'] == 2
    assert result['arm7i']['function_inventory_native_functions'] == 1
    assert result['arm7i']['function_inventory_native_bytes'] == 24
    assert result['arm7i']['function_inventory_remaining_functions'] == 1
    assert result['arm7i']['function_inventory_remaining_bytes'] == 16
    # ARM9i native definitions resolve independently from identically named ARM9 functions.
    contents['src/arm9i/native_leaf.c'] = 'int Shared() { return 3; }\nasm void Raw9i() { nop }'
    contents['dsd/arm9i/native_functions.tsv'] = ('source\tname\tindex\taddress\tsize\tcompiler\n'
        'src/arm9i/native_leaf.c\tShared\t1\t0x021870e0\t24\tdsi/1.2p1\n'
        'src/arm9i/native_leaf.c\tRaw9i\t2\t0x02187100\t16\tdsi/1.2p1\n')
    result = audit(contents)
    assert result['files']['src/arm9i/native_leaf.c']['definitions'][0]['rom_address'] == 0x021870e0
    assert result['arm9i']['native_functions'] == 1 and result['arm9i']['native_function_bytes'] == 24
    assert result['arm9i']['remaining_image_bytes'] == 0x4794-24
    assert not result['arm9i']['function_inventory_complete']
    assert result['regions']['pal']['counts_by_kind'] == {'asm': 1, 'unknown': 1}
    assert result['arm7i']['native_function_bytes'] == 24
    del contents['src/arm9i/native_leaf.c'], contents['dsd/arm9i/native_functions.tsv']
    # Exit statuses must be boolean: POSIX truncates byte counts that are multiples of256.
    import contextlib,io,json,sys,tempfile
    from pathlib import Path
    from audit_public import main as audit_main
    contents['src/nine.c'] = 'int Shared() { return 0; } int Unregistered() { return 1; }'
    contents['src/arm7i/native_leaf.c'] = 'int Shared() { return 2; } int Raw() { return 0; }'
    contents['dsd/arm7i/native_functions.tsv'] = ('source\tname\tindex\taddress\tsize\tcompiler\n'
        'src/arm7i/native_leaf.c\tShared\t1\t0x03040000\t16208\tdsi/1.2p1\n'
        'src/arm7i/native_leaf.c\tRaw\t2\t0x02f88000\t284352\t2.0/sp2\n')
    contents['dsd/arm7i/functions.tsv'] = ('address\tsize\tmode\tname\n'
                                           '0x02f88000\t284352\tarm\tRaw\n'
                                           '0x03040000\t16208\tarm\tShared\n')
    result = audit(contents)
    assert not result['totals']['tracked_instruction_bodies'] and result['arm7']['bytes_by_kind']['remaining'] == 0
    assert result['arm7i']['remaining_image_bytes'] == 256
    with tempfile.TemporaryDirectory() as directory:
        snapshot=Path(directory)/'snapshot.json';snapshot.write_text(json.dumps(contents));saved=sys.argv
        try:
            sys.argv=['audit_public.py','--snapshot',str(snapshot),'--check','--json']
            # Isolate the existing 256-byte ARM7i exit-status regression from ARM9i's remaining scope.
            from unittest.mock import patch
            result['arm9i']['remaining_image_bytes'] = 0
            with patch('audit_public.audit', return_value=result), contextlib.redirect_stdout(io.StringIO()):assert audit_main() == 1
        finally:sys.argv=saved
    # A tracked path deleted from the working tree must not crash or retain stale definitions.
    with tempfile.TemporaryDirectory() as directory:
        root = Path(directory)
        working = dict(contents, **{'src/alive.c': 'int alive() { return 1; }'})
        for path, text in working.items():
            target = root / path
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text(text)
        tracked = ('\0'.join([*working, 'src/deleted.h']) + '\0').encode()
        output = io.StringIO()
        saved = sys.argv
        try:
            sys.argv = ['audit_public.py', '--json']
            with patch('audit_public.ROOT', root), \
                    patch('audit_public.subprocess.check_output', return_value=tracked), \
                    contextlib.redirect_stdout(output):
                assert audit_main() == 0
        finally:
            sys.argv = saved
        current = json.loads(output.getvalue())
        assert 'src/deleted.h' not in current['files']
        assert current['files']['src/alive.c']['semantic_definitions'] == 1
    print('audit_public regression: PASS')


if __name__ == '__main__':
    main()
