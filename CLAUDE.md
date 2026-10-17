# CLAUDE.md - Nintendo DSi (TWL) Project Rules

## Project Definition
Decompilation targeting the Nintendo DSi ARM946E-S (133 MHz clock configuration) and ARM7TDMI. The binary utilizes TWL-extended memory regions (16MB Main RAM base mapping). Default `REGION=pal`; `usa` and `jpn` are also built. See `docs/BUILDING.md`, `docs/CONTRIBUTING.md`, `docs/TWL.md`.

## Tooling Commands
- Clean and build/verify: `make clean && make` (`make` = `verify objs`: DSD relink check plus source objects; it does not emit a ROM).
- Verify compiled sources against the ROM: `make link-src REGION=pal` (one unit: `SWAP=src/path/unit.cpp`).
- Rebuild the full ROM and compare: `make rom-rebuild REGION=pal`.
- Disassemble Target Function: `python3 tools/r2/romdis.py <address> [size]`
- Match Compare Check: `python3 tools/r2/diff.py <src file> <address> --name <function_name>` (`--full` for word-by-word output).
- Validate TSV match claims: `python3 tools/verify_matches.py --region pal`

## Register & Compiler Guidelines
1. **Memory Map Awareness:** DSi main RAM extends up to `0x02FFFFFF` (16MB). Do not hardcode bounds matching the legacy 4MB NTR limit (`0x023FFFFF`); TWL code and data live above it (e.g. ARM7i `0x02F88000`, header copy `0x02FFE000`).
2. **IO Verification:** When analyzing hardware loops, strictly check against the DSi-specific `SCFG` registers and the Modcrypt engine flags. References: `docs/TWL.md`, `docs/ARM7.md`; modcrypt/header oracle: `tools/twl.py`.
3. **Register Constraints:** The CodeWarrior compiler handles hybrid ARM/Thumb state switching (`mwccarm`, `-proc arm946e -interworking`). Keep strict integer sizing (`u32`, `u16`, `u8`) in headers to prevent bad structural stack padding during recompilation loops.
