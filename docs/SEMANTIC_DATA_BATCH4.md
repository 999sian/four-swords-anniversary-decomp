# Fourth semantic initialized-data batch

Four integrated C sources in `src/data/` interpret **1,932 initialized ARM9 .data bytes per region**, across four final STT_OBJECT claims. All **12/12** pinned PAL/USA/JPN final object comparisons pass with unmasked bytes and no model or ELF outgoing relocations. None has a withheld semantic tail or padding byte. Final object proofs use the pinned compiler. Regional integration evidence is listed below.

The four C extents and five residual ADS extents replace the prior console residual owner. Regional integration passes. Main and fresh-copy CI each pass 16/16.

## Exact extents

| Source / base symbol | Bytes | PAL start..end | USA start..end | JPN start..end |
|---|---:|---|---|---|
| actor_sine_q8.c / data_020d7e58 | 640 | 020d7e58..020d80d8 | 020d7e38..020d80b8 | 020d7e74..020d80f4 |
| actor_speed_directions.c / En_speedTable | 8 | 020db84c..020db854 | 020db82c..020db834 | 020db868..020db870 |
| kind84_tile_patches.c / one ordered six-field object | 576 | 020db920..020dbb60 | 020db900..020dbb40 | 020db93c..020dbb7c |
| object_vram_resource_variants.c / data_020dd1f0 | 708 | 020dd1f0..020dd4b4 | 020dd1d0..020dd494 | 020dd20c..020dd4d0 |

The six tile bases are `data_020db920`, `data_020db980`, `data_020db9e0`, `data_020dba40`, `data_020dbaa0`, `data_020dbb00`; each branch table is 96 bytes. The final source uses one 576-byte typed struct object at data_020db920; the remaining five bases are explicit field aliases. The compiler emits one four-byte-aligned .data section with symbol offset zero and no padding. See the integration correction below for why six independent globals were replaced.

## Actor Q8 sine table: 640 understood bytes

The source is a signed `short[320]` with samples

```
trunc_toward_zero(256 * sin(2*pi*i/256)), 0 <= i < 320
```

Its first cycle has axes `(0, 256, 0, -256)` at indices `(0, 64, 128, 192)`. The last 64 samples repeat the first quarter-cycle, and the second half of the cycle is the negation of the first. PAL, USA and JPN contain the same 640-byte payload. Source literals are formula-derived; runtime use has no floating point.

**Consumer-derived extent:** `F_02036064` (`src/regions/a13_p4.cpp:117`) masks the incremented actor angle to eight bits, signed-loads table[angle], then signed-loads table[angle+0x40] without another wrap. `F_020360c0` (`:162`) does the same from an actor byte. The highest legal index is therefore 255+64=319, proving **320 signed halfwords / 640 bytes** independently of the next symbol. Both multiply by a radius and shift right eight bits to update actor X/Y. `Actor_TickS` (`src/regions/a16.cpp:1780`) and `func_0202b828` (`src/regions/regiona26_b.cpp:920`) independently use signed Q8 components for map and polygon coordinates.

There are exactly **29 incoming references per region**, all recorded with physical source owner and containing function in `candidates.json`. Two existing interior symbols are mathematical aliases:

- `data_020d7ed8 = data_020d7e58 + 0x80`: cosine base (64 halfwords).
- `data_020d7f58 = data_020d7e58 + 0x100`: negative half-cycle base (128 halfwords).

`func_0202b828` reads via the first alias, and `F_02034124` / `func_02060450` use the second. Preserve both through the same regional absolute LCF mechanism used by the SDK sin/cos table. No relocation entries need removal. Do not introduce LCF comments; the ADS linker treats these as symbol text.

The old `w3_data.tsv` partition into `64 + 64 + 192` halfwords and old consumer declaration `data_020d7e58[64]` describe label slices, not the real table extent. The new semantic source replaces the entire 320-sample object.

## Object-VRAM resource variants: 708 understood bytes

`ResourceIdVariants[59]` is a twelve-byte struct:

```
u16 originalId;
u16 idForSelector1, idForSelector2, idForSelector3,
    idForSelector4, idForSelector5;
```

**Consumer-derived count and fields:** `func_02080ed4` (`src/carve/g_02080560.cpp:802`) loads this base and passes **0x3b=59** records to `func_02029ab8` before obtaining data by the result ID and uploading to `0x06400000 + slot*512`. `func_02029ab8` (`src/regions/s1_drv.cpp:2001`) loops exactly over the supplied record count with stride **0x0c**, compares the input ID with the signed-loaded original ID, and reads the halfword at +2/+4/+6/+8/+10 for selector 1/2/3/4/5 from global state byte +0x8e. For selector 0 or no matching record it preserves the input ID. Thus **59*12=708**, with all six fields explained by instructions.

The selector's human-facing name is not established here. The source uses the exact numeric selector meaning and identifies each entry as a resource ID; no guessed language, region or game-mode name is claimed. Individual resource contents remain assets, while every stored value's role in this lookup is established. One incoming base reference per region, no interior labels, no outgoing relocs. The existing end symbol `data_020dd4b4` follows immediately.

## Kind 0x84 tile patches: 576 understood bytes

Each of six tables is `Kind84TilePatch[2][4]`, where a patch contains **six u16 tile IDs**. Dimension order is `[neighborBlocked][direction]`.

**Consumer-derived extent:** `En_spawnKind84` (`src/regions/a8_actor.cpp:1450`) calls `func_02061dc4`, which returns only 0 or 1 (`src/regions/regiona25e.cpp:78`), multiplies that result by **24**, and stores it in actor byte +0x0b. `En_kind84_1` and `En_kind84_2` (`a8_actor.cpp:1484,1519`) compute **neighborBlocked*24 + (subtype&3)*6** as a halfword index. `En_patch6` (`:1562`) reads offsets 0,2,4,6,8,10 and makes six tile writes. Maximum index =24+3*6+5=47, therefore **48 halfwords / 96 bytes** in each table.

All branch-selected arrays have the same explicit access pattern and region-identical values. The arrays distinguish stage 1/2, the global state byte +1 equaling 1 versus other values, and the subtype's bit 2 for stage 2. Names are exactly these observed branch predicates rather than guesses about the animation's appearance.

| Base | Selection |
|---|---|
| 020db920 | stage2, global+1==1, subtype bit2 clear |
| 020db980 | stage2, global+1!=1, subtype bit2 set |
| 020db9e0 | stage1, global+1!=1 |
| 020dba40 | stage2, global+1!=1, subtype bit2 clear |
| 020dbaa0 | stage1, global+1==1 |
| 020dbb00 | stage2, global+1==1, subtype bit2 set |

`En_patch6` supplies cell offsets for direction 0/1/2/3 respectively:

```
0: -65 -64 -63  -1   0   1
1: -64 -63   0   1  64  65
2:  -1   0   1  63  64  65
3: -65 -64  -1   0  63  64
```

Each slot is paired with an explicit 0x4000/0x8000 flag and sent to `func_02021c28`. Thus the six values are tile IDs in consumer slot order, with rotation handled by the consumer. The new source preserves that order exactly. The three Other-selector tables repeat the same rows across blocked/unblocked states; those duplicates are genuine initialized data and reachable indexing cases. Exactly one incoming base reference per object per region; five internal field labels retained through explicit aliases and no outgoing relocs. Adjacent `data_020dbb60` remains generated.

## Direction probes: 8 understood bytes

`ActorDirectionProbe[4]` holds signed byte pairs `(0,-16), (16,0), (0,16), (-16,0)`. `En_speedIndex` (`src/regions/a8_actor.cpp:1402`) computes a pair index masked by **6**, signed-loads both bytes, and passes the pair to `L_02083d18` while cycling directions in steps of two bytes. Maximum offset is 6+1=7, proving eight bytes independently of the next symbol. One incoming reference per region; no interior labels/outgoing relocations. Adjacent `data_020db854` remains generated.

## Integrated ownership

All four intervals currently belong to `src/carve_data/auto_data_00_after_console.s`. Split the owner around the four exact C extents while retaining every gap as generated ADS; existing region-common symbol names support all eight boundaries. Preserve all original base names. Add the two sine interior aliases and five ordered kind84 field aliases described above and remove their generated aliases from the carved ADS range.

`prepare_candidates.py` creates the ignored sources, using the mathematical sine formula and interpreted ROM records. It is a scouting helper, not a new tracked generator/framework. `prove_candidates.py` compiles the sources directly with existing pinned helpers, requires exact STT_OBJECT sizes/types/bytes, validates the full regional payloads and outgoing relocation absence, and writes `object_checks.json`. `collect_evidence.py` writes `candidates.json`, including 111 incoming-reference records across all regions, exact owner extents, labels and payload SHA256 values.

The shared model, aliases and twelve total data claims are integrated. All regional models and residual ADS sources were regenerated without changing relocation metadata. Main and fresh-copy CI each pass 16/16, including all regional links, claims and byte-identical ROM rebuilds.


## Integration correction: fixed ordering, same 1,932 bytes

The first integrated gate proved 51/51 strict claims and five PAL swaps, then kind84 failed 104 bytes (96 data, 8 actor code). Six independent global initializers compiled into six identically named `.data` sections in the order baa0,ba40,b9e0,b980,b920,bb00. The linker concatenated these sections and changed four table addresses. Per-object 27/27 exact matches established each payload but did not establish linked order.

The final source uses one 576-byte `Kind84TilePatchTables` container with six named `[2][4]` patch fields. Five explicit interior aliases preserve the table addresses at base+96,+192,+288,+384,+480. One 576-byte claim replaces six 96-byte claims; the four-source batch still interprets 1,932 bytes per region. Final direct proof: 12/12 objects exact, zero outgoing ELF/model relocations. Scratch container links: 3/3 byte-identical and 21/21 base/interior/end addresses exact. Full integrated 27-swap gates are recorded separately after regeneration.

## Current initialized-data accounting

There are 81 initialized owners: 45 C/C++ (22,388 bytes, including 21,982 reviewed
and 406 unclear) and 36 generated ADS (364,716 PAL/USA,364,880 JPN). The reviewed
lower bound is approximately 5.68%. Twelve explicit relocation-free claims compare
19,920 bytes per region, including19,914 newly reviewed bytes. The six-byte
fullwidth tail remains withheld. Refreshed inventory: `build/data-audit7/inventory.json`
and `units.tsv`.

Final integration evidence: `build/data-next4/integration-model-review.json`,
`integrated_claims.json`, `isolated-links/results.json`, `integration-review.json`.
All 27 isolated regional source swaps pass byte-identically, together with
810/810 linked base/interior/boundary address checks under the Make lock. The
complete strict initialized-data ledger passes 36/36 claims. Main and fresh-copy CI each pass 16/16. Logs:
`build/task-logs/semantic-batch7-ci.log` and
`build/task-logs/fresh-tracked-batch7-ci.log`. The fresh copy regenerates ignored
assets, and all 2,344 final tracked files agree.
