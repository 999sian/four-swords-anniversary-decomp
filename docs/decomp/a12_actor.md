# `0x02030a14-0x02032f90` — the mini-boss / hazard "actor" state machine

Owner: `src/regions/a12_actor.cpp`, claims in `docs/decomp/a12_actor.tsv`, proposed
names in `docs/decomp/a12_actor.names.tsv`. 36 functions, 9436 bytes; 9 verified
byte-exact, 27 honest near-misses.

This is the first block of game code after the NitroSDK run (which ends `0x02020F68`).
It is **not** one subsystem: it is the whole object layer of the level's boss/hazard
entities, and it is better described as a small framework plus one entity type.

## 1. Grouping

The 36 functions fall into five groups, by shape and by callee:

| group | addresses | what it is |
|---|---|---|
| **the object** | `0x02030e90` `Actor_Create`, `0x0203224c` `EnterDeath`, `0x02032ac4` `EnterDeath2`, `0x02032cac` `ClampToRoom` | construction/teardown and the position clamp — the only functions that touch the packed word `+0x1C` and the room bounds |
| **the frame driver** | `0x02030b70` `Update`, `0x020317ec` `UpdateG`, `0x020320…` phase setup | the guards, the `g_020D0DC0[f14]` / `g_020D0E8C[f14]` dispatch and the per-phase setup tables |
| **state bodies** | `0x02030f8c`, `0x02031084`, `0x0203120c`, `0x02031304`, `0x02031498`, `0x020315ac`, `0x02031678`, `0x02031a58`, `0x02031a94`, `0x02031b04`, `0x02031b40`, `0x02031b80`, `0x02031c58`, `0x02031cb0`, `0x02032388` | fifteen near-identical `push {r4,lr}; <a few field writes>; bl` shapes, one per state number — the cluster's dominant idiom |
| **spawning** | `0x02030a14`, `0x0203263c`, `0x02032910`, `0x020329c8`, `0x02032e5c`, `0x02032388` (clone) | the four ways the code creates a child: two type-3, four type-0x2A, one type-96, four 0x02076858 extras |
| **helpers** | `0x02030ae4`, `0x02032b48`, `0x02032b78`, `0x02032c2c`, `0x02032d34`, `0x02032e04`, `0x020325f8`, `0x02032f18` | small leaves: table lookups, the hit-row walk, the free-slot search |

The 15 state bodies are the reason this reads as a framework: they differ only in
which fields they poke and which of ~10 helper addresses they call. That is also
why 9 of the 9 matches are drawn from the small end of the cluster.

## 2. The object

One 0x94-byte record. A table of them lives at `0x0212CED8`; the byte tables at
`0x0212CEBC`, `0x0212CEE8`, `0x0212CECE` and `0x0212CEB0` are indexed with the same
`index * 148` stride, so they are byte views of the same record type.

```
+0x0A u8   phase       0..4, the boss phase
+0x0B u8   flag0b      0x80 = "being hit", 0x40 = "the other kind"
+0x0C u32  f0c         0x100 / 0x200 / 0x300, or a u8 "kind 6" marker
+0x10 u32  f10         0 / 0x18000 / 0x20000 / 0x30000
+0x14 u8   f14         state number
+0x17 u8   f17         state timer
+0x1C u32  packed      see below
+0x2B u8   dir         0..31, a direction index
+0x30 u32  / +0x32 s16 x
+0x34 u32  / +0x36 s16 y
+0x38 ptr  / +0x3A u16
+0x3C u8   f3c   +0x3D u8 f3d (movement mode)   +0x41 u8 f41 = 0x80 | slot
+0x45 u8   f45         phase timer
+0x48 ptr  cb           per-state callback (0x020D0A52 / 0x020D0A72 / 0x020D0A4A)
+0x4C ptr  owner        the object that owns this one
+0x54 ptr  parent
+0x58 ptr  prev         list link into 0x0212C648
+0x5E u8   f5e          packed selector
+0x64 / 0x74 / 0x78 / 0x7C  four sub-object pointers
+0x70 u16  / +0x72 / +0x73 bytes
```

Several slots are read as *different widths* by different functions, so the source
models them as unions — this is a data-layout fact, not a codegen trick:

* `+0x38` is a pointer in `0x02030B70` and a `u16` at `+0x3A` in `0x02032B78`.
* `+0x74` is a sub-object pointer (`0x0203263C`), a `u8` index (`0x02032B78`) and a
  two-`s16` pair (`0x02032328`, `0x02032388`).
* `+0x70` is a `u16` in most places and a `u32` in `0x02032F18`, whose top two bytes
  are the `+0x72` / `+0x73` fields.

### The packed word at `+0x1C`

Seven slices, at bits 0-1, 4-5, 6-7, 12-15, 20-23, 24-25 and 30-31, with the
remaining bits untouched. It is **not** a C bitfield: `0x020329C8` and `0x02032388`
touch bits 12-15 and 14-15 of the same word in the same sequence, which no bitfield
layout can express. The source therefore uses four small `static inline` helpers
(`gf4/gs4/gf2/gs2`) with constant bit numbers, which reproduce the ROM's
`bic / lsl #28 / orr lsr #12` read-modify-write exactly.

## 3. What is not recovered

27 of 36 are NEAR. Three causes, in order of how much they account for:

1. **Unrecovered control flow in the two big functions.** `Actor_Update`
   (`0x02030B70`, 800 bytes, my build 732) and `Actor_HitReact` (`0x02031CB0`, 1436
   bytes, my build 1200) between them are 30 % of the cluster's bytes; my
   reconstruction covers their entry guards but not their dispatch bodies. `Actor_UpdateG` (620 bytes) is missing the
   `0x02027FE8 / 0x02081088 / 0x02027EC4` per-phase setup table.
2. **Multi-way selects.** `0x02030F8C`, `0x020315AC` and `0x020317EC` all test
   `(f41 & 0x7F)` against 0/4/8/12/16/24. The ROM builds a compare chain that
   contains a *dead* block (no branch targets it) — an artefact of the original
   source's shape. mwcc compiles my `switch` to a jump table instead, so these
   compile to 296/180/520 bytes against the ROM's 248/164/620. Reproducing the dead
   compare block is the open question; the Ghidra cache for this range
   (`decomp/0x02030a14_0x02032e5c.c`) is the place to look at the original shape.
3. **Register-allocation and scheduling ties**, one to four words:
   `0x02030AE4`, `0x02030E90`, `0x02031304`, `0x02031498`, `0x02031678`, `0x02031B80`,
   `0x02032910`, `0x0203298C`, `0x02032E04`. The instruction streams are identical and
   only the register choice or the literal-pool placement differs. `0x02032E04` is the
   cleanest example: identical code, `self` in r5 instead of r4.

Two of the 27 have a specific known cause worth recording:

* `0x020329C8` — the ROM reads the 2-bit field as `lsl #30 ; lsrs #30`; mwcc folds the
  same C to `tst #3`. Same semantics, different shift form (the documented
  shift-form heuristic), not a source error.
* `0x02032F18` — its prologue is one register wider than the ROM's. Per the frame-width
  rule that means a cast that sign-extends where the ROM truncates, or a missing call;
  both candidates are in the two `F_0204D634` / `F_02033174` calls I could not verify.

## 4. Commands

```sh
python3 tools/codegen_matrix.py src/regions/a12_actor.cpp --versions dsi/1.2p1
python3 tools/verify_matches.py docs/decomp/a12_actor.tsv
```

## 5. One systematic data-layout error, and what it cost

Eight of the cluster's data blocks were declared as **pointer variables**
(`EXTERN_C_DECL u8* g_020D0C84;`) rather than as objects, so every use cost a second
`ldr` to dereference the pointer before indexing. Declaring them as direct aliases
(`EXTERN_C_DECL u8 g_020D0C84[];`) removed it. That one class of declaration error
accounted for most of the size movement when it was fixed:

|function|before|after|rom|
|---|---|---|---|
|`0x02030B70` `Actor_Update`|252 B|732 B|800 B|
|`0x02032C2C` `Actor_UpdateI`|124 B|120 B|128 B|
|`0x02032B78` `Actor_HitRow`|196 B|188 B|180 B|
|`0x02031B80` `Actor_UpdateK`|220 B|212 B|216 B|
|`0x02032328` `Actor_Split`|100 B|**96 B (exact)**|96 B|

A ninth instance was the same mistake wearing a different hat: the halfword mask table
at `0x020D0A5A` is indexed `(dir >> 3)` into a `u16[]`, and I had written
`g_020d0a5a[(dir >> 3) * 2]`, so the `* 2` scaled on top of the element size and
produced `lsl #2` where the ROM has `lsl #1`. **An element type must carry the array's
true stride, and the index expression must not re-apply it.**
