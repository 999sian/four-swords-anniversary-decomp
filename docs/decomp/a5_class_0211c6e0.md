# `Cls_0211c6e0` / `Cls_0211c6f0` / `Cls_0211ed28` — ARM9 block `0x0209e0c4..0x020a0dac`

Owner: `src/regions/a5_class_0211c6e0.{h,cpp}`, claims in `docs/decomp/a5_class_0211c6e0.tsv`,
proposed symbol names in `docs/decomp/a5_class_0211c6e0.names.tsv`.
Companion: `docs/RTTI_AND_DATA.md` (pool layout), `docs/CODegen.md` (mwcc rules).

## 1. What the class is

The data pool at `0x0211c6e0` holds a vtable whose address point is `0x0211c6e8`; the pool at
`0x0211c6f0` holds a second whose address point is `0x0211c6f8`. Eight slots apart, and
`Cls_0211c6f0__vptr_user1` (`0x0209dfe4`) stores its address point at **`[this+8]`** and zeroes
`[this+0x30]`/`[this+0x34]`, not `[this+0]` — so this is **multiple inheritance**, not two
unrelated classes:

```
0x0211c6e0  0  0x0209e004 Cls_0211c6e0__dt1
            4  0x0209e054 Cls_0211c6e0__dt2
            8  0
           12  0
           16 0x0209dfe0 (bx lr)              <- inherited, == Cls_0211c6f0 vf00
           20 0x0209faec Cls_0211c6f0_vf01    <- inherited
           24 0x0217d34c                      <- inherited
           28 0x0217d34c                      <- inherited
0x0211c6f0  0  0
            4  0
            8  0x0209dfe0                     == slot 0 of Cls_0211c6e0
           12 0x0209faec                     == slot 1
           16 0x0217d34c                     == slot 2
           20 0x0217d34c                     == slot 3
```

`Cls_0211c6e0` is therefore `class Cls_0211c6e0 : public Cls_0211c6f0` with the base subobject at
`+0x08`, 4 virtuals of its own (dt1, dt2, two nulls) and 4 inherited unchanged. Its behaviour is a
**text/parallax background-layer descriptor**: two blendable `Sub` records (the two BG windows) and
four 0x38-byte `Item`s (the four item windows), plus sixteen scroll rows. The rest of the block,
`0x0209fbec` onwards and `0x020a0640`..`0x020a0dac`, is the **font/tile blitter** whose vtable sits
at `0x0211ed28` (18 slots, `Cls_0211ed28_vf00`..`vf17`).

## 2. Recovered field layout

`Cls_0211c6e0`, **0x2b8 bytes** (`0x0209eb7c` writes `ent[15].timer` at `+0x2b4`; the dtor's second
loop runs `i = 0..15` at stride `0x14` from `+0x178`, ending at `+0x2b8`):

|off|type|name|evidence|
|---|---|---|---|
|`+0x00`|`void*`|vptr (0x0211c6e8)|`Cls_0211c6e0__dt1`|
|`+0x04`|`u8`|flag|`0x0209e0c4` `strb r1,[r4,#4]`; `0x0209e26c` early-out|
|`+0x08`|`s32`|layer id, -1 = none|`0x0209e0c4` `=0xff`; `0x0209e31c` compares/clobbers it|
|`+0x0c`|`Sub[2]`|the two BG window blends|stride 0x30 in `0x0209ede0`|
|`+0x6c`|`s32`|weight step (0x199 or 0x400)|`0x0209ede0`|
|`+0x70`|`s32[4]`|pattern slot ids, 0xff = empty|0x0209e0c4, 0x0209eef4|
|`+0x80`|`Item[4]`|the four item windows|stride 0x38 in `0x0209e794`|
|`+0x160`|`s32[4]`|frame counters, -1 = done|0x0209eb3c, 0x0209f5c0|
|`+0x170`|`s32`|mode 0/1/2/3|0x0209eb7c sets 2, 0x0209f834 branches on it|
|`+0x174`|`s32`|banner cursor|0x0209f834|
|`+0x178`|`Ent[16]`|scroll rows|stride 0x14|

`Sub` — 0x30 bytes, the single most reused shape in the block. `Cls_0211c6e0::sub[2]`, the tail of
every `Item`, and `Cls_0211ed28`'s own record are byte-identical in layout, and the call is always
`fn(&out, &a, &b, t)`:

|off|name|evidence|
|---|---|---|
|`+0x00`|pad (4 bytes)|`0x0209eef4` computes `base = this+0x0c+i*0x30` then passes `base+4` and `base+0x10`|
|`+0x04`|`Vec3 a`|`0x0209e794` stores the first pool triple here|
|`+0x10`|`Vec3 b`|second pool triple|
|`+0x1c`|`Vec3 out`|the call's return|
|`+0x28`|`s32 t`|12.4 blend weight, 0x1000 = 1.0|
|`+0x2c`|`void (*fn)(Vec3*,const Vec3*,const Vec3*,s32)`|defaults 0; the four callbacks are `0x0209fa70`, `0x0209fb40`, `0x0209fb58`, `0x0209fbec`|

`Item` — 0x38: `s32 state` (`+0x00`, 0 = unused, 1..3 = kind), `s32 frame` (`+0x04`), `Sub tail`
(`+0x08`).

`Ent` — 0x14: `s32 row` (`+0x00`, index into the 0xc0-byte language table, -1 terminates),
`s32 offset` (`+0x04`, shifted `<<12` on store), `s32 accum` (`+0x08`), `s32 period` (`+0x0c`),
`s32 timer` (`+0x10`).

`Vec3` — `{s32 x, y, z}`. `x`/`y` are 16.16 and `z` a 12.4 weight. Proof: every consumer divides
`x` and `y` by 4096 with mwcc's signed-division idiom (`asr #11 / add lsr #20 / asr #12`,
`0x0209eef4`, `0x0209f2e8`), and every `z` is compared against `0x1000`
(`0x0209fb40`: `cmp r3,#0x1000; ldmge`/`ldmlt`).

`Cls_0211ed28` (the blitter; size not pinned — the class continues past this block):

|off|type|name|
|---|---|---|
|`+0x04`|`s16`|pen x, 16.16|
|`+0x06`|`s16`|pen y, 16.16|
|`+0x08`|`s32`|surface id|
|`+0x0c`|`Gfx`|embedded tile surface, 5 words: `base`, `rows`, `lines`, `pad` (low byte = pixel format), `stride`|
|`+0x20`|`void*`|vtable-ish pointer written to `0x020de464` by `vf00`|
|`+0x24`|`void*`|= `&gfx`|
|`+0x28`|`void*`|font, from `GameContext::getFont`|
|`+0x2c`,`+0x30`|`s32`|1, 1|
|`+0x35`|`s8`|baseline offset|
|`+0x36`|`u8`|dirty flag|
|`+0x38`|`void* host`|the UI element every virtual writes its byte state through (`+0x0d`, `+0x25`, `+0xac`, `+0xd1`..`+0xe7`)|

`Gfx` sits at `+0x0c` and is always passed by pointer to `0x0209fcc4`, which reads **its** `+0x0c`
byte (i.e. `this+0x18`) to derive the row pitch — the low byte is the pixel format, and `== 4`
selects the 4bpp (0x11) spread in `repByte` instead of the 8bpp (0x101) one.

The carved name `Cls_0211ed28::blit` at `0x020a0378` is actually the six-argument
glyph callback stored in `data_020de464` and `data_020de5cc`: surface, font, x, y,
palette and glyph. The recovered C implementation retains the original linker
symbol explicitly; the provisional seven-argument class declaration was removed.
`make proof SWAP=src/regions/a5_class_0211c6e0.cpp` reproduces the complete PAL, USA
and JPN ARM9 images byte-for-byte (2026-10-29).

## 3. The three free functions

`0x0209fb00` / `0x0209fb58` / `0x0209fbec` are the blend callbacks, all built from one 12.4
fixed multiply `(s64)a*b + 0x800 >> 12`:

* `0x0209fb00 lerpScalar(const s32* to, const s32* from, s32 t)` — applies `t-1.0` **twice**,
  which is an extrapolation. Both operands are pointers: the ROM's first two instructions are
  `ldr r1,[r1]` / `ldr r0,[r0]`, and `0x0209fa70` passes `r7+4` and a stack slot.
* `0x0209fb58 lerpVec` — `a + t*(b-a)` per component.
* `0x0209fbec lerpVecRev` — the same product applied **twice**, `b + (t-1)*((a-b) + (t-1)*(a-b))`,
  which is what makes the four `Item`s overshoot.
* `0x0209fb40 pickVec` — `t < 0x1000 ? a : b`, the inlined fallback used when `Sub::fn` is null.
  Note this is the *opposite* arm order from the dtor (`0x0209e0c4` does `strge` on `a`), which is
  only legal there because the dtor sets `a == b`.

## 4. Why the dtor is a separate function

`Cls_0211c6e0__dt1` (`0x0209e004`) and `__dt2` (`0x0209e054`) are each 4–5 instructions of
`push/mov/bl <here>/…/ret` around a shared body at **`0x0209e0c4`** — the block's first function,
named `Cls_0211c6e0::reset` here. Both then destroy the two member arrays with the same helper
`0x020c868(p, n, elemSize, trivialDtor)`; `__dt2` additionally calls `operator delete` (`0x020c748`).
That call is what pins the array bounds: `this+0x0c` holds **2** elements of `0x30`, and `this+0x80`
holds **4** of `0x38`.

## 5. Status

`src/regions/a5_class_0211c6e0.cpp` is the whole carved unit: the 60 dsd functions of
`0x0209e0c4..0x020a0dac` in ROM order (the 41 recovered members and helpers, most of them top-level
asm transcriptions, plus 19 small accessors moved in from trivial lifts and `w3_b20a0.cpp`) and the
0x48-byte `.data` cut at `0x0211c700`. That cut starts inside `Cls_0211c6f0`'s vtable: words 0-1 are
its slots 2-3 (`0x0217d34c`, no relocation), words 2-17 the window-rect pointers `drawSub0`/`drawSub1`
index. `dsd/arm9/symbols.txt` carries the compiled (mangled) export names; the old dsd names that
asm bodies and other carved units still call are absolute aliases in `dsd/arm9/lcf_aliases.txt`, and
the two ARM->Thumb `blx L_020845b0` sites are raw ROM words.

Re-verification:

```sh
python3 tools/verify_matches.py docs/decomp/a5_class_0211c6e0.tsv            # VERIFIED 60/60
flock /tmp/linksrc.lock make link-src SWAP=src/regions/a5_class_0211c6e0.cpp  # byte-identical
```

The `// rom:` directives name the *mangled* symbol fragment (e.g. `12Cls_0211c6e09takeFrame`),
because `tools/codegen_matrix.py` looks a function up by substring of its symbol — the digit before
the member name is the parameter count in the Itanium mangling, not a disambiguator.
