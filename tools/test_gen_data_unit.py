#!/usr/bin/env python3
"""Byte-boundary regression for the regional ADS data generator (stdlib only)."""
import struct
import tempfile
import unittest
from collections import Counter, defaultdict
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

import gen_data_unit as generator
from region_port import Port, Rel, Relocs, Sym, load_data_boundaries, units_of


def models(start_offset=3, interior=True):
    result=[]
    for region,shift in zip(generator.REGIONS,(0,32,64)):
        start=generator.BASE+start_offset+shift
        target=generator.BASE+128+shift
        data=bytearray(range(256))*2
        pointer_offset=(-start)&3
        struct.pack_into('<I',data,start-generator.BASE+pointer_offset,target)
        struct.pack_into('<I',data,start-generator.BASE+pointer_offset+8,target)
        end=start+(16 if start_offset==0 else pointer_offset+14)
        symbols=[('start','data',start),('end','data',end),('target','data',target)]
        if interior:symbols.append(('inside','data',start+pointer_offset+1))
        by_addr=defaultdict(list);by_name=defaultdict(list)
        for symbol in symbols:by_addr[symbol[2]].append(symbol);by_name[symbol[0]].append(symbol)
        result.append(dict(name=region,rom=bytes(data),symbols=symbols,by_addr=by_addr,by_name=by_name,
            model=Path(region), sections={'.blob':(generator.BASE,generator.BASE+16),'.data':(generator.BASE+shift,generator.BASE+256),'.bss':(generator.BASE+256,generator.BASE+512)},
            relocs=[(start+pointer_offset,'load',target,0)]))
    return result


def generate(models):
    lo=models[0]['by_name']['start'][0][2];hi=models[0]['by_name']['end'][0][2]
    def units(path):
        model=next((m for m in models if str(path.parent)==str(m['model'])), models[0])
        span=(model['by_name']['start'][0][2],model['by_name']['end'][0][2])
        return {'test.s':{'.data':span}}
    with patch.object(generator,'load_model',side_effect=models),patch.object(generator,'parse_units',side_effect=units):
        return generator.generate(lo,hi,'test.s')


def elf_fixture(data, symbol=None, relocation=None):
    """Small ELF32 ARM object built without an assembler."""
    names=b'\0.data\0.shstrtab\0.symtab\0.strtab\0.rel.data\0'
    symbols=bytes(16)+struct.pack('<IIIBBH',1,0,len(data),3,0,1)
    if symbol is not None:
        value,size=symbol
        symbols+=struct.pack('<IIIBBH',7,value,size,0x11,0,1)
    payloads=[data,names,symbols,b'\0.data\0tail\0']
    if relocation is not None:
        payloads.append(struct.pack('<II',relocation,2))  # R_ARM_ABS32
    raw=bytearray(52);sections=[bytes(40)]
    for index,payload in enumerate(payloads,1):
        raw.extend(bytes((-len(raw))&3));offset=len(raw);raw.extend(payload)
        name=(1,7,17,25,33)[index-1]
        kind=(1,3,2,3,9)[index-1]
        flags=3 if index==1 else 0
        link=4 if index==3 else 3 if index==5 else 0
        info=1 if index in (3,5) else 0
        entry_size=16 if index==3 else 8 if index==5 else 0
        sections.append(struct.pack('<10I',name,kind,flags,0,offset,len(payload),link,info,1,entry_size))
    raw.extend(bytes((-len(raw))&3));section_offset=len(raw)
    raw.extend(b''.join(sections))
    ident=b'\x7fELF\x01\x01\x01'+bytes(9)
    raw[:52]=struct.pack('<16sHHIIIIIHHHHHH',ident,1,40,1,0,0,section_offset,0,52,0,0,40,len(sections),2)
    return bytes(raw),section_offset+40+20


class ObjectPadding(unittest.TestCase):
    def trim(self, data, expected=5, symbol=None, relocation=None):
        raw,field=elf_fixture(data,symbol,relocation)
        unit='src/carve_data/test.s';start=generator.BASE+3
        model={'model':Path('unused'), 'sections':{'.data':(generator.BASE,start+expected)}}
        with tempfile.TemporaryDirectory() as directory:
            path=Path(directory)/'test.o';path.write_bytes(raw)
            with patch.object(generator,'load_model',return_value=model),patch.object(generator,'parse_units',return_value={unit:{'.data':(start,start+expected)}}):
                generator.trim_object(path,unit,'pal')
            return raw,path.read_bytes(),field

    def test_zero_padding_changes_only_section_size(self):
        before,after,field=self.trim(b'abcde\0\0\0')
        expected=bytearray(before);struct.pack_into('<I',expected,field,5)
        self.assertEqual(after,bytes(expected))
        self.assertEqual(len(before),len(after))

    def test_nonzero_padding_is_rejected(self):
        with self.assertRaisesRegex(ValueError,'nonzero'):
            self.trim(b'abcde\0\x01\0')

    def test_symbol_in_or_overlapping_padding_is_rejected(self):
        for symbol in ((5,0),(4,2)):
            with self.subTest(symbol=symbol),self.assertRaisesRegex(ValueError,'symbol'):
                self.trim(b'abcde\0\0\0',symbol=symbol)

    def test_relocation_in_or_overlapping_padding_is_rejected(self):
        for offset in (5,2):
            with self.subTest(offset=offset),self.assertRaisesRegex(ValueError,'relocation'):
                self.trim(b'abcde\0\0\0',relocation=offset)

    def test_aligned_owner_is_unchanged(self):
        before,after,_=self.trim(b'abcdefgh',expected=8)
        self.assertEqual(before,after)

    def test_unexpected_size_is_rejected(self):
        with self.assertRaisesRegex(ValueError,'size'):
            self.trim(b'abcde'+bytes(7))


class BoundaryContracts(unittest.TestCase):
    def fixture(self):
        port=Port.__new__(Port)
        port.data=(0x100,0x200);port.tdata=(0x300,0x400)
        port.syms=[Sym('anchor','data','any',0x120),Sym('boundary','data','any',0x154)]
        port.boundaries={'boundary':('anchor',52)}
        port.boundary_roles={('native.c','end'):'boundary',('tail.s','start'):'boundary'}
        port.tus=[('native.c',[('.data',0x120,0x154)]),('tail.s',[('.data',0x154,0x200)])]
        port.dstatus={0x120:'referenced'};port.pairs={0x120:{0x320:1}}
        return port

    def test_named_boundary_maps_from_proven_anchor(self):
        port=self.fixture();port.validate_data_boundaries()
        symbols=[Sym('anchor','data','any',0x320)]
        port.map_data_boundaries(symbols)
        self.assertEqual(port.boundary_targets,{'boundary':0x354})
        self.assertEqual([(s.name,s.addr) for s in symbols],[('anchor',0x320),('boundary',0x354)])

    def test_unproven_or_ambiguous_anchor_is_rejected(self):
        for change in ('renamed','missing_status','conflicting','outside'):
            port=self.fixture();address=0x320
            if change=='renamed':port.dstatus[0x120]='renamed'
            elif change=='missing_status':port.dstatus.clear()
            elif change=='conflicting':port.pairs[0x120][0x324]=1
            else:address=0x2f0
            with self.subTest(change=change),self.assertRaisesRegex(ValueError,'unproven|ambiguous|outside'):
                port.map_data_boundaries([Sym('anchor','data','any',address)])

    def test_boundary_offset_must_equal_registered_pal_owner(self):
        port=self.fixture();port.boundaries['boundary']=('anchor',51)
        with self.assertRaisesRegex(ValueError,'PAL anchor'):
            port.validate_data_boundaries()

    def test_missing_or_bss_anchor_is_rejected(self):
        for change in ('missing','bss'):
            port=self.fixture()
            if change=='missing':port.syms=port.syms[1:]
            else:
                port.syms[0].addr=0x200;port.syms[1].addr=0x234
                port.tus=[('native.c',[('.data',0x120,0x234)]),('tail.s',[('.data',0x234,0x240)])]
            with self.subTest(change=change),self.assertRaises(ValueError):
                port.validate_data_boundaries()

    def test_duplicate_owner_or_section_is_rejected(self):
        for contents in ('test.s:\n    .data start:0x100 end:0x104\ntest.s:\n',
                         'test.s:\n    .data start:0x100 end:0x104\n    .data start:0x104 end:0x108\n'):
            with tempfile.TemporaryDirectory() as directory:
                path=Path(directory)/'delinks.txt';path.write_text(contents)
                with self.assertRaisesRegex(ValueError,'duplicate'):
                    generator.parse_units(path)

    def test_invalid_metadata_is_rejected(self):
        header='source\tendpoint\tsymbol\tanchor\toffset\n'
        valid='native.c\tend\tboundary\tanchor\t52\n'
        rows=[valid+valid,valid+'tail.s\tstart\tboundary\tanchor\t53\n',
              'native.c\tbogus\tboundary\tanchor\t52\n',
              'native.c\tend\tboundary\tanchor\t-1\n',
              'native.c\tend\tboundary\tboundary\t0\n',
              'native.c\tend\tboundary\tanchor\n']
        for row in rows:
            with tempfile.TemporaryDirectory() as directory:
                path=Path(directory)/'data_boundaries.tsv';path.write_text(header+row)
                with self.subTest(row=row),self.assertRaises(ValueError):
                    load_data_boundaries(path)


class RegionalFunctionBoundaries(unittest.TestCase):
    def fixture(self, targets=(0x020af378, 0x020af378), kind='arm_call', interior=False):
        port = Port.__new__(Port)
        caller = Sym('Plate_Input', 'function', 'arm,size=0x610', 0x020aea40)
        space = Sym('Plate_AllSpace', 'function', 'arm,size=0x3c', 0x020af344)
        clamp = Sym('Plate_Clamp', 'function', 'arm,size=0xa4', 0x020af380)
        port.fs = port.syms = [
            Sym('sound', 'function', 'arm,size=0x4', 0x02076fe0),
            Sym('before', 'function', 'arm,size=0x4', 0x020ae72c),
            caller, space, clamp,
            Sym('Plate_Flush', 'function', 'arm,size=0x7c', 0x020af424)]
        port.fstart = [s.addr for s in port.fs]
        port.mapped = {0: 0x02076fe0, 1: 0x020ae6d8, 5: 0x020af440}
        port.rext = {2: (0x020ae9ec, 0x610), 3: (0x020af33c, 64), 4: (0x020af37c, 196)}
        port.rstart = {i: t for i, (t, _) in port.rext.items()}
        port.placed = {i: 'aligned' for i in port.rext}
        port.notes, port.conflicts = Counter(), []
        port.boundaries, port.boundary_roles, port.pairs = {}, {}, {}
        port.dstatus = {}  # This model has functions but no data symbols.
        port.data = port.tdata = (0x020b0000, 0x020b0010)
        port.text = (0x02004800, port.data[0])
        port.region = 'jpn'

        def image(calls):
            base, data = 0x020ae000, bytearray(0x2000)
            for site, target, call_kind in calls:
                opcode = 0xeb000000 if call_kind == 'arm_call' else 0xea000000
                struct.pack_into('<I', data, site - base,
                                 opcode | (((target - site - 8) // 4) & 0xffffff))
            return SimpleNamespace(
                d=data,
                get=lambda a, n: data[a - base:a - base + n],
                u32=lambda a: struct.unpack_from('<I', data, a - base)[0],
                u16=lambda a: struct.unpack_from('<H', data, a - base)[0],
                addr_like=lambda v: 0x02004000 <= v < 0x02200000, end=base + len(data))

        # Actual PAL/JPN Plate_Input offsets: the two BLs move by four bytes,
        # but both retain the canonical PAL Clamp identity and the JPN entry f378.
        ps = [0x020aebd8, 0x020aec44, 0x020aec74, 0x020aeca8]
        ts = [0x020aeb88, 0x020aebf4, 0x020aec24, 0x020aec54]
        kinds = ['arm_call', kind, kind, 'arm_call']
        pal_targets = [port.fs[1].addr, clamp.addr + 4 * interior,
                       clamp.addr + 4 * interior, port.fs[0].addr]
        port.rels = [Rel(site, k, to, 0, 'main') for site, to, k in zip(ps, pal_targets, kinds)]
        port.prel = Relocs(port.rels)
        port.P = image(list(zip(ps, pal_targets, kinds)))
        port.T = image(list(zip(ts, [port.mapped[1], *targets, port.mapped[0]], kinds)))
        port.units = [{} for _ in port.fs]
        port.units[2] = units_of(port.P, caller.addr, caller.size, caller.mode, port.prel)
        return port

    def test_placed_caller_repairs_four_byte_boundary_and_callee_identity(self):
        port = self.fixture()
        pal = [(s.addr, s.size) for s in port.fs]
        mapped = dict(port.mapped)
        self.assertFalse(port.function_evidence())
        port.refine_regional()
        self.assertEqual(port.rext[3], (0x020af33c, 60))
        self.assertEqual(port.rext[4], (0x020af378, 200))
        self.assertEqual(port.rstart[4], 0x020af378)
        self.assertEqual(port.rext[4][0] + port.rext[4][1], 0x020af440)
        self.assertEqual(port.mapped, mapped)
        self.assertEqual([(s.addr, s.size) for s in port.fs], pal)
        symbols = port.build_symbols()
        relocs = port.build_relocs(symbols)
        self.assertEqual(sum(r.to == 0x020af378 for r in relocs), 2)
        self.assertEqual([(s.name, s.kind) for s in symbols if s.addr == 0x020af378],
                         [('Plate_Clamp', 'function')])

    def test_ambiguous_or_nonentry_references_do_not_move_boundaries(self):
        for options in ({'targets': (0x020af378, 0x020af37c)},
                        {'targets': (0x020af33c, 0x020af33c)},
                        {'targets': (0x020af440, 0x020af440)},
                        {'kind': 'arm_branch'}, {'interior': True}):
            with self.subTest(options=options):
                port = self.fixture(**options)
                before = dict(port.rext)
                port.refine_regional()
                self.assertEqual(port.rext, before)

    def test_call_kind_mismatch_and_missing_anchors_are_not_alignment(self):
        for change in ('kind', 'anchors', 'fixed'):
            with self.subTest(change=change):
                port = self.fixture()
                if change == 'kind':
                    word = port.T.u32(0x020aec24) ^ 0x01000000  # BL -> B.
                    struct.pack_into('<I', port.T.d, 0x020aec24 - 0x020ae000, word)
                elif change == 'anchors':
                    port.mapped = {5: port.mapped[5]}
                else:
                    port.mapped[4] = port.rstart.pop(4)
                    del port.rext[4]
                before, mapped = dict(port.rext), dict(port.mapped)
                port.refine_regional()
                self.assertEqual(port.rext, before)
                self.assertEqual(port.mapped, mapped)


class ByteBoundaries(unittest.TestCase):
    def test_named_ownership_end_wins_over_coincident_string(self):
        regional=models()
        # Ordinary string names still coincide with PAL endpoints but shift
        # independently in JPN. Model ownership is the exact exclusive bound.
        for index,model in enumerate(regional):
            address=model['by_name']['end'][0][2]+(24 if index==2 else 0)
            symbol=('a_string','data',address)
            model['symbols'].append(symbol);model['by_name']['a_string'].append(symbol)
        _,bounds,_=generate(regional)
        self.assertEqual(bounds[-1][1],regional[-1]['by_name']['end'][0][2])
        legacy=generator.map_boundary(regional[0],regional,regional[0]['by_name']['end'][0][2],end=True)
        self.assertEqual(legacy[-1]-bounds[-1][1],24)

    def test_runtime_primary_symbol_ignores_boundary_marker(self):
        address=generator.BASE+128
        model={'by_addr':{address:[('data_boundary','data',address),('s_string','data',address)]},
               'boundaries':{'data_boundary':('anchor',52)}}
        self.assertEqual(generator.primary_symbol(model,address),'s_string')

    def test_absolute_aligned_words_in_byte_aligned_owner(self):
        source,bounds,counts=generate(models())
        self.assertEqual(counts,[(1,1)]*3)
        self.assertIn('AREA |.data|, DATA, READWRITE, ALIGN=0',source)
        self.assertNotIn('        REGW 0x',source)
        self.assertEqual(source.count('        REGWB 0x'),24)
        self.assertEqual(source.count('\ninside\n'),3)
        for index,(model,(lo,hi)) in enumerate(zip(models(),bounds)):
            self.assertEqual((lo&3,hi&3),(3,2))
            body,_,_=generator.emit_region(model,lo,hi,models(),bounds,{1,9})
            self.assertTrue(body[body.index('start')+1].startswith('        DCB '))
            self.assertTrue(body[-1].startswith('        DCB '))
            actual=bytearray()
            for line in body:
                if line.startswith('        DCB '):
                    actual.extend(int(value,0) for value in line.split('DCB ')[1].split(', '))
                elif line.startswith('        REGWB '):
                    actual.append(int(line.split('REGWB ')[1].split(', ')[index],0))
            self.assertEqual(bytes(actual),model['rom'][lo-generator.BASE:hi-generator.BASE])


    def test_shorter_region_keeps_partial_pointer_bytes(self):
        regional=models()
        regional[0]['by_name']['end'][0]=('end','data',generator.BASE+14)
        regional[0]['symbols'][1]=regional[0]['by_name']['end'][0]
        _,bounds,counts=generate(regional)
        self.assertEqual(counts,[(1,0),(1,1),(1,1)])
        for index,(model,(lo,hi)) in enumerate(zip(regional,bounds)):
            body,_,_=generator.emit_region(model,lo,hi,regional,bounds,{1,9})
            actual=bytearray()
            for line in body:
                if line.startswith('        DCB '):
                    actual.extend(int(value,0) for value in line.split('DCB ')[1].split(', '))
                elif line.startswith('        REGWB '):
                    actual.append(int(line.split('REGWB ')[1].split(', ')[index],0))
            self.assertEqual(len(actual),hi-lo)
            self.assertEqual(bytes(actual),model['rom'][lo-generator.BASE:hi-generator.BASE])

    def test_regional_start_modulo_must_agree(self):
        regional=models();regional[1]['by_name']['start'][0]=('start','data',generator.BASE+36)
        with self.assertRaisesRegex(ValueError,'modulo|alignment'):
            generate(regional)


if __name__=='__main__':
    unittest.main()
