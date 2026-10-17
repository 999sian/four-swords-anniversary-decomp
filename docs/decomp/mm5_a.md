# Main-mode 5 — slice A (`0x020783D8`..`0x02078878`)

Source: `src/mm5/a_icon.cpp` · claims: `docs/decomp/mm5_a.tsv` · names: `docs/decomp/mm5_a_names.tsv`

## Result

```
python3 tools/codegen_matrix.py src/mm5/a_icon.cpp --versions dsi/1.2p1 \
  --flags "-c -O4,p -enum int -char signed -str noreuse -proc arm946e \
           -interworking -Cpp_exceptions off -ipa file" -v
  MATCH    dsi/1.2p1   FileIcon_Create     @0x020783d8
  MATCH    dsi/1.2p1   FileIcon_LoadPalette @0x020784d8
  MATCH    dsi/1.2p1   FileIcon_WriteBgCtrl @0x02078638
  MISMATCH dsi/1.2p1   Mm5_PhaseStep        @0x0207868c
  MISMATCH dsi/1.2p1   Mm5_ScreenBringUp    @0x02078878

python3 tools/verify_matches.py docs/decomp/mm5_a.tsv
  3 MATCH claims from 1 tsv file(s)
  VERIFIED 3/3
  --- 3 unique addresses verified
  --- verified per source
       3 src/mm5/a_icon.cpp
```

**3 MATCH / 2 NEAR.** 0 failed addresses. All five tsv `size` values cross-checked against `dsd/arm9/symbols.txt`. The source compiles standalone with the pinned flags.

## The region

This is the head of main mode 5 (file select / player-name entry), not the `src/state` sub-mode
cluster. `MainMode05` @`0x0207852C` (owned elsewhere) dispatches through the handler table at
`0x02116728` indexed by the byte at `0x0212C500`. The five functions here are the ones that table
reaches at the low sub-state indices, plus the screen-bring-up they share.

Dispatch shape recovered:

* `0x020783D8` — the icon-object constructor, called from the sub-state handlers.
* `0x020784D8` — its palette upload, also reached from the handler table.
* `0x02078638` — writes a BG control record for a file slot. `d_phase.cpp` calls it as
  `func_02078638(v, 0x2000)` with `v` = `0x1C4` / `0x1C5` / `0x1C8`.
* `0x0207868C` — the top-level phase driver, a `switch` on the byte at `0x0212C4DC`
  (0 = intro/setup, 1 = advance one step, 2 = per-file scan + countdown).
* `0x02078878` — screen bring-up, guarded by the byte at `0x0212C5AC`.

## Data layout recovered

| address | layout |
|---|---|
| `0x0216F020` | `u16[22][32]`, 0x800 bytes. Zeroed by `0x020783D8`; `0x020784D8` uploads rows 4..21, columns 1..30 to `0x06000000`. |
| `0x02116720` | `+0x6C` u32 base pointer, `+0x78` u32, `+0x7C` u16 (`0x1091`), `+0x7E` u8 (23), `+0xA0` `GetGlobalContext()+0x1BC` |
| `0x0211678C` | the u32 slot pointer handed to `func_020A1A30` |
| `0x021349C0` | `+0x00` u16 table index, `+0x04` u16 timer, `+0x06` u16 step, `+0x0A` u8 flag, `+0x0B` u8 id, `+0x20` **u32**, `+0x26` u16 |
| `0x0212C648` | `+0x20` s16 cursor, `+0x22` s16 smoothed cursor |
| `0x0212C75C` | sparse mirror of the hardware BG registers (see below) |
| `0x0212C9A8` | name-entry state: `+0x3C` u32, 0x34-stride records whose `+0xA4` u32 is tested against 1 |
| `0x0212C7C8` | per-file records, 8-byte stride; `g_fileRecords[0]` is the file count |
| `0x0212C7F0` | per-file flag words, 8-byte stride; bit `0x1000` is the "has a name" flag |
| `0x02171D58` | UI/widget block: `+0x00` u8, `+0x01`/`+0x02` u8, `+0x08`/`+0x0C`/`+0x10`/`+0x14`/`+0x18`/`+0x1C` u32 |

`0x0212C75C` is the one that cost the most to get right. It is **not** a plain `vu16` mirror:

* the fields at `+0x16 / +0x18 / +0x22 / +0x24 / +0x2E / +0x30` are **unsigned** — the read-back
  uses `ldrh`, and `DISP_24 = DISP_30; DISP_18 = DISP_30;` CSEs into a *single* `ldrh` feeding two
  `strh`, which is exactly what the ROM does;
* only `0x0212C648+0x20/+0x22` are **signed** (`ldrsh`);
* they must be **non-volatile**. Declaring them `volatile` is what a first reading suggests, and it
  is wrong: mwcc then honours the language-level no-elimination rule and re-issues the read-back
  three times, which costs an instruction and a register.

`0x021349C0+0x20` is a 32-bit field (`str r2,[r4,#32]`, value 8), not a u16 as the first pass
assumed; `strh` there is a one-word error.

## mwcc traps hit

1. **Address constants typed as pointers.** `mm5.h` declares `0x0216F020`, `0x02171D58`,
   `0x021349C0`, `0x0212C9A8` and friends as `u8*` / `u32*`. The ROM uses the address itself
   (`ldr rX,=0x0216F020` and then index it), so reading them as pointer *variables* produces an
   extra `ldr` and, in the palette loop, a different strength reduction entirely. I declared
   array-typed externs (`MM5_PAL[]`, `MM5_UI[]`, …) following the convention already set by
   `c_Update.cpp`. **The `mm5.h` types for this group are wrong and should be changed to arrays
   by the header's owner.** `0x0211678C` is the exception: there the *value* is passed as a pointer,
   so `u8*` is right.
2. **`(u16)arg0` truncation.** `0x020783D8` emits `lsl r1,r8,#16 ; lsr r1,r1,#16`. That only appears
   if the parameter is `int` and the call site casts to `u16`; declaring the parameter `u16`
   suppresses the mask and the frame comes out one word off.
3. **Volatile display shadow** — see above; `volatile` is the opposite of the fix here.
4. **Non-volatile palette destination.** `vu16 *dst` lets mwcc fold `0x06000000` into the row base
   and emit one instruction fewer (76/80 bytes instead of 84). A plain `u16 *` gives the ROM's
   separate `r*32` induction term and the correct prologue.
5. **`func_020280D0` / `func_02028FE8` are called with no argument set** — the ROM relies on `r0`
   still holding the phase byte from the switch. `mm5.h` declares them `void`, but their results
   are tested, so they are declared `int(void)` locally.
6. **Literal reuse.** `0x0207868C` case 0 keeps `20` in `r7` and derives the timer with
   `sub r0,r7,#21`; writing `= 20 - 21` (rather than `= -1`) is what produces that. Same shape in
   `0x02078878`, where `-96` comes from `rsb r0,r0,#0` on the live `96`.

7. **The 4-byte slot at the bottom of a frame is an out-parameter, not padding.** `0x02078638`
   reserves `sp+0..sp+3`, never writes it, and passes `sp+0` to the callee as an out-parameter while
   the 12-byte record sits at `sp+4`. Declaring a spare local and *not* taking its address gets it
   deleted by mwcc; the address must be taken **and** the local declared before the record so it is
   allocated first. This is the general form of "the frame is bigger than the data".
8. **A callee can take more arguments than the header says, and one can be a previous call's
   return value.** `0x02016528` is declared `void*(void*)` in `mm5.h`, but the ROM does
   `ldr r1,[sp,#8]; bl 0x02016528` — the value is in **r1**, i.e. the *second* argument, and r0 is
   the return of the preceding `0x0208DDE0` call passed straight through. Writing the two calls
   nested reproduces it exactly. Whenever a value lands in a register the header's prototype says
   should be empty, count the ROM's argument registers before assuming a register-allocation bug.
9. **`0x0212C564` must be a function pointer.** Reading it as the `void*` that `mm5.h` declares and
   casting through `(*(void(**)())g_0212C564)()` costs an extra `ldr`; declaring it
   `void (*)(void)` matches.

## Honest gaps

* **`0x02078638` — one unresolved 4-byte slot.** Size (84) and every instruction match; the 12-byte
  aggregate simply sits at `sp+0` instead of `sp+4`. The ROM has a 4-byte never-written slot at the
  bottom of the frame and passes `sp+0` as the struct pointer. Rejected spellings are listed in the
  tsv note; none produced a 16-byte frame with the aggregate at `+4` while keeping 3 zero stores.
* **`0x0207868C` — one word short.** Case 2 now matches the ROM instruction for instruction apart
  from two register swaps at the tail. The residue is case 0 (the ROM sinks the `0x0212C4DC` store
  past the three `0x02171D58` zero stores) and the ROM's literal pool holding `0x0212C9A8` twice
  where mine shares one slot — that is where the missing word goes. Both source orderings tried.
* **`0x02078878` — register-choice tie.** Prologue register set and size both match. Strictly
  measured and unmasked, 63 of 134 words are byte-identical; every other difference is register
  choice or pool placement, never instruction selection. The constant-temp registers and the
  position of the three `0x02171D58` zero stores differ.
  Per the §13c triage this is allocation ordering, not a frame or a cast problem.

## Provenance of the numbers in this report

- MATCH/NEAR status: `tools/verify_matches.py docs/decomp/mm5_a.tsv` and
  `tools/codegen_matrix.py`, both repo tools, both re-runnable.
- Structural claims (field offsets, store order, callee arities): `tools/cluster.py`
  objdump of the ROM, read directly.
- The **strict unmasked word counts** (63 of 134 for `0x02078878`) are the one figure
  produced by a non-repo instrument: `build/scratch/m5a/m5a_strict.py`, which compiles
  this source with the pinned flags and compares `body[i] == rom[i]` with **no**
  relocation masking, reporting identical words and identical code words separately.
  It is a private scratch script, so treat that number as needing re-derivation if the
  harness is lost; the masked figures come from the repo tools and stand on their own.

One correction to the brief I was given: the palette loop is **18 rows × 30 columns**
(`r` = 4..21, `i` = 1..30, bounds `cmp #22` / `cmp #31` both exclusive), not 18 × 31.
