# Four Swords Anniversary Edition decompilation

A work-in-progress **matching decompilation** of *The Legend of Zelda: Four Swords Anniversary Edition* (Nintendo DSiWare, ARM9). The goal is C source that recompiles to a binary **byte-for-byte identical** to the original game code, for the PAL, USA and JPN releases.

> ### Disclaimer
> This repository does **NOT** contain the game ROM, any game assets, or any of the original binary/assembly. **An existing, legally-obtained copy of the game is required** to extract and build it.
>
> This repository is a **matching decompilation only**. It does not contain or produce a playable build or any redistributable game binary. All trademarks and the original game are property of their respective owners.

## Status

| Region | Supported | C/C++ functions (PAL, current audit) | Source-built image |
|---|---|---:|---|
| PAL | yes | 4,994 / 5,392 (92.62%) | in progress (49/5546 mismatches as of 2026-10-27) |
| USA | yes | 4,994 / 5,385 (92.74%) | in progress (49/5546 mismatches as of 2026-10-27) |
| JPN | yes | 4,994 / 5,386 (92.72%) | in progress (49/5546 mismatches as of 2026-10-27) |

C/C++ counts come from `python3 tools/audit_public.py` and measure how much of the code is written as C/C++ rather than assembly. They are not match percentages. Per-function byte matching is checked with objdiff (see *Building / verifying*). Detailed audit tables and batch ledgers are in [docs/STATUS.md](docs/STATUS.md).

## Tooling

Decompiled with **decompdecomp 1.0.7-alpha.1** (AI-assisted matching decompilation).

## Repository layout

```text
src/        game source: one directory per area (carve/, regions/, state/, mm5/, m2d/, data/)
            and one .cpp/.c per translation unit, matching the delinked ROM layout
dsd/        ds-decomp models for each region (arm9, arm9_usa, arm9_jpn)
tools/      build, verification and audit tooling
docs/       building, workflow, codegen notes, audit baseline, batch ledgers
build/      generated objects and reports (git-ignored output)
```

Local-only links to ROM-derived data (`extract*`, `rom_assets`) are created by `make assets` and are git-ignored.

## Quick start

Install host prerequisites and build the local tools, then supply the proprietary CodeWarrior executables:

```sh
make setup
# Place mwccarm.exe, mwasmarm.exe, and mwldarm.exe under:
# tools/bin/mwccarm/dsi/1.2p1/
make doctor
```

Bring three legally obtained ROMs and point the asset generator at them:

```sh
export ROM_PAL='/path/to/PAL.nds'
export ROM_USA='/path/to/USA.nds'
export ROM_JPN='/path/to/JPN.nds'
make assets
```

Build and check each regional image:

```sh
make verify REGION=pal
make link-src REGION=pal
python3 tools/verify_matches.py --region pal
```

Repeat with `REGION=usa` and `REGION=jpn`. For prerequisites, ROM path overrides, complete rebuilds, and local output locations, see [docs/BUILDING.md](docs/BUILDING.md).

## Toolchain

- [`ds-decomp` (`dsd`)](https://github.com/AetiasHax/ds-decomp): ROM extraction and delinking
- `mwccarm` `dsi/1.2p1` (CodeWarrior for Nintendo DS): the matching compiler; supply your own copy
- `mwasmarm` / `mwldarm`: assembler and linker, supplied alongside `mwccarm`
- `objdiff`: per-function byte comparison
- Python 3

See [docs/TOOLCHAIN.md](docs/TOOLCHAIN.md) for versions and code generation notes.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). Every matching function must pass byte-exact verification in all three regions.

## Legal and distribution boundary

Bring your own ROMs. This repository does not distribute game ROMs or asset payloads. `make assets` reads local ROMs and generates ignored local data. Do not commit or redistribute ROM files, extracted images, `rom_assets/`, generated game-data payloads, build outputs, or proprietary CodeWarrior binaries.

## Project documentation

- [Building](docs/BUILDING.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Contributing](CONTRIBUTING.md)
- [Workflow](docs/WORKFLOW.md)
- [Progress](docs/PROGRESS.md)

## Source conventions for matched units

Matched C/C++ units use explicit structs instead of raw offsets. A field is declared once with its exact width, signedness and offset (`this_->pixelX` for `*(s16*)(e + 0x32)`), bitfields keep their container width, and each `func_02XXXXXX` symbol keeps its ROM name through a `#define` alias or `// rom:` comment. The generated code is unchanged: each unit must still produce 100.0% objdiff match in PAL, USA and JPN before it is committed.

Verify a unit against all three regions with `make link-src SWAP=<src/path/unit> REGION=pal|usa|jpn`, then compare the per-function scores with objdiff.

## License

The decompilation and tooling in this repository are released under the [Zero-Clause BSD license](LICENSE) (0BSD), an OSI-approved open source license that requires no attribution. It applies only to the contributors' own work. The original game, its assets and the proprietary CodeWarrior toolchain remain the property of their owners and are not covered by this license.
