# Duplicate assembly cleanup

Twelve inactive pure assembly copies were removed after a fresh ownership, include,
claim and tool-reference audit. Every definition has a surviving modeled owner;
useful mixed C donors, shared headers and ARM9i claim-backed sources remain.

| Removed source | Assembly definitions |
|---|---:|
| src/regions/w5_f9.cpp | 35 |
| src/regions/w5_f0.cpp | 26 |
| src/regions/w5_f3.cpp | 22 |
| src/regions/w5_f8.cpp | 13 |
| src/regions/w5_f1.cpp | 8 |
| src/regions/w5_f4.cpp | 6 |
| src/regions/w5_f6.cpp | 5 |
| src/regions/w7_s16_b1_x.cpp | 5 |
| src/regions/w7_regiona26_a_x.cpp | 2 |
| src/regions/r2_c.cpp | 1 |
| src/regions/w3_b2010D.cpp | 1 |
| src/regions/w7_s16_c_x.cpp | 1 |

This removes 125 duplicate assembly bodies without adding modeled semantic credit.

Five retained donor copies now use existing matched C implementations:
`R1b_DisableIrcMask` (48 bytes), `R1i_LockOr` (48), `R1e_ListRemove` (84),
`Rec_Set` (48), and `NNS_G2dFontGetTextSizes` (148), totaling 376 bytes per region.
Complete unmasked comparisons pass in PAL/USA/JPN (15/15); the font routine's
one call relocation per region is fully resolved before comparison. All 180
surrounding function comparisons preserve bytes and relocation identities.
The modeled owners were already C, so these also do not increase modeled coverage.

`Rec_Set` now declares read-only endpoint inputs as const in its definition and
header. That changes its unmodeled C++ name; a caller/include/claim search found
no live dependency on that API. The other four preserve their original names.
The measured list links use +0x7c/+0x80; the historical common header remains
untouched because its declared fields differ from those offsets.

Evidence: `build/duplicate-source-audit/refined_candidates.json`,
`propagation/final/selected.json`, `propagation/final/object_checks.json`, and
`build/sdk-batch9/legacy_font_proof.json` for the guarded font adaptation.
The proof was rerun before installation using the fixed regional MWCC flags.
Full regional and fresh tracked-copy CI each pass16/16 for this batch.
