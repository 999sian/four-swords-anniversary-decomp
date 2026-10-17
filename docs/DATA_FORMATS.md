# Data files

The ROMs contain 29/25/21 root-level NitroFS files in PAL/USA/JPN. The
A local source inventory is generated from the user's original dump by
`python3 tools/rom_rebuild.py capture <original.nds> --region <region>`:
`rom_assets/<region>/manifest.tsv` records filename, original ROM range,
size, and SHA-256. Payload sources total 12,851,320 / 12,507,484 /
12,150,188 bytes per region. KMSG and `pat.bin` use structured JSON sources
serialized by `tools/formats/`; other payloads are exact binary files in the
ignored local assets directory.
FNT/FAT are regenerated from the manifest and checked against the recorded
layout. The full per-file inventory is in those three manifests.

| file | size | container | parser | status |
| --- | --- | --- | --- | --- |
| `all.kmsg` / `eu.kmsg` | 367312 / 209680 | KMSG | `kmsg.py` | fully decoded; writer byte-exact |
| `subtask.cmp`, `subtask_eu_{en,fr,gr,it,sp}.cmp` | 284448 / ~28000 | LZ11 → offset table → NNS G2D files | `nitro.py` | container + G2D headers verified; G2D content not rendered |
| `zelmap.bin` | 1083100 | offset table, per-entry LZ11 | `zelbin.py` | container verified; room/tileset structure decoded (rendered) |
| `zeldat.bin`, `zeldat_eu_*.bin` | 1768572 / ~62000 | offset table, per-entry LZ11 | `zelbin.py` | container verified; entry roles mostly decoded |
| `pat.bin` | 76024 | pointer tables + OAM part-list pool | `patbin.py` | fully decoded; round-trips byte-exact |
| `m2dres_narc.blz` | 42632 | BLZ → NARC (30 files) | `blz.py`, `narc.py` | verified |
| `manpages_narc_eu.blz` | 369816 | BLZ → NARC (222 files) | `blz.py`, `narc.py`, `ntmanual.py` | verified; Digital Manual formats decoded |
| `font_ltn.nftr` | 4104 | NFTR (Nitro font) | `nitro.py` | header/blocks verified; glyph data not decoded here |
| `knife_sound.bin` | 960 | `DtLk` "datalink" | `sdat.py` | fully decoded, CRC verified |
| `*.wave` (8) | 0.3–1.5 MB | headerless raw audio | — | identified only |
| `knife_sound.sdat` | 1573184 | SDAT | `sdat.py` | layout verified (44 files); contents not parsed |

Tools: `tools/dump_kmsg.py` (text dump), `tools/formats/selfcheck.py` (checks everything).
Shared codecs: `lz.py` (LZ10/LZ11), `blz.py`, `narc.py`, `nitro.py`.

## Shared codecs

**LZ11 / LZ10** (`lz.py`): BIOS-style header `u8 type (0x10|0x11), u24 size` (if `size==0` in
LZ11, a `u32` size follows). Flag byte MSB-first, 0 = literal, 1 = back-reference. LZ11 tokens by
high nibble `t` of the first byte: `t>=2`: 2 bytes, len=`t+1`, disp=`(b0&15)<<8|b1`+1; `t==0`: 3
bytes, len=`(b0&15)<<4|b1>>4`+0x11; `t==1`: 4 bytes, len=`(b0&15)<<12|b1<<4|b2>>4`+0x111; the
low 12 bits of the last 2 bytes are disp-1. Every compressed entry in this game is type 0x11.
The decoder must reach exactly `size` output bytes; the stream is followed by 0–3 zero pad bytes.

**BLZ** (`blz.py`, "bottom LZ", the overlay compressor's format): the last 8 bytes are
`u24 enc_len, u8 hdr_len, u32 inc_len` (`m2dres`: `7da600 08 58a30100`; `manpages`:
`7ea405 0a 90f10500` — `hdr_len` is **10** there, not 8). The first `L-enc_len` bytes are raw and
become the first output bytes; `[L-enc_len, L-hdr_len)` is decoded *backwards*, output written
backwards from `L+inc_len`. Flags MSB-first, 0 = literal; 1 = 2 bytes read (higher address first)
`b1,b0`: len=`b1>>4`+3, disp=`((b1&15)<<8|b0)+3`. Output sizes 149984 and 759336 equal the
NARC header size field.

**NARC** (`narc.py`): `NARC, u16 0xfffe (BOM bytes ff fe), u16 0x100, u32 file_size, u16 0x10,
u16 3`; blocks `BTAF` (u16 count,u16 0, count×{u32 start,u32 end} relative to GMIF data), `BTNF`
(standard NitroFS name table), `GMIF` (data). Files are 4-byte aligned; `m2dres` GMIF has 16
trailing `0xff` fill bytes. Blocks tile the file exactly.

**Nitro G2D / NFTR** (`nitro.py`): `magic(reversed) u16 BOM u16 version u32 size u16 0x10 u16
nblocks`, then blocks `tag(reversed) u32 size (incl. 8-byte header) payload` tiling the file.
Magics: `RGCN`=NCGR, `RLCN`=NCLR, `RCSN`=NSCR, `RECN`=NCER, `RNAN`=NANR, `RTFN`=NFTR. Verified payload
fields (`nitro.validate`, holds for all 93 NCGR/NCLR/NSCR in the ROM):

| file | block | fields |
| --- | --- | --- |
| NCGR | `RAHC` | `u16 tilesY, u16 tilesX` (0xffff = linear), `u32 depth` (3 = 4bpp, 4 = 8bpp), `u32 pad`, `u32 mapping`, `u32 data_size` (= tilesY·tilesX·(32\|64)), `u32 data_offset`=0x18, tile data. Optional `SOPC`: `u32 0, u16 w, u16 h` |
| NCLR | `TTLP` | `u32 depth` (3/4), `u32 pad`, `u32 data_size`, `u32 data_offset`=0x10, BGR555 colours (512 B = 256 colours) |
| NSCR | `NRCS` | `u16 width_px, u16 height_px, u32 mode, u32 data_size` (= w·h/64·2), u16 map entries |
| NCER / NANR | `KBEC` / `KNBA`, `LBAL`, `TXEU` | framed only (block sizes verified); cell/animation bank internals not decoded |
| NFTR | `FNIF` `PLGC` `HDWC` `PAMC`×3 | standard NFTR v1.2 blocks (FINF, CGLP, CWDH, CMAP×3), framed only |

## KMSG (`all.kmsg`, `eu.kmsg`) — all game dialogue

`tools/formats/kmsg.py`: `Kmsg.parse / serialize / load`; `serialize(parse(x)) == x` for both files.

```
0x00  "KMSG"
0x04  u32 version = 1
0x08  u32 group_count = 220       (NOT a message count: one group per message id)
0x0c  u32 reserved = 0
0x10  group[group_count], 0x54 bytes each
....  message data (starts 0x4840 = 0x10 + 220*0x54), each message zero-padded to 4 bytes
```
Group: `u32 message_id` then 10 × `{u32 offset, u32 size}` (slot = language; `{0,0}` = absent).
Groups are sorted by id (strictly increasing); the ARM9 binary-searches them (`0x0208e33c`:
stride `0x54`, key at +0, count at header+8) and its per-group loader (`0x0208e2dc`) loops over
exactly 10 slots. Messages tile `[0x4840, EOF)` in (id, slot) order with only the 0–2 byte
alignment pad between them; `eu.kmsg` is the same 220 ids holding only slots 2,3,4,6,8, and every
one of those messages is identical to `all.kmsg` (checked).

| slot | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| language | ja | en_us | en_eu | de | fr_eu | fr_us | es_eu | es_us | it | nl |

Order = the `subtask_{jp,us_en,eu_en,eu_gr,eu_fr,us_fr,eu_sp,us_sp,eu_it,eu_du}.cmp` name table in
the ARM9 (ARM9 address `0x0211c5c4`, file offset `0x1185c4`), confirmed against the text of each slot. Slot 9
(Dutch) is empty in both files. Id ranges present (topic labels are from sampling one message per
range, inferred): 1–18 intro story, 100–158 tutorial, 201–210 item pickups, 301–367 Great Fairy /
cutscenes, 401–404 and 500–508 boss speech, 600–658 tutorial variants, 1001–1015 rupee-mode
messages, 1101–1103, 1201–1204, 1301–1303, 1506/1509, 1601, 1701, 1801–1803, 2005–2039 menus,
2100–2131 (2116 is just `{var 0}`), 2200–2209, 2300–2306 confirm dialogs, 2506, 3001.

### Message body
Slot 0 is **UTF-16LE**; all other slots are **UTF-8** (é, Ö, ß … as normal multi-byte). A
message is a stream of text and commands, terminated by op `0x00`. The command escape is `0x7f`
(the code unit U+007F in ja, the byte 0x7f elsewhere). In byte mode the escape is followed by one
pad byte when needed to make the u16 opcode 2-byte aligned relative to the message start. Then
`u16 opcode, u16 args…`. The arg count per opcode is taken from the ARM9 table `0x020de674`
(read by the command reader `0x020a2634`, which dispatches through a 20-entry jump table and a
per-op virtual method): `[0,0,1,1,0,1,0,1,1,1,1,1,1,3,0,0,1,1,2,0]`. All 220×(9|5) messages parse
with exact consumption, and every message ends with op 0 and no trailing bytes.

| op | name (`kmsg.py`) | args | meaning |
| --- | --- | --- | --- |
| 0x00 | `end` | – | end of message |
| 0x01 | `nl` | – | line break (an error inside ruby) |
| 0x02 | `page` | frames | wait, then next page/box (also used before `close`) — inferred |
| 0x03 | `pause` | frames | pause text output (often 60/90/120) — inferred |
| 0x04 | `close` | – | close window; always immediately before op 0 — inferred |
| 0x05 | `end_mode` | n | end-of-message mode (only `4`, in cutscenes 301–303,351) — inferred |
| 0x06 | `choice` | – | menu-choice line marker — inferred |
| 0x07 | `style` | n | message box/speaker style (1..3), first command of dialogue — inferred |
| 0x08 | `icon` | n | inline sprite icon (rupee, sword, switch …) — inferred |
| 0x09 | `num` | n | insert numeric variable n (`{num 0}` min., …) — inferred |
| 0x0a | `button` | n | inline button glyph — inferred |
| 0x0b | `space` | px | horizontal advance — inferred |
| 0x0c | `var` | n | name/variable substitution (whole message = `{var 0}`…`{var 3}`) — inferred |
| 0x0d | `num_ex` | 3 | extended number; occurs once (it, id 1002) |
| 0x0e | `choices` | – | choice block start — inferred |
| 0x0f, 0x10 | – | 0 / 1 | recognised by the ARM9, absent from all data |
| 0x11 | `color` | n | text colour/emphasis (0 normal, 1–4) — inferred |
| 0x12 | `ruby` | 2 strings | furigana (ja only): NUL-terminated UTF-16LE reading, then the base text as ordinary text until op 0x13 |
| 0x13 | `ruby_end` | – | end of ruby base |

`python3 tools/dump_kmsg.py extract/files/all.kmsg -i 1002` prints
`[1002]` then one line per language, e.g. `en_eu Time: {num 0} min. {num 1} sec.!\nBonus:
{color 3}{num 2}{color 0} Rupees x {num 3}` (options `-l ja,en_eu`, `-o file`).

Not decoded: the *runtime semantics* of ops 0x02–0x0e/0x11 (names above are from usage; handlers
are virtual methods of the message-window class at vtable offsets 0x10…0x54).

## `subtask*.cmp` — bottom-screen G2D graphics

`LZ11(payload)`; payload = `u32 offsets[n+1]` (first = table byte length, last = payload length,
monotone), entry i = `[offsets[i], offsets[i+1])`, 4-byte aligned, zero padded, each entry is a
Nitro file whose own size field ≤ entry length (0–3 zero pad).
- `subtask.cmp`: 456676 B decompressed, 47 files: 11 NCGR (e.g. 49200 B = 24×32 tiles, 8bpp), 12
  NCLR (552 B = 256 colours), 18 NSCR (2084/4132 B), 3 NCER, 3 NANR.
- `subtask_eu_{en,fr,gr,it,sp}.cmp`: 92528 B each decompressed, 6 files = 5 NCGR (localized text
  graphics) + 1 NSCR. The five languages have identical structure.
Role of each file (which screen uses which) is not decoded.

## `zelmap.bin` / `zeldat.bin` / `zeldat_eu_<lang>.bin` (`zelbin.py`)

Container (`parse_table`): `N = offset[0]/8` pairs `{u32 offset, u32 size}` from 0; bit 31 of
`size` = entry is LZ11; low 31 bits = stored length (zelmap: exact compressed length; zeldat:
compressed entries padded to 4). Entry k starts at `align4(end of k-1)`, pad zero, files end at
`align4(last end)` (zelmap 0x1086db → EOF 0x1086dc). Tables: zelmap 779 (763 LZ11), zeldat 659
(66 LZ11), zeldat_eu 18 each (16 LZ11).
ARM9: name table `0x0211ac2c` → images loaded whole to RAM slots `0x02171e1c` pat,
`0x02171e08` zeldat, `0x02171e14` zelmap (loader `0x0208d9c4`); zeldat accessor `0x0208dde0(idx)`
(idx ≥ 0x1000 = localized `zeldat_<region>_<lang>.bin[idx-0x1000]`, language byte `0x021348d8`),
zelmap accessor `0x0208de38`. Decompression happens at use.

**zelmap.bin** — level maps + BG tilesets. List loader `0x02021ec4` walks 12-byte records
`{u32 2·entry | 0x80000000 (more), u32 dest, u32 2·entry+1}`; `dest==0` = palette command.
| entries | size | content |
| --- | --- | --- |
| 0..63 | various | BG tilesets (15 lists @ `0x020d7110`): chr tiles → VRAM `0x06008000`/`0x0600c000`/`0x06010000`, metatile defs (2048×8 B; ts0/14: 14664/5408 B), attribute u16 per metatile, optional 32×32 u16 screen, palette-command id |
| 64..344 | 7938 | 281 rooms of 63×63 u16 metatile ids (row-major, 16 px metatiles) |
| 345..778 | 1568 | 434 rooms of 28×28 u16 metatile ids |
358 room lists at `0x020d7680` (0–140 63×63, 141–357 28×28): layer A + layer B (B = A+1 except
room 72). Metatile def = 4 u16 (TL,TR,BL,BR) `tile[0:10] | hflip<<10 | vflip<<11 | pal<<12`
(BG tile n at pool+n·32, 4bpp). Attribute = u16 type id (max 6772) indexing `zeldat[639]` (u8) and
`zeldat[638]` (u16). Palette command (57 lists @ `0x021039d8`): 4 bytes `{zeldat idx, byte
offset/16, first 16-colour sub-palette (0–15 BG, 16–31 OBJ), count (0=16)|0x80 more}`.
Two rendered proofs: a 63×63 dungeon and a 28×28 grass level (`python3 tools/formats/zelbin.py --png`).

**zeldat.bin** roles (full per-entry table: `zelbin.ZELDAT_ROLES`):
0..145 BGR555 palettes (some game-mode variants); 147..149 and 640..650 4bpp OBJ sprite sheets
(+ mode variants); 150..434 on-demand 4bpp OBJ tile data (146 lists @ `0x02117bc4`); 435..503
scene assets from 43 scene lists @ `0x0210392c` (BG chr 4/8bpp, bg maps, OBJ chr); 504..627 small
4bpp tile fragments; 638 = `u16[6773]` per-type table; 639 = `u8[6773]` per-type collision/property.
**zeldat_eu_<lang>.bin** (ARM9 idx `0x1000+i`): localized OBJ label tiles ('Back'/'Retour'/…),
localized text tilemaps 2..9, BG tiles 7/14, OBJ tiles 10..17. Entry sizes identical across
languages; entries 12 and 13 identical and language-independent.

## `pat.bin` — OBJ (sprite) part lists (`patbin.py`)

Not bytecode: pointer arrays into a pool of 5-byte NDS OAM items. Every pointer is an absolute
file offset added to the load base (`0x02171e1c`). Loader `0x0208db60`; item→OAM converter (Thumb)
`0x02083348`; lookup `ent = base+table[obj[27]]; rec = base+u32[ent+4*obj[33]]; count=u8[rec]; items at rec+1, stride 5`.

| region | offset | contents |
| --- | --- | --- |
| table | 0x0000 | `u32 table[183]`, `table[0]`=0x2dc=4·183, strictly ascending; table[i] = offset of pointer array i |
| arrays 0..181 | 0x02dc–0x36d4 | `u32 ptr[]`, length = (table[i+1]−table[i])/4, no zero words (3335 pointers) |
| array 182 | 0x36d4 | 9 pointers terminated by a zero word (the implicit length rule does not apply) |
| padding | 0x36f8–0x43ff | zeros |
| pool | 0x43ff–0x12975 | 2659 records back to back, odd start offset, deduplicated in first-use order, all referenced |
| tail | 0x12975–0x12978 | 3 × 0xff |

Record: `u8 count`, then `count` × 5-byte item: `s8 x, s8 y, u8 flags, u8 tile, u8 pal` with
flags bits0–1 = tile bits 8–9, bit2 H-flip, bit3 V-flip, bits4–5 OBJ size, bits6–7 OBJ shape (3
never occurs); final tile = actor base + (flags&3)<<8 + tile + actor[+32]; `pal` 0 = actor palette,
else `0x80|(0..15)`. OBJ sizes (tables `0x02117fd0/4`): shape 0 8/16/32/64², shape 1 16×8, 32×8,
32×16, 64×32, shape 2 8×16, 8×32, 16×32, 32×64. OAM buffer limit 104 entries. `PatBin.pack()`
reproduces the file byte-exact. Palette patchers: `0x02058460` (entry 18), `0x0207852c` (entry 106).

## Digital Manual (`manpages_narc_eu.blz`, `m2dres_narc.blz`) (`ntmanual.py`)

`ntmv::m2d` is the Digital Manual UI. `manpages_narc_eu.blz` (BLZ → NARC, 222 files, mounted
`M2M:`) holds: `arc/ntli/langs`, `gpArc/ntli/langs` (NTLI), `arc/ntmc/<lang>/manual` (NTMC ×5),
`arc/ntpg/<lang>/page_NN[_MM]` (NTPG, 15/lang), `gpArc/ntpg/<lang>/000guide|000uitext`,
`arc/nttf/*` (98) and `gpArc/nttf/*` (32) NTTF textures; lang ∈ de en es fr it. `m2dres_narc.blz`
(mounted `M2U:`, 30 files): `data/obj/change_color_00..15.NCLR` (16 × 552 B palettes),
`nlv_skin{.NCGR,.NCER,.NANR}`, `nlv_skin_bg.NCGR`, `nlv_skin_bg_{00,02,03}.NSCR`,
`nlv_skin_up_obj.{NCGR,NCER,NANR}`, `usResType.txt` (1 byte, `1`), `data/nttf/wallpaper` ≡
`data/texture/wallpaper.bnttf` (784 B), `data/snd/sound_data.sdat` (25376 B SDAT, 3 files).

**Common header (NTLI/NTMC/NTPG)**: `magic`, `u16 BOM 0xfeff`, `u16 version 0x0200`, `u32 size`,
`u16 header_size 0x10`, `u16 block_count`, blocks `char[4] tag; u32 size (incl. 8); payload`
back to back (tags appear byte-reversed: `nap1 txp1 mtc1 mtl1 txl1 pag1 pan1 pas1 pic1 wnd1 txt1 pae1`).
Order: NTLI `mtl1`; NTMC `nap1 txp1 mtc1`; NTPG `nap1 txp1 [txl1] pag1 pan1 pas1 <panes> pae1`.
- **`nap1`** (ASCII) / **`txp1`** (UTF-16LE) pools: `u32 count; u32 off[count+1]` (relative to
  block+12; `off[0]=4(count+1)`), NUL-terminated strings; `nap1` may pad 0–3 bytes.
- **`txl1`**: `u16 count, u16 0, count×{u16 nap1 idx, u16 0}` (textures loaded from `<base>/nttf/<name>`).
- **NTLI `mtl1`**: `u16 5, u16 0`, 5 language codes, chars swapped (`"ne"`=en): en fr es it de.
- **NTMC `mtc1`**: `u16 count, u16 0`, count×12 B `{u16 page (nap1, 0xffff none), u16 title
  (txp1), u16 title2 (same), u16 nchildren, u16 first child nap1, u16 first child txp1}`; 6 top-level
  entries; child page = `arc/ntpg/<lang>/<name>`.
- **NTPG** `pag1` (8 B): `s16 width (256), s16 height (200–3095), u16 bg BGR555, u16 title txp1`.
  Pane header (8 B, all pane blocks): `s16 x, s16 y, u16 w, u16 h`. `pan1` root; `pas1` `u32 n` =
  next n panes are children up to `pae1` (data is flat). `pic1` (20 B): header + `u16 tex, u8 flip,
  u8 0`. `wnd1` (20/24/36 B): header + `u16 fill (BGR555|0x8000), u8 n (0,1,4), u8 0, n×{u16 tex,
  u8 flip, u8 0}` (n=4: top,right,left,bottom). `txt1` (40+8·nlines): +8 header, +16 u16 txp1 idx,
  +18 u16 nlines, +20 s16 font_w, +22 s16 font_h (12/16/21), +24 s16 glyph spacing, +26 s16 line gap,
  +28 u16 colour, +30 u8 align (lo nibble h: 0 L,1 C,2 R; hi v: 0 T,1 M,2 B), +31 u8 line align,
  +32..+38 s16 margins l,r,t,b, then nlines × `{s16 width, s16 height, s16 y, u16 byte length}`
  (lines are pre-wrapped; lengths sum exactly to the string, 1260/1260 boxes).
- Text control codes (3 UTF-16 units): `U+0001 U+0004 n` draw texture n−1; `U+0002 U+0004 c` colour
  `c&0x7fff` (`0x9ce7` = default); `U+0003 U+0004 dx` advance; `U+000A` line end.
- Flip modes 0..5 (ARM9 table `0x02126c4c`): none, X, Y, transpose+Y, X+Y, transpose+X.
- **NTTF**: `u16 w, u16 h, u8 format (4 = 8-bit indexed; 7 = 16-bit BGR555 in ARM9 only, unused),
  u8 flag (1 = index 0 transparent), u16 ncolors, 8 × 0, BGR555 palette[ncolors], w·h u8 indices`;
  size exactly `16 + 2·ncolors + w·h` for all 132 files. Rendered proof: `arc/ntpg/en/page_03_01`.

## Sound / font

- **`knife_sound.bin`** (`DtLk`, `DatalinkReader.cpp`): `"DtLk", u8 1, u8 1, u16 n=4, u32 size=960,
  u16 crc16, u16 0x0040`, then `n × {u32 offset (rel. to 0x10), u32 size}`; entries 16-byte
  aligned (gap = `00ff` filler), 32 zero bytes after the last. crc16 = reflected poly 0x8408, init
  0xffff, xorout 0xffff over `[0x10+8n, size)` (ARM9 `0x020a6304`, header check `0x020a6278`).
  Entry 3 (768 B) = 16 × 0x30-byte records `{u32 loop_start, u32 samples, u32 0x4000, u32
  0x8000, u32 flags (b0 0x68..0x7f, b3 0 or 2), u8 channel (1 then 0), char name[27] "\\x.wave"}`, two
  records per `.wave` (8 files). `samples` = file size for zelda_*/yum_* and `2·size−8` for tri_*.
  Entries 0–2 (36/39/6 B, mostly `00ff`) not understood.
- **`*.wave`**: no header; first 64 KiB zero; zelda_*/yum_* look like signed 8-bit PCM (smooth
  bytes), tri_gnd/tri_cas like 4-bit ADPCM (record flag b3 = 2) — inferred, not decoded.
- **SDAT** (`knife_sound.sdat`, and the 25 KB one inside `m2dres`): `SDAT, BOM, ver 0x100, size,
  0x40, 4, {SYMB,INFO,FAT,FILE} × {off,size}` tile the file (SYMB's header size is 1 less than its
  own size field); FAT = count × `{abs offset, size, 8 reserved}`; 44 and 3 files. Readable with
  `ndspy` (python), `sdat2sseq2mid`, `vgmstream`; SSEQ/SBNK/SWAR contents are not parsed here.
- **`font_ltn.nftr`**: NFTR v1.2, blocks `FINF, CGLP, CWDH, CMAP×3`, 12-px 1-bpp glyphs.

## Not yet understood

- KMSG: exact runtime effect of ops 0x02–0x0e, 0x11 (names inferred); op 0x0d's args; the meaning of
  `style` values; which game code requests which id.
- `subtask*.cmp`: which G2D file belongs to which screen; NCER/NANR/NFTR internals not decoded.
- `zeldat`: entries 146, 438..446, 452..457, 460..466 (runtime destination), 628..637; consumers
  of 241..278 and 322..408 (roles inferred); meaning of the `zeldat[638]` values; per-room→tileset
  mapping (stage descriptors at `0x02103d58`); `zelmap` entries 2,3 (unreferenced); binding of
  `pat.bin` entries to OBJ sheets.
- `pat.bin`: which actor uses which entry/frame; why the pool starts at odd offset 0x43ff.
- Digital Manual: `txt1` +20 (font_w) unused; `mtc1` second string; direct-colour NTTF (format 7)
  and the exact font used per size (only 12-px `font_ltn.nftr` is in the ROM); pixel-exact frame corners.
- Sound: `knife_sound.bin` entries 0–2, the `.wave` sample format, SDAT sequence data.

## Self-check

```
$ python3 tools/formats/selfcheck.py
ok  all.kmsg: 220 ids, 1980 messages, byte-exact round-trip
ok  eu.kmsg: 220 ids, 1100 messages, byte-exact round-trip
ok  subtask.cmp: 47 G2D files {'NCGR': 11, 'NCLR': 12, 'NSCR': 18, 'NCER': 3, 'NANR': 3}
ok  subtask_eu_en.cmp: 6 G2D files {'NCGR': 5, 'NSCR': 1}
ok  subtask_eu_fr.cmp: 6 G2D files {'NCGR': 5, 'NSCR': 1}
ok  subtask_eu_gr.cmp: 6 G2D files {'NCGR': 5, 'NSCR': 1}
ok  subtask_eu_it.cmp: 6 G2D files {'NCGR': 5, 'NSCR': 1}
ok  subtask_eu_sp.cmp: 6 G2D files {'NCGR': 5, 'NSCR': 1}
ok  m2dres_narc.blz: 149984 B decompressed, 30 files
ok  manpages_narc_eu.blz: 759336 B decompressed, 222 files
ok  font_ltn.nftr: ['FINF', 'CGLP', 'CWDH', 'CMAP', 'CMAP', 'CMAP']
ok  knife_sound.{bin,sdat} + *.wave: DtLk 16 records + CRC ok; SDAT 44 files
ok  zelbin: zelmap 779 entries (763 LZ11), zeldat 659 (66 LZ11), zeldat_eu x5 18 entries each; 358 rooms, 15 tilesets, 57 palette cmds
ok  patbin: consistent
ok  ntmanual: consistent
```

The command exits non-zero on the first inconsistency. It parses every file above, asserts the
KMSG writer round-trips byte-exact, that every embedded NARC member with a Nitro magic (and both SDATs)
is internally consistent, that each `knife_sound.bin` record matches its `.wave` size, and calls
`zelbin.selfcheck()`, `patbin.selfcheck()` (byte-exact round-trip) and `ntmanual.selfcheck()`
(cross-references between pages, TOCs and textures in all 5 languages).
