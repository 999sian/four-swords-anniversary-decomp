# Architecture

This is a multi-region decompilation of *The Legend of Zelda: Four Swords Anniversary Edition*. The PAL ARM9 DSD model is the reference; USA and JPN models keep their own addresses and section layouts.

## Repository map

| Path | Role |
|---|---|
| `src/carve/` | Carved ARM9 code units, primarily C/C++; includes a few `.s` transcriptions. |
| `src/regions/` | C/C++ game-code units grouped by the existing region/range naming. |
| `src/state/` | Game state and mode implementations. |
| `src/mm5/` | Six modeled C/C++ units for main-mode-5 behavior. |
| `src/data/` | C/C++ data owners and generated BSS arrays. |
| `src/carve_data/` | Generated ADS assembly owners for ARM9 `.data` ranges. |
| `src/m2d/` | C++ M2D UI/middleware implementations and headers. |
| `src/libc/` | C runtime/library implementations. |
| `src/asm/` | ARM/Thumb ADS assembly units; `tools/generated_units.txt` separates generated `g_*.s` from maintained `Asm*.s` transcriptions. |
| `src/main.cpp` | ARM9 top-level `NitroMain` entry-point implementation. |
| `src/trivial/` | No current tracked or modeled translation units; the old generated `src/trivial/gen/` files were removed. |
| `src/arm7/`, `src/arm7i/`, `src/arm9i/`, `src/blob/` | Separate ARM7/TWL/secure-area image sources. These are built outside the ARM9 DSD translation-unit link. |
| `dsd/arm9/` | PAL ARM9 configuration, translation-unit section ranges, symbols, relocations, and linker aliases. |
| `dsd/arm9_usa/`, `dsd/arm9_jpn/` | Regional ARM9 models generated from PAL by `tools/region_port.py`; edit the PAL model and regenerate rather than hand-editing these outputs. |
| `docs/decomp/*.tsv` | Function-level recompilation claim ledgers. |
| `tools/` | Build, extraction, regional-port, generation, verification, and reporting scripts. |

## Regions

`src/region.h` defines `REGW(pal, usa, jpn)`: the build's `REGION_PAL`, `REGION_USA`, or `REGION_JPN` compiler define selects the corresponding value. Use it for regional addresses or words in C/C++; do not bake a PAL address into source when the regional model differs. The ADS data generators emit matching `REGW`/`REGWB` selection for regional words and unaligned bytes.

`tools/region_port.py` derives `dsd/arm9_usa/` and `dsd/arm9_jpn/` from the PAL model and the local regional ROM extracts. It maps translation-unit extents, symbols, and relocation sites to each region; it does not mean the USA/JPN models can be edited independently of PAL.

## ARM9 model, symbols, and claims

Each non-indented unit heading in `dsd/arm9/delinks.txt` names the source path and the following `.text`, `.data`, and/or `.bss` ranges it owns. `dsd/arm9/symbols.txt` gives function/data/label names and boundaries; `relocs.txt` records references used by the linker and verifiers. Generated names such as `func_XXXXXXXX` and `data_XXXXXXXX` are address placeholders. `lcf_aliases.txt` adds absolute names to the generated linker command file when a source needs an address the compiler cannot name directly. Keep aliases in linker syntax (`name = 0x...;`), not C/ADS local-label syntax.

A TSV under `docs/decomp/` records a function claim: address, name, size, ARM/Thumb mode, status (`MATCH` or `NEAR`), source path, and notes as tab-separated fields. `MATCH` is a byte-level claim, not an assertion that names or pseudocode look plausible. `python3 tools/verify_matches.py --region pal|usa|jpn` recompiles the source and checks the claimed function against that region's ROM using the verifier's relocation/pool masking. Keep rows tab-separated and avoid duplicate address claims.

## Build and proof layers

- `make verify REGION=...` delinks and relinks the model's existing DSD objects and checks the ARM9 image against the local ROM. It proves the model/link layout, not that C or assembly sources match.
- `make link-src REGION=... SWAP=src/path/unit.cpp` replaces that unit's delinked object with the compiled/assembled source object and compares the relinked image. This is the source-ownership proof for that unit. Without `SWAP`, the target uses the source units selected by the Makefile.
- `make claims REGION=...` runs `tools/verify_matches.py` for the function ledgers.
- `python3 tools/coverage_report.py` lists every region's source kind and modeled `.text`/`.data` extent; `--check-links` runs an isolated `make link-src SWAP=...` per source unit. BSS-only swaps have no file bytes and are reported separately.
- `make rom-rebuild REGION=...` assembles the local ROM from the ARM9 link, source-built ARM7/TWL/secure-area components, and local regional assets. `ROM_ORIG` defaults to a nonempty regional filename, so comparison is on by default; for custom ROM inputs pass the matching path, or set `ROM_ORIG=` explicitly to skip comparison.
- `make assets` extracts local ROM inputs and regenerates ignored regional data and generated source files. It is not a download target and does not put ROMs or extracted assets in Git.

## Data and BSS generation

`tools/gen_data_unit.py` emits ADS `DCD`/`DCB` data owners for `.data` ranges using the regional models and relocation/symbol information. `tools/gen_bss_unit.py` emits one C byte-array translation unit per generated BSS symbol plus the leading-pad ADS unit; separate C globals are intentional because MWCC can reorder globals within a translation unit. Mixed C/C++ units can own native BSS alongside text/data. Generated arrays stop at those exact boundaries, and the generator never rewrites the native source. `tools/region_port.py` preserves proven regional native spans while validating a complete BSS partition; `tools/test_mixed_bss.py` checks ownership, clipping and rejection cases. `tools/gen_ads_unit.py` regenerates the code ADS files listed as `ads` in `tools/generated_units.txt`. Other `make assets` generators create the ARM7/TWL/secure-area and generated data sources from local ROMs.

`src/data/fx_sincos.c` owns a typed Q12 sine/cosine table. Its ignored initializer
is generated mathematically by `tools/gen_fx_sincos.py`, which reads no ROM.
This understood data receives semantic credit after exact regional byte proof;
ROM-generated ADS and generated instruction fallbacks do not.

A source-owned unit can be either compiled C/C++ or assembled ADS. The latter may be a lossless instruction transcription, literal-word image, or generated raw data; it is source-controlled and reproducible, but it is not equivalent to decompiling the game's behavior into C/C++.
`BSS ONLY` means the link completed for a BSS-only unit; its zero `.text`/`.data` extent cannot be byte-compared in the ROM image.

`tools/audit_public.py` separately measures tracked instruction bodies and
semantic function/byte coverage. `tools/gen_romasm.py` generates regional
fallback instruction includes from metadata-only recipes after documented C
matching attempts. These ignored includes retain exact layout, but do not
increase semantic coverage. `docs/ROMASM_BACKLOG.md` lists their remaining C work.
