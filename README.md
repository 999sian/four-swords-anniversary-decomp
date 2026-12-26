# Four Swords Anniversary Edition decompilation

A work-in-progress **matching decompilation** of *The Legend of Zelda: Four Swords Anniversary Edition* (Nintendo DSiWare, ARM9). The goal is C source that recompiles to a binary **byte-for-byte identical** to the original game code, for the PAL, USA and JPN releases.

> **Private research — release review pending.** Supply your own legally obtained ROMs, ARM7 BIOS and licensed CodeWarrior tools. The source includes ROM instruction transcriptions and data tables. Local builds can reconstruct a complete game image from your inputs; keep it private.
>
> See [NOTICE](NOTICE) before sharing source, patches, archives or history, or reusing code in another project. A byte match does not establish authorship or redistribution rights.

## Status

| Region | Supported | Functions in C/C++ units (snapshot) | Source-built image |
|---|---|---:|---|
| PAL | yes | 4,994 / 5,392 (92.62%) | in progress (49/5546 mismatches as of 2026-10-27) |
| USA | yes | 4,994 / 5,385 (92.74%) | in progress (49/5546 mismatches as of 2026-10-27) |
| JPN | yes | 4,994 / 5,386 (92.72%) | in progress (49/5546 mismatches as of 2026-10-27) |

The historical C/C++ counts classify source units, which can contain assembly. They are not percentages of semantic C/C++ or byte matches. See [CONTRIBUTING.md](CONTRIBUTING.md) for the distinction and [docs/STATUS.md](docs/STATUS.md) for audit details.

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

Point the build at your own ROMs and ARM7 BIOS. The BIOS is needed when regenerating the secure area; `make doctor` does not check it.

```sh
export ROM_PAL='/path/to/PAL.nds'
export ROM_USA='/path/to/USA.nds'
export ROM_JPN='/path/to/JPN.nds'
export ARM7_BIOS='/path/to/private/ARM7 BIOS.bin'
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

`make assets` processes local ROMs; `make rom-rebuild` can write a full image under `build/`. Keep ROMs, BIOS, keys, extracts, `rom_assets/`, generated payloads, build outputs, tool caches, SDK references and proprietary tools out of commits and exports. Ignore rules do not remove tracked material or protect older revisions.

Keep ROM-derived signature YAMLs private. They are not required for normal builds or match claims. For the optional SDK naming audit, see [NOTICE](NOTICE) before running the commands in [docs/SDK_FUNCTIONS.md](docs/SDK_FUNCTIONS.md).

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

[Zero-Clause BSD](LICENSE) (0BSD) applies only to original work contributors have the right to license under it. It does not grant rights to the game, ROM-derived material, assets, BIOS, SDKs, proprietary tools or other third-party work. Retain applicable notices, including the MIT notice for upstream material in the build patches. See [NOTICE](NOTICE) for scope and unresolved provenance.
