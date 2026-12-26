# Workflow

Use this as the short source-to-proof path. Build prerequisites and local ROM inputs are in [BUILDING.md](BUILDING.md); section ownership and model files are in [ARCHITECTURE.md](ARCHITECTURE.md); C/C++ conversion and pitfalls are in [CONTRIBUTING.md](CONTRIBUTING.md).

The completion target is a byte-matching C/C++ decompilation: every function
originally produced from C/C++ must have a decompiled C/C++ implementation.
Compiler-generated ABI entries must be recovered through the corresponding
C/C++ constructs, not declared complete because an assembly transcription matches.
Assembly is an accepted exception only with positive evidence of original
handwritten assembly; instruction mode, difficult register allocation, or a failed
C attempt is not that evidence. Unknown origins remain open for investigation.

Complete PAL/USA/JPN ROM comparisons, including ARM9, ARM7, ARM9i, ARM7i and the
secure area, prove byte identity but do not alone prove C/C++ completion.
Matching assembly references, original delinked objects and ROM-generated code
blobs do not substitute for decompiled compiler-generated functions. Data/assets
remain separate inputs. Keep semantic coverage and byte-matching results separate;
do not weaken `audit_public.py --check` or count assembly fallback as C/C++.

1. **Keep the model coherent.** `dsd/arm9/delinks.txt` owns physical section ranges. `dsd/arm9/source_layout.json` optionally maps whole physical spans to their actual compiled source providers. Edit these PAL inputs and regenerate USA/JPN with `tools/region_port.py`; do not hand-maintain divergent regional copies. `tools/carve.py list` shows existing unit boundaries.
2. **Check the DSD baseline after model/layout changes.** Run `make verify REGION=pal`, `make verify REGION=usa`, and `make verify REGION=jpn`. This tests DSD object layout, not source accuracy.
3. **Prove each source unit.** Run `make link-src REGION=<region> SWAP=<src/path/unit>` for each region. Ordinary sources replace their DSD-delinked twins; registered sources replace their declared whole-section spans. The command prints the actual compiled and physical scope, then compares the complete ARM9 image with that region's local ROM. The all-source `make link-src REGION=<region>` is an additional combined-image check, not a substitute for isolating a failing source.

   Before committing a conversion, run the fast size gate and then the three-region proof:

   ```sh
   make objs
   make unit-sizes                    # executable extents and registered allocation coverage
   make proof SWAP=src/path/unit      # byte-identical in PAL, USA and JPN
   ```

   Ordinary executable extents must match their modeled twins. Registered providers must account for every allocated code, data and BSS section at its declared physical span; moving constructor ownership is not permission to discard extra code or metadata.
4. **Prove function claims separately.** `python3 tools/verify_matches.py --region <region>` checks `MATCH` rows in `docs/decomp/*.tsv`; it verifies function bytes under relocation/pool masking. A passing `make verify` or image source-swap does not make an unverified claim true.
5. **Track ownership class and extent.** `python3 tools/coverage_report.py` prints the per-unit source type and regional `.text`/`.data` model sizes. `--check-links` performs the per-unit source-swap sweep; `BSS ONLY` is reported separately because BSS has no file bytes to compare.
6. **Rebuild a complete local image only when needed.** `make rom-rebuild REGION=<region>` combines the ARM9 link with local source-built ARM7/TWL/secure-area pieces and regional assets. `ROM_ORIG` defaults to a nonempty regional filename, so comparison runs by default; point it at a custom input ROM or set `ROM_ORIG=` explicitly to skip comparison.

The checks answer different questions: `verify` covers model layout, `link-src` covers source placement/image equality, and `verify_matches.py` covers the listed function claims. Assembly transcriptions and generated ADS are source-owned, but not semantic C/C++ decompilation.

## Native constructor and metadata placement

Inline native constructors can be emitted in their caller's object while belonging
at several original ROM addresses. The PAL `source_layout.json` registry records
the physical owner/section, symbolic start/end anchors, and source input selectors.
Regional placement resolves those same anchor names in the generated regional models;
it does not apply a guessed address shift.

An input selector names either a unique allocated section or a defining symbol at
the start of an entire allocated section. It never extracts a partial function or
patches compiled instructions. Repeated ELF section names are made unique by changing
metadata only; payloads, symbol values, section indices and relocation records remain
intact. Normal `mwld -nodead` handles identical compiler-generated weak definitions.

`link-src` expands the source-provider closure, generates a source LCF from the normal
DSD layout, and rejects unplaced allocations, overlaps, incomplete extents and
incompatible weak copies. After linking, it checks emitted definitions at their
modeled addresses before the unchanged full-image comparison. Registered typed BSS
providers are protected from raw-array regeneration, including `--force`.

Physical route headings without source files are layout identities, not missing
implementations: their providers are the real C/C++ files listed in the registry.
Retained assembly neighbors and alignment gaps still have actual generated sources.
Coverage counts physical ownership once; the registry itself earns no semantic
decompilation credit.

The optional per-twin objdiff configuration cannot represent these scattered groups.
It warns and omits routed comparisons rather than assigning misleading complete-object
scores. Use the linked-image proof for those groups; unrelated objdiff entries remain
unchanged.

