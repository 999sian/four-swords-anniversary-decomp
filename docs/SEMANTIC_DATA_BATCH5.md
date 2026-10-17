# Fifth semantic initialized-data batch: name-entry display descriptors

Source: `src/data/name_entry_display_records.c`, **3,692 understood initialized bytes per region** in one `NameEntryDisplayRecord[71]`, with every field interpreted. The explicit semantic claim covers every initialized field.

| Region | Start | Explicit 71*52 end | Previous generated owner |
|---|---|---|---|
| PAL | 02125560 | 021263cc | auto_data_26.s, 021250d8..02126e88 |
| USA | 02125540 | 021263ac | auto_data_26.s, 021250b8..02126e68 |
| JPN | 02125620 | 0212648c | auto_data_26.s, 02125198..02126f48 |

**Proof:** all three objects compile with pinned CodeWarrior flags through the existing helpers. Exact named global STT_OBJECT size=3692, initialized .data, symbol offset zero, alignment four, no ELF relocations. All three match the complete unmasked regional ROM payload. There are no original-model outgoing relocations anywhere in this extent. `object_checks.json` records compiled artifacts, flags, source and payload hashes.

- Payload SHA256: `ee13de2a2ff70b9ef43daa53eb0b6a3a706d295ec0e5ed882906b6479dfdf554`.
- Frozen source SHA256: `1290324dff28820821a9ec8ba146163bb0ee0f2c63bd9b0a625d75c4ca068606`.

## Explicit size and runtime role

`Cls_021250d8_vf00`, source `src/state/s16_b2.cpp:431`, sets `r0=0x34`, forms `base + index*0x34`, and iterates until `cmp index,#0x47`. Thus **71 records of 52 bytes**, independent of the next label. In each record it replaces the character-data pointer, tile index, canvas width and height. The initialized data must therefore remain writable. The source keeps a genuine `void*` field initialized to null; it does not store a raw numeric pointer.

`func_020ae72c` loops over entries 6..70 to center glyph bearings and then submits all 71 entries to `func_020a2df4`. `func_020a2b14` loads the shared descriptor referenced by `data_0212510c`, and `func_020a2f1c` (`src/carve/g_020a2380.cpp:940`) explicitly interprets each 52-byte record to configure the display item. `Cls_021250d8_vf07` (`s16_b2.cpp:413`) routes request IDs 9000..9005 to the six editable name slots, and later IDs to the current character-selection page. `Plate_Glyph` (`:712`) independently uses these same request IDs to resolve the glyph to measure. Every initialized request is the enum constant 9000 plus its record index; the compiled bytes match all 71 original requests.

## Every field

| Offset | Typed field | Physical interpretation |
|---|---|---|
| 00 | int requestId | Provider glyph request 9000..9070; dispatched by func_020a2f1c and Cls_021250d8_vf07 |
| 04 | int displayKind | 11 = sub-engine BG1. ListItem_Configure maps kind11 to 0x0400100a and the BG1 character base getter |
| 08 | void* characterPixels | Initially null; constructor sets tile-data buffer + tileIndex*32. Non-null source overrides hardware character base in ListItem_Configure |
| 0c | unsigned characterTileIndex | Initially zero; constructor replaces with 0x240+4*recordIndex. ListItem_Configure uses this as tile offset and stores it for screen mapping |
| 10 | int screenTileX | BG tilemap column in tiles; passed to row+0x30, used by func_020a55d0 / func_020a590c for screen-cell offset. PlateSize/SlotSize independently convert to pixels with *8 |
| 14 | int screenTileY | BG tilemap row in tiles, row+0x34; same independent uses |
| 18 | int canvasTilesWide | Width in tiles, passed to NNS_G2dCharCanvasInitForBG; original first six values12, remaining2; constructor replaces all with2 |
| 1c | int canvasTilesHigh | Height in tiles, passed to NNS_G2dCharCanvasInitForBG; original and runtime value2 |
| 20 | unsigned paletteBank | Palette bank15, stored at row+0x4c and passed to tilemap write functions, which encode palette<<12 |
| 24 | short textOffsetX | Signed pixel text bearing, copied to row+0x5c; later Plate_Measure adjusts centering |
| 26 | short textOffsetY | Signed pixel text bearing, copied to row+0x5e |
| 28 | int objectOffsetX | Zero OBJ pixel offset; copied by func_020a4f30 to row+0x50 and added to text pen X by func_020a5570 for OBJ kinds |
| 2c | int objectOffsetY | Zero OBJ pixel offset; copied to row+0x54 and added to pen Y by func_020a5570 |
| 30 | unsigned objectPriority | Zero OBJ priority; copied by func_020a4f3c to row+0x58, passed through func_020a5570 to func_020a49c4, which encodes it <<10 into OBJ attribute2 |

The zero OBJ fields are genuine fields of the shared descriptor format and have decoded consumers. All entries in this specific table are BG kind11, so those OBJ settings are retained defaults. No opaque packed copy or unidentified padding is credited. Two signed halfwords at 0x24/0x26 replace the former generic packed u32; the first six records contain {2,2}, others {0,0}.

`ListItem_Configure` is at `src/carve/g_020a4a80.cpp:118`; it calls `a5_20c5f1c` with the canvas width/height and derives color depth from the BG control register. The canvas initializer (`a5_20c5f1c` in `src/carve/g_020be244.cpp`) forwards those dimensions to NNSi_G2dCharCanvasInit. The BG screen writer (`func_020c6008` in the same unit) writes tile index | palette<<12 into the actual u16 screen cells. `func_020a49c4` at `src/carve/g_020a3a60.cpp:1333` provides the independent OBJ priority encoding.

## Incoming references and aliases

Exactly six incoming references per region are enumerated in `candidates.json`: five code references and one data pointer. No outgoing relocations are removed or rewritten.

- Existing `data_02125570` = base+0x10: screenTileX field base.
- Existing `data_02125574` = base+0x14: screenTileY field base.
- Existing absolute alias `g_rows` points to the base and must remain unchanged.
- The pointer at PAL0212555c / USA0212553c / JPN0212561c points to the candidate base from the preceding shared descriptor. It stays in the first residual ADS unit and resolves to the newly named C object at its unchanged address.

New LCF aliases, no comments:

```
PAL: data_02125570 = 0x02125570; data_02125574 = 0x02125574;
USA: data_02125570 = 0x02125550; data_02125574 = 0x02125554;
JPN: data_02125570 = 0x02125630; data_02125574 = 0x02125634;
```

The existing `src/carve_data/auto_data_26.s` is split into a retained leading range ending at data_02125560, new `src/data/name_entry_display_records.c` ending at data_021263cc, and new `src/carve_data/auto_data_26_after_name_entries.s` ending at existing data_02126e88. These boundary names exist in every regional model. One strict claim covers 3,692/3,692 understood bytes. The three-way partition is integrated into PAL and regenerated USA/JPN models; both field aliases and g_rows are preserved. The preceding pointer remains in the leading residual ADS range.

Direct object evidence: `python3 build/data-next5/prove_candidates.py` and ignored `object_checks.json`. Asset regeneration and integrated gates are recorded below; main and fresh-copy CI each pass16/16 in semantic batch eight.


## Integration and accounting

The source hash is guarded against the frozen candidate before installation and strict integration. Exact leading/C/trailing ownership extents are checked against `ownership_edits.tsv` in all three regions; all initialized-data ownership remains contiguous. The original outgoing relocation set is unchanged. Each isolated link and its base/interior/boundary/previous-alias/pointer inspection run in one Make process under the existing checkout-wide lock.

The cut increases initialized-data owners from 81 to 83 per region: 46 C/C++ owners cover 26,080 bytes, and 37 generated ADS owners cover 361,024 bytes in PAL/USA or 361,188 in JPN. The conservative reviewed lower bound is 25,674 bytes, with 406 unclear C/C++ bytes withheld. Across five data batches, 13 explicit claims compare 23,612 bytes and credit 23,606 reviewed bytes per region. This covers ARM9 modeled initialized data; generated matching ADS remains unfinished semantic work.

Final integrated gates pass **39/39 strict data claims**, **9/9 byte-identical regional source links**, **297/297 exact linked symbol addresses** and **9/9 preserved incoming-pointer checks**. All 163 generated manifest fingerprints pass after asset regeneration. Proof records: `build/data-next5/{integration-review.json,integration-model-review.json,integrated_claims.json,generated_hashes_review.json}` and `isolated-links/results.json`. The current meaning inventory is `build/data-audit8/{inventory.json,units.tsv}`. Main and fresh-copy CI each pass16/16 in semantic batch eight, with byte-identical regional whole-ROM rebuilds.
