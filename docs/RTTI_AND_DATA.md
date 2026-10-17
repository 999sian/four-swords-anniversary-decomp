# What the ARM9 gives us for free

Reverse engineering this ROM is much easier than usual: the binary carries a fair amount of
self-describing data in its read-only section.

## C++ class names (Itanium RTTI)

20 classes survive, all in the engine namespace **`ntmv::m2d`** (the `m2d` sub-namespace is a
2D UI/resource framework):

```
ntmv::m2d::UIElement          ntmv::m2d::UIPanel      ntmv::m2d::UIStatic
ntmv::m2d::Picture            ntmv::m2d::TextBox      ntmv::m2d::Window
ntmv::m2d::Pane               ntmv::m2d::Page
ntmv::m2d::ObjButton          ntmv::m2d::ScrollButton  ntmv::m2d::ScrollIndicator
ntmv::m2d::ManualButton       ntmv::m2d::ManualTocPanel ntmv::m2d::PageHeaderPanel
ntmv::m2d::ResourceAccessor   ntmv::m2d::ArcResourceAccessor
ntmv::m2d::detail::TexelPicker
ntmv::m2d::detail::DirectTexelPicker
ntmv::m2d::detail::Palette256TexelPicker
ntmv::m2d::detail::ItemsPanel
```

Only the UI framework emits RTTI; the gameplay code does not, so this is not the whole class
list. To re-demangle after new finds:

```sh
grep -ao 'N[0-9A-Za-z_$.]*E' extract/arm9/arm9.bin | sort -u | sed 's/^/_Z/' | llvm-cxxfilt -n
```

### Recovered class structure (`python3 tools/rtti.py`)

`tools/rtti.py` decodes the type_info objects (name-string back-references) and vtables straight
from `arm9.bin`, cross-checked against `dsd/arm9/{symbols,relocs}.txt`. Output goes to
`docs/names/rtti_symbols.txt` (dsd `symbols.txt` style, `# conf=` per line).

ABI facts observed (all verified from the bytes):

- type_info = `{vptr, name*[, base_typeinfo*]}`; `__class_type_info` vptr `0x020DFAF0`,
  `__si_class_type_info` vptr `0x020DFAE0`. Type-name strings and type_info objects are
  interleaved with the vtables at `0x02126A38..0x02126F90`. No multiple-inheritance
  (`__vmi_class_type_info`) classes among the 20.
- vtable = `[0][typeinfo*][slot0..]`; the object stores the *address point* (`vtable+8`).
  Every slot of all 20 vtables is an exact dsd function entry, all ARM (no exceptions).
- **None of the 20 classes has a virtual destructor** (no vtable slot resets a vptr) and the
  `Pane`, `UIElement`, `UIStatic`, `UIPanel`, `ObjButton` each have two ctor overloads
  (`Pane`'s two are byte-identical up to the literal pool; `UIElement`'s second copies two rects).
- Slot sharing: `UIElement` vf02..vf04 (`020B7E48`, `020B7E5C`, `020B7E70`) are inherited
  unchanged by every UIElement subclass; `Pane` vf01/vf02 by `Picture`, vf01 by `TextBox`.
  Empty (4-byte `bx lr`) slots: `Pane::vf03`, `ResourceAccessor::vf00`, `UIElement::vf00`.

```
ntmv::m2d::Page                       (root, 1 virtual)
ntmv::m2d::Pane                       (root, 4)
  |-- Picture   (4)   |-- TextBox (4)   `-- Window (7)
ntmv::m2d::ResourceAccessor           (root, 2)
  `-- ArcResourceAccessor (6)
ntmv::m2d::detail::TexelPicker        (root, 1)
  |-- DirectTexelPicker (1)   `-- Palette256TexelPicker (1)
ntmv::m2d::UIElement                  (root, 5)
  |-- UIStatic (5)
  |     `-- PageHeaderPanel (5)
  |-- UIPanel (5)
  |     |-- ScrollButton (5)  |-- ScrollIndicator (5)  `-- detail::ItemsPanel (5)
  |-- ObjButton (5)
  |     `-- ManualButton (5)
  `-- ManualTocPanel (5)                (derives UIElement directly, not UIPanel)
```

5 roots, 20 vtables, 81 slots = 20 new + 20 overrides + 41 inherited-unchanged
(40 distinct virtual functions). `ntmv::m2d::` prefix omitted in the table; ctor addresses are
`func_XXXXXXXX`; `*` = references the vptr but is not a plain ctor (`TexelPicker` is used from two
large routines, `0x020B771C`/`0x020B786C`, no vptr store to `[this]`).

| class | base | typeinfo | vtable | virt. (new/ovr/inh) | ctors | obj size ≥ |
|---|---|---|---|---|---|---|
| Page |  | `02126a38` | `02126a40` | 1 (1/0/0) | 020b4e60 | 0x1e |
| Pane |  | `02126a64` | `02126a80` | 4 (4/0/0) | 020b5578, 020b55d8 | 0x18 |
| Picture | Pane | `02126a9c` | `02126abc` | 4 (0/2/2) | 020b5850 | 0x25 |
| Window | Pane | `02126ad8` | `02126af8` | 7 (3/3/1) | 020b5ba8 | 0x25 |
| TextBox | Pane | `02126b20` | `02126b40` | 4 (0/3/1) | 020b6bf8 | 0x45 |
| ResourceAccessor |  | `02126b58` | `02126b80` | 2 (2/0/0) | 020b7100 | 0x4 |
| ArcResourceAccessor | ResourceAccessor | `02126ba0` | `02126bac` | 6 (4/2/0) | 020b7218 | 0x105 |
| detail::TexelPicker |  | `02126c08` | `02126c10` | 1 (1/0/0) | 020b771c\*, 020b786c\* | 0x4 |
| detail::Palette256TexelPicker | detail::TexelPicker | `02126c40` | `02126c28` | 1 (0/1/0) | 020b75f0 | 0x15 |
| detail::DirectTexelPicker | detail::TexelPicker | `02126c1c` | `02126c34` | 1 (0/1/0) | 020b7578 | 0x15 |
| UIElement |  | `02126ce0` | `02126d00` | 5 (5/0/0) | 020b7c50, 020b7c80 | 0x11 |
| UIStatic | UIElement | `02126d1c` | `02126d40` | 5 (0/1/4) | 020b7f28, 020b7f50 | 0x18 |
| UIPanel | UIElement | `02126d5c` | `02126d7c` | 5 (0/2/3) | 020b8020, 020b804c | 0x1a |
| ObjButton | UIElement | `02126d98` | `02126dbc` | 5 (0/1/4) | 020b826c, 020b829c | 0x1a |
| ScrollButton | UIPanel | `02126dd8` | `02126e00` | 5 (0/0/5) | 020b8408 | 0x22 |
| ScrollIndicator | UIPanel | `02126e1c` | `02126e28` | 5 (0/0/5) | 020b8784 | 0x20 |
| ManualTocPanel | UIElement | `02126e68` | `02126e80` | 5 (0/2/3) | 020ba004 | 0xaf |
| detail::ItemsPanel | UIPanel | `02126e74` | `02126eb8` | 5 (0/1/4) | 020b8f0c | 0x3d |
| ManualButton | ObjButton | `02126f08` | `02126f30` | 5 (0/1/4) | 020bba00 | 0x2a |
| PageHeaderPanel | UIStatic | `02126f4c` | `02126f58` | 5 (0/0/5) | 020bbb78 | 0x24 |

"obj size ≥" is only a lower bound (highest `[this+off]` a ctor, or its base ctor, writes
directly; helper callees such as Pane's `0x020B5638` are not followed) — inference, not a
measured `sizeof`. No ctor call site does `mov r0,#size; bl new` (objects are embedded/stack
allocated), so exact sizes need Ghidra data-flow.

Field facts read from ctors (inference from stores): `UIElement` = `{vptr; s16 x4,y6,x8,y10
(rect-ish); s16 @12,@14; u8 @16 (flag bit0 tested in vf01)}`; `UIStatic` adds `s32 @20 = -1`.
`ArcResourceAccessor`: `s16 @0x102 = 0`, `u8 @0x104 = 0` (object ≥ 0x105 bytes).

#### RTTI-less vtables (non-`ntmv::m2d` classes)

RTTI-less classes use `[0][0][slots...]` (offset-to-top 0, null typeinfo) and are found by
scanning `0x020C8DE0..0x02127600` for such arrays whose address point is a literal-pool target
in code. Result: **62 candidates, 412 slots; 55 confirmed** by an `ldr rX,=addr; str rX,[obj,#off]`
sequence in the referencing function (the other 7 — `020C90C0`, `020DBCAC`, `020DC918`,
`020F2B14`, `02115724`, `0211AAD0`, `02127204` — have no vptr store: jump/callback tables).
They are **not obviously gameplay classes**: the ctors/dtors lie in `0x0204A258..0x020C836C`,
nearly all in `0x0208BEAC..0x020AD070` (adjacent to `DataManager.cpp`/`DatalinkReader.cpp` and
the WM strings: data manager / loader layer, wireless). Only a handful of installers sit below
`0x02080000`. [INFERENCE] the main game code is therefore C-style (callback/state tables such as
the `0x02084F55`/`0x02084A21` pair repeating through `0x020D0xxx`), not virtual-dispatch based;
if gameplay classes exist they either avoid vtables or are reached through the 55 above.

Notable structures (all listed by the script; placeholders `Cls_<vtable addr>` in
`rtti_symbols.txt`):

- `0x0211AF74` (25 slots) looks like a *command queue/dispatcher*: slots 0..22 are virtual
  methods (e.g. slot 1 `0208E6BC` builds a command object whose vptr is `0x0211AD5C`), slots
  23/24 are its dtor + deleting dtor (`0208E3F8`, `0208E420`; ctor `0208E3B4`). The **18 six-slot vtables
  `0x0211AD34..0x0211AF54`** (stride `0x20`, one ctor each, `0208E6BC`…`0208F21C`) are its 18
  command classes, with no shared slots (18 different implementations of one 6-method interface).
- Small 2-slot vtables (`0x0211ABC4`, `0x0211AD24`, `0x0211C6E0`, `0x0211EE28`, `0x0212497C`, …)
  are pure dtor/deleting-dtor pairs (both slots reset the vptr) — classes whose only virtuals
  are the destructors. In this CodeWarrior ABI the two dtor slots are complete-dtor then
  deleting-dtor (the latter additionally calls `0x0200C748`, presumably `operator delete`).
- Multiple inheritance: `0x021249A4` (22 slots) + `0x02124A04` (18 slots) are stored at
  `[this]` and `[this+4]` by the same ctor (`020A4F44`); `0x0211ED28`/`0x0211ED88`
  (18 slots each) are stored into a static singleton by `0208DA4C`
  (`0x0211ED88` at `+0x80`, `0x0211ED28` at `+0x108` and `+0x144`) (embedded sub-objects with vtables at fixed offsets).
- 7/8-slot family `0x02124AF0..0x0212640C` (ctors `020A8F80`, `020AAB80`, `020A74FC`,
  `020AB524`, `020AD070`) with 1-slot secondary vtables — a small polymorphic hierarchy
  (guessed parent links only share 2 slots; not reliable).

## Data-driven content system

`0x0211AB34` onwards: a name table for a data layer that loads external banks —

```
loadBank   loadGroup   loadSequence   loadSequenceArchive   archive
getSize    getCount    getDataSize    getDataBuffer         validate
DataManager.cpp   DatalinkReader.cpp
```

`DataManager.cpp` / `DatalinkReader.cpp` are `__FILE__` strings from assertion macros, so those
two translation units are where the bank/sequence loading lives.

## Virtual filesystem

The ARM9 contains the data-file directory listing (so the loader can address files without the
NDS filesystem), e.g. `\knife_sound.bin`, `pat.bin`, `zeldat.bin`, `zelmap.bin`,
`font_ltn.nftr`, and every per-language variant (`zeldat_eu_en.bin`, `zeldat_us_sp.bin`,
`zeldat_jp.bin`, …), plus the script files `./subtask.cmp`, `./subtask_eu_fr.cmp`, …

Assets inside the compressed NARC use the `M2U:` prefix:
`M2U:/data/obj/nlv_skin.NCGR`, `M2U:/data/snd/sound_data.sdat`, `M2U:/data/nttf/wallpaper`.

Save files: `dataPub:/savedata/all.dat`, `dataPub:/savedata/backup.dat` — a DSiWare-style
public-data partition.

## Nintendo WiFi

`WM_Enable`, `WM_StartMP`, `WM_StartDataSharing`, `WM_SetGameInfo`, `WM_Disconnect`, … — the
DSi/3DS build has full Nintendo WiFi support (the original 2004 game's local multiplayer plus
the online infrastructure the 2025 release carries).

## Assertion macro

`Assertion (%s) failed in \"%s\", function \"%s\", line %d\n` — plain `assert()`-style checks, so
some function names and file names may still be recoverable from the data they reference.
