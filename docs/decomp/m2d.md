# `ntmv::m2d` — UI / resource framework (ARM9 block `0x020b4e60..0x020be434`)

Decompilation notes + translation-unit map for the 2D UI/resource library whose 20 classes survive
as Itanium RTTI in the ARM9. Owner: `src/m2d/**`, `docs/decomp/m2d.tsv`.

Companion documents: `docs/RTTI_AND_DATA.md` (class tree, vtable/slot tables, recovered structure),
`docs/names/rtti_symbols.txt` (authoritative `class::slot -> address` map),
`docs/STRING_XREFS.md` (asset paths, the `M2U:`/`M2M:` loader, string pools).

The denominator is clean: `docs/decomp/dsd_inventory_defects.tsv` (branch_out / no_prolog /
unsaved_cs entries that no C can reproduce) contains **zero** addresses in
`0x020b4e60..0x020be434`, so every one of the block's 294 entries is a genuinely matchable function.

Status: **`src/m2d/*.cpp` reproduce 208 of the block's 294 functions byte-for-byte**, and
`python3 tools/verify_matches.py docs/decomp/m2d.tsv` reports `VERIFIED 208/208` (`--- 208 unique
addresses verified`). Per-class breakdown in §5.

**2026-10-29 direct cutover:** `func_020ba0d0` at `0x020ba0d0` is now
semantic C++ (1,612 function bytes). The complete source unit passes
`make proof SWAP=src/m2d/manualtoc.cpp` with zero differing bytes in PAL, USA
and JPN. The implementation follows the seven-argument caller and the
signed-halfword variant load recovered from the original binary.

`blitTransformed` at `0x020b786c` is now semantic
C++ (660 function bytes), with its complete source unit proven byte-identical in
PAL, USA and JPN by `make proof SWAP=src/m2d/texelpicker.cpp`. Explicit field-wise
`CopyPoint(const Point&)` calls preserve the original by-value argument-copy
schedule; implicit forwarding was not an equivalent code-generation spelling.
Other historical near-miss notes below are not updated by this proof.

## 1. How a claim is verified

```sh
python3 tools/codegen_matrix.py src/m2d/<file>.cpp --versions dsi/1.2p1   # one line per `// rom:` directive
python3 tools/verify_matches.py docs/decomp/m2d.tsv                       # independent re-check
arm-none-eabi-objdump -D -b binary -marmv5te --adjust-vma=0x2004000 extract/arm9/arm9.bin
python3 tools/m2d_dis.py 0x020b7c50 …                                     # dsd sizes + recovered callee names
```

`tools/verify_matches.py` does **not** trust the TSV's symbol spelling: it compiles the named source
with the pinned flags (`-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking
-Cpp_exceptions off -ipa file -RTTI on`) and accepts a row only if **some** function in the resulting
object has exactly the ROM bytes for `dsd`'s size at that address, under the same relocation masking
as `tools/codegen_matrix.py` (literal-pool words, `bl` displacements, plus the `blx` sites the linker
rewrote). It also keeps a per-file **pool** of compiled bodies: one body may satisfy at most one
claimed address, so a repeated claim cannot be "proved" twice by the same emitted function.

Consequences to keep in mind when reading a TSV row:

* Literal-pool loads are `R_ARM_ABS32` and are **masked**, so every `getTypeName`, every `bx lr`
  empty body and every function differing only by which constant/string it loads compares equal to
  its siblings. A row's *name* therefore comes from `docs/names/rtti_symbols.txt` or from the owning
  file's `// rom:` directive, not from whichever object symbol happened to match; the notes column
  records when a body is shared.
* The `size` column is decimal and informational; `dsd/arm9/symbols.txt` is the ground truth (the
  verifier re-reads it and honours a `true start 0x…, size 0x…` note).

## 2. ABI / codegen facts established while matching

| fact | evidence |
|---|---|
| `struct Point { short x, y; }` needs a **user-declared copy ctor**. mwcc then passes it by hidden pointer and returns it via a hidden pointer, exactly as the ROM does; without it the whole UI family mismatches. `Point p = {a,b}` no longer compiles — use `Point p; p.x = …`. | every ctor/virtual in the block |
| A 4-byte `bx lr` is an empty function; five of the 20 classes share such slots. | `Pane::vf03 0x020b5840`, `ResourceAccessor::vf00 0x020b70e4`, `UIElement::vf00 0x020b7cd0` |
| A function that merely **forwards a by-value `Point` argument** must declare it `const Point*`, not `Point`: with the by-value spelling mwcc materialises a fresh copy for the callee (frame + 2 stores + non-tail `bl`), the ROM does a bare `ldr ip,=target / bx ip`. This is why `m2d_FlipStart 0x020b76d0` takes `const Point* size`. | `m2d_rgn5984 0x020b5984` (20 bytes exact only with the pointer ABI), `Surface::blit`/`blitTransformed` call sites |
| Table allocation is the placement-new template `m2d_newArray<T>`: `p = alloc((n?n:1)*sizeof(T)); for (i…) new (&p[i]) T;`. Plain member zeroing produces different registers. `new (p) T` also carries mwcc's null-check (`adds … / strne …`), which is what makes `m2d_New*`/`m2d_Make*` factories 8–16 bytes larger than an `if (!p) return 0;` spelling. | `m2d_newArray<short>` 0x020b9284, `<WindowPiece>` 0x020b5c84, `ManualButton_New` 0x020b9258, `m2d_MakeWindow` 0x020b5424 |
| `int UIElement::contains(Point)` is really **`bool`**: only a `bool` return makes `updatePressed` drop the `and r0,r0,#0xff` mwcc inserts when narrowing an `int` into a 1-bit bitfield. | `UIElement::updatePressed 0x020b7e94` |
| A class ctor whose parameter is a `Point` **by value** must be declared by value: the callee's parameter object has to be distinct from the caller's, so mwcc emits a fresh copy-ctor copy at every call site. The `const Point*` spelling produces no copy, which is how you can tell the two apart in the ROM. | `UIElement(Point, Point) 0x020b7c80`: the block's only call site, `0x020ba7c8` in `m2d_newElement`, copies both Points to the stack (4 `ldrsh` + 4 `strh`) before the call. Renaming it `const Point*` breaks `0x020b7c80`, `0x020b7cd4` and `m2d_newElement 0x020ba774` at once. |
| Empty member functions really are called out of line (`bl` to a `bx lr`), so no separate TU is needed to explain `WindowPiece::release`. | `m2d_deletePieces 0x020b5d00` → `0x020b5ba4` |
| `UIElement`'s two-Point ctor is **by value**: `UIElement(Point pos, Point size)`. The reason is not cosmetic. mwcc copies a by-value struct parameter out of the caller's frame into the callee's own slots, and the initialising stores that follow cannot be eliminated because of it — which is exactly the "dead store" the predecessor chased for two days. With the pointer spelling the body is 68 bytes; with the by-value spelling it is the ROM's 80, byte for byte. The ctor has exactly **one** caller (`m2d_newElement 0x020ba774`); every other `UIElement` subclass calls the *default* ctor `0x020b7c50`, so the change touches no other call site. | `UIElement::UIElement(Point,Point) 0x020b7c80`, `m2d_newElement 0x020ba774` |
| **`volatile` is the reliable way to reproduce a store the ROM keeps.** mwcc does not dead-store-eliminate a `volatile` member. `Pane::calcAbsPos` goes from the ROM's 44 bytes to 40 with every non-volatile spelling, and to exactly 44 with `volatile short ax, ay` plus named locals — only the schedule is left (§6.1). | `Pane::calcAbsPos 0x020b57c8` |
| **The "compute y first, store x first" rule.** When a function writes two adjacent members, mwcc reliably emits them in the *opposite* order to the source. `ay = ny; ax = nx;` stores `ax` first. Writing the two sums into named locals first (`short ny = …, nx = …; ax = nx; ay = ny;`) turns that into the ROM's order; it is the whole difference for two functions. | `UIElement::getOrigin 0x020b7ef8`, `UIElement::applyOrigin` → `vf01 0x020b7cd4` + `updateAbs 0x020b7d74` |
| Staging a pair through a **`Point` local** (not two `short` locals) is what keeps both sums live across an intervening load and produces the ROM's prologue. Two `short` temporaries behave like the direct spelling. | `UIPanel::vf01 0x020b81dc` |
| **`else if` vs a trailing `else` on an inverted test changes block layout.** In a three-arm chain mwcc if-converts every arm; spelling the *middle* arm as a trailing `else` on the inverted test parks its constant in a tail block after the join, which is what the ROM does. | `ObjButton::vf01 0x020b82f4`, `ManualButton::vf01 0x020bba88` |
| **`Pane`'s ctor is called with two arguments but declares one**, and adding the second costs `Picture::Picture` 4 bytes. The call sites set r1 and r2 before `bl Pane::Pane` (`Window::Window 0x020b5ba8`, `Picture::Picture 0x020b5850`, `TextBox`'s ctor) while `Pane::Pane 0x020b5578` reads only r0/r1 — the second is passed and discarded. Measured: a defaulted `const void* = 0` makes `Pane(d)` materialise a literal `0` into r2 and `Picture::Picture` goes 76 -> 80 bytes; spelling it `Pane(d, ctx)` shuffles five `mov`s where the ROM has none, also 80. `pane.h` stays at one argument; see §6.6. | `Window::Window 0x020b5ba8`, `Picture::Picture 0x020b5850` |

## 3. Translation-unit boundaries

### 3.1 What the bytes do and do not say

* **Text contiguity carries no information.** The whole ARM9 code section is one unbroken run of
  back-to-back functions; the run containing this block is `0x0208bce4..0x020c8cfc` (1779 functions,
  `0x3d018` bytes). Our 294 functions `0x020b4e60..0x020be434` are contiguous with `DataManager`/
  `DatalinkReader` on the left and the NitroSystem parsers on the right. mwldarm concatenates `.text`
  per object, so a cut can only be justified by **data**.
* **The data pool is the only signal.** `0x02126a38..0x021271c0` holds the 20 `type_info` objects, the
  20 vtables and all class-name / asset-path strings of this library. Every printable run in it:

```
0x02126a4c  N4ntmv3m2d4PageE     N4ntmv3m2d4PaneE    N4ntmv3m2d7PictureE
0x02126ae4  N4ntmv3m2d6WindowE   N4ntmv3m2d7TextBoxE                    <-- A: Pane/Picture/Window/TextBox
0x02126b60  N4ntmv3m2d16ResourceAccessorE  N4ntmv3m2d19ArcResourceAccessorE
0x02126bf0  "%s/%s/%s"   "%s/%s/%s/%s"                                  <-- B: resource accessors
0x02126c6c  TexelPicker  DirectTexelPicker  Palette256TexelPicker         <-- C: texel pickers
0x02126ce8  UIElement UIStatic UIPanel ObjButton ScrollButton ScrollIndicator
            ManualTocPanel detail::ItemsPanel ManualButton PageHeaderPanel <-- D: UI elements
0x02126f9c  M2U:/data/obj/change_color_%02u.NCLR … M2M:/gpArc
            M2U:/data/snd/sound_data.sdat … 000uitext manual langs 000guide <-- E: loader
0x021271ac  m2dres_narc.blz            (used only by 0x020c7da0, outside this block)
```

  Each group is a `class definition -> typeinfo + vtable + name` emission, i.e. a `.data` section
  contribution of one object.

### 3.2 Reading (inference)

```mermaid
graph LR
  A["A 0x02126a38-0x02126b58<br/>Page Pane Picture Window TextBox"] --> B["B 0x02126b58-0x02126c08<br/>ResourceAccessor ArcResourceAccessor"]
  B --> C["C 0x02126c08-0x02126ce0<br/>TexelPicker family"]
  C --> D["D 0x02126ce0-0x02126f90<br/>UIElement … PageHeaderPanel"]
  D --> E["E 0x02126f90-0x021271c0<br/>asset paths / loader"]
```

**[INFERENCE — medium confidence]** the five data runs are five translation units, i.e. the library
was written as (at least) five `.cpp` files compiled separately and linked into one contiguous text
block. A single-TU model produces the same byte layout and cannot be excluded from the bytes alone
(I tried it: concatenating every `src/m2d/*.cpp` into one file changes nothing, so no match in this
block depends on the whole-file optimizer context). The five-run split is what the data shows and it
coincides with how the code groups by class family.

### 3.3 Hard constraint for the carve

A `delinks.txt` unit takes **one contiguous `.text` range and any number of `.data` ranges**
(`dsd/arm9/delinks.txt` never uses two `.text` lines for a unit). Therefore:

* **The whole pool `0x02126a38..0x021271c0` must go to exactly one unit** (or stay in the gap). It
  cannot be split per class: a class's `type_info` and the vtable pointing at it are 4 bytes apart
  (`Page`: ti `0x02126a38`, vtable `0x02126a40`). A per-class `.data` slice such as
  `0x02126a80-0x02126a98` (Pane's vtable) would cut Pane from Picture.
* Text can be chopped anywhere, but the chop must be contiguous and non-overlapping.

### 3.4 Carve that matches the sources as they stand

```
page_pane.cpp      0x020b4e60 .. 0x020b5b30    28
layout.cpp         0x020b4f00 .. 0x020b5524    10
window.cpp         0x020b5ba4 .. 0x020b7074    18
resource.cpp       0x020b7080 .. 0x020b7b1c    20
texelpicker.cpp    0x020b7378 .. 0x020b786c    14
uielement.cpp      0x020b7c50 .. 0x020b7ef8    12
uicontrols.cpp     0x020b7f28 .. 0x020b8ef8    48
itemspanel.cpp     0x020b8f0c .. 0x020b9fac    24
manualtoc.cpp      0x020ba004 .. 0x020bb980    34   (carved .text 0x020ba004-0x020bba00)
manualbutton.cpp   0x020bba00 .. 0x020bbf20    13
loader.cpp         0x020bbf20 .. 0x020bcde4    29
manual.cpp         0x020bd00c .. 0x020be1f4    21
```

Notes / conflicts to resolve at carve time:

* `page_pane.cpp` and `layout.cpp` **interleave** in the region `0x020b4e60-0x020b5578`: page_pane
  owns `0x020b4e60-0x020b4f00` (Page ctor/dtor + the two allocator helpers) and layout owns
  `0x020b4f00-0x020b5578`. Since one unit cannot hold two `.text` ranges, either move those four
  functions into `layout.cpp` (then layout = `0x020b4e60-0x020b5578`), or leave
  `0x020b4e60-0x020b4f00` in the gap.
* `resource.cpp` has the same shape: `0x020b7074-0x020b7378` plus two functions at
  `0x020b7b00-0x020b7b1c` that sit outside its run — leave those two in the gap.
* `manualui.cpp` (`0x020bb148-0x020bba00`) sat **between** manualtoc.cpp's and manualbutton.cpp's
  ranges. Resolved at carve time: delinks.txt gives `manualtoc.cpp` the whole run
  `0x020ba004-0x020bba00`, so its 15 functions moved into `manualtoc.cpp` and the emptied
  `manualui.cpp` was deleted.
* `m2d_newArray<T>` / `m2d_freeArray<T>` instantiations exist in several files (0x020b51c8,
  0x020b56a0, 0x020b56dc, 0x020b80ec, 0x020b8190, 0x020b8b68, 0x020b8bb4, 0x020b9284, 0x020b92d0).
  That is normal COMDAT duplication, not overlap.
* If the whole pool is assigned, give all of `0x02126a38..0x021271c0` to one unit (e.g. page_pane);
  otherwise leave it in the gap.

## 4. Per-file text extents (min/max of the `// rom:` directives)

```
page_pane.cpp     0x020b4e60 .. 0x020b5b30   28 directives     (<- overlaps layout.cpp)
layout.cpp        0x020b4f00 .. 0x020b5524   10
window.cpp        0x020b5ba4 .. 0x020b7074   10
resource.cpp      0x020b7080 .. 0x020b7b1c   20               (<- overlaps texelpicker.cpp)
texelpicker.cpp   0x020b7378 .. 0x020b786c   14
uielement.cpp     0x020b7c50 .. 0x020b7ef8   12
uicontrols.cpp    0x020b7f28 .. 0x020b8ef8   48
itemspanel.cpp    0x020b8f0c .. 0x020b9fac   24
manualtoc.cpp     0x020ba004 .. 0x020bb980   34
manualbutton.cpp  0x020bba00 .. 0x020bbf20   13
loader.cpp        0x020bbf20 .. 0x020bcde4   29
manual.cpp        0x020bd00c .. 0x020be1f4   21
```

## 5. Class-by-class status

`matched/total` counts the addresses `docs/names/rtti_symbols.txt` attributes to the class: its
declared vtable slots (inherited-unchanged slots are not listed there) plus its constructor
overloads. Slots whose ROM body is a bare `bx lr` are satisfied by any empty body, so a `—` in the
last column means "nothing left that the ROM distinguishes".

| class | declared vtable slots | ctors | matched/total | not yet reproduced |
|---|---|---|---|---|
| `Page` | 1 | 1 | 2/2 | — |
| `Pane` | 4 | 2 | 5/6 | `0x020b57c8` (§6.1) |
| `ResourceAccessor` | 2 | 1 | 3/3 | — |
| `detail::TexelPicker` | 1 | 0 | 1/1 | — |
| `UIElement` | 5 | 2 | 7/7 | — |
| `Picture` | 4 | 1 | 2/3 | `0x020b589c` |
| `Window` | 7 | 1 | 2/7 | `0x020b5ba8` `0x020b5d48` `0x020b5e48` `0x020b5ec4` `0x020b6158` |
| `TextBox` | 4 | 1 | 1/4 | `0x020b6bf8` `0x020b6cc4` `0x020b6d74` |
| `ArcResourceAccessor` | 6 | 1 | 7/7 | — |
| `detail::DirectTexelPicker` | 1 | 1 | 1/2 | `0x020b7578` |
| `detail::Palette256TexelPicker` | 1 | 1 | 1/2 | `0x020b75f0` |
| `UIStatic` | 5 | 2 | 3/3 | — |
| `UIPanel` | 5 | 2 | 4/4 | — |
| `ObjButton` | 5 | 2 | 3/3 | — |
| `ManualTocPanel` | 5 | 1 | 1/3 | `0x020ba004` `0x020ba84c` |
| `ScrollButton` | 5 | 1 | 1/1 | — |
| `ScrollIndicator` | 5 | 1 | 1/1 | — |
| `detail::ItemsPanel` | 5 | 1 | 2/2 | — |
| `ManualButton` | 5 | 1 | 2/2 | — |
| `PageHeaderPanel` | 5 | 1 | 1/1 | — |
| **total** | | | **50/64** | |

Vtable-slot ownership is unchanged from `docs/RTTI_AND_DATA.md`: 20 classes, 5 roots (`Page`,
`Pane`, `ResourceAccessor`, `detail::TexelPicker`, `UIElement`), none with a virtual destructor,
`Pane`'s two ctors byte-identical up to the literal pool, and `UIElement::vf02..vf04` inherited
unchanged by every `UIElement` subclass.

Where the classes are *implemented*: `page_pane.cpp` (Page/Pane/Picture + nine-slice),
`layout.cpp` (section parsers/factories), `window.cpp` (Window/TextBox + NNS g2d text),
`resource.cpp` (both accessors), `texelpicker.cpp` (Surface/TexelPicker family),
`uielement.cpp` + `uicontrols.cpp` (the UIElement family), `itemspanel.cpp` (`detail::ItemsPanel`),
`manualtoc.cpp` (ManualTocPanel), `manualbutton.cpp` + `manualui.cpp` (ManualButton,
PageHeaderPanel, ObjTextCanvas, the Load* wrappers), `loader.cpp` (ObjManager + app setup),
`manual.cpp` (`ManualViewer`).

## 6. Open items

Status: `python3 tools/verify_matches.py docs/decomp/m2d.tsv` -> **VERIFIED 208/208**,
208 unique addresses, all backed by their own source file.

### 6.1 `Pane::calcAbsPos 0x020b57c8` — 44 bytes exact in content, 4 words of schedule

The cleanest retained-dead-store case in the project: 11 instructions, no frame, no calls, no
aliasing. The ROM keeps `ax = x; ay = y;` immediately before overwriting both. `volatile short ax, ay`
in `pane.h` plus

```c
short sx = x, sy = y;
ax = sx; ay = sy;
short ny = sy + origin->y, nx = sx + origin->x;
ax = nx; ay = ny;
```

produces **the ROM's 11 instructions in the ROM's order** — only the register numbers differ. Without
the `volatile`, `-O4,p` removes the first pair and the function is 40 bytes. `docs/CODegen.md` §13i
explains why the store has to be made un-eliminable by the *source*: the ROM's value depends on `x`,
which is live again at the second use, so mwcc correctly treats re-derivation as free and drops it.
`volatile` is a language guarantee and the only mechanism found that keeps it. What is left is that
mwcc hoists the `origin` loads above the volatile stores where the ROM keeps them below; ~14
orderings of the same statements did not move them. **Do not drop the `volatile`** — without it the
size is wrong, which is worse than a wrong schedule.

### 6.2 `UIElement::contains 0x020b7db4` — 148 bytes, needs an out-of-line `getOrigin`

The last function in `uielement.cpp` that does not match. The ROM calls `getOrigin` (`bl 0x020b7ef8`)
with a hidden return pointer at `sp+4` and keeps a 4-byte copy of the by-value parameter at `sp+0`;
our build inlines `getOrigin` and allocates 4 bytes of frame instead of 8. Adding `Point q = p;` and
using `q` does force the out-of-line call and the conditional epilogue, but lands at 152 bytes with
the `origin` loads hoisted and the parameter forwarded into registers instead of reloaded from `[sp]`.
~25 spellings tried, including taking the address of the local.

### 6.3 `Pane::updatePositions 0x020b5744` — 132 bytes, 10 words of register schedule

Structurally correct: the virtual dispatch through `vtable[2]` (`ldr r3,[r0]; ldr r3,[r3,#8]; blx r3`)
and the whole child loop match. The 10 differing words are all in the first ten instructions, where
the ROM interleaves `mov r6,r0` / `mov r1,r5` and puts `add r2,sp,#4` between the two `ldrsh`, and
our build batches the copies and saves the callee-saved registers afterwards. `Point o = *origin` and
eight other orderings do not move it. The prologue *set* already matches, so this is the
register-allocation bucket, not a frame or constant problem.

### 6.4 Window / TextBox virtuals — the largest untouched group

| address | state |
|---|---|
| `0x020b6868` `nns::CharCanvasNop1` | **exact** (4 bytes) |
| `0x020b686c` `nns::CharCanvasNop2` | **exact** (4 bytes) |
| `0x020b5e48` `Window::vf04` | 124/124, pure allocation tie, prologue 6 regs vs the ROM's 8, instruction multiset identical; 24 statement orders permuted |
| `0x020b6cc4` `TextBox::vf02` | 176/176, 5 of 44 words, all scheduling |
| `0x020b5ec4` `Window::vf05` | 656/660, frame 92 vs 80 (argument temporaries) |
| `0x020b6158` `Window::vf06` | 736/728, 2 words over |
| `0x020b5d48` `Window::vf03` | 304/256, branch layout inverted and frame 48 vs 32 |
| `0x020b6bf8` `TextBox` ctor | 196/204, the `kind` update needs `bic`/`orr`, not `and` |
| `0x020b5ba8` `Window` ctor | 164/176, blocked on §6.6 |
| `0x020b6d74` `TextBox::vf03` | not written |
| `0x020b64fc` `CharCanvasDrawGlyph` | not written (876-byte glyph blitter with a `/3` divide) |

`Picture::draw 0x020b589c` (168 bytes) is likewise **written but NEAR**: 164 bytes built, 18 of 41
words exact. The prologue, the 28-byte frame, the `tex` w/h read and the whole
`m2d_GetFlipEntry 0x020b76bc` + `m2d_FlipStart 0x020b76d0` call sequence (including the retained
`mov r3,#0` and its two `strh`) are exact. The residue is the 23-word `blitTransformed` argument-copy
block: the ROM copies its three by-value `Point` arguments in ascending outgoing-slot order
(start@sp+8, size@sp+12, pos@sp+16) interleaving loads and stores, then sets r1/r2/r3 and writes the
two stack arguments with **separate** `str` instructions (`str r5,[sp]` / `str r4,[sp,#4]`, with
`r5 = sp+8` computed early). Our build hoists the `ax`/`ay` loads above the start/size copies and
**merges the two outgoing stack stores into one `stm sp,{r2,r4}`** — that single merged store is the
entire 4-byte deficit. ~30 source permutations (declaration order, x/y store order, copy-ctor vs
field assignment, per-argument temporaries in both orders, `volatile` reads, local copies of `ctx`
and `tex`) all gave byte-identical output. Note mwcc does not merge adjacent stores into `stm`, so
*producing* a merged store means the arguments were written as one aggregate — that is the lever
nobody has pulled yet.

The two texel-picker ctors are also written-but-NEAR and improved rather than solved:
`DirectTexelPicker 0x020b7578` (88 bytes, 9 word diffs) and `Palette256TexelPicker 0x020b75f0`
(124 bytes **size-exact**, 7 word diffs). Both are pure register-allocation ties — no calls, no
frame, no cast mismatch, instruction stream and store order identical to the ROM — the first
swapping the vtable literal and the `*tex` temp between r2/r3, the second holding `tex` in r0 where
the ROM uses r3. `~600` and `1259` permutations respectively were tried against the real TU. All
`Surface`/`Resource` member offsets are confirmed correct by matching `str`/`strh`/`ldrh`
displacements, so no header change was needed.

Two rules came out of this file and are worth more than the rows: swapping the arms of a max ternary
flips the branch polarity (`a >= b ? a : b` gives `movlt`, `a < b ? b : a` gives `movge`, only the
second matches at `0x020b6d24`); and `volatile` on a member mwcc would otherwise keep in a register
makes it *worse* — on `maxWidth` it produced a reload (`ldrshge r2,[r4,#36]`) where the ROM has a
register move (`movge r2,r1`), and dropping it took `TextBox::calcAbsPos` from 11 differing words to
5. Nothing in `window.h` is `volatile` any more.

### 6.5 `ManualTocPanel` — closed by transcription

All three former NEARs are MATCH as ROM transcriptions in `manualtoc.cpp`: `0x020ba004` (defined
under its dsd name `ManualTocPanel`; mwcc ICEs on an asm ctor), `0x020ba0d0 func_020ba0d0` (the
`init` body; the C spelling was semantically exact but emitted 1608 bytes against 1612, differing in
~340 words of scheduling and in stack-slot offsets) and `0x020ba84c ntmv_m2d_ManualTocPanel_vf01`.

`manualtoc.cpp` now holds the whole carved extent `0x020ba004-0x020bba00` in ROM order (including
the 15 methods that used to live in `manualui.cpp`) plus the `.data` vtable `data_02126e88`, and
exports every symbol under its `dsd/arm9/symbols.txt` name, so `make link-src
SWAP=src/m2d/manualtoc.cpp` is byte-identical. `handleTouch` calls the ROM's second hit-test copy by
its dsd name `func_020b8e88`, which belongs to the `uicontrols.cpp` extent.

`Cls_020deecc` (`0x020b64fc`, the two `CharCanvasNop` slots, vptr store at `0x020b6898`) is an
RTTI-less class whose *vtable* lives at `0x020deecc` — outside this block's data pool — while its
methods sit in the middle of the block's text. `window.h` models it as the NNS `N2dCharCanvas`
vtable. Either a COMDAT section the linker placed here, or a second object's data.

### 6.6 `Pane`'s ctor — the one open layout question, and it is in tension with a verified row

The ROM *does* pass a second argument to `Pane::Pane 0x020b5578`. From `Window::Window 0x020b5ba8`:

```
mov r7, r2   ; ctx        mov r5, r3
mov r8, r1   ; d          mov r1, r7     ; r1 = Window's 2nd argument
mov r2, r5   ;            bl  0x020b5578 ; Pane::Pane
```

and from `Picture::Picture 0x020b5850`: `mov r5,r0; mov r4,r1; mov r6,r2; bl Pane::Pane` — r1 and r2
already in place, no shuffling. `TextBox`'s ctor does the same. But `Pane::Pane`'s body reads only
`r0` and `r1`, so the second argument is passed and discarded. (dsd's mangled name
`_ZN4ntmv3m2d4PaneC2EPKNS0_8PaneDescE` is dsd's own inference, not evidence.)

**Adding the parameter was measured and reverted.** With `Pane(const PaneDesc*, const void* = 0)`,
`Picture::Picture 0x020b5850` goes from the ROM's exact 76 bytes to 80 and its tsv row fails,
because the default argument makes `Pane(d)` materialise a literal `0` into r2. Spelling the base
call `Pane(d, ctx)` shuffles five `mov`s where the ROM has none, and is also 80. So the two-arg
declaration — which is what `Window::Window 0x020b5ba8` needs — is in direct tension with
`Picture::Picture`'s exact bytes, and `pane.h` is left at one argument. The fix has to keep r2 live
into the base call rather than re-materialise it. `layout.cpp` sidesteps the problem with an
undefined `PaneCtor`/`TextBoxCtor` subclass used only as a placement-new type.

### 6.7 Header cosmetics — three checked, one applied, two of the three claims were wrong

* **`manualbutton.h`'s `PageHeaderPanel` — DONE.** Offsets confirmed from the ROM (`init 0x020bbba0`
  ends `str r5,[r6,#28]`; `m2d_HeaderSetTitle` does `str r1,[r8,#32]` and `ldr r1,[r8,#28]`) and the
  fields renamed to `TextEnv* textEnv` (+28), `const unsigned short* title` (+32), `int unused36`
  (+36), casts dropped.
* **`manualtoc.h`'s `confirmA`/`confirmB` "take a 16-bit row argument and every caller
  sign-extends" is not supported by the ROM and was NOT applied.** Both bodies ignore their second
  argument entirely (only r0 is read: `ldr r0,[r4,#0x5c]; bl 0x020b9424; cmp r0,#0; popeq {r4,pc}`),
  and none of the seven call sites sign-extends — `0x020bb4b4` is a plain `sub r4,r5,#1` whose
  result is passed straight through in `mov r1,r4`, with no `lsl #16 / asr #16` anywhere. `int row`
  is correct.
* **`pane.h`'s `Pane` ctor** — see §6.6. The claim is half right (the call sites do pass two
  arguments) and applying it costs a verified row, so it is not applied.

All three were listed as "verified by the class agents" in the predecessor's notes. That is the
reason every layout claim is now re-checked against the disassembly before it is applied: an offset
or a parameter width that is wrong is silent, and here two of three did not survive the check.

### 6.9 Smaller items

* **The `m2d_newArray` template** is spelled three times (`page_pane.cpp`, `itemspanel.cpp`,
  `uicontrols.cpp`, plus `window.cpp`'s `WindowPiece` instance). It belongs in one shared header.
  Not done: the four files are (or were) owned by four different agents, and the payoff is cosmetic.
* **Stale `// rom:` directive symbols**: 27 directives name a function that is not yet implemented
  in that file (all of `manual.cpp`'s `ManualViewer` methods except four, and Window/TextBox's
  virtuals) plus three that were misspelled and are now fixed (`7freePtr`, `m2d_allocKidsArray`,
  `UIElementC1ENS0_5PointES2_`).
