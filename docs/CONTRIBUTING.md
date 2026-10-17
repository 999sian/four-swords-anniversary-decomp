# Contributing

## Convert an assembly unit to C/C++ and prove it

Keep the existing translation-unit boundaries unless the change intentionally moves them. A source path in `dsd/arm9/delinks.txt` is also the linker object identity.

1. Inspect the unit and its owned section ranges:

   ```sh
   python3 tools/carve.py list
   ```

2. Replace the PAL model's unit heading with the new `src/...c` or `src/...cpp` path, preserve the unit's `.text`/`.data` bounds, and add the C/C++ implementation at that path. Do not add a second unit over the same range. If you are carving a new range instead, use `python3 tools/carve.py add PATH LO HI` (or `add-data` for data-only); those commands verify the delinked layout unless `--no-verify` is explicitly requested.
3. Regenerate USA and JPN models from the edited PAL model and the local regional extracts:

   ```sh
   python3 tools/region_port.py --region usa
   python3 tools/region_port.py --region jpn
   ```

   Preserve `REGW(pal, usa, jpn)` for every region-dependent address or word in C/C++; ADS source uses the corresponding generated `REGW`/`REGWB` selection. Never copy a PAL-only pointer into USA/JPN code when the regional model moves it.
4. Check the DSD model baseline and source-swap the converted unit in each region:

   ```sh
   make verify REGION=pal
   make verify REGION=usa
   make verify REGION=jpn
   make link-src REGION=pal SWAP=src/path/unit.cpp
   make link-src REGION=usa SWAP=src/path/unit.cpp
   make link-src REGION=jpn SWAP=src/path/unit.cpp
   ```

   `make verify` proves only that the DSD model's existing objects still relink. `make link-src SWAP=...` is the unit-level compiled-source proof; it must compare the resulting ARM9 image byte-identically with that region's local ROM. A whole-tree link without `SWAP` proves the combined source set, not which unit is responsible for a mismatch.
5. Add or update the function rows in `docs/decomp/*.tsv` with literal tab-separated fields and run the claim gate:

   ```sh
   python3 tools/verify_matches.py --region pal
   python3 tools/verify_matches.py --region usa
   python3 tools/verify_matches.py --region jpn
   ```

   A `MATCH` row is accepted only when the compiler/assembler output reproduces that ROM function at its address and size under the verifier's relocation/pool masking. `NEAR` is not a match. Keep each address uniquely claimed and re-run all three region gates after changing shared headers or region-sensitive code.

## Source ownership is not the same as C decompilation

C/C++ units are compiled by MWCC; `.s` units are assembled from ADS syntax. A successful source swap proves that the source-produced object occupies the unit's ROM ranges correctly, not that the source expresses the game's behavior at a higher level. The coverage report classifies by source file/build path, not instruction origin: C/C++ units can contain top-level MWCC `asm` functions or inline `__asm` blocks. Hand-transcribed instructions, raw `DCD` words, and generated ADS data are source-owned bytes, but not semantic C/C++ decompilation.
BSS-only units have no file-backed bytes for the ROM comparator; `coverage_report.py --check-links` reports them as `BSS ONLY`, not a byte-match.

## CodeWarrior and linker pitfalls

- **Immediate `blx` is not a linker product.** `mwldarm` does not synthesize it. Try a native C++ virtual call, a function-pointer call, a Thumb-side veneer, or the correct Thumb caller mode first. Native virtual calls also preserve receiver/vtable load order where a manually cast vtable can schedule differently. If a real matching attempt still fails, isolate the minimal instruction in an ignored generated shim, or use the documented function fallback below.
- **Literal-pool slots can be shared.** Several instructions may address one pool word. Preserve slot identity, order, and placement; duplicating a constant or moving a label can change both code generation and relocations.
- **Weak undefined references can silently become zero.** Do not use an unresolved weak symbol as a substitute for the ROM address; the linker can write zero without a useful unresolved-symbol failure. Supply the real definition or a checked alias.
- **`.L_...` is not a legal LCF alias name.** If source needs a DSD local label, add a normal linker name in `dsd/arm9/lcf_aliases.txt` (for example `L_02084a7c = 0x02084a7d;`) and reference that name. The low bit in a Thumb code address is significant.
- **`ALIGNALL` affects section layout.** Regional BSS alignment is byte-sensitive; preserve the Makefile's regional linker-script adjustment and do not hand-edit generated LCF output to hide a size or padding mismatch.
- **MWCC may emit multiple C++ ABI copies.** Constructors/destructors can produce `C1`, `C2`, `D1`, and `D2` variants. Check all emitted sections and their addresses instead of assuming one source function maps to one linker section.
- **Keep `-nodead`.** The linker flag is intentional for this full-layout reconstruction; removing it can discard sections and change the image even when C/C++ compiles successfully.

For broader architecture and tool ownership, see [ARCHITECTURE.md](ARCHITECTURE.md). Build prerequisites and local ROM handling are in [BUILDING.md](BUILDING.md).

## Generated assembly fallback

After a real C/C++ matching attempt, keep the signature, linkage, pragmas,
`// rom:` directive and best C candidate as a comment. Replace the instruction
body with `#include "romasm/<unit>/<function>.inc"`. Record its exact address,
size and mode in each region in `tools/romasm_recipes.tsv`; this file contains
metadata only. Record the unresolved conversion in `docs/ROMASM_BACKLOG.md`.

`make assets` runs `tools/gen_romasm.py` for all regions. Make regenerates the
selected region's includes when recipes or the extracted ARM9 change. Outputs,
hash manifests and stamps are ignored under `build/romasm/<region>/`; Make,
`verify_matches.py` and `codegen_matrix.py` select that region's include directory.
Generated fallback remains nonsemantic in `audit_public.py`.

MWCC supports DCD and single-byte DCB in these includes, but not DCW or exported
inline labels. External interior entry points need checked LCF aliases. ADS
includes support exported labels and explicit ARM/Thumb/data transitions; use
DCI for code words to preserve Thumb mapping. Never track generated includes.
