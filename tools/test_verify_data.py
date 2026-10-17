"""Exact data bytes and resolved pointers must fail closed on incomplete proof."""
import struct
from tempfile import TemporaryDirectory
from pathlib import Path

from codegen_matrix import compile_obj
from elftools.elf.elffile import ELFFile
from gen_data_unit import BASE
from verify_data import (ROOT, claim_extent, compare_bytes, data_symbol,
                         original_pointers, pointer_targets, resolve_pointers)
from verify_matches import flags_for, VERSION


def rejected(function, *args, **kwargs):
    try:
        function(*args, **kwargs)
    except ValueError:
        return
    raise AssertionError('unproven initialized data passed verification')


def altered_object(obj, destination, name, *, relocation_offset=None, kind=None,
                   duplicate=False, rel=False):
    """Change actual ELF relocation records, keeping the compiled object payload."""
    content = bytearray(obj.read_bytes())
    with obj.open('rb') as stream:
        elf = ELFFile(stream)
        assert elf.elfclass == 32 and elf.little_endian
        symbol = elf.get_section_by_name('.symtab').get_symbol_by_name(name)[0]
        for section_index, section in enumerate(elf.iter_sections()):
            if section['sh_type'] != 'SHT_RELA' or section['sh_info'] != symbol['st_shndx']:
                continue
            records = list(section.iter_relocations())
            selected = [i for i, record in enumerate(records)
                        if symbol['st_value'] <= record['r_offset'] < symbol['st_value'] + symbol['st_size']]
            assert len(selected) == 2
            first, second = selected
            if relocation_offset is not None:
                struct.pack_into('<I', content, section['sh_offset'] + first * 12,
                                 symbol['st_value'] + relocation_offset)
            if kind is not None:
                info = records[first]['r_info']
                struct.pack_into('<I', content, section['sh_offset'] + first * 12 + 4,
                                 (info & ~255) | kind)
            if duplicate:
                struct.pack_into('<I', content, section['sh_offset'] + second * 12,
                                 records[first]['r_offset'])
            if rel:
                data = elf.get_section(symbol['st_shndx'])
                rel_offset = len(content)
                for record in records:
                    struct.pack_into('<i', content, data['sh_offset'] + record['r_offset'],
                                     record['r_addend'])
                    content.extend(struct.pack('<II', record['r_offset'], record['r_info']))
                header = elf.header['e_shoff'] + section_index * elf.header['e_shentsize']
                for field, value in ((4, 9), (16, rel_offset), (20, len(records) * 8), (36, 8)):
                    struct.pack_into('<I', content, header + field, value)
            break
        else:
            raise AssertionError('compiler emitted no pointer relocations')
    destination.write_bytes(content)
    return destination


def main():
    original = bytes.fromhex('ac d9 0d 02')
    compare_bytes(original, original)
    for changed in (bytes.fromhex('8c d9 0d 02'), original[:3], original + b'\0'):
        rejected(compare_bytes, changed, original)
    claim = dict(source='table.c', symbol='table', bytes=4, understood_bytes=4)
    model = dict(by_name={'table': [('table', 'data', 0x200)]}, relocs=[])
    units = {'table.c': {'.data': (0x200, 0x204)}}
    assert claim_extent(model, units, claim) == (0x200, 4)
    relocated = dict(model, relocs=[(0x200, 'load', 0x1234, 0)])
    rejected(claim_extent, relocated, units, claim)
    assert claim_extent(relocated, units, claim, allow_relocations=True) == (0x200, 4)
    rejected(claim_extent, model, dict(units, alias={'.data': (0x202, 0x206)}), claim)

    body = bytes(8)
    refs = {0: (2, 'destination', 0), 4: (2, 'destination', 4)}
    expected = {0: (BASE + 0x100, 0), 4: (BASE + 0x100, 4)}
    targets = {'destination': BASE + 0x100}
    exact = struct.pack('<II', BASE + 0x100, BASE + 0x104)
    assert resolve_pointers(body, refs, expected, targets) == exact
    rejected(resolve_pointers, body, refs, expected, {'destination': BASE + 0x200})
    rejected(resolve_pointers, body, refs, expected, {})
    for bad in ({0: (2, 'destination', 1), 4: refs[4]},
                {0: refs[0]}, {**refs, 8: refs[0]}, {0: refs[0], 3: refs[4]},
                {0: (3, 'destination', 0), 4: refs[4]}):
        rejected(resolve_pointers, body, bad, expected, targets)
    for offset in (-4, 1, 8):
        rejected(resolve_pointers, body, {offset: refs[0]}, {offset: expected[0]}, targets)

    (ROOT / 'build').mkdir(exist_ok=True)
    with TemporaryDirectory(dir=ROOT / 'build') as directory:
        directory = Path(directory)
        source, obj = directory / 'pointer.c', directory / 'pointer.o'
        source.write_text('extern int destination;\n'
                          'int* pointers[2] = {&destination, &destination + 1};\n'
                          'extern void thumb_fn(void);\n'
                          'void (*thumb_pointer)(void) = thumb_fn;\n')
        ok, message = compile_obj(VERSION, source, flags_for(source), obj, directory)
        assert ok, message
        rejected(data_symbol, obj, 'pointers', 8)
        rejected(data_symbol, obj, 'missing', 4)
        rejected(data_symbol, obj, 'pointers', 4)
        symbols_file = directory / 'symbols.txt'
        symbols_file.write_text(f'destination kind:data addr:{BASE + 0x100:#010x}\n'
                                f'thumb_fn kind:function(thumb,size=0x4) addr:{BASE + 0x200:#010x}\n')
        pointer_model = dict(model=directory, rom=exact, relocs=[
            (BASE, 'load', BASE + 0x100, 0), (BASE + 4, 'ptr', BASE + 0x100, 4)])
        assert data_symbol(obj, 'pointers', 8, pointer_model, BASE) == exact
        rel = altered_object(obj, directory / 'rel.o', 'pointers', rel=True)
        assert data_symbol(rel, 'pointers', 8, pointer_model, BASE) == exact
        rejected(data_symbol, obj, 'pointers', 8, pointer_model)
        for address in (BASE - 1, BASE + 1):
            rejected(data_symbol, obj, 'pointers', 8, pointer_model, address)
        for changes in (dict(relocation_offset=1), dict(relocation_offset=6),
                        dict(relocation_offset=8), dict(kind=3), dict(duplicate=True)):
            bad = altered_object(obj, directory / 'bad.o', 'pointers', **changes)
            rejected(data_symbol, bad, 'pointers', 8, pointer_model, BASE)
        for relocs in (pointer_model['relocs'][:1], pointer_model['relocs'] * 2,
                       [(BASE - 1, 'load', BASE + 0x100, 0)],
                       [(BASE + 5, 'load', BASE + 0x100, 0)],
                       [(BASE, 'call', BASE + 0x100, 0)],
                       [(BASE + 1, 'load', BASE + 0x100, 0)],
                       [(BASE, 'load', BASE + 0x100, 1)]):
            rejected(data_symbol, obj, 'pointers', 8, dict(pointer_model, relocs=relocs), BASE)
        rejected(original_pointers, pointer_model, BASE, 0)
        rejected(original_pointers, pointer_model, BASE, 6)
        rejected(original_pointers, pointer_model, BASE + 2, 6)

        thumb = struct.pack('<I', BASE + 0x201)
        thumb_model = dict(pointer_model, rom=thumb, relocs=[(BASE, 'load', BASE + 0x200, 1)])
        assert data_symbol(obj, 'thumb_pointer', 4, thumb_model, BASE) == thumb
        # Clearing the tag in either the target's declaration or original bytes fails.
        untagged = dict(thumb_model, rom=struct.pack('<I', BASE + 0x200),
                        relocs=[(BASE, 'load', BASE + 0x200, 0)])
        rejected(data_symbol, obj, 'thumb_pointer', 4, untagged, BASE)
        symbols_file.write_text(symbols_file.read_text().replace('function(thumb,', 'function(arm,'))
        rejected(data_symbol, obj, 'thumb_pointer', 4, thumb_model, BASE)
        symbols_file.write_text(f'destination kind:data addr:{BASE + 0x100:#010x}\n'
                                f'unrelated kind:data addr:{BASE + 0x300:#010x}\n'
                                f'unrelated kind:data addr:{BASE + 0x304:#010x}\n')
        assert data_symbol(obj, 'pointers', 8, pointer_model, BASE) == exact
        symbols_file.write_text(symbols_file.read_text() + f'destination kind:data addr:{BASE + 0x100:#010x}\n')
        assert data_symbol(obj, 'pointers', 8, pointer_model, BASE) == exact
        symbols_file.write_text(symbols_file.read_text() + f'destination kind:data addr:{BASE + 0x104:#010x}\n')
        rejected(data_symbol, obj, 'pointers', 8, pointer_model, BASE)
        rejected(pointer_targets, pointer_model)
    print('unmasked bytes, resolved REL/RELA pointers, Thumb tags and rejection regressions: PASS')


if __name__ == '__main__':
    main()
