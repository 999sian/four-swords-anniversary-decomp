#!/usr/bin/env python3
"""Retain modeled call modes that mwld loses: ARM bl -> Thumb labels, Thumb bl -> ARM code."""
import argparse,io,json,re,struct
from pathlib import Path
from elftools.elf.elffile import ELFFile


def thumb_symbols(model):
    rows={}
    for line in (model/'symbols.txt').read_text().splitlines():
        match=re.search(r'kind:(?:function|label)\(thumb(?:,|\)).*addr:(0x[0-9a-fA-F]+)',line)
        if match:rows[line.split()[0]]=int(match[1],0)
    addresses=set(rows.values())
    for name,value in re.findall(r'^(\S+) = (0x[0-9a-fA-F]+)(?:\|1)?;',(model/'lcf_aliases.txt').read_text(),re.M):
        if int(value,0)&1 or int(value,0)&~1 in addresses:rows.setdefault(name,int(value,0)&~1)
    return rows


def arm_symbols(model):
    """Names of ARM-mode call targets: dsd ARM functions plus aliases at modeled thumb_call_arm targets."""
    rows={}
    for line in (model/'symbols.txt').read_text().splitlines():
        match=re.search(r'kind:function\(arm(?:,|\)).*addr:(0x[0-9a-fA-F]+)',line)
        if match:rows[line.split()[0]]=int(match[1],0)
    addresses=set(rows.values())|{int(a,0) for a in re.findall(r'kind:thumb_call_arm to:(0x[0-9a-fA-F]+)',(model/'relocs.txt').read_text())}
    for name,value in re.findall(r'^(\S+) = (0x[0-9a-fA-F]+);',(model/'lcf_aliases.txt').read_text(),re.M):
        if int(value,0) in addresses:rows.setdefault(name,int(value,0))
    return rows


def annotate(data,thumbs,arms={}):
    elf=ELFFile(io.BytesIO(data));output=bytearray(data);changes=[]
    if elf.elfclass!=32 or not elf.little_endian or elf['e_machine']!='EM_ARM':raise ValueError('expected little-endian ARM ELF32')
    for section in elf.iter_sections():
        if section['sh_type'] not in ('SHT_REL','SHT_RELA'):continue
        code=elf.get_section(section['sh_info']);symbols=elf.get_section(section['sh_link'])
        if not code['sh_flags']&4:continue
        for index,reloc in enumerate(section.iter_relocations()):
            name=symbols.get_symbol(reloc['r_info_sym']).name
            if reloc['r_info_type']==10 and name in arms:
                # Thumb bl to ARM code: the ROM holds blx (second halfword 0xe800). mwld keeps the
                # opcode bits and fills the offset as for bl, (S + A - P) >> 1; blx counts from
                # Align(P + 4, 4), so a call site at 2 mod 4 needs A + 2. Text sections are
                # 4-aligned, so the site's alignment is its section offset's.
                offset=reloc['r_offset'];position=code['sh_offset']+offset
                if section['sh_type']!='SHT_RELA' or code['sh_addralign']<4:raise ValueError('Thumb blx annotation needs RELA in a 4-aligned section')
                low=struct.unpack_from('<H',data,position+2)[0]
                if low&0xf800!=0xf800:continue
                struct.pack_into('<H',output,position+2,low&~0x1000)
                if offset&2:
                    entry=section['sh_offset']+index*section['sh_entsize']
                    struct.pack_into('<i',output,entry+8,reloc['r_addend']+2)
                changes.append(dict(section=code.name,offset=offset,target=name,target_address=hex(arms[name]),old_word=hex(low),new_word=hex(low&~0x1000)))
                continue
            if reloc['r_info_type'] not in (1,28) or name not in thumbs:continue
            offset=reloc['r_offset']
            if offset&3 or offset+4>code['sh_size']:raise ValueError('invalid ARM call relocation extent')
            position=code['sh_offset']+offset;word=struct.unpack_from('<I',data,position)[0]
            # Existing BLX words already carry their mode; B and ABS32 cells stay untouched.
            if word&0xfe000000==0xfa000000:continue
            if word&0x0f000000!=0x0b000000:continue
            if word>>28!=14:raise ValueError('conditional ARM call cannot directly encode Thumb BLX')
            # Halfword-aligned Thumb target: BLX carries bit 1 of the target in H (bit 24); the
            # linker only rewrites imm24 = (S - P) >> 2, which drops that bit.
            updated=(word&0x00ffffff)|(0xfb000000 if thumbs[name]&2 else 0xfa000000)
            struct.pack_into('<I',output,position,updated)
            changes.append(dict(section=code.name,offset=offset,target=name,target_address=hex(thumbs[name]),old_word=hex(word),new_word=hex(updated)))
    return bytes(output),changes


def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--model',type=Path,required=True);parser.add_argument('--objects',type=Path,nargs='+',required=True);parser.add_argument('--report',type=Path);args=parser.parse_args();thumbs=thumb_symbols(args.model);arms=arm_symbols(args.model);rows=[]
    for path in args.objects:
        before=path.read_bytes();after,changes=annotate(before,thumbs,arms)
        if after!=before:path.write_bytes(after)
        if changes:rows.append(dict(object=str(path),changes=changes))
    if args.report:
        args.report.write_text(json.dumps(rows,indent=2)+'\n')
        print('ARM9 modeled Thumb call annotations:',sum(len(r['changes'])for r in rows))


if __name__=='__main__':main()
