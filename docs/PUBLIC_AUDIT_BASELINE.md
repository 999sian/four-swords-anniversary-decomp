# Tracked-source audit baseline

Measured on 2026-10-04 from Git commit `e25415f5247cd51f1ce0fb5310107e62e4ade696`, before this conversion batch. Reproduce the current inventory with `python3 tools/audit_public.py --summary-only`; omit `--summary-only` for per-file counts, or use `--json` for definitions, addresses, extents, classifications, and table locations. Run `python3 tools/test_audit_public.py` for the parser regression check.

This inventory scans only Git-tracked C, C++, headers, and ADS throughout the repository, including archived probes and fixtures. It hides comments and quoted text before recognizing definitions; declarations do not count. The initial baseline source snapshot is stored locally under ignored `build/audit/`. The script reads local generated regional models to measure layout, and does not treat generated source as semantic code.

| Tracked source finding | Baseline |
|---|---:|
| Assembly functions | 4,519 |
| Inline assembly blocks | 33 |
| Assembly macro definitions / invocations | 16 / 13 |
| Instruction-bearing bodies, including assembly macros | 4,555 |
| Build-generated fallback functions | 0 |
| Raw assembly words / encoded bytes | 6,347 / 25,286 |
| Long numeric hex initializers / hex literals | 7 / 785 |
| Semantic C/C++ source definitions, including helpers and unused source | 1,776 |

Review refined this baseline to include archived source, parenthesized inline assembly, and direct/transitive assembly macros. Multiline preprocessor directives no longer hide neighboring definitions. Numbered `// N. rom:` directives resolve existing semantic M2D functions by address; this adds eight baseline semantic mappings (364 bytes) without source conversion. Assembly macro definitions count as tracked instruction bodies; invocations classify their containing functions as nonsemantic without counting new physical inline blocks.

The assembly-function count combines physical C/C++ assembly definitions with PAL DSD function entries in tracked ADS. ADS `PROC` counts are also present in JSON, but shared tails and internal entry labels do not have independent authoritative function boundaries. `Asm9.s` is tracked but does not own a DSD unit; its twelve exported modeled functions count in the source inventory, while the generated `g_02089964.s` remains untracked in the coverage denominator. Raw assembly words conservatively include literal-pool words; source syntax alone cannot separate those from encoded instructions. Numeric-only initializers containing at least sixteen hexadecimal literals are long-table findings, including scalar arrays that already have names.

| Region | Semantic modeled functions | Semantic function share | Semantic function-extent bytes | Semantic byte share |
|---|---:|---:|---:|---:|
| JPN | 1,135 / 5,387 | 21.07% | 104,880 / 801,738 | 13.08% |
| PAL | 1,135 / 5,393 | 21.05% | 104,880 / 802,994 | 13.06% |
| USA | 1,135 / 5,386 | 21.07% | 104,880 / 801,410 | 13.09% |

Coverage counts nonzero DSD ARM9 function extents clipped to their owning `.text` ranges. Extents include pools; overlapping bytes count once, conservatively assigning a shared byte to assembly/fallback before semantic C. Padding outside function extents and zero-size/unknown-boundary function symbols are outside the byte and function denominators. Generated/untracked source, unknown mappings, and fallback definitions stay in the denominators and never count as semantic. A source classification is not a fresh byte-match claim.

The per-file source extent inventory uses DSD boundaries and `// rom:` / claim-ledger aliases even for stale, unused tracked source. Its byte totals are unions within each class, so duplicate source representations do not add ROM bytes. Coverage instead uses only each modeled owner's source. Definitions without a resolvable ROM extent remain visible in JSON; their sizes are not guessed. Source counts and modeled function counts are different denominators and should not be interchanged.

Baseline long-table locations:

- `src/mm5/e_entity.cpp:27`: 76 hexadecimal literals.
- `src/mm5/f_leaf.cpp:144`: 112 hexadecimal literals.
- `src/regions/regiona10.cpp:98`: 28 hexadecimal literals.
- `src/regions/regiona17.cpp:16`: 20 hexadecimal literals.
- `src/regions/regiona19.cpp:3322`: 36 hexadecimal literals.
- `src/regions/s08_c02.cpp:157`: 46 hexadecimal literals.
- `src/regions/w3_b2010F.cpp:5`: 467 hexadecimal literals.
