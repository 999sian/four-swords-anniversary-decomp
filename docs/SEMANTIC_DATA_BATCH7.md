# Font encoding decoder table

`src/data/font_decoders.cpp` owns the 16-byte mutable table `data_020df104`.
Its four symbolic entries decode UTF-8, UTF-16, Shift-JIS and single-byte
characters while advancing the input cursor. `src/data/font_decoders.h` shares
the pointer type and declarations with `src/carve/g_020be244.cpp`.

The font-information encoding byte selects an entry in `func_020c4e90`.
The four referenced decoder implementations establish their individual meaning.
The Shift-JIS decoder keeps a volatile cursor-slot reread; its explicit pointer
cast retains that implementation signature without changing the calling ABI.
The following three all-ones words have no proven role from this consumer.
They remain generated and receive no semantic credit. The earlier ignored
seven-slot candidate is superseded by this four-entry ownership cut.

| Region | Table start | Table end | Following existing boundary |
|---|---|---|---|
| PAL | 020df104 | 020df114 | 020df120 |
| USA | 020df0e4 | 020df0f4 | 020df100 |
| JPN | 020df1ac | 020df1bc | 020df1c8 |

The PAL model adds `data_020df114` as a boundary and divides the original
`auto_data_00_after_fullwidth.s` owner into a leading residual, this table,
and `auto_data_00_after_font_decoders.s`. Regional models are regenerated;
all existing symbols and the complete original relocation set are preserved.
The generated manifest changes only the leading residual fingerprint and adds
the new trailing residual fingerprint. All 164 fingerprints pass.

`tools/verify_data.py` resolves all four compiled ABS32 function references
against each regional model and compares every resulting byte, without masks.
Its regression check covers REL and RELA addends, exact relocation offsets,
missing/extra/partial/duplicate references, unsupported kinds, ROM bounds,
unknown/ambiguous targets and Thumb tags. Legacy calls without model evidence
continue rejecting relocated data.

The typed SDK declaration and assignment preserve all 334 function bodies and
relocation identities in each region. Twelve isolated source links cover the
new table, both residuals and the SDK consumer in PAL/USA/JPN. All pass with
84 explicit symbol-address checks and 60 exact linked pointer-word checks under
the same built-in Make lock as their corresponding links.

Across seven data batches, fifteen strict claims compare 24,708 bytes and
credit 24,702 reviewed bytes per region; all 45 regional claims pass. The
initialized-data inventory now has 86 owners: 48 C/C++ owners covering 27,176
bytes (26,770 reviewed and 406 unclear), and 38 generated ADS owners covering
359,928 bytes in PAL/USA or 360,092 in JPN. Generated data remains unfinished.

Evidence: `build/data-font-decoders/{type_proof.json,links.json,generated_hashes.json}`,
`build/data-font-decoders/strict_claims.json` and `build/data-audit9/{inventory.json,units.tsv}`.
Main and fresh tracked-copy CI for semantic batch nine each pass16/16, including
byte-identical PAL/USA/JPN whole-ROM rebuilds. All2,347 final tracked inputs
agree, and the pointer rejection regression passes in both copies.
