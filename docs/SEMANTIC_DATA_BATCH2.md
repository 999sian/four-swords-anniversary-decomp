# Second semantic initialized-data batch

Two named C objects explain 16,640 initialized bytes. All six final-source
regional object checks match exactly, without relocation masking or address
translation. Model cuts, aliases, original relocation corrections, asset
dependencies and claims are integrated. All 15 affected regional source swaps
are byte-identical, and all five data claims match in each region.

| Source / global symbol | `.data` bytes / ELF alignment | PAL extent | USA extent | JPN extent | Reviewed bytes |
|---|---:|---|---|---|---:|
| `src/data/wide_character_classes.c` / `data_020c8e7c` | 256 / 2 | `0x020c8e7c..0x020c8f7c` | `0x020c8e5c..0x020c8f5c` | `0x020c8e98..0x020c8f98` | 256 |
| `src/data/fx_sincos.c` / `FX_SinCosTable_` | 16,384 / 2 | `0x020c91fc..0x020cd1fc` | `0x020c91dc..0x020cd1dc` | `0x020c9218..0x020cd218` | 16,384 |

Each compiled object has one exact global `STT_OBJECT` at section offset zero.
Its `.data` contains exactly the claimed extent, with no ELF `REL` or `RELA`
records. The symbol extent and every byte agree with each region's ROM. These
checks establish exact objects; complete links are required for final layout.

## ASCII wide-character classification

`unsigned short[128]` represents the MSL ASCII character-class masks. Initializers
evaluate named ASCII predicates at compile time: alpha, blank, control, digit,
graph, lower, print, punctuation, whitespace, upper and hexadecimal digit. The
complete character membership of all eleven bits matches the ROM, including
tab/space blank flags and DEL. There is no copied array of packed flag words.

The two recorded physical consumers are `parse_format_wchar` and
`float2str_wchar` in `src/libc/d_wprintf.c`. Both check the index against 128 and
load unsigned halfwords. The parser uses bit3 to scan numeric width/precision;
the floating formatter uses bit9 to choose upper/lower infinity and NaN text.
Their function extents are `0x02008478..0x02008990` and
`0x02009388..0x02009980` in all regions; shared reference sites are `0x02008984`
and `0x02009958`. Other category names follow the full ASCII membership patterns.
There are zero outgoing ROM relocations and two incoming references per region.
Retain the existing `__wctype_map` alias when integrating this object.

The adjacent narrow `__ctype_map` is excluded: its complete object crosses the
current `.text`/`.data` boundary and requires a separate ownership decision.

## Q12 sine/cosine lookup

`Fx16SinCosPair { short sin; short cos; }[4096]` represents one pair per turn
angle index. Entry i is nearest-integer `4096 * (sin, cos)(2*pi*i/4096)`; a 16-bit
turn angle selects `i = angle >> 4`. Signed halfword loads and fixed-point
products in the consumers establish the pair layout and Q12 interpretation.
All 8,192 coefficients reproduce the formula exactly in all three ROMs.

Nine recorded incoming references belong to seven physical functions:
`func_02068494` and `func_0206897c` use the pairs for motion;
`Chime_ArcH` uses sine/cosine arc offsets; `FX_SetRotMatrix` builds a rotation/scale
matrix; `func_020acb04` and `func_020acb7c` apply signed Q12 easing corrections;
`Screen9_Update` uses a phase-based sine gradient. Their sources are respectively
`src/regions/s10_g2.cpp`, `src/carve/g_0206dc1c.cpp`,
`src/regions/a6_actor.cpp`, `src/regions/s16_vram.cpp` and
`src/state/c3_Screens789.cpp`. The ignored `build/data-next/candidates.json`
records every reference site and regional function extent.

The modeled interior labels `data_020ca7fc` and `data_020cc7fc` designate byte
offsets `0x1600` and `0x3600` within this same array. Preserve both aliases when
integrating a single object; neither label establishes an object boundary.

Two false original model `load` entries per region were removed:
table offsets `0xeb0` and `0x3150` contain scalar pairs `(4062,526)` and
`(-4062,526)` at indices 940 and 3156. Their packed words happen to look like
addresses `0x020e0fde` and `0x020ef022`. Formula, periodic symmetry and signed
consumer loads establish scalar meaning. Recorded sites are PAL
`0x020ca0ac`/`0x020cc34c`, USA `0x020ca08c`/`0x020cc32c`, and JPN
`0x020ca0c8`/`0x020cc368`. The PAL relocation diff removes exactly these two scalar entries; regenerated
USA/JPN models contain no outgoing table relocations. The strict data verifier
continues rejecting actual ROM and ELF relocations without masking.

## Generation and verification

The tracked C shell includes ignored `src/data/generated/fx_sincos.inc`.
`python3 tools/gen_fx_sincos.py` generates it using the standard library and the
mathematical formula, with no ROM input. `--check` verifies the current include
without writing it. Both modes validate cardinal axes, half-turn antisymmetry,
the minimum half-integer rounding margin and the independently proved payload
digest. The measured margin is `0.0005092924939162913` scaled units, far above
double-precision uncertainty; no rounding tie affects any coefficient. Check
mode also rejects a missing or stale include.

- Generated include SHA-256: `d3c60ed50dfbb7c477f14fc804d21904b03795aa05b5ad36f8418482cf180837`.
- Sin/cos payload SHA-256: `b40c47b014ca8650c539760fd4c519cabce6f091628566ca0dd22318bb2c5b7a`.
- Character-class payload SHA-256: `120eaa34e24fc96f30492be21773e2f37c829c29f37b076a3c52356c1d17e4e5`.

The ignored `build/data-next/prove_integrated_sources.py` compiles both final
sources with `verify_matches.VERSION`, `flags_for` and existing regional include
paths, then uses `verify_data.data_symbol` and `compare_bytes` for unmasked
comparison. `integrated_object_checks.json` records all six `MATCH` results,
source hashes, compiler flags, object paths, section metadata and payload hashes.

Integration review passes with no remaining findings. The five affected owners
(original and two residual ADS ranges, wide-character C and sine/cosine C)
passed **15/15 isolated regional links**. The linked table base, both interior
aliases, `__wctype_map` and the character-object symbol passed **75/75 address
checks** under the same Make lock as the source swaps. The full five-claim
inventory passed **15/15 exact unmasked comparisons** (16,896 bytes per region;
16,890 understood bytes). Generator self-check and data/carve regressions pass.

Ignored evidence: `build/data-next/isolated-links/results.json`, individual
link/alias logs, `integrated_claims.json` and `integration-review.json`.
The generated include is ignored, regenerated unconditionally by `make assets`,
and an explicit prerequisite of every regional `fx_sincos.o`. Its regeneration
hash and the new residual ADS hashes are in `tools/generated_units.txt`.

Both full CI and fresh tracked-copy CI pass **16/16**, including all three
regional model/source links, all 5,550 PAL and 5,404 USA/JPN applicable function
claims, all 15 data claims, generated-source fingerprints and byte-identical
whole-ROM rebuilds. Logs: `build/task-logs/semantic-batch5-ci.log` and
`build/task-logs/fresh-tracked-batch5-ci.log`. The fresh copy contains all 2,329
tracked files; only original ROM and executable links were supplied. Assets,
regional models, the mathematical initializer and assembly fallbacks were
regenerated locally. Completion-documentation edits were synced afterward;
all implementation/model/build inputs stayed unchanged during the gates.
