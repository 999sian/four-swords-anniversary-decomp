# ARM asm classification

Generated from the decomp server status (`asm`), `dsd/arm9/symbols.txt`, and capstone ARM disassembly of `extract/arm9/arm9.bin`.

**Historical heuristic triage, not an approved exception list.** Thumb mode,
prologue shape, block transfers and veneer shapes do not establish the original
source language. Every compiler-generated function still needs decompiled C/C++;
only positively evidenced original handwritten assembly may remain ASM. Unknown
origins remain open. The historical counts below are not completion credit.

A byte-identical assembly implementation in another **decompilation** (including
pret/pokediamond's decompiled NitroSDK) proves a matching reference, not that
Nintendo's original function was handwritten assembly. SDK signature matches and
historical `proven-byte` tags must not be promoted into language-origin evidence.

Heuristic categories:

- **compiler-style ARM**: standard `push/stmfd` with `lr` and `pop/ldmia ... pc` epilogue — plausible C transcription.

- **leaf ARM**: no stack prologue, ends `bx lr` — may be C leaves.

- **tail veneer**: `ldr ip,[pc]; b target` — inspect provenance; it may be compiler/linker-generated or handwritten.

- **block copy candidate**: `stmia/ldmia` outside the stack frame — not proof of original assembly; C aggregates and optimized loops can emit block transfers.

- **system/sdk candidate**: `mrs/msr/svc/mcr/mrc` — inspect the original source/ABI; privileged instructions alone do not classify an entire function.

- **other ARM**: no standard prologue; inspect individually. Includes varargs printf engines.


> The last instruction of a linear disassembly can be a literal-pool/data word; only the category uses the first prologue and any epilogue found before the end.


## Summary

| Category | Count | Meaning |
|---|---:|---|
| compiler-style ARM | 43 | Plausible C targets |
| leaf ARM | 7 | Small C candidates |
| other ARM | 14 | Triage manually |
| tail veneer | 19 | Provenance required; not automatically handwritten |
| system/sdk | 3 | Original-source/ABI evidence required |
| handwritten (block copy) | 1 | Historical label; block transfers alone are insufficient evidence |
| Thumb (not in ARM tables) | 27 | Thumb state alone does not rule out C/C++ |

## Compiler-style ARM (the real C queue)

| Function | Bytes | Unit | First instructions |
|---|---:|---|---|
| `Cls_0211b0cc_Solve` | 4844 | `src/regions/a1_rules` | `push {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `Field_ObjTick` | 2720 | `src/state/c4_Entity` | `push {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `func_02094044` | 2628 | `src/regions/a22_guard` | `push {r3, r4, r5, r6, r7, r8, sb, sl, lr}` |
| `_Z14Screen4_Updatev` | 1976 | `src/state/c4_Screen4` | `push {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `func_020a9e0c` | 1696 | `src/regions/a3_class_02124b80` | `push {r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `func_020aa4ac` | 1612 | `src/regions/a3_class_02124b80` | `push {r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `_Z14MapScreen_Initv` | 1448 | `src/regions/regiona17` | `push {r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `func_0202903c` | 1296 | `src/regions/s1_drv` | `push {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `_Z13func_0201a474v` | 1092 | `src/carve/g_02018fac` | `push {r4, r5, r6, r7, r8, lr}` |
| `Mode2_ActorUpdate` | 1072 | `src/carve/g_02045b74` | `push {r4, r5, r6, r7, r8, sb, sl, lr}` |
| `CharCanvasDrawGlyph` | 876 | `src/m2d/window` | `push {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `NNSi_G2dMakeCellToOams` | 868 | `src/carve/g_020be244` | `push {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `_Z13Screen3_Enterv` | 860 | `src/state/c5_Screen3` | `push {r3, r4, r5, r6, r7, r8, sb, sl, lr}` |
| `_ZN12Cls_0211c6e09drawItemsEi` | 628 | `src/regions/a5_class_0211c6e0` | `push {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `_ZN12Cls_0211ed285blit4Ev` | 596 | `src/regions/a5_class_0211c6e0` | `push {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `func_020284fc` | 472 | `src/regions/s1_drv` | `push {r3, r4, r5, r6, r7, lr}` |
| `func_0202a39c` | 460 | `src/carve/g_0202a39c` | `push {r3, r4, r5, r6, r7, r8, sb, lr}` |
| `Msg_DrawBox` | 424 | `src/regions/regiona23` | `push {r3, r4, r5, r6, r7, r8, sb, lr}` |
| `_Z13Ent_main_tickP5S4Ent` | 424 | `src/regions/s4_g1` | `push {r3, r4, r5, lr}` |
| `func_020c55e8` | 404 | `src/carve/g_020be244` | `push {r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `func_02016900` | 388 | `src/carve/g_02016440` | `push {r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `Field_CopyNetState` | 376 | `src/state/c4_Entity` | `push {r3, r4, r5, r6, r7, r8, sb, sl, lr}` |
| `Cls_02127204_vf00` | 368 | `src/carve/g_020c7da0` | `push {r4, r5, r6, lr}` |
| `func_020c22d4` | 364 | `src/carve/g_020be244` | `push {r3, r4, r5, r6, r7, r8, sb, lr}` |
| `_Z19Field_SyncInputBitsv` | 356 | `src/state/s16_c` | `push {r3, r4, r5, lr}` |
| `func_02012264` | 344 | `src/carve/g_0201202c` | `push {r3, r4, r5, r6, r7, r8, sb, lr}` |
| `func_020438b4` | 320 | `src/regions/gap_0204370c` | `push {r4, r5, r6, r7, r8, sb, sl, lr}` |
| `Mode2_StageClear` | 316 | `src/carve/g_02045b74` | `push {r3, r4, r5, lr}` |
| `func_02082dbc` | 292 | `src/carve/g_02080560` | `push {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `func_0209a480` | 280 | `src/carve/c6d_02099f5c` | `push {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `func_020a0fec` | 276 | `src/carve/g_020a0dac` | `push {r4, r5, r6, r7, r8, sb, sl, lr}` |
| `_Z10MainMode05v` | 268 | `src/mm5/a_icon` | `push {r3, r4, r5, r6, r7, lr}` |
| `_Z14R1e_LatchRectsP7R1eRect` | 240 | `src/carve/g_0201a948` | `push {r4, r5, r6, lr}` |
| `_Z15Plate_VramTilesP12Cls_021250d8i` | 220 | `src/state/s16_b2` | `push {r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `_Z23MainMode_Enter_02077834v` | 216 | `src/regions/s11_c7` | `push {r4, lr}` |
| `_Z13func_0201b020v` | 208 | `src/carve/g_0201a948` | `push {r3, r4, r5, lr}` |
| `func_020a0f24` | 200 | `src/carve/g_020a0dac` | `push {r3, r4, r5, r6, r7, r8, sb, lr}` |
| `_Z11R1e_BringUpv` | 172 | `src/carve/g_02018090` | `push {r3, lr}` |
| `_Z14EntF_WriteBackP6Ent26F` | 140 | `src/regions/regiona26_f` | `push {r3, r4, r5, lr}` |
| `_Z10F_020340a8P5Actor` | 124 | `src/regions/a13_p1` | `push {r3, lr}` |
| `Rule_AutoTarget` | 92 | `src/regions/a1_rules` | `push {r3, lr}` |
| `func_020121d4` | 80 | `src/carve/g_0201202c` | `push {r4, lr}` |
| `_Z16Ent_anim_advanceP5S4Ent` | 76 | `src/regions/s4_g1` | `push {r3, lr}` |

## Leaf ARM

| Function | Bytes | Unit | First instructions |
|---|---:|---|---|
| `a5_alloc` | 524 | `src/carve/g_0200cafc` | `eor ip, r0, r1` |
| `_Z12Chime_EnterPP3Rec` | 68 | `src/regions/s11_chime` | `mov r2, #0x3c` |
| `func_0200dd38` | 64 | `src/carve/g_0200cafc` | `tst r0, #0x80000000` |
| `Game_MgrCheck` | 40 | `src/regions/s13_wifi` | `ldr r3, [pc, #0x1c]` |
| `_Z10R1i_HwWaitv` | 32 | `src/carve/g_02018090` | `mov ip, #0x4000000` |
| `_Z14R1b_WaitVBlankv` | 24 | `src/carve/g_02018fac` | `ldr ip, [pc, #0xc]` |
| `_Z14R1i_RoundDown4j` | 12 | `src/carve/g_02018fac` | `subs r0, r0, #4` |

## Other ARM (triage)

| Function | Bytes | Unit | First instructions |
|---|---:|---|---|
| `__wpformatter` | 2404 | `src/libc/d_wprintf` | `push {r0, r1, r2, r3}` |
| `func_02007638` | 2224 | `src/libc/b_printf` | `push {r0, r1, r2, r3}` |
| `func_0200b714` | 2092 | `src/carve/g_0200b1c8` | `push {r4, r5, r6, r7, r8, sb, sl, fp, lr}` |
| `func_02006f28` | 1808 | `src/libc/b_printf` | `push {r0, r1, r2, r3}` |
| `func_02006968` | 1196 | `src/libc/b_printf` | `push {r0, r1, r2, r3}` |
| `func_0201612c` | 788 | `src/carve/g_0201612c` | `cmp r2, #0` |
| `func_0207ad60` | 396 | `src/mm5/d_phase` | `stmdb sp!, {lr}` |
| `func_0200cab0` | 76 | `src/carve/g_0200c574` | `mov ip, sp` |
| `func_0200eec8` | 64 | `src/carve/g_0200ee64` | `ldr r1, [pc, #0x34]` |
| `func_0200ef08` | 60 | `src/carve/g_0200ee64` | `stmdb sp!, {r4}` |
| `func_0200ca80` | 48 | `src/carve/g_0200c574` | `ldr r4, [r0, #0x2c]` |
| `_Z9R1g_Call2v` | 20 | `src/carve/g_02018090` | `push {r0, lr}` |
| `_Z13func_020191f8v` | 16 | `src/carve/g_02018fac` | `push {r0, lr}` |
| `func_0200bf40` | 8 | `src/carve/g_0200b1c8` | `add sp, sp, #0xa4` |

## Tail veneers

These `ldr ip,[pc]; b target` entries require provenance review. Recover compiler-generated entries through their originating C++ constructs; do not exclude them merely because they look like veneers.

`Cls_02124a04_vf00`, `Cls_02124a04_vf01`, `Cls_02124a04_vf02`, `Cls_02124a04_vf03`, `Cls_02124a04_vf04`, `Cls_02124a04_vf05`, `Cls_02124a04_vf06`, `Cls_02124a04_vf07`, `Cls_02124a04_vf08`, `Cls_02124a04_vf09`, `Cls_02124a04_vf10`, `Cls_02124a04_vf11`, `Cls_02124a04_vf12`, `Cls_02124a04_vf13`, `Cls_02124a04_vf14`, `Cls_02124a04_vf15`, `Cls_02124a04_vf16`, `Cls_02124a04_vf17`, `Cls_02124ba8_vf00`


## System/SDK and handwritten

**system/sdk:** `_start` (552 B), `func_02017eb8` (76 B), `func_02017f04` (96 B)

**handwritten (block copy):** `MTX_Identity22_` (24 B)


## Practical conclusion

- The 50 entries previously excluded as Thumb/veneer/SDK/block-copy are **not proven original assembly by these heuristics** and require evidence-backed review.
- Compiler-style and leaf entries are C/C++ candidates; the “other ARM” entries remain open for individual investigation.
- Preserve a decompiled C/C++ version for every compiler-generated function and match that version. Assembly references never close the C/C++ queue.

