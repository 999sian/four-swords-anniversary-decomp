# TWL (DSi) region of Four Swords Anniversary Edition

Tool: `python3 tools/twl.py <rom> [--out DIR] [--arm9 arm9.bin] [--syms symbols.txt]`
(exit 0 = every check below passed). Outputs are in `extract_twl/` (EUR) and `extract_twl/usa/`.
Labels: **[VERIFIED]** = reproduced by `tools/twl.py` or a command quoted here; **[INFERENCE]** = reasoning, not proven.

## Answers

1. **ARM9i and ARM7i are readable, from the ROM alone.** Both are modcrypt (AES-128-CTR) encrypted; the key is
   derived from the ROM header (`"Nintendo"`+game code, and the header's own ARM9i HMAC). No console-unique key, no
   BIOS. Decrypted output is proven correct by the header's own SHA1-HMACs (`0x350`, `0x364`) *and* the whole digest
   tree over the TWL region. **[VERIFIED]**
2. **The ARM9i is the code at `0x021870C0`–`0x0218B840` that the ARM9 calls.** It is a TWL-SDK "LTD autoload"
   block. It is *loaded* at `0x02400000` (header) and *copied by the ARM9's own crt0* to `0x021870C0`, directly after
   the ARM9's static `.bss` (`0x02127280`–`0x021870C0`). **35 distinct call targets** (69 call sites) from ARM9 code fall
   in it and all sit on real function starts. The `0x4768` block ≈ ARM9i `0x4794` observation was right in spirit:
   image = 4-byte prefix + `0x4780` payload + 16-byte autoload entry. **[VERIFIED]**
3. **ARM7i** = DSi-mode ARM7 services (WLAN "DRAGON"/Devicescape WPA supplicant, FAT with SD + NAND devices, title/NAM paths). It is independent of ARM9 decomp and now has a complete ADS source reproducing the decrypted image for PAL/USA/JPN. **[VERIFIED structure and bytes; role INFERENCE]**
4. **ARM9 secure area (first `0x800` bytes)**: KEY1 decryption and exact re-encryption now verify in PAL/USA/JPN using the local private ARM7 BIOS. The plaintext layout and17 Thumb SVC stubs per region are verified; full native reconstruction remains unfinished. See [§ Secure area](#arm9-secure-area).
5. **This ROM is DSiWare, not a cartridge title.** Title-id type byte (`0x234`) is `04` (`00030004 4B513956`), the
   header has a `public.sav` size (`0x4000`), NAND access bit, and *both* modcrypt areas set. The retail modcrypt
   key derivation applies unchanged. **[VERIFIED header]** (It is the free 2011 DSiWare title, distributed to the
   project as `.nds`/`.cia`.) **[INFERENCE: provenance]**

## Sources relied on

- GBATEK "DSi Cartridge Header" (`https://problemkaputt.de/gbatek-dsi-cartridge-header.htm`): field map,
  HMAC/digest layout, modcrypt key/IV rules, `SCFG_A9ROM` note.
- GBATEK "DSi Advanced Encryption Standard (AES)" (in `gbatek.htm`): key scrambler
  `Key = ((KeyX xor KeyY) + FFFEFB4E295902582A680F5F1A4F3E79h) ROL 42`, AES-CTR little-endian description.
- Python `cryptography` 50.0.1 (AES-ECB/CTR primitives), stdlib `hmac`/`hashlib`.
- HMAC-SHA1 key: the 64 bytes stored inside the ROM itself (GBATEK: "also stored in most DSi cartridges"). Found by its
  published prefix `21 06 C0 DE BA` and confirmed by reproducing header HMAC `0x33C`; it sits at ROM `0xC8F7C` =
  ARM9 file `0xC4F7C` = RAM `0x020C8F7C` (EUR) / ROM `0xC8F5C` (USA). `extract/arm9/hmac_sha1_key.bin` is the same.
- I did **not** read melonDS/ndstool/TWLTool source in this run; the byte-order of the AES operation was fixed
  empirically (below). No keys from unofficial sources were used.

## Header, byte level (EUR `KQ9V`; USA `KQ9E` differences at the end)

| off | len | field | EUR value |
| --- | --- | --- | --- |
| `0x00` | 12 | title | `ZELDA 4SWORD` |
| `0x0C` | 4 | game code / maker | `KQ9V` / `01` |
| `0x12` | 1 | unit code | `03` (DSi-only) |
| `0x1C` | 1 | DSi flags | `03`: b0 TWL region, **b1 modcrypted**, b2=0 retail key |
| `0x20/24/28/2C` | 4 each | ARM9 rom/entry/load/size | `0x4000` / `0x02004800` / `0x02004000` / `0x123600` |
| `0x30/34/38/3C` | 4 each | ARM7 rom/entry/load/size | `0x127600` / `0x02380000` / `0x02380000` / `0x25860` |
| `0x68` | 4 | banner offset | `0x14D400` |
| `0x6C` | 2 | secure-area CRC16 | `0xC01C` |
| `0x80` | 4 | NTR ROM size | `0xDDAE00` |
| `0x88` / `0x8C` | 4 | ARM9 / ARM7 "parameters table" offset | `0xFE4` / `0x544` = NitroSDK `ModuleParams` (see below) |
| `0x15C/0x15E` | 2 | logo CRC / header CRC | `0xCF56` / `0xD2CC` |
| `0x180..0x193` | 20 | MBK1..MBK5 | `8185898d 8084888c 9094989c 8084888c 9094989c` |
| `0x194..0x19F` | 12 | MBK6..8 ARM9 | `00000000 4037c007 00374007` |
| `0x1A0..0x1AB` | 12 | MBK6..8 ARM7 | `c0370008 4037c007 00374007` |
| `0x1AC` / `0x1AF` | 3 / 1 | MBK9 / WRAMCNT | `0f0000` / `03` |
| `0x1B0` | 4 | region flags | `0x0000000C` (EUR+AUS); USA `0x2` |
| `0x1B4` | 4 | access control | `0x10` = NAND access only |
| `0x1B8` | 4 | ARM7 SCFG_EXT7 | `0x00040406` |
| `0x1BF` | 1 | flags | `01` (DSi touchscreen mode) |
| `0x1C0/1C4/1C8/1CC` | 4 each | ARM9i rom / reserved / load / size | `0xDDB000` / 0 / `0x02400000` / `0x4794` |
| `0x1D0/1D4/1D8/1DC` | 4 each | ARM7i rom / SD device list / load / size | `0xDDF800` / `0x03800F40` / `0x02E80000` / `0x49710` |
| `0x1E0/1E4` | 4 each | digest NTR region off/len | `0x4000` / `0xD8F400` (ends at sector table) |
| `0x1E8/1EC` | 4 each | digest TWL region off/len | `0xDDB000` / `0x4E000` |
| `0x1F0/1F4` | 4 each | sector hashtable off/len | `0xD93400` / `0x45600` (14208 slots, 14197 used) |
| `0x1F8/1FC` | 4 each | block hashtable off/len | `0xDD8A00` / `0x22B0` (444 blocks) |
| `0x200/204` | 4 each | sector size / sectors per block | `0x400` / `0x20` |
| `0x208` | 4 | banner size | `0x23C0` |
| `0x20C..0x20F` | 4x1 | shared2 sizes 0,1 / EULA ver / ratings | `00 00 01 00` |
| `0x210` | 4 | total ROM size incl. DSi area | `0xE29000` |
| `0x214..0x217` | 4x1 | shared2 sizes 2..5 | `00` |
| `0x218` / `0x21C` | 4 | ARM9i / ARM7i parameters table offset | `0xFB0` / `0x52C` = LTD autoload table (see below) |
| `0x220/224` | 4 each | modcrypt area 1 off/size | `0xDDB000` / `0x47A0` (= ARM9i size rounded to 16) |
| `0x228/22C` | 4 each | modcrypt area 2 off/size | `0xDDF800` / `0x49710` |
| `0x230` | 8 | title id | `00030004 4B513956`, type byte `04` = DSiWare |
| `0x238/23C` | 4 each | public.sav / private.sav size | `0x4000` / 0 |
| `0x2F0` | 16 | age ratings | `00000080 870086 87 80 00…` |
| `0x300` | 20 | HMAC ARM9 (with secure area) | `98ebc837…6823` |
| `0x314` | 20 | HMAC ARM7 | `3eb1578a…7aad` |
| `0x328` | 20 | HMAC digest master | `e66a7943…07b3` |
| `0x33C` | 20 | HMAC banner | `a49d3df2…bcba` |
| `0x350` | 20 | HMAC ARM9i (decrypted) | `12d1e2df…d74f` |
| `0x364` | 20 | HMAC ARM7i (decrypted) | `9ff4e467…7e63` |
| `0x378`, `0x38C` | 20 | reserved (NDS-whitelist HMACs) | zero |
| `0x3A0` | 20 | HMAC ARM9 minus first 0x4000 | `4b28318c…93d7` |
| `0xF80` | 128 | RSA-SHA1 signature over `[0..0xDFF]` | present |
| `0x1000..0x3FFF` | 0x3000 | GBATEK "non-load area"; here random-looking (25 % of bytes >= 0x80), differs EUR/USA, not covered by any hash | |

USA (`KQ9E`, file `0xDD3400`) differs in: game code, ARM9 size `0x1235E0`, secure CRC `0xDDC3`, NTR size
`0xD85000`, header CRC `0xE86A`, region `0x2`, ARM9i/ARM7i rom offsets `0xD85400`/`0xD89C00`, digest lengths/offsets
(`0x1E4=0xD3B000`, `0x1E8=0xD85400`, `0x1F0=0xD3F000`, `0x1F4=0x43D00`, `0x1F8=0xD82E00`, `0x1FC=0x21E8`),
total size `0xDD3400`, modcrypt offsets, title id `…4B513945`, ratings, all HMACs that cover ARM9/ARM9i, RSA.

### Verification results (both ROMs: all OK) **[VERIFIED]**

| check | EUR | USA |
| --- | --- | --- |
| logo CRC16, header CRC16 | OK | OK |
| secure-area CRC16 over ROM `[0x4000..0x7FFF]` *as stored* | OK (`0xC01C`) | OK (`0xDDC3`) |
| HMAC `0x300` ARM9 (with secure area), `0x3A0` ARM9 from `+0x4000`, `0x314` ARM7, `0x33C` banner | OK | OK |
| HMAC `0x350` ARM9i, `0x364` ARM7i — **only after modcrypt decryption** | OK | OK |
| digest sectors (EUR 14197, USA 13860 x 0x400), NTR region from ROM, TWL region from *decrypted* data | OK | OK |
| digest blocks (EUR 444, USA 434 x 32 sectors), digest master `0x328` | OK | OK |
| RSA-SHA1 at `0xF80` | **not verifiable** (public key is in the DSi ARM9 BIOS) | same |

Digest details: sector `i` = HMAC over `0x400` bytes, NTR region sectors first then TWL region sectors; the block hash =
HMAC over 32 consecutive sector hashes (640 bytes); master = HMAC over the block table. The tail slots of the sector
table are zero.

## Modcrypt **[VERIFIED]**

Header `0x1C` bit1 = 1 (modcrypted), bit2 = 0 and `0x1BF` bit7 = 0 (so *retail* key, not the debug key), area 1 = ARM9i,
area 2 = ARM7i (typical DSiWare layout).

- `KEY_X = "Nintendo" || gamecode || reverse(gamecode)` (16 bytes), `KEY_Y = HMAC[0x350..0x35F]` (the ARM9i plaintext hash).
- Both taken as **little-endian** 128-bit integers: `K = ROL128((X xor Y) + FFFEFB4E295902582A680F5F1A4F3E79, 42)`.
- Counter-mode: IV1 = `HMAC[0x300..0x30F]` (ARM9 hash), IV2 = `HMAC[0x314..0x323]` (ARM7 hash); each area decrypts
  from `IV+0` at the start of its data.
- Implementation that verifies: AES-128 key = `K` as **big-endian** bytes, counter = byte-reversed IV incremented big-endian,
  and every 16-byte data block byte-reversed before and after the XOR (`modcrypt()` in `tools/twl.py`; equivalent to
  "everything is a little-endian 128-bit number", which is how the DSi AES block treats its registers).
  Of 32 byte-order variants tried (2 integer conventions x key/iv/data/counter flips) exactly one reproduces the
  header hash; that is the one implemented.
- EUR derived key `898ff2265bd7c3176fdb56355bb3281a`, USA `3c01499d65f4dfd730f9625ea877b5ca` (function of the
  header only).
- Result: ARM9i entropy 7.990 -> 6.125 bits/byte, ARM7i 7.999 -> 6.048; ARM9i's 12 padding bytes
  (`0x4794..0x479F`) decrypt to `FF`; `HMAC(decrypted ARM9i[0:0x4794]) == hdr[0x350]`,
  `HMAC(decrypted ARM7i) == hdr[0x364]`; plus the TWL digests. ARM7i is **byte-identical** EUR = USA; ARM9i differs
  in 445 bytes (absolute addresses shifted by the 0x20-byte-smaller USA ARM9, see below).

Files: `extract_twl/arm9i.bin` (0x4794), `arm7i.bin` (0x49710), `arm9i_autoload0_021870C0.bin`,
`arm7i_autoload0_03040000.bin`, `arm7i_autoload1_02F88000.bin`, `twl_header.bin` (first 0x1000), `arm9_to_arm9i_calls.tsv`.
USA equivalents under `extract_twl/usa/` (its ARM9i autoload is `…021870A0`).

## ARM9i **[VERIFIED unless marked]**

### Structure
`arm9i.bin` = `[4 bytes 0][payload 0x4780][16-byte autoload entry]`. The entry (`arm9i+0x4784`) is
`{load addr 0x021870C0, size 0x4780, sinit 0x021870C0, bss 0x34420}`. So payload byte 0 (`arm9i+4`) lives at `0x021870C0`, image byte 0 at
`0x021870BC` (addr = `0x021870BC + file offset`), payload ends `0x0218B840`, its `.bss` is
`0x0218B840..0x021BFC60`. The first `0x20` payload bytes (`0x021870C0..0x021870DF`) are zero; code (mixed Thumb/ARM) begins at `0x021870E0`
(the first ARM9 call target, `push {r3, lr}`).

### How the game maps it
The ARM9 crt0 (`0x02004C98..0x02004D70`, standard TWL-SDK `LTDAUTOLOAD` loop) does, in order:
`if (*(u8*)0x04004000 & 3) != 1 -> skip` (GBATEK: `SCFG_A9ROM==01h` = "DSi console running in DSi mode");
`if *(u32*)0x02FFE1CC == 0 -> skip` (header copy `0x02FFE000+0x1CC` = ARM9i size); then walks the list at
`0x02004FB0` = `{0x02404784, 0x02404794, 0x02400004, 0}` and copies each entry from the load area
(`0x02400004` = ARM9i load address + 4) to the entry's address and zero-fills its bss; `0x02004D84` additionally
consumes the entry's third word (`0x021870C0`, an `sinit`-style list start) **[INFERENCE on that last step]**.
`0x02404784..0x02404794` is exactly the 16-byte entry above (`0x02400000 + 0x4784`).
In NTR (DS) mode the block is never loaded, so all ARM9 calls into it must be DSi-gated.
Header `0x218 = 0xFB0` is that table's offset (`0x02004000 + 0xFB0`); header `0x88 = 0xFE4` is the ARM9
`ModuleParams` at `0x02004FE4`: `{autoload_list 0x021275E0, list_end 0x02127600, autoload_start 0x02127280,
static_bss_start 0x02127280, static_bss_end 0x021870C0, compressed_end 0, sdk_version 0x05057534, 0xDEC00621, 0x2106C0DE}`.
(`0x05057534` = major 5, minor 5, relstep `0x7534` in NitroSDK convention **[INFERENCE]**.) The ARM9 autoload list
holds ITCM `0x01FF8000` (size `0x2C0`) and DTCM `0x02FE0000` (size `0xA0`, bss `0x960`). Note the ROM *does* have a
module-params block and a TWL LTD table (`0xDEC01463 0x6314C0DE` follows it); it is the 12-byte build-info trailer
after the ARM9 that is absent.

Consequences for `dsd`:
- ARM9 `.bss` is `0x02127280`/`0x02127600` .. `0x021870C0` (static bss end from `ModuleParams`), not "unknown".
- The 77 "unresolved" relocations were targets in the ARM9i block. Model the ARM9i as a second module linked at
  `0x021870C0` (raw `arm9i_autoload0_021870C0.bin`, Thumb/ARM mixed, entry table unknown) and its own `.bss`
  `0x0218B840..0x021BFC60`; addresses in `0x02187000..0x021870BF` are ARM9 `.bss` variables, not ARM9i.

### Evidence that base `0x021870BC` is right
1. `arm9i` branches into the ARM9: with base `0x021870BC`, **265 BL/BLX sites** (110 distinct callees) land exactly
   on an ARM9 function start from `dsd/arm9/symbols.txt`; base `0x021870C0`: 0; `0x021870B8`: 2; `0x021870BE`: 26; `0x02400000`: 0.
2. The reverse direction: ARM9 **code** (below `0x020C8DE0`) has **35 distinct BL/BLX targets, 69 call sites** into
   `0x021870C0..0x0218B840` (55 ARM BL, 7 Thumb BL, 6 ARM BLX, 1 Thumb BLX; no plain `B`, no literal pointers to them);
   each starts on a genuine prologue/leaf (table below). The 35 equals dsd's distinct-target count; dsd counted 77
   relocations, I find 69 call sites, and I could not reproduce the other 8 (dsd's list was not available to me).
3. The autoload entry, the crt0 loop, the header offsets `0x218`, and the literal `0x0218B858/…840/…844` (ARM9i
   variables just past the payload) all agree.

| target | arm9i off | kind (from ARM9) | sites | first caller | first insn |
| --- | --- | --- | --- | --- | --- |
| `021870E0` | 0x0024 | arm-blx | 1 | `020C8920` | `push {r3, lr}` |
| `02187338` | 0x027C | thumb-bl | 1 | `02005472` | `push {r3-r7, lr}; sub sp,#0xb0` (parses a `drive:` prefix) |
| `02187478` | 0x03BC | arm-blx | 1 | `020C7CE4` | `push {r4-r7, lr}` |
| `02187538` | 0x047C | arm-blx | 1 | `020C7CFC` | `ldr r0,[pc,#0x14]` |
| `02187558` | 0x049C | arm-blx | 1 | `020C7D08` | `push {r4-r7, lr}` |
| `021875F4` | 0x0538 | arm-blx | 1 | `020C7D28` | `ldr r1,[pc,#0x34]` |
| `02187634` | 0x0578 | arm-blx | 1 | `020C7D50` | `push {r4-r7, lr}` |
| `021876F4` | 0x0638 | thumb-bl | 1 | `0200DE22` | `svc #0x20` (BIOS stub) |
| `021876FC` | 0x0640 | thumb-bl | 1 | `0200DE5E` | `movs r3,#0x60` |
| `02187708` | 0x064C | thumb-bl | 1 | `0200DE7E` | `svc #0x25` |
| `0218770C` | 0x0650 | thumb-bl | 1 | `0200DE9A` | `mov ip,r1` (BIOS stub) |
| `02187718` | 0x065C | thumb-bl | 1 | `0200DEBA` | `svc #0x27` |
| `0218771C` | 0x0660 | thumb-bl | 1 | `0200DED6` | `svc #0x28` |
| `02187720` | 0x0664 | thumb-blx | 1 | `0200DE46` | `push {r3-r7, lr}; sub sp,#0x80` |
| `02187924` | 0x0868 | arm-bl | 1 | `020876D4` | `bl 0x0200feb4` |
| `02188F10` | 0x1E54 | arm-bl | 1 | `02012AAC` | `push {r4-r8, lr}` |
| `02189338` | 0x227C | arm-bl | 1 | `020166D4` | `push {r3, lr}` |
| `02189350` | 0x2294 | arm-bl | 2 | `02012CF4` | `push {r3, r4, lr}` |
| `021893A0` | 0x22E4 | arm-bl | 18 | `020135D0` | `push {r4, r5, lr}` |
| `021893F8` | 0x233C | arm-bl | 7 | `02014110` | `push {r4, r5, lr}` |
| `0218947C` | 0x23C0 | arm-bl | 7 | `02012FFC` | `push {r4, lr}` |
| `021894E4` | 0x2428 | arm-bl | 2 | `0201CED0` | `push {r3, lr}` |
| `0218A5B8` | 0x34FC | arm-bl | 1 | `02018738` | `push {r3, lr}` |
| `0218A620` | 0x3564 | arm-bl | 1 | `02019FF0` | `push {r4-r8, lr}` |
| `0218A6B0` | 0x35F4 | arm-bl | 1 | `0201D01C` | `push {r4, lr}` |
| `0218A76C` | 0x36B0 | arm-bl | 2 | `0201CA14` | `push {r4, lr}` |
| `0218A7B8` | 0x36FC | arm-bl | 1 | `020051CC` | `ldr ip,=…; mov r0,#1; bx ip` (called from `main`) |
| `0218A804` | 0x3748 | arm-bl | 1 | `02082A78` | `mov r1,r0` |
| `0218A848` | 0x378C | arm-bl | 1 | `020A47C4` | `ldr r0,[pc,#8]` |
| `0218A860` | 0x37A4 | arm-bl | 3 | `02082FA4` | `ldr r1,=…; str r0,[r1,#4]; bx lr` (setter) |
| `0218A870` | 0x37B4 | arm-bl | 1 | `020BC8F0` | `ldr r0,=…; ldr r0,[r0,#4]; bx lr` (getter) |
| `0218AA9C` | 0x39E0 | arm-bl | 1 | `020A469C` | `push {r3-r8, lr}` |
| `0218AC04` | 0x3B48 | arm-bl | 1 | `02012308` | `ldr r2,[r0,#0x204]; mov r1,#0x14; mul` |
| `0218B0E4` | 0x4028 | arm-bl | 1 | `02012388` | `push {r3-r9,sl,fp,lr}` |
| `0218B768` | 0x46AC | arm-bl | 1 | `02012244` | `push {r3-r8, sb, lr}` |

(`extract_twl/arm9_to_arm9i_calls.tsv` has all callers.) The previously noted `0x02187338` (called by `func_02005470`)
and `0x0218A7B8` (called from `main`) are both real function starts.

### What it is **[INFERENCE from code shape]**
TWL-only SDK code that an NTR-compatible ARM9 must not link statically: a path/`drive:` parser and FS glue
(`0x02187338`), thunks for the DSi BIOS crypto SWIs (`svc 0x20/0x22/0x25/0x27/0x28`; GBATEK names SWI 22h = RSA
decrypt and SWI 27h = SHA1 compute) called by ARM9 wrappers at `0x0200DE22..0x0200DED6`, a set of small
getters/setters over its own `.bss`, and helpers around OS mutex/IRQ calls (it most often calls
`0x0200E42C`, a function that begins by calling `0x02019704` = `mrs cpsr; orr #0x80` = *OS_DisableInterrupts*, and
`0x02019718` = *OS_RestoreInterrupts*). Only 3 short ASCII fragments exist in it (no path strings); the SD/NAND path
strings live in the ARM7i.

ARM9i now has six native C functions/324B linked among regional raw gaps.
The shared backend preserves the four-byte load prefix,0x4780-byte autoload
payload and16-byte descriptor, including sinit/BSS words. Header0x1c4 is
reserved zero, not a CPU entry. ELF entry zero is linker metadata. Native
coverage uses the18,324-byte complete image; full function inventory is unknown.
Independent native/backend reviews reproduce all9 regional ARM7/ARM7i/ARM9i
links and115 API/registry/metadata checks. Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with native ARM7/ARM7i/ARM9i linking. All 2,497 final tracked files agree after document synchronization; computational inputs and existing claim fields remain unchanged through testing. All 12 isolated ARM9/data links pass. Native ownership, source-audit, data-boundary and pointer regressions pass; final authoritative audits and regenerated models agree.
See[batch27](SEMANTIC_CONVERSION_BATCH27.md).

## ARM7i **[VERIFIED structure, INFERENCE role]**
`arm7i.bin` = `[4 bytes][block0 0x3F50 -> 0x03040000 (bss 0x3B48, sinit 0x03043D74)][block1 0x4579C -> 0x02F88000
(bss 0x1AA74, sinit 0x02FCBAD0)][2x16-byte entries]` (`4 + 0x3F50 + 0x4579C = 0x496F0`). The NTR ARM7's own crt0
points at it: ARM7 file `0x52C` (= header `0x21C`) = `{0x02EC96F0, 0x02EC9710, 0x02E80004}`; header `0x8C = 0x544` is its `ModuleParams`.
Block0 is WRAM code, block1 is main-RAM code+data. Strings: `sdio_wlan`, `DRAGON`, "Devicescape Agent Supplicant 2.0.1",
"wpa_supplicant v0.5.9-Devicescape", WMI/HTC (Atheros WLAN), `SD1p0a..3a`, `DEVCTL_*` (FAT block device),
`nand:/title/…`, `nand:/shared2/%04X`, `public.sav`, `private.sav`, `/data/banner.sav`, `sdmc:/private/ds/app/`.
Role: DSi-mode ARM7 service layer (WLAN + FAT + NAM), independent of ARM9 decomp. The complete image and both autoload payloads are source-owned below.

### Source ownership **[VERIFIED]**

`dsd/arm7i/native_functions.tsv` registers20 native C functions/808B. The
first eight copy/compare halfwords, write little-endian integers and transfer
word fields. Twelve further methods insert/unlink nodes, copy six halfwords,
compare two bytes, clear/update a20-byte token-history prefix, fill bytes,
transform ASCII lowercase bytes, copy/count byte pairs and read little-endian16.
Names describe observed operations; original SDK identities are unproven.
`src/arm7i/arm7i.s` retains raw gaps/prefix/LTD; the generator confirms all
regional images equal and excludes exactly registered extents.

The shared `tools/link_arm7.py --module arm7i` pipeline validates native
CodeWarrior objects, runtime symbols, segments, input hashes and all300,816
concatenated bytes; both autoload slices match independently. Native code is
148B in block0 and660B in block1,0.2686% of the complete image. Raw gaps/data
receive no semantic credit; the function inventory is described below. TWL1d4
is an SD/MMC device-list pointer, not a CPU entry. ELF entry0 is documented
empty-main bookkeeping, with no original ARM7i execution-entry claim. ARM7
retains its independently verified original entry. Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with native ARM7/ARM7i linking. All 2,489 final tracked files agree after document synchronization; computational inputs and existing claim fields remain unchanged through testing. All 21 isolated ARM9/data links pass. Native ownership, source-audit, data-boundary and pointer regressions pass; final authoritative audits and regenerated models agree.
See[batch26](SEMANTIC_CONVERSION_BATCH26.md).

### Function inventory and relocating natives **[VERIFIED]**

`dsd/arm7i/functions.tsv` lists 1,543 functions (1,539 ARM, 4 Thumb SVC stubs at `0x02FCC414..0x02FCC433`)
covering 291,862 of 300,780 autoload bytes; extents include trailing literal pools, the rest is data.
`python3 tools/arm7i_inventory.py` regenerates it from Ghidra analysis of both autoloads
(`tools/ghidra/SeedArm7i.java`, `ExportArm7i.java`) seeded only with ROM-proven entries: unconditional ARM7
`bl` targets into ARM7i, ARM7/ARM7i pointer words whose target begins with an unconditional ARM instruction
outside analyzed functions, odd (Thumb) pointer words, and native registry starts. Loops entered by `b test`,
which Ghidra splits, are rejoined when the body branches back over the entry; `tools/test_arm7i_inventory.py`
checks that rule and pool ownership. `tools/audit_public.py` reports ARM7i native coverage against this inventory.

ARM7i natives relocate through the shared `tools/link_arm7.py` path like ARM9i: undefined symbols must be other
natives or rows of `dsd/arm7i/externals.tsv` (equal addresses in every region). ARM7i is ARMv4T: the linker
rejects direct calls that cross ARM/Thumb, so ARM7i code reaches Thumb code through the image's ARM veneers;
pointers to Thumb symbols still get bit 0. New natives use their address as the
`ARM7I_FUNCTION` selector, and `tools/arm7i_diff.py` compares one block with its ROM extent. Natives:
87 functions / 1,624 bytes in `src/arm7i/native_leaf.c` … `native_leaf5.c`.

`make rom-rebuild` consumes `$(BUILD)/arm7i/arm7i.bin`; `tools/rom_rebuild.py` re-encrypts the source-built image for the selected region. Build checks for each region:

```sh
make build/arm7i/arm7i.bin
make REGION=usa build/usa/arm7i/arm7i.bin
make REGION=jpn build/jpn/arm7i/arm7i.bin
```

Each target compares the full image and both autoload slices to that region's decrypted extraction. Full-ROM byte identity uses `make rom-rebuild REGION=<pal|usa|jpn> ROM_ORIG=<matching dump>`.

## ARM9 secure area
Facts **[VERIFIED]**: first `0x800` bytes of ARM9 (ROM `0x4000..0x47FF`): entropy 7.916 (2048 bytes; the expectation
for random data of that length is ~7.92), no duplicated 8-byte block, no `encryObj`. The next `0x800` bytes have
entropy 5.80 (code). EUR vs USA: only **9 of 2048** bytes equal in the first `0x800` (chance level), but **2042 of
2048** equal in the next `0x800` -> the first `0x800` bytes are a function of the game code, the rest is shared
code. Header CRC16 at `0x6C` equals CRC16 of the stored ROM bytes `[0x4000..0x7FFF]` in both ROMs, and `0x78`
(secure-area disable) is zero.
**[VERIFIED]** The local private ARM7 BIOS supplies the existing KEY1 tool's
known-good NDS Blowfish table. PAL/USA/JPN each decrypt to `encryObj`, the
`FF DE FF E7 FF DE` marker, matching CRC16 of plaintext`[0x10..0x7FF]`, and
final`00 00`. The correct operation order decrypts the first8 bytes at level2,
then all first`0x800` bytes at level3. Re-encryption reverses those operations
and exactly reproduces every stored byte. Private BIOS/key/plaintext inputs
remain outside public source.

Each region has17 Thumb `svc;bx lr` stubs with identical service-number sets
and regional offsets. Actual called entries are:

| Service | PAL | USA | JPN |
|---|---|---|---|
| SVC0x0E (14) CRC16 |`0200457C`|`020044AA`|`0200434C`|
| SVC0x03 (3) wait |`020046B8`|`02004146`|`020042EA`|

All33 original BLX sites and27 complete original caller extents are reviewed:
each region has8 ARM9 wait sites,2 ARM9 CRC sites and1 ARM9i wait site. Wait
callers replace returned r0 before its first use. CRC callers use r0=`0xFFFF`,
r1=record and r2=`0x300`;the low16 result is stored at record+`0x10`. No immediate
ARM7/ARM7i prefix calls or genuine stored callback pointers were found.

The regional mapper now corrects the two stale copied PAL symbol addresses
and drops two unused redundant local labels per USA/JPN. All surviving
non-address metadata,relocations,aliases and other model files stay unchanged.
The unsupported unused pointer-first four-argument CRC prototype is removed.
The existing BSS/mapper regression adds seven checks. This changes zero ROM
bytes and earns zero native function/data credit. Remaining plaintext bytes
and a source reconstruction/encryption build path still need reversal.
Evidence:`build/secure-native-next1/` and`build/integration-next35/`.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds and all nine ARM7/ARM7i/ARM9i native images. All 2,522 final tracked files agree; computational inputs and existing claim fields stay preserved during testing. All 21 isolated ARM9/data links pass. Data228/228 and native/source/data regressions pass; full semantic completion remains false.

## Full-ROM rebuild

The TWL region can be carried verbatim (bytes `0xDDB000..0xE29000`) **iff** the ARM9 stays byte-identical, which is
the goal of a matching decomp. If anything in the ARM9 changes, regenerate:

| dependent on ARM9 bytes | how |
| --- | --- |
| header `0x2C` size (and every later offset: ARM7 `0x30`, FNT/FAT `0x40..`, banner `0x68`, `0x80`, `0x1E4`, `0x1E8..0x1FC`, `0x210`, `0x220..0x228`, `0x1C0/0x1D0`) | only if the ARM9 *size* changes (layout shifts) |
| `0x300` HMAC ARM9 (with secure area) and `0x3A0` (from `+0x4000`) | HMAC-SHA1 with the in-ARM9 key; the key must stay at RAM `0x020C8F7C` |
| `0x6C` secure-area CRC16 | only if ROM `0x4000..0x7FFF` changes |
| modcrypt **ciphertext of ARM9i** | IV = `HMAC[0x300]`; plaintext and `0x350` unchanged, re-encrypt (`modcrypt()` is its own inverse) |
| NTR digest sector hashes for every `0x400` sector overlapping the ARM9 (sector 0..1165, last shared with ARM7), block hashes covering them, `0x328` master | recompute; TWL sector hashes cover the *plaintext* ARM9i/ARM7i and are unaffected |
| `0x15E` header CRC16 | recompute after any header change |
| `0xF80` RSA-SHA1 | **not regenerable** (private key unknown); any header change invalidates it. A byte-identical rebuild is the only way to keep it valid |
| ARM9i contents | contains 265 absolute call sites into ARM9 function addresses and the ARM9 `ModuleParams`/LTD table give its link address `0x021870C0`; if ARM9 function addresses or static-bss end move, the ARM9i must be relinked and re-encrypted (`0x350`, `0x364` unaffected only if the ARM9i plaintext is unchanged) |
| unaffected: ARM7 (`0x314`), ARM7i (`0x364`, ciphertext IV = `HMAC[0x314]`), banner (`0x33C`), header `0x1000..0x3FFF` | carry verbatim |

`0x1000..0x3FFF` and `0x400..0xDFF` outside the fields above are not covered by any hash except the RSA range `[0..0xDFF]`.
`tools/twl.py` is the regeneration oracle: it reproduces every stored hash from the ROM, so a rebuild can be checked
with `python3 tools/twl.py <rebuilt.nds> --arm9 <arm9.bin>` (exit 0 = all consistent).

## The ROM rebuild path: both crypto layers are now reversible, and here is what is left

`extract/` was a one-way trip. Of the two layers that protect the ARM9 payload:

| layer | algorithm | state |
|---|---|---|
| modcrypt | AES-128-CTR, byte-reversed domain | **already reversible** — CTR is its own inverse, so `modcrypt` both ways is the same call |
| secure area | ds-rom two-level Blowfish (level 2 on the first block, level 3 on the first 0x800 bytes; ds-rom order) | **was decrypt-only** — `Blowfish` had no `encrypt`, so the area could be opened but never closed again |

`Blowfish.encrypt` is now implemented and proved by the acceptance test this project gates on:

```
modcrypt (AES-128-CTR): round trip exact = True, and it is a real transform = True
secure Blowfish level 2: round trip exact = True
secure Blowfish level 3: round trip exact = True
```

The mechanism, since it is the reusable part: `_decrypt_block` walks the subkey schedule `p` from 17
down to 0 and `_encrypt_block` walks it 0 up to 17, so standard Blowfish's D_K is E_K with the key
schedule reversed. The data-direction encrypt is therefore the *same* block function run against
`p[::-1]` — `_encrypt_block_rev` — and no new primitive is needed.

**The rebuild is done: `tools/rom_rebuild.py`** (`make rom-rebuild REGION=<r> [ROM_ORIG=<original.nds>]`).
Inputs are the linked ARM9 (`$(BUILD)/link-src/build/arm9.bin`), source-built ARM7/ARM9i/ARM7i,
the separately assembled `.blob` (`src/blob/secure_area.s` -> `$(BUILD)/blob/secure_area.bin`), and
the ignored local `rom_assets/<region>/` manifest (header template including RSA
signature, non-load area, banner, and NitroFS payloads, captured from user ROMs
with `tools/rom_rebuild.py capture <orig.nds> --region <r>`).

1. **Reassemble** — header template at 0, non-load area, ARM9 with the manifest-hash-checked `.blob`
   spliced over its first `0x800` bytes, ARM7, FNT/FAT regenerated from the manifest file rows (and
   checked against the recorded offsets/sizes/ranges), banner, payloads, ARM9i/ARM7i. Gaps are `0xFF`.
2. **Recompute** layout fields, CRC16 `0x6C`/`0x15E`, HMACs `0x300`/`0x314`/`0x328`/`0x33C`/`0x350`/
   `0x364`/`0x3A0`, the digest tree, and modcrypt. The HMAC key is located inside the rebuilt ARM9 by
   its prefix and accepted only if it reproduces the template's banner HMAC; every input must also
   reproduce its template HMAC.
3. **Gate** — `twl.py`'s 12 checks always; with `--orig` also a byte-for-byte diff. The original
   dump is a comparison oracle only. No BIOS is needed: the stored secure area is source data.

**The one field that cannot be reproduced: RSA-SHA1 `0xF80`** (128 bytes, signature over header
`[0..0xDFF]`). The private key is Nintendo's, in the DSi ARM9 BIOS. It is carried verbatim from the
header template, so it is valid **iff** header `[0:0xE00]` is unchanged from the signed original —
which a byte-identical rebuild guarantees. `rom_rebuild.py` reports whether it stayed valid. Any change
to the ARM9 *size* or the layout shifts these header bytes and silently invalidates the signature; a
matching decomp (same sizes) is what keeps it valid. No HMAC field is unreproducible — all six are
recomputed from the in-ROM key; only this RSA signature is.

Batch28 current native coverage: ARM7i27 functions/1,008B against300,816B
(0.3351%), ARM9i12 functions/640B against18,324B (3.4927%). Full function
inventories remain unknown. All serialized bytes and descriptors remain exact.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds and all nine ARM7/ARM7i/ARM9i native images. All 2,509 final tracked files agree; computational inputs and existing claim fields stay preserved during testing. All 27 isolated ARM9/data links pass. Data219/219 and native/source/data regressions pass; full semantic completion remains false. See[batch28](SEMANTIC_CONVERSION_BATCH28.md).
