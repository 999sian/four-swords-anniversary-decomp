# Save-game format (`dataPub:/savedata/all.dat`, `backup.dat`)

Recovered from the ARM9 (`extract/arm9/arm9.bin`, base `0x02004000`) with Ghidra decompiler/disassembly and, for the
core routines, by **running the game's own ARM code under unicorn** and diffing against `tools/formats/save.py`.
No real save file was available; everything about what a *game-written* slot contains comes from reading the code that
fills it, not from data.

Legend: **[V]** verified by executing the real code (unicorn) or by byte comparison with `arm9.bin`;
**[D]** read directly from decompiled/disassembled code (address given); **[I]** inference.

```
python3 tools/formats/save.py   # default image + self-consistency check + arm9.bin constant cross-check;
                                # if `unicorn` is importable (pip install unicorn) it also runs the real ARM code and diffs it
```

## 1. Files

| item | value | evidence |
|---|---|---|
| Directory | `dataPub:/savedata/` (DSi public save partition, ROM header public-save size `0x4000`, `.nds` @0x238) | strings 0x0211532c, ROM header |
| Files | `all.dat` (main), `backup.dat` (identical copy), both exactly **0x800** bytes | 0x02056738: `CheckFreeSpace(0x800, path)`, `WriteFile(path, buf, 0x800)` [D]; boot check `size == 0x800` at 0x020561ec [D] |
| Encryption / container | none: raw image, no header outside the image itself, no whole-file CRC | 0x02056c7c reads the file straight into the buffer [D] |
| In-RAM copy | work area (`0x0208da4c()` -> object at `0x021763ec`) `+0x4b0` = `0x0217689c`, 0x800 bytes; every block op is an index into this buffer | 0x02056d44/0x02056ddc: `(idx & 0x3fff)*8 + 0x4b0` [D] |
| Free-space check | before each file write: 0x02056e1c(0x800, path) must return 0 (10 = resource query failed, 7 = not enough space) | 0x02056e1c, 0x02056738 [D] |

## 2. Image layout (0x800 bytes)

All addresses in the *region table* (§3) are byte offsets into the image. Blocks are 8 bytes; a region of `size`
bytes is accessed as `size>>3` consecutive blocks (0x020569cc, 0x020566dc, 0x0205657c [D]).

| offset | size | content | written by |
|---|---|---|---|
| `0x000` | 0x20 | **signature** `A LINK TO THE PAST & 4 SWORDS,64` (32 ASCII bytes, no NUL) | default builder 0x02056a28; only thing checked at boot (0x020561d0) [V] |
| `0x020` | 8 | header checksum block (§4) | every slot write (0x0205614c) |
| `0x028` | 8 | never touched (region table `chk2` field points at the same block as `chk`) [D] | – |
| `0x030` | 8 | slot 0 checksum block (`INIT` / `DelF` / `S4FT`) | |
| `0x038` | 8 | never touched | – |
| `0x040` | 8 | slot 1 checksum block | |
| `0x048` | 8 | never touched | – |
| `0x050` | 8 | slot 2 checksum block | |
| `0x058` | 8 | never touched | – |
| `0x060` | 0x10 | **header data** (§5) | |
| `0x070` | 0x50 | **slot 0 data** | |
| `0x0c0` | 0x50 | **slot 1 data** | |
| `0x110` | 0x50 | **slot 2 data** | |
| `0x160`..`0x7ff` | 0x6a0 | unused, stays 0 (buffer is bss-zero; never written by any function found) [D/I] | – |

The default image produced by `0x02056a28` matches `build_default_image()` in the emulator check. Generate the image locally to inspect the header, three unused slots and zero-filled remainder.

## 3. Region table (0x020d8550, 8 x 12 bytes, index `i & 7`; function 0x02056564) [V: bytes == arm9.bin]

Six `u16`: `size, chk, chk2, data, data2, 0xffff`. Only `size`, `chk` (=`+2`) and `data` (=`+6`) are read by any code found
(0x02056a28, 0x0205614c, 0x02056160, 0x020561d0); `chk2`/`data2` are always equal to `chk`/`data` where present.

| idx | role | size | chk block @ | data @ |
|---|---|---|---|---|
| 0,1,2 | unused (size 0, never indexed) | 0 | 0x20 | 0x70 / 0xc0 / 0x110 |
| 3 | signature | 0x20 | – | 0x00 |
| 4 | slot 0 | 0x50 | 0x30 | 0x70 |
| 5 | slot 1 | 0x50 | 0x40 | 0xc0 |
| 6 | slot 2 | 0x50 | 0x50 | 0x110 |
| 7 | header | 0x10 | 0x20 | 0x60 |

Slot `n` (0..2) is region `(n | 4)` (0x0205614c, 0x02056160, 0x020561a4: `FUN_02056564(param|4)`); `param = 3` selects the header.
Game code masks slot numbers with `& 7` (0x020a723c). [D]

## 4. Blocks and checksum

Every region has an 8-byte **checksum block** at its `chk` address:

```
+0  u16  sum          (little endian)
+2  u16  (0x10000 - sum) & 0xffff      (i.e. the 16-bit two's complement, "complement" in the string_anchors notes)
+4  char[4] tag       'S4FT' valid data | 'INIT' never written | 'DelF' erased
```

`INIT` / `DelF` blocks are `ff ff ff ff` + tag (`0x020d8524` / `0x020d851c`) [V].

### sum16 (0x02056120, `Save_Sum16`) [V: 125 random buffers identical to the real code]

```
rem = len(buf); s = 0
for each little-endian u16 h in buf:   s += h ^ rem;  rem -= 2        # 32-bit accumulate
return s & 0xffff
```
Note the `^ rem` term: the running byte count is XORed into every halfword, so the checksum is position dependent.
The `len` must be even (an odd length would never hit 0 in the `subs/bne` loop).

Block sum = `(sum16('S4FT', 4) + sum16(data, size)) & 0xffff` (0x02056478, 0x02056a28, 0x0205614c). `sum16('S4FT') = 0x889b`.
Coverage: exactly the region's data bytes plus the 4 tag bytes; the 8-byte block itself, the signature, and other regions are not covered.

**Worked example (default header, data = `53 34 46 54 00*12`, 16 bytes, checksum block at 0x20)**

```
sum16("S4FT")  words 0x3453,0x5446, rem 4,2:  0x3453^4=0x3457  0x5446^2=0x5444  -> 0x889b
sum16(hdr16)   rem 16..2: 0x3453^0x10=0x3443, 0x5446^0xe=0x5448, then 0^0xc,0^0xa,0^8,0^6,0^4,0^2 = 0x30 -> 0x88b5
sum   = (0x889b + 0x88b5) & 0xffff = 0x1150
block = 50 11 | b0 ee | 53 34 46 54       (0x10000 - 0x1150 = 0xeeb0)
```
[V: matches image bytes @0x20 produced by the real 0x02056a28.]

### Block classification 0x020564e4 (`Save_ClassifyBlock`) [V: 7 cases identical to real code]

| tag | condition | result |
|---|---|---|
| `S4FT` | `u16[0] + u16[1] == 0x10000` | 2 (candidate valid) — **a sum of exactly 0 gives 0+0 != 0x10000 and is rejected as invalid** |
| `INIT` or `DelF` | `u16[0] & u16[1] == 0xffff` | 1 (empty) |
| anything else | | 0 (invalid) |

`Save_ReadChecksumBlock` 0x020565e8 maps: class 0 -> status 6 (corrupt), class 1 -> status 8 (empty), class 2 -> 0.
On status 0 the reader copies the data (0x020566dc) and runs the full check 0x02056478: `u16[0]==sum`, `u16[1]==-sum`, tag `S4FT`;
failure counts as corrupt.

## 5. Header data (region 7, file 0x60, 0x10 bytes; RAM shadow `0x02171df8`)

| off | size | meaning | evidence |
|---|---|---|---|
| 0 | 4 | magic `'S4FT'` | template 0x02117e50, check 0x020826b0 [V template] |
| 4 | 1 | **currently selected slot** 0..3 (`<4` enforced by 0x020826b0). Written when the slot menu confirms (0x020a842c `strb r0,[r1,#4]` on `0x02171df8`), read everywhere as `DAT_02171dfc * 0x50 + 0x021350b0` (0x020490d8, 0x0204f1c0, 0x0207aeec, 0x02052b3c, …) | [D] |
| 5..7 | 3 | must be 0 | 0x020826b0 [D] |
| 8 | 1 | unknown (0 in template) | – |
| 9..15 | 7 | validator wants `GoGameS` (0x020dd990) here, then zeroes byte 9. The template has zeros there and no writer was found, so this compare never succeeds in practice; its only caller (0x02005084) discards the result | [D]; "never written" is [I] |

Boot use of 0x020826b0: RAM shadow is zero, so it takes the `else` path: `Save_ReadHeader` (0x02056188) loads region 7 into the
shadow; if that fails (returns non-zero) it copies the template and calls `Save_WriteHeader` (0x02056174). Returns -1 either way [D].

The header is **re-checksummed and rewritten on every slot write** (first thing 0x0205614c does), which is how the selected-slot byte persists.

## 6. Slot data (0x50 bytes; RAM copies at `0x021350b0 + slot*0x50`)

The whole 0x50 bytes (including runtime-only-looking byte 0x47) are checksummed and stored (0x0205614c passes `slotbuf`, size from the region table).

| off | size | field | evidence |
|---|---|---|---|
| 0x00 | u32 | **flags** (bitfield, table below) | 0x020490d8 stores `0x0212c7f0[p*8]` here [D] |
| 0x04 | u8 | marker `0x21`, set by every save | 0x020a7410 `strb 0x21,[+4]` [D] |
| 0x05 | u8 | three 2-bit fields (bits 0-1, 2-3, 4-5) copied from `0x0212c7f5[p*8]`; forwarded to the WiFi profile | 0x020490d8, 0x0204f1c0 [D] |
| 0x06 | u16 | counter, incremented per finished game (cap 999; 10 bits in the profile) | 0x020490d8 (`<999`), `& 0x3ff` in 0x0204f1c0 [D] |
| 0x08 | u16[8] | **player name**, UTF-16LE, NUL terminated (max 7 chars + NUL; profile name buffer is also 0x10 bytes). Slot "used" test = first code unit != 0 | 0x0200a3c8 (wide strcpy) from 0x0204f1c0; 0x020af424 (name entry -> slot); 0x020a5d44 (`strlen*2`); 0x020a7324 (`u16 @+8 != 0`) [D] |
| 0x18 | u32 | **cumulative total** (cap 9,999,999; bit 0x1000 of flags set when > 29,999). Adds `0x0212c7d0` (local play) or `0x0212c7d4[p]` (WiFi) each stage | 0x020490d8 [D]; "force gems" reading is [I] |
| 0x1c | u32 | running sum of `0x0212c7e8` | 0x020490d8 [D]; meaning unknown |
| 0x20 | u32 | running sum of byte `0x0212c7cc` | 0x020490d8 [D]; meaning unknown |
| 0x24 | u32 | maximum of `0x0212c7d0` (best team value) | 0x020490d8 [D] |
| 0x28 | u32 | maximum of `0x0212c7d4[p]` (best individual value) | 0x020490d8 [D] |
| 0x2c | u8 | initialised to 1 on a fresh slot | 0x020a72b0, 0x020a7480 [D]; meaning unknown |
| 0x2d | u8 | initialised to 1 on a fresh slot | same |
| 0x2e..0x46 | – | zero in everything found | – |
| 0x47 | u8 | `0x80` on disk (set by 0x020a7410 just before writing); **overwritten in RAM with the load status** by 0x020a723c after loading | [D] |
| 0x48 | u8[4] | per-player packed bytes copied from `0x0212c858[p*4]`; low 7 bits of byte 0 forwarded to the profile | 0x020490d8, 0x0204f1c0 [D] |
| 0x4c..0x4f | – | zero in everything found | – |

New/erased slot in RAM: `memset(slot, 0, 0x50); slot[0x2c] = slot[0x2d] = 1` (0x020a72b0, `SaveSlot_Clear`) [D].

### Flag bits at +0x00 (set by 0x020490d8 from the stage result; semantics of the *conditions* are not identified)

| mask | set when | consumed |
|---|---|---|
| `0x00000004` | counter (+6) > 9 | – |
| `0x00000408` | `DAT_0212c7c9 == 2` | bits 0x1,0x2,0x200,0x400,0x1000 are copied into the WiFi profile word (0x0204f1c0, 0x020a31ac, 0x02052b3c) |
| `0x00001000` | counter (+6) > 4, or total (+0x18) > 29,999 | same |
| `0x01000200` | `DAT_0212c7cb == 2` | same (0x200) |
| `0x00800000` | `DAT_0212c7cb == 1` | – |
| `0x00040000` / `0x00080000` | `packed48[0] & 3` == 1 / 2 | – |
| `0x00002000` / `0x00004000` | `packed48[0] >> 4` == 1 / 3 (also rewrites bits 2-3 of that byte to 2 / 3) | – |

Language is **not** part of the save: `DAT_021348d8` (data-file variant) comes from the console's owner-info language
(0x02082838 -> 0x020198e4, mapped to 4..8) [D]. No settings, per-level completion table or rupee counter was found in the
slot; the only progress data are the flags/counters above. A per-level table would have to live inside the `0x2e..0x46`
range, which no code ever writes (so it does not exist in this build) [D/I].

## 7. Load / save / backup logic

**Boot (0x02005084 -> 0x020561d0 `Save_LoadOrCreate`)** [D from disassembly]

1. `r = ReadFile(1)` (all.dat -> buffer). If `r == 0`, size `== 0x800` and the 32-byte signature (region 3) matches -> `status = map(r)`, return 1.
2. else `ReadFile(2)` (backup.dat); same test -> `status`, then **`EnsureFiles` (0x02056738) rewrites both files from the buffer**, return 1.
3. else `status = map(r)` (`r` = result of the backup read). If status is 3 or 4 return 0. If `r == 0xb` call `0x02056a28` (build default image + write both files) and return 1; any other `r` (including 0 = file present but wrong size/signature) sets status 1 and returns 0 — *a corrupt-signature file is not overwritten*.
4. On return 1, `0x020826b0` loads the header shadow. Return value is unused.

`map` = `Save_MapFsResult` 0x02056e70: `0->0, 10->4, 14->3, else 1` (raw FS result codes; their SDK names were not identified). `[I]` `0xb` means "file/path does not exist".

**ReadFile 0x0205663c(which)**: only acts if `0x020197d8() == 3` (meaning unidentified [I]: presumably "save partition mounted"); otherwise returns 0 with the RAM buffer untouched, i.e. saves then exist only in RAM. which 1 -> `all.dat`, 2 -> `backup.dat`. A cached flag (`0x02171d14`, cleared by writes) skips re-reading if the same file was read last. The read (0x02056c7c) opens, stores the file size at `0x02171d18`, reads the whole file into the buffer.

**Slot read 0x02056160 `Save_ReadSlot(slot, buf)`** [V for ok / corrupt / empty on identical files; fallback order D]

- per file (all.dat first): read fails -> try next; block class 0 or checksum bad -> mark corrupt, try next; **class 1 (INIT/DelF) -> return 8 (empty) immediately, no fallback**; ok -> copy 0x50 bytes, return 0. If the good copy came from `backup.dat`, both files are rewritten (0x02056738).
- both unusable: `memset(buf, 0, size)`; status = 6 if either file was corrupt else `map(backup read result)` (1 if both missing).

**Slot write 0x0205614c `Save_WriteSlot(slot, buf)`** [V identical to `write_slot()`]: checksum+write header (from shadow) → checksum+write slot region `(slot|4)` → `EnsureFiles` (`all.dat` first, then `backup.dat`, each after a free-space check; `mkdir dataPub:/savedata/` before the first) → `status = map(...)`. Writing all.dat before backup.dat means a torn write of the main file leaves the previous good copy in backup.dat, which the reader falls back to.

**Slot erase 0x020561a4**: `{ffffffff,'DelF'}` into the slot's checksum block, then `EnsureFiles`. The slot data bytes stay in the file.

**Full reset (0x02056a28)**: called from the "erase all data" menu (`0x020c8724`, state values 1 and ≥0xb, counter `0x021349c4 == 0x3c`) and from boot when the file is missing. Builds the default image (§2) into the RAM buffer without clearing it first (RAM is bss-zero) and writes both files.

### Slot status codes (byte at slot+0x47 in RAM; 0x020a723c, 0x020a76d0, 0x020a88a8)

| code | meaning | evidence |
|---|---|---|
| 0 | loaded ok | 0x02056160 [V] |
| 1 | generic error / both files missing | 0x02056e70 [D] |
| 3, 4 | FS error (map of 14 / 10); slot cleared; 0x020a76d0 calls `0x02082ee0(0xb)` | 0x020a723c/0x020a76d0 [D] |
| 6 | corrupt; slot cleared; 0x020a76d0 raises message id 4 via `0x020ac038`; cleanup (0x020a88a8) writes a `DelF` marker | [D] |
| 7 | set by `SaveSlot_Copy` on the destination after the copy; 0x020a76d0 raises message id 5 | 0x020a7370 [D] |
| 8 | empty (INIT/DelF); slot cleared | [V] |
| 0x80 | value stored to disk | 0x020a7410 [D] |

## 8. Function list (machine-readable: `address name confidence`)

Names for 0x020561d0/0x0205663c/0x02056738/0x02056a28/0x02056564/0x0205657c/0x020569cc/0x02056120/0x020826b0 match `docs/names/string_anchors.txt`.

```
0x02056120 Save_Sum16 high
0x02056564 Save_GetRegionDesc high
0x020564e4 Save_ClassifyBlock high
0x02056478 Save_VerifyRegion high
0x020565e8 Save_ReadChecksumBlock high
0x0205657c Save_VerifyBlocks medium
0x020566dc Save_ReadBlocks high
0x020569cc Save_WriteBlocks high
0x02056d00 Save_ReadBlock high
0x02056d44 Save_CompareBlock high
0x02056ddc Save_WriteBlock high
0x02056188 Save_ReadHeader high
0x02056174 Save_WriteHeader high
0x02056160 Save_ReadSlot high
0x020562ec Save_ReadRegion high
0x0205614c Save_WriteSlot high
0x0205687c Save_WriteRegion medium
0x020561a4 Save_EraseSlot high
0x02056998 Save_EraseSlotNoFlush medium
0x020561d0 Save_LoadOrCreate high
0x0205663c Save_ReadFile high
0x02056738 Save_EnsureFiles high
0x02056a28 Save_InitDefaultImage high
0x02056b40 Save_EnsureDir medium
0x02056b74 Save_WriteFile medium
0x02056c7c Save_ReadFileToBuffer medium
0x02056e1c Save_CheckFreeSpace medium
0x02056e70 Save_MapFsResult high
0x02056ee0 Save_GetStatus high
0x020826b0 Save_ValidateHeader high
0x020a723c SaveSlot_Load high
0x020a72b0 SaveSlot_Clear high
0x020a72f0 SaveSlot_CountUsed high
0x020a7324 SaveSlot_IsUsed high
0x020a7370 SaveSlot_Copy medium
0x020a73ec SaveSlot_Erase high
0x020a7410 SaveSlot_Save high
0x020a7480 SaveSlot_ResetFlags low
0x020a74d4 SaveSlot_LoadAll high
0x020a88a8 SaveSlot_CleanupStatus medium
0x020490d8 Save_RecordStageResult medium
0x0207aeec Save_StoreResultFlags low
0x020af424 SaveSlot_CommitName low
0x0204f1c0 Wifi_BuildProfileFromSlot low
0x020a31ac Wifi_BuildProfileWord low
0x020c8724 SaveErase_MenuState medium
```

Data (addresses in `arm9.bin`): `0x020d851c s_saveMarker_DelF_block`, `0x020d8524 s_saveMarker_INIT_block`, `0x020d852c s_saveSignature32`,
`0x020d8550 g_saveRegionTable`, `0x02117e50 s_saveHeaderTemplate_S4FT`, `0x020dd990 s_saveSlotName_GoGameS`;
bss `0x02171df8 g_saveHeaderShadow` (16 B), `0x02171d10 g_saveStatus`, `0x02171d14 g_saveReadCached`, `0x02171d18 g_saveFileSize`,
`0x021152d0 g_saveLastReadId`, `0x021350b0 g_saveSlots[3]` (0x50 each), `0x0217689c g_saveImageBuf` (0x800).

## 9. Verified vs inferred

Verified by executing the game's ARM code (unicorn, FS calls and the work-area getter stubbed): the default image (all 0x800
bytes), `sum16`, the block classifier, `Save_WriteSlot` output for a sample slot with a custom header, and `Save_ReadSlot`
status/data for ok, corrupt and empty. Constants (signature, markers, template, region table, tags, `GoGameS`) compared
byte-for-byte with `arm9.bin`.

**Not verified / open**

- No genuine save file exists here: the meaning of the slot fields and flags, and whether the game leaves 0x2e..0x46 and 0x4c..0x4f zero, are from code reading only.
- The untouched bytes of the default image are 0 only if the work-area buffer is bss-zero at that time (the harness starts from zeros; crt0 bss clearing not checked).
- The FS result numbers (`0xb`, `10`, `14`, `7`) and what `0x020197d8() == 3` tests are not tied to SDK names.
- `Save_LoadOrCreate` step 3 as read from the disassembly does not rebuild a file whose read succeeded but whose size/signature is wrong; not run against such input.
- Field meanings ("force gems", counters, flags) are guesses from usage; the stage-result globals `0x0212c7c8..0x0212c858` were not decoded.
