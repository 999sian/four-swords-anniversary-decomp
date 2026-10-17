# Game-state dispatch tables (`src/state/**`)

Re-derived first-hand from `extract/arm9/arm9.bin`; every address below was read out of the
ROM bytes, not copied from a previous document. `[V]` = verified in the bytes, `[I]` = inference.
Full prose lives in [`state.md`](state.md); this file is the **table layout** and the per-function
claim index. TSVs: `docs/decomp/state_*.tsv`, verified with
`python3 tools/verify_matches.py docs/decomp/state_*.tsv`.

## 1. Why the 13 main-mode handlers need 13 separate translation units

`main()` (0x02005084) dispatches once per frame through two tables. Both are plain arrays of
`u32` function pointers in the ARM9's `.data` region, indexed by a `u8` global:

| site in `main` | code | table | index |
|---|---|---|---|
| main+0x33C | `ldrb r1,[0x0212C4E4]; ldr r0,[0x02117EF0 + r1*4]; blx r0` | main-mode, 13 entries | `g_mainMode` @0x0212C4E4 |
| main+0x354 | `ldrb r1,[0x0212C4D0]; ldr r0,[0x02117E6C + r1*4]; blx r0` | sub-mode, 33 entries | `g_subMode` @0x0212C4D0 |

The 13 main-mode entries, read as `u32` from 0x02117EF0 `[V]`:

| i | handler | ROM address | dsd size | body | claim |
|---|---------|-------------|-----------|------|-------|
| 0 | `MainMode00` | 0x0202A78C | 0x130 | 5-phase boot screen, inline | MATCH |
| 1 | `MainMode01` | 0x02047450 | 0x4 | `bx lr` — no per-frame work | MATCH |
| 2 | `MainMode02` | 0x02047454 | 0x24 | trampoline | MATCH |
| 3 | `MainMode03` | 0x0202A968 | 0x38 | trampoline + 2 calls | MATCH |
| 4 | `MainMode04` | 0x02081BA4 | 0xAC | 5-way switch, inline | MATCH |
| 5 | `MainMode05` | 0x0207852C | 0x10C | name entry, inline | NEAR (regalloc) |
| 6 | `MainMode06` | 0x02055170 | 0x24 | trampoline | MATCH |
| 7 | `MainMode07` | 0x02050B08 | 0x2C | trampoline + 2 calls | MATCH |
| 8 | `MainMode08` | 0x02028B34 | 0x24 | trampoline | MATCH |
| 9 | `MainMode09` | 0x0204437C | 0x24 | trampoline | MATCH |
| 10 | `MainMode10` | 0x02077810 | 0x24 | trampoline | MATCH |
| 11 | `MainMode11` | 0x020C83B8 | 0x24 | trampoline | MATCH |
| 12 | `MainMode12` | 0x020C8998 | 0x24 | trampoline | MATCH |

The addresses span 0x0202A78C..0x020C8998 — about 664 KB with only 268 bytes of contiguous code
at any one place. **No single translation unit can hold more than one of them**, because
`dsd/arm9/delinks.txt` maps one `.text` range per unit and a unit's range must be contiguous.
`src/state/m_MainMode.cpp` therefore carries all 13 `// rom:` directives but they are *carve
markers*, not one link unit; the integrator carves each function into its own unit. That is why
this table is the primary artifact for this area and the .cpp is a scratchpad.

**Twelve of the thirteen are byte-exact.** The lone `NEAR` is `MainMode05`, and it is a pure
register-allocation difference (see §5).

### 1.1 Each mode's own sub-state table

Ten of the thirteen are one-line trampolines of the identical shape:

```c
void MainMode02(void) { g_tab03678[g_mode500](); }   // 0x02047454
```

i.e. `ldrb r1,[table]; ldr r0,[tab, r1, lsl #2]; blx r0`. The per-mode handler tables `[V]`:

| mode | table | source of the index |
|------|-------|---------------------|
| 2 | 0x02103678 | `*(u8*)0x0212C500` |
| 3 | 0x020F25F0 | `*(u8*)0x0212C500` |
| 4 | 0x02117E18 | `*(u8*)0x0212C500` |
| 5 | 0x02116728 | `*(u8*)0x0212C500` |
| 6 | 0x02115268 | `*(u8*)0x0212C500` |
| 7 | 0x02104A24 | `*(u8*)0x0212C500` |
| 8 | 0x020F25A8 | `*(u8*)0x0212C500` |
| 9 | 0x020F29FC | `*(u8*)0x0212C500` |
| 10 | 0x02116708 | `*(u8*)0x0212C500` |
| 11 | 0x021271CC | `*(u8*)0x0212C500` |
| 12 | 0x0212720C | `*(u8*)0x0212C500` |

`0x0212C500` is the main mode's own sub-state byte — the same value all of them read, which is
why `m_MainMode.cpp` declares it once as `g_mode500`.

## 2. The sub-mode table is three 11-entry blocks, strided `[V]`

The 33 sub-mode entries, read as `u32` from 0x02117E6C `[V]`. They are **not** 33 distinct
screens: they are three blocks of 11, so the real screen index is 0..10 and each screen has
three handlers, reached with a **stride of 11** rather than 3:

```
PTR_SubMode[screen]      = v0   per-frame update   (what main() actually calls)
PTR_SubMode[11 + screen] = v1   exit   } called by func_020827a8(mode) == the transition fn
PTR_SubMode[22 + screen] = v2   enter  }
```

The v1 block therefore begins at `0x02117E6C + 44 = 0x02117E98`, which is the literal
`func_020827a8` loads — independent confirmation of the stride `[V]`.

| screen | v0 (update) | v1 (exit) | v2 (enter) |
|--------|-------------|-----------|------------|
| 0 | 0x0209C6C8 | 0x0209C6C4 | 0x0209C6C0 |
| 1 | 0x0209C770 | 0x0209C75C | 0x0209C6F4 |
| 2 | 0x0209C88C | 0x0209C84C | 0x0209C79C |
| 3 | 0x020C75A4 | 0x020C754C | 0x020C71F0 |
| 4 | 0x020B19D8 | 0x020B1920 | 0x020B1378 |
| 5 | 0x0209DA28 | 0x0209D9CC | 0x0209D78C |
| 6 | 0x020A6FF0 | 0x020A6F98 | 0x020A6D68 |
| 7 | 0x020ADAE8 | 0x020ADAD4 | 0x020ADAC0 |
| 8 | 0x020ADBB8 | 0x020ADB68 | 0x020ADB04 |
| 9 | 0x020AE130 | 0x020ADFE4 | 0x020ADCFC |
| 10 | 0x020C8CF8 | 0x020C8CC4 | 0x020C8C60 |

Screens 0..2 are the 4-byte `bx lr` stubs — screen 0's three handlers are all no-ops, so those
modes do no per-frame work. Every other screen's v2 is a real enter routine and its v1 is a real
teardown.

This grouping is what the existing `SubModeNN_vK_sSS` names already encode, and it checks out
entry by entry: `SubMode28_v2_s06` is entry 28 = 22 + 6 = screen 6, v2 = 0x020A6D68, and
`SubMode17_v1_s06` is entry 17 = 11 + 6 = screen 6, v1 = 0x020A6F98. The mapping is used verbatim
throughout `docs/decomp/state_c*.tsv`.

`func_020827a8` (0x020827A8) is the transition function that invokes v1 then v2 `[V]`:

```c
void func_020827a8(int mode) {
    if (g_subMode != 127) PTR_0x02117E98[g_subMode]();   // v1 = exit(old)
    if (g_subMode != 0)   g_subModePrev = g_subMode;
    g_subMode = g_subModeReq = mode;
    if (Dl_Count() != 0)  g_subMode = 0;                 // 0x0209B78C
    ...
}
```

`g_subMode` is a `u8` at 0x0212C4D0 whose value 127 means "no active screen", and `127` is what
the `!= 127` guard above tests.


## 3. The state object is one 0x3110-byte blob

All 33 handlers operate on a single object at **0x0217A23C** `[V]`, reached through four dsd
symbols that are shifted views of the same allocation:

| symbol | address | offset in the blob | what it is |
|--------|---------|-------------------|------------|
| `g_sub` | 0x0217A23C | +0x0000 | screen/gfx state |
| `g_dl` | 0x0217C23C | +0x2000 | display-list arena (count @+0x2F50, records @+0x2F54) |
| `g_subTail` | 0x0217D23C | +0x3000 | screen-state tail (bgRot, unkE0..) |
| — | 0x0217D348 | +0x310C | `&g_work`, the 0x800-byte work area at 0x02FE00A8 |

`0x0217C23C + 0x2000 = 0x0217E23C`, and the blob ends at `0x0217A23C + 0x3110 = 0x0217D34C`, so
the work-area pointer at +0x310C is the blob's last dword `[V]`.

**Consequence for codegen:** the ROM loads these as *literals*, so a struct-typed symbol at
0x0217D23C reproduces mwcc's addressing, while the raw `u8* g_subTail` view does not — see the
`SubTailState`/`TAIL` pair in `c3_Screens789.cpp`. Likewise the work area must be reached through
the `WORK` macro in `state.h` (`*(WorkArea**)(g_dl + 0x110C)`), **not** through the `g_work`
symbol: reaching it the other way puts the hoisted pointer in r4 where the ROM has sl, and
`Screen8_Update` (0x020ADBB8) stops matching. That one line is the difference between 27 wrong
words and a byte-exact function.

## 4. Cluster → translation unit map

| cluster | unit | functions |
|---------|------|-----------|
| 0x0209C6C8..0x0209C88C | `c0_Screen0.cpp`, `c0_helpers.cpp` | screen 0/1/2 + the shared DL/gfx builders |
| 0x02055170..0x02056300 | `m6_Mode6Save.cpp` (2 of 15) | main mode 6 sub-state handlers; `Mode6_ByteAt` and `Save_Sum16` byte-exact, the other 13 unclaimed |
| 0x0209DA28..0x0209E000 | `c1_Screen5.cpp` | screen 3 handlers |
| 0x020A6D68..0x020A723C | `c2_Screen6.cpp` | screen 4 handlers |
| 0x020AD954..0x020AE318 | `c3_Screens789.cpp` | screens 5, 6, 7 |
| 0x020B1378..0x020B1B00 | `c4_Screen4.cpp` | screen 2 handlers |
| 0x020C71F0..0x020C7D80 | `c5_Screen3.cpp` | screen 1 handlers |
| 0x020C86E4..0x020C8750 | `c6_Screen10.cpp` | screen 10 handlers |
| scattered 0x0202A78C..0x020C8998 | `m_MainMode.cpp` | the 13 main-mode handlers (carve markers) |

## 5. What is still not byte-exact, and why

Honest inventory of every `NEAR` row across the state area, with the *specific* reason.

| function | addr | bytes | remaining gap |
|----------|------|-------|---------------|
| `MainMode05` | 0x0207852C | 268 | regalloc: mwcc allocates r8 for the 4th table byte where the ROM reuses lr, giving a 272-byte body. Same size class, same instruction shapes. |
| `Scene7_Measure` | 0x020AD9A4 | 284 | regalloc: one extra callee-saved push (r9/sl) and the preheader re-derives the packed `x` field through a shift pair instead of reusing the loaded word, so all later values sit one register off. Size now matches. |
| `Screen9_Enter` | 0x020ADCFC | 648 | regalloc: identical sequence, the materialised `0` lands in sl where the ROM has r9. |
| `Screen9_Frame` | 0x020ADFF0 | 320 | regalloc: `row` and `ctx` are swapped between r4 and r5. |
| `Screen9_Update` | 0x020AE130 | 336 | regalloc: the `k`/scroll pair swapped between r2 and r3, plus one inner-loop `mov` scheduled one slot later. |
| `Gfx_BuildText` | 0x0209CEE4 | 132 | frame size: ROM reuses the `{a0,a1}` outgoing slots as args 8/9 (20-byte frame), mwcc copies them into a separate area (28-byte frame, 2 extra instructions). |
| `Screen4_Enter` | 0x020B1378 | 1448 | regalloc, 187 words. |
| `Screen4_Update` | 0x020B19D8 | 1976 | regalloc, 453 words. |
| `Screen3_Enter` | 0x020C71F0 | 860 | regalloc, 47 words. |
| `Screen3_Update` | 0x020C75A4 | 1644 | regalloc, 117 words. |
| `Screen3_LoadResources` | 0x020C7C4C | 340 | one register tie in the `h18[i]` store, after 5 masked blx sites. |
| `Screen6_Enter` | 0x020A6D68 | 560 | mwcc materialises each literal `0` where the ROM keeps one in r9 across calls. |

Every one of these is register allocation, not semantics — the instruction *shapes* agree
throughout. One of them (`Scene7_Measure`) did contain a real semantic error that the byte
comparison exposed: the sprite-size index comes from bits 14..15 of the packed word, not from the
low two bits of the 9-bit `x` field.

**The `blx` rows are not a limitation.** The three handlers that used to be recorded as NEAR
"blx only" (`MainMode03` at +0x24, `MainMode07` at +0x4, `MainMode04` at +0x70 and +0x78) all sit
exactly on `arm_call_thumb` relocations in `dsd/arm9/relocs.txt`, and `verify_matches.py` masks
those words like any other relocation. With the mask they verify as MATCH; the previous claim
that they were "unmaskable" was wrong.

## 6. Reproducing

```sh
python3 tools/verify_matches.py docs/decomp/state_*.tsv
```

Every `MATCH` row is judged only against the compiled functions of *its own* source file, and
addresses claimed by more than one row are reported explicitly, so a duplicate cannot be
double-counted.
