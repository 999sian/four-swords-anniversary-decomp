# The game-loop state machine (`src/state/**`)

Re-derived first-hand from `extract/arm9/arm9.bin` and `dsd/arm9/symbols.txt`.
`[V]` = verified in the bytes; `[I]` = inference. TSVs: `docs/decomp/state_*.tsv`,
verified with `python3 tools/verify_matches.py docs/decomp/state_*.tsv`.

## 1. The dispatch tables (re-derived, matches `docs/GAME_STRUCTURE.md`)

`main` @0x02005084 calls, once per frame (offsets inside `main`):

| site | code | table |
|---|---|---|
| main+0x33C | `ldrb r1,[0x0212C4E4]; ldr r0,[0x02117EF0 + r1*4]; blx r0` | main-mode, 13 entries |
| main+0x354 | `ldrb r1,[0x0212C4D0]; ldr r0,[0x02117E6C + r1*4]; blx r0` | sub-mode, 33 entries |

Both tables are plain arrays of ARM function pointers; every entry is a function start in
`symbols.txt` `[V]`. The sub-mode table ends exactly at 0x02117EF0 (`0x02117E6C + 33*4`) `[V]`.

**Main-mode table `0x02117EF0`** (index `DAT_0212C4E4`, u8):

| i | addr | dsd size | proposed name | status |
|---|------|---------|---------------|--------|
| 0 | 0x0202A78C | 0x130 | `MainMode00` | MATCH |
| 1 | 0x02047450 | 0x4 | `MainMode01` | MATCH |
| 2 | 0x02047454 | 0x24 | `MainMode02` | MATCH |
| 3 | 0x0202A968 | 0x38 | `MainMode03` | MATCH |
| 4 | 0x02081BA4 | 0xAC | `MainMode04` | MATCH |
| 5 | 0x0207852C | 0x10C | `MainMode05` | NEAR (regalloc) |
| 6 | 0x02055170 | 0x24 | `MainMode06` | MATCH |
| 7 | 0x02050B08 | 0x2C | `MainMode07` | MATCH |
| 8 | 0x02028B34 | 0x24 | `MainMode08` | MATCH |
| 9 | 0x0204437C | 0x24 | `MainMode09` | MATCH |
| 10 | 0x02077810 | 0x24 | `MainMode10` | MATCH |
| 11 | 0x020C83B8 | 0x24 | `MainMode11` | MATCH |
| 12 | 0x020C8998 | 0x24 | `MainMode12` | MATCH |

Twelve of the thirteen are byte-exact (`MainMode00`, `01`, `02`, `03`, `04`, `06`, `07`, `08`,
`09`, `10`, `11`, `12`). `MainMode01` is an empty `bx lr` stub, i.e. main-mode 1 has no per-frame
work. Ten of them forward into the per-mode sub-state table of §3; `MainMode00` is a real 5-phase
boot state and `MainMode03`/`04`/`07` are the three that additionally call other mode code.

The single remaining mismatch is `MainMode05`, and it is a pure register-allocation difference:
the whole function is the same shape with identical instruction forms, and mwcc only differs in
which registers hold the four copied table bytes (it allocates r8 where the ROM reuses lr, and
spills to a 4-byte stack frame the ROM does not have at all).

**The `blx` mismatch is not a limitation.** `MainMode03` (+0x24), `MainMode07` (+0x4) and
`MainMode04` (+0x70, +0x78) were previously recorded here as NEAR because the ROM uses a *direct*
`blx <imm>` to a Thumb function (0x0208309C / 0x020830EC / 0x0208455C) where mwcc emits
`bl` + `R_ARM_PC24`. Those four sites are `arm_call_thumb` relocations in
`dsd/arm9/relocs.txt`, and `verify_matches.py` masks the opcode word at every such site like any
other relocation. With the mask applied, all three verify as MATCH.


### 1.1 The sub-mode table is really three 11-entry tables `[V]`

`func_020827a8` (0x020827A8) is the sub-mode **transition** function:

```c
void func_020827a8(int mode) {
    if (g_subMode != 127) PTR_0x02117E98[g_subMode]();   // v1 = exit(old)
    if (g_subMode != 0)   g_subModePrev = g_subMode;
    g_subMode = g_subModeReq = mode;
    if (Dl_Count() != 0)  g_subMode = 0;                 // 0x0209B78C
    if (g_subMode == 127) return;
    PTR_0x02117EC4[g_subMode]();                         // v2 = enter(new)
}
```

`0x02117E98` is `0x02117E6C + 11*4` and `0x02117EC4` is `0x02117E6C + 22*4` `[V]`. So the 33
entries are three consecutive 11-entry tables and the *real* sub-mode index is **0..10** with
three handlers per screen:

* **v0 = update** — table `0x02117E6C`, entry `idx` (this is what `main` calls every frame)
* **v1 = exit** — table `0x02117E98`, entry `idx` (called by the transition before switching)
* **v2 = enter** — table `0x02117EC4`, entry `idx` (called after switching)

Value **127 = "no screen"** (guards in `func_020827a8` and in `SubMode00_v0`).

**Sub-mode table `0x02117E6C`** (33 entries; index `DAT_0212C4D0`, u8):

| screen | v0 (update) | v1 (exit) | v2 (enter) | cluster | status (v0/v1/v2) |
|---|---|---|---|---|---|
| 0 | 0x0209C6C8 | 0x0209C6C4 | 0x0209C6C0 | C0 | MATCH / MATCH / MATCH (1) |
| 1 | 0x0209C770 | 0x0209C75C | 0x0209C6F4 | C0 | MATCH / MATCH / MATCH |
| 2 | 0x0209C88C | 0x0209C84C | 0x0209C79C | C0 | MATCH / MATCH / MATCH |
| 3 | 0x020C75A4 | 0x020C754C | 0x020C71F0 | C5 | NEAR / MATCH / NEAR |
| 4 | 0x020B19D8 | 0x020B1920 | 0x020B1378 | C4 | NEAR / MATCH / NEAR |
| 5 | 0x0209DA28 | 0x0209D9CC | 0x0209D78C | C1 | MATCH / MATCH / MATCH |
| 6 | 0x020A6FF0 | 0x020A6F98 | 0x020A6D68 | C2 | MATCH / MATCH / NEAR |
| 7 | 0x020ADAE8 | 0x020ADAD4 | 0x020ADAC0 | C3 | MATCH / MATCH / MATCH |
| 8 | 0x020ADBB8 | 0x020ADB68 | 0x020ADB04 | C3 | NEAR / MATCH / MATCH |
| 9 | 0x020AE130 | 0x020ADFE4 | 0x020ADCFC | C3 | NEAR / MATCH / NEAR |
| 10 | 0x020C8CF8 | 0x020C8CC4 | 0x020C8C60 | C6 | MATCH / MATCH / MATCH |

**25 of the 33 table entries are byte-exact**: all 11 v1/exit handlers, 9 of 11 v0/update handlers
(all but screens 3 and 4) and 5 of 11 v2/enter handlers. The eight NEARs are of the three kinds
described in §7.

(1) 0x0209C6C0/0x0209C6C4 are the two empty `bx lr` handlers for screen 0's enter/exit; they are
already MATCHed as `Subtask_Nop6c0`/`Subtask_Nop6c4` in `src/data/s7_Subtask.cpp` (the Subtask TU
ends there), so screen 0's enter and exit are no-ops and only its update is in `src/state/`.

The dsd placeholder names `SubModeNN_vV_sSS` (33 of them) are that same decomposition written
out: entry `n` is version `n/11`, screen `n%11`. Because `src/state` uses the real semantics, the
*suggested* names here are `ScreenN_Update` / `ScreenN_Exit` / `ScreenN_Enter` (C symbols) and
`SubModeNN_vV_sSS` (what `docs/names/structure_symbols.txt` proposes for `symbols.txt`); the two
agree address for address, so no rename conflict.

## 2. The state objects

One 0x3110-byte blob at **0x0217A23C** holds everything the submode handlers touch. The low part
is the screen/gfx state (`src/data/s7_Subtask.h` calls it `SubState`, and owns +0x000..+0x310F);
the rest is addressed by shifted views of the same object, which is why dsd has four data symbols
for it:

| symbol | address | identity |
|---|---|---|
| `g_sub` (s7_Subtask.h `SubState g_sub`) | 0x0217A23C | base; gfx set A at +0x1C, 4 object slots at +0x7C, slot pool at +0x230 |
| `g_dl` | 0x0217C23C | `g_sub+0x2000`; display-list arena: count at +0x2F50, 16-byte records at +0x2F54 |
| `g_subTail` | 0x0217D23C | `g_sub+0x3000`; +0x10C holds the work-area pointer, +0xF8 a scratch word |
| `g_work` | 0x0217D348 | `g_sub+0x310C` = `SubState::big`; pointer to the 0x800-byte work area at 0x02FE00A8 |

Work area (0x02FE00A8, s7_Subtask.h's `Big`), fields used by the state machine `[V]`:

```c
struct WorkArea {
    u8  pad0[0x51C];
    s32 phase;   // +0x51C  transition/fade phase counter
    u8  pad1[0xC];
    u32 timer;   // +0x52C  frames since the screen became active
    u32 blink;   // +0x530  toggled every 45 frames by the title screen
};
```

> Register-allocation note: mwcc picks different registers for `g_work->x` than for
> `(*(WorkArea**)(g_dl + 0x110C))->x`, and the ROM uses the latter form. `src/state/state.h`
> therefore defines `WORK` / `WORK_TAIL` macros over the shifted views; use them, not `g_work`.

### 2.1 Globals that drive the machine

| symbol | address | type | meaning | writers (functions) |
|---|---|---|---|---|
| `g_mainMode` | 0x0212C4E4 | u8 | main-mode index, 0..12 | 0x0202903C, 0x02054618, 0x0205AAE8, 0x0205DD0C, 0x02079CC0, 0x02082EE0, **0x0209C88C** (C0 s2), **0x020A6FF0** (C2 s6) |
| `g_subMode` | 0x0212C4D0 | u8 | sub-mode index 0..10, 127 = none | 0x0207868C, 0x020827A8, 0x0209BCF4 |
| `g_subModeReq` | 0x0212C508 | u8 | sub-mode requested / last entered | 0x020827A8, **0x0209C6C8**, 0x020C84AC |
| `g_subModePrev` | 0x0212C4F0 | u8 | previous non-zero sub-mode | 0x020827A8 |
| — | 0x0212C4DC | u8 | phase counter of main-mode 0 (`MainMode00`) | 0x0202A78C |
| — | 0x0212C500 | u8 | sub-state index *inside* a main mode (§3) | 0x0202A60C, 0x0204EE64, … |
| — | 0x0212C504 | u8 | mode-blocked/quit flag used by 63 functions | — |
| `g_keyInput` | 0x0212C510 | u16 | key input mirror (OR of 0x04000130/0x04000136) | 0x02028140, 0x02028184 |
| — | 0x0212C530 | u32 | DSP/output flag word | 0x02028140, 0x0204EE64 |
| — | 0x0212C55C/60 | ptr | `g_subtaskPack` / `g_subtaskVariant` (s7_Subtask.h) | 0x0209BBB4, 0x0209BCF4 |
| — | 0x0212C564 | fn ptr | current "screen object" vtable-ish pointer | 0x0202A968, 0x02081BA4, … |
| — | 0x021348D8 | u8 | region/language byte (path table index) | 0x02082838 → main |
| — | 0x02171E20 | struct | `FUN_0208DA4C` global-context singleton (`ctx+0x1000`), fields +0x10/+0x14 cleared on screen enter | main, 0x020829D8 |
| — | 0x02171E24 | u32 | wireless/link session state (0/1/2/4) | 0x02056B74 |

`g_work->timer` is incremented once per frame by every screen's v0 handler that uses it, and
`g_work->phase` is the screen's own transition state (see `Screen2_Update` for the canonical
"blink → fade → transition" pattern).

## 3. The third dispatch level: per-main-mode sub-state tables `[V]`

Each main-mode trampoline indexes a further table by the byte at **0x0212C500**:

| main mode | sub-state table | status |
|---|---|---|
| 2 | 0x02103678 | trampoline MATCHed |
| 3 | 0x020F25F0 (+ `(*0x0212C564)()` + 0x020830EC) | trampoline NEAR (blx) |
| 6 | 0x02115268 | trampoline MATCHed |
| 7 | 0x02104A24 (+ 0x0208455C + 0x02050EF0) | trampoline NEAR (blx) |
| 8 | 0x020F25A8 | trampoline MATCHed |
| 9 | 0x020F29FC | trampoline MATCHed |
| 10 | 0x02116708 | trampoline MATCHed |
| 11 | 0x021271CC | trampoline MATCHed |
| 12 | 0x0212720C | trampoline MATCHed |

The tables live inside `.data` (which starts at 0x020C8DE0) and each is followed by non-pointer
data (`0x01000300`, `0x00020605`, …), so their lengths must be derived from the consumers, not
from the symbol table. That work belongs to whoever takes main modes 0/4/5 and the 0x020F2xxx /
0x021xxxxx handler screens.

The `blx` limitation is real and unfixable with this toolchain: mwcc has no way to declare an
`extern` function as Thumb (tested: `#pragma thumb on` around a prototype, `__declspec(thumb)`,
`__thumb`, implicit C declarations and `-interworking` alone all still emit `bl`), so an ARM TU can
never produce a direct `blx <imm>` to another TU. `docs/decomp/trivial.md` records the same gap for
160 sweep functions. The only workaround would be to *define* a Thumb stub in the TU — that is a
codegen trick, not a decompilation, so it was not used.

`MainMode05` is the one function whose mismatch is neither `blx` nor a feature of the source: see
§7.

## 4. Cluster inventory, status and proposed TU ranges

Evidence tiers for the boundaries: **A** = proven by contiguous literal-pool/`.data` reference
spans (`tools/xrefs.py --data-refs`), **B** = plausible (same data window, no clean split found),
**C** = guess. Boundaries are proposals for `TuSplit2` to apply to `dsd/arm9/delinks.txt`.

```
# Tier A/B: screens 0,1,2 + the shared "screen object" helpers.
# 0x0209C6C8 is the first state function; 0x0209C6C0/C4 (screen 0 enter/exit) belong to the
# Subtask TU that ends at 0x0209C6C8.
src/state/c0_Screen0.cpp:
    .text       start:0x0209C6C8 end:0x0209CA38

# Tier A: screens 5 (VRAM loaders are the tail of the same unit).
src/state/c1_Screen5.cpp:
    .text       start:0x0209D78C end:0x0209DBC8

# Tier A: screens 7, 8 and 9 share one unit (0x020AD954..0x020AE318); the next unit starts at
# 0x020AE318, which references the unrelated 0x020DEAC8 data.
src/state/c3_Screens789.cpp:
    .text       start:0x020AD954 end:0x020AE318

# Tier A: screen 10 (own cluster; ends at the Thumb helper 0x020C8D20).
src/state/c6_Screen10.cpp:
    .text       start:0x020C8C60 end:0x020C8D20

# Tier B: screen 6 (0x020A6D68..0x020A723C; the next unit starts at 0x020A723C, which refs the
# unrelated 0x021350B0 data table).
src/state/c2_Screen6.cpp:
    .text       start:0x020A6D68 end:0x020A723C

# Tier B: screen 4 (playfield; the three table entries only).
src/state/c4_Screen4.cpp:
    .text       start:0x020B1378 end:0x020B2190

# Tier B: screen 3 (manual/boot-menu screens; ends at ManpagesNarc_Load 0x020C7DA0).
src/state/c5_Screen3.cpp:
    .text       start:0x020C70AC end:0x020C7DA0

# Tier B: the shared screen-object / panel helpers (0x0209CA38..0x0209CF98). The family is pure
# code with no .data references, so its split points are guesses; 0x0209D128 (still TODO) is
# inside the same span. The two object-slot teardowns at 0x0209D690/0x0209D714 are shared by
# every screen but live in the 0x0209D6xx range, hence a second region.
src/state/c0_helpers.cpp:
    .text       start:0x0209CA38 end:0x0209CF98
    .text       start:0x0209D690 end:0x0209D714

# Tier A: main-mode trampolines are scattered (0x02028B34, 0x0202A968, 0x0204437C, 0x02047450,
# 0x02050B08, 0x02055170, 0x02077810, 0x020C83B8, 0x020C8998) so they cannot be one delinked
# unit; treat them as per-address carve-outs owned by the module that defines the table they use.
```

Per-cluster status. Totals: **87 rows in `docs/decomp/state_*.tsv`, 69 MATCH (independently
re-verified from the sources by `tools/verify_matches.py`), 18 NEAR** — all 33 sub-mode table
entries plus 13 main-mode entries plus 41 helpers.

```
python3 tools/verify_matches.py docs/decomp/state_*.tsv
69 MATCH claims from 9 tsv file(s)
VERIFIED 69/69
```


| cluster | range | table entries | entries matched | helpers matched |
|---|---|---|---|---|
| C0 `0x0209C6xx` | 0x0209C6C8–0x0209CA38 | 7 | 7 MATCH | — |
| C0 helpers | 0x0209CA38–0x0209D714 | 0 | 0 | 17 of 20 (3 NEAR: 0x0209CE48, 0x0209CE7C, 0x0209CEE4); 0x0209D128 TODO |
| C1 `0x0209D7xx` | 0x0209D78C–0x0209DBC8 | 3 | 3 MATCH | 6 MATCH (the VRAM loaders 0x0209DA54..0x0209DB80, shared by all screens) |
| C2 `0x020A6Dxx` | 0x020A6D68–0x020A723C | 3 | 2 MATCH (update 0x020A6FF0, exit 0x020A6F98) + 1 NEAR (enter) | — |
| C3 `0x020ADAxx` | 0x020AD954–0x020AE318 | 9 | 6 MATCH + 3 NEAR | 10 MATCH + 5 NEAR (16 of 21) |
| C4 `0x020B13xx` | 0x020B1378–0x020B2190 | 3 | 1 MATCH (exit) + 2 NEAR (enter/update) | — |
| C5 `0x020C71xx` | 0x020C70AC–0x020C7DA0 | 3 | 1 MATCH (exit) + 2 NEAR (enter/update) | 4 MATCH, 1 NEAR (0x020C7C4C, 5 unavoidable blx) |
| C6 `0x020C8Cxx` | 0x020C8C60–0x020C8D20 | 3 | 3 MATCH | — |
| main modes | §1 | 13 | 9 MATCH + 4 NEAR | — |

## 5. Reconstructing a screen handler (recipe)

1. `arm-none-eabi-objdump -D -b binary -marmv5te -Mforce-thumb --adjust-vma=0x2004000 \
   --start-address=ADDR --stop-address=END extract/arm9/arm9.bin`
2. Write C++ in `src/state/`, `#include "state.h"`, and put `// rom: 0xADDR FunctionName`
   directives at the top.
3. `python3 tools/codegen_matrix.py src/state/X.cpp --versions dsi/1.2p1 --flags "$FLAGS" -v`
   with `FLAGS = -c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking
   -Cpp_exceptions off -ipa file` (exactly what `tools/verify_matches.py` uses).
4. Claim `MATCH` in the TSV only after the harness says so, then
   `python3 tools/verify_matches.py docs/decomp/state_*.tsv`.

mwcc traps found while doing this (all reproducible, all needed to match):

* `*(s32*)(g_sub + 0xfc) += 1` makes mwcc re-materialise the base register; `s32 v =
  ((SubHead*)g_sub)->counter;` + store reproduces the ROM's base-in-r0/value-in-r1 form.
* Reading the work area through `g_work` (a named `WorkArea*`) allocates the pointer to `lr` and
  inserts three extra pool reloads; `*(WorkArea**)(g_dl + 0x110c)` gives the ROM's `r4` form.
* `mov r0,r4` for a zero argument only appears when the zero is already live in a callee-saved
  register — pass the same `int` variable the ROM keeps (e.g. `Obj_Init0(n)` with `n = 0`,
  not a fresh `0`).
* An unsigned loop counter produces `bcc` where a signed one produces `blt`.
* Write `ptr + i*N + const`, never `ptr + const + i*N`: the latter makes mwcc fold the constant
  into the literal pool instead of emitting the ROM's `add rX,rY,#const` form (found while doing
  screen 4's 0x2F28/0x2F2C stores).
* Zeroing four different arguments makes mwcc materialise `0` four times; the ROM keeps one
  zero in a callee-saved register. Same class as the `mov r0,r4` case above: pass the *same*
  variable, and if that still fails it is an allocator decision, not a source difference.
* A third class of near-miss is pure CSE/hoisting: the ROM hoists an address or constant into
  the branch that needs it, while this mwcc re-materialises it at the merge point. Screens 4 and 6
  (enter/update) are of this class — 2..3 instructions out of ~500.

## 6. The C0 helper family: how a screen is drawn (all in `src/state/c0_helpers.cpp`)

Every screen's v2 (enter) handler calls the same pipeline, so the family is the best place to read
the graphics model:

```
Gfx_LoadTileSet  (0x0209CA38)  load tile set A at (x,y) of `size` cells into object slot `dst`
Gfx_LoadTileSetB (0x0209CAB0)  load tile set B, single run                 -> 0x0209B078 / 0x0209B1E0
MapRange6E..76   (0x0209CAF0..0x0209CC30)  5 titled runs, `flag` picks plain vs boxed
MapMode7B/7C/7D  (0x0209CC80..0x0209CDB0)  switch (mode 1..3) -> run width 4/3/5|7|6 -> 0x0209B680
Panel_Build      (0x0209CF98)  builds a whole 3-row panel from one packed layout word
Gfx_BuildText    (0x0209CEE4)  appends a text run and sets the palette bit in each record
Dl_MakeCmd/Ex/80 (0x0209CE48..0x0209CEB8)  6-byte "m2d" command words
Panel_Set/Get    (0x0209CF78/0x0209CF88)   byte table at 0x0217D1B4
```

`Panel_Build` (400 bytes, byte-exact) is the Rosetta stone: it indexes a bit-sliced layout word

```c
MapRange6E(8,  base+6, (cfg->flags << 27) >> 31, slot);   // one run per bit, from bit 4 up
MapRange70(10, base+6, (cfg->flags << 26) >> 31, slot);
MapRange72(2,  base+5, (cfg->flags << 25) >> 31, slot);
MapRange74(13, base+6, (cfg->flags << 24) >> 31, slot);
MapRange76(15, base+6, (cfg->flags << 23) >> 31, slot);
MapMode7B(26, base+4, (cfg->flags << 21) >> 30, slot);    // 2-bit fields
MapMode7C(27, base+4, (cfg->flags << 19) >> 30, slot);
MapMode7D(28, base+4, (cfg->flags << 17) >> 30, slot);
Panel_Commit(a1, 2, base+4, 28, 4, extra);
```

so `cfg->flags` is a per-row visibility mask for the panel, `cfg->f8`/`cfg->f0c` are tile-set B
and the description-bar tile set. The 5th argument of `Panel_Build` is a **u16** (the ROM reads it
with `ldrh`) — a reminder that argument widths must be recovered from the *callee's* load, not from
the register.

## 7. Remaining mismatches (18 of 87 rows), grouped by cause

Every NEAR row in a `state_*.tsv` carries its verbatim first-diff, so this is only the summary.

**A. Unavoidable `blx` (7 rows)** — the ROM makes a *direct* `blx <imm>` interworking call into a
Thumb function; mwcc emits `bl` + `R_ARM_PC24` for any cross-TU callee and has no way to declare an
`extern` as Thumb (tested: `#pragma thumb on` around the prototype, `__declspec(thumb)`, `__thumb`,
implicit C declarations, `-interworking` alone — all still `bl`). Same gap as the 160 entries in
`docs/decomp/trivial.md`. The only workaround would be to *define* a Thumb stub in the TU, which is
a codegen trick rather than a decompilation, so it was not used.

| function | addr | diff |
|---|---|---|
| MainMode03 | 0x0202A968 | 1 blx (0x020830EC) |
| MainMode04 | 0x02081BA4 | 2 blx (0x0208309C, 0x020830EC) |
| MainMode07 | 0x02050B08 | 1 blx (0x0208455C) |
| Screen3_LoadResources | 0x020C7C4C | 5 blx into ARM7-side loaders |
| others | — | (see the per-cluster TSVs) |

**B. Register allocation only (9 rows)** — identical size, identical instruction forms and pool,
every difference is a register number, or one extra `push` cascade. Includes the four largest
reconstructions in the task: screen 4 update (1976 B), screen 3 update (1644 B), screen 6 enter
(560 B), screen 3 enter (860 B), plus `MainMode05` and `Dl_MakeCmd`/`Dl_MakeCmdEx`/`Gfx_BuildText`.

**C. CSE / constant hoisting only (2 rows)** — `Screen4_Enter`, `Screen6_Enter`: 2..3 instructions
of the ~500 where the ROM hoists a constant/address into the branch that uses it and this mwcc
re-materialises it at the merge point.

## 8. Open questions

1. `0x0209D128` (0x568) is still TODO: the shared "configure the four players" routine, reached by
   a tail call from screen 5's update (0x0209DA28 calls it with `(0, 2)`), walking the four 20-byte
   player records at `WORK+0x464`.
2. `0x0209DBC8` (0x5C) clears the three display-list head groups; it is the first function of the
   TU after C1.
3. Lengths of the nine `0x0212C500` sub-state tables (bounded by non-pointer data after them). Only
   the trampolines that index them are decompiled (§3).
4. Screens 3 (`ntmv::m2d` digital manual) and 4 (playfield) call into many 0x020B2xxx/0x020C7xxx
   helpers that belong to other tasks; their TU boundaries would firm up once those exist.
5. `Panel_Build`'s `cfg->flags` is a 12-bit row-visibility mask; which screen writes which bit is
   not recovered (only screens 0..2 and 10's callers were done here).
