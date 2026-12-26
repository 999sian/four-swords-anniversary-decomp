#!/usr/bin/env python3
"""Regression for mixed and registered standalone semantic BSS ownership."""
from pathlib import Path
from types import SimpleNamespace
import collections,copy,hashlib,sys,tempfile
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
import gen_bss_unit as new_gen
import region_port as portmod
from codegen_matrix import compile_obj
from elftools.elf.elffile import ELFFile
from verify_matches import VERSION,flags_for
checks=[]
def check(label,condition):
 assert condition,label;checks.append(label)
def rejects(label,fn,error=(ValueError,SystemExit)):
 try:fn()
 except error:checks.append(label)
 else:raise AssertionError(label+' was accepted')
def bss_extent(source,region,symbol):
 (ROOT/'build').mkdir(exist_ok=True)
 with tempfile.TemporaryDirectory(prefix='bss-extent-',dir=ROOT/'build') as directory:
  directory=Path(directory);src=directory/'extent.c';obj=directory/'extent.o'
  src.write_text(source);ok,message=compile_obj(VERSION,src,flags_for(src,region),obj,directory)
  assert ok,message
  with obj.open('rb') as stream:
   elf=ELFFile(stream);symbols=elf.get_section_by_name('.symtab').get_symbol_by_name(symbol)
   assert symbols and len(symbols)==1
   variable=symbols[0];section=elf.get_section(variable['st_shndx'])
   assert section['sh_type']=='SHT_NOBITS' and variable['st_value']==0
   assert sum(s['sh_size'] for s in elf.iter_sections() if s['sh_flags']&2)==variable['st_size']
   return variable['st_size']
current_sources=new_gen.generate()
check('generated BSS source paths exist',all((ROOT/path).is_file() for path in current_sources))
semantic='src/data/s3_Context.cpp';prefix='src/data/bss_SessionState.c';tail='src/data/bss_contextBssAfter.c'
BASE=0x02171e20;GUARD=0x021763dc;END=0x0217709c;TOP=0x0218b780
region_shift={'pal':0,'usa':-0x20,'jpn':0xc0}
def fixture(region):
 shift=region_shift[region];p=portmod.Port.__new__(portmod.Port)
 p.fs=[SimpleNamespace(addr=0x0208da4c,size=1404)];p.mapped={0:0x0208da4c+({'pal':0,'usa':-0x20,'jpn':-0x64}[region])};p.rext={};p.text=(0x0208da4c,0x0211abfc);p.data=(0x0211abfc,0x0211ad24);p.tdata=(p.data[0]+shift,p.data[1]+shift);p.bss=(BASE,TOP);p.T=SimpleNamespace(end=BASE+shift);p.P=SimpleNamespace(end=BASE);p.tbss_end=TOP+shift;p.rels=[];p.boundaries={};p.boundary_roles={};p.boundary_targets={};p.notes=collections.Counter()
 p.syms=[portmod.Sym('ContextFunctions','function','arm,size=0x57c',p.text[0]),portmod.Sym('ContextData','data','any',p.data[0]),portmod.Sym('SessionState','data','any',BASE),portmod.Sym('contextBssAfter','data','any',END)]
 # Span start need not be a separate model data head: native references already prove it.
 p.dsym={p.data[0]:p.tdata[0],BASE:BASE+shift,END:END+shift}
 p.bpts=[(v,shift) for v in [BASE,GUARD,GUARD+4,GUARD+16,GUARD+0x54,END+8,TOP-4]]
 p.tus=[(semantic,[('.text',p.fs[0].addr,p.fs[0].addr+p.fs[0].size),('.data',*p.data),('.bss',GUARD,END)]),(prefix,[('.bss',BASE,GUARD)]),(tail,[('.bss',END,TOP)])]
 symbols=[s.moved(p.mapped[0] if s.kind=='function' else p.dsym[s.addr]) for s in p.syms]
 if region=='jpn':symbols += [portmod.Sym('JpnInside','data','any',GUARD+16+0x100+shift),portmod.Sym('JpnOutside','data','any',END+0x10+shift)]
 sections=[('.text',p.mapped[0],p.mapped[0]+1404,'code',4),('.data',*p.tdata,'data',4),('.bss',p.T.end,p.tbss_end,'bss',4)]
 return p,symbols,sections
models=[];regional_outputs={}
for region in new_gen.REGIONS:
 p,symbols,sections=fixture(region);tus=p.build_delinks(symbols);regional_outputs[region]=(p,symbols,sections,tus)
 check(region+' source owner occurs once',sum(name==semantic for name,_ in tus)==1)
 bss_owned=next((lo,hi) for name,ss in tus if name==semantic for sec,lo,hi in ss if sec=='.bss');shift=region_shift[region]
 check(region+' exact native BSS span',bss_owned==(GUARD+shift,END+shift))
 prefix_range=next((lo,hi) for name,ss in tus if name==prefix for sec,lo,hi in ss if sec=='.bss')
 check(region+' SessionState base and 17852-byte prefix',prefix_range==(BASE+shift,GUARD+shift) and prefix_range[1]-prefix_range[0]==17852)
 suffix_ranges=[(lo,hi) for name,ss in tus if name in [tail,'src/data/bss_JpnOutside.c'] for sec,lo,hi in ss if sec=='.bss']
 check(region+' suffix total 83684 bytes',sum(hi-lo for lo,hi in suffix_ranges)==83684)
 check(region+' accurate source owner count',p.notes['target BSS data units']==(4 if region=='jpn' else 3))
 check(region+' all original symbols preserved',all(any(t.name==s.name and t.addr==(p.mapped[0] if s.kind=='function' else p.dsym[s.addr]) for t in symbols) for s in p.syms))
 check(region+' regional selfcheck passes',not p.selfcheck(symbols,[],sections,tus))
 model=((p.T.end,p.tbss_end),{name:{sec:(lo,hi) for sec,lo,hi in ss} for name,ss in tus},sorted((s.addr,s.name) for s in symbols if s.kind=='data' and p.T.end<=s.addr<p.tbss_end));models.append(model)
layouts=new_gen.bss_units(models)
check('semantic source excluded from generation',semantic not in layouts)
check('JPN-only inside symbol retains metadata',any(s.name=='JpnInside' for s in regional_outputs['jpn'][1]))
check('JPN-only inside symbol has no generated owner','src/data/bss_JpnInside.c' not in layouts)
# A registered BSS-only provider keeps one native atom, including regional-only interior heads.
routed_owner='src/layout/native_state.s';routed_models=[]
for region in new_gen.REGIONS:
 p,symbols,sections=fixture(region)
 p.tus=[(semantic,[s for s in p.tus[0][1] if s[0]!='.bss']),
        (routed_owner,[('.bss',GUARD,END)]),*p.tus[1:]]
 p.routed_bss={routed_owner};tus=p.build_delinks(symbols)
 actual=[(a,b) for name,ss in tus if name==routed_owner for sec,a,b in ss if sec=='.bss']
 check(region+' registered standalone BSS stays whole',actual==[(GUARD+region_shift[region],END+region_shift[region])])
 check(region+' registered standalone BSS selfcheck passes',not p.selfcheck(symbols,[],sections,tus))
 check(region+' registered BSS count is not doubled',p.notes['target BSS data units']==(4 if region=='jpn' else 3))
 check(region+' interior symbol does not create raw BSS','src/data/bss_JpnInside.c' not in dict(tus))
 routed_models.append(((p.T.end,p.tbss_end),{name:{s:(a,b) for s,a,b in ss} for name,ss in tus},
                       sorted((s.addr,s.name) for s in symbols if s.kind=='data' and p.T.end<=s.addr<p.tbss_end)))
check('registered standalone BSS never regenerated',routed_owner not in new_gen.bss_units(routed_models,{routed_owner}))
check('JPN-only outside symbol generated only in JPN',set(layouts['src/data/bss_JpnOutside.c'])=={'jpn'})
prefix_source=new_gen.emit_symbol(prefix,{r:layouts[prefix].get(r) for r in new_gen.REGIONS})
check('prefix emits clipped BSS extent',all(bss_extent(prefix_source,r,'SessionState')==GUARD-BASE for r in new_gen.REGIONS))
# Invalid ownership is rejected even when a semantic TU appears first in text order.
for kind in ['gap','overlap','reversed_generated']:
 bad=copy.deepcopy(models)
 if kind=='gap':lo,hi=bad[0][1][prefix]['.bss'];bad[0][1][prefix]['.bss']=(lo,hi-4)
 elif kind=='overlap':lo,hi=bad[0][1][prefix]['.bss'];bad[0][1][prefix]['.bss']=(lo,hi+4)
 else:units=bad[0][1];bad[0]=(bad[0][0],{semantic:units[semantic],tail:units[tail],prefix:units[prefix]},bad[0][2])
 rejects('generator rejects '+kind,lambda bad=bad:new_gen.bss_units(bad))
for kind in ['gap','overlap','reversed_generated','duplicate_unit','wrong_semantic_range']:
 p,symbols,sections,tus=fixture('usa')[0:3]+(copy.deepcopy(regional_outputs['usa'][3]),)
 if kind in ['gap','overlap']:
  index=next(i for i,(name,_) in enumerate(tus) if name==prefix);lo,hi=tus[index][1][0][1:];tus[index]=(prefix,[('.bss',lo,hi+(-4 if kind=='gap' else 4))])
 elif kind=='reversed_generated':tus=[tus[0],*reversed(tus[1:])]
 elif kind=='duplicate_unit':tus.append(tus[-1])
 else:
  index=next(i for i,(name,_) in enumerate(tus) if name==semantic);ss=tus[index][1];sec,lo,hi=ss[-1];ss[-1]=(sec,lo+4,hi)
 check('port selfcheck rejects '+kind,bool(p.selfcheck(symbols,[],sections,tus)))
p,symbols,_=fixture('usa');p.bpts=[(v,shift+(4 if v==END+8 else 0)) for v,shift in p.bpts];rejects('unproved semantic boundary rejected',lambda:p.build_delinks(symbols))
p,symbols,_=fixture('usa');p.tus.insert(1,('other.cpp',[('.text',p.fs[0].addr,p.fs[0].addr+p.fs[0].size),('.bss',GUARD+4,END)]));rejects('overlapping semantic owners rejected',lambda:p.build_delinks(symbols))
p,symbols,_=fixture('usa');symbols=[s for s in symbols if s.name!='contextBssAfter'];rejects('unnamed generated suffix rejected',lambda:p.build_delinks(symbols))
# Exercise the actual --force writer with scratch-only fixture models and a sentinel source.
(ROOT/'build').mkdir(exist_ok=True)
with tempfile.TemporaryDirectory(prefix='mixed-bss-',dir=ROOT/'build') as tmp:
 tmp=Path(tmp)
 for region,(p,symbols,sections,tus) in regional_outputs.items():
  directory=tmp/'dsd'/('arm9' if region=='pal' else 'arm9_'+region);directory.mkdir(parents=True)
  text=''.join(f'    {sec} start:{lo:#x} end:{hi:#x}\n' for sec,lo,hi,_,_ in sections)
  for name,ss in tus:text+='\n'+name+':\n'+''.join(f'    {sec} start:{lo:#x} end:{hi:#x}\n' for sec,lo,hi in ss)
  (directory/'delinks.txt').write_text(text);(directory/'symbols.txt').write_text('\n'.join(s.line() for s in symbols)+'\n')
 sentinel=tmp/semantic;sentinel.parent.mkdir(parents=True);sentinel.write_text('semantic source must never be overwritten\n');before=hashlib.sha256(sentinel.read_bytes()).hexdigest();new_gen.ROOT=tmp;args=sys.argv;sys.argv=['gen_bss_unit.py','--force']
 try:new_gen.main()
 finally:sys.argv=args;new_gen.ROOT=ROOT
 check('--force preserves semantic source',hashlib.sha256(sentinel.read_bytes()).hexdigest()==before)
 check('--force emits clipped BSS extent',all(bss_extent((tmp/prefix).read_text(),r,'SessionState')==GUARD-BASE for r in new_gen.REGIONS))
 check('--force preserves JPN-only generated source',(tmp/'src/data/bss_JpnOutside.c').exists())
# Prefix bytes are encrypted per region; use original decoded-call evidence.
for region,targets in {'pal':(0x0200457c,0x020046b8),'usa':(0x020044aa,0x02004146),'jpn':(0x0200434c,0x020042ea)}.items():
 p=portmod.Port.__new__(portmod.Port);p.text=(0x02004800,0x02117ba8)
 p.pairs={base:collections.Counter({target:2}) for base,target in zip((0x0200457c,0x020046b8),targets)}
 check(region+' secure CRC/wait names follow original call targets',tuple(p.text_addr(a) for a in (0x0200457c,0x020046b8))==targets)
 check(region+' unreferenced prefix marker stays unchanged',p.text_addr(0x02004008)==0x02004008)
p.pairs={0x0200457c:collections.Counter({0x020044aa:2,0x020042ea:1})}
check('ambiguous secure entry is not guessed',p.text_addr(0x0200457c) is None)
print(f'PASS {len(checks)} focused checks; {len(current_sources)} current generated BSS assets match')
