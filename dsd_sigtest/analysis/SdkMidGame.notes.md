# SdkMidGame notes — range 0x02021000-0x020a3000

## Verdict
The range is **game code**, plus one Thumb GBA-engine block and a few small game-side libraries. I found **no Nintendo SDK library function** in it (see "Evidence" for the tests). Consequently only a handful of TSV lines are SDK/CW-related, and those are about anchors just outside the range (NitroMain, `__register_global_object`, MTX_*, FX_SinCosTable_).

## (1) Module map (SDK side, from what this range touches)
| start | end | module |
|---|---|---|
| 0x02004800 | 0x02004a34 | crt0 (others) |
| 0x02005084 | 0x02005470 | **NitroMain** (game main, called from crt0 tail via literal 0x2004a20) |
| 0x02012a38-0x02015d0c | | GX/MTX/MI (others' range); MTX_Rot22_ 0x2012ad0, MTX_ScaleApply22 0x2012adc (THUMB) |
| 0x020c91fc | data | FX_SinCosTable_ (interleaved s16 sin,cos; 4096 entries) — SDK data |
| 0x02021000-0x020a3000 | | no SDK code found |

## (2) Game-code ranges in my range (reasoning)
- **0x02021004-0x02083000, ARM**: game logic/engine. Evidence: heavy use of hub getters 0x208da4c (273 callers, function-static singleton) / 0x208de54 (160) / 0x2076fe0 (192) / 0x2076858 (175 callers, event/message alloc from 0x204bcc8 pool of 0x80-byte slots + 0x204c178 list insert) / 0x204fd40 (100); game struct offsets; no `mrs/msr/mcr/mrc/swp` anywhere; no pool words in 0x027ff000.. (no HW shared area reads); no DIVCNT/SQRTCNT/G3 registers (only 0x04000208 IME, 0x04000004 DISPSTAT, 0x04000130 KEYINPUT, 0x04000040/50 window/blend, 0x0400010c timer3, 0x04001000.. engine B); no float constants.
  - 0x0202a190: game key-repeat logic wrapping an inlined PAD_Read (KEYINPUT + XKEYS); game.
  - 0x0202a60c: game "reset both display engines/VRAM clear" (33 callers).
  - 0x02044edc, 0x02047838, 0x020479d8, 0x02050ac4, 0x02050c5c, 0x020527f0, 0x02082aa8: scene state functions that inline GX_SetGraphicsMode-style DISPCNT writes; game.
  - 0x02049a28 / 0x02049a94: game IRQ setup (masks 0x80,1,4 via OS_SetIrqFunction 0x2016de0) and the V-blank handler. Not SDK.
  - 0x0204ee08-0x0204f994: game timer3 (0x0400010c/e) + IME-guarded state code; game.
  - 0x02050924-0x02050b00: game display-init helpers calling GX functions.
  - 0x02056b40-0x02056e1c: game file/DataManager code calling FS_ APIs (0x2010124, 0x20102d4, 0x2010ba0, 0x2010be0, 0x2010cdc...).
  - 0x02079dcc: game fade/blend code (BLDCNT 0x04000050).
  - 0x02083000: game 2-D rotate/scale of 4 points using FX_SinCosTable_ + MTX_Rot22_ + MTX_ScaleApply22 (game caller of SDK).
- **0x02083188-0x0208bcc4, THUMB, 143 "functions"**: GBA-engine-style block (Four Swords GBA logic ported). NOT compiler output: hand-assembler style (custom register/flag return conventions, `push {lr}; pop {pc}` stubs after `pop {r4,r5}`, `movs r0,r0` padding, `eors r2,r2`), GBA helpers like RNG (ror(state*3,13)), popcount, count-leading, bit-test. The dsd function list is unreliable here: e.g. 0x0208455c (size 0x12c, 377 arm_call_thumb callers) is really a chain of small functions (0x208455c RNG, 0x2084570 shift-subtract udiv, 0x20845b0 log/record-put, 0x2084600 popcount16, 0x2084634 leading-ones/ctz, 0x2084670 bit-test...). Hot entries: 0x20859e0 (487 callers), 0x208455c (377), 0x2085980 (369), 0x2085f80 (131), 0x2083ca8 (67), 0x20856cc (56), 0x20852f8 (55), 0x208a42c (45).
- **0x0208bcd8-0x0208e5f0**: game audio class family (volume 0..0x7f and pan 0x40-centre with 8.8 fixed fade, virtual slots +0xc/+0x10/+0x14/+0x18), file-load thread (0x0208c894 thread loop with OS_LockMutex-style 0x20181f0/0x2018240, 0x0208c968 thread creation with 0x4000 stack, 0x0208c7ac FS open/len/read/close), heap arena setup 0x0208e05c (OS_GetArenaLo/Hi + OS_AllocFromArenaLo + NNS heap create 0x20c2694). Game.
- **0x02090000-0x02090510**: game text-codec class family: UTF-16 enc/dec (0x209003c/0x20900b4), UTF-8 enc/dec (0x2090164/0x2090290), Latin-1 (0x2090398/0x20903d4), ASCII (0x2090424/0x2090460); sibling classes' ctor/dtor at 0x20904b0-0x20904f4 (vtable ptr, delete via 0x200c748). Not MSL (has virtual dispatch and flag fields), not SDK.
- **0x02090ed8-0x02093b00**: game wireless-helper (WH-like) class: big object with state at +0x1cc4 (16-state dispatcher 0x2090c88 -> handlers 0x2092940..0x20932f8), error code at +0x1cd8 (0xf = fatal, -0x3e8 = ?), IME-guarded accessors (0x2090ea4 returns +0xcc4 under IME=0), calls WM wrappers in 0x201f2e8-0x2020f68. Uses the WM_* name strings at 0x211b0dc-0x211b290 for error output. Game/sample-derived code, not SDK proper. Function-static guard pattern with `__register_global_object` (0x200c574) throughout (0x209099c/0x20909c8, 0x2093b5c).
- **0x02094044-0x0209a598**: large game functions using abs 0x2029a44 and 0x2012bc0 (fixed-point helper): geometry/collision/ai; game.
- **0x0209a8b8-0x209dd44**: game 2D UI layer (engine B registers 0x04001000-0x0400101c, master-bright 0x0400106c fade 0x209aa58, BG scroll setters 0x209dc24..0x209dcfc).
- **0x0209e0ac-0x020a3000**: game (ntmv::m2d UI etc.).

## (3) Version hints
- 0x020829d8 (game init) pokes 0x04004008 (SCFG_EXT) `|=0x80`, then `|=0x17 &~8`, and 0x02fffdf0 `|=0x80` => TWL-mode enable. With crt0's 0x04004000 check this is **TwlSDK-era DSiWare/hybrid build** (not pure NitroSDK), consistent with an "Anniversary Edition" DSiWare title.
- No SDK banner strings anywhere in range (only 0x211b0dc-0x211b290 WM_* name strings for the game wireless error printer).
- FX_SinCosTable_ layout is standard NitroSDK/TwlSDK (4096 pairs, first entries (0,4096),(6,4096),(13,4096)).

## (4) dsd signature candidates (address,size)
Nothing SDK-shaped inside my range. Useful anchors just outside it:
1. 0x0200c574, size 0x20 — `__register_global_object` (CW C++ runtime; 8 instructions, very distinctive)
2. 0x02012ad0, size 0xc — MTX_Rot22_ (thumb)
3. 0x02012adc, size 0x54 — MTX_ScaleApply22 (smull/lsr#12/orr lsl#20 x4)
4. 0x02005084, size 0x3ec — NitroMain (game-specific; NOT a library signature, listed only as anchor)
(Do not use anything from 0x02021000-0x020a3000 as an SDK signature.)

## Evidence for "no SDK code"
- Scans over all 3470 functions in range: zero `mrs/msr/mcr/mrc/swp/svc` (only 0x2083188 'mrc' is a Thumb mis-decode); no pool words in 0x027ff000-0x02800000; pool words 0x04xxxxxx only for IME, DISPSTAT, VCOUNT, KEYINPUT, window/blend, timer3 and engine-B display regs; no DIVCNT/SQRTCNT/G3/ FIFO regs; no float/double constants (0x3f800000, 0x3ff00000, 0x7ff00000 absent), no CRC/rand LCG constants (0x1021, 0xA001, 0x04C11DB7, 0x41C64E6D, 0x5D588B65 absent) => no MATH_/FX_ implementation/MSL math here; all functions containing hardware IO inline it in game logic.
- Every function whose callees are only SDK-lower addresses (~60) was checked in the list: all are game glue (VRAM copies, thread/file loaders, GX call sequences).
- Cross-range call graph: callers from the tail (>0x20a3000) into my range target only game hubs (0x208da4c, 0x2076fe0, 0x2090ea4, 0x20909c8...).
- Names elsewhere in the ROM to note for owners of 0x2012xxx-0x2020xxx: 0x2012c3c is `bx lr`, 0x2012c40 is GX_Init-shaped (POWCNT1 |= 0x8000..., VRAM clears via 0x2015ae4/0x2015588/0x2189350), 0x2012e68 GX_DispOff-shaped, 0x2018530 is a `ldr ip;bx ip` thunk (OS_Init-shaped) — all called first by 0x20829d8.
