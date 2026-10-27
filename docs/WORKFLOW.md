# Workflow

Use this as the short source-to-proof path. Build prerequisites and local ROM inputs are in [BUILDING.md](BUILDING.md); section ownership and model files are in [ARCHITECTURE.md](ARCHITECTURE.md); C/C++ conversion and pitfalls are in [CONTRIBUTING.md](CONTRIBUTING.md).

1. **Keep the model coherent.** `dsd/arm9/delinks.txt` owns translation-unit section ranges. Edit the PAL model and regenerate USA/JPN with `tools/region_port.py`; do not hand-maintain divergent regional copies. `tools/carve.py list` shows existing unit boundaries.
2. **Check the DSD baseline after model/layout changes.** Run `make verify REGION=pal`, `make verify REGION=usa`, and `make verify REGION=jpn`. This tests DSD object layout, not source accuracy.
3. **Prove each source unit.** Run `make link-src REGION=<region> SWAP=<src/path/unit>` for each region. The target compiles or assembles the named source, substitutes its object for the DSD-delinked twin, and compares the relinked ARM9 image with that region's local ROM. The all-source `make link-src REGION=<region>` is an additional combined-image check, not a substitute for isolating a failing unit.

   Before committing a conversion, run the fast size gate and then the three-region proof:

   ```sh
   make objs
   make unit-sizes                    # every compiled unit must match its modeled .text extent
   make proof SWAP=src/path/unit      # byte-identical in PAL, USA and JPN
   ```

   A C rewrite that changes the unit's `.text` size cannot match the ROM and must not be committed as a replacement for the assembly fallback.
4. **Prove function claims separately.** `python3 tools/verify_matches.py --region <region>` checks `MATCH` rows in `docs/decomp/*.tsv`; it verifies function bytes under relocation/pool masking. A passing `make verify` or image source-swap does not make an unverified claim true.
5. **Track ownership class and extent.** `python3 tools/coverage_report.py` prints the per-unit source type and regional `.text`/`.data` model sizes. `--check-links` performs the per-unit source-swap sweep; `BSS ONLY` is reported separately because BSS has no file bytes to compare.
6. **Rebuild a complete local image only when needed.** `make rom-rebuild REGION=<region>` combines the ARM9 link with local source-built ARM7/TWL/secure-area pieces and regional assets. `ROM_ORIG` defaults to a nonempty regional filename, so comparison runs by default; point it at a custom input ROM or set `ROM_ORIG=` explicitly to skip comparison.

The checks answer different questions: `verify` covers model layout, `link-src` covers source placement/image equality, and `verify_matches.py` covers the listed function claims. Assembly transcriptions and generated ADS are source-owned, but not semantic C/C++ decompilation.
