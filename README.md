# Four Swords Anniversary Edition decompilation

This repository reconstructs the regional ARM9 and DSiWare images for *The Legend of Zelda: Four Swords Anniversary Edition*. The PAL DSD model is the reference; USA and JPN models keep their own layout and addresses.

## Status

Source-built images are byte-identical to the ROM in all three regions (PAL, USA, JPN). The semantic audit currently counts 1,135 of 5,393 modeled PAL functions as C/C++ (21.05%). Full tables, the audit baseline and the conversion batch ledgers are in [docs/STATUS.md](docs/STATUS.md).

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

## Legal and distribution boundary

Bring your own ROMs. This repository does not distribute game ROMs or asset payloads; `make assets` reads local ROMs and generates ignored local data. Do not commit or redistribute ROM files, extracted images, `rom_assets/`, generated game-data payloads, build outputs, or proprietary CodeWarrior binaries.

Before public release, obtain legal review and publish reviewed files from a fresh
single-commit orphan history: the private history still contains old transcriptions.

## Project documentation

- [Status and audit](docs/STATUS.md)
- [Building](docs/BUILDING.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Contributing](docs/CONTRIBUTING.md)
- [Workflow](docs/WORKFLOW.md)
- [Progress](docs/PROGRESS.md)
- [Remaining work](docs/REMAINING.md)
- [Toolchain and code generation](docs/TOOLCHAIN.md)
- [Archived session notes](docs/archive/)


## Source conventions for matched units

Matched C/C++ units use explicit structs instead of raw offsets. A field is declared once with its exact width, signedness and offset (`this_->pixelX` for `*(s16*)(e + 0x32)`), bitfields keep their container width, and each `func_02XXXXXX` symbol keeps its ROM name through a `#define` alias or `// rom:` comment. The generated code is unchanged: each unit must still produce 100.0% objdiff match in PAL, USA and JPN before it is committed.

Verify a unit against all three regions with `make link-src SWAP=<src/path/unit> REGION=pal|usa|jpn`, then compare the per-function scores with objdiff.
