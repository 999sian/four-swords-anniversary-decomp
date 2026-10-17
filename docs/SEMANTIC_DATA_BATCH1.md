# First semantic initialized-data batch

These three C definitions replace ROM-generated payloads with consumer-supported
types while retaining the modeled linker symbols. Object verification covers all
256 bytes in PAL, USA and JPN. Reviewed consumer evidence credits 250 bytes;
the six-byte fullwidth tail remains withheld. The integrator has applied the
ownership cuts and regenerated all regional models. Read-only checks confirm
contiguous, unique ownership. All 18 isolated regional source swaps for the
three C owners and three residual ADS ranges pass byte-identically.

| Source | Symbol | `.data` bytes / section alignment | PAL / USA / JPN address |
|---|---|---:|---|
| `src/data/language_columns.c` | `data_020dd9ac` | 40 / 4 | `0x020dd9ac` / `0x020dd98c` / `0x020dd9c8` |
| `src/data/fullwidth_chars.c` | `data_020dd9d4` | 196 / 2 | `0x020dd9d4` / `0x020dd9b4` / `0x020dd9f0` |
| `src/data/console_type_flags.c` | `data_020cd26c` | 20 / 4 | `0x020cd26c` / `0x020cd24c` / `0x020cd288` |

- `GameContext::getLanguage` (`src/data/s3_Context.cpp:469`) indexes ten signed
  KMSG columns by `gRegionLanguage`. The first nine region/language meanings
  follow the filename array `data_0211abfc.zeldatRegion`; the last entry is `-1`.
- `toFullwidth` (`src/data/s5_Text.cpp:143`) indexes 95 unsigned Unicode
  halfwords for ASCII 32–126. Ordinary entries use the fullwidth Unicode offset;
  space becomes `U+3000`, double quote `U+201D`, apostrophe `U+2019`, and backtick
  `U+2018`. The following `U+FFE5` halfword is outside this consumer's range and
  its original use remains unknown. Four final zero bytes are represented
  explicitly. All 196 bytes are preserved; consumer evidence explains 190, and
  all six tail bytes remain outside the understood total.
- `func_02017f9c` (`src/carve/g_02016440.cpp:2153`) indexes five unsigned flag
  words by the boot-information halfword read at `0x02fffc40` by
  `func_020197d8`. `OS_GetConsoleType` ORs the selected contribution into
  `0x01800004`. Enum names state the established bit positions without assigning
  undocumented product names.

`build/data-semantic/check_objects.py` compiles each source once per region using
`verify_matches.VERSION`, `verify_matches.flags_for` and
`codegen_matrix.source_include_flags`. It requires one exact global `STT_OBJECT`
symbol, its declared size, a nonexecutable initialized section containing exactly
that extent, and no `REL` or `RELA` records affecting that section. Every byte is
compared directly to the ROM at the matching regional model symbol; no words are
masked or address-translated. All nine checks returned `MATCH`.

`python3 tools/verify_data.py` independently passes the same nine claims. Its
`claim_extent` check additionally rejects original ROM relocations and ambiguous
modeled ownership; compiled `REL`/`RELA` records overlapping a symbol also fail.
`python3 tools/test_verify_data.py` passes the byte, extent, symbol, relocation and
ownership negative regressions. The tracked `tools/semantic_data.tsv` retains
256 compared bytes and 250 understood bytes per region.

Reproduce the local alignment probe with `python3 build/data-semantic/check_objects.py`. The ignored
`build/data-semantic/object_checks.json` records compiler flags, object paths,
section alignment, regional addresses and payload hashes. These local object
checks do not substitute for the integrated layout proof.


This batch changes the initialized-data accounting to 67 owners per region:
36 tracked C/C++ owners contain 2,724 bytes (2,318 reviewed understood bytes and
406 unclear bytes); 31 generated ADS owners contain 384,380 bytes in PAL/USA and
384,544 bytes in JPN. The reviewed lower bound is approximately 0.60% of modeled
initialized data. See [DATA_CARVE.md](DATA_CARVE.md) for scope and dispositions.

**Passed:** 18/18 isolated regional `link-src` checks for the three C owners and
three residual ADS owners. `build/data-semantic/isolated-links/results.json` and
the individual logs record zero image-byte differences in PAL/USA/JPN.

**Passed integration gates:** full CI and fresh tracked-copy CI both passed
16/16, including three-region verification, source links, function/data claims
and byte-identical whole-ROM rebuilds. Logs: `build/task-logs/semantic-batch4-ci.log`
and `build/task-logs/fresh-tracked-batch4-ci.log`. The fresh copy supplied only
tracked files, tool executables and original ROMs; `make assets` regenerated
all ignored outputs.
