# Cluster `0x0204cb74-0x0204ebdc` — the map screen's tile-attribute / tilemap block allocator

32 functions, 8260 bytes, all ARM, all in one translation unit
(`src/regions/regiona17.cpp`, carved unit `docs/decomp/regiona17.tsv`).

## 1. What the subsystem is

**A map-screen (overworld / dungeon-map) background tile allocator.** It converts tile
descriptors loaded from per-layer records into 16-bit BG tile attributes, keeps three
ordered lists of the tiles currently resident on screen, and pushes attribute/palette
changes into the two places the hardware consumes them: `func_02021A94` (the BG tilemap
blitter) and `func_02029DF4` (the palette blitter).

Nothing in the block references a vtable, a constructor, or a `Cls_*` symbol — verified by
disassembling the whole range and by grepping every literal pool word. It is a flat,
data-driven screen subsystem, not a class. The single entry point is `MapScreen_Init`
(`0x0204CDD8`), which resets five global blobs, runs `0x0204D650` and `0x0204DF84`, uploads
two 0x40-byte blocks to VRAM at `0x0600CC00`/`0x0600D000`, and then sweeps the full
64x64 tile grid twice.

## 2. The evidence

### 2.1 The two output primitives pin the domain

`func_02021A94` is the only callee this block uses that indexes
`0x6000 + 0x2000` inside itself:

```
02021ab8: add  r1, r1, #0x6000     ; tilemap base
02021abc: ldrh r1, [r1, #4]       ; 0x6000 + tilemap*2 + 4  = BGxCNT attribute word
02021ad8: add  r2, r2, #0x2000     ; palette base
```

That is the Nitro BG tilemap + palette window, so the halfword this block keeps passing
around is a **tile attribute**, not a colour or a coordinate. `func_02029DF4` is its
palette-side twin. Every value produced by `MapTile_BlitTile` (`0x0204E634`) is
`((y >> 4) << 6) | (x >> 4)` — the standard 32x32 tilemap index built from a pixel pair —
plus bits 10-11 (palette bank) and bits 12-15 (VRAM offset / flags). Bits 12-13 are
0x1000/0x2000 "layer" and "already drawn" flags, set and tested by this block itself.

### 2.2 The tile descriptors are 4 bytes, and the attribute is their product

`MapTile_FillTileSlots` (`0x0204D788`) reads a packed stream and writes it into 32 free
slots at `0x02134C30`:

```
attr = (u8)p[0] | ((u8)p[1] << 6)          ; tile index
pal  = (p[2] & 0x1f) | ((n << 5) & 0xe0)   ; palette id | group tag
aux  = p[3]                                ; second palette id, 0xFF = "not resident"
```

`0xFFFF` in the attribute halfword is the free marker, and `0xFF` in each palette byte is
the not-resident marker — the same convention `MapTile_UpdateLiveTiles` (`0x0204E958`) tests
and the same one `MapTile_FlushLiveTiles` (`0x0204E8E0`) redraws. So `0x02134C30`,
`0x02134F30`, `0x02134FF0` and `0x021350B0` are four arrays of the same 4-byte record.

### 2.3 The 64-byte blobs are permutations, not data

`MapTile_ShuffleSlots` (`0x0204D650`) fills `0x021349E8` and `0x02134A28` with
`0,1,2,...,63`, then Fisher-Yates shuffles them backwards using `Rand32()`
(`0x0208455C`) — **except** for layers 5 and 6, where it instead writes the 3x3
transpose `i + j*3` into the first nine entries of the second blob. Both are read only
through a `(cursor + 1) & 0x3f` walk in `MapTile_FindEntry` (`0x0204D950`) and
`MapTile_SelectEntry` (`0x0204DCC4`), which compare the permuted index against a per-layer
count from `0x02103D78` and skip while `count <= index`. A permutation table walked with a
modular cursor is the round-robin allocator for the layer records.

### 2.4 The layer records carry a mode tag in the top two bits

`0x02103DA4` is a table of pointers to 8-byte records `{u32 payload; u32 flags}`. The
search loops in `0x0204D950` and `0x0204DCC4` all contain

```
cmp  rX, rY, lsr #30          ; == (rY == (X >> 30))
```

so the top two bits of the second word are a **mode tag**, and the low 32 bits are a
bitmap of which live lists may claim the record (`tst r1, r8, lsl r7` with `r7 = arg & 31`).
`MapTile_PickByte` (`0x0204DAF4`) supplies the mode the search compares against. The
sticky byte at `0x0216F820` (bits 4/5/6) lets the caller pin the choice instead of scanning.

### 2.5 The VRAM traffic confirms tile blobs, not sprites

`MapScreen_Init` copies `0x40` bytes to `0x0600CC00` and `0x0600D000` from
`GameContext::getData(0xa4) + ((players[active].slot & 0xf) >> 2) * 0x80` — a 0x80-byte
half selected by the low nibble of a per-player field at `0x0212CF3B + 0x94*n + 0x8B`.
`0x0600CC00` is OBJ character VRAM in the 3DS layout; a 0x40-byte unit is 16 tiles of 4bpp
or 8 tiles of 8bpp. `MapTile_FlushPendingTiles` (`0x0204D3AC`) repeats the same two copies.

## 3. Structure map

| address | name | what it does |
|---|---|---|
| `0x0204CB74` | `MapTile_DrawAttrPass1` | gate on layer + record byte {2,12}; blit palette 0xB1/0xBB at size 0x4000, or 0xBF/0xC9 at 0x8000 |
| `0x0204CC40` | `MapTile_DrawAttrPass2` | same gate, record-byte set {1,2,8,9,11,12}; only kind 0x82 |
| `0x0204CD30` | `MapTile_PickGroup7` | counts slots whose `pal` is `(group<<5)|7`, picks one, marks it `aux=0x10` |
| `0x0204CDD8` | `MapTile_ScreenInit` | the entry point; two 64x64 sweeps over the tile grid |
| `0x0204D380` | `MapTile_SetCursor` | pending-tile cursor at `0x0216F820+4` |
| `0x0204D3AC` | `MapTile_FlushPending` | replay the pending list, upload the player tile blob, clear the cursor |
| `0x0204D50C` | `MapTile_ResetLayerTable` | repoint `0x02134968` at the layer record |
| `0x0204D5A4` | `MapTile_ResetLayerTable_Hdr` | the same against the fixed `0x020FD938` blob |
| `0x0204D634` | `MapTile_GetEntryField` | `g_02134968[i] ? g_02134968[i][f] : 0` |
| `0x0204D650` | `MapTile_ShuffleSlots` | the two 64-byte permutations; clears resident/pinned |
| `0x0204D788` | `MapTile_FillTileSlots` | packed stream -> free slots |
| `0x0204D834` | `MapTile_RegisterResident` | append to the resident set |
| `0x0204D888` | `MapTile_IsPinned` | search the pinned set |
| `0x0204D8C8` | `MapTile_InPairTable0` | 2-pair lookup in `0x02103CD4` |
| `0x0204D90C` | `MapTile_InPairTable1` | 2-pair lookup in `0x02103CD8` |
| `0x0204D950` | `MapTile_FindEntry` | the permuted round-robin search |
| `0x0204DAF4` | `MapTile_PickByte` | `Rand32() & 7` into an 8-byte-stride table |
| `0x0204DB38` | `MapTile_BindLayerEntries` | bind each per-player entry |
| `0x0204DCC4` | `MapTile_SelectEntry` | sticky-bit dispatch, else scan |
| `0x0204DF84` | `MapTile_ApplyEntry` | apply the selected entry; reset the 4-slot rect |
| `0x0204E0F8` | `MapTile_RotateRing` | 4-way Rand32()-chosen rotation of a u16 ring |
| `0x0204E3E0` | `MapTile_MakeRotTable` | allocate + fill + rotate a w*h ramp |
| `0x0204E49C` | `MapTile_GetCachedRot` | 8-entry cache for the above |
| `0x0204E58C` | `MapTile_ClearCache` | zero the 8 records |
## 4. Status

`python3 tools/verify_matches.py docs/decomp/regiona17.tsv` — **7 MATCH, 25 NEAR**, all 32 at exact or
near-exact size. Per-row reasons are in the TSV's notes column. The MATCH set is:

`0x0204CB74`, `0x0204CC40`, `0x0204D50C`, `0x0204D5A4`, `0x0204D634`, `0x0204D888`,
`0x0204E70C`.

The NEAR rows fall into three groups, all of them codegen-shape problems rather than
misunderstood semantics:

1. **Register-allocation ties** (`MapTile_PickGroup7`, `MapTile_InPairTable0/1`,
   `MapTile_ClearCache`, `MapTile_SelectPalette`) — exact size, one to twelve words
   differing, same instruction stream in a different register.
2. **Frame width** — the prologue is one or two callee-saved registers narrower or wider
   than the ROM's, which shifts every offset after it. `MapTile_ScreenInit`,
   `MapTile_SelectEntry`, `MapTile_UpdateLiveTiles`, `MapTile_AddLiveTileRaw` and others.
3. **Retained dead stores / CSE** — `MapTile_SetCursor` keeps a dead reload of
   `g_0216F820+8` that mwcc eliminates; `MapTile_FillTileSlots` and `MapTile_ShuffleSlots`
   differ in how many loop-invariant derivations survive.

## 5. Reproducing

```sh
python3 tools/codegen_matrix.py src/regions/regiona17.cpp --versions dsi/1.2p1
python3 tools/verify_matches.py docs/decomp/regiona17.tsv
```

`codegen_matrix.py` reports under relocation masking only; `verify_matches.py` additionally
masks the sites where the linker rewrote `bl` to `blx` (the ARM-caller / Thumb-callee sites
in `dsd/arm9/relocs.txt`). Four of the seven MATCH rows here are `blx` sites, so a
`codegen_matrix` MISMATCH on them is expected — `verify_matches` is the acceptance gate.
