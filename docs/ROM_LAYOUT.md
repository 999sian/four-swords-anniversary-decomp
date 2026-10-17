# Four Swords Anniversary Edition — ROM analysis

Baseline: the original EUR `KQ9V` image, **untrimmed** (`0xE29000` bytes).

```
md5     017874c19380006fc5e540588f2c8c5d
sha256  3a880dce73ace38f923eb2c3f3e497ca00749c7349ab14c99ad88710c45a8be8
title   ZELDA 4SWORD   maker 01   unitcode 3 (NDS + DSi enhanced)
```

`dsd rom extract --rom <rom>.nds --output-path extract` works directly on this file (with the
local patches in `TOOLCHAIN.md`).

## Layout

| region | offset | size | notes |
| --- | --- | --- | --- |
| header | `0x0` | `0x4000` | |
| ARM9 | `0x4000` | `0x123600` | base/entry `0x02004000` / `0x02004800` |
| ARM7 | `0x127600` | `0x25860` | base/entry `0x02380000` |
| FNT / FAT | `0x14D000` / `0x14D200` | `0x1B5` / `0xE8` | ordinary NitroFS, 29 files |
| files | `0x14F800` | up to `0xDDAE00` | see `DATA_FORMATS.md` |
| **ARM9i** | `0xDDB000` | `0x4794` | DSi ARM9 extension, load `0x02400000`, ~7.99 bits/byte (modcrypt) |
| **ARM7i** | `0xDDF800` | `0x49710` | DSi ARM7 extension, load `0x02E80000`, ~8.00 bits/byte (modcrypt) |

## Source-owned ROM rebuild inputs

`python3 tools/rom_rebuild.py capture <original.nds> --region pal|usa|jpn`
writes local-only `rom_assets/<region>/` and `extract_raw/` outputs: the
0x1000-byte NDS/TWL header (including its RSA signature), banner, pre-ARM9
bytes, and NitroFS payloads. These ROM-derived files are ignored by Git and
must be regenerated from ROMs supplied by the user. The TSV manifest records
static-block hashes, FNT/FAT offsets and sizes, payload name/range/size/SHA-256,
and the expected ARM9 `.blob` hash. KMSG and `pat.bin` use structured JSON
sources locally; the remaining payload files are exact local binary assets.
FNT/FAT file rows are regenerated; `--orig` is only an optional comparison
oracle.

`tools/gen_blob_unit.py` generates the ignored `src/blob/secure_area.s` from
the three regional ARM9 prefixes as 512 `REGW` words. The assembler builds its
`.blob` section separately; `rom_rebuild.py` splices the exact,
manifest-checked 0x800-byte image into ARM9 before recomputing CRCs and HMACs.
The original RSA signature is carried from the local header template; the
Nintendo private signing key is unavailable, and that template is not checked
in.


The NTR rom size in the header is `0xDDAE00`; everything after it is the TWL (DSi) region. It is
**not** padding — 317,912 of the last 320,000 bytes are non-`0xFF` — so never trim it.
`ds-rom` lacks DSi support, so `tools/rom_rebuild.py` consumes source-linked
ARM9i/ARM7i images, rebuilds their modcrypt areas, and updates TWL header/digest fields.

No overlays, no autoloads.

## What is unusual about it

1. **No Nitro build-info trailer.** `ds-rom`/`dsd` expect a 12-byte
   `{0xDEC00621, build_info_offset, overlay_signatures_offset}` block right after the ARM9. The
   12 bytes at `0x127600` are the ARM7's first instructions, so it is absent. Without it the
   upstream tools cannot find the autoload table, BSS range or SDK version, and they panic.
   See `TOOLCHAIN.md` for the patches that make them cope.
2. **The first `0x800` bytes of the ARM9 are opaque, with a spoofed KEY1 marker.** They are
   indistinguishable from random (≈7.9 bits/byte, 4 zero bytes). We obtained an ARM7 BIOS dump
   (sha1 `24f67bdea115a2c847c8813a262502ee1607b7df`, matching zeldaret/ph's verified list; the
   file is kept outside the repo, see `.gitignore`) and implemented KEY1 Blowfish exactly as
   `ds-rom` does (`tools/decrypt_secure.py`). Findings, all verified:
   - KEY1 decryption **works**: with each region's own game code, the first 8 bytes decrypt to
     the literal `encryObj` for EUR (`KQ9V`) and USA (`KQ9E`).
   - But the remaining `0x7F8` bytes are **not** KEY1 plaintext: no combination of key levels,
     applied to either span, produces plausible ARM code (entropy stays 7.9, zero `bx lr`).
     Decrypted EUR vs USA match only 28/2048 bytes, while the genuinely plaintext region right
     after (`0x800`–`0x1000`) matches 2042/2048 — so this is not a standard encrypted secure
     area that merely needs the right key.
   - The TWL modcrypt areas (AES-CTR, which *did* decrypt ARM9i/ARM7i — see `TWL.md`) cover only
     `0xDDB000+0x47A0` and `0xDDF800+0x49710`, not the ARM9 secure area.
   Conclusion: the block is opaque data carrying an `encryObj` marker so that standard tools
   report a successful decrypt. Nothing is gained by decrypting it; carrying it verbatim is
   correct for byte-matching, and the BIOS buys us nothing further for this title.
   (The DSi binaries needed no BIOS at all: their keys come from material inside the ROM.)

## Code layout

Confirmed by `dsd init` (5392 functions, 99.5 % of the code region):

- `0x02004800`–`0x020C8DE0` code, `0x020C8DE0`–`0x021275FF` data (a few code islands inside the
  data half were misclassified by dsd; see the relink notes in `TOOLCHAIN.md`).
- **ARM and Thumb are interleaved**, ARM dominant: 5214 ARM functions, 178 Thumb.
  Function modes come from `dsd/arm9/symbols.txt` (`kind:function(arm|thumb,size=…)`).
- ARM init code (Nitro-style) at the entry, `0x02004800`; the first Thumb function is
  `0x02005470`.

## Open question: code called at `0x02187000`–`0x0218B768`

The ARM9 image ends at `0x02127600`, yet 77 relocations (found via `dsd delink` warnings) target
35 distinct addresses in `0x02187000`–`0x0218B768`, e.g. `0x02187338` (called by
`FUN_02005470`) and `0x0218A7B8` (called from `main` when `_DAT_02171E24 == 4`). That block is
about `0x4768` bytes, close to the ARM9i size (`0x4794`). **Hypothesis, unverified:** these are
entry points into runtime-loaded DSi-mode code (or the ARM9i image mapped there). The ARM9i in
the ROM header loads at `0x02400000` and is modcrypt-encrypted, so it cannot be read without
DSi keys. Until resolved, dsd cannot resolve those calls and leaves them as unresolved
relocations; the `.bss` starting at `0x02127600` also has its size unknown for the same reason.

## Data files

`extract/files/` is the PAL extraction view. Rebuild inputs live in
`rom_assets/<region>/`; `DATA_FORMATS.md` documents their parsers and the TSV
manifests provide the complete per-region file, size, offset, and hash lists.

The ARM7 is byte-identical between EUR and USA. The ARM9 code is identical between them up to
about `0xBF000`; everything after that differs (region-specific data). One decomp covers both.

## Next steps

1. Byte-exact relink of the ARM9 from dsd's delinked object (currently 0.19 % off).
2. Pin the CodeWarrior version and flags (in progress; Thumb settings are established).
3. Split the ARM9 into per-translation-unit objects, build them, compare with `objdiff`.
4. Name and recompile functions, starting with the smallest, using the assert strings, RTTI
   names and SDK signatures as anchors.
5. Rebuild the ROM from linked ARM9/ARM7/ARM9i/ARM7i, the generated `.blob`,
   and `rom_assets/`; `ROM_ORIG` is an optional comparison oracle.
6. decomp.me is unreachable from this machine (Cloudflare); use the local `objdiff` CLI for
   progress tracking, or drive decomp.me from a browser session.
