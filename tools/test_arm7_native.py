#!/usr/bin/env python3
"""ARM7/ARM7i/ARM9i native ownership rejects ambiguous slots and preserves complete gaps."""
import csv,tempfile
from pathlib import Path
from link_arm7 import native_functions,raw_spans

def main():
    from arm7_blob_to_asm import emit_raw, native_source
    from link_arm7 import LAYOUTS, linker_aliases, module_externals
    with tempfile.TemporaryDirectory() as directory:
        root=Path(directory);registry=root/'dsd/arm7/native_functions.tsv';registry.parent.mkdir(parents=True)
        header=['source','name','index','address','size','mode']
        first=['src/arm7/native_leaf.c','First',1,'0x037c0010',8,'arm']
        second=['src/arm7/native_leaf.c','Second',2,'0x037c0022',6,'thumb']
        def write(rows):
            with registry.open('w') as stream:
                writer=csv.writer(stream,delimiter='\t',lineterminator='\n');writer.writerow(header);writer.writerows(rows)
        write([first,second]);rows=native_functions(root,module='arm7')
        assert [(r['offset'],r['mode']) for r in rows]==[(0x5c4,'arm'),(0x5d6,'thumb')]
        spans=raw_spans(rows,'arm7')
        assert spans==[(0x5b4,0x5c4,'.a7_gap_005b4'),(0x5cc,0x5d6,'.a7_gap_005cc'),(0x5dc,0x25850,'.a7_gap_005dc')]
        source=native_source(bytes(0x25860),rows)
        assert 'EXPORT arm7_image' in source and 'AREA |.a7_header|' in source and 'AREA |.a7_tail|' in source
        assert all(section in source for _,_,section in spans)
        fixed=sum(hi-lo for _,lo,hi,_,raw in LAYOUTS['arm7']['segments'] if raw is not None)
        assert fixed+sum(r['size'] for r in rows)+sum(hi-lo for lo,hi,_ in spans)==0x25860
        assert emit_raw(bytes(range(8)),0,4)==[' DCD 0x03020100']
        assert emit_raw(bytes(range(8)),2,7)==[' DCD 0x05040302',' DCB 0x06']
        assert emit_raw(bytes(range(8)),2,7,0)==[' DCW 0x0302, 0x0504',' DCB 0x06']
        external=root/'dsd/arm7/externals.tsv'
        external.write_text('name\tkind\tpal\tusa\tjpn\nRawThumb\tthumb\t0x037c1002\t0x037c1002\t0x037c1002\n')
        assert module_externals('arm7','pal',root)=={'RawThumb':('thumb',0x037c1002)}
        aliases=root/'dsd/arm7/lcf_aliases.txt';aliases.write_text('RawArm = 0x037c1000;\n')
        assert linker_aliases(aliases)=={'RawArm':0x037c1000}
        bad=first.copy();bad[5]='invalid';write([bad])
        try:native_functions(root,module='arm7')
        except ValueError:pass
        else:raise AssertionError('invalid ARM7 mode accepted')
    from gen_arm7i_source import native_source as native_i_source
    with tempfile.TemporaryDirectory() as directory:
        root=Path(directory);registry=root/'dsd/arm7i/native_functions.tsv';registry.parent.mkdir(parents=True)
        header=['source','name','index','address','size','compiler']
        first=['src/arm7i/native_leaf.c','First',1,'0x03040000',24,'dsi/1.2p1']
        second=['src/arm7i/native_leaf.c','Second',2,'0x02f88000',16,'2.0/sp2']
        def write(rows):
            with registry.open('w') as stream:
                writer=csv.writer(stream,delimiter='\t',lineterminator='\n');writer.writerow(header);writer.writerows(rows)
        write([first,second]);rows=native_functions(root,module='arm7i')
        assert sorted(r['offset']for r in rows)==[4,0x3f54]
        spans=raw_spans(rows,'arm7i')
        assert spans==[(28,0x3f54,'.a7i_gap_0001c'),(0x3f64,0x496f0,'.a7i_gap_03f64')]
        text=native_i_source(bytes(0x49710),rows)
        assert sum(len(line.split(', '))for line in text.splitlines()if line.strip().startswith('DCD '))*4==0x49710-40
        assert '.a7i_prefix' in text and '.a7i_ltd' in text
        bad=[]
        for field,value in [(0,'../outside.c'),(0,'src/arm7/native.c'),(1,'bad-name'),(2,0),(3,'0x02e80000'),(3,'0x03040001'),(3,'0x03043f4c'),(4,0),(4,3),(5,'../../compiler')]:
            changed=first.copy();changed[field]=value;bad.append([changed])
        bad.extend([[first,first],[first,['src/arm7i/native_leaf.c','Other',1,'0x03040100',24,'2.0/sp2']],[first,['src/arm7i/native_leaf.c','Other',3,'0x03040004',24,'dsi/1.2p1']]])
        for case in bad:
            write(case)
            try:native_functions(root,module='arm7i')
            except ValueError:pass
            else:raise AssertionError(case)
    import io,struct
    from link_arm7 import ARM9I_BASES
    from gen_arm9i_source import render
    header='source\tname\tindex\taddress\tsize\tcompiler\n'
    line='src/arm9i/native_leaf.c\tExample\t1\t0x021870e0\t24\tdsi/1.2p1\n'
    for region,base in ARM9I_BASES.items():
        rows=native_functions(text=header+line,module='arm9i',region=region)
        assert rows[0]['address']==base+32 and rows[0]['offset']==36
        spans=raw_spans(rows,'arm9i',region)
        assert spans==[(4,36,'.a9i_gap_00004'),(60,0x4784,'.a9i_gap_0003c')]
        source=bytearray(0x4794);struct.pack_into('<4I',source,0x4784,base,0x4780,base,0x34420)
        text=render(region,source,base,rows)
        assert sum(len(l.split(', '))for l in text.splitlines()if l.startswith(' DCD '))*4==0x4794-24
        assert '.a9i_prefix' in text and '.a9i_ltd' in text
    for old,new in [('src/arm9i/native_leaf.c','src/arm7/native.c'),('0x021870e0','0x02400000'),('0x021870e0','0x021870e1'),('0x021870e0','0x0218b838'),('dsi/1.2p1','1.2/sp4')]:
        try:native_functions(text=header+line.replace(old,new),module='arm9i')
        except ValueError:pass
        else:raise AssertionError((old,new))
    assert native_functions(text=header+line.replace('dsi/1.2p1','2.0/sp2'),module='arm9i')[0]['compiler']=='2.0/sp2'
    # Genuine compiler calls to untyped Thumb labels must link as BLX; data pointers retain their bits.
    from arm9_interworking import annotate
    from codegen_matrix import compile_obj,DEFAULT_FLAGS
    from elftools.elf.elffile import ELFFile
    with tempfile.TemporaryDirectory() as directory:
        folder=Path(directory);source=folder/'calls.c';obj=folder/'calls.o'
        source.write_text('extern void ThumbLabel(void); extern void ArmFunction(void); extern volatile int Sink;\nvoid (*const Pointer)(void)=ThumbLabel;\nint Caller(void){ThumbLabel();ArmFunction();return Sink;}\n')
        ok,message=compile_obj('dsi/1.2p1',source,DEFAULT_FLAGS,obj,folder);assert ok,message
        before=obj.read_bytes();after,changes=annotate(before,{'ThumbLabel':0x02001000})
        assert len(changes)==1 and changes[0]['target']=='ThumbLabel'
        assert sum(a!=b for a,b in zip(before,after))==1
        assert annotate(after,{'ThumbLabel':0x02001000})==(after,[])
        assert annotate(before,{})==(before,[])
        # ARM7/ARM7i are ARMv4T: the same direct call must be reported, never rewritten to BLX.
        from link_arm7 import mode_crossing_calls
        assert mode_crossing_calls(before,{'ThumbLabel':0x02001000},{'ArmFunction':0x02000000})==['ThumbLabel']
        assert mode_crossing_calls(before,{},{'ThumbLabel':0x02001000,'ArmFunction':0x02000000})==[]
        # Halfword-aligned Thumb targets carry address bit 1 in the BLX H bit.
        _,changes2=annotate(before,{'ThumbLabel':0x02001002})
        assert len(changes2)==1 and int(changes2[0]['new_word'],16)>>24==0xfb
        malformed=bytearray(before)
        with obj.open('rb')as stream:
            elf=ELFFile(stream);code=next(sec for sec in elf.iter_sections()if sec.name==changes[0]['section'])
            pos=code['sh_offset']+changes[0]['offset'];malformed[pos+3]=0x1b
        try:annotate(bytes(malformed),{'ThumbLabel':0x02001000})
        except ValueError:pass
        else:raise AssertionError('conditional BLX annotation accepted')
    print('ARM7/ARM7i/ARM9i native ownership: PASS (modes, regional offsets, raw gaps, externals, compiler slots and rejected ambiguous cases)')

if __name__=='__main__':main()
