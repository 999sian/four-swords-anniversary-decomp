> Historical work map archived 2026-10-03. Its counts and remaining-work notes are stale; see [README](../../README.md) and `python3 tools/coverage_report.py` for current measurements.

# Remaining work map

Generated from `dsd/arm9/symbols.txt` (which functions exist), `dsd/arm9/delinks.txt` (which
translation unit already owns an address) and the `MATCH` rows of `docs/decomp/*.tsv` (which
functions are already proven to recompile).

    python3 tools/cluster.py <LO> <HI>          # one cluster: table + disassembly

## Headline

| region | functions | note |
|---|---|---|
| whole ARM9 | 5391 | every function entry dsd found (5394 was an older count) |
| **self-contained entries** | **5230** | **the real denominator** — see below |
| entries with a split/boundary defect | 161 | cannot be matched by any C under the current boundaries |
| SDK + middleware | ~1194 | SDK `0x02004800`-`0x02020F68`, CARD `0x020A3798`-`0x020A8158`, NNS `0x020BF184`-`0x020C7018`; 213 proven byte-identical to pret sources |
| game code | 3680 | `0x02020FBC`-`0x020A3798` and `0x020A8160`-`0x020B4E60` |
| game code done | 1301 | carved into a unit, or already claimed and verified |
| **game code remaining** | **2379** | **524,790 bytes, in 208 contiguous clusters** |

`make verify` links the carved units *plus* the uncarved remainder and reproduces the ROM
byte-identically, so the remaining clusters are an accounting of what is not yet written as source,
not a broken build.

## The `.data` section is 99.4 % unclaimed

| region | bytes | carved into a unit |
|---|---|---|
| `.data` `0x020C8DE0`-`0x02127600` | 387,104 | **2,192 (0.6 %)** |

Sixteen units have a `.data` slice, and the largest is 540 bytes; the other 384,912 bytes are
carried as gap filler by the linker. For a decomp this matters more than the function count
suggests, for one specific reason: **switch jump tables**. A function that dispatches through
`ldr pc, [pc, rN, lsl#2]` cannot be matched from source alone — the table has to exist in the
translation unit as a C array, or the literal pool differs. Several unmatched functions are
probably blocked on exactly this, so converting the tables the *code* references is higher leverage
than its byte count suggests.

The rest of `.data` splits into: the m2d RTTI/vtable/class-name pool `0x02126A38`-`0x021271C0`
(indivisible — typeinfo and its vtable are 4 bytes apart, so no single m2d file emits all of it),
string tables, and the game's content (KMSG messages, screen maps, gfx sets), whose formats are
already decoded in `docs/DATA_FORMATS.md`.

## 178 of dsd's entries are not self-contained, and 82 % of them are in one band

`tools/inventory_sweep.py` walks each entry's **control-flow graph** from its entry point (a linear
byte sweep decodes literal pools as instructions and reports thousands of phantoms) and classifies it.
`--selftest` validates it against three functions already verified byte-exact, all of which report
clean.

| class | arm | thumb | total |
|---|---|---|---|
| **clean / self-contained** | 5190 | 118 | **5147** |
| `branch_out` — a CFG-reachable branch lands outside the entry | 24 | 70 | 94 |
| `no_prolog` — not a plausible entry (Thumb only) | 0 | 83 | 83 |
| `unsaved_cs` — Thumb touching r4-r11 it never pushes | 0 | 96 | 96 |
| `epilogue_tail` — a 4-byte entry sitting exactly at the previous entry's end | 159 | 3 | 162 |

`epilogue_tail` is the class worth knowing about, because it is **silent and it inflates coverage**.
One corpus held 109 such rows — 7.6 % of its claims — every one of them byte-exact and every one of
them false, because the "function" is the preceding entry's trailing `bx lr`. It needs no decoding to
detect: **if 4-byte entries come in a consecutive run they are splits, not functions**, and this image
has a run of 100. Anywhere a tool walks dsd entries linearly it will pick these up.

```sh
python3 tools/inventory_sweep.py --selftest   # validates against 3 verified functions
python3 tools/inventory_sweep.py --list       # writes docs/decomp/dsd_inventory_defects.tsv
```

**Three corrections were needed to get these numbers, all found by agents checking the list against
their own verified results** — which is the reason to distrust any single-pass classifier:

1. The CFG walk originally had no case for `pop {..,pc}`, so it ran straight through the epilogue
   into the literal pool — and mwcc's divide-by-3 constant `0xaaaaaaab` decodes as `bge` with a ~1 GB
   displacement. Every `%3`/`%6` dispatcher looked like it branched out of range. That alone was 10
   false `branch_out` entries.
2. `unsaved_cs` was first computed with a hand-rolled Thumb decoder that used one formula for the
   whole `0x46`–`0x4F` range — which is three different encodings, not one. It reported 4 where the
   true figure is 96. It is now read from `objdump -Mforce-thumb`, which costs about a second for the
   178 Thumb entries and removes a whole class of hand-decode bugs — the same reason the CFG walk beat
   the linear sweep.
3. `objdump -d` on a raw binary produces *nothing* (the section is not marked executable); `-D` is
   required. Getting that wrong made `unsaved_cs` read as 0, which was as wrong as the original 4.

**So: 8 of the 178 listed entries carry a verified `MATCH` row** — they are false positives, listed
for completeness rather than removed:

    0x0200de08 0x0200de28 0x0200de4c 0x0200de64 0x0200de84 0x0200dea0 0x0200dec0 0x02012ad0

**Being on the list is therefore a reason to check, not a reason to skip.** A `0/N` result on a listed
address is *probably* a category error, but confirm before discarding a claim: `inventory_sweep.py` and
`verify_matches.py` are independent, so a row can be listed and still be byte-exact. The denominator
to quote is **5308**, and even that is a lower bound on the damage in one direction and an upper bound
in the other — a split that happens to be internally self-consistent is not detectable by these tests.

**145 of the 178 (82 %) are in the single band `0x02080000`-`0x0208BFFF`.** Every other band runs
0.0-0.8 %. Three independent detectors converging on one contiguous ~36 KB region is the signature of
a single systematic failure rather than scattered noise, which is why a dsd re-split is the right fix
and a curated list is not: a list freezes the defect.

**dsd also *undercounts* in that band**, so effort estimates are wrong in both directions there. In
`0x02083000`-`0x02085b70` there are **165 real function starts** (dsd entries plus Ghidra's internal
labels) against dsd's 55, and 21 of those 55 are *lumpy* — each swallowing internal functions that
start inside it, with `0x02083c44` (0x248B) alone holding 21.

## A second "unmatchable" class: the compiler, not the boundaries

Separate from the 178 dsd defects, and worth not conflating with them. Some ROM functions have **no
C spelling on this toolchain** — not "not found yet", but unreachable, because mwcc will not emit the
required shape.

The confirmed instance is a family of ten 12-byte bodies of the form:

```asm
ldrb r1, [r0,#0x94]
cmp  r1, #0
bx   lr
```

That returns the raw byte in `r1` with no `moveq` pair. Probed exhaustively under
mwccarm `dsi/1.2p1 -O4,p` — `bool`, `u8`, `s8`, `u16`, `int`, `long`; one and two parameters; `static`,
`virtual`, `inline`; the argument masked in place versus copied — and **every** spelling produces
either the 8-byte `ldrb r0; bx lr` or the 20-byte `ldrb; cmp; moveq; moveq; bx`. Nothing produces 12
bytes.

A second confirmed instance, in the same class and with the same shape -- ROM code that is
redundant-looking and that no C spelling reproduces. At `0x0207D0B4` (main mode 5, `src/mm5/f_leaf.cpp`)
the ROM emits **both** `and r1,#1` and `and r1,#3` on the same value, i.e. `(x & 1) & 3`, where
every spelling folds to the single `and r1,#1`: `(x & 1u) & 3u`, the same as a separate statement,
a `u8` intermediate, a named mask constant, and the masks in the other order. The function is one
word short and is recorded as unmatched rather than open. What makes it a class member rather
than an accident is that the redundancy is *in the ROM* and no amount of source shaping recovers
it -- the same situation as the 12-byte `ldrb/cmp/bx lr` family above.

So there are now three distinct reasons a row can be unmatched, and they need different responses:

| reason | what to do |
|---|---|
| dsd split/boundary defect | fix the boundary, or re-materialise the inner entry point — `dsd_inventory_defects.tsv` |
| **no C spelling exists on this compiler** | record it and move on; more permutations cannot help |
| genuine codegen gap | the solved rules in `docs/CODegen.md` apply |

A row in the second category should say so explicitly. "Not yet found" and "provably unreachable"
look identical in a tsv and cost the next reader an hour.

## The clusters, largest first

Address ranges are `[lo, hi)`. "fn" is the function count, "B" the code bytes. Clusters are
contiguous runs of unclaimed functions; a function is *claimed* when a `docs/decomp/*.tsv` has a
`MATCH` row for its address.

| range | fn | B |
|---|---|---|
| `0x0209554c-0x02099f5c` | 25 | 18828 |
| `0x020783d8-0x0207bff8` | 33 | 15292 |
| `0x020a8198-0x020ab4c4` | 23 | 13020 |
| `0x020870c8-0x02089dd4` | 72 | 11252 |
| `0x0209e0c4-0x020a0dac` | 41 | 11224 |
| `0x02083000-0x02085b70` | 55 | 10952 |
| `0x0205069c-0x020531c8` | 33 | 10940 |
| `0x02070758-0x02073094` | 41 | 10120 |
| `0x020b25c0-0x020b4d68` | 18 | 10112 |
| `0x020539a4-0x0205614c` | 43 | 10032 |
| `0x02047490-0x020499c8` | 28 | 9448 |
| `0x02030a14-0x02032f90` | 36 | 9436 |
| `0x0206dc1c-0x02070194` | 45 | 9080 |
| `0x0204138c-0x0204370c` | 50 | 8968 |
| `0x02069740-0x0206ba64` | 34 | 8688 |
| `0x0205b67c-0x0205d874` | 44 | 8376 |
| `0x0204cb74-0x0204ebdc` | 32 | 8260 |
| `0x02062e14-0x02064e74` | 39 | 8096 |
| `0x02089e20-0x0208bcd8` | 31 | 7672 |
| `0x02022110-0x02023cc0` | 13 | 7088 |
| `0x0202be54-0x0202dad8` | 32 | 6984 |
| `0x02093a68-0x020954f0` | 15 | 6668 |
| `0x02026824-0x0202809c` | 35 | 6196 |
| `0x02045c20-0x02047414` | 31 | 5980 |
| `0x02076a50-0x020781e8` | 20 | 5904 |
| `0x0202903c-0x0202a78c` | 28 | 5868 |
| `0x020ab524-0x020acc2c` | 22 | 5816 |
| `0x02090c88-0x020922d0` | 23 | 5672 |
| `0x0207fb38-0x02081160` | 20 | 5600 |
| `0x02035658-0x02036c64` | 28 | 5588 |

The other 178 clusters are each smaller than 5.5 KB; regenerate the full list with the snippet in
`docs/WORKFLOW.md` rather than carrying a stale copy here.

## Why the big functions are the expensive ones

Matching is per function and verified byte-exact, so a 0x12f4-byte function is worth 6300 matched
bytes but can cost hours, while a 0x1c-byte stub is worth 28 bytes and costs minutes. The practical
order that has worked so far is: bulk-sweep the small stuff first (`tools/trivial_sweep.py` turned
1726 functions into verified code in one pass), then spend the remaining effort on the clusters that
hold real logic, because those are what make the decomp *readable* rather than merely complete.

## Regenerating

```python
import re
from pathlib import Path
txt = Path('dsd/arm9/delinks.txt').read_text()
units, cur = [], None
for line in txt.splitlines():
    m = re.match(r'^(src/\S+):$', line.strip())
    if m: cur = m[1]; continue
    m = re.search(r'\.text\s+start:(0x[0-9a-f]+)\s+end:(0x[0-9a-f]+)', line)
    if m and cur: units.append((cur, int(m[1], 16), int(m[2], 16)))
syms = []
for line in Path('dsd/arm9/symbols.txt').read_text().splitlines():
    m = re.match(r'(\S+) kind:function\((arm|thumb),size=(0x[0-9a-f]+)\) addr:(0x[0-9a-f]+)', line)
    if m: syms.append((int(m[4], 16), int(m[3], 16), m[1]))
claimed = set()
for tsv in Path('docs/decomp').glob('*.tsv'):
    for line in tsv.read_text().splitlines():
        f = line.split('\t')
        if f and f[0].startswith('0x') and len(f) > 4 and f[4] == 'MATCH':
            claimed.add(int(f[0], 16))
GAME = [(0x02020fbc, 0x020a3798), (0x020a8160, 0x020b4e60)]
todo = sorted(s for s in syms
              if any(lo <= s[0] < hi for lo, hi in GAME)
              and not any(u <= s[0] < e for _, u, e in units)
              and s[0] not in claimed)
runs = []
for s in todo:
    if runs and s[0] < runs[-1][1] + 0x40:
        runs[-1][1] = s[0] + max(s[1], 4); runs[-1][2] += 1; runs[-1][3] += s[1]
    else:
        runs.append([s[0], s[0] + max(s[1], 4), 1, s[1]])
for lo, hi, n, b in sorted(runs, key=lambda r: -r[3]):
    print(f'0x{lo:08x}-0x{hi:08x} {n:3d} fn {b:6d} B')
```

## The ARM9 text section ends at 0x020C8DCC

Measured, not assumed (R14, with a negative control on the same tool one page lower):

- the last `kind:function` symbol in `dsd/arm9/symbols.txt` is `0x020C8D20`, size 172, ending
  `0x020C8DCC`;
- `symbols.txt` continues to `0x02171E20`, but all 7594 symbols at or above `0x020D0000` are
  `kind:data`;
- an ARM opcode-density scan of `extract/arm9/arm9.bin` gives 23 % over `0x020C0000-0x020D0000`,
  **2 % over `0x020D0000-0x02100000`, and 0 % over `0x02100000-0x02171E20`**; the four boundary
  pages are 0/1024 each.

**So every unclaimed *function* lives in `0x02001000-0x020C8DCC`,** and the tail is rodata, tables
and bss. There is no interrupt vector table in this image's tail either - 0 % ARM density and no
branch targets throughout.

**`tools/unclaimed.py` will never surface anything in the tail,** because it is per-function. If the
data region is ever wanted that is a *data-slice* work unit with its own acceptance criterion, and
it should not be filed as an undecoded function.

## The remaining work splits in two, and the larger half is not new functions

Measured with `python3 tools/unclaimed.py` over the whole ARM9. Of the 2484 functions carrying no
MATCH row:

| | count | bytes |
|---|---|---|
| **genuinely unclaimed by anyone** | **1125** | 238 350 |
| **carry a peer's NEAR row** — unclosed prior work | **1359** | 357 540 |

**The second group is the larger one and it is not fresh ground.** A NEAR row means somebody wrote
the function, measured the residue, and named the cause. The action there is *promotion inside the
owning tsv* — re-derive the spelling until `unmasked_diff == 0` — not a second row in a new file.

This distinction was invisible until late: `unclaimed.py` filtered on `status == 'MATCH'` only, so a
function with a peer's NEAR row read as unowned. Two range owners built plans on that and found 126 of
168 and 264 of 205 addresses were already claimed as unclosed work. The tool now separates the two
and labels them in its own output.

Fresh ground by 64 KB region, largest first:

| region | fresh functions | bytes | also carry a NEAR row |
|---|---|---|---|
| 0x02010000-0x02020000 | 287 | 49 384 | 76 |
| 0x020A0000-0x020B0000 | 176 | 27 500 | 92 |
| 0x02080000-0x02090000 | 150 | 29 950 | 113 |
| 0x020C0000-0x020D0000 | 138 | 26 704 | 10 |

Note the last column is not uniform: some bands are dominated by unclosed prior work and others are
almost entirely fresh. **A range owner should read the split before planning, not after.**
