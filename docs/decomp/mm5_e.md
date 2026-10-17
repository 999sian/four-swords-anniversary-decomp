# mm5 slice e — 0x0207B190..0x0207BFF8

Nine functions: the player-entity layer that main mode 5 drives. Source: `src/mm5/e_entity.cpp`
(nine `// rom:` directives in ascending address order). Status: **3 MATCH, 6 NEAR**, all nine
compile standalone with the pinned flags.

```
python3 tools/verify_matches.py docs/decomp/mm5_e.tsv
```

## What the region is

`0x0207852C MainMode05` forwards through the handler table `0x02116728` indexed by the byte at
`0x0212C500`. The functions here are reached from the mode-5 widget layer, not from the dispatcher
itself: they operate on one 0x94-byte *actor* per player and on the per-player record block that
indexes those actors.

### The record block (the important data-layout finding)

`0x0212CEB0 .. 0x0212CEE8` is **one** 0x94-stride record block, not eight arrays. Record `i` starts
at `0x0212CEB0 + i*0x94`, and every named global in that window is a single field of record 0:

| address | record offset | meaning |
|---|---|---|
| `0x0212CEB0` | +0x00 | instance pointer (the live actor) |
| `0x0212CEB2` | +0x02 | record flag |
| `0x0212CEB4` | +0x04 | record flag (0x80 = "retire") |
| `0x0212CEBC` | +0x0C | byte |
| `0x0212CEBF` | +0x0F | byte |
| `0x0212CEC2` | +0x12 | byte (0xAC blocks the AI step) |
| `0x0212CECB` | +0x1B | behaviour byte (0x20 = flip facing, 0x40 = retire) |
| `0x0212CED8` | +0x28 | template pointer |
| `0x0212CEDC` | +0x2C | instance pointer (the one the slot check compares against) |
| `0x0212CEE8` | +0x38 | byte |

The index is the entity's id byte at `+0x0A` times `0x94`, computed by `smulbb` — mwcc's lowering
of `id * 0x94` for a `u8`/`s8` operand, which I confirmed by probe against the pinned compiler.

Two consequences that cost real time and are worth recording:

1. **The `u32` tables are addressed by the byte offset, unscaled.** `*(u32*)(0x0212CEDC + off)`,
   i.e. `ldr r1,[r2,r3]` with no `lsl #2`. Writing it as a `u32` array indexed by the same value
   silently scales by 4 and compiles cleanly — that was a real bug in my first draft.
2. **`mm5.h` spells these globals as pointer variables** (`extern "C" u32* g_0212CEDC;`), so
   `g_0212CEDC[i]` loads the pointer first. The ROM uses the address, so the sources must go
   through `AT(sym)` = `&(sym)`. Both emit one `ldr rX, =sym` against a masked ABS32 pool word, so
   this costs nothing in matching. `mm5.h` should arguably declare these as arrays.

### The actor

0x94 bytes, from the field usage in these nine functions plus `0x0207AF94`:
`+0x08`/`+0x09` kind pair, `+0x0A` player id, `+0x1C` packed facing (bit 2 = mirrored, bits
16-19 = flip pair), `+0x21` facing index, `+0x29` template behaviour, `+0x2A` pair index,
`+0x32`/`+0x36` s16 position (there is a 2-byte hole at `+0x34` — a missing `pad` there costs a
whole store offset in `0x0207BDE0`), `+0x38` movement mode, `+0x3C`..`+0x44` state bytes,
`+0x48` name buffer, `+0x4C` owner back-pointer, `+0x50` flags, `+0x7C` owner id, `+0x7E` slot.

## Function table

| addr | name | size | status | note |
|---|---|---|---|---|
| 0x0207B190 | `Ent5_Tick` | 624 | NEAR | 584 vs 624; register tie + the `0xF0000` flip shift form |
| 0x0207B400 | `Ent5_TickAlt` | 352 | NEAR | 328 vs 352; literal-0 hoisting widens the frame by 2 registers |
| 0x0207B560 | `Ent5_StateTransfer` | 776 | NEAR | 684 vs 776; dead `lsrs #31` pair in the `+0x1C` else-arm, dispatch width |
| 0x0207B868 | `Ent5_HasFollower` | 160 | NEAR | 140 vs 160; ROM needs a frame (accumulator in r4, `lo` in lr) |
| 0x0207B908 | `Ent5_AiStep` | 832 | NEAR | 800 vs 832; one live value too many, `e` spills to sl |
| 0x0207BC48 | `Ent5_Blit3x3` | 140 | **MATCH** | |
| 0x0207BCD4 | `Ent5_ClearKeys` | 44 | **MATCH** | |
| 0x0207BD00 | `Ent5_KeyDispatch` | 224 | **MATCH** | |
| 0x0207BDE0 | `Ent5_BehaviourDispatch` | 536 | NEAR | exact size, 128/134 words; `ldrs` vs `ldr` plus the case-17 tail register tie |

## Corrections to the task brief

Three of the brief's readings were wrong against the bytes; the corrected values are in the source:

- `0x0207B868`: the id offsets are **`0xFBC2`** and **`0xFC7B`**, not `0x39C2` / `0x3C7B`
  (`add r1,r1,#0xc2` + `add r1,r1,#0xfb00`). The high mask is **`0x801`**, not `0x80000001`
  (`mov r2,#1; add r0,r2,#0x800; tst r0,r2 lsl r3`).
- `0x0207BDE0`: the x coordinate is **`slot & 0x3F`**, not `(slot >> 6) & 0xF`. The ROM spells it
  `lsl r0,r6,#26; lsr r1,r0,#22`, which is `(slot << 26) >> 22` = the low six bits.
- `0x0207B190`: the "direction flip" at `+0x1C` is the *facing pair* field at bits 16-19 being
  xored with 3, not a direction bit; the `(v >> 29) & 1` test the brief describes lives in
  `0x0207B908`, on the template's `+0x1C`.

## mwcc traps hit

- **Struct hole.** `f32` at `+0x32` and `f36` at `+0x36` have a 2-byte hole at `+0x34`. Missing it
  put the second store at `+0x34` in `Ent5_BehaviourDispatch` — one wrong word, exact size.
- **`Mem_Set` argument order.** `0x02015AE4` is called `(fill, buffer, length)`: the `-1` is in r0
  and the table address in r1. `mm5.h` declares it `(void*, int, u32)`, so the call needs a cast.
- **u8 loop counters.** `Ent5_KeyDispatch`'s scan and `Ent5_Blit3x3`'s loops need `u8` counters to
  get the ROM's `and rX,rY,#255` and `cmp #32` / `cmp #3`; `s32` counters drop the mask and
  change the loop shape.
- **No `(u16)` cast on a table key.** `*(u16*)rec == key` matches; adding `(u16)key` makes mwcc
  emit `lsl r0,r8,#16` plus `cmp r1,r0,lsr #16`.
- **Narrower prototypes.** `func_0204BCC8`, `func_02083CA8`, `func_02050390`, `func_0204C178`,
  `func_02089E34` and the `0x02116800` handler table are all called with more arguments than
  `mm5.h` declares. `static inline` cast wrappers reproduce the call shape; the branch words are
  masked, so the symbol itself is irrelevant to matching.

## Where the six NEARs are stuck

Four of the six are the same bucket — a register-allocation tie where the semantics, the call
sites and (for `Ent5_BehaviourDispatch`) the exact size already agree. The pattern matches the
systematic permutation Main described for `0x02079dcc`: the ROM places the incoming pointers in
the *high* callee-saved registers (`r5`/`r6`) and the derived offsets in the low ones (`r0`/`r1`),
and this build consistently does the reverse. `Ent5_Tick`, `Ent5_TickAlt`, `Ent5_StateTransfer`
and `Ent5_AiStep` are all exactly that. `Ent5_HasFollower` is the same symptom one step further
along: the ROM's three-term mask keeps one more value live, which is what forces its frame.
`Ent5_BehaviourDispatch` is the closest of the nine: same size, 128 of 134 words identical. Two
residue fixes are worth recording because both are *data layout*, not codegen:

- the packed position must be written `(src->f36 >> 4) * 64 | (src->f32 >> 4)`. With `<< 6`, mwcc
  folds the shift into the `orr` and the case-14 tail loses four words; with `* 64` it emits
  `asr / lsl #6 / orr ..., asr #4` exactly as the ROM does. Operand order in the source was
  already right — it is the *form* of the shift that matters.
- the actor's `+0x7C` and `+0x7E` are two overlapping `u16` fields. `Ent5_BehaviourDispatch`
  writes the halfword at `+0x7E` and `Ent5_AiStep` writes the word at `+0x7C`, so declaring
  `+0x7C` as a `u32` pushes `+0x7E` out to `+0x80` and the struct must declare it as `u16` with
  the word written through a cast.

What is left in that function is one `ldrcs` where the ROM has `ldrcc` (identical instruction,
mwcc sets the S bit) and the case-17 register tie.
