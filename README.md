# Four Swords Anniversary Edition

A matching decompilation of **The Legend of Zelda: Four Swords Anniversary Edition** for Nintendo DSiWare. The goal is readable C and C++ that the original compiler turns back into the same ARM instructions, across the European, North American and Japanese releases.

**Bring your own game.** No ROM, BIOS or proprietary compiler is supplied. This is an independent research project, not a PC port or a playable download.

[Build guide](docs/BUILDING.md) · [Architecture](docs/ARCHITECTURE.md) · [Contributing](CONTRIBUTING.md) · [Toolchain](docs/TOOLCHAIN.md)

## Progress

**5,125 ARM9 entries per release are attributed to C or C++.** This includes 63 inferred from their containing source unit in Europe and 77 in North America and Japan. The table measures source coverage, not byte-identical matches. Assembly, generated fallbacks and unknown entries receive no C/C++ credit.

| Release | Functions in C/C++ | Function coverage | Byte coverage |
| --- | ---: | ---: | ---: |
| Europe (PAL) | 5,125 / 5,393 | 95.03% | 93.46% |
| North America (USA) | 5,125 / 5,386 | 95.15% | 93.64% |
| Japan (JPN) | 5,125 / 5,387 | 95.14% | 93.61% |

The mixed-source ARM9 build differs from retail by **176 bytes across 8 functions** in each region. All 584 layout checks pass per region. The ARM7, ARM7i and ARM9i images match retail in all three regions, but still include assembly and generated data.

An earlier **23-unit source swap** reproduced all three ARM9 images byte-for-byte. Separate checks verified six functions already written in C++ (3,952 linked bytes per release), including the 2,628-byte `Actor_Sweep`. The full source build still has mismatches.

Run `python3 tools/audit_public.py --summary-only` after `make assets` to reproduce the inventory. Byte coverage includes literal pools. See [status and measurement notes](docs/STATUS.md) for the other processors, what was tested and what remains.

## Getting started

Install Git, GNU Make, Python 3.10+, Rust/Cargo and an ARM-capable `objcopy`. The [build guide](docs/BUILDING.md) covers supported hosts and dependencies.

```sh
git clone https://github.com/999sian/four-swords-anniversary-decomp.git
cd four-swords-anniversary-decomp
make setup
```

Place your licensed `mwccarm.exe`, `mwasmarm.exe` and `mwldarm.exe` under `tools/bin/mwccarm/dsi/1.2p1/`. Set the paths to your own game dumps and DS ARM7 BIOS, then prepare the regional models:

```sh
export ROM_PAL='/path/to/PAL.nds'
export ROM_USA='/path/to/USA.nds'
export ROM_JPN='/path/to/JPN.nds'
export ARM7_BIOS='/path/to/ARM7 BIOS.bin'
make doctor
make assets
```

## Verify a change

```sh
make verify REGION=pal
make proof SWAP=src/libc/b_printf.c
```

`make verify` relinks objects extracted from the game to check the regional layout. `make proof` compiles the requested source and any other units needed for shared sections, checks their placement, then compares each ARM9 image to the corresponding original. The build can use original objects elsewhere, so the result proves the selected change, not the entire decompilation.

For a full source-link comparison, use `make link-src REGION=pal` (or `usa` / `jpn`). To check individual recorded matches, use `make claims REGION=pal`.

## Finding your way around

- [`src/`](src/) — game logic, rendering, runtime code and data definitions.
- [`dsd/`](dsd/) — symbols, relocations and translation-unit boundaries. PAL is the reference model.
- [`tools/`](tools/) — extraction, build, comparison and source-audit tools.
- [`docs/`](docs/) — [workflow](docs/WORKFLOW.md), [code generation](docs/CODegen.md) and regional research.

Contributions should explain the evidence for a change and include regional verification. Keep ROMs, extracted data, toolchains, generated images and local research caches out of commits. See [CONTRIBUTING.md](CONTRIBUTING.md).

## Attribution and licensing

The project's original contributions are available under [0BSD](LICENSE). The game, trademarks, SDKs and third-party material are not covered by that grant. The source includes assembly transcriptions and reconstructed data structures. Read [NOTICE](NOTICE) for third-party terms and provenance before reusing material.

This project is not affiliated with or endorsed by Nintendo.
