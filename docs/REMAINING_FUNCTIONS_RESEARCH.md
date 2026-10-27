# Remaining functions — research inventory

Snapshot: 2026-10-26, decomp server (`four-swords`): **5,104 matched**, **38 open**, **114 asm**.
The point of this note is that most open functions are **not unknown behaviour**: 32 of the 38
already have near-miss C drafts under `build/agents/near/`, usually with 3–100 differing words.
The remaining work is codegen completion, not reverse engineering from scratch.

Use this with:

```sh
make proof SWAP=src/path/unit     # PAL + USA + JPN, 0 differing bytes
make unit-sizes                   # .text extent must equal the ROM unit
```

## Near-miss drafts (highest ROI first)

Word counts are from the draft headers. Files are `build/agents/near/*` and are **not** in the
tree; they are drafts, so re-verify before promoting.

| Function | Bytes | Left | Draft | Main blocker |
|---|---:|---:|---|---|
| `Deck_Pick_02077650` | 52 | 3 | `X8_02077650.cpp.txt` | conditional zero in r0 vs r1; return load after `strbcs` |
| `func_020b9d58` (hitTest) | 152 | 6 | `N15_020b9d58.cpp.txt` | separate base pointer fixes load order; r0/r2 |
| `func_020ad528` | 320 | 6 | `W12_020ad528.cpp.txt` | stores through `g_0217d23c` alias, not volatile |
| `TextBox::beginText` | 108 | 8 | `W11_020b6f4c.cpp.txt` | `16` must materialise in `ip` before `mov r6/r1` |
| `Mode2_StageRecordLoad` | 560 | 8 | `N18_02047564_*.txt` | needs `extern "C" u8 g_tiles[]`; schedule |
| `Mm5_ScreenBringUp` | 536 | 9 | `X9_02078878.cpp.txt` | rebuilt vocabulary; 9 words |
| `Ent_Place` | 364 | 10 | `W16_0202c5fc.cpp.txt` | block after 2nd `Pad_BitMask` schedules differently |
| `WM_StepDataSharing` | 816 | 11 | `W11_02020564.cpp.txt` | result/i colour swap; entry `mov r5,#0`; see knowledge #225 |
| `Cls_0211c6e0::runEnts` | 572 | 11 | `Q3_0209f834.cpp.txt` | accum load r6 vs ip; explicit loop form |
| `func_020779b8` | 412 | 12 | `W5_020779b8.cpp.txt` | `entTick[1]` store order; window block base |
| `ObjTextCanvas::ObjTextCanvas` | 120 | 12 | `W19_020bbdd8.cpp.txt` | stack arg #4 stored before cmp/loads; callback signature #20 |
| `Window::fillInterior` | 124 | 17 | `N16_020b5e48_*.txt` | ROM uses r4–r9; in-place `Point` helper |
| `Cls_021271bc_vf02` | 632 | ~20 | `W15_020c84ac.cpp.txt` | display block `mov #0x1340` early; switch materialisation |
| `Screen3_Update` | 1,644 | 29 | `W18_020c75a4.cpp.txt` | WORK reload hoisted above fade store |
| `Msg_Update` | 276 | 37 | `W16_02026b98.cpp.txt` | ROM keeps a dead `(u8)(g_0217d384 & 0x7f)` test |
| `Window::drawFourPieces` | 728 | ~40 | `N16_020b6158_*.txt` | prologue copy; `str r5,[sp]` placement |
| `fillPlain` | 472 | 42 | `N15_020b9b58_020c36fc.txt` | 42 words with `pos`; see #125/#147 |
| `Cls_0211ed28::blit` | 400 | 50 | `Q3_020a0378.cpp.txt` | r4/r5 swap; spill order |
| `func_0204f694` | 280 | 53 | `W14_0204f694.cpp.txt` | 268 vs 280 B; early status sample |
| `Screen6_Enter` | 560 | 54 | `W7_020a6d68.cpp.txt` | literal 0 cached in fp; `WORK+0xb4` pointer |
| `Cls_0211c6e0::updateItems` | 728 | 56 | `Q3_0209f2e8.cpp.txt` | x in sl not r3; frame/spill order |
| `SelectEntry` | 704 | 57 | `0204dcc4_N12.cpp` | needs `Ent8* data_02103d68[]` |
| `Ent_FightStep` | 1,308 | 82 | `N15_0202d5bc.cpp.txt` | switch root 0x4c → range check + linear chain |
| `blitTransformed` | 660 | 87 | `N16_020b786c_*.txt` | setup scheduling and spill-slot order |
| `func_020c577c` | 520 | ~90 | `Q2_020c577c.cpp.txt` | dead `ldrb [r0,#0xc]`; needs SDKGlyphBlit/Image + proto |
| `func_020c53b4` | 564 | — | `N15_020c53b4.cpp.txt` | structure identical, allocation differs; see #193 |
| `func_0209d128` | 1,384 | — | `W9_0209d128.cpp.txt` | ROM CSEs `g_sub+i*4` across `Panel_Reset` |
| `func_020c491c` | 552 | — | `v_491c.txt` | SDKScreenIndex / cell-block helper |
| `func_020ba0d0` | 1,612 | — | `N18_020ba0d0_*.txt` | navigation/caption descriptors |
| `func_0204f1c0` | 744 | — | `W14_0204f1c0.cpp.txt` | rough 520/744; prototype `void(void*)` |

The exact per-function notes are in the first lines of each draft.

## No near draft (needs fresh work)

| Function | Bytes | Unit |
|---|---:|---|
| `func_0200c11c` | 96 | `carve/g_0200b1c8` |
| `Actor_Rotate` | 96 | `regions/regiona18` |
| `func_0208fca8` (`encodeFullwidth`) | 168 | `data/s5_Text` |
| `a5_expand` | 256 | `regions/a5_class_0211c6e0` |
| `func_020a5220` | 288 | `carve/g_020a4a80` |
| `func_0201dcbc` | 2,012 | `carve/g_0201d804` |

`func_0208fca8` is a companion of `func_0208faf4` (`Cursor::encodeTo`), whose 156/160 draft is in
`Q4_0208faf4.cpp.txt`; finish that pair together.

## Codegen levers already proven in this project

These are the highest-value knowledge entries in the decomp server (project 4):

- **#193 / #118 — spill slots:** spilled locals get stack slots in reverse declaration order.
  Declare all spilled locals at the top in the order that reproduces the target frame.
- **#148 — store ordering:** if the target keeps a store before a later global access, the original
  likely wrote through a numeric `REGW` pointer (aliases everything); named globals are reordered.
- **#147 — serial dimension stores:** use `volatile Point&` stores and `const Point pos` by value.
- **#136 — rematerialised stack address:** recompute `add rN, sp, #off` into a fresh register after
  a call; a fresh web, not a spilled local.
- **#106 / #107 / #111 — register colour:** take the element address into a local before the store;
  drop a named zero and reuse the literal; colour follows IR first-use order.
- **#125 — loop preheader:** move `rows = f()` into the `if` condition to fix division preheader.
- **#102 — dead tests:** `register u8 i; register u32 zero = 0;` preserves ROM dead zero tests.
- **#16 / #20 — m2d ABIs:** `Point` by value is materialised on the caller stack; `CharCanvas::clear`
  takes `(CharCanvas*, int)`.
- **#101 / #225 — stale prototypes:** put the `extern "C"` declaration in a header seen first;
  `WM_StepDataSharing` needs the `NitroWM` namespace header to keep the unmangled symbol.
- **#177 — duplicate stub names:** if the asm stub and the C definition have different names, the
  build keeps both and shifts later units; replace the stub body in place.

## Donors and references

- **`ntmv::m2d` / NNS G2D:** proprietary DSi manual middleware; there is no public decomp. Use the
  CC0 `zeldaret/st` and `zeldaret/ph` NNS headers for `CharCanvas`, `TextCanvas`, `Font`, `Window`
  semantics, but the near drafts already encode the observed ABI.
- **WM:** `zeldaret/st` `libs/nitro/include/nitro/wm.h` (CC0) and `pret/pokediamond`
  `arm9/lib/NitroSDK` (`WM_ks.c`) give call shapes; `WM_StepDataSharing` itself is a DSi-era state
  machine and is already 11 words away.
- **MSL libc:** `pret/pokediamond` `arm9/lib/MSL_C` is the best public behavioural source for
  `__wpformatter`, `func_02007638`, `func_02006f28` and the `b_printf` cluster. Different SDK
  vintage — use it to recover loops and fields, not to expect identical bytes.
- **Game logic:** `camthesaxman/zeldaalttp` (GBA Four Swords disassembly) is useful for naming and
  behaviour of screens, map, item selection and deck logic; it is not a codegen donor.
- **Sprite / OAM:** ST/PH NNS headers plus the already-matched `NNS_G2dApplyOamManagerToHW`
  (knowledge #109) are the model for the `regiona19` cluster.

## Suggested order

1. Finish the ≤12-word drafts: `Deck_Pick`, `func_020b9d58`, `func_020ad528`, `beginText`,
   `Mode2_StageRecordLoad`, `Mm5_ScreenBringUp`, `Ent_Place`, `WM_StepDataSharing`, `runEnts`,
   `func_020779b8`, `ObjTextCanvas`.
2. Then `fillInterior`, `vf02`, `Screen3_Update`, `Msg_Update` — each has a single named blocker.
3. Batch `func_0208faf4` + `func_0208fca8` (same Cursor/Encoding domain).
4. Leave the 18 `Cls_02124a04_vf*` thunks for last: they are 16-byte tail-call veneers and already
   match as assembly; C adds little semantic value.
5. Keep the 114 `asm` functions separate from this list: they already match; they are a semantic
   cleanup queue, not a matching queue.

## Caveats

- Drafts under `build/agents/near/` predate the current tree and can be stale. Always run
  `make proof` and `make unit-sizes` before promoting one.
- The 25 units currently flagged by `make unit-sizes` are a different set: those are C rewrites whose
  `.text` no longer matches the ROM extent. Do not mix them with the open-function queue.
