# s7: subtask loader (0x0209bbb4..0x0209c6c8)

Source: `src/data/s7_Subtask.cpp` + `s7_Subtask.h`. All 12 functions MATCH (`tools/data_check.py`).
Not a `DataManager` piece: it is the *sub-screen (bottom-screen) UI graphics loader*. Assets come from two decompressed packs (both start with a u32 offset table, entry i .. entry i+1 = blob i):
- `g_subtaskPack` @0x0212c55c: `./subtask.cmp` (helpers `Pack_Offset` 0x0209b700 / `Pack_Size` 0x0209b714)
- `g_subtaskVariant` @0x0212c560: `./subtask_<lang>.cmp`, lang = `GetLanguage()` (0x0208dfa4) 0..9 = jp,us_en,eu_en,eu_gr,eu_fr,us_fr,eu_sp,us_sp,eu_it,eu_du (`Var_Offset` 0x0209b734 / `Var_Size` 0x0209b748).
Loading recipe (repeated per block): `p = pack+off(i); n = size(i); buf = Heap_Alloc(n,32); Mem_Copy(p,buf,n); slot = buf; parse_N*(buf,&out); Cache_Flush; VRAM upload`. Index arg `> -1` skips the block (order of blocks = order in source, not arg order).

## Structures (SubState g_sub, bss @0x0217a23c, size 0x3110, memset by LoadDefault)
- 0x1c `GfxA` (OBJ set): p0/pal(NCLR), p8/chr(NCGR), p10/chr2 (variant NCGR), p18/cell(NCER), p20/anim(NANR), o28[0x24], o4c[0x24] (Anim_Init/Anim_Init2 targets).
- 0xbc `GfxB` (bank2 BG set): p0/pal, p8/chr, p10/scr(NSCR), p18/chr2 (variant NCGR).
- 0xdc `GfxC` (bank3 BG set): p0/pal, p8/chr, p10/scr.
- 0x230 `Slot pool[128]` (0x58 each), 0x2e30 `u8 used[128]`, 0x2f28 `u32 tbl[4]`, 0x30fc `u32 win[4]`, 0x310c `Big* big`.
- `Big` @0x02fe00a8 (size 0x948): 4 x 20-byte `Ent` at +0x464 with word0 bit-fields (f0:1,f1:1,f2:2,f3..f7:1 each,f8..f10:2 each, all cleared, f2=index, ents[0].f1=1), words at +0x52c/+0x530 cleared by InitBgSub.
- Parsed-file structs (guesses from offsets): CharData{size@0x10,data@0x14}, PalData{size@8,data@0xc}, ScrData{size@8,data[] inline @0xc}.

## Idioms needed
- Field access via a per-block local pointer (`GfxB* q=&g_sub.b;` inside each `if`) gives the `ldr r4,=&g_sub.b` + small offsets codegen; plain `g_sub.b.x` folds into offsets off the g_sub literal. In SetA the pointer is function-wide.
- `x > -1` (not `>= 0`) gives `cmn/ble` instead of `movs`.
- AllocSlot: `Slot* r=pool; ... r += i;` (mla with pool as accumulator).
- Pal/cell/anim blocks: `q->p0 = buf; Cache_Flush(buf,n); parse_N(q->p0,...)`.
- InitBgSub: `if(!flag){4,62,10,6}else{0,0,31,31}` (swapped order made the compiler predicate the else).
- LoadVariant: switch with a full `hdr = loadFileToHeap(&size,"…",-0x20)` per case; no default (ROM uses uninitialised `hdr` there).

## TU range / `delinks.txt` (for TuSplit2)
Applied carve (12/12 MATCH):
```
src/data/s7_Subtask.cpp:
    .text       start:0x0209bbb4 end:0x0209c6c8
    .data       start:0x0211c5c4 end:0x0211c69c
```
The TU's helper prefix `0x0209b078..0x0209bbb4` (34 functions incl. `Pack_Offset` 0x0209b700,
`Pack_Size` 0x0209b714, `Var_Offset` 0x0209b734, `Var_Size` 0x0209b748) is **unimplemented and
uncarved**. It is the same asset-loader family; once implemented, the carve should start at 0x0209b078
(or those functions get their own TU). `0x0209bbb4` itself is the "subtask switch" entry.

## Names proposed
0x0209b768 = init of g_sub-related hw state (two calls 0x020c34d0/0x020c35a4); 0x020142dc/f4/0x02014388 = GX_Begin/Load/EndLoadBGExtPltt; 0x020184b8 = DC_FlushRange; 0x02015d0c = MI_CpuCopy-like (src,dst,n); 0x02015b94 = memset(dst,v,n); 0x020c2f44/2f90/2fdc/3028/2e44/2cb4 = parse NCGR/NCGR/NCLR/NSCR/NCER/NANR; 0x0209daa0/da7c = BG char/screen VRAM upload (bank,src,off,n); 0x0209daf0/db80 = OBJ chr/pal upload; 0x0209db38 = main pal upload.
