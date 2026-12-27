# Building with your own ROMs

This repository does not provide game ROMs or asset payloads. Bring your own legally obtained PAL, USA, and JPN ROMs; `make assets` extracts the local inputs into ignored working directories.

## Prerequisites and setup

Install GNU Make, Python 3.10+, Git, Rust/Cargo, and an ARM-capable `objcopy` (`arm-none-eabi-objcopy`, `arm-linux-gnueabi-objcopy`, or `llvm-objcopy` is required for full-image rebuilds).

```sh
make setup
```

`make setup` fetches the pinned DSD source into ignored `build/tools/ds-decomp-src/` and its pinned `ds-rom` dependency into `build/tools/ds-rom/`, applies `tools/patches/ds-rom-local.patch` and `tools/patches/dsd-local.patch`, builds DSD with the `release-fast` profile, and links the executable at `build/tools/ds-decomp/target/release-fast/dsd`. It downloads the pinned Wibo 1.2.0 release asset, verifies its SHA-256, and installs it at `tools/bin/wibo`.
Linux x86-64/WSL uses `wibo-i686` (SHA-256 `2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304`); macOS uses `wibo-macos` (SHA-256 `2b3000ef6a7a490c24ccd71967735ae0005e218922e51806cca1b8d77fd3cf7c`).
The Linux `wibo-i686` asset is statically linked, so no `-m32` compiler or 32-bit userspace libraries are needed; the host kernel must support IA-32 execution.
The DSD base commit is recorded in `tools/patches/dsd-base-commit.txt`; the `ds-rom` commit is recorded in `tools/patches/ds-rom-base-commit.txt`. Setup creates `build/venv/` and installs `requirements.txt`: Capstone 5.0.7, cryptography 50.0.2, and pyelftools 0.33. First-time setup needs network access for pinned GitHub sources/releases and Python packages.

The CodeWarrior tools are proprietary and are not installed or distributed by setup. Supply the licensed `dsi/1.2p1` toolchain and additional compilers used by native processor builds locally:

```text
tools/bin/mwccarm/dsi/1.2p1/mwccarm.exe
tools/bin/mwccarm/dsi/1.2p1/mwasmarm.exe
tools/bin/mwccarm/dsi/1.2p1/mwldarm.exe
tools/bin/mwccarm/1.2/sp4/mwccarm.exe
tools/bin/mwccarm/2.0/sp2/mwccarm.exe
```

Rebuilding secure-area instructions also requires your own Nintendo DS ARM7 BIOS,
selected with `ARM7_BIOS`. Known dump identities are checked by
`tools/decrypt_secure.py`; the BIOS is private and is not supplied by setup.
The build assembles the maintained SVC stubs and KEY1-encrypts them together with
inventoried non-executable data, rather than copying executable bytes from a ROM.
The BIOS is checked when this source is regenerated, not by `make doctor`.

The build selects `arm-none-eabi-objcopy`, `arm-linux-gnueabi-objcopy`, or `llvm-objcopy` in that order; set `OBJCOPY` to override. `arm-none-eabi-objdump` or `arm-linux-gnueabi-objdump` is optional (override with `ARM_OBJDUMP`); `tools/bin/objdiff` is optional and only needed for `make report`. `make doctor` checks required prerequisites and reports optional tools and ROMs without modifying the checkout:

```sh
make doctor
```

## Supply local ROMs

By default the Makefile looks for these files in the checkout root:

| Region | Default ROM |
|---|---|
| PAL | `Zelda-_Four_Swords-Anniversary_Edition-Nintendo (EUR).nds` |
| USA | `Legend of Zelda, The - Four Swords Anniversary Edition (USA) (En,Fr,Es).nds` |
| JPN | `00000001.nds` (`KQ9J01`) |

Override the paths with environment variables or Make assignments. Quote paths that contain spaces:

```sh
export ROM_PAL='/path/to/PAL.nds'
export ROM_USA='/path/to/USA.nds'
export ROM_JPN='/path/to/JPN.nds'
export ARM7_BIOS='/path/to/private/ARM7 BIOS.bin'
make assets
```

Equivalent command-line overrides are `make assets ROM_PAL='/path/to/PAL.nds' ROM_USA='/path/to/USA.nds' ROM_JPN='/path/to/JPN.nds'`.

`make assets` extracts regional inputs, generates local ROM-derived data sources, and refreshes the USA/JPN DSD models. It never downloads a game image. Generated assets, extraction trees, and generated source files stay ignored by Git.

`tools/gen_sound_channel_amplitudes.py` computes the sound channel volume table
described in [the data notes](SEMANTIC_DATA_BATCH3.md) and checks its digest
before writing an ignored local include file.

It also runs `tools/gen_fx_sincos.py` to reproduce the signed Q12 sine/cosine
initializer from its mathematical formula, without ROM input. The ignored
`src/data/generated/fx_sincos.inc` is a dependency of the typed C data owner;
`python3 tools/gen_fx_sincos.py --check` verifies its mathematical invariants,
payload digest and current contents.

`make assets` generates five local `src/asm/g_*.s` files and regional `Asm2`
includes from your own ARM9 images. These are not counted as C/C++.
It also extracts the non-code Screen10 tail into `build/private/<region>/`
and checks the digest before writing. The ARM7, ARM7i and ARM9i wrappers
combine maintained instructions with local data and reject uncovered bytes.

## Build and verify

These commands work for each value `pal`, `usa`, and `jpn`:

```sh
make verify REGION=pal
make link-src REGION=pal
make claims REGION=pal
```

Repeat them with `REGION=usa` and `REGION=jpn`. `verify` checks the DSD model's delinked-object baseline; `link-src` substitutes available source providers (use `SWAP=src/path/unit.cpp` to isolate one source, or quote a space-separated list); `claims` recompiles the function claims in `docs/decomp/*.tsv`. For native constructors and metadata, the optional PAL `dsd/arm9/source_layout.json` maps whole compiler sections to their original spans. Source swaps print their expanded compiled/physical scope and verify complete allocation coverage and linked placement before the full-image comparison. See [WORKFLOW.md](WORKFLOW.md#native-constructor-and-metadata-placement).

`ROM_ORIG` defaults to a nonempty original-ROM filename for the selected region, so `make rom-rebuild` compares against that path. If you supplied custom ROM paths above, pass the matching path as `ROM_ORIG`; set `ROM_ORIG=` explicitly only when you want to skip the full-ROM comparison. For example:

```sh
make rom-rebuild REGION=pal ROM_ORIG="$ROM_PAL"
```

The output is written below ignored `build/`. The static source/extent report is:

```sh
python3 tools/coverage_report.py
```

To run source-swap links for every modeled unit in all three regions, use `python3 tools/coverage_report.py --check-links --summary-only`. This is a longer measurement sweep; BSS-only units are reported separately because they have no file bytes to compare.

Use `python3 tools/audit_public.py --summary-only` for C/C++ coverage. Add `--linked`
to compare existing PAL, USA and Japan ARM9, ARM7, ARM9i and ARM7i images against
the extracted originals. Build the complete images first: this command does not
rebuild them or detect stale outputs. It rejects scoped ARM9 swaps. `--linked --json`
includes the differing ARM9 function extents, bytes outside those extents and
original objects still linked. A byte-identical image can include generated
instructions and assembly; it does not establish full C/C++ recovery.

`tools/ci_check.sh` runs `make doctor`, conditionally regenerates assets when all three ROMs exist, then runs `verify`, `link-src`, and `claims` for all regions. It also runs all three full ROM rebuild comparisons when all ROMs are present:

```sh
tools/ci_check.sh
```

## Native compilation contexts

`dsd/<module>/native_profiles.tsv` optionally selects a pinned compilation
context by source file. Without a row, the module's existing compiler flags
remain unchanged. The ARM7 heap-sort source uses `dsi12-armv5-performance`
because that context reproduces its original 312 bytes, including callback
instructions; this is byte-compatibility evidence, not a hardware-performance
or historical compiler-provenance claim.

The isolated tile source `src/carve/g_02020fbc_tile.cpp` uses `2.0/base` with the standard ARM9 flags; the rest of the ARM9 source tree remains on `dsi/1.2p1`. The ARM7 port transfers use `arm7-12-sp4` with the standard ARM7 flags. This
reproduces the five routines' load/store order without changing the compiler
for other ARM7 sources. ARM7 startup helpers can occupy their original addresses
in the header segment. The `arm7_image` entry point remains in startup assembly.

Profile rows use `source` and `profile` columns. Unknown contexts, duplicate
source rows, sources outside their module, and escaping symlinks are rejected.
The profile metadata and selected compiler binaries are included in image
freshness receipts.

Keep native interface headers under `src/<module>/`, where both the native
compiler's include path and dependency collection cover them. Moving a shared
header outside that directory requires updating both mechanisms. The
ARM9/ARM9i runtime contract is `src/arm9i/arm9_runtime_abi.h`.

Byte-identical output is not itself C/C++ completion: the source-language
acceptance criteria are in [WORKFLOW.md](WORKFLOW.md).

## Checkout-specific paths and locking

The Makefile creates space-free compiler aliases under `${TMPDIR:-the system temporary directory}/four-swords-<checkout-hash>/`; the hash distinguishes checkouts. Set `TMPDIR` to a path without whitespace if the system temporary directory contains spaces. All Make recipes are serialized automatically by the process-bound lock at `build/.make.lock`; do not wrap Make commands in a separate `flock`.

## Distribution boundary

Bring your own legally obtained ROMs and BIOS. This project does not distribute ROMs or game asset payloads. Do not commit or redistribute ROM files, BIOS dumps, `rom_assets/`, extracted images, generated ROM-word assets, build outputs, or proprietary CodeWarrior binaries. Keep the local inputs and generated files in their ignored paths.
