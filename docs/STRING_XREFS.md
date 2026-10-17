# String cross-references (ARM9) — findings

Produced by `python3 tools/xrefs.py` (offline; reads `extract/arm9/arm9.bin`, `extract/arm7/arm7.bin`,
`dsd/arm9/symbols.txt`, `dsd/arm9/relocs.txt`). Companion file: `docs/names/string_anchors.txt`
(`address name confidence evidence`, 138 proposals; none applied to `dsd/`).

## Corrections to earlier assumptions

* **There are very few strings.** 305 printable NUL-terminated runs (>= 4 chars) exist in
  `0x02004800–0x021275ff`; only **173** survive a text filter (the rest are Thumb code / tables that
  happen to be printable). 147 are referenced, 26 are not.
* **Only 4 assertion call sites exist** (all `bl 0x020056ac`; no indirect callers found via relocs).
  The release build strips every other assert, so assert-derived names are limited to 4 functions
  (plus 8 more `__func__` strings whose asserts were stripped, see below).
* **`ajnerfedtisehzok` (0x020df004) is not a string.** It is a table of eight `u16` language codes
  `'ja','en','fr','de','it','es','zh','ko'` (stored little-endian, so the bytes read `aj ne rf ed ti se hz ok`),
  indexed with `ldrh r4,[tbl + lang*2]` where `lang` is the system-language byte (0x020be00c, 0x020beb00).
* **The date strings are not proof of `strftime`/`asctime`.** `0x020df700–0x020df7f0` is a Metrowerks-style
  C-locale time table (`AM|PM`, `%m/%d/%y`, `%I:%M:%S %p`, `%a %b %e %T %Y`, `Sun|Sunday|…`, `Jan|January|…`).
  Its only path from code is a pointer chain `0x020df720 <- 0x020df74c <- {0x02005c3c, 0x02005ca4}`; those two
  callers are tiny locale-encode/decode trampolines (neighbouring pointer slots point at 0x02005c58/0x02005c90,
  `mbtowc`/`wctomb`-like), not time formatting. No function references the time table directly, so
  no `strftime` body is linked in; the table is simply carried by the locale object.
* `INITA LINK TO THE PAST & 4 SWORDS,64` (0x020d8528) is really `'INIT'` (4 bytes) followed by the 32-byte
  signature `A LINK TO THE PAST & 4 SWORDS,64` at 0x020d852c; code points at 0x020d852c. It is a **save-file
  signature**, not a libc string. `GoGameS` (0x020dd990) is a save slot-name tag (see below).
* `dataPub:`/`dataPrv:`/`rom`/`%.*s:/<srl>`/`nand:/<sharedFont>` (0x020df5a0–0x020df5d8) have **no code
  reference** (checked with reloc + full word scan): treated as an SDK FS/NAM mount-name pool.
* ARM7 contains **one** real string, `sdio_samplehcd` (0x023a5840), unreferenced (no asserts, no names).

## Tool output (`python3 tools/xrefs.py`)

```
ARM9: 305 printable NUL-terminated runs, 173 kept after text filter (junk = Thumb/tables)
ARM9: 173 strings (>= 4 chars): 163 in data half, 10 in code half
  referenced 147  unreferenced 26  ref rows 157  distinct referencing functions 51
  in-image pointer words 13149; reloc loads 11842
  ref sites by mode: {'arm': 112, 'data': 45}
ARM7: 5 strings: referenced 0 unreferenced 5
identifier-like string loads 46 -> /tmp/name_sites.tsv; fourcc-like pool words 135 -> /tmp/fourcc.tsv
assert call sites to 0x020056ac: 4  -> /tmp/assert_sites.tsv
```

Outputs:

* `/tmp/string_xrefs.tsv` — `string, address, target, site, function, mode`. `target` may be inside the
  string (tail merge); `site` is the literal-pool / pointer-table word; `function` is the dsd function containing
  `site` (or the nearest data symbol when `mode=data`); `mode` = `arm|thumb|data|gap|unreferenced`.
  References = union of dsd `kind:load` relocs and every aligned LE word pointing into a string. Relocs added nothing
  the word scan missed (all 11842 loads are aligned words in the image). All ARM code references are `arm` mode:
  there are 0 Thumb references to any string.
* `/tmp/string_xrefs_arm7.tsv`, `/tmp/assert_sites.tsv`, `/tmp/name_sites.tsv` (BL before/after each load of an
  identifier-like string), `/tmp/fourcc.tsv` (4-char ASCII pool constants; Thumb rows are noise).
* Extra modes: `--asserts`, `--data-refs LO HI` (per-function span of `.data`/`.bss` pool words; jumps mark TU
  boundaries), `--short` (referenced 1–3 char strings).

## Assert sites: recovered `(function, file, line)`

Assertion handler = **`0x020056ac`** (`__msl_assertion_failed`-style: `r0=expr, r1=file, r2=__func__, r3=line` -> fmt
`0x020df6c0` via printf `0x02007f58`, then abort `0x02005488`). Register tracing is in `tools/xrefs.py --asserts`:

| call site | containing fn | expr | file | `__func__` | line |
|---|---|---|---|---|---|
| 0x0208be30 | 0x0208be04 | `archive`  | `DataManager.cpp`   | `loadGroup`     | 43  |
| 0x0208be84 | 0x0208be58 | `archive`  | `DataManager.cpp`   | `loadSequence`  | 50  |
| 0x020a6418 | 0x020a63f0 | `validate` | `DatalinkReader.cpp`| `getDataBuffer` | 103 |
| 0x020a6460 | 0x020a6438 | `validate` | `DatalinkReader.cpp`| `getDataSize`   | 111 |

Function bodies (disassembled):

* `loadGroup(archive?, …)` @0x0208be04 and `loadSequence` @0x0208be58: `if (!*this /*archive*/) assert; …
  helper 0x0208bd00; call 0x020c0c28 / 0x020c0c40`. DataManager is a wrapper over the sound-archive loader:
  the same unit loads `\knife_sound.bin` and `\knife_sound.sdat` (0x0208cda4) and its method names
  (`loadBank/loadGroup/loadSequence/loadSequenceArchive`) are the Nitro sound-archive (SDAT) object kinds.
  [INFERENCE for the SDAT link; the names and the asserts are certain.]
* `DatalinkReader::getDataBuffer(idx)` = `base=this[1]; return base + *(u32*)(base + idx*8)`;
  `getDataSize(idx)` = `((u32*)this[1])[idx*2+1]`. `validate` is the byte member at `this+0xc`.

**Dead `__func__` strings** (no live reference — their asserts were compiled out but the string survived in the
pool): `loadBank` (twice: 0x0211aae0, 0x0211aae9), second `loadSequence` (0x0211ab09), `loadSequenceArchive`
(0x0211ab16), `getSize` (0x02124a54), `getCount` (0x02124a5c). These are real source-level method names of the
two classes even though no code carries them. Pool order is not code order (`getDataSize` string precedes
`getDataBuffer`), so string order cannot be used to order functions.

### DatalinkReader container ("DtLk"), decoded from `0x020a6278` / `0x020a6304` / `0x020a6398`

```
+0  'DtLk'   +4 u8 version==1   +5 u8 ==1   +6 u16 entryCount   +8 u32 totalSize (must equal the size passed to open)
+0xc u16 crc16 (CRC-16/X-25: init FFFF, refl poly 0x8408, xorout FFFF) over bytes [0x10+8*count, totalSize)
+0x10 entry[count] = { u32 offset_from_file_start, u32 size }      (data follows the table)
reader object: { +0 base, +4 table(=base+0x10), +8 size, +0xc valid(u8) }
```
User: `0x0208cda4` opens `\knife_sound.bin`; entries 1,2,3 are stored at `bss 0x02176238+0x14/0x18/0x1c`, entry 0 is a
`u16[]` fed pairwise to `0x020bf800(index, value)`.

## Save-game code (0x0205610c–0x02056f4c) and header check (0x020826b0)

Strings: `dataPub:/savedata/all.dat` (0x021152d4, 0x02115310, 0x02115340, 0x0211535c), `…/backup.dat`
(0x021152f0, 0x02115378), `dataPub:/savedata/` (0x0211532c).

* `0x0205663c(which)`: which=1 -> `all.dat`, 2 -> `backup.dat`; runs only if `0x020197d8()` returns 3 (meaning unknown); reads via
  `0x02056c7c(workarea+0x4b0, path)` under a critical section (`0x020c8104/0x020c8314/0x020c8340`); caches last id at
  `0x021152d0`.
* `0x02056738`: if `0x02056e1c(0x800, all.dat)` reports a bad/missing file, `mkdir dataPub:/savedata/` (0x02056b40) and
  write a 0x800-byte `all.dat` and then `backup.dat` (`0x02056b74(path, buf, size)`); error codes 0xa/0xe are propagated.
* `0x020561d0`: try file 1, then file 2, each validated with `0x0205657c(signature@0x020d852c, …)`; on failure
  `0x02056a28` builds a default image.
* `0x02056a28`: writes `{FFFFFFFF,'INIT'}` (0x020d8524, 8 bytes) into regions 6,5,4 (region table `0x02056564`), the 32-byte signature into region 3,
  copies the 16-byte `S4FT` template (0x02117e50) to `0x02171df8`, computes `sum16` + complement (`0x02056120`), then
  calls `0x02056738`.
* Blocks are **8 bytes** addressed by a 13-bit index (`(n<<13)>>16`), through `0x02056d44` (compare) and `0x02056ddc`
  (write): this is a GBA-EEPROM-style layout (the `,64` in the signature is plausibly the EEPROM size tag).
  [INFERENCE] `0x02056564(i)` returns entry `(i&7)*12 + 0x020d8550` (`{u16 addr, u16 …, u16 …}`).
* `0x020826b0`: valid iff header magic `'S4FT'` (0x54463453), `u8[4] <= 3`, `u8[5..7]==0`, and 7 bytes at `+9` equal
  `GoGameS` (0x020dd990, 8-byte stride table, 1 entry); otherwise rewrites the `S4FT` template and calls
  `0x02056188`/`0x02056174`.

## Data/file loading

* File tables: `0x0211ac2c` = `{pat.bin, zeldat.bin, zelmap.bin}`; `0x0211acf8` = 9 `zeldat_*.bin` names indexed by
  the region/language byte at `0x021348d8`, in order `0 jp, 1 us_en, 2 us_fr, 3 us_sp, 4 eu_en, 5 eu_fr, 6 eu_gr,
  7 eu_sp, 8 eu_it`; `font_ltn.nftr` @0x0211ac48 (pointer at 0x0211abfc).
* `0x0208db60` (only user of `eu.kmsg`) loads all of the above through `0x0208d9c4(u32* outSize, path, align)` and then
  calls `0x0208cda4` (sound data). `0x0208e20c` is the KMSG reader open (magic `'KMSG'`, u16 version 1, u16 @6 == 0,
  header 0x10 bytes) — matches `tools/dump_kmsg.py`.
* `./subtask_*.cmp` (0x0211c5c4–0x0211c68c): `0x0209bbb4(variant 0..9)` is a jump-table over
  `jp, us_en, eu_en, eu_gr, eu_fr, us_fr, eu_sp, us_sp, eu_it, eu_du` (**`eu_du` = Dutch, present in the code but not
  extracted as a ROM file**); it calls `0x0208d9c4(&size, path, -0x20)`, reads the compressed header (`hdr>>8` =
  decompressed size), allocates (`0x0208e164`), decompresses (`0x02016528`), frees the temporary, stores the result at
  bss `0x0212c560`. `0x0209bcf4` loads the plain `./subtask.cmp`.
* `manpages_narc_eu.blz` (0x020df1e8) and `m2dres_narc.blz` (0x021271ac) are used only by `0x020c7da0`.

## Resource/UI loader (`M2U:` / `M2M:`) — 0x020b4e60–0x020be244

* `%s/%s/%s` (0x02126bf0) and `%s/%s/%s/%s` (0x02126bfc): `0x020b7154` / `0x020b71ac` = path-join built on `0x0201dc94`
  (`snprintf`-style: dst,size,fmt,…) plus a normalise call (`0x020c2b38`).
* `0x020bc99c` (0x398 bytes) is the m2d application setup: registers `M2M:/arc`, `M2M:/gpArc` via `0x020b7248`; loads
  `M2U:/data/snd/sound_data.sdat` (0x02127130), `M2U:/data/nttf/wallpaper` (0x02127150) and resource `000uitext`
  (0x0212716c, fourcc `'gptn'`); then the skin loaders `0x020bbfd0` (`change_color_%02u.NCLR`, `nlv_skin_bg*.{NCGR,NSCR}`),
  `0x020bc0e4` (`nlv_skin.{NCER,NANR,NCGR}`), `0x020bc170` (`nlv_skin_up_obj.{NCER,NANR,NCGR}`); finally the manual
  loaders `0x020be00c` / `0x020be0c4` (`manual`, `langs`, `000guide`@0x020be1f4).
* Monotone data map: functions 0x020b4e60→0x020be1f4 reference rodata 0x02126a48→0x02127188 in order, i.e. the whole
  RTTI/typeinfo + path-string pool 0x02126a38–0x021271c0 belongs to this contiguous text span.
* Layout tags (pool constants, in-file order): `'1pan'`, `'1txt'`, `'1cip'`, `'1dnw'`, `'1pxt'`, `'1sap'`, `'1nap'`,
  `'1ltm'`, `'1ctm'`, `'gptn'`, `'fttn'`, `'cmtn'` — 0x020b4f00, 0x020b5318, 0x020b8cbc, 0x020bf09c; consistent with the
  `Pane/TextBox/Picture/Window` classes but not decoded further.
* NitroSystem-style parsers (magic pool constants, `0x020c2264–0x020c6ec8`): `NARC` 0x020c2984, `BTNF`/`GMIF`
  0x020c29c8, `KNBA` (NANR) 0x020c2c78, `KBEC` (NCER) 0x020c2e44, `RAHC` (NCGR) 0x020c2f44/0x020c2f90, `TTLP` (NCLR)
  0x020c2fdc, `NRCS` (NSCR) 0x020c3028, `RTFN`+`FNIF` (NFTR) 0x020c6c30, `FNIF/HDWC/PAMC/PLGC` 0x020c6df4.
  `HPXE` 0x020c2264 and `HMRF` 0x020c273c are unidentified.

## Wireless (WM)

29 `WM_*` name strings (0x0211b0dc–0x0211b284) are all loaded as `ldr r3,=name ; bl 0x02092758` **immediately after** the
call to the API they name (`0x02092758` ignores `r3`; the log text was stripped but the argument load stayed). That
gives exact SDK API entry points; where a name appears at 2–3 sites the preceding `bl` target is identical:

```
WM_Enable 0x0201f838  WM_Disable 0x0201f8b4  WM_PowerOn 0x0201f8f8  WM_PowerOff 0x0201f93c  WM_Reset 0x0201f984
WM_SetParentParameter 0x0201f9c0  WM_StartParent 0x0201fb74  WM_EndParent 0x0201fb84  WM_StartScanEx 0x0201fbc8
WM_EndScan 0x0201fd2c  WM_StartConnect 0x0201fd70  WM_Disconnect 0x0201fe50  WM_StartMP 0x020200c0  WM_EndMP 0x02020260
WM_StartDataSharing 0x020202d8  WM_EndDataSharing 0x02020518  WM_StepDataSharing 0x02020564
WM_SetGameInfo 0x02020e28  WM_MeasureChannel 0x02020eec  WM_SetEntry 0x02020f68
```
(source: `/tmp/name_sites.tsv`; these are the SDK's `wm_api.c` functions in SDK source order — leave application to SdkSigs).
The game-side wrappers live in `0x02090c88–0x02093b34`; single-string ones are named `wifi_<Api>` in the anchors file, multi-string ones
(0x02090ff4, 0x02091738, 0x02091ba0, 0x020929f4, 0x02092ad8, 0x02092c0c) are multi-step state functions.

## Proposed translation-unit boundaries (proposals only; `delinks.txt` format)

dsd's module sections are `.text` / `.data` / `.bss` only, so string pools (`rodata`) are inside `.data`. Evidence tiers:
**A** = directly proven by an assert/`__FILE__` string; **B** = contiguous pool refs / data map; **C** = plausible guess.

```
# A: MSL assert stub. Exactly one function (0x020056ac..0x020056e8 incl. its literal pool).
src/libc/assert.c:
    .text       start:0x020056ac end:0x020056e8
    .data       start:0x020df6c0 end:0x020df6f8

# A: DatalinkReader.cpp. First function is checkHeader (0x020a6278; 0x020a6268 is a this-adjust thunk of the previous unit);
# last is getDataSize; 0x020a6480 already uses another unit's table (0x02124ac8).
src/DatalinkReader.cpp:
    .text       start:0x020a6278 end:0x020a6480
    .data       start:0x02124a54 end:0x02124ac8

# A(core)/B(extent): DataManager.cpp. Core = loadGroup/loadSequence 0x0208be04..0x0208beac + strings 0x0211aae0..0x0211ab54.
# Extent 0x0208bcc4..0x02090c88 is a hypothesis: every function in it refs ONE monotone rodata window 0x0211aa94..0x0211b080
# (knife_sound loader 0x0208cda4, loadAllFiles 0x0208db60, KMSG reader 0x0208e20c, table-object ctors 0x0208e6bc-0x0208f21c).
# Split points inside are unknown (see open questions).
src/DataManager.cpp:
    .text       start:0x0208bcc4 end:0x02090c88
    .data       start:0x0211aa94 end:0x0211b0d4

# B: wifi glue (game code around WM_*); pool 0x0211b0d4 is the last word before the first WM_ string.
src/Wifi.cpp:
    .text       start:0x02090c88 end:0x02093b34
    .data       start:0x0211b0d4 end:0x0211b298

# A/B: save code (strings dataPub:/savedata/*, INITA/S4FT). Text starts at the first function touching bss 0x02171d01/0x02171d10
# and ends before 0x02056f4c (which references 0x020d7110.. and bss 0x02168fa8, a different unit).
src/SaveData.cpp:
    .text       start:0x0205610c end:0x02056f4c
    .data       start:0x020d8520 end:0x020d85b0
    .data       start:0x021152d0 end:0x02115380

# C: separate 'S4FT'/'GoGameS' header validator (0x020826b0..0x02082838 confirmed; neighbours unknown)
src/SaveHeader.cpp:
    .text       start:0x020826b0 end:0x02082838
    .data       start:0x020dd990 end:0x020dd998

# B: subtask loader (variant switch + default). Core 0x0209bbb4..0x0209be84; farther functions to 0x0209c6c8 share bss 0x0212c55c/60.
src/Subtask.cpp:
    .text       start:0x0209bbb4 end:0x0209c6c8
    .data       start:0x0211c5bc end:0x0211c6a0

# B: m2d UI framework + resource loader. Whole pool 0x02126a38..0x021271c0 (RTTI names, M2U/M2M paths, "%s/%s/%s") is
# referenced in address order by 0x020b4e60..0x020be1f4. Per-class .cpp split belongs to the RTTI/vtable task.
src/m2d/m2d.cpp:
    .text       start:0x020b4e60 end:0x020be244
    .data       start:0x02126a38 end:0x021271c0

# C: NitroSystem-like format parsers (magic constants), text 0x020c2264..~0x020c6ec8; end unknown.
```

## Open questions

1. Where exactly does `DataManager.cpp` end? Candidate split points: the vtable pointer block at 0x0211aac0–0x0211ab5c (two classes
   already before the asserts), `0x0208e294` (after the KMSG reader), or 0x0208f21c (last 0x20-byte-table object ctor).
2. `loadBank`/`loadSequenceArchive`/`getSize`/`getCount` — inline/stripped members; confirm by finding callers that pass the
   corresponding `0x20c0c…` sound-archive entry points.
3. Save block index mapping: what `0x02056564` records (`0x020d8550`) hold and whether blocks are really EEPROM-emulated.
4. `0x020df5a0` mount-name pool has no direct reference: probably reached by an interior/computed pointer in SDK FS code.
5. Multiple-string WM wrappers: are they inlined state-machine steps or real WM callbacks?
6. `eu_du` (Dutch) subtask path exists in code but no matching file in NitroFS: dead variant or held in another ROM revision.
