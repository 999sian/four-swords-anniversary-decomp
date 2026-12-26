#!/usr/bin/env python3
"""Link native ARM7, ARM7i or ARM9i functions among source-owned raw gaps."""
import argparse,csv,hashlib,io,json,re,subprocess
from pathlib import Path

ROOT=Path(__file__).resolve().parent.parent
AUTO_BASE,AUTO_OFFSET,AUTO_END=0x037c0000,0x5b4,0x25850
FLAGS='-c -O4,s -proc arm7tdmi -interworking -enum int -char signed -Cpp_exceptions off -lang c99 -inline on,noauto -gccinc -fp soft -sym on'
# Profiles are selected by source metadata, with the current native flags as default.
NATIVE_PROFILES={
    'arm7-12-sp4': dict(compiler='1.2/sp4',flags=FLAGS),
    'dsi12-armv5-performance': dict(compiler='dsi/1.2p1',flags=FLAGS.replace('-O4,s','-O4,p').replace('-proc arm7tdmi','-proc arm946e')),
}

def native_source_profiles(root=ROOT,module='arm7'):
    path=root/f'dsd/{module}/native_profiles.tsv'
    if not path.exists():return {}
    with path.open() as stream:
        reader=csv.DictReader(stream,delimiter='\t')
        if reader.fieldnames!=['source','profile']:raise ValueError('invalid native profile columns')
        profiles={}
        for row in reader:
            if set(row)!=set(reader.fieldnames) or any(v is None for v in row.values()):raise ValueError('invalid native profile row')
            source=Path(row['source'])
            if source.is_absolute() or source.parts[:2]!=('src',module) or '..' in source.parts or source.suffix!='.c' or any(c.isspace() for c in row['source']):raise ValueError('invalid native profile source')
            if row['source'] in profiles or row['profile'] not in NATIVE_PROFILES:raise ValueError('invalid or duplicate native source profile')
            if not (root/source).is_file() or not (root/source).resolve().is_relative_to(root.resolve()):raise ValueError('native profile source is absent or outside root')
            profiles[row['source']]=NATIVE_PROFILES[row['profile']]
    return profiles

def native_source_inputs(sources,root=ROOT,module='arm7'):
    """Pin native sources, existing module headers and their quoted project includes."""
    root=Path(root).resolve();pending=[root/Path(p) for p in sources]
    pending+=list((root/f'src/{module}').glob('*.h'))
    # Match link()'s explicit -i root; other native contexts use includer-relative lookup.
    include_dirs=[root/'src/arm9i'] if module=='arm9i' else []
    inputs=set()
    lex=re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'')
    while pending:
        path=pending.pop().resolve()
        if not path.is_relative_to(root):raise ValueError(f'native source input outside project: {path}')
        if path in inputs:continue
        inputs.add(path)
        text=path.read_text().replace('\\\n','')
        text=lex.sub(lambda m:re.sub(r'[^\n]',' ',m[0]) if m[0].startswith(('//','/*')) else m[0],text)
        for name in re.findall(r'^[ \t]*#[ \t]*include[ \t]*"([^"\n]+)"',text,re.M):
            for folder in [path.parent,*include_dirs]:
                header=folder/name
                if header.is_file():
                    pending.append(header);break
    return inputs

ARM9I_FLAGS='-c -O4,p -proc arm946e -interworking -enum int -char signed -str noreuse -Cpp_exceptions off -RTTI on'
ARM9I_BASES={'pal':0x021870c0,'usa':0x021870a0,'jpn':0x02187180}
# (section/memory name, file start, file end, runtime origin, fixed raw section)
# None marks a native-capable segment. File ordering is independent of VMA.
LAYOUTS={
    'arm7':dict(segments=(('head',0,AUTO_OFFSET,0x02380000,None),('auto',AUTO_OFFSET,AUTO_END,AUTO_BASE,None),('tail',AUTO_END,0x25860,0x023a5850,'.a7_tail')),prefix='a7',selector='ARM7_FUNCTION',generator='arm7_blob_to_asm.py',main='arm7_image',entry=0x02380000),
    'arm7i':dict(segments=(('prefix',0,4,0x02e80000,'.a7i_prefix'),('autoload0',4,0x3f54,0x03040000,None),('autoload1',0x3f54,0x496f0,0x02f88000,None),('ltd',0x496f0,0x49710,0x02ec96f0,'.a7i_ltd')),prefix='a7i',selector='ARM7I_FUNCTION',generator='gen_arm7i_source.py',main=None,entry=None),
    'arm9i':dict(segments=(('prefix',0,4,0x02400000,'.a9i_prefix'),('autoload0',4,0x4784,0x021870c0,None),('ltd',0x4784,0x4794,0x02404784,'.a9i_ltd')),prefix='a9i',selector='FUNCTION',generator='gen_arm9i_source.py',main=None,entry=None,flags=ARM9I_FLAGS),
}

def layout(module='arm7',region='pal'):
    if region not in ('pal','usa','jpn'):raise ValueError(f'unsupported region: {region}')
    if module not in LAYOUTS:raise ValueError(f'unsupported native module: {module}')
    if module=='arm9i':
        config=dict(LAYOUTS[module]);config['segments']=tuple((name,lo,hi,ARM9I_BASES[region] if raw is None else base,raw) for name,lo,hi,base,raw in config['segments']);return config
    return LAYOUTS[module]

def native_functions(root=ROOT, text=None, module='arm7',region='pal'):
    config=layout(module);layout(module,region);path=root/f'dsd/{module}/native_functions.tsv'
    if text is None and not path.exists():return []
    columns=['source','name','index','address','size']+(['mode'] if module=='arm7' else [])+(['compiler'] if module in ('arm7i','arm9i') else [])
    with io.StringIO(text) if text is not None else path.open() as stream:
        reader=csv.DictReader(stream,delimiter='\t')
        if reader.fieldnames!=columns:raise ValueError(f'invalid {module} native registry columns')
        rows=list(reader)
    seen_names=set();seen_selectors=set()
    for row in rows:
        if set(row)!=set(columns) or any(v is None for v in row.values()):raise ValueError(f'invalid {module} native registry row')
        source=Path(row['source'])
        if source.is_absolute() or source.parts[:2]!=('src',module) or '..'in source.parts or source.suffix!='.c' or any(c.isspace() for c in row['source']):raise ValueError(f'invalid {module} source path')
        if not re.fullmatch(r'[A-Za-z_]\w*',row['name']):raise ValueError(f'invalid {module} symbol')
        if module=='arm7i' and row['compiler'] not in ('dsi/1.2p1','2.0/sp2'):raise ValueError('unsupported arm7i compiler')
        if module=='arm9i' and row['compiler'] not in ('dsi/1.2p1','2.0/sp2'):raise ValueError('unsupported arm9i compiler')
        row.update(index=int(row['index'],0),address=int(row['address'],0),size=int(row['size'],0))
        if row['index']<=0 or row['size']<=0:raise ValueError(f'invalid {module} native selector/extent')
        if module=='arm7':
            if row['mode'] not in ('arm','thumb'):raise ValueError(f'invalid ARM7 native mode: {row}')
            alignment=4 if row['mode']=='arm' else 2
            if row['address']%alignment or row['size']%alignment:raise ValueError(f'misaligned ARM7 native extent: {row}')
        elif (row['address']|row['size'])&3:raise ValueError(f'invalid {module} native selector/extent')
        matches=[(lo,base) for name,lo,hi,base,raw in config['segments'] if raw is None and base<=row['address']<row['address']+row['size']<=base+hi-lo]
        if len(matches)!=1:raise ValueError(f'native {module} extent outside a native segment')
        if row['address']==config['entry']:raise ValueError('the ARM7 entry label belongs to the startup assembly')
        lo,base=matches[0];row['offset']=lo+row['address']-base
        selector=(row['source'],row['index'])
        if row['name']in seen_names or selector in seen_selectors:raise ValueError(f'duplicate {module} symbol/selector')
        seen_names.add(row['name']);seen_selectors.add(selector)
    rows.sort(key=lambda x:x['address'])
    if any(a['address']+a['size']>b['address'] for a,b in zip(rows,rows[1:])):raise ValueError(f'overlapping {module} native extents')
    if module=='arm9i':
        for row in rows:row['address']+=ARM9I_BASES[region]-ARM9I_BASES['pal']
    return rows

def raw_spans(rows,module='arm7',region='pal'):
    config=layout(module,region);spans=[]
    for name,lo,hi,base,raw in config['segments']:
        if raw is not None:continue
        position=lo
        for row in sorted((r for r in rows if lo<=r['offset']<hi),key=lambda r:r['offset']):
            if position<row['offset']:spans.append((position,row['offset'],f'.{config["prefix"]}_gap_{position:05x}'))
            position=row['offset']+row['size']
        if position<hi:spans.append((position,hi,f'.{config["prefix"]}_gap_{position:05x}'))
    return spans

def module_externals(module,region,root=ROOT):
    """External module symbols: name -> (arm|thumb|data, regional address)."""
    if module not in ('arm7','arm7i','arm9i'):raise ValueError(f'unsupported external module: {module}')
    path=root/f'dsd/{module}/externals.tsv'
    if not path.exists():return {}
    with path.open() as stream:
        reader=csv.DictReader(stream,delimiter='\t')
        if reader.fieldnames!=['name','kind','pal','usa','jpn']:raise ValueError(f'invalid {module} externals columns')
        externals={}
        for row in reader:
            if not re.fullmatch(r'[A-Za-z_]\w*',row['name'] or '') or row['kind'] not in ('arm','thumb','data') or row['name'] in externals:raise ValueError(f'invalid {module} external: {row}')
            address=int(row[region],0)
            if row['kind']!='data' and address&(3 if row['kind']=='arm' else 1):raise ValueError(f'misaligned {module} external code: {row}')
            externals[row['name']]=(row['kind'],address)
    return externals

def linker_aliases(path):
    aliases={}
    if not path.exists():return aliases
    with path.open() as stream:
        for line in stream:
            line=line.strip()
            if not line or line.startswith('#'):continue
            match=re.fullmatch(r'([A-Za-z_]\w*) = 0x([0-9a-fA-F]{1,8});',line)
            if not match or match[1] in aliases:raise ValueError(f'invalid linker alias: {line}')
            aliases[match[1]]=int(match[2],16)
    return aliases

def arm_aliases(externals,aliases):
    """Treat untyped absolute aliases as ARM targets; externals carry explicit mode."""
    return {name:('arm',address) for name,address in aliases.items() if name not in externals}

def mode_crossing_calls(data,thumbs,arms):
    """Direct ARM bl to Thumb or Thumb bl to ARM targets: these need BLX, which ARMv4T lacks."""
    from elftools.elf.elffile import ELFFile
    elf=ELFFile(io.BytesIO(data));calls=[]
    for section in elf.iter_sections():
        if section['sh_type'] not in ('SHT_REL','SHT_RELA'):continue
        symbols=elf.get_section(section['sh_link'])
        for reloc in section.iter_relocations():
            name=symbols.get_symbol(reloc['r_info_sym']).name
            if (reloc['r_info_type'] in (1,28,29) and name in thumbs) or (reloc['r_info_type']==10 and name in arms):calls.append(name)
    return calls

def thumb_pointer_addends(data,thumb_names):
    """mwld drops bit 0 of ABS32 pointers to defined Thumb functions; carry it in the RELA addend."""
    import io,struct
    from elftools.elf.elffile import ELFFile
    elf=ELFFile(io.BytesIO(data));output=bytearray(data)
    for section in elf.iter_sections():
        if section['sh_type']!='SHT_RELA':continue
        symbols=elf.get_section(section['sh_link'])
        for index,reloc in enumerate(section.iter_relocations()):
            if reloc['r_info_type']==2 and symbols.get_symbol(reloc['r_info_sym']).name in thumb_names and not reloc['r_addend']&1:
                struct.pack_into('<i',output,section['sh_offset']+index*section['sh_entsize']+8,reloc['r_addend']+1)
    return bytes(output)

def reference_path(region,module='arm7'):
    if region not in ('pal','usa','jpn'):raise ValueError(f'unsupported region: {region}')
    if module=='arm7':return ROOT/('extract' if region=='pal'else 'extract_'+region)/'arm7/arm7.bin'
    layout(module,region)
    return ROOT/'extract_twl'/('' if region=='pal'else region)/f'{module}.bin'

def link(raw,output,region,module='arm7'):
    from codegen_matrix import CCBIN,compile_obj,ensure_ccbin
    from elftools.elf.elffile import ELFFile
    config=layout(module,region);reference=reference_path(region,module);rows=native_functions(module=module,region=region)
    profiles=native_source_profiles(ROOT,module)
    if set(profiles)-{r['source'] for r in rows}:raise ValueError('native profile source is absent from registry')
    externals=module_externals(module,region) if module in ('arm7','arm7i','arm9i') else {}
    aliases_path=ROOT/f'dsd/{module}/lcf_aliases.txt';aliases=linker_aliases(aliases_path)
    native_names={r['name'] for r in rows}
    if set(externals)&native_names or set(aliases)&native_names or set(externals)&set(aliases):raise ValueError(f'{module} external aliases shadow another symbol')
    if not rows:raise ValueError(f'{module} native link requires nonempty registry')
    work=output.resolve().parent;work.mkdir(parents=True,exist_ok=True);ensure_ccbin()
    assembly=f'{module}_{region}.s' if module=='arm9i' else f'{module}.s'
    sources=native_source_inputs((x['source'] for x in rows),ROOT,module)|{ROOT/f'dsd/{module}/native_functions.tsv',ROOT/f'src/{module}/{assembly}',Path(__file__).resolve(),ROOT/'tools'/config['generator'],raw,reference}
    sources|={ROOT/f'src/{module}/static_gaps.inc',ROOT/'tools/arm7_blob_to_asm.py',ROOT/'tools/codegen_matrix.py',ROOT/'tools/build_paths.py'}
    for path in (aliases_path,ROOT/f'dsd/{module}/externals.tsv',ROOT/f'dsd/{module}/native_profiles.tsv'):
        if path.exists():sources.add(path)
    # Pin every executable and helper used by the selected compiler contexts.
    compilers={profiles.get(r['source'],{}).get('compiler',r.get('compiler','dsi/1.2p1')) for r in rows}
    sources|={ROOT/'tools/bin/wibo',ROOT/'tools/bin/mwccarm/dsi/1.2p1/mwldarm.exe'}
    sources|={ROOT/f'tools/bin/mwccarm/{version}/mwccarm.exe' for version in compilers}
    if module=='arm9i':sources.add(ROOT/'tools/arm9_interworking.py')
    load_metadata=None
    if module=='arm9i':
        import struct
        header=reference.parent/'twl_header.bin';autoload=reference.parent/f'arm9i_autoload0_{ARM9I_BASES[region]:08X}.bin';sources|={header,autoload}
        original=reference.read_bytes();hdr=header.read_bytes();base=ARM9I_BASES[region]
        if len(original)!=0x4794 or len(hdr)<0x1d0:raise ValueError('unexpected ARM9i image/header size')
        if struct.unpack_from('<I',original,0)!=(0,) or struct.unpack_from('<4I',original,0x4784)!=(base,0x4780,base,0x34420):raise ValueError('unexpected ARM9i prefix/descriptor')
        if struct.unpack_from('<3I',hdr,0x1c4)!=(0,0x02400000,0x4794):raise ValueError('unexpected ARM9i reserved/load/size header metadata')
        if original[4:0x4784]!=autoload.read_bytes():raise ValueError('ARM9i original autoload slice differs from complete image')
        load_metadata=dict(header_reserved_offset=0x1c4,header_reserved_value=0,header_load_offset=0x1c8,load_address=0x02400000,header_size_offset=0x1cc,load_size=0x4794,prefix=0,descriptor=list(struct.unpack_from('<4I',original,0x4784)),descriptor_fields=['runtime_base','payload_size','sinit','bss_size'],no_cpu_execution_entry_contract=True)
    pins={str(p.relative_to(ROOT)):hashlib.sha256(p.read_bytes()).hexdigest() for p in sorted(sources)}
    objects=[];thumb_natives=set();alignment_changes=[]
    for row in rows:
        profile=profiles.get(row['source'],{})
        compile_flags=profile.get('flags',config.get('flags',FLAGS))+f" -D{config['selector']}={row['index']}"
        if module=='arm9i':compile_flags+=f' -i {ROOT / "src/arm9i"}'
        # Wibo resolves existing filenames case-insensitively; symbol renames must not collide with old objects.
        obj=work/f'{row["address"]:08x}.o';ok,message=compile_obj(profile.get('compiler',row.get('compiler','dsi/1.2p1')),ROOT/row['source'],compile_flags,obj,ROOT)
        if not ok:raise ValueError(f'{module} compile {row["name"]} ({row["source"]} selector {row["index"]}): {message}')
        with obj.open('rb') as stream:
            elf=ELFFile(stream);symbols=elf.get_section_by_name('.symtab')
            defined=[s for s in symbols.iter_symbols() if s['st_info']['bind']=='STB_GLOBAL' and isinstance(s['st_shndx'],int) and s['st_shndx'] and elf.get_section(s['st_shndx'])['sh_flags']&2]
            if len(defined)!=1 or defined[0].name!=row['name'] or defined[0]['st_info']['type']!='STT_FUNC' or defined[0]['st_size']!=row['size']:raise ValueError(f'{module} native symbol/extent mismatch')
            if any(s['sh_flags']&2 and not s['sh_flags']&4 and s['sh_size'] for s in elf.iter_sections()):raise ValueError(f'unexpected native {module} data storage')
            is_thumb=any(s.name=='$t' and s['st_shndx']==defined[0]['st_shndx'] and s['st_value']==defined[0]['st_value'] for s in symbols.iter_symbols())
            if module=='arm7' and is_thumb!=(row['mode']=='thumb'):raise ValueError(f'ARM7 native mode differs from registry: {row["name"]}')
            if is_thumb:thumb_natives.add(row['name'])
            if module in ('arm7','arm7i','arm9i'):
                unresolved={s.name for s in symbols.iter_symbols() if s.name and s['st_info']['bind']=='STB_GLOBAL' and s['st_shndx']=='SHN_UNDEF'}-set(externals)-set(aliases)-native_names
                if unresolved:raise ValueError(f'unresolved {module} native symbols: {sorted(unresolved)}')
            if is_thumb and row['address']%4:
                # MWCC overstates the alignment of halfword Thumb entries.
                # Change ELF metadata only; linked bytes and extents are still verified below.
                index=defined[0]['st_shndx'];alignment=elf.get_section(index)['sh_addralign']
                if alignment>4:raise ValueError('unexpected Thumb input alignment')
                if alignment==4:
                    import struct
                    data=bytearray(obj.read_bytes())
                    struct.pack_into('<I',data,elf['e_shoff']+index*elf['e_shentsize']+32,2)
                    obj.write_bytes(data)
                    alignment_changes.append(dict(name=row['name'],before=4,after=2))
        objects.append(obj)
    if module in ('arm7','arm7i','arm9i'):
        alias_modes=arm_aliases(externals,aliases) if module in ('arm7','arm7i') else {}
        modes={name:(kind,address) for name,(kind,address) in externals.items()}|alias_modes
        modes.update({r['name']:(r.get('mode','thumb' if r['name'] in thumb_natives else 'arm'),r['address']) for r in rows})
        thumbs={name:address for name,(kind,address) in modes.items() if kind=='thumb'}
        arms={name:address for name,(kind,address) in modes.items() if kind=='arm'}
        for obj in objects:
            data=obj.read_bytes()
            if module=='arm9i':
                # mwld keeps BL across ARM/Thumb for externals and natives; the ARM9 encodes them as BLX.
                from arm9_interworking import annotate
                data=annotate(data,thumbs,arms)[0]
            elif crossing:=mode_crossing_calls(data,thumbs,arms):
                raise ValueError(f'{module} is ARMv4T (no BLX): {obj.name} calls across ARM/Thumb directly: {sorted(set(crossing))}; call through a pointer/veneer')
            obj.write_bytes(thumb_pointer_addends(data,set(thumbs)))
    spans=raw_spans(rows,module,region);sections=[fixed for name,lo,hi,base,fixed in config['segments'] if fixed is not None]+[x[2] for x in spans]
    filenames=['header.bin','autoload.bin','tail.bin'] if module=='arm7' else [s[0]+'.bin' for s in config['segments']]
    lcf=['MEMORY {']+[f' {name.upper()} : ORIGIN = 0x{base:08x} > {filename}' for (name,lo,hi,base,fixed),filename in zip(config['segments'],filenames)]+['}','KEEP_SECTION { '+', '.join(sections)+' }','SECTIONS {']
    lcf += [f' {name} = 0x{address:08x};' for name,address in sorted(aliases.items())]
    lcf += [f' {name} = 0x{address:08x};' for name,(kind,address) in sorted(externals.items())]
    # Thumb aliases stay even (mwld rounds odd Thumb BL targets up); pointers get bit 0 via addends.
    entries=[(a,f'raw.o({name})')for a,b,name in spans]+[(row['offset'],obj.name+'(.text)')for row,obj in zip(rows,objects)]
    for name,lo,hi,base,fixed in config['segments']:
        lcf.append(f' .{name} : {{ ALIGNALL(1);')
        lcf+=['  raw.o('+fixed+')'] if fixed is not None else ['  '+text for position,text in sorted(entries) if lo<=position<hi]
        lcf.append(f' }} > {name.upper()}')
    lcf.append('}')
    (work/f'{module}.lcf').write_text('\n'.join(lcf)+'\n')
    local_raw=work/'raw.o';local_raw.write_bytes(raw.read_bytes())
    entry_args=['-main',config['main']]
    if config['main'] is None:
        # wibo drops an empty argv string; the linker's response parser preserves it.
        (work/'no-entry.args').write_text('-main ""\n')
        entry_args=['@no-entry.args']
    command=[str(CCBIN/'wibo'),str(CCBIN/'mwccarm/dsi/1.2p1/mwldarm.exe')]+entry_args+['-nodead','-o',f'{module}.elf',f'{module}.lcf','raw.o']+[p.name for p in objects]
    result=subprocess.run(command,cwd=work,capture_output=True,text=True);(work/'link.log').write_text(result.stdout+result.stderr)
    if result.returncode:raise ValueError(result.stdout+result.stderr)
    segment_proof=[]
    with (work/f'{module}.elf').open('rb') as stream:
        elf=ELFFile(stream);symbols=elf.get_section_by_name('.symtab');entry=elf['e_entry']
        if config['entry'] is not None and entry!=config['entry']:raise ValueError(f'linked {module} entry differs from original load entry')
        if config['entry'] is None and entry!=0:raise ValueError(f'linked {module.upper()} ELF must have no entry')
        loads=[segment for segment in elf.iter_segments() if segment['p_type']=='PT_LOAD']
        if len(loads)!=len(config['segments']):raise ValueError(f'{module} linked segment count mismatch')
        for (name,lo,hi,base,fixed),segment in zip(config['segments'],loads):
            # MEMORY > filename emits bytes to that binary. ELF retains VMA and
            # memory length in PT_LOAD; its matching placeholder has no payload.
            section=elf.get_section_by_name(name.upper())
            if section is None or section['sh_addr']!=base or section['sh_size']!=0:raise ValueError(f'{module} linked memory placeholder mismatch: {name}')
            if segment['p_vaddr']!=base or segment['p_paddr']!=base or segment['p_memsz']!=hi-lo or segment['p_filesz']!=0:raise ValueError(f'{module} linked segment address/size mismatch: {name}')
            segment_proof.append(dict(memory=name.upper(),file_start=lo,file_end=hi,runtime_address=base,size=hi-lo,elf_file_size=segment['p_filesz']))
        if any(s['sh_flags']&2 and s['sh_size'] for s in elf.iter_sections()):raise ValueError(f'unexpected linked {module} allocated section outside split binaries')
        for row in rows:
            matched=symbols.get_symbol_by_name(row['name'])
            if not matched or len(matched)!=1 or matched[0]['st_value']!=row['address'] or matched[0]['st_size']!=row['size']:raise ValueError(f'linked {module} function address/size differs from registry')
    pieces=[(work/name).read_bytes()for name in filenames]
    if list(map(len,pieces))!=[hi-lo for name,lo,hi,base,fixed in config['segments']]:raise ValueError(f'{module} linked segment size mismatch')
    image=b''.join(pieces)
    if image!=reference.read_bytes():raise ValueError(f'complete linked {module} image differs from ROM')
    if module=='arm9i' and pieces[1]!=autoload.read_bytes():raise ValueError('linked ARM9i autoload slice differs from original')
    if any(hashlib.sha256((ROOT/p).read_bytes()).hexdigest()!=h for p,h in pins.items()):raise ValueError(f'{module} source inputs changed while linking')
    output.write_bytes(image)
    proof=dict(region=region,native_functions=len(rows),native_bytes=sum(x['size']for x in rows),whole_image_bytes=len(image),whole_image_exact=True,source_sha256=pins,image_sha256=hashlib.sha256(image).hexdigest(),module=module,segments=segment_proof,elf_entry=entry,entry_policy='original ARM7 load entry' if config['entry'] is not None else f'linker metadata; no {module.upper()} ROM entry contract',native_symbols=[dict(name=r['name'],address=r['address'],size=r['size'],mode=r.get('mode','thumb' if r['name'] in thumb_natives else 'arm'),compiler=profiles.get(r['source'],{}).get('compiler',r.get('compiler','dsi/1.2p1')),flags=profiles.get(r['source'],{}).get('flags',config.get('flags',FLAGS))) for r in rows])
    proof['thumb_alignment_changes']=alignment_changes
    if module=='arm9i':proof.update(load_metadata=load_metadata,autoload_slice_exact=True,autoload_slice_sha256=hashlib.sha256(pieces[1]).hexdigest())
    (work/'native-proof.json').write_text(json.dumps(proof,indent=2)+'\n')
    print(f'{module.upper()} native linked bin byte-identical ({region}): {len(rows)} functions / {sum(x["size"]for x in rows)} native bytes')

def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--inputs',action='store_true');parser.add_argument('--raw-object',type=Path);parser.add_argument('--output',type=Path);parser.add_argument('--region',choices=['pal','usa','jpn'],default='pal');parser.add_argument('--module',choices=tuple(LAYOUTS),default='arm7');args=parser.parse_args()
    if args.inputs:
        files={str(p.relative_to(ROOT)) for p in native_source_inputs((x['source'] for x in native_functions(module=args.module,region=args.region)),ROOT,args.module)}|{f'dsd/{args.module}/native_functions.tsv',f'src/{args.module}/static_gaps.inc','tools/arm7_blob_to_asm.py','tools/codegen_matrix.py','tools/build_paths.py'}
        for extra in (f'dsd/{args.module}/lcf_aliases.txt',f'dsd/{args.module}/externals.tsv'):
            if (ROOT/extra).exists():files.add(extra)
        profiles=native_source_profiles(ROOT,args.module)
        if set(profiles)-{r['source'] for r in native_functions(module=args.module,region=args.region)}:raise ValueError('native profile source is absent from registry')
        if (ROOT/f'dsd/{args.module}/native_profiles.tsv').exists():files.add(f'dsd/{args.module}/native_profiles.tsv')
        print(' '.join(sorted(files)));return
    if not args.raw_object or not args.output:parser.error('--raw-object and --output are required')
    link(args.raw_object.resolve(),args.output.resolve(),args.region,args.module)

if __name__=='__main__':main()
