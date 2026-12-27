# Toolchain
Build prerequisites and local ROM handling are in [BUILDING.md](BUILDING.md). This page records the pinned compiler/linker configuration and measured code-generation findings.

## Compiler: CodeWarrior `dsi/1.2p1`, ARM default with interworking

MWCC compiles ARM by default and the build pins `-interworking`. Function mode comes from the current regional `symbols.txt`; do not use the historical mode counts in old notes as a current denominator. Use `#pragma thumb on/off` when compiling Thumb C/C++; retain ADS assembly when the required code shape cannot be expressed by the compiler.

The current compiler and assembler settings are pinned in `Makefile`:

```text
mwccarm dsi/1.2p1: -c -O4,p -enum int -char signed -str noreuse -proc arm946e
  -interworking -Cpp_exceptions off -RTTI off -ipa file -gccinc -w off -msgstyle gcc
  (+ -lang c++ for .cpp)
mwasmarm: -c -16 -ads -proc arm5TE
mwldarm: -main _start -nodead
```

Not one version but a family: **`dsi/1.1, 1.1p1, 1.2, 1.2p1, 1.2p2, 1.3, 1.3p1` generate
byte-identical code** for every ROM function tested and for a ~50-function stress corpus
(virtuals, ctors/dtors, switch, 64-bit math, div helpers, bitfields, templates, loops;
also identical with `-Cpp_exceptions on -RTTI on -inline auto`, `-O4,s`).  `dsi/1.2p1` is
chosen because it is what the sibling Spirit Tracks decomp (zeldaret/st) uses with these
same flags (docs/RELATED_PROJECTS.md).  Missing discriminator: a ROM function whose code
differs between dsi/1.1 and dsi/1.3p1 - none found; the stress corpus finds none either.

### Combining MWCC source edits

`tools/mutador.py --plan` uses actual compiler scores to decide which edits to combine.
Write a JSON list of `[old, new]` pairs. Each `old` must identify one location in the
original translation unit. Include enough context to make it unique. Alternatives for
the same span compete; overlapping replacements are never applied together.

For example, save these equivalent `EntF_Init` expressions as `edits.json`:

```json
[
  ["u32 tile = base + dir;", "u32 tile = dir + base;"],
  ["u32 row = e->kind * 8;", "u32 row = e->kind << 3;"],
  ["u32 packed = dir | (dir << 4);", "u32 packed = (dir << 4) | dir;"]
]
```

```sh
python3 tools/mutador.py src/regions/regiona26_f.cpp _Z9EntF_InitP6Ent26F 0x0202f3e4 \
    --plan edits.json --budget 64 --beam 4 --output candidate.cpp
```

The budget includes the baseline. Beam width limits how many promising combinations
advance. ARM/Thumb instruction similarity breaks scoring ties; it never makes a match.
The tool writes a new file only for a same-size improvement. It never edits the source.
Exit 1 means no masked match, even when an improved candidate was saved. Exit 2 means
an input or build error. Review semantics and check all three regional links before
accepting changes: the PAL object score masks relocations and ignores sibling functions.

### Workflow helpers

- `tools/compiler_matrix.py` compiles a candidate source (ARM9, ARM7, ARM7i or ARM9i) across installed `mwccarm` versions and optimisation flag sets, ranking exact masked matches and closest diffs without changing linker models or project rules.
- `tools/search_variants.py` generates semantic C/C++ source variants for one function, compiles them with the pinned toolchain and ranks results by differing instructions; `--plan --diff ID` shows a candidate's edits and `--guided` labels top variants with instruction-diff-guided next rules. Clang is required for planning.
- `tools/explain_codegen_diff.py` aligns target and candidate ARM/Thumb instructions and groups register, scheduling and operand differences, with `--json` mode and source-search suggestions for each diff group.
- `tools/check_asm_provenance.py` reports instruction and source evidence for handwritten-assembly patterns (CP15, CPSR/SPSR, SWI, banked registers, literal labels and interworking). It does not claim authorship.
- `tools/scoped_link.py` compiles and links one ARM9 unit or ARM7/ARM7i/ARM9i native slot against regional relocations for fast verification, with optional patch output. Full regional checks remain authoritative.
- `tools/candidate_ledger.py` indexes private candidate directories into a ranked JSON/TSV ledger and supports function/selector queries; `--preflight --function NAME` or `--preflight --selector ADDR` prints existing candidates to reuse before a new search.
- `tools/integrate_patch.py` merges independent patches from a frozen baseline into another tree, detects conflicts, and can run regional verification, audit and tests. `--scoped` adds per-region `scoped_link` checks for changed ARM9 units before the single full regional link pass per integrated batch.

Run the focused tests with `python3 -B -W error tools/test_<tool>.py` (for example `test_compiler_matrix.py`, `test_search_variants.py`, `test_explain_codegen_diff.py`, `test_check_asm_provenance.py`, `test_scoped_link.py`, `test_candidate_ledger.py`, `test_integrate_patch.py`).

### Tool: `tools/codegen_matrix.py`

Compiles one source (or every `tools/codegen_refs/*.cpp`) with every installed mwccarm,
cuts the function out of the object (mwccarm: one `.text` section per function, RELA
relocations), masks relocation words (bl/b displacement, literal-pool addresses) on both
sides and reports MATCH/MISMATCH with the first differing word.  Reference sources carry
`// rom: 0xADDR SYMBOL` and optional `// flags: -thumb` lines; `--flags` is repeatable, so
a flag sweep is one command.

```sh
python3 tools/codegen_matrix.py tools/codegen_refs                       # per-function matrix
python3 tools/codegen_matrix.py tools/codegen_refs --table --flags "..."  # per-version summary
```

### Evidence (which versions reproduce which ROM function; flags above minus `-ipa file`)

| ROM function | shape | mismatches |
|---|---|---|
| 0x02005470 (Thumb) `f()!=0` | frame `push {r3,lr}` | 1.2/*: `push {lr}` frame, obj 24/28 B vs 18 (`00b581b0` vs `08b581f1`) |
| 0x020056ac assert helper (60 B) | literal-pool string, 5th arg on stack | 1.2/*, dsi/1.6sp1, dsi/1.6sp2: `push {r4,lr}; sub sp,#8` (`10402de9`) vs ROM `push {r3,r4,lr}; sub sp,#4` (`18402de9`) |
| 0x0208be04 / 0x0208be58 DataManager loadGroup / loadSequence | 3 pool strings, assert, 2 calls | 1.2/b56..sp2p3: 88 B vs 84 (extra pool word) |
| 0x0208bef0, 0x0208bee8, 0x02017fd4 | getter / `return 0` / field-init | none (all 25 match) |
| 0x02008264 strlen, 0x02005dc0 copy, 0x0200a3ac wcslen | loops, `ldrb ..,#1` post-index | none (source must use `unsigned char*`, MSL-style, for `ldrb` under `-char signed`) |
| 0x02005df4 memchr | loop + conditional return | none |
| 0x0200a3c8 wcscpy | `while ((*p++=*s++)!=0)` re-read | 1.2/*: `mov ip,r0` vs `mov r3,r0` |
| 0x020b7028 GetKind | 2-bit bitfield switch, jump table | 1.2/*: no r3 alignment, 96-112 B vs 76 |
| 0x020502f8 FixDiv, 0x020acd74 RatioOf | signed divmod helper 0x0200d948, `push {r3,lr}` | 1.2/*: `push {lr}` |
| 0x020a08f0 SetMode | switch 0..3, all cases equal | none |
| 0x0208ee74 Update (140 B) | virtual calls via `[r4+0x2c]`, 12-byte struct, if/else | 1.2/sp3+, 2.0/*: else-arm branch layout, 152-156 B vs 140 (`0600001a` bne vs ROM `0300001a`) - only `dsi/*` gives 140 B |

Summary: 1.2/* is out on frame alignment (no `push {r3,lr}`), 2.0/* is out on `Update`
(if/else layout, several source variants tried), dsi/1.6* is out on the assert helper.
`vec_update.cpp` and `assert_fail.cpp` are the two decisive functions.

### Flag sweep (17 reference functions, dsi/1.1..dsi/1.3p1, base `-c -interworking -proc arm946e`)

Matters (removing/changing it breaks matches):

| flag | effect |
|---|---|
| `-interworking` | required; without it `bx lr` becomes `mov pc,lr` (8/17) |
| `-O4,p` (or `-O3,p`; identical here) | `-O4,s`/`-O4`/`-O3,s`/`-O2` 14/17 (AssertFail frame, memchr, memcpy, switch tables, Update); `-O1` 7/17; `-O0` 1/17 |
| `-proc arm946e` (= v5te, arm966e, arm926ej) | v5t/v4t/arm9tdmi/arm7tdmi 9/17 (no `blx`/`ldr pc` forms); generic 4/17 |
| `-inline` default (on/auto/noauto/deferred/all identical) | `-inline off` breaks `Update` (Vec3 ctor no longer inlined) |
| `-noconstpool` (default) | `-constpool` changes literal pool sharing (loadGroup 72 B vs 84) |
| `-char` | default is *unsigned* in mwccarm.  Plain-`char` code in the ROM uses `ldrsb` (743 uses; `if (c == '.')`, printf flag parsing), so game/SDK code is `-char signed`; `strlen`/`wcslen`/`memchr` use `ldrb` because they are written with `unsigned char*` |

No observable effect on these functions: `-enum int`, `-str reuse|noreuse|pool`,
`-Cpp_exceptions`, `-RTTI`, `-fp soft`, `-bool`, `-opt nopeephole/nolifetimes`,
`-ipa file|function` (accepted by dsi/*, 2.0/*; **rejected by 1.2/***: "Unknown option ipa").
`-enum int` / `-str noreuse` / `-ipa file` / `-RTTI off` are kept for the ST prior and
because they change data layout, not code.

### C++ ABI / RTTI evidence (separate columns: different code, different compilers)

| observation | source | consistent with |
|---|---|---|
| `ntmv::m2d::*` type-name strings are *mangled* (`N4ntmv3m2d7PictureE`) | 20 classes in ROM (LibM2d middleware) | 1.2/*, 2.0/*, dsi/1.1..1.2p2; NOT dsi/1.3+ (demangled `ntmv::m2d::Picture`) |
| runtime type_info names are *demangled* (`std::type_info`, `__cxxabiv1::__class_type_info`, `__cxxabiv1::__si_class_type_info`, 0x020dfac8..) | ROM runtime library | dsi/1.3, 1.3p1, 1.6sp1/2 only (others emit `St9type_info`, `N10__cxxabiv117__class_type_infoE`; verified by compiling the same classes) |
| Itanium `__cxxabiv1` names, vtable `[0][typeinfo*][slots]`, `class_type_info`/`si_class_type_info` | RTTI_AND_DATA.md | dsi/* and 2.0/* (1.2/* uses `abi::`) |
| per class in LibM2d: type_info, name, vtable contiguous in that order | ROM 0x02126a64.. | no tested version/flag reproduces `I,S,V` with mangled names: dsi/1.1-1.2p2 emit `V,S,I` (`I,V,S` sections with `-ipa file`), dsi/1.3+ emit `I,S,V` sections with `-ipa file` but demangled |
| game code has no RTTI names at all (only the 20 ntmv classes have any) | ROM strings scan | `-RTTI off` for game code |

So the ROM was built from at least two compiler versions: game code (dsi/1.1..1.3p1) and
the SDK runtime library (demangled names, dsi/1.3+ or a prebuilt lib), plus LibM2d
(mangled, <= dsi/1.2p2).  Nothing in the game-code evidence forces a version inside
dsi/1.1..1.3p1; the RTTI-name evidence does not constrain game code.

Verification: `make verify` relinks the delinked objects and compares the whole flat image with
the ROM byte for byte (`cmp`), which covers the Thumb `FUN_02005470` and the ARM `AssertFail`
(0x020056ac) along with everything else.

## Retail DSiWare compatibility patches (tracked in `tools/patches/`)

The local DSD and `ds-rom` compatibility changes described below are applied by `make setup`; they are not tied to a developer's external checkout path.
The retail ROM has no Nitro build-info trailer, so the upstream tools refuse it. Changes:

`ds-rom`
- `arm9.rs`: `Arm9` gains `has_build_info`, derived from `Arm9Offsets::build_info`; a
  `NO_BUILD_INFO` sentinel (`u32::MAX`) means "no build-info block". `build_info`,
  `build_info_mut`, `libraries`, `autoload_infos`, `autoloads`, `code`, `end_address`,
  `bss`, `is_compressed` all fall back to empty/full-binary values.
- `arm9.rs`: `is_encrypted` no longer fires when there is no build info — the build keeps an
  opaque 2 KB block where the branch table would be, which otherwise looks like a still
  encrypted secure area.
- `raw/rom.rs`: `arm9_footer` returns `Option`; a missing trailer yields `NO_BUILD_INFO`.
- `rom.rs`: `Arm9BuildConfig::build_info` is optional; autoload config entries are optional.
- `config.rs`: `itcm`/`dtcm` are `Option<RomConfigAutoload>`.

`ds-decomp`
- `cli/src/cmd/rom/config.rs`, `cli/src/cmd/init.rs`: handle the optional fields.
- `lib/src/analysis/ctor.rs`: an out-of-range `.ctor` pointer yields "no static
  initializers" instead of panicking.

`ds-decomp/Cargo.toml` has `[patch.crates-io] ds-rom = { path = "../ds-rom/lib" }`.

## Both regions, one decomp

Select the original with `REGION=pal` (default, EUR/KQ9V), `REGION=usa` (KQ9E) or `REGION=jpn`
(KQ9J, the DSiWare `00000001.nds`). Inputs, metadata, objects and rebuilt ROMs are isolated per
region: `extract[_usa|_jpn]/`, `dsd/arm9[_usa|_jpn]/`, `build[/usa|/jpn]/`. Compilation defines
`REGION_PAL=1`, `REGION_USA=1` or `REGION_JPN=1`.

PAL is the primary ARM9 model. `tools/region_port.py --region usa|jpn` derives each regional model from PAL and the local regional ROM: it maps function and data extents, relocation sites, and symbols to regional addresses, then checks the resulting model. `src/region.h` selects regional C/C++ values with `REGW(pal, usa, jpn)`; keep region-sensitive addresses out of PAL-only literals. See [ARCHITECTURE.md](ARCHITECTURE.md) for model and alias conventions.

Run the gates for each `REGION=pal|usa|jpn`:

```sh
make verify REGION=pal
make objs REGION=pal
make link-src REGION=pal
make claims REGION=pal
```

`make verify` checks the DSD-delinked baseline only; `make link-src` checks the source-swapped image; `make claims` recompiles the function rows for the selected region. Use `python3 tools/coverage_report.py` for current regional source-unit and extent measurements.

Regional claim addresses are explicit; do not infer USA/JPN addresses from a fixed global shift. `python3 tools/verify_matches.py --region <region>` reports claims for the selected model. A claim without a proven regional mapping is not a match. For a function outside mapped carves, use `codegen_matrix.py --module arm9-usa --addr ... --size ...`; take the size from the USA ROM, not the PAL ledger.

`make link-src REGION=... SWAP=src/path/unit` proves one source unit by replacing its delinked object; without `SWAP`, it uses all available source units for that region. `make rom-rebuild REGION=...` consumes the `link-src` image together with source-built ARM7/TWL/secure-area components and local regional assets. A nonempty `ROM_ORIG` is used for a full-ROM comparison and defaults to a regional filename; set it to a custom ROM path or explicitly empty it to skip comparison. These image checks are distinct from `verify_matches.py`'s function-level claim gate.

`make assets` captures local ROM inputs and regenerates local assets and generated sources. USA/JPN full-image builds use their regional TWL inputs; standalone `delink-arm9i` and `verify-arm9i` remain PAL-only.

## Build targets and outputs

`make setup` creates the ignored DSD/Python environment and downloads the SHA-256-verified Wibo 1.2.0 release asset for the host. See [BUILDING.md](BUILDING.md) for prerequisites and ROM variables. DSD is pinned at `c4080635ac38aaf9608ca23751defa9fa19cf81a` with `tools/patches/dsd-local.patch`; its `ds-rom` dependency is pinned at `3bfef542191764df2afa39254bbf18f68c621d22` with `tools/patches/ds-rom-local.patch`. CodeWarrior is proprietary and must be supplied under `tools/bin/mwccarm/dsi/1.2p1/`.

The default `make` target runs `verify` and compiles source objects (`objs`). `make verify` checks the DSD-delinked baseline; `make link-src` substitutes source-built objects (use `SWAP=src/path/unit` to isolate a translation unit); `make claims` checks function ledgers; `make report` uses objdiff for source/object reporting.

## Checkout-specific paths and locking

Wibo cannot consume spaced compiler input paths. `tools/build_paths.py` creates space-free aliases under the system temporary directory selected by `TMPDIR`: `four-swords-<16-hex-checkout-hash>/{root,bin,src,shell}`. The aliases are derived from the real checkout path, so separate checkouts do not share them. `TMPDIR` must not contain whitespace. Make recipes run through `tools/locked_shell.py`, which holds the process-bound checkout lock at `build/.make.lock`; normal Make commands do not require an external `flock`.
Compiler input scratch passed through wibo also lives under that checkout-specific temporary root. Durable tool scratch defaults to `build/scratch/`; `K4SCRATCH` can override that root.
