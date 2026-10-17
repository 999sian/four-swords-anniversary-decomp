# Generated instruction fallback backlog

Every entry below has a compiled C candidate that still differs from the ROM.
Its best C candidate remains beside the generated include in the source. Exact
regional extents and labels live in `tools/romasm_recipes.tsv`; instruction words
exist only in ignored build output. Remove the recipe and this entry when C
matches, then regenerate assets and prove all three regional links and claims.

| Unit | Function | PAL address | Bytes | Remaining C matching issue |
|---|---|---:|---:|---|
| `src/carve/g_02018fac.cpp` | `R1b_NextSeq` | `0x020196b4` | 60 | Compiler merges two literal-pool base loads (56-byte C candidate). |
| `src/carve/g_02018fac.cpp` | `R1i_RoundDown4` | `0x02019774` | 12 | Subtraction-borrow loop gains a separate comparison (20-byte candidate). |
| `src/carve/g_02018fac.cpp` | `R1i_WorkInit` | `0x02019b00` | 92 | Exact size, four register-choice differences after 13 declaration/type variants. |

Attempt records: `docs/semantic_libc_attempts.tsv` and
`docs/semantic_sdk_attempts.tsv`. All three functions have the same code address
and extent in PAL, USA and JPN; generated contents still come from each region.

Asm2 C attempts and exact generated extents (20 disjoint pieces, 1,516 bytes):

| Unit | Attempt / function | PAL address | Code / extent bytes | Remaining issue |
|---|---|---:|---:|---|
| `src/asm/Asm2.s` | [func_020840c4](semantic_asm2_attempts.tsv) | `0x020840c4` | 4 / 4 | Preserves flags but mwcc emits a leaf return, not the ROM stack return; compiler constraint confirmed docs/CODegen.md section9.. |
| `src/asm/Asm2.s` | [A6_DeltaX](semantic_asm2_attempts.tsv) | `0x020840c8` | 28 / 28 | Final arithmetic flags are part of caller contract.. |
| `src/asm/Asm2.s` | [A6_DeltaAdd](semantic_asm2_attempts.tsv) | `0x020840e4` | 28 / 28 | Ghidra confirms a,b,d arrive in r4,r5,r6 and outputs in r0/r1; conventional C arg placement and final flags do not satisfy caller contract.. |
| `src/asm/Asm2.s` | [A6_DeltaXY](semantic_asm2_attempts.tsv) | `0x02084100` | 16 / 16 | Ghidra confirms pointers arrive in r4/r5; conventional C parameter locations change contract and compiler spills callee-saved registers.. |
| `src/asm/Asm2.s` | [func_02084110](semantic_asm2_attempts.tsv) | `0x02084110` | 112 / 112 | Ghidra and source agree on four independently unrolled player eligibility checks; C changes actor/result register allocation, emits additional copies and moves the shared pointer literal.. |
| `src/asm/Asm2.s` | [List_Insert](semantic_asm2_attempts.tsv) | `0x02084180` | 48 / 48 | Added initial bounds test and pointer allocation change code; MWCC leaf bx lr cannot reproduce bare LR stack-return frame.. |
| `src/asm/Asm2.s` | [SDK_020841b0](semantic_asm2_attempts.tsv) | `0x020841b0` | 78 / 80 | Compiler saves r3/r4 at entry instead of the ROM conditional r4 save; ROM uses bare LR stack-return on every exit.. |
| `src/asm/Asm2.s` | [SDK_02084200](semantic_asm2_attempts.tsv) | `0x02084200` | 40 / 40 | ROM passes bits in r6 and offset in r7, assumes callees preserve r0/r1/r2; native C passes explicit fifth argument on stack, spills and reloads caller values.. |
| `src/asm/Asm2.s` | [SDK_02084228](semantic_asm2_attempts.tsv) | `0x02084228` | 40 / 40 | Same nonstandard r6/r7 input and r0/r1/r2-preservation contract as marked sweep; native C spills and rebuilds call arguments.. |
| `src/asm/Asm2.s` | [func_02084250](semantic_asm2_attempts.tsv) | `0x02084250` | 14 / 44 | ROM reads playerBit/layerOffset from caller r6/r7 and branches across the pool directly into func_0208427c shared tail, preserving r0/r1/r2 on return; C wrapper requires conventional arguments and a helper call.. |
| `src/asm/Asm2.s` | [func_0208427c](semantic_asm2_attempts.tsv) | `0x0208427c` | 164 / 164 | ROM inputs include caller r6/r7 and returns with r0/r1/r2 preserved; C wrapper plus helper use native ABI and cannot be installed as this entry.. |
| `src/asm/Asm2.s` | [List_InsertHead](semantic_asm2_attempts.tsv) | `0x02084320` | 56 / 84 | Initial bounds branch/register ordering differ; MWCC leaf return differs from two bare LR stack-return paths. |
| `src/asm/Asm2.s` | [func_02084374](semantic_asm2_attempts.tsv) | `0x02084374` | 228 / 236 | ROM saves custom r3-r11 frame, tests bit6 via shift carry and calls func_02083fcc with actor inputs in r4/r5 through a manual LR/PC return address; conventional PairAccept(a,b) changes that input contract.. |
| `src/asm/Asm2.s` | [func_02084460](semantic_asm2_attempts.tsv) | `0x02084460` | 244 / 252 | ROM preserves actor r0 and returns count in r2; candidate returns logical count in r0. |
| `src/asm/Asm2.s` | [Rand32](semantic_asm2_attempts.tsv) | `0x0208455c` | 18 / 20 | Ghidra void return is wrong: r0 holds the new state used by callers.. |
| `src/asm/Asm2.s` | [func_02084570](semantic_asm2_attempts.tsv) | `0x02084570` | 64 / 64 | Code generation uses a standard leaf return, different normalization, branch layout and register allocation.. |
| `src/asm/Asm2.s` | [.L_020845b0](semantic_asm2_attempts.tsv) | `0x020845b0` | 78 / 80 | Native loop frame saves r4/r5 without ROM outer LR push, changes count register and spills/place literals differently.. |
| `src/asm/Asm2.s` | [Rand_Spread](semantic_asm2_attempts.tsv) | `0x02084600` | 50 / 52 | Two actual source shapes tried; register-temporary spelling reduces size but still adds copies, changes register allocation, lacks stack-return frame and relocates four shared mask slots.. |
| `src/asm/Asm2.s` | [Rand_Log2](semantic_asm2_attempts.tsv) | `0x02084634` | 60 / 60 | Second C shape reaches equal total size but differs at entry, uses r1 for count instead of r2, tests low16 via shifts instead of shared pool constant, and uses leaf return; not a match.. |
| `src/asm/Asm2.s` | [.L_02084670](semantic_asm2_attempts.tsv) | `0x02084670` | 20 / 64 | Following44bytes are eleven pool words shared across preceding functions, not bit-probe instructions.. |

All entries were compiled and compared in PAL, USA and JPN. Extents include pools or
alignment bytes where present; each original export and local label is preserved.

## Provenance scrub (2026-10-07)

185 recipe rows (`carve/g_0200ee64`, `g_0201005c`, `g_0201202c`, `g_02016440`,
`g_02018090`, `g_02018fac`, `g_0201a948`, `g_0201c480`, `g_0201d804`, `g_020be244`)
replace C bodies whose text matched external SDK sources (pret/pokediamond,
ntrtwl/NitroSDK, libntr) or SDK code recalled from memory. They intentionally keep
**no** C candidate. A future C body for these addresses must be written from ROM
analysis only, without consulting SDK source. The ARM7 native C layer was removed
for the same reason, and so were the unlinked donor files under `src/regions/`.

### Worker-transcript audit (2026-10-07)

A second audit of worker transcripts found 56 more linked functions whose C was
written with reference to SDK/NitroSystem source. They follow the same rule: a
recipe row, the `#include "romasm/<unit>/<name>.inc"` body, and **no** C candidate.

| Unit | Functions (PAL address) |
|---|---|
| `carve/g_0200ee64` | `func_0200f618`, `func_0200f69c` |
| `carve/g_02016440` | `func_02017160` |
| `carve/g_02018090` | `R1e_ReadDesc` (`0x02018f0c`) |
| `carve/g_02018fac` | `func_02019500`, `Timer_Snapshot` (`0x02019d08`) |
| `carve/g_0201a948` | `func_0201c154`, `R1e_SetupDma` (`0x0201c2d8`), `func_0201c3e0` |
| `carve/g_0201c480` | `func_0201d038` |
| `carve/g_0201e4c4` | `func_0201e6f8`, `func_0201e974`, `WM_StartScanEx` (`0x0201fbc8`), `R1e_SubmitFrame` (`0x0201ff40`) |
| `carve/g_020be244` | `NNS_G2dCharCanvasInitForOBJ1D` (`0x020c5f48`) |

The unlinked twins in `src/regions/r1d.cpp` (`Irq_NestEnter`), `r1e.cpp`
(`R1e_DisplayInit`, `R1e_DescInsert`, `R1e_BitBang`) and `r7b_sndplayer.cpp`
(`NNS_SndArcReadFile`) were returned to ROM asm transcriptions.

### Worker-transcript audit, PROBABLE (2026-10-07)

The same audit classed 74 more linked functions as PROBABLE: likely written with
reference to SDK/NitroSystem source. They were reverted under the same rule (recipe row,
`#include "romasm/<unit>/<name>.inc"` body, no C candidate).

| Unit | Functions (PAL address) |
|---|---|
| `carve/g_0200dedc` | `func_0200dedc`, `func_0200df7c`, `func_0200e0c8`, `func_0200e220`, `func_0200e32c`, `func_0200e42c`, `func_0200e934` |
| `carve/g_0200ee64` | `func_0200f010`, `func_0200f7d4`, `func_0200f8c8`, `func_0200fd08`, `func_0200fe08`, `func_0200ff0c`, `func_0200ffcc` |
| `carve/g_02018fac` | `_Z13func_0201a070v` (`0x0201a070`) |
| `carve/g_0201a948` | `_Z13func_0201aa78v` (`0x0201aa78`) |
| `carve/g_020a3a60` | `func_020a49c4` |
| `carve/g_020be244` | `func_020bf184`, `func_020bf388`, `NNS_Snd_unknown_020bf7c8` (`0x020bf7c8`), `func_020bf7e0`, `func_020bf800`, `func_020bf818`, `NNS_Snd_unknown_020bf89c` (`0x020bf89c`), `NNS_Snd_unknown_020bf8ec` (`0x020bf8ec`), `NNS_Snd_unknown_020bf8fc` (`0x020bf8fc`), `NNS_Snd_unknown_020bf97c` (`0x020bf97c`), `func_020bfa68`, `func_020bfc80`, `func_020bfd1c`, `func_020bfdf0`, `func_020bff6c`, `func_020bffd8`, `func_020c0058`, `func_020c00a8`, `func_020c01a0`, `AllocFromHead` (`0x020c2440`), `AllocFromTail` (`0x020c24f4`), `RecycleRegion` (`0x020c25a4`), `func_020c28b0`, `func_020c2ba4`, `func_020c2bec`, `func_020c2bfc`, `func_020c2c18`, `func_020c30e8`, `func_020c3444`, `func_020c34d0`, `NNS_G2dGetOamManagerOamCapacity` (`0x020c3b04`), `NNS_G2dLoadPaletteCore` (`0x020c3dac`), `func_020c3f34`, `NNS_G2dSetCellAnimationCurrentFrame` (`0x020c4084`), `func_020c46cc`, `func_020c4774`, `func_020c4850`, `NNS_G2d_unknown_020c4c18` (`0x020c4c18`) |
| `m2d/window` | `func_020b68c8` |

The PROBABLE unlinked twins were returned to their ROM asm transcriptions:
`src/regions/r1c.cpp` (`R1c_MapBank`, `R1c_MapRegion`, `R1c_TakeLock`), `r1e.cpp`
(`R1e_LogFmt`, `R1e_AccumDist`, `R1e_GetBase`, `R1e_CopyAligned`, `R1e_ListInsert`),
`r7a_sndcmd.cpp` (`r7a_020c0130`, `r7a_020c01a0`, `r7a_020c02d0`, `r7a_020c0434`,
`r7a_020c048c`), `regiona20b.cpp` (`NNS_Snd_unknown_020bf4e4`) and `w6_c.cpp`
(`arm9i_0218a5d4`, `arm9i_0218a5fc`).
Their linked twins at `0x020bf4e4`, `0x0201747c`, `0x02012bc0`, `0x020127c8`, `0x020c0130`,
`0x020c02d0`, `0x020c0434` and `0x020c048c` (in `g_020be244`, `g_02016440` and `g_0201202c`) were not
on the PROBABLE list and are still C.
