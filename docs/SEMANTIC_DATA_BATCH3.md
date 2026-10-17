# Third semantic initialized-data batch

Three static C objects represent 1,092 initialized bytes per region. All nine
final-source object checks match exactly without masking or address translation.
Model cuts, aliases and claims are integrated. Isolated regional source swaps
and main/fresh tracked-copy CI pass; see the evidence below.

| Source / global symbol | `.data` bytes / alignment | PAL extent | USA extent | JPN extent |
|---|---:|---|---|---|
| `src/data/sound_decibels.c` / `data_020cd280` | 256 / 2 | `0x020cd280..0x020cd380` | `0x020cd260..0x020cd360` | `0x020cd29c..0x020cd39c` |
| `src/data/sound_channel_amplitudes.c` / `data_020cd380` | 724 / 1 | `0x020cd380..0x020cd654` | `0x020cd360..0x020cd634` | `0x020cd39c..0x020cd670` |
| `src/data/texture_vram_pages.c` / `data_020cd1fc` | 112 / 2 | `0x020cd1fc..0x020cd26c` | `0x020cd1dc..0x020cd24c` | `0x020cd218..0x020cd288` |

Each object has one exact global `STT_OBJECT` at section offset zero and exactly
the declared initialized `.data` extent. There are no compiled ELF `REL`/`RELA`
records or outgoing original ROM relocations. All payload hashes are identical
across PAL, USA and JPN. Consumer-supported meaning credits all 1,092 bytes.

## Sound attenuation and channel amplitude

`sound_decibels.c` contains 128 signed halfword contributions for volume indices
0..127. Nonzero v maps to `round(200*log10(v/127))`, in tenths of a decibel;
zero maps to the named `-32768` mute sentinel. All entries agree with that
formula. The two physical consumers, `func_020bfb1c` and `func_020c1a7c` in
`src/carve/g_020be244.cpp`, sign-load volume/fade contributions, add them and
clamp the signed result. There are two recorded incoming references per region.

`sound_channel_amplitudes.c` contains 724 unsigned byte amplitudes.
`SND_CalcChannelVolume` at `0x0201ba08` in `src/carve/g_0201a948.cpp:1698`
clamps its input to -723..0, indexes `sVolumeTable[decibels+723]`, and combines
the amplitude with a divisor selector in bits 8..9. Its thresholds are
-240/-120/-60, establishing the indexed extent independently of nearby labels.
There is one recorded incoming reference per region. Preserve `sVolumeTable`
as an alias to `data_020cd380`.

The amplitudes reproduce `min(127,round(128*10^(db/200)*divisor))`, with divisors
16/4/2/1 for the four threshold ranges, except that original entries at
**-121, -61 and -1 use 126 instead of 127**. Those values are retained explicitly.
Their hardware-amplitude role is established; the original reason for these
rounding exceptions remains unknown. The following separate word valued **188**
is excluded: PAL `0x020cd654`, USA `0x020cd634`, JPN `0x020cd670`. No 728-byte
extent or semantic credit is claimed for this table.

## Compressed VRAM transfer descriptors

`texture_vram_pages.c` defines eight palette base pages followed by sixteen
six-byte records `{firstBasePage, secondBasePage, firstRunPages}`. Named enums
represent VRAM A..G physical addresses and 128/256KB spans in 4096-byte pages.
These are compressed addresses and lengths, with no runtime pointer fields.

`GX_BeginLoadTexPltt` (`func_02014738`) indexes the palette array by
`bankMask>>4` and expands its base with `<<12`; `GX_LoadTexPltt`
(`func_0201476c`) adds the caller's offset for DMA/CPU copy.
`GX_BeginLoadTex` (`func_020144cc`) indexes the texture records by the A/B/C/D
bank mask, stride 6, and expands all three halfwords with `<<12`.
`GX_LoadTex` (`func_02014528`) routes or splits a transfer at the first-run
boundary when the selected banks form two physical runs. These consumers live
in `src/carve/g_0201202c.cpp` and establish every field's role. There are four
recorded incoming references per region.

Preserve interior aliases `data_020cd20c`, `data_020cd20e` and `data_020cd210`
at byte offsets **16/18/20** from `data_020cd1fc`. They designate fields inside
one 112-byte object, not independent ownership boundaries. The palette E+G
entry retains its original zero value.

## Verification

The ignored `build/data-next3/prove_final_sources.py` compiles the final files
with `verify_matches.VERSION`, `flags_for` and existing regional include paths.
It uses `verify_data.data_symbol` and `compare_bytes` for whole-object unmasked
proof. `final_object_checks.json` records all nine `MATCH` results, source
hashes, flags, object paths, alignment and payload hashes. `candidates.json`
records exact regional references and source/function owners.

The tracked files contain compact static typed tables; no generator or new
framework is required. Their ignored exploratory audio generator used formulas
without reading ROM, and the independent object proof checked every byte.

The shared model, aliases and claims are integrated, and isolated regional
source swaps pass. Complete main and fresh-copy CI each pass 16/16, including
all regional links, claims and byte-identical ROM rebuilds. This batch does not
reclassify the six-byte fullwidth tail or other previously withheld bytes.

## Integrated ownership and proof

Root installed the three exact C extents and preserved the remaining ADS bytes.
The 724-byte amplitude end required explicit PAL boundary symbol
`data_020cd654`; regional mapping places it at USA `0x020cd634` and JPN
`0x020cd670`. No relocation records changed. The three VRAM field aliases remain
at offsets 16/18/20, and the existing `sVolumeTable` alias retains its address.
All three regional initialized-data partitions remain contiguous.

Independent integration review reports **12/12 byte-identical source swaps**,
**24/24 exact data claims**, and **96/96 linked address checks** under the same
Make lock as the swaps. The checks include all three new bases, `sVolumeTable`,
the three interior VRAM fields and the new excluded-word boundary. The existing
strict data verifier remains unchanged and rejects ROM/ELF relocations.
Evidence: `build/data-next3/isolated-links/results.json`, per-link logs/alias JSON,
`integrated_claims.json`, `integration-model-review.json`, `integration-review.json`.

There are now 73 initialized owners: 41 C/C++ (20,456 bytes, including 20,050
reviewed and 406 unclear) and 32 generated ADS (366,648 PAL/USA, 366,812 JPN).
The reviewed lower bound is approximately 5.18%. Complete main and fresh-copy
CI each pass 16/16. Logs: `build/task-logs/semantic-batch6-ci.log` and
`build/task-logs/fresh-tracked-batch6-ci.log`. The fresh copy regenerated ignored
assets from the supplied original ROMs and toolchain. Refreshed ownership
evidence: `build/data-audit6/inventory.json` and `units.tsv`.
