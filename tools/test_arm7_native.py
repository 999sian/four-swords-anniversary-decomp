#!/usr/bin/env python3
"""Native ownership preserves slots and rejects code without independent source."""
import csv,tempfile
from pathlib import Path
from link_arm7 import native_functions,native_source_profiles,raw_spans

def reject_unowned(call):
    try:
        call()
    except ValueError:
        pass
    else:
        raise AssertionError('accepted executable gaps without static instruction source')

def header_dependency_checks():
    from link_arm7 import native_source_inputs
    with tempfile.TemporaryDirectory() as directory:
        root=Path(directory)/'project'
        texts={
            'src/arm7i/leaf.c': '#include "../arm7/shared.h"\n',
            'src/arm7i/local.h': '#include "nested/local.h"\n',
            'src/arm7i/nested/local.h': '',
            'src/arm7/shared.h': '#include "nested/child.h"\n',
            'src/arm7/nested/child.h': '#include "../shared.h"\n#include "owner.h"\n',
            'src/arm7/nested/owner.h': '',
            'src/arm7i/owner.h': '',
            'src/unrelated.h': '',
        }
        for name,text in texts.items():
            path=root/name;path.parent.mkdir(parents=True,exist_ok=True);path.write_text(text)
        expected={root/name for name in texts if name!='src/unrelated.h'}
        assert native_source_inputs(['src/arm7i/leaf.c'],root,module='arm7i')==expected
        # Literal includes in comments, strings, angle brackets or macros are not project edges.
        leaf=root/'src/arm7i/leaf.c'
        leaf.write_text('/*\n#include "../../unrelated.h"\n*/\n'
                        '// #include "../../unrelated.h"\n'
                        'const char *s="// not a comment";\n'
                        '#include <../../unrelated.h>\n#define HEADER "../../unrelated.h"\n#include HEADER\n'
                        '# /* comment */ include \\\n "../arm7/shared.h"\n')
        assert native_source_inputs([leaf],root,module='arm7i')==expected
        # Only ARM9i has an explicit -i root; nested headers first search their own directory.
        for name,text in {
            'src/arm9i/leaf.c':'#include "../arm7/nested/child.h"\n',
            'src/arm9i/include/from_root.h':'',
            'src/arm9i/include/owner.h':'',
        }.items():
            path=root/name;path.parent.mkdir(parents=True,exist_ok=True);path.write_text(text)
        (root/'src/arm7/nested/child.h').write_text('#include "owner.h"\n#include "include/from_root.h"\n')
        expected9={root/name for name in ('src/arm9i/leaf.c','src/arm7/nested/child.h',
                                        'src/arm7/nested/owner.h','src/arm9i/include/from_root.h')}
        assert native_source_inputs(['src/arm9i/leaf.c'],root,module='arm9i')==expected9
        assert root/'src/arm9i/include/from_root.h' not in native_source_inputs([leaf],root,module='arm7i')
        outside=root.parent/'outside.h';outside.write_text('')
        for include in ('../../../outside.h','escape.h'):
            if include=='escape.h':(leaf.parent/include).symlink_to(outside)
            leaf.write_text(f'#include "{include}"\n')
            try:native_source_inputs([leaf],root,module='arm7i')
            except ValueError:pass
            else:raise AssertionError('accepted a header outside project ownership')
        try:native_source_inputs([outside],root,module='arm7i')
        except ValueError:pass
        else:raise AssertionError('accepted a source outside project ownership')


def main():
    header_dependency_checks()
    from arm7_blob_to_asm import emit_raw, emit_static, native_source, static_parts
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
        assert spans==[(0,0x5b4,'.a7_gap_00000'),(0x5b4,0x5c4,'.a7_gap_005b4'),(0x5cc,0x5d6,'.a7_gap_005cc'),(0x5dc,0x25850,'.a7_gap_005dc')]
        startup=['src/arm7/native_leaf.c','Startup',3,'0x02380370',32,'arm']
        write([first,second,startup])
        assert raw_spans(native_functions(root),'arm7')==[(0,0x370,'.a7_gap_00000'),(0x390,0x5b4,'.a7_gap_00390'),*spans[1:]]
        for address in ('0x02380000','0x023805b0'):
            startup[3]=address
            write([startup])
            reject_unowned(lambda: native_functions(root))
        reject_unowned(lambda: native_source(bytes(0x25860),rows))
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
        static=root/'instructions.inc'
        static.write_text('; @code 0x0 0x4\n CODE32\n mov r0, r0\n; @data 0x4 0x8 test literal\n')
        parts=static_parts(static)
        try:emit_static(bytes(8),2,8,0,parts)
        except ValueError:pass
        else:raise AssertionError('accepted a native extent splitting an instruction')
        static.write_text('; @code 0x0 0x4\n CODE32\n DCD 0xe1a00000\n')
        try:static_parts(static)
        except ValueError:pass
        else:raise AssertionError('accepted encoded opcodes as instruction source')
        bad=first.copy();bad[5]='invalid';write([bad])
        try:native_functions(root,module='arm7')
        except ValueError:pass
        else:raise AssertionError('invalid ARM7 mode accepted')
    with tempfile.TemporaryDirectory() as directory:
        folder=Path(directory);root=folder/'project'
        source=root/'src/arm7/leaf.c';source.parent.mkdir(parents=True);source.write_text('')
        profiles=root/'dsd/arm7/native_profiles.tsv';profiles.parent.mkdir(parents=True)
        valid=('src/arm7/leaf.c','dsi12-armv5-performance')
        def reject_profiles(rows):
            profiles.write_text('source\tprofile\n'+''.join(f'{path}\t{profile}\n' for path,profile in rows))
            try:native_source_profiles(root)
            except ValueError:pass
            else:raise AssertionError('accepted invalid compiler-profile ownership')
        reject_profiles([('src/arm7/leaf.c','unknown-context')])
        reject_profiles([('src/arm7/../outside.c',valid[1])])
        reject_profiles([valid,valid])
        outside=folder/'outside.c';outside.write_text('')
        source.unlink();source.symlink_to(outside)
        reject_profiles([valid])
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
        reject_unowned(lambda: native_i_source(bytes(0x49710),rows))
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
        reject_unowned(lambda: render(region,source,base,rows))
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
