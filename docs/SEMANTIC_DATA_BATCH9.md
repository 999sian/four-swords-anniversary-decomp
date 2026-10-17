# Ninth semantic initialized-data batch: balance deductions and provider OBJ text

This batch reconstructs **424 interpreted initialized bytes per region** in two writable C objects: an eight-byte random balance-loss lookup and eight 52-byte provider OBJ text descriptors. Every credited byte has consumer-supported meaning and an explicit consumer-derived extent. The surrounding generated residuals receive no new semantic credit.

| Object | Symbol | Bytes | PAL range | USA range | JPN range |
|---|---|---:|---|---|---|
| `random_balance_loss_amounts.c` | `data_02117ba0` | 8 | 0x02117ba0..0x02117ba8 | 0x02117b80..0x02117b88 | 0x02117c60..0x02117c68 |
| `provider_obj_text_display_records.c` | `data_02126440` | 416 | 0x02126440..0x021265e0 | 0x02126420..0x021265c0 | 0x02126500..0x021266a0 |

## Eight balance deduction amounts

`src/data/random_balance_loss_amounts.c` expresses `unsigned char gRandomBalanceLossAmounts[8]`, with the original linker name `data_02117ba0`, initialized to `{5, 5, 20, 50, 20, 5, 1, 5}`.

`func_0207e220` (`src/carve/g_0207e0b4.cpp:140`) calls `Rand32`, masks its result with 7, loads one byte from the lookup, and passes that amount in r1 to `func_020503d0`. Its r0 is the target actor's player slot; r2 is a five-bit direction selector. The explicit three-bit index establishes all eight one-byte entries independently of the next label. Repeated values preserve selector multiplicities; no assumption about random-number uniformity or original gameplay enum names is needed.

`func_020503d0` (`src/regions/w5_f3_tail.cpp:18`) checks the selected magnitude against the per-player balance at `data_0212c7d4`, selects an amount-specific spawned effect, negates the magnitude and calls `Msg_ShakeHp`. `Msg_ShakeHp` (`src/regions/regiona23.cpp:117`) applies that signed delta to the same balances, clamps the result and updates the message counters. This establishes deduction magnitudes rather than unidentified effect identifiers.

One original incoming `load` reference per region comes from `func_0207e220`'s literal pool at 0x0207e514. There are no outgoing model or ELF data relocations, interior labels or new aliases. The existing `data_02117ba8` label is the consumer-derived end.

## Eight provider OBJ text records

`src/data/provider_obj_text_display_records.c` defines one `ProviderObjTextDisplayRecord[8]`, with original linker name `data_02126440`. A compile-time size check requires a 52-byte record. The initialized table contains no padding or unidentified members.

`Cls_0212640c_vf03` (`src/state/s16_b3.cpp:1600`) submits shared descriptor `data_021265e0` to `func_020a2b14`. The descriptor's initialized word at +0x44c explicitly supplies count **8**, and its relocated pointer at +0x450 names this array. `func_020a2b14` (`src/carve/g_020a2380.cpp:719`) reads the count and initializes indices 0..7 through `func_020a2f1c`; that function reads records with explicit stride **52**. Thus the full 8*52 extent follows from an active consumer and initialized count. Its end happens to coincide with the descriptor's existing base.

Requests 9000..9007 are paired provider text requests. `Cls_0212640c_vf07` (`s16_b3.cpp:1546`) and `func_020b108c` select one of four active records and supply UTF-16 text: even requests select a 12-character field, odd requests a six-character label through a clamped player slot. Numeric request identities are preserved without invented original enum names.

| Offset | C field | Consumer-supported role |
|---|---|---|
| 00 | `int requestId` | Provider text request 9000..9007 |
| 04 | `int displayKind` | 14 selects sub-engine OBJ |
| 08 | `void* characterPixels` | Null selects hardware OBJ character memory |
| 0c | `unsigned int characterTileIndex` | Character index converted to a byte offset according to OBJ mapping mode |
| 10 | `int screenPixelX` | OAM screen X in pixels |
| 14 | `int screenPixelY` | OAM screen Y in pixels |
| 18 | `int canvasTilesWide` | Canvas width in eight-pixel tiles |
| 1c | `int canvasTilesHigh` | Canvas height in eight-pixel tiles |
| 20 | `unsigned int paletteBank` | OBJ attribute2 bits 12..15; initialized 6 |
| 24 | `short textOffsetX` | Signed pixel text bearing; initialized 2 |
| 26 | `short textOffsetY` | Signed pixel text bearing; initialized 2 |
| 28 | `unsigned int objectPriority` | OBJ attribute2 bits 10..11; initialized 1 |
| 2c | `unsigned int oamEntryBase` | First eight-byte OAM entry index |
| 30 | `unsigned int color256` | Nonzero selects 256 colors; initialized zero selects 4bpp |

The shared descriptor format has branch-specific interpretations. `func_020a2f1c` (`g_020a2380.cpp:940`) passes +0x28/+0x2c/+0x30 to the kind14 OBJ path as **priority, OAM entry base and color-depth flag**. These differ from the previously recovered BG record's object offsets and priority. The new type names the OBJ meanings explicitly.

`func_020a4cc4` (`src/carve/g_020a4a80.cpp:242`) selects sub-engine registers 0x04001000, character memory 0x06600000 and OAM 0x07000400. It derives character stride from OBJ mapping bits, chooses four-bit/eight-bit canvas depth, and initializes the tile canvas through `NNS_G2dCharCanvasInitForOBJ1D` or `func_020c5fcc`. It stores positions, dimensions, priority, entry index and palette in the runtime display item.

`func_020a5740` (`g_020a4a80.cpp:967`) selects OAM destination `oamBase+entryIndex*8`, invokes the SDK arrangers `func_020c6250`/`func_020c6550` with dimensions, pixel positions and character index, and writes attribute2 palette bits12..15 and priority bits10..11. The SDK arrangers encode pixel X/Y. The shared formatter copies the two signed bearings to the runtime text pen. All eight character-pixel initializers are null; all color-depth flags select 4bpp. Even requests use 12x2 tile canvases, odd requests 10x2.

Exactly one original incoming reference per region is the descriptor+0x450 pointer: PAL 0x02126a30, USA 0x02126a10, JPN 0x02126af0. Its preceding word retains count8. There are zero outgoing model or ELF data relocations, interior modeled labels or new aliases.

## Frozen and installed object proofs

The independent frozen scouts in `build/data-next9` and `build/data-next10` each passed **3/3 exact unmasked regional objects**. Their source and consumer/model guards were revalidated before installation. The installed sources retain those frozen hashes:

- Balance lookup: `72ee6f45a7afb195fd3042e17213802fc3a14e25530b4f4c531445361ad771d2`.
- OBJ descriptors: `7972284f348a2379f55b28f87741392c0da1630d3979d9e75ae81b9cd887fa23`.

`python3 build/data-next11/prove_installed.py` independently passes **6/6 installed object proofs**, compiling the actual tracked paths with pinned flags and regional includes. Each object is global `STT_OBJECT`, offset zero, with exact symbol and `.data` sizes, alignment1 for the lookup and alignment4 for descriptors, and zero ELF data relocations. The strict verifier compares all bytes directly with the regional ROM, without masking. The regional payload hashes agree:

- Eight bytes: `cb0e0da01e1c8e154c286e1a363efba8f14ecfec386907a4cc38e87b7d081c91`.
- 416 bytes: `da6325f2ca576a566ba3086ce8bbd6cb2870ece0395ffa5b95d11233235f14e5`.

## Ownership and metadata preservation

The exact three-way splits are installed from `build/data-next11/ownership_edits.tsv`:

| Original ADS owner | Retained leading bytes | New C bytes | New trailing ADS owner | Trailing bytes |
|---|---:|---:|---|---:|
| `auto_data_16.s` | 16 | 8 | `auto_data_16_after_random_loss.s` | 28 |
| `auto_data_26_after_name_entries.s` | 116 | 416 | `auto_data_26_after_provider_obj_text.s` | 2,216 |

`tools/region_port.py` regenerates USA/JPN from PAL ownership; `make assets` regenerates the residuals under the existing Make lock. Every boundary name already existed. No symbols, relocations or LCF aliases are added or corrected. Complete original symbol, relocation and LCF alias files retain their pre-integration hashes in every region, and each initialized-data partition remains contiguous.

Two strict claims credit **8/8** and **416/416** reviewed bytes. Initialized ownership becomes **92 units: 51 C/C++ and 41 generated ADS**. C/C++ owns 28,184 initialized bytes, with 27,778 reviewed and 406 unclear. Generated initialized data remains 358,920 bytes in PAL/USA and 359,084 in JPN. Generated residuals remain unfinished semantic work.

## Integrated gates

Focused gates pass **6/6 installed object proofs**, **54/54 strict current regional data claims**, **18/18 byte-identical isolated regional source links** and **3,132/3,132 exact linked symbol-address checks**. Each of the six changed owners is swapped independently in PAL/USA/JPN. Links and their immediate ELF-symbol/ARM9-binary inspections execute in the same Make process under its built-in checkout lock. Pointer words are inspected in the linked ARM9 binary because MWLD's ELF section does not contain that external payload.

Every link checks all current strict bases and the new boundaries, earlier semantic boundaries/interiors and 132 retained resource-record head aliases. It checks 133 prior resource-table pointers, three prior incoming code references, thirteen prior null words, both new incoming references and the explicit OBJ descriptor count. Across 18 links these yield **2,394 outgoing pointer checks**, **90 incoming reference checks** (36 for the new objects), **234 prior null-word checks**, **2,376 retained record-head address checks** and **18 descriptor count checks**. Original metadata contains six unique new incoming references across regions; there are zero new outgoing relocations or aliases.

All **167 generated manifest fingerprints** match. Only the existing `auto_data_16.s` and `auto_data_26_after_name_entries.s` fingerprints change; the two trailing residuals add two fingerprints. The current 18 strict claims compare 25,716 bytes and credit 25,710 reviewed claim bytes per region; the pre-existing six-byte distinction remains unchanged.

Evidence: `build/data-next11/{installed-source.json,installed_object_checks.json,installed_object_proof.log,integration-review.json,integration-model-review.json,integrated_claims.json,generated_hashes_review.json}` and `isolated-links/results.json`. Original scout evidence remains in `build/data-next9` and `build/data-next10`. Models and sources were released immediately after focused gates passed; main and fresh tracked-copy CI remain separate.
