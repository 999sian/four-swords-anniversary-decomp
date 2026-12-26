# SDK / C-runtime functions in the KQ9 ARM9

Written by the `SDK signatures` task. Everything below was produced with the repo's pinned
toolchain against `extract/arm9/arm9.bin`; the only files written are `docs/SDK_FUNCTIONS.md`,
`tools/sdk_sigs.py` and `dsd_sigtest/` (§16 records what happened to `dsd/`).
The original DSD model snapshots from this investigation are preserved under `tools/archive/dsd_sigtest/`. The command below creates a fresh local working copy at `dsd_sigtest/arm9/`; generated scratch files remain separate from canonical `dsd/`.

**Local inputs:** The historical signature YAMLs encode ARM9 instructions. Keep both
`dsd_sigtest/signatures/` and `dsd_sigtest/signatures_proposed/` private. The counts below
refer to archived research, not files supplied by a fresh checkout. The build uses the
symbol map, not the YAMLs. For signature experiments supply your own private snapshot
or generate signatures from your own ARM9 with `dsd sig new` as in §6 and §13.
Regeneration may differ in relocation lists; do not overwrite the original evidence.

## 1. Summary

| metric | value |
|---|---|
| signatures dsd ships (`dsd sig list`) | **2** (`FS_LoadOverlay`, `FS_UnloadOverlay`) — **0 of 8 variants match** this ROM |
| signature YAMLs in `dsd_sigtest/signatures/` | **458 files**, re-verified 2026-09-29: **457 MATCH, 1 stale** (`__dorounddecup`, see §16) |
| renames applied to `dsd/arm9/symbols.txt` (2026-09-29, §12.1) | **162** addresses renamed from a 168-row patch; 2 of the 154 originally proposed rows were **rejected on evidence**; 16 further rows were added from the new libnns byte proofs |
| functions **proven by byte match** vs pret NitroSDK 3.2 + libnns sources, `dsi/1.2p1` | **237** (213 NitroSDK + 24 libnns; 126 of the NitroSDK ones also under this repo's pinned flags) |
| second gate on every proof (call structure, §7.4) | 219/220 NitroSDK rows and 24/24 libnns rows also agree on *where* they call and on the callee's size; 1 known false positive, 8 callee-size drifts |
| functions identified in total (merged table) | **1219** — 237 proven-byte, 305 verified-sig, 677 inferred |
| ranges that are SDK, not game code | 3 blocks: `0x02004800–0x02020f68`, `0x020a3798–0x020a8158`, `0x020bf184–0x020c7018` (§9) |
| proposed new signature entries (not applied anywhere) | **765** YAMLs, of which **616** re-verify uniquely |
| `SVC`/`SWI` instructions in the whole analysed ARM9 | **0** (5392 functions, 206 449 instructions) |

Tiers used in the evidence table (§11):

* `proven-byte` — the function is byte-identical (after masking relocation words) to a *named*
  function in a public pret source compiled with this repo's pinned flags **or** with pret's own
  flag set (§7.1), **and** its call structure agrees with the ROM's (§7.4). The name comes from
  the reference source, not from us. Some proven names are `static` in the reference translation
  unit, so they exist only in that source, not in any linker symbol table.
* `verified-sig` — a signature snapshot from the earlier naming pass matches this address uniquely
  (re-implemented matcher, §5) and every relocation named in the signature resolves consistently.
  **This proves the bytes are ours; the name is inherited** (§6).
* `inferred-high/med/low` — name only, from the earlier analysis pass, with its own confidence.
  High ≈ exact reference-source resemblance or a register/string anchor; low ≈ shape/argument guess.

## 2. What was run

```bash
D="${DSD:-build/tools/ds-decomp/target/release-fast/dsd}"

# Create a fresh working copy; the archived config points its build output at dsd_sigtest/scratch.
mkdir -p dsd_sigtest/arm9
cp tools/archive/dsd_sigtest/arm9/config.yaml dsd_sigtest/arm9/config.yaml
cp dsd/arm9/{symbols,relocs,delinks}.txt dsd_sigtest/arm9/

$D sig list                                                   # -> FS_LoadOverlay, FS_UnloadOverlay
$D sig apply -c dsd_sigtest/arm9/config.yaml --all --dry      # both "[ERROR] No matching function found"
$D sig apply -c dsd_sigtest/arm9/config.yaml --all            # same; symbols.txt unchanged

python3 tools/sdk_sigs.py apply  --config dsd_sigtest/arm9/config.yaml \
        --yamls dsd_sigtest/signatures --log dsd_sigtest/apply.log
python3 tools/sdk_sigs.py verify --yamls dsd_sigtest/signatures --log dsd_sigtest/apply.log \
        --out dsd_sigtest/sdk_sigs_verify.tsv
python3 tools/sdk_sigs.py diff   --log dsd_sigtest/apply.log
python3 dsd_sigtest/proof_byte_match.py "arm9/lib/NitroSDK/src/*.c" > dsd_sigtest/proof_nitro_dsi12p1.txt
PROOF_FLAGS="-c -O4,p -sym on -gccext,on -proc arm946e -msgstyle gcc -gccinc -ipa file -fp soft \
  -lang c99 -Cpp_exceptions off -inline on,noauto -interworking -enum int -char signed -w off" \
  python3 dsd_sigtest/proof_byte_match.py "arm9/lib/NitroSDK/src/*.c" \
  > dsd_sigtest/proof_nitro_dsi12p1_pretflags.txt        # §7.1
python3 dsd_sigtest/io_scan.py

python3 tools/sdk_sigs.py table  --sig-tsv dsd_sigtest/sdk_sigs_verify.tsv \
        --proofs dsd_sigtest/proof_nitro_dsi12p1.txt \
        --proofs dsd_sigtest/proof_nitro_dsi12p1_pretflags.txt \
        --analysis /tmp/sdk/out --out dsd_sigtest/sdk_functions.tsv --inject docs/SDK_FUNCTIONS.md
```

(`--inject` fills the evidence-table marker in this file with the generated table; the
`--analysis` directory is the earlier naming pass's scratch TSVs, mirrored in
`dsd_sigtest/sdk_functions.tsv`.)

The follow-up round (2026-09-29) added these, in this order:

```bash
# 1. libnns byte proofs (§7.3)
cd /tmp/pd && PROOF_ROOT=/tmp/pd PROOF_FLAGS="<pret flags, §7.1>" PROOF_INC="<pret includes>" \
  python3 "$REPO/dsd_sigtest/proof_byte_match.py" "arm9/lib/libnns/src/*.c" \
  > "$REPO/dsd_sigtest/proof_libnns_pretflags.txt"

# 2. the name-fixes patch (§12.1) - dry first, then --write
python3 dsd_sigtest/apply_name_fixes.py --symbols dsd/arm9/symbols.txt
python3 dsd_sigtest/apply_name_fixes.py --symbols dsd/arm9/symbols.txt --write

# 3. re-verify the signature set against the renamed symbols (§5)
python3 tools/sdk_sigs.py verify --yamls dsd_sigtest/signatures --log dsd_sigtest/apply.log \
        --out dsd_sigtest/sdk_sigs_verify.tsv

# 4. second gate on every proof: call structure and callee size (§7.4)
python3 dsd_sigtest/reloc_consistency.py dsd_sigtest/proof_nitro_dsi12p1_pretflags.txt \
        --sdk /tmp/pd/arm9/lib
python3 dsd_sigtest/reloc_consistency.py dsd_sigtest/proof_libnns_pretflags.txt \
        --sdk /tmp/pd/arm9/lib

# 5. rebuild the evidence table (adds --proofs .../proof_libnns_pretflags.txt) and splice it in
python3 tools/sdk_sigs.py table --sig-tsv dsd_sigtest/sdk_sigs_verify.tsv \
        --proofs dsd_sigtest/proof_nitro_dsi12p1.txt \
        --proofs dsd_sigtest/proof_nitro_dsi12p1_pretflags.txt \
        --proofs dsd_sigtest/proof_libnns_pretflags.txt \
        --analysis dsd_sigtest/analysis --out dsd_sigtest/sdk_functions.tsv
python3 dsd_sigtest/fix_doc_table.py

# 6. the acceptance gate for every proven-byte row
python3 tools/verify_sdk.py
```

`--analysis /tmp/sdk/out` (a scratch directory that does not survive) is now mirrored in
`dsd_sigtest/analysis/`, so step 5 is reproducible from the repository alone.

`dsd sig apply --all` only knows the signatures compiled into the binary
(`cli/src/analysis/signature.rs: SIGNATURES = [FS_LoadOverlay, FS_UnloadOverlay]`), so a directory
of YAMLs has to be applied one file at a time (`sig apply -s <file>`); `tools/sdk_sigs.py apply`
does exactly that and captures the log.

## 3. The two shipped signatures do not describe this ROM

`dsd sig apply --all --dry` and the real run both print `[ERROR] No matching function found` for
`FS_LoadOverlay` and `FS_UnloadOverlay`; `dsd_sigtest/arm9/symbols.txt` is byte-unchanged by it
(sha256 identical before/after). Re-checked with the independent matcher (§5), which counts ROM
functions of the same size and then applies `(rom & bitmask) == pattern` (what
`Signature::matches` in dsd does):

```
FS_LoadOverlay   variant 0: 0x30 bytes, ROM functions of that size: 101, masked matches: 0
FS_LoadOverlay   variant 1: 0x5c bytes, ROM functions of that size:  82, masked matches: 0
FS_LoadOverlay   variant 2: 0x54 bytes, ROM functions of that size: 106, masked matches: 0
FS_LoadOverlay   variant 3: 0x58 bytes, ROM functions of that size:  92, masked matches: 0
FS_UnloadOverlay variant 0: 0x2a bytes, ROM functions of that size:   1, masked matches: 0
FS_UnloadOverlay variant 1: 0x4c bytes, ROM functions of that size: 109, masked matches: 0
FS_UnloadOverlay variant 2: 0x54 bytes, ROM functions of that size: 106, masked matches: 0
FS_UnloadOverlay variant 3: 0x50 bytes, ROM functions of that size:  94, masked matches: 0
```

Cause category 1: *wrong SDK*. The shipped pair is the NitroSDK **NTR** overlay loader
(`FS_LoadOverlayInfo` + `FS_LoadOverlayFile` + `FS_StartOverlay`, the ARM/Thumb variants of one
function). A DSiWare single-binary title has no overlay loader; its FS is the TwlSDK
`FSArchiveInterface` engine (35 vtable methods, `FS_OpenFileEx`, `FS_OpenDirectory`,
`FS_CreateDirectoryAuto`) at `0x0200ef44–0x02012a90` (§9, 124 named functions). Cause category 2:
*different toolchain*: even the size-matched candidates fail under the relocation mask, so this is
not merely a name mismatch. `[INFERENCE]` — that the overlay loader is absent cannot be proven by a
byte pattern; the positive statement is “no function in this ROM reproduces any shipped variant”.

## 4. The 458-file snapshot applies cleanly

`dsd_sigtest/signatures/` holds 458 YAMLs (one per function) produced by the earlier SDK-naming pass.
Applying them to the scratch copy gives, verbatim from `dsd_sigtest/apply.log`:

* 458 × `[INFO ] Applying signature: <name>`
* 279 × `[INFO ] Renamed function at 0x… in ARM9 main to '<name>'`
* 229 × `[INFO ] Renamed symbol at 0x… in ARM9 main to '<name>'`
* **0** `[ERROR] No matching function found`, **0** `[ERROR] Multiple matching functions found`

Grouped by kind, 1028 relocations are `ArmCall` and 39 are `Load`; the snapshot contains no
Thumb-call relocations. No name maps to two addresses and no address carries two names
(`tools/sdk_sigs.py verify` output, and an independent parse of the log: 508 rename events,
0 conflicts).

Reproduction check: the same command run again from a fresh copy of `dsd/arm9/` (i.e. a newer
snapshot of that file, `sha256 29362617a5fe23c8…`, taken after other agents had merged ~90 SDK
names into it) gives the same 458 unique matches, 0 errors, but only 255 + 199 renames because the
rest were already correctly named (`dsd_sigtest/apply.log`; the first run is kept as
`dsd_sigtest/apply_firstrun.log`). So the result does not depend on the scratch copy's state.

## 5. Independent verification of every applied signature

`tools/sdk_sigs.py verify` re-implements `Signature::matches` (function size must equal the pattern
length; `(rom_byte & bitmask_byte) == pattern_byte` for every byte), decodes the base64
pattern/bitmask itself, and additionally requires that every relocation named in the YAML resolves
through `dsd/arm9/relocs.txt` to the address the same name has in `symbols.txt`:

```
$ python3 tools/sdk_sigs.py verify --yamls dsd_sigtest/signatures \
      --log dsd_sigtest/apply.log --out dsd_sigtest/sdk_sigs_verify.tsv
458 rows -> dsd_sigtest/sdk_sigs_verify.tsv
# {'MATCH': 457, 'no-match': 1}          # 2026-09-29, after the §12.1 renames
```

Every row carries `dsd:agrees` (the apply log renamed exactly the address my matcher found) and
`reloc-targets:ok`. Rows are emitted in the project's TSV contract
(`address name size mode status source_file notes`), but note that `verify_matches.py` cannot
re-check them: signature rows have no `source_file` to compile. The evidence class for these rows is
“our own matcher + dsd agree”, not “a compiled C source reproduces the bytes”.

**Measured after the §12.1 renames (2026-09-29).** Before them, the same command against the live
`dsd/arm9/symbols.txt` reported `{'MATCH': 443, 'NEAR': 14, 'no-match': 1}`; the 14 `NEAR`s were not
byte mismatches (all 458 were still unique masked matches with `dsd:agrees`) but **callee-name
conflicts** that the relocation check surfaces. After the renames: **457 MATCH, 0 NEAR, 1 no-match**.
The four name pairs behind those 14 rows, and how each was settled:

| reloc site | snapshot says | `dsd/` said | resolution |
|---|---|---|---|
| `OS_WakeupThread` in 11 functions (OS message/mutex/thread, FS, CARD) | 0x02017aac | 0x02017b14 | **fixed**: 0x02017aac had no name at all (`func_02017aac`); it is `OS_WakeupThread` (the queue walk, 0x68 bytes) and 0x02017b14 (0x28) is `OS_WakeupThreadDirect` |
| `FS_InitFile` (in `FSi_InitRom`) | 0x0200fce4 | 0x020102d4 | **fixed**: public `FS_InitFile` is 0x0200fce4, `FSi_InitCommandFile` is 0x020102d4 |
| `long2str`/`longlong2str`/`round_decimal` (in `__pformatter`, `double2hex`, `float2str`) | 0x02006444/0x02006694/0x02006e14 | 0x02008990/0x02008bdc/0x02009274 | **fixed**: the narrow-char cores are 0x0200{6444,6694,6e14}, the `_wchar` twins 0x0200{8990,8bdc,9274} |
| `NNS_FndCreateExpHeap`/`NNS_FndCreateExpHeapEx` | 0x020c2694 | 0x020c2264 | **fixed, and the pair was the other way round**: byte match puts `NNS_FndCreateExpHeapEx` (0x38) at 0x020c2694 and the internal `InitExpHeap` (0x70) at 0x020c2264 — see the case study in §7.4 |

The remaining `no-match` is not a naming problem and is **not** fixed here: `__dorounddecup` at
0x0200a488 is 0x4c bytes in the snapshot but the live `dsd/arm9/symbols.txt` now says 0x50, because
the 4-byte `bx lr` at 0x0200a4d4 is no longer split out as its own function. A signature only matches
when the ROM function's dsd size equals the pattern length, so the fix belongs in dsd's function
table (restore the boundary at 0x0200a4d4), not in the YAML. Until then the table carries a 0-size
row for 0x0200a4d4; see §16.

## 6. What the signature set does *not* prove (its provenance)

The 458 YAMLs are a **snapshot of the earlier naming pass's own symbol map**, not external
signatures. Regenerating them with dsd from that map:

```bash
for f in dsd_sigtest/signatures/*.yaml; do
  n=$(basename "$f" .yaml)
  $D sig new -c dsd_sigtest/arm9/config.yaml -f "$n" > /tmp/sdksig/regen/$n.yaml
done
```

* 458/458 regenerate; **bitmask and pattern are byte-identical in all 458**.
* 327 also have identical relocation lists.
* 131 differ only in that the shipped files **drop relocations whose destination has no name yet**
  (e.g. `CARD_Init` ships 6 relocations; regeneration adds `func_020197d8`, `func_020a3b74`, …).

Consequence: §4 shows the ROM's bytes *are* what the snapshot was cut from (so the snapshot is a
faithful transport for the names), but the names themselves are the earlier pass's inference. Only
`proven-byte` (§7) and the anchors (§10) are identity evidence. Side note: as a transport the
snapshot is a `func_*`-free, `-s`-applicable form of that name map — useful for merging into
`dsd/arm9/symbols.txt`, not as proof.

## 7. Names proven by byte match

`dsd_sigtest/proof_byte_match.py` compiles each pret source with **this repo's pinned flag set**
(`-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking -Cpp_exceptions off
-RTTI off -ipa file`, `dsi/1.2p1`) and compares every function it emits against every ROM function
of the same size and mode, masking relocation words on both sides (the same mask
`tools/codegen_matrix.py` uses):

```
$ python3 dsd_sigtest/proof_byte_match.py "arm9/lib/NitroSDK/src/*.c"
# files=99 funcs=361 unique_byte_match=126        (stderr)
COMPILE FAIL OS_thread.c Errors caused tool to abort.
... 34 more compile failures ...
```

| result | count |
|---|---|
| source files attempted | 99 |
| compiled under the pinned flags | **64** — 35 fail with CodeWarrior `asm`/`register … asm()` constructs that need pret's own flag set (`OS_thread.c`, `OS_message.c`, `OS_spinLock.c`, `MI_dma*.c`, `PXI_fifo.c`, `SND_command.c`, `FS_overlay.c`, `GX_g3*.c`, …) |
| functions emitted by the 64 | 361 |
| byte-identical to exactly one ROM address | **126** distinct addresses (132 name-hits: 6 addresses have **two** identical reference twins, see below) |
| byte-identical to 2+ ROM addresses (ambiguous, not used) | 46 rows |
| not byte-identical to anything of the same size | 183 rows |
| of the 126, also in the signature snapshot | 74 — same address, name agrees |
| proven names in the merged table (126 + the 87 of §7.1) | **213**; 145 of them are also in the 458-file snapshot and every one of the 145 sits at the identical address |
| proven names the snapshot does not have | **68** (all safe additions) |

The six twin pairs (the SDK itself defines two functions with identical code; the ROM has one copy,
so the name is a coin flip that the table resolved alphabetically): `CARD_LockBackup`/
`CARD_UnlockBackup` at 0x020a8158, `GX_ResetBankForBGExtPltt`/`GX_DisableBankForBGExtPltt`
0x020152c8, `…OBJExtPltt` 0x020152ec, `…SubBGExtPltt` 0x02015338, `…SubOBJExtPltt` 0x02015360, and
`MIi_CpuClear32`/`INITi_CpuClear32` at 0x02015ae4 (the address is inside the MI block, so
`MIi_CpuClear32` is the better pick and is what the table uses).

The 126 pinned-flag proofs cluster in `SND_interface.c` (24), `GX_vramcnt.c` (20), `GX_bgcnt.c` (16),
`OS_system.c` (8), `OS_irqTable.c` (8), `MI_memory.c` (8), `OS_cache.c` (7), `CARD_common.c` (4),
`RTC_internal.c` (3), plus single hits in `crt0.c`, `CP_context.c`, `MATH_pop.c`, `MI_wram.c`,
`MI_swap.c`, `GX_load3d.c`, `GX_state.c`, `GX_g2.c`, `FX_cp.c`, `FS_rom.c`, `OS_tick.c`,
`OS_tcm.c`, `OS_valarm.c`, `OS_arena.c`, `OS_context.c`, `OS_exception.c`, `OS_mutex.c`,
`OS_terminate_proc.c`, `OS_protectionUnit.c`, `OS_protectionRegion.c`, `SND_main.c` (31 files).
The 87 from §7.1 add `OS_thread.c` (12), `SND_command.c` (12), `OS_interrupt.c` (8), `OS_alarm.c` (6),
`SND_bank.c` (6), `OS_alloc.c` (5), `GX.c`, `GX_load2d.c`, `OS_message.c`, `OS_vramExclusive.c`,
`SND_work.c` (4 each), `OS_printf.c` (3), …

Additional byte proofs attempted:

* `MSL_C/src/*.c` (2 files): 3 functions emitted, **0 unique matches** (`abs` and `srand` each match
  2+ ROM functions) → the CodeWarrior C runtime is not reproducible from that source.
* pret/pokeheartgold's `lib/NitroSDK/src/os/*.c` (a different SDK generation, asm-block style) does
  **not compile** under the pinned command line (`illegal constant expression` — it needs its own
  build defines), so it contributed no proofs. No conclusion about version from this; recorded so
  nobody repeats it.

### 7.1 Flag-set sensitivity (the other 87 names)

Running the identical comparison with **pret's own flag set** (`-c -O4,p -sym on -gccext,on
-proc arm946e -msgstyle gcc -gccinc -ipa file -fp soft -lang c99 -Cpp_exceptions off
-inline on,noauto -interworking -enum int -char signed`, same compiler `dsi/1.2p1`,
`PROOF_FLAGS=… dsd_sigtest/proof_byte_match.py`):

| | pinned flags | pret flags |
|---|---|---|
| source files that compile | 64 | **99** (0 failures) |
| functions emitted | 361 | 711 |
| distinct ROM addresses proven | 126 | **213** |

The extra 87 are **not** a codegen difference: for the 64 files that compile under both, the two
flag sets prove *exactly the same 126 addresses* (0 pret-only there), and all 213 are in the merged
table (`dsd_sigtest/proof_nitro_dsi12p1_pretflags.txt`). The gain comes entirely from the 35 files
that our pinned set cannot compile — `OS_thread.c` (12 names), `SND_command.c` (12),
`OS_interrupt.c` (8), `OS_alarm.c` (6), `SND_bank.c` (6), `OS_alloc.c` (5), `GX.c` (4),
`GX_load2d.c` (4), `OS_message.c` (4), `OS_vramExclusive.c` (4), `SND_work.c` (4), `OS_printf.c` (3)
… Their CodeWarrior `register … asm("rN")` bodies need `-gccext,on`/`-lang c99`, which the pinned
set lacks. **Actionable:** add those two flags (or use pret's full set) when compiling SDK sources
that use CW inline asm; nothing suggests the ROM was built with different codegen flags.

The one name disagreement between the two runs is the 0x02015ae4 twin
(`INITi_CpuClear32` vs `OSi_CpuClear32`) — same bytes, different reference definition.

### 7.2 How to reproduce a `proven-byte` row (exact recipe)

A row `0xADDR<TAB>NAME<TAB>0xSIZE<TAB>arm<TAB>proven-byte<TAB>proven:byte-identical FILE@dsi/1.2p1`
means: `FILE` is `$PD/arm9/lib/NitroSDK/src/FILE` in a pret/pokediamond checkout `$PD`
(`git rev-parse HEAD` = `5bc4b1a3d8f100f77a4c64e59a0d544a0e29b3ec`), compiled with **`dsi/1.2p1`** and:

**Where `$PD` has to live.** It cannot be in `/tmp`: that is a 16 GB shared tmpfs which filled up
mid-session and has since been reaped out from under running gates (R8, Slice05, R4), and
`build/scratch` has been reaped too. The three tools here resolve it as the first of
`$K4SDK`, `$HOME/Documents/decomp-refs/pd`, `build/scratch/pd`, `/tmp/pd` that exists, so the durable home
is `$HOME/Documents/decomp-refs/pd` and a sparse checkout is 31 MB:

```bash
mkdir -p "$HOME/Documents/decomp-refs/pd" && cd "$HOME/Documents/decomp-refs/pd"
git init -q && git remote add origin https://github.com/pret/pokediamond
git config core.sparseCheckout true
printf 'arm9/lib/\ninclude/\ninclude-mw/\n' > .git/info/sparse-checkout
git fetch -q --depth 1 origin 5bc4b1a3d8f100f77a4c64e59a0d544a0e29b3ec && git checkout -q FETCH_HEAD
```

```
-c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking \
-Cpp_exceptions off -RTTI off -ipa file
-i include  -ir include-mw  -ir arm9/lib/NitroSDK/include -ir arm9/lib/MSL_C/include \
-ir arm9/lib/libnns/include -ir arm9/lib/syscall/include
-DFS_IMPLEMENT -DDIAMOND -DENGLISH -w off -msgstyle gcc
```

then `tools/codegen_matrix.py`'s masking on both sides (a word covered by a relocation is masked:
the low 24 bits of an ARM `bl`/`blx`, both halves of a Thumb `bl` pair, the whole word for
literal-pool/`R_ARM_ABS32` references). `dsd_sigtest/proof_byte_match.py` implements exactly that;
run it with the env override to try other flags (`PROOF_FLAGS=…`, `PROOF_ROOT=…`).

**`-ipa file` is not optional.** Without it two rows stop reproducing, and this is the trap to know
about (measured here, `dsi/1.2p1`, source `OS_tick.c` / `OS_valarm.c`):

| row | with `-ipa file` | without it |
|---|---|---|
| `0x02018F0C OS_GetTick` (0xA0) | 0xA0, 3 relocs masked, **MATCH** | 0xA0 but `+0x24 ldr r12,[r3,#0]` vs ROM `[r3,#8]` and `+0x28 ldr r0,[r0,#4]` vs `[r0,#0xC]` → MISMATCH |
| `0x020192F4 OS_InitVAlarm` (0x40) | 0x40, 2 relocs masked, **MATCH** | function emitted as **0x58** bytes → size mismatch, no comparison possible |

Both are verified MATCH again here (2026-09-29) with the block above. The rows that need the *extra*
flags of §7.1 (35 files) are exactly those `FILE`s listed there: `OS_thread.c`, `OS_message.c`,
`OS_spinLock.c`, `OS_interrupt.c`, `OS_alarm.c`, `OS_alloc.c`, `OS_printf.c`,
`OS_reset.c`, `OS_vramExclusive.c`, `MI_dma*.c`, `PXI_fifo.c`, `RTC_convert.c`, `SND_command.c`,
`SND_bank.c`, `SND_alarm.c`, `SND_util.c`, `SND_work.c`, `FS_command_default.c`, `FS_overlay.c`,
`CARD_request.c`, `CTRDG_*.c`, `FX_atan.c`, `FX_vec.c`, `FX_mtx*.c`, `GX.c`, `GX_asm.c`, `GX_g3b.c`,
`GX_g3x.c`, `GX_load2d.c` — for those add `-gccext,on -lang c99` (and the same `-i` dirs).

For a verifier that compiles each named `FILE` and asks "does any function in the object reproduce
the ROM bytes at this address" (e.g. `tools/verify_sdk.py`) the settings that matter are:
`-RTTI off -ipa file` in the flag list, plus recursive include dirs
`-ir <sdk>/include -ir <pokediamond>/include -ir <pokediamond>/include-mw
-ir <sdk>/../../MSL_C/include -ir <sdk>/../../libnns/include -ir <sdk>/../../syscall/include`, and
`-gccext,on -lang c99` for the 35 §7.1 files. With exactly those,
`dsd_sigtest/verify_sdk_with_ipa.py` (a copy of `tools/verify_sdk.py` with the flags fixed) reports
`VERIFIED 208/213 (failed 0, skipped 5)`: the 5 skips are `FX_mtx22.c`/`GX_vramcnt.c`, which need the
MSL_C/libnns include dirs above. Without `-ipa file` the same verifier fails the two rows of the
table above and skips 87.

### 7.3 libnns: the FND allocator/heap core (24 more names, 2026-09-29)

pret/pokediamond also ships four libnns sources, `arm9/lib/libnns/src/NNS_FND_{list,heapcommon,
expheap,allocator}.c`. They were never run through the proof; they are the whole `NNS_Fnd`
foundation the game allocates from, and the NNS block had **0** proven names before this. Same
recipe as §7.1 (pret's flag set — the pinned set cannot compile two of the four files):

```bash
cd /tmp/pd && PROOF_ROOT=/tmp/pd \
PROOF_FLAGS="-c -O4,p -gccext,on -proc arm946e -msgstyle gcc -gccinc -ipa file -fp soft \
  -lang c99 -Cpp_exceptions off -inline on,noauto -interworking -enum int" \
PROOF_INC="-i include -ir include-mw -ir arm9/lib/NitroSDK/include -ir arm9/lib/MSL_C/include \
  -ir arm9/lib/libnns/include -ir arm9/lib/syscall/include" \
python3 "$REPO/dsd_sigtest/proof_byte_match.py" "arm9/lib/libnns/src/*.c" \
  > "$REPO/dsd_sigtest/proof_libnns_pretflags.txt"
# files=4 funcs=29 unique_byte_match=24
```

| result | count |
|---|---|
| functions emitted | 29 |
| byte-identical to exactly one ROM address | **24** — all in `0x020c1eb8–0x020c2c5c` |
| byte-identical to 2+ ROM addresses (ambiguous, §17) | 3 |
| no byte-identical ROM function of that size | 2 (`InitExpHeap` 0x78, `AllocUsedBlockFromFreeBlock` 0x1a4 — see §7.4) |

The 24 replace twelve `inferred-med` *guesses* with the reference's own names
(`NNSi_FndExpHeapGetMBlockRegion` → `GetRegionOfMBlock`, `NNSi_FndExpHeapAllocFromHead` →
`AllocFromHead`, `NNSi_FndFindContainHeap` → `FindContainHeap`, …) and give three previously
unnamed addresses (`0x020c2c34`, `0x020c2c48`, `0x020c2c5c`) their names. Note that ten of the 24
are `static` in the reference translation unit, so their names exist only in the reference source,
not in any linker symbol table — the evidence column of the table says which file each came from.

### 7.4 The second gate: a byte match can pick the *wrong name*

Masking relocation words is what makes a byte match possible, and it is also what makes a **wrong**
byte match possible. Two functions whose only difference is *where they call* mask to the same
bytes, and the loser wins the comparison. The case that actually happened here:


| | size | its one call is at | its callee is |
|---|---|---|---|
| reference `NNS_FndCreateExpHeapEx` (NTR) | 0x38 | +0x30 | `InitExpHeap`, 0x78 bytes |
| ROM 0x020c2694 | 0x38 | +0x30 | 0x020c2264, **0x70** bytes |

The names differ (`NNS_FndCreateExpHeapEx` vs the non-Ex `NNS_FndCreateExpHeap`), the bytes and the
call offset do not, so the masked comparison cannot separate them — the *call graph* can. Reading
the callee settles it: 0x020c2264 calls `NNSi_FndInitHeapHead` at +0x1c and `InitMBlock` at +0x48,
which is the reference `InitExpHeap`'s own call pair (+0x1c/+0x4c); no other function in the file
calls both. And 0x020c2694 passes `r2` through untouched, which is `optFlag` — the non-Ex public
entry point would materialise `align = 4` there. So **0x020c2694 is `NNS_FndCreateExpHeapEx` and
0x020c2264 is the internal `InitExpHeap`**, i.e. the pair was the other way round from what §5's
name-conflict table assumed, and both dsd signatures for these two addresses were misnamed.

`dsd_sigtest/reloc_consistency.py` mechanises the part that can be mechanised: for every proof row
it compares the set of *call* offsets (R_ARM_PC24 to a function or an undefined symbol — a PC-24
branch to a local label is not a call) and, where both sides know it, the callee's size.

```bash
python3 dsd_sigtest/reloc_consistency.py dsd_sigtest/proof_nitro_dsi12p1_pretflags.txt --sdk /tmp/pd/arm9/lib
# reloc-shape OK 219, MISMATCH 1, callee-size DRIFT 5
python3 dsd_sigtest/reloc_consistency.py dsd_sigtest/proof_libnns_pretflags.txt --sdk /tmp/pd/arm9/lib
# reloc-shape OK 24, MISMATCH 0, callee-size DRIFT 3
```

Result over the whole proven set: **no wrong name found**. The one `MISMATCH`,
`0x02019774 OS_SpinWait`, is a false positive of the gate — the reference defines it as an `asm`
block whose `bhs` targets its own label, which the gate counts as a call; the ROM body
(`subs r0,r0,#4; bcs -8; bx lr`) is identical. The eight `DRIFT` rows keep their name (the caller's
own bytes match, its callee is simply a different SDK generation): `CARD_UnlockRom`, `FS_UnloadOverlayImage`,
`OS_InitArena`, `OSi_GetAndDisplayContext`, `SND_AllocCommand`, `AllocFromHead`, `AllocFromTail`,
`NNS_FndCreateExpHeapEx`.

One caveat on the instrument itself, since it is the same shape as a probe that checks a struct
against its own comments. The **candidate set of names comes from the reference source**, not from
the ROM: the expheap case was settled by three ROM facts (the call at +0x30, the absence of a
`mov r2, #0`, and the callee's own call pair) *plus* one fact read out of the reference header —
that `NNS_FndCreateExpHeap` is a macro and therefore has no out-of-line body to match. So the check
is not circular, but it is not entirely external either: if the reference omitted a function that
the ROM contains, this method would be blind to it, and nothing in §7.4 would notice. The same
applies to the gate's own vocabulary, which is my reading of the reference's call structure — a
misreading there produces a `MISMATCH` I then have to adjudicate by hand, as with `OS_SpinWait`.
The claims that rest on **no** reference reading at all are the 101 rows with nothing masked
(§7.6), and those are the ones to weight highest.

And the same separation applies to **type**, which no check here reaches. A `proven-byte` row asserts
an *identity* — this address holds this reference function — and the §7.4 gate adds *where it
calls*. Neither says anything about the **signature**: a row is consistent with the ROM's copy
taking different arguments from the reference's, because argument count lives in the register reads
before the first call and nothing in this pipeline counts them. A wrong argument count does not
present as a mismatch either; it presents as a plausible prototype that misleads every caller,
which is worse. So read a name from this table as a name for the address, and get the prototype
from the reference source *or* from the consuming function's own call site — the names were consumed
by 26 agents decompiling against these addresses, and that is the failure this caveat exists to
prevent. (`_u32_div_f` at 0x0200db54 is a live example of the limit: the name is `verified-sig`, its
64-bit return was established from *callers* rather than from any reference, and the CodeWarrior
runtime has no public source to check it against.)

### 7.5 The opposite failure: a byte match that rejects a correct function

Masking has a second mode, and it is the more expensive one because it makes a **correct** function
look wrong. Mask the object with the ELF's relocations but mask the ROM with an *empty* relocation
set, and every word at a call or literal-pool site reads as a difference: the ROM side keeps its
real bytes, the object side is zeroed. A harness built that way reported 1/12 where
`tools/verify_matches.py` reported 10/10 on the same sources (Slice09, 2026-09-29,
`/tmp/a25/check.py`). Both gates follow the same rule — **mask both sides with the same relocation
set**: `vm.masked_with_extra(body, rels, thumb, extra)` takes one `rels` map and applies it to the
object and the ROM alike. A NEAR whose differing words all sit at a call or load site is the
signature of this bug, so check it before believing the diff.

Both failure modes have the same cause, which is the thing to carry away from §7.4 and §7.5:
masking is what makes relocation-bearing code comparable at all, and every mistake in *which* words
you mask or *whose* relocations you use surfaces as a byte difference rather than as an error.

### 7.6 What a `proven-byte` row does **not** prove

A `proven-byte` row is a masked comparison, so it is a claim about the **unmasked** words plus the
call structure — not about the linked image. Every masked word has its content zeroed on both
sides, so a literal-pool word can hold the right constants in the wrong order and still compare
equal; the pool order is decided by the whole SDK link, which no single-file compile reproduces.
`make verify` / `make link-src` is what distinguishes a correct function from one that is wrong
everywhere the linker did not touch, and it does not apply to this table: the reference sources are
not part of this ROM's link, so there is no unit to relink. What can be done is to **count what each
row leaves unproven**, and that is now part of the gate's output:

```bash
python3 dsd_sigtest/reloc_consistency.py dsd_sigtest/proof_nitro_dsi12p1_pretflags.txt --sdk /tmp/pd/arm9/lib
# reloc-shape OK 219, MISMATCH 1, callee-size DRIFT 5
#   masked positions per row: 333 over 220 rows; histogram {0: 90, 1: 50, 2: 37, 3: 18, ...}
#   rows with nothing masked: 90; rows over 20% masked: 46
python3 dsd_sigtest/reloc_consistency.py dsd_sigtest/proof_libnns_pretflags.txt --sdk /tmp/pd/arm9/lib
# reloc-shape OK 24, MISMATCH 0, callee-size DRIFT 3
#   masked positions per row: 27 over 24 rows; histogram {0: 11, 1: 6, 2: 4, 3: 1, 4: 1, 6: 1}
#   rows with nothing masked: 11; rows over 20% masked: 1
```

| | rows | masked positions | rows with **nothing** masked | rows over 20% masked |
|---|---:|---:|---:|---:|
| NitroSDK (pret flags) | 220 | 333 | **90** (41%) | 46 |
| libnns (pret flags) | 24 | 27 | **11** (46%) | 1 |

So **101 of the 244 proof rows are plain byte-equality claims** — no masked word anywhere, nothing
rounded off, "byte-identical" in the literal sense. The other 143 have 1–2 masked words in the
typical case, which is a call target or a pool entry. The rows to read with the most care are the
47 above 20%: `OS_InitArena` (0x020185e8) is the extreme at **23 masked of 71 words**, then
`SND_AllocCommand` (9 of 34), `OSi_ArrangeTimer` (7 of 59), `OS_AllocFromHeap` (7 of 66),
`OSi_TryLockVram` (7 of 48), `SND_WaitForCommandProc` (7 of 27), `NNSi_FndInitHeapHead` (6 of 31).
`OS_InitArena` is in the table as a proven name on the strength of 48 unmasked words plus an
agreeing call structure; that is a weaker claim than the other 196 and is flagged here rather than
quietly averaged in.

The subtraction test (strict differences == masked-position count) cannot be run on this table in
the form it is used for game units, and it is worth saying why rather than leaving it implied: for a
MATCH row the strict difference set is a *subset* of the masked positions by construction, so the
equality is automatic and proves nothing. The discriminating question here is different, and §7.4
answers it — not "do the bytes agree" but "does the call structure agree", because that is the only
part of a masked word that carries identity.


### 7.7 Pool entries: what the mask hides, checked by symbol identity

`make link-src` cannot help here (§7.6), but the substitute check can be run one better than
"compare slot offsets": each pool entry in the reference object still carries the **name** of the
symbol the reference expects there, and if that name is itself byte-proven at the address the ROM
holds in the slot, the entry is confirmed *independently of the mask*.
`dsd_sigtest/pool_check.py` does exactly that — it reads the `R_ARM_ABS32` relocations of each
proven row's object, maps each to the ROM word at that offset, and compares against the proven
address of the named symbol:

```bash
python3 dsd_sigtest/pool_check.py dsd_sigtest/proof_nitro_dsi12p1_pretflags.txt \
        dsd_sigtest/proof_libnns_pretflags.txt
# pool entries inside proven rows: 108
#   target has a known address: 22   confirmed against the ROM word: 16
#   by evidence tier: {'proven': 19, 'verified-sig': 2, 'inferred-med': 1}
#   target with no known address anywhere: 86
```

| | pool entries | target has a known address | confirmed | **contradicted** | twin-ambiguous |
|---|---:|---:|---:|---:|---:|
| NitroSDK | 104 | 22 | 16 | **4** | 2 |
| libnns | 4 | 0 | 0 | 0 | 0 |

**The first version of this check under-reported, and asking whether the null was real is what
found it.** It originally looked up only `proven-byte` names and reported 19 checkable / 89
unresolved. Three of those 89 — `CARDi_LockResource` and `CARDi_UnlockResource` (`verified-sig`) and
`FS_LoadArchiveTables` (`inferred-med`) — do have addresses, just not proven ones. A weaker name is
a weaker witness, but a *wrong* one yields a wrong address and therefore a `MISMATCH` rather than a
false confirmation, so the fallback is sound provided the tier is reported with it, which it now is.

The remaining **86 are a real null**: SDK statics and cross-translation-unit symbols with no address
recorded anywhere — `sTexStartAddrTable`, `gGXState`, `fsi_arc_rom`, a function-local static under a
mangled name. No re-running of this check will confirm them, and the control that establishes that
is the one above: the instrument demonstrably changes the number when the lookup is widened.

Of the 22, **16 confirmed, 4 contradicted** (below), and **2 are the known `CARD_LockBackup` /
`CARD_UnlockBackup` twin** at 0x020a8164 — the ROM holds one copy of a body the reference defines
under two names, so the check cannot say which name that pool entry carries. That is the ambiguity
§7 already records for those two functions, not a new finding.

So 86 of the 108 stay masked and unconfirmed. That is the honest ceiling of this check, and it is
why it is a supplement to §7.4 and not a replacement for `make link-src`.

**How many of these rows could discriminate on pool *order* at all — 18, not 108.** A pool with one
entry cannot be in the wrong order, so most of the masked words above are not order risks. Counting
entries per function across all 237 proven rows:

| pool entries in the function | rows |
|---:|---:|
| 0 | 163 |
| 1 | 56 |
| 2 | 14 |
| 3 | 2 |
| 4 | 1 |
| 5 | 1 |

So **219 of 237 rows are vacuous for pool order** and **18 can discriminate** (99 entries in total).
That is the honest denominator for §7.7's four contradictions: they are four contradicted entries
inside 18 order-sensitive rows, and the other 14 of those rows are confirmed. It also means the
check is worth running for those 18 and would be wasted effort on the rest — the same discipline
`tools/placement.py` applies to filed sizes, where a row whose number came from the same file it is
checked against is not a check.

**The four contradictions are real and they are in this table.** The four
`GX_DisableBankFor*ExtPltt` wrappers each have one pool entry where the reference expects its
static helper `disableBankForX_`, which is byte-proven at **0x02015388** — but the ROM holds
**0x02015290** in the slot:

| address | name in the table | ROM's pool word | reference expects |
|---|---|---|---|
| 0x020152c8 | `GX_DisableBankForBGExtPltt` | 0x02015290 | `disableBankForX_` @ 0x02015388 |
| 0x020152ec | `GX_DisableBankForOBJExtPltt` | 0x02015290 | `disableBankForX_` @ 0x02015388 |
| 0x02015338 | `GX_DisableBankForSubBGExtPltt` | 0x02015290 | `disableBankForX_` @ 0x02015388 |
| 0x02015360 | `GX_DisableBankForSubOBJExtPltt` | 0x02015290 | `disableBankForX_` @ 0x02015388 |

The code words of all four match exactly (five of six words each; the sixth is the pool entry), and
the §7.4 call-structure gate passes them because it looks at `R_ARM_PC24` **call** sites and these
functions reach their helper through a pool entry, not a `bl`. So the name is not disproved — the
functions are plainly the ExtPltt disable wrappers — but it is **not** proven in the sense the rest
of the table uses. 0x02015290 itself is named `GXi_ResetBankForX_` on `verified-sig` evidence only,
and four ExtPltt wrappers referencing a "ResetBank" helper is implausible; that name is probably
wrong too, and nothing here settles it.

**These five rows and `OS_InitArena` are weak for two unrelated reasons, and lumping them together
would be the same error as filing a symptom class as a mechanism.** The four pool rows have **one
word contradicted** — a measured disagreement about what the function points at, which is a
question about identity and could go either way. `OS_InitArena` has **23 of 71 words simply
unverified** — no contradiction, just less of the function actually checked. The first kind might
be a wrong name; the second is certainly a right name with less evidence under it. They are listed
together only because both belong at the bottom of the weighting, not because they are one finding.

### 7.8 What each layer catches, measured with a control

The two layers are not redundant and **neither is sufficient on its own**, which is only worth
knowing because it can be measured. Control: take a proven row and point it at a **different ROM
function of the same size** — `InsertMBlock` (0x30 bytes, 0x020c2208) redirected to
`GetRegionOfMBlock` (0x30 bytes, 0x020c21b4), a real function in the same source file.

```
$ python3 dsd_sigtest/reloc_consistency.py /tmp/ctl.tsv
reloc-shape OK 24, MISMATCH 0, callee-size DRIFT 3      <-- the call-structure gate does NOT see it
$ python3 dsd_sigtest/proof_byte_match.py "arm9/lib/libnns/src/NNS_FND_expheap.c"
InsertMBlock   NO-MATCH                                  <-- the byte layer does
```

This belongs in §7.4's story, which otherwise reads as though the gate is what stands between a
proof and a wrong name. It is not: **the gate compares only where a function calls and how big its
callee is, so two same-sized functions with the same call shape are indistinguishable to it.** What
it adds is narrow and real — it is what caught the expheap reversal, where the bytes *and* the call
offset genuinely agreed and only the callee did not. The byte layer proves the row; the gate stops a
coincidence being read as a name. A row needs both, and they fail in opposite directions.

All three gates' failure modes now have controls in both directions: 0 rows examined (vacuous pass),
a source basename present in two directories (silently the wrong file), and this one — a perturbed
row the gate cannot see. **A control that fails to fail is the most useful result in the set**,
because it is the one that would otherwise have been quoted as a pass.

## 8. Which SDK/TWL version this is

Everything points at the **DSi SDK (TwlSDK), ARM9, built with `dsi/1.2p1`**, not at NTR NitroSDK:

1. 213 byte-identical functions come from pret/pokediamond's **NitroSDK 3.2** sources compiled with
   the DSi compiler (126 of them even under our narrower pinned flag set, §7.1) — the two agree, so
   the SDK core text is NitroSDK-3.2-shaped but built with the DSi toolchain.
2. DSi-only code paths are present where reference NTR code has none:
   `OS_IsRunOnTwl` (0x02004ee8) reads SCFG `0x04004000` and tests `& 3 == 1`; `do_autoload`
   (0x02004be8) walks a *second* TWL autoload list; `func_020159cc` reads SCFG `0x04004008`
   (the DSi `MIi_CheckDma0SourceAddress` hardware check).
3. `0x0200e000–0x0200ee64` is a **FATFS client over PXI tag 0x14** — a TwlSDK component absent from
   NitroSDK 3.2 (42 functions; per-command 0x800-byte PXI request blocks).
4. The FS engine's interface is the TwlSDK 35-slot `FSArchiveInterface` (`FS_OpenFileEx`,
   `FS_OpenDirectory`, `FS_CreateDirectoryAuto`, `FS_RegisterArchiveName`…), not NitroSDK 3.2's.
5. IRQ plumbing has the DSi layout (NDMA IRQs; `OSi_EnterNDmaCallback` present at
   `0x02016ecc`), and `OS_GetConsoleType`/`OS_IsRunOnEmulator` are the DSi-era API.
6. `dsd`'s two shipped signatures are NTR NitroSDK overlay-loader code and match nothing here —
   consistent with “different SDK generation”, and *only* that (a byte pattern cannot identify a
   version).

`[INFERENCE]` “TwlSDK 1.x” as an exact product version: the evidence fixes *DSi SDK generation +
DSi toolchain*, not a version string; no version banner string was found in the ROM (searched:
`[SDK`, `SDK`, semver-looking strings — none).

## 9. SDK vs game: what occupies which ARM9 region

Derived from `dsd_sigtest/sdk_functions.tsv`: **every** function in `0x02004800–0x02020f68`
(872 of the 1216 rows) has a name; there is no unnamed gap larger than 0x400 bytes inside that
block. Module boundaries below are the ones the analysis pass established and the naming confirms;
`n` is the number of named functions in the run.

```
SDK block 1 — CRT + libc/MSL + NitroSDK/TwlSDK core, 0x02004800-0x02020f68   (872 named fns)
  0x02004800-0x02004a34   CRT entry (_start, init_cp15, INITi_CpuClear32, do_autoload, NitroMain)      3
  0x02004a48-0x0200c8b0   C runtime + MSL_C (assert, stdio core, printf engine + %f/%a,
                          long2str/float2str, locale, C++ runtime, 64-bit/FP helpers)              ~140
  0x0200c8f8-0x0200de04   C++ runtime tail + CW runtime (__cweh_*, _dadd/_dmul/_dls, _ll_udiv,
                          _s32_div_f, _u32_div_f, heap Alloc/Free, static init/exit)                ~50
  0x0200de08-0x0200dec0   TwlSDK Thumb guarded stubs (7; they bl into the autoload region 0x0218xxxx)
  0x0200dedc-0x0200df7c   pre-FATFS helpers (RTC/status; low confidence)                              4
  0x0200e000-0x0200ee64   FATFS client (PXI tag 0x14)                                                42
  0x0200ef44-0x02012a90   FS (TwlSDK FSArchiveInterface engine + 35 vtable methods)                124
  0x02012ab8-0x02012c3c   FX (fixed point)                                                         8
  0x02012c40-0x0201556c   GX (DISPCNT/G2x_*/GX_Load*/VRAMCNT; GX_vramcnt.c, GX_bgcnt.c proven)       93
  0x02015578-0x020166c8   MI (dma, memory, uncompress, wram)                                         27
  0x020166e4-0x02016b4c   unidentified block-cache library (analysis pass; 1 caller)                  7
  0x02016c00-0x02019fa0   OS (irq tables, spinlock, thread, message, tick, timer, alarm, cache,
                          tcm, exception, arena, owner info)                                       191
  0x0201a064-0x0201a254   PXI                                                                       6
  0x0201a354-0x0201aa78   RTC                                                                      14
  0x0201ab90-0x0201be30   SND (ARM9 side, talking to ARM7)                                         64
  0x0201be6c-0x0201c884   TP (touch panel) + misc                                                  15
  0x0201c8b8-0x0201d7b4   PM (power management / sleep)                                            32
  0x0201d7d0-0x0201e6f8   misc (low confidence)                                                     9
  0x0201e94c-0x02020f68   WM (wireless manager + DSi Ex-variants)                                  59

  game code resumes at 0x02020fbc (0x02020fbc/0x02020fc8 are game veneers).

SDK block 2 — CARD island inside game text
  0x020a3798-0x020a8158   CARD/CARDi (rom + backup, PXI + task threads)                            48-50

SDK block 3 — NNS (NitroSystem) middleware island
  0x020bf184-0x020c7018   libnns: NNS_G2d/NNS_Fnd/NNS_Snd wrappers, NARC/BTNF/NANR/NCER/NCGR/
                          NCLR/NSCR/NFTR parsers            272 (0 proven — libnns is not in the pret set)

Outside the three blocks: 22 rows, all flagged, mostly game-side glue that the analysis named
on purpose (`GAME_InitIrqVBlankVCount`, `GAME_TextEnc_*`/`Utf16Codec`/`Latin1Codec`,
`ntmv_HeapAllocIrqSafe`, `ntmv_RefCountIncIrqSafe`) plus two suspicious singles:
`0x02029a50 MI_CpuClearFast` (infer-low, an island in game code — probable false positive) and
`0x020c91fc FX_SinCosTable_` (this is a **data** symbol, not a function).
```

Practical consequence for the team: **do not hand-decompile `0x02004800–0x02020f68`,
`0x020a3798–0x020a8158` or `0x020bf184–0x020c7018`** as game code. Those ranges are linked SDK: treat
them as one or more carved units (or as a single blob) whose names come from the tables here, and
decompile game code only. The three already-carved units (`src/crt0.c`, `src/main.cpp`,
`src/libc/assert.c`) sit at `0x02004800`, `0x02005084` and `0x020056ac` — i.e. inside SDK block 1;
`src/libc/assert.c` is the only hand-written unit inside it.

## 10. Cross-validation anchors

**(a) Name strings.** 28 `WM_*` name strings exist at `0x0211b0dc–0x0211b284` (20 distinct APIs,
some repeated), and the ROM loads each as a pool word immediately after a `bl` to the API it names,
then calls `0x02092758` (the log function whose text was stripped). Verified by disassembly:

```
2090f78: ebfe3a2e  bl   0x201f838            <- WM_Enable
2090f80: e59f3068  ldr  r3, [pc, #104]      @ 0x2090ff0 = 0x0211b0dc  "WM_Enable"
2090f8c: eb0005f1  bl   0x2092758
```

29 such sites were found in the game's wifi glue (`0x02090xxx–0x02092xxx`); they give the API
entry points independently of any signature. All 20 anchored addresses are function starts in the
merged table and **18/20 agree exactly** with its name; the two exceptions are reported in §12
(`WM_StartConnectEx` vs anchor `WM_StartConnect`, `WM_StartMPEx` vs anchor `WM_StartMP` — in both
cases the string anchor is the stronger evidence). The assert format string
`Assertion (%s) failed in "%s", function "%s", line %d\n` is at `0x020df6c0` (MSL, matches the
`__msl_assertion_failed` at `0x020056ac`). No `[SDK`-style banners exist.

**(b) Hardware registers** (`dsd_sigtest/io_scan.py`, pool-aware: follows PC-relative literal loads
instead of scanning raw words):

| value | meaning | functions | example |
|---|---|---|---|
| `0x04000208` | IME | 44 | `OS_DisableIrqMask`, `OS_EnableIrqMask`, `OS_SetIrqMask`, `OS_ResetRequestIrqMask`, `OS_Terminate_wrapper`, `GAME_VBlankIrqHandler` |
| `0x04000240–0x04000249` | DMA0-3 SAD/DAD/CNT | 5–7 each | `func_02014858` (MI dma setup) |
| `0x04000280` | DIVCNT (busy-wait tail) | 4 | `OS_LoadContext`, `TP_CalcCalibrateParam`, `TP_SetCalibrateParam` |
| `0x040002b0` | SQRTCNT | 3 | `FX_Sqrt`, `FX_GetSqrtResult`, `VEC_Distance` |
| `0x04000184` | IPCSYNC | 3 | `PXI_InitFifo`, `PXI_SendWordByFifo`, `PXIi_HandlerRecvFifoNotEmpty` |
| `0x040001a4` | ROM control | 8 | `CARDi_ReadCard`, `CARDi_SetRomOp`, `CARDi_SendRomOpB5`, `OSi_AllocateCardBus`, `PMi_StopAllDmaForSleep` |
| `0x04004008` | SCFG (DSi) | 2 | `MIi_CheckDma0SourceAddress` |
| `0x01ff8000` | ITCM base | 2 | `_start` |
| `0x04001000` (sub screen) | DISPCNT/sub | 50 | `func_02012f54` (GX) |

No function's literal pool holds a `0x04800000–0x04810000` (wifi) register value: the WM code
addresses wifi registers through computed base values, so the wifi window is not an anchor here.
No `0x04000500` (sound) literal either — the ARM9 SND module talks to the ARM7 over PXI/shared
memory, exactly as the SDK does.

**(c) Runtime helpers by instruction pattern.** The whole analysed ARM9 contains **zero** `SVC`/`SWI`
instructions (capstone, per-function mode, 5392 functions, 206 449 instructions decoded), so there
are no BIOS-call thunks to name; the division helpers are software (`_s32_div_f` 0x0200d948,
`_u32_div_f` 0x0200db54, `_ll_udiv` 0x0200d900, `_ll_mod` 0x0200d740, each in the snapshot) and the
only hardware-divider code is the DIVCNT busy-wait above. The byte-copy cluster is
`memcpy` 0x02005dc0 / `memset` 0x02005de0 → `__fill_mem` 0x02005e8c / `memchr` 0x02005df4 /
`__memrchr` 0x02005e20 / `memcmp` 0x02005e4c (all snapshot-verified), with the MI variants
(`MIi_CpuCopy16` 0x02015ac8, `MIi_CpuClear16` 0x02015ab0, `MIi_CpuCopy32` 0x02015af8,
`MI_CpuFill8` 0x02015b94) **proven** by byte match.

## 11. Evidence table

Generated by `tools/sdk_sigs.py table` from (i) the two byte-match proof runs (§7, §7.1),
(ii) the signature verification TSV and (iii) the earlier analysis TSVs; one line per function,
highest-confidence source wins, duplicate names resolved. Tier counts: 213 `proven-byte`,
313 `verified-sig`, 86 `inferred-high`, 254 `inferred-med`, 350 `inferred-low`. Copy at
`dsd_sigtest/sdk_functions.tsv`.

**Unverified rows.** Only `proven-byte` rows are independently reproduced from reference source
(`tools/verify_sdk.py` is the gate). `verified-sig` rows are ours in the sense of §5/§6 — the bytes
are this ROM's, the *name* is inherited — and every `inferred-*` row is **unverified**: it is a
single analysis pass's reading of strings, registers, call shapes and reference resemblance, with no
byte proof and no compiled source behind it. `inferred-high` is the tier that has survived
cross-checks like §10; `inferred-low` must not be treated as a name claim at all (two of its rows
were already refuted by byte matching — the `OSi_IrqTimer*` block, §15). Treat the range map of §9 as
proven (it comes from *density*, not from individual names) and the individual `inferred-*` names as
leads to be confirmed one at a time.

`address  name  size  mode  confidence  evidence`

```tsv
address	name	size	mode	confidence	evidence
0x2004800	_start	0x228	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2004a28	_start_HaltOnNtr_veneer	0xc	arm	inferred-low	inferred:SdkCrtMsl:low:arm veneer (ldr ip,=0x2005485; bx ip) called from _start only when OS_IsRunOnTwl fails; target is th
0x2004a48	init_cp15	0x84	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2004acc	init_cp15_mpu_regions	0x11c	arm	inferred-med	inferred:SdkCrtMsl:med:programs CP15 c6 protection regions 0-7 and c2/c3/c5 permissions, separate TWL/NTR (OS_IsRunOnTwl) t
0x2004be8	do_autoload	0x19c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2004d84	INITi_ShelterStaticInitializer	0x50	arm	inferred-med	inferred:SdkCrtMsl:med:appends null-terminated static-initializer pointer list (r0) to DTCM table at DTCM_END-0x40-0x40-0x4
0x2004dd4	INITi_CallStaticInitializers	0x54	arm	inferred-med	inferred:SdkCrtMsl:med:walks the DTCM sheltered table, blx each non-zero entry then zeroes it; called from _start right aft
0x2004e28	MIi_UncompressBackward	0xb4	arm	inferred-high	inferred:SdkCrtMsl:high:LZ77 backward decompressor (ldmdb header, flag byte bit7, len/disp decode), then DC/IC flush loop; b
0x2004edc	_start_AutoloadDoneCallback	0x4	arm	inferred-high	inferred:SdkCrtMsl:high:single bx lr, called (tail b) at end of do_autoload
0x2004ee0	NitroStartUp	0x4	arm	inferred-high	inferred:SdkCrtMsl:high:single bx lr, called from _start after _fp_init (empty NitroStartUp in crt0.c)
0x2004ee4	OSi_ReferSymbol	0x4	arm	inferred-high	inferred:SdkCrtMsl:high:single bx lr following NitroStartUp (void OSi_ReferSymbol(void*) in crt0.c)
0x2004ee8	OS_IsRunOnTwl	0x20	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2004f08	MI_CpuCopyFast	0x4c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2004f54	MI_CpuFillFast	0x5c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005084	NitroMain	0x3ec	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005470	TWL_thumb_bool_wrapper_02005470	0x12	thumb	inferred-low	inferred:SdkCrtMsl:low:thumb stub: bl 0x2187338 (outside arm9.bin, autoload region), returns (r0!=0); single caller in game
0x2005484	_start_HaltOnNtr_loop	0x2	thumb	inferred-low	inferred:SdkCrtMsl:low:thumb 'b .' infinite loop, target of the veneer at 0x2004a28
0x2005488	abort	0x28	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20054b0	exit	0x44	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20054f4	__exit	0x11c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005610	free	0x18	arm	inferred-med	inferred:SdkCrtMsl:med:tail-call OS_FreeToHeap(arenaId=0, heap=-1, ptr) (mov r2,r0; mov r0,#0; sub r1,r0,#1; bx 0x2018b68)
0x2005628	operator_delete	0x14	arm	inferred-med	inferred:SdkCrtMsl:med:if(ptr!=NULL) free(ptr) (calls 0x2005610); C++ operator delete(void*)
0x200563c	__flush_all	0x64	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20056a0	abs	0xc	arm	inferred-high	inferred:SdkCrtMsl:high:cmp r0,#0; rsblt r0,r0,#0; bx lr
0x20056ac	__msl_assertion_failed	0x3c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20056e8	__convert_from_newlines	0x4	arm	inferred-high	inferred:SdkCrtMsl:high:single bx lr (binary/text conversion stub; __convert_to_newlines folded into same body), called from
0x20056ec	__prep_buffer	0x28	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005714	__flush_buffer	0x84	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005798	__fwrite	0x2a0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005a38	fflush	0xe4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005b1c	__msl_generic_count_bits64	0x94	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005bb0	__signbitd	0x1c	arm	inferred-high	inferred:SdkCrtMsl:high:tests bit31 of high word of double (arg in r0..r3 spilled), returns 0/1
0x2005bcc	__fpclassifyd	0x70	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005c3c	mbtowc	0x1c	arm	inferred-med	inferred:SdkCrtMsl:med:thunk: (*_current_locale.ctype_cmpt->decode)(pwc,s,n) via 0x20df74c[8][0]
0x2005c58	__mbtowc_noconv	0x38	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005c90	__wctomb_noconv	0x14	arm	inferred-high	inferred:SdkCrtMsl:high:if(!s) return 0; *s=wc; return 1
0x2005ca4	wctomb	0x1c	arm	inferred-med	inferred:SdkCrtMsl:med:thunk via 0x20df74c[8][4] (ctype_cmpt encode function)
0x2005cc0	mbstowcs	0x88	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005d48	wcstombs	0x78	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005dc0	memcpy	0x20	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005de0	memset	0x14	arm	inferred-high	inferred:SdkCrtMsl:high:calls __fill_mem then returns original dst
0x2005df4	memchr	0x2c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005e20	__memrchr	0x2c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005e4c	memcmp	0x40	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005e8c	__fill_mem	0xac	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2005f38	parse_format	0x50c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2006444	long2str	0x250	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2006694	longlong2str	0x2d4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2006968	double2hex	0x4ac	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2006e14	round_decimal	0x114	arm	inferred-high	inferred:SdkCrtMsl:high:decimal digit-string round-up helper w/o callees (called by float2str)
0x2006f28	float2str	0x710	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2007638	__pformatter	0x8b0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2007ee8	__FileWrite	0x2c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2007f14	__StringWrite	0x44	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2007f58	printf	0x128	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2008080	vsnprintf	0x64	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20080e4	sprintf	0x2c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2008110	__msl_runtime_constraint_violation_s	0x28	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2008138	ignore_handler_s	0x4	arm	inferred-high	inferred:SdkCrtMsl:high:single bx lr default constraint handler
0x200813c	raise	0x128	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2008264	strlen	0x1c	arm	inferred-high	inferred:SdkCrtMsl:high:mvn r2,#0; ldrb loop; return count
0x2008280	strcpy	0xc8	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2008348	strncpy	0x50	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2008398	strchr	0x38	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20083d0	fwide	0x70	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2008440	wmemcpy	0x10	arm	inferred-high	inferred:SdkCrtMsl:high:shl r2,#1; tail-call memcpy (0x2005dc0)
0x2008450	wmemchr	0x28	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2008478	parse_format_wchar	0x518	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2008990	long2str_wchar	0x24c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2008bdc	longlong2str_wchar	0x2d8	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2008eb4	double2hex_wchar	0x3c0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2009274	round_decimal_wchar	0x114	arm	inferred-high	inferred:SdkCrtMsl:high:wide-string decimal round-up helper
0x2009388	float2str_wchar	0x5f8	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2009980	__wpformatter	0x964	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200a2e4	__wStringWrite	0x40	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200a324	swprintf	0x28	arm	inferred-high	inferred:SdkCrtMsl:high:va_start then vswprintf(buf,n,fmt,args)
0x200a34c	vswprintf	0x60	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200a3ac	wcslen	0x1c	arm	inferred-high	inferred:SdkCrtMsl:high:ldrh loop counting to 0
0x200a3c8	wcscpy	0x20	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200a3e8	wcschr	0x34	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200a41c	__must_round	0x6c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200a488	__dorounddecup	0x50	arm	inferred-high	inferred:SdkCrtMsl:high:carry-propagating +1 on decimal digit array, bumps exp on overflow
0x200a4d4	__dorounddecup_tail	0x0	?	inferred-med	inferred:SdkCrtMsl:med:unreachable trailing bx lr after b-loop of __dorounddecup (present in ref asm too); dsd split it out
0x200a4d8	__rounddec	0x40	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200a518	__ull2dec	0xc4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200a5dc	__timesdec	0x180	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200a75c	__str2dec	0x9c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200a7f8	__two_exp	0x380	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200ab78	__num2dec_internal	0x180	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200acf8	__num2dec	0xac	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200ada4	copysign	0x28	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200adcc	fabs	0x20	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200adec	frexp	0xc0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200aeac	ldexp	0x260	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200b10c	_ExitProcess	0xc	arm	inferred-high	inferred:SdkCrtMsl:high:ldr ip,=sys_exit; bx ip (matches RUNTIME_NITRO_eabi_init _ExitProcess)
0x200b118	sys_writec	0x4	arm	inferred-med	inferred:SdkCrtMsl:med:bx lr (semihost writec stubbed out), called by __write_console
0x200b11c	sys_write0	0x4	arm	inferred-med	inferred:SdkCrtMsl:med:bx lr (semihost write0 stub), called by __write_console
0x200b120	sys_readc	0x8	arm	inferred-high	inferred:SdkCrtMsl:high:mov r0,#0; bx lr (stubbed sys_readc), called by __read_console
0x200b128	sys_exit	0x4	arm	inferred-high	inferred:SdkCrtMsl:high:bx lr (stubbed sys_exit), target of _ExitProcess
0x200b12c	__read_console	0x50	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200b17c	__write_console	0x44	arm	inferred-med	inferred:SdkCrtMsl:med:null-terminates last char, sys_write0 + sys_writec; variant of ref __write_console
0x200b1c0	__close_console	0x8	arm	inferred-high	inferred:SdkCrtMsl:high:mov r0,#0; bx lr
0x200b1c8	__cweh_ReadSignedVarInt	0x84	arm	inferred-med	inferred:SdkCrtMsl:med:EH table varint decode (bit0/1/2 length prefix) with ldrsb sign extension
0x200b24c	__cweh_ReadUnsignedVarInt	0x84	arm	inferred-med	inferred:SdkCrtMsl:med:same as 0x200b1c8 but unsigned (ldrb, lsr)
0x200b2d0	__cweh_BinarySearchFunctionTable	0x64	arm	inferred-med	inferred:SdkCrtMsl:med:binary search over 12-byte {start,size|flag,ptr} entries for pc
0x200b334	__cweh_FindFunctionExceptionInfo	0x108	arm	inferred-med	inferred:SdkCrtMsl:med:gets table range via 0x200ca38, binary searches 12-byte entries (/12 via 0x2aaaaaab), decodes header
0x200b43c	__cweh_GetActionOpcode	0x1c	arm	inferred-med	inferred:SdkCrtMsl:med:returns *(ctx+8) & 0x1f (0 if null)
0x200b458	__cweh_SkipAction	0x2bc	arm	inferred-med	inferred:SdkCrtMsl:med:switch over exception action opcodes 0..0x13 advancing ctx+8 by varint operands; returns 0xff at end
0x200b714	__cweh_ExecuteCleanupActions	0x82c	arm	inferred-med	inferred:SdkCrtMsl:med:switch over the same opcodes but blx destructor(obj,-1) for local/array/heap objects, _u32_div_f for
0x200bf40	__cweh_ExecuteCleanupActions_tail	0x8	arm	inferred-low	inferred:SdkCrtMsl:low:shared epilogue (add sp,#0xa4; pop) split from 0x200b714
0x200bf48	__cweh_FindCatchAction	0x154	arm	inferred-med	inferred:SdkCrtMsl:med:copies frame ctx to stack (0x8c bytes), loops SkipAction until catch-action (opcode 0x0e) and record
0x200c09c	__cweh_MatchCatchTypeList	0x80	arm	inferred-med	inferred:SdkCrtMsl:med:iterates handler type entries (u32 LE) calling __cweh_MatchTypeName
0x200c11c	__cweh_EnterCatchBlock	0x60	arm	inferred-med	inferred:SdkCrtMsl:med:runs cleanups then stores exception object/type/dtor into frame slot, jumps to handler via 0x200ca80
0x200c17c	__cweh_FindHandler	0x1dc	arm	inferred-med	inferred:SdkCrtMsl:med:steps actions until opcode 0x0d (try-catch) matching type, returns action pointer
0x200c358	__cweh_SaveCatchInfo	0x5c	arm	inferred-med	inferred:SdkCrtMsl:med:stores {location,type,dtor,ptr} into frame slot; special case for pointer-throw types starting with 
0x200c3b4	__cweh_ThrowImpl	0xf4	arm	inferred-med	inferred:SdkCrtMsl:med:core of throw/rethrow: find frame info via pc, parse header, find handler, unwind, enter catch; call
0x200c4a8	__end_catch	0x28	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200c4d0	__call_static_initializers	0x30	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200c500	__destroy_global_chain	0x44	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200c544	dthandler	0xc	arm	inferred-med	inferred:SdkCrtMsl:med:default terminate handler: veneer to abort; stored at __terminate_handler (0x20dfaa0)
0x200c550	duhandler	0xc	arm	inferred-med	inferred:SdkCrtMsl:med:default unexpected handler: veneer to terminate (0x200c55c); stored at 0x20dfaa4
0x200c55c	terminate	0x18	arm	inferred-high	inferred:SdkCrtMsl:high:(*__terminate_handler)() via 0x20dfaa0; 5 callers in EH code
0x200c574	__register_global_object	0x20	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200c594	__cweh_MatchTypeName	0x1b4	arm	inferred-med	inferred:SdkCrtMsl:med:compares mangled type-name strings ('P','K','V','R' qualifiers, '!' delimited, '*' prefix) for catch
0x200c748	operator_delete_array	0x14	arm	inferred-low	inferred:SdkCrtMsl:low:if(p) operator delete(p) (calls 0x2005628); 43 callers (used by delete[]/dtor thunks)
0x200c75c	__destroy_arr_range	0x48	arm	inferred-low	inferred:SdkCrtMsl:low:dtor loop destroying elements from hi down to lo (size in r2) with sp registered in EH frame
0x200c7a4	__destroy_arr_range_catch	0x14	arm	inferred-low	inferred:SdkCrtMsl:low:landing pad: terminate(); __end_catch(frame) belongs to 0x200c75c
0x200c7b8	__construct_array	0xb0	arm	inferred-med	inferred:SdkCrtMsl:med:for n elements blx ctor(p); p+=size; with dtor!=0 uses try-frame and on exception calls destroy-rang
0x200c868	__destroy_arr	0x48	arm	inferred-med	inferred:SdkCrtMsl:med:p=block+n*size; loop {p-=size; dtor(p);} with EH frame around; 5 callers
0x200c8b0	__destroy_arr_catch	0x14	arm	inferred-low	inferred:SdkCrtMsl:low:landing pad: terminate(); __end_catch(frame) belongs to 0x200c868
0x200c8c4	std_type_info_dtor_base	0x4	arm	inferred-low	inferred:SdkCrtMsl:low:empty bx lr; called by type_info dtors
0x200c8c8	std::type_info::~type_info	0x14	arm	inferred-med	inferred:SdkCrtMsl:med:D1 dtor; vtable 0x20dfaf0 slot0; typeinfo string 'std::type_info' at 0x20dfac8
0x200c8dc	std::type_info::~type_info_deleting	0x1c	arm	inferred-med	inferred:SdkCrtMsl:med:D0 dtor: base dtor + operator_delete_array; vtable 0x20dfaf0 slot1
0x200c8f8	__cxxabiv1::__class_type_info::~__class_type_info_base	0x14	arm	inferred-low	inferred:SdkCrtMsl:low:calls type_info base dtor; called by __class_type_info dtors
0x200c90c	__cxxabiv1::__class_type_info::~__class_type_info	0x14	arm	inferred-med	inferred:SdkCrtMsl:med:vtable 0x20dfae0 slot0 (typeinfo '__cxxabiv1::__class_type_info' at 0x20dfaf8)
0x200c920	__cxxabiv1::__class_type_info::~__class_type_info_deleting	0x1c	arm	inferred-med	inferred:SdkCrtMsl:med:vtable 0x20dfae0 slot1: dtor + delete
0x200c93c	__cweh_RestoreCalleeSavedRegs	0x5c	arm	inferred-med	inferred:SdkCrtMsl:med:loops 16 regs by mask [ctx+0x68], pops saved values from frame into ctx+0x1c.. and returns [ctx+0x54
0x200c998	__cweh_ParseFrameHeader	0xa0	arm	inferred-med	inferred:SdkCrtMsl:med:decodes function header flags (0x40/0x20/0x80) and two varints into ctx+0x60/0x64, sets frame base c
0x200ca38	__cweh_GetExceptionTableRange	0x20	arm	inferred-med	inferred:SdkCrtMsl:med:stores 0x20c8cfc into ctx+0xc/+0x10 (table start/end), returns 1
0x200ca58	__cweh_SkipFrameHeader	0x28	arm	inferred-med	inferred:SdkCrtMsl:med:reads flag byte then 1-2 varints, discarding results
0x200ca80	__cweh_JumpToHandler	0x30	arm	inferred-med	inferred:SdkCrtMsl:med:reloads r4-r11, sp from ctx and bx r2 (resume at catch/cleanup handler)
0x200cab0	__rethrow	0x4c	arm	inferred-med	inferred:SdkCrtMsl:med:saves r4-r11/sp/lr into a ThrowContext with catchinfo {0,0,0} and branches to __cweh_ThrowImpl
0x200cafc	_dadd	0x318	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200ce2c	_dsub	0x3b4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200d1e0	_dmul	0x364	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200d544	_dls	0x9c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200d5e0	_deq	0x8c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200d66c	_dneq	0x8c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200d6f8	_ffltu	0x48	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200d740	_ll_mod	0x1c0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200d900	_ll_udiv	0x48	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200d948	_s32_div_f	0x20c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200db54	_u32_div_f	0x1e4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200dd38	_ffixu	0x40	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200dd78	_ll_ufrom_d	0x8c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200de04	_fp_init	0x4	arm	inferred-high	inferred:SdkCrtMsl:high:single bx lr; called from _start before NitroStartUp (RUNTIME_ieee_status.s)
0x200de08	TWL_thumb_guarded_stub_0200de08	0x20	thumb	inferred-low	inferred:SdkCrtMsl:low:thumb: if(!OS_IsRunOnTwl()[0x2017fcc]) OS_Terminate[0x2019dd4]; tail bl 0x21876f4 (3 args)
0x200de28	TWL_thumb_guarded_stub_0200de28	0x24	thumb	inferred-low	inferred:SdkCrtMsl:low:same guard pattern then blx 0x2187720 (4 args)
0x200de4c	TWL_thumb_guarded_stub_0200de4c	0x18	thumb	inferred-low	inferred:SdkCrtMsl:low:same guard pattern then bl 0x21876fc (1 arg)
0x200de64	TWL_thumb_guarded_stub_0200de64	0x20	thumb	inferred-low	inferred:SdkCrtMsl:low:same guard pattern then bl 0x2187708 (3 args)
0x200de84	TWL_thumb_guarded_stub_0200de84	0x1c	thumb	inferred-low	inferred:SdkCrtMsl:low:same guard pattern then bl 0x218770c (2 args)
0x200dea0	TWL_thumb_guarded_stub_0200dea0	0x20	thumb	inferred-low	inferred:SdkCrtMsl:low:same guard pattern then bl 0x2187718 (3 args)
0x200dec0	TWL_thumb_guarded_stub_0200dec0	0x1c	thumb	inferred-low	inferred:SdkCrtMsl:low:same guard pattern then bl 0x218771c (2 args)
0x200dedc	RTCi_ReadRawDataCallback_0200dedc	0x78	arm	inferred-low	inferred:SdkCrtMsl:low:reads request block (0x201a468) cmd [0x14]==0x10/0x11/0x12 and copies 3 bytes/2 bytes from RTC share
0x200df54	RTC_result_status_0200df54	0x1c	arm	inferred-low	inferred:SdkCrtMsl:low:returns 0 if byte flag 0x21277d4 set else 3; next module (RTC-like)
0x200df70	RTC_tail_thunk_0200df70	0xc	arm	inferred-low	inferred:SdkCrtMsl:low:ldr ip,=0x201e498; bx ip veneer; next module
0x200df7c	RTC_PxiInit_0200df7c	0x84	arm	inferred-low	inferred:SdkCrtMsl:low:OS_InitMutex-like 0x20181cc, sets up 0x21277e0 struct with 0x800-byte stack region, waits PXI_IsCall
0x200e000	FATFSi_SendCommandBuffer	0x38	arm	inferred-med	inferred:SdkOsCore:med:DC_Store/Flush(buf,0x800) then PXI_SendWordByFifo(tag 0x14, addr>>5, 0) retry loop; thunk 0x200e214 
0x200e038	FATFSi_PxiRecvCallback	0x28	arm	inferred-med	inferred:SdkOsCore:med:(tag,data,err): data<<5 >= 0x2000000 -> response block handler 0x200e220, else small event code forw
0x200e060	FATFSi_GetCommandOwnerId	0x20	arm	inferred-med	inferred:SdkOsCore:med:returns 0x80000000 in IRQ mode (OS_GetProcMode==0x12) else OSi_ThreadInfo.current ([0x2129938+4])
0x200e080	FATFSi_RegisterThreadBuffer	0x48	arm	inferred-low	inferred:SdkOsCore:low:links 0x810-byte buffer (owner id +0x800, destructor cb +0x804, arg +0x808, next +0x80c) into list a
0x200e0c8	FATFSi_AllocCommandBuffer	0xdc	arm	inferred-med	inferred:SdkOsCore:med:looks up current thread's 0x800-byte command buffer in per-thread list, panics via 0x20181f0 if none
0x200e1a4	FATFSi_AllocCommandBufferEx	0x48	arm	inferred-low	inferred:SdkOsCore:low:same as 0x200e0c8 but IRQ-mode path uses the static IRQ buffer [0x21277e0+0x68]
0x200e1ec	FATFSi_FreeCommandBuffer	0x28	arm	inferred-low	inferred:SdkOsCore:low:if buf == static IRQ buffer [+0x64] calls 0x2018240 (OS_Panic-like) else returns
0x200e214	FATFSi_SendCommand	0xc	arm	inferred-med	inferred:SdkOsCore:med:thunk: ldr ip,=0x200e000; bx ip (25 callers = FATFS wrappers)
0x200e220	FATFSi_ResponseHandler	0x10c	arm	inferred-med	inferred:SdkOsCore:med:DC_Invalidate(req,0x800), finds pending request in list, completes it, runs per-thread destructor ca
0x200e32c	FATFSi_WaitCommandDone	0xb4	arm	inferred-med	inferred:SdkOsCore:med:spins: unlinks request from pending list 0x2127828, OS_SleepThread(0x2127820) (or SVC_WaitByLoop(0x2
0x200e3e0	FATFSi_SendInitCommand	0x4c	arm	inferred-low	inferred:SdkOsCore:low:command 0x80000000 (init): 3 words {0,0,arg}; [0x10],[0x14] filled by 0x201e498 (two 32-bit globals)
0x200e42c	FATFSi_SetThreadCommandBuffer	0x88	arm	inferred-low	inferred:SdkOsCore:low:links (r1!=0) or unlinks (r1==0) buffer r0 in list [0x21277e0+4] keyed by current thread, IRQs off
0x200e4b4	FATFSi_CopyStringTerminated	0x20	arm	inferred-low	inferred:SdkOsCore:low:strncpy-like (0x201d804) then dst[n-1]=0
0x200e4d4	FATFSi_CopyDriveNameUtf16ToAscii	0x4c	arm	inferred-low	inferred:SdkOsCore:low:narrow u16 chars up to 15 until ':' (0x3a), append ':' and NUL
0x200e520	FATFSi_CopyUtf16Terminated	0x48	arm	inferred-low	inferred:SdkOsCore:low:copy u16 chars until NUL or n-1, then NUL-terminate
0x200e568	FATFS_IsInitialized	0x10	arm	inferred-low	inferred:SdkOsCore:low:returns flag [0x2128920]
0x200e578	FATFS_Init	0x80	arm	inferred-med	inferred:SdkOsCore:med:if flag[0x2128920]==0: saves IME, calls 0x200df7c (PXI init, waits PXI_IsCallbackReady(0x14)), clear
0x200e5f8	FATFSi_GetInitParam	0x10	arm	inferred-low	inferred:SdkOsCore:low:returns *[0x20dfb40]
0x200e608	FATFS_Cmd19_NoArg	0x3c	arm	inferred-low	inferred:SdkOsCore:low:FATFS command 0x19 no args, returns (result==0); IRQ-safe alloc variant 0x200e1a4
0x200e644	FATFS_Cmd1A_NoArg	0x3c	arm	inferred-low	inferred:SdkOsCore:low:FATFS command 0x1a no args, returns (result==0)
0x200e680	FATFS_Cmd0F_Arg1	0x44	arm	inferred-low	inferred:SdkOsCore:low:FATFS command 0x0f, 1 arg at +0x10, returns bool
0x200e6c4	FATFS_Cmd10_3Args_Ret	0x54	arm	inferred-low	inferred:SdkOsCore:low:FATFS command 0x10 (handle,buf,len)-shaped, returns [+0x18] (probably ReadFile)
0x200e718	FATFS_Cmd11_3Args_Ret	0x54	arm	inferred-low	inferred:SdkOsCore:low:FATFS command 0x11 same shape as 0x10, returns [+0x18] (probably WriteFile)
0x200e76c	FATFS_Cmd1D_3Args	0x54	arm	inferred-low	inferred:SdkOsCore:low:FATFS command 0x1d, 3 args, returns bool
0x200e7c0	FATFS_SeekFile	0x58	arm	inferred-low	inferred:SdkOsCore:low:FATFS command 0x12 (3 args), returns [+0x14] or -1 (0x12-0x13) => position result, seek-shaped
0x200e818	FATFS_Cmd13_Arg1	0x44	arm	inferred-low	inferred:SdkOsCore:low:FATFS command 0x13, 1 arg, bool (close/flush-shaped)
0x200e85c	FATFS_Cmd14_Arg1_Ret	0x48	arm	inferred-low	inferred:SdkOsCore:low:FATFS command 0x14, 1 arg, returns [+0x14] or -1 (length/tell-shaped)
0x200e8a4	FATFS_Cmd15_2Args	0x4c	arm	inferred-low	inferred:SdkOsCore:low:FATFS command 0x15, 2 args, bool
0x200e8f0	FATFS_Cmd17_Arg1	0x44	arm	inferred-low	inferred:SdkOsCore:low:FATFS command 0x17, 1 arg, bool
0x200e934	FATFS_Cmd1E_NameWithSeed	0x8c	arm	inferred-low	inferred:SdkOsCore:low:command 0x1e: string arg copied to +0x10 (0x116), plus 0x20 bytes from 0x2019d08 hardware-entropy ga
0x200e9c0	FATFS_GetDriveResource	0x7c	arm	inferred-low	inferred:SdkOsCore:low:command 4: UTF-16 path -> ':'-terminated drive name (0x200e4d4), returns 0x24-byte struct copied fro
0x200ea3c	FATFS_Cmd06_PathGetInfo	0x78	arm	inferred-low	inferred:SdkOsCore:low:command 6: UTF-16 path (0x116) in, 0x230-byte info struct out from +0x240 (FileInfo-shaped)
0x200eab4	FATFS_Cmd07_PathSetInfo	0x74	arm	inferred-low	inferred:SdkOsCore:low:command 7: UTF-16 path in +0x10, 0x230-byte info struct in to +0x240
0x200eb28	FATFS_Cmd08_OpenFile	0x74	arm	inferred-low	inferred:SdkOsCore:low:command 8: (path, handle, mode-string(0x10) at +0x14, path at +0x24) => OpenFile(handle,path,mode)-s
0x200eb9c	FATFS_Cmd09_Path	0x58	arm	inferred-low	inferred:SdkOsCore:low:command 9: single UTF-16 path (delete/mkdir-shaped)
0x200ebf4	FATFS_Cmd0A_TwoPaths	0x6c	arm	inferred-low	inferred:SdkOsCore:low:command 0xa: two UTF-16 paths (+0x10, +0x23c) (rename-shaped)
0x200ec60	FATFS_Cmd0B_PathAndMode	0x6c	arm	inferred-low	inferred:SdkOsCore:low:command 0xb: string (0x10) at +0x10 + UTF-16 path at +0x20
0x200eccc	FATFS_Cmd0C_Path	0x58	arm	inferred-low	inferred:SdkOsCore:low:command 0xc: single UTF-16 path
0x200ed24	FATFS_Cmd0D_TwoPaths	0x70	arm	inferred-low	inferred:SdkOsCore:low:command 0xd: two UTF-16 paths (+0x10, +0x23c)
0x200ed94	FATFS_Cmd0E_ModeAndPath	0x68	arm	inferred-low	inferred:SdkOsCore:low:command 0xe: string(0x10)+path(+0x24), returns [+0x10]
0x200edfc	FATFS_Cmd16_ModeAndPath	0x68	arm	inferred-low	inferred:SdkOsCore:low:command 0x16: same shape as 0xe, returns [+0x10]
0x200ee64	FATFS_Cmd18_HandleGetInfo	0x64	arm	inferred-low	inferred:SdkOsCore:low:command 0x18: 1 arg in, 0x230-byte struct out from +0x14 (FindNext-shaped)
0x200eec8	CP_SaveContext	0x40	arm	proven-byte	proven:byte-identical CP_context.c@dsi/1.2p1
0x200ef08	CPi_RestoreContext	0x3c	arm	proven-byte	proven:byte-identical CP_context.c@dsi/1.2p1
0x200ef44	FSi_IsArchiveLevelCommand	0x28	arm	inferred-low	inferred:SdkOsCore:low:cmd-9 <= 0x1a and bit test against 0x400030f => cmds 9,10,11,12,17,18,35 (Activate/Idle/Suspend/Resu
0x200ef6c	FSi_ReleaseCommand	0xa4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200f010	FSi_WaitAsyncCommandResult	0x58	arm	inferred-low	inferred:SdkOsCore:low:if ret==0x100 (PROC_ASYNC) sleeps on file queue until stat&8, clears it, returns file->error
0x200f068	FSi_InvokeArchiveInterface	0x380	arm	inferred-med	inferred:SdkOsCore:med:switch(cmd<0x23) unpacking file->arg (+0x10) into call of arc->vtbl[cmd] (vtbl=[arc+0x24]); NULL slo
0x200f3e8	FSi_NextCommand	0x1ac	arm	inferred-med	inferred:SdkOsCore:med:handles canceling flag (0x20), archive suspend/running bits, sends Activate(9)/Idle(10) via 0x200f06
0x200f594	FSi_ExecuteAsyncCommand	0x84	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200f618	FSi_ExecuteSyncCommand	0x84	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200f69c	FSi_SendCommand	0x138	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200f7d4	FS_FindArchive	0x8c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200f860	FS_GetArchiveResultCode	0x68	arm	inferred-med	inferred:SdkOsCore:med:finds archive for path string in list, else resolves path via 0x200f9fc; returns arc->[+0x1c] result
0x200f8c8	FS_ChangeDir	0xd4	arm	inferred-med	inferred:SdkOsCore:med:0x200f9fc path resolve, stores current-archive/dir-pos/cwd string (0x2128a34, 0x104), issues FINDPAT
0x200f99c	FSi_AppendPathComponent	0x60	arm	inferred-low	inferred:SdkOsCore:low:bounded strncpy-with-overflow-flag helper used by path resolver (dst,dstsize,src,srclen,&overflow)
0x200f9fc	FSi_ResolvePath	0x2e8	arm	inferred-med	inferred:SdkOsCore:med:parses [archive:]path with '/' and '\\' separators, SJIS lead-byte handling, '.' and '..', builds ab
0x200fce4	FS_InitFile	0x24	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200fd08	FS_RegisterArchiveName	0x100	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200fe08	FS_ReleaseArchiveName	0xac	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200feb4	FSi_GetArchiveNamePtr	0x10	arm	inferred-low	inferred:SdkOsCore:low:if name byte[3]!=0 returns [arc] pointer else arc itself (inline name)
0x200fec4	FS_MountArchive	0x48	arm	inferred-med	inferred:SdkOsCore:med:stores userdata [+0x20] and vtbl [+0x24], issues command 0x11 (Mount) via FSi_InvokeArchiveInterface
0x200ff0c	FS_UnloadArchive	0xc0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x200ffcc	FS_SuspendArchive	0x90	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201005c	FS_ResumeArchive	0x5c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20100b8	FS_NotifyArchiveAsyncEnd	0x6c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2010124	FS_WaitAsync	0xa4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20101c8	FSi_FindPathTrailBytePos	0x40	arm	inferred-low	inferred:SdkOsCore:low:scans backwards over SJIS trail/lead pairs (b^0x20)-0xa1<0x3c to locate last char boundary
0x2010208	FSi_FindPathSeparator	0x54	arm	inferred-low	inferred:SdkOsCore:low:advances (SJIS-aware) until '\0','/' or '\\', returns index
0x201025c	FSi_FindLastPathSeparator	0x34	arm	inferred-low	inferred:SdkOsCore:low:loop of 0x20101c8 until '/' or '\\' found, returns index or <0
0x2010290	FSi_TrimPathLastComponent	0x44	arm	inferred-low	inferred:SdkOsCore:low:strlen (0x201d96c) then finds last separator and NUL-terminates there, returns new length
0x20102d4	FSi_InitCommandFile	0x2c	arm	inferred-low	inferred:SdkOsCore:low:clears 0x48-byte temp FSFile and sets stat=0x2300 (cmd 0x23); used on stack by 26 callers
0x2010300	FS_CreateFile	0x74	arm	inferred-med	inferred:SdkOsCore:med:path resolve then cmd 0x14 (CreateFile) with {archive,path,permission}, sync; TwlSDK FSArchiveInterf
0x2010374	FS_DeleteFile	0x6c	arm	inferred-med	inferred:SdkOsCore:med:path resolve then cmd 0x15 (DeleteFile), sync
0x20103e0	FS_GetPathInfo	0x74	arm	inferred-med	inferred:SdkOsCore:med:path resolve then cmd 0x17 (GetPathInfo) with out ptr; used by mkdir-p to test attr&0x100 (directory
0x2010454	FS_CreateDirectory	0x74	arm	inferred-med	inferred:SdkOsCore:med:path resolve then cmd 0x19 (CreateDirectory) with permission arg
0x20104c8	FS_DeleteDirectory	0x6c	arm	inferred-med	inferred:SdkOsCore:med:path resolve then cmd 0x1a (DeleteDirectory)
0x2010534	FSi_MakeFullPath	0x80	arm	inferred-low	inferred:SdkOsCore:low:resolves path, then memmoves buffer to insert 'archive:/' prefix (name ':' '/')
0x20105b4	FS_CreateDirectoryAuto	0x124	arm	inferred-med	inferred:SdkOsCore:med:makes full path; walks back over components with FS_GetPathInfo until an existing dir, then creates 
0x20106d8	FS_CreateFileAuto	0x50	arm	inferred-med	inferred:SdkOsCore:med:FS_CreateDirectoryAuto(parent) then FS_CreateFile(path,permission); on failure calls 0x2010728 (clea
0x2010728	FS_DeleteDirectoryAuto	0x1e8	arm	inferred-med	inferred:SdkOsCore:med:recursive delete: FS_OpenDirectory(0x2010dcc)/ReadDirectory(0x2010e78)/FS_DeleteFile, skips '.' '..'
0x2010910	FS_GetArchiveResource	0x60	arm	inferred-med	inferred:SdkOsCore:med:path resolve then cmd 0x1c (GetArchiveResource) with out pointer
0x2010970	FSi_CalcPathEntryClusterBytes	0xb8	arm	inferred-low	inferred:SdkOsCore:low:walks path components, per component uses (len+12)/13 LFN entries (mul 0x4ec4ec4f) * 32 bytes aligne
0x2010a28	FSi_ReserveArchiveResource	0x84	arm	inferred-low	inferred:SdkOsCore:low:size = clusterSize*clusters ([+0x20]*[+0x24]); required bytes = align(r2)+0x2010970(path); if <= ava
0x2010aac	FS_SetFileLength	0x30	arm	inferred-med	inferred:SdkOsCore:med:file->arg=&len, cmd 0x1f (SetFileLength), sync; returns file->error
0x2010adc	FS_OpenFileDirect	0x40	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2010b1c	FS_OpenFileEx	0x84	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2010ba0	FS_CloseFile	0x14	arm	inferred-high	inferred:SdkOsCore:high:thunk: FSi_SendCommand(file, 8=CLOSEFILE, sync=1)
0x2010bb4	FS_SetSeekCache	0x2c	arm	inferred-med	inferred:SdkOsCore:med:cmd 0x22 with 2 args {buf,size} (SetSeekCache), sync
0x2010be0	FS_GetFileLength	0x58	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2010c38	FS_SeekFile	0x4c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2010c84	FS_ReadFile	0x58	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2010cdc	FS_ReadFileAsync	0x78	arm	inferred-med	inferred:SdkOsCore:med:clamps len to length-pos using fast pos/length, cmd 0 with sync=0 (async)
0x2010d54	FS_WriteFileAsync	0x78	arm	inferred-med	inferred:SdkOsCore:med:same clamp as ReadFileAsync, cmd 1 (WRITEFILE) sync=0
0x2010dcc	FS_OpenDirectory	0x84	arm	inferred-med	inferred:SdkOsCore:med:path resolve, cmd 0x20 (OPENDIRECTORY) with {dirpos,path,mode}, on fail file->arc=NULL
0x2010e50	FS_CloseDirectory	0x28	arm	inferred-med	inferred:SdkOsCore:med:FSi_SendCommand(file, 0x21=CLOSEDIRECTORY, sync)
0x2010e78	FS_ReadDirectory	0x64	arm	inferred-med	inferred:SdkOsCore:med:memset 4 bytes of entry, sets [+0x16c]=-1, cmd 3 (READDIR) sync
0x2010edc	FS_OpenFile	0x10	arm	inferred-high	inferred:SdkOsCore:high:thunk: FS_OpenFileEx(file, path, mode=1 (read))
0x2010eec	FS_GetLength	0xc	arm	inferred-low	inferred:SdkOsCore:low:thunk to FS_GetFileLength (0x2010be0), alias
0x2010ef8	FSi_AllocPathBuffer	0xe4	arm	inferred-low	inferred:SdkOsCore:low:one-time init of 4 x 0x22c wide-path buffers + OS_MessageQueue (0x2017fd4/0x2017ffc), OS_ReceiveMess
0x2010fdc	FSi_FreePathBuffer	0x20	arm	inferred-low	inferred:SdkOsCore:low:OS_SendMessage(queue 0x2128b4c, buf) if buf!=NULL
0x2010ffc	FSi_ConvertSjisToUnicode	0x14	arm	inferred-low	inferred:SdkOsCore:low:wrapper passing 5th stack arg to 0x201e4c4 (STD sjis->unicode)
0x2011010	FSi_ConvertUnicodeToSjis	0x14	arm	inferred-low	inferred:SdkOsCore:low:wrapper passing 5th stack arg to 0x201e6f8 (STD unicode->sjis)
0x2011024	FSi_InitRomArchiveInfoTwl	0x70	arm	inferred-low	inferred:SdkOsCore:low:sets 0x212941c fields to -1 or 0 depending on 0x20197d8()==2, magic 0xdec00621, FS_FindArchive("rom"
0x2011094	FS_SeekReadFile	0x38	arm	inferred-low	inferred:SdkOsCore:low:if file: FS_SeekFile(file,r2,0) then FS_ReadFile(file,r1,r3); returns r3 (used as read callback in 0
0x20110cc	FSi_ReadTable	0x60	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201112c	FSi_SeekDirDirect	0x2c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2011158	FSi_SeekDirCommand	0x9c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20111f4	FSi_ReadDirCommand	0x12c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2011320	FSi_FindPathCommand	0x214	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2011534	FSi_GetPathCommand	0x37c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20118b0	FSi_OpenFileFastCommand	0x88	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2011938	FSi_OpenFileDirectCommand	0x24	arm	proven-byte	proven:byte-identical FS_command_default.c@dsi/1.2p1
0x201195c	FSi_ReadFileCommand	0x30	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201198c	FSi_WriteFileCommand	0x30	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20119bc	FSi_CloseFileCommand	0x8	arm	inferred-high	inferred:SdkOsCore:high:fsi_default_command[8..12] return 0 (success)
0x20119c4	FSi_TranslateCommand	0xd0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2011a94	FSi_RomArchive_ReadFile	0x44	arm	inferred-med	inferred:SdkOsCore:med:vtbl[0] of ROM archive interface (0x20c90fc): clamps len to file remaining, fills args, runs default
0x2011ad8	FSi_RomArchive_WriteFile	0x44	arm	inferred-med	inferred:SdkOsCore:med:vtbl[1]: same as ReadFile but default command 1
0x2011b1c	FSi_RomArchive_SeekDirectory	0x58	arm	inferred-med	inferred:SdkOsCore:med:vtbl[2]: stores id, arc, runs default cmd 2, on success sets file dir flags (bit 0x20)
0x2011b74	FSi_RomArchive_ReadDirectory	0x128	arm	inferred-med	inferred:SdkOsCore:med:vtbl[3]: default cmd 3 into stack entry, copies name, sets attr (dir bit 0x100), file size via FAT e
0x2011c9c	FSi_RomArchive_FindPath	0x8c	arm	inferred-med	inferred:SdkOsCore:med:vtbl[4]: builds temp FSFile, cmd 4, returns file id or dir id (u16) via out pointer
0x2011d28	FSi_RomArchive_GetPath	0x44	arm	inferred-med	inferred:SdkOsCore:med:vtbl[5]: default cmd 5 (GETPATH)
0x2011d6c	FSi_RomArchive_OpenFileFast	0x48	arm	inferred-med	inferred:SdkOsCore:med:vtbl[6]: default cmd 6, sets file flags (0x10) and file->arc
0x2011db4	FSi_RomArchive_OpenFileDirect	0x54	arm	inferred-med	inferred:SdkOsCore:med:vtbl[7]: default cmd 7, file flag 0x10
0x2011e08	FSi_RomArchive_CloseFile	0x30	arm	inferred-med	inferred:SdkOsCore:med:vtbl[8]: default cmd 8, clears file flags 0x30 and arc
0x2011e38	FSi_RomArchive_Activate	0x34	arm	inferred-med	inferred:SdkOsCore:med:vtbl[9]: temp FSFile, default cmd 9
0x2011e6c	FSi_RomArchive_Idle	0x34	arm	inferred-med	inferred:SdkOsCore:med:vtbl[10]: temp FSFile, default cmd 10
0x2011ea0	FSi_RomArchive_Suspend	0x34	arm	inferred-med	inferred:SdkOsCore:med:vtbl[11]: temp FSFile, default cmd 11
0x2011ed4	FSi_RomArchive_Resume	0x34	arm	inferred-med	inferred:SdkOsCore:med:vtbl[12]: temp FSFile, default cmd 12
0x2011f08	FSi_RomArchive_OpenFile	0x50	arm	inferred-med	inferred:SdkOsCore:med:vtbl[13]: FindPath (0x2011c9c) then OpenFileFast (0x2011d6c)
0x2011f58	FSi_RomArchive_SeekFile	0x6c	arm	inferred-med	inferred:SdkOsCore:med:vtbl[14]: origin 0/1/2 -> base top/pos/bottom, bounds check, returns 6 (range error) else sets pos
0x2011fc4	FSi_RomArchive_GetFileLength	0x1c	arm	inferred-med	inferred:SdkOsCore:med:vtbl[15]: *out = file bottom - top
0x2011fe0	FSi_RomArchive_GetFilePosition	0x1c	arm	inferred-med	inferred:SdkOsCore:med:vtbl[16]: *out = file pos - top
0x2011ffc	FSi_RomArchive_Unmount	0x30	arm	inferred-low	inferred:SdkOsCore:low:vtbl[18]: zeroes 7 words of [arc+0x20] ctx after 0x201276c
0x201202c	FSi_RomArchive_GetArchiveCaps	0xc	arm	inferred-low	inferred:SdkOsCore:low:vtbl[19]: *out=0, return 0
0x2012038	FSi_RomArchive_OpenDirectory	0x58	arm	inferred-med	inferred:SdkOsCore:med:vtbl[32]: FindPath then SeekDirectory (0x2011b1c)
0x2012090	FSi_RomArchive_CloseDirectory	0x18	arm	inferred-med	inferred:SdkOsCore:med:vtbl[33]: clears file flags 0x30 and arc
0x20120a8	FSi_RomArchive_GetPathInfo	0x12c	arm	inferred-med	inferred:SdkOsCore:med:vtbl[23]: FindPath twice (dir/file), fills 0x54-byte FSPathInfo (attr 0x100 dir, 0x400 flag, size fr
0x20121d4	FSi_RomArchive_GetArchiveResource	0x50	arm	inferred-low	inferred:SdkOsCore:low:vtbl[28]: fills out struct with zeros / max values (sub #0x80000001), first field from 0x20a3938()+0
0x2012224	FSi_ReadFileArchiveCallback	0x2c	arm	inferred-low	inferred:SdkOsCore:low:read_func for file-backed archive: base=[arc+0x20]->[0], delegates to 0x218b768
0x2012250	FSi_EmptyArchiveProc	0x14	arm	inferred-med	inferred:SdkOsCore:med:(file,cmd): returns 4 if cmd==1 else const; empty proc (pret FSi_EmptyArchiveProc shape)
0x2012264	FSi_LoadArchiveFromFile	0x158	arm	inferred-low	inferred:SdkOsCore:low:reads 0x378-byte header from file at 0x2129440 (seek 0/read), checks flag&1, FS_SetArchiveProc, FS_L
0x20123bc	FSi_ReadMemCallback	0x28	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20123e4	FSi_WriteMemCallback	0x2c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2012410	FS_LoadArchive	0x6c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201247c	FS_UnloadArchive_Thunk	0xc	arm	inferred-low	inferred:SdkOsCore:low:thunk to FS_UnloadArchive 0x200ff0c (alias)
0x2012488	FSi_GetFileLengthFast	0x40	arm	inferred-low	inferred:SdkOsCore:low:if arc vtbl==ROM vtbl (0x20c90fc): calls FSi_RomArchive_GetFileLength inline, returns success bool
0x20124c8	FSi_GetFilePositionFast	0x40	arm	inferred-low	inferred:SdkOsCore:low:same fast path for GetFilePosition
0x2012508	FSi_SeekFileFast	0x64	arm	inferred-low	inferred:SdkOsCore:low:if ROM vtbl: FSi_RomArchive_SeekFile inline, stores error/result code in file and arc [+0x1c]
0x201256c	FS_SetArchiveProc	0x20	arm	proven-byte	proven:byte-identical FS_archive.c@dsi/1.2p1
0x201258c	FS_LoadArchiveTables	0x140	arm	inferred-med	inferred:SdkOsCore:med:reads FAT/FNT size from arc, alloc/copy tables into r1 mem (ReadTable + 0x2015b94 fill), sets table-
0x20126cc	FS_UnloadArchiveTables	0x84	arm	inferred-med	inferred:SdkOsCore:med:suspends archive (0x200ffcc), unload state, resumes (0x201005c), returns previous table pointer
0x2012750	FSi_GetArchiveBase	0xc	arm	inferred-low	inferred:SdkOsCore:low:return [[arc+0x20]+0]
0x201275c	FS_GetArchiveOffset	0x10	arm	inferred-high	inferred:SdkOsCore:high:return [[arc+0x20]] + pos (base+offset)
0x201276c	FS_IsArchiveTableLoaded	0x14	arm	inferred-med	inferred:SdkOsCore:med:return (arc->flag & 4)
0x2012780	FSi_GetArchiveVtbl	0x8	arm	inferred-low	inferred:SdkOsCore:low:return [arc+0x24]
0x2012788	FSi_IsRomArchive	0x1c	arm	inferred-low	inferred:SdkOsCore:low:strcmp(archive name,"rom") result discarded, returns 0 (compiled-out check)
0x20127a4	FSi_OnRomReadDone	0x24	arm	proven-byte	proven:byte-identical FS_rom.c@dsi/1.2p1
0x20127c8	FSi_ReadRomCallback	0x48	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2012810	FSi_RomArchiveProc	0xb0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20128c0	FSi_EmptyArchiveProc2	0x14	arm	inferred-med	inferred:SdkOsCore:med:(file,cmd) returns 4 if cmd==1 else const; second copy of empty proc
0x20128d4	FSi_ReadDummyCallback	0x8	arm	inferred-high	inferred:SdkOsCore:high:returns 4 (FS_RESULT_UNSUPPORTED)
0x20128dc	FSi_WriteDummyCallback	0x8	arm	inferred-high	inferred:SdkOsCore:high:returns 4
0x20128e4	FSi_InitRom	0x154	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2012a38	FS_TryLoadTable	0x20	arm	proven-byte	proven:byte-identical FS_rom.c@dsi/1.2p1
0x2012a58	FS_Init	0x38	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2012a90	FSi_InitOnce	0x28	arm	inferred-low	inferred:SdkOsCore:low:one-time flag [0x212981c+4], calls 0x2188f10
0x2012ab8	MTX_Identity22_	0x18	arm	proven-byte	proven:byte-identical FX_mtx22.c@dsi/1.2p1
0x2012ad0	MTX_Rot22	0xc	thumb	inferred-high	inferred:SdkOsCore:high:thumb: {cos, sin, -sin, cos} into mtx (r0) from (sin r1, cos r2)
0x2012adc	MTX_ScaleApply22	0x54	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2012b30	FX_Sqrt	0x34	arm	proven-byte	proven:byte-identical FX_cp.c@dsi/1.2p1
0x2012b64	FX_GetSqrtResult	0x2c	arm	proven-byte	proven:byte-identical FX_cp.c@dsi/1.2p1
0x2012b90	VEC_Add	0x30	arm	proven-byte	proven:byte-identical FX_vec.c@dsi/1.2p1
0x2012bc0	VEC_Distance	0x7c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2012c3c	FX_Init	0x4	arm	inferred-high	inferred:SdkOsCore:high:bx lr; matches pret FX_Init (empty)
0x2012c40	GX_Init	0x180	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2012dc0	GX_SetVCountEqVal	0x28	arm	inferred-low	inferred:SdkOsCore:low:DISPSTAT: ((v&0xff)<<8)|((v&0x100)>>1)|(old&0x3f)
0x2012de8	GX_HBlankIntr	0x38	arm	proven-byte	proven:byte-identical GX.c@dsi/1.2p1
0x2012e20	GX_VBlankIntr	0x38	arm	proven-byte	proven:byte-identical GX.c@dsi/1.2p1
0x2012e58	GX_IsDispOn	0x10	arm	inferred-low	inferred:SdkOsCore:low:returns u16 [0x20dfb7c] (sIsDispOn, init 1)
0x2012e68	GX_DispOff	0x40	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2012ea8	GX_DispOn	0x44	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2012eec	GX_SetGraphicsMode	0x68	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2012f54	GXS_SetGraphicsMode	0x1c	arm	proven-byte	proven:byte-identical GX.c@dsi/1.2p1
0x2012f70	GXx_SetMasterBrightness_	0x28	arm	proven-byte	proven:byte-identical GX.c@dsi/1.2p1
0x2012f98	GXx_GetMasterBrightness_	0x40	arm	inferred-med	inferred:SdkOsCore:med:inverse of SetMasterBrightness: mode bits 0xc000 -> +v/-v/0
0x2012fd8	GX_SetDefaultDMA	0x58	arm	inferred-med	inferred:SdkOsCore:med:swaps GXi_DmaId ([0x20dfb80]); waits/stops old dma via MI_WaitDma (0x2015854) / NDMA wait 0x218947c,
0x2013030	G2x_SetBGyAffine_	0xa0	arm	proven-byte	proven:byte-identical GX_g2.c@dsi/1.2p1
0x20130d0	G2x_SetBlendAlpha_	0x1c	arm	proven-byte	proven:byte-identical GX_g2.c@dsi/1.2p1
0x20130ec	G2x_SetBlendBrightness_	0x24	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2013110	G2_GetBG0ScrPtr	0x34	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x2013144	G2S_GetBG0ScrPtr	0x20	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x2013164	G2_GetBG1ScrPtr	0x34	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x2013198	G2S_GetBG1ScrPtr	0x20	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x20131b8	G2_GetBG2ScrPtr	0x84	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x201323c	G2S_GetBG2ScrPtr	0x74	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x20132b0	G2_GetBG3ScrPtr	0x84	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x2013334	G2S_GetBG3ScrPtr	0x74	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x20133a8	G2_GetBG0CharPtr	0x34	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x20133dc	G2S_GetBG0CharPtr	0x20	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x20133fc	G2_GetBG1CharPtr	0x34	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x2013430	G2S_GetBG1CharPtr	0x20	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x2013450	G2_GetBG2CharPtr	0x50	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x20134a0	G2S_GetBG2CharPtr	0x40	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x20134e0	G2_GetBG3CharPtr	0x58	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x2013538	G2S_GetBG3CharPtr	0x48	arm	proven-byte	proven:byte-identical GX_bgcnt.c@dsi/1.2p1
0x2013580	GX_LoadBGPltt	0x98	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2013618	GXS_LoadBGPltt	0xb4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20136cc	GX_LoadOBJPltt	0xb4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2013780	GXS_LoadOBJPltt	0xb4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2013834	GX_LoadOAM	0x84	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20138b8	GXS_LoadOAM	0x78	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2013930	GX_LoadOBJ	0x84	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20139b4	GXS_LoadOBJ	0x84	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2013a38	GXS_LoadBG0Scr	0xbc	arm	inferred-high	inferred:SdkOsCore:high:base=G2S_GetBG0ScrPtr (0x2013144) then DMA copy16
0x2013af4	GXS_LoadBG1Scr	0xbc	arm	inferred-high	inferred:SdkOsCore:high:base=G2S_GetBG1ScrPtr then copy16
0x2013bb0	GXS_LoadBG2Scr	0xbc	arm	inferred-high	inferred:SdkOsCore:high:base=G2S_GetBG2ScrPtr then copy16
0x2013c6c	GX_LoadBG3Scr	0xbc	arm	inferred-high	inferred:SdkOsCore:high:base=G2_GetBG3ScrPtr then copy16
0x2013d28	GXS_LoadBG3Scr	0xbc	arm	inferred-high	inferred:SdkOsCore:high:base=G2S_GetBG3ScrPtr then copy16
0x2013de4	GXS_LoadBG0Char	0x94	arm	inferred-high	inferred:SdkOsCore:high:base=G2S_GetBG0CharPtr then copy32
0x2013e78	GXS_LoadBG1Char	0x94	arm	inferred-high	inferred:SdkOsCore:high:base=G2S_GetBG1CharPtr then copy32
0x2013f0c	GXS_LoadBG2Char	0x94	arm	inferred-high	inferred:SdkOsCore:high:base=G2S_GetBG2CharPtr then copy32
0x2013fa0	GXS_LoadBG3Char	0x94	arm	inferred-high	inferred:SdkOsCore:high:base=G2S_GetBG3CharPtr then copy32
0x2014034	GX_BeginLoadBGExtPltt	0x8c	arm	proven-byte	proven:byte-identical GX_load2d.c@dsi/1.2p1
0x20140c0	GX_LoadBGExtPltt	0x94	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2014154	GX_EndLoadBGExtPltt	0x54	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20141a8	GX_BeginLoadOBJExtPltt	0x48	arm	proven-byte	proven:byte-identical GX_load2d.c@dsi/1.2p1
0x20141f0	GX_LoadOBJExtPltt	0x9c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201428c	GX_EndLoadOBJExtPltt	0x50	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20142dc	GXS_BeginLoadBGExtPltt	0x18	arm	proven-byte	proven:byte-identical GX_load2d.c@dsi/1.2p1
0x20142f4	GXS_LoadBGExtPltt	0x94	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2014388	GXS_EndLoadBGExtPltt	0x4c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20143d4	GXS_BeginLoadOBJExtPltt	0x18	arm	proven-byte	proven:byte-identical GX_load2d.c@dsi/1.2p1
0x20143ec	GXS_LoadOBJExtPltt	0x94	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2014480	GXS_EndLoadOBJExtPltt	0x4c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20144cc	GX_BeginLoadTex	0x5c	arm	proven-byte	proven:byte-identical GX_load3d.c@dsi/1.2p1
0x2014528	GX_LoadTex	0x1b8	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20146e0	GX_EndLoadTex	0x58	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2014738	GX_BeginLoadTexPltt	0x34	arm	proven-byte	proven:byte-identical GX_load3d.c@dsi/1.2p1
0x201476c	GX_LoadTexPltt	0x9c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2014808	GX_EndLoadTexPltt	0x50	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2014858	GX_VRAMCNT_SetLCDC_	0x98	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x20148f0	GX_SetBankForBG	0x204	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x2014af4	GX_SetBankForOBJ	0x130	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x2014c24	GX_SetBankForBGExtPltt	0xf8	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x2014d1c	GX_SetBankForOBJExtPltt	0x9c	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x2014db8	GX_SetBankForTex	0x178	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x2014f30	GX_SetBankForTexPltt	0xdc	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201500c	GX_SetBankForLCDC	0x24	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x2015030	GX_TrySetBankForLCDC	0x54	arm	inferred-low	inferred:SdkOsCore:low:OS_TryLockVram(mask, GXi_VRamLockId) (0x20199bc) then lcdc|=mask and VRAMCNT set; returns bool
0x2015084	GX_SetBankForSubBG	0x9c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2015120	GX_SetBankForSubOBJ	0x70	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x2015190	GX_SetBankForSubBGExtPltt	0x80	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x2015210	GX_SetBankForSubOBJExtPltt	0x80	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x2015290	GXi_ResetBankForX_	0x38	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20152c8	GX_DisableBankForBGExtPltt	0x24	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x20152ec	GX_DisableBankForOBJExtPltt	0x24	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x2015310	GX_DisableBankForTex	0x14	arm	inferred-high	inferred:SdkOsCore:high:reset(&state.tex 0x212986c)
0x2015324	GX_DisableBankForTexPltt	0x14	arm	inferred-high	inferred:SdkOsCore:high:reset(&state.texPltt 0x212986e)
0x2015338	GX_DisableBankForSubBGExtPltt	0x28	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x2015360	GX_DisableBankForSubOBJExtPltt	0x28	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x2015388	disableBankForX_	0xc0	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x2015448	GX_DisableBankForLCDC	0x14	arm	inferred-high	inferred:SdkOsCore:high:thunk: GXi_DisableBankForX_(&gGXState.lcdc)
0x201545c	GXi_GetBankSizeFromMask	0x54	arm	inferred-low	inferred:SdkOsCore:low:sums bank sizes for mask bits A-D 0x20000, E 0x10000, F/G/I 0x4000, H 0x8000
0x20154b0	GX_GetSizeOfARM7	0x18	arm	inferred-low	inferred:SdkOsCore:low:GXi_GetBankSizeFromMask(gGXState.arm7 (+6))
0x20154c8	GX_InitGXState	0x60	arm	proven-byte	proven:byte-identical GX_state.c@dsi/1.2p1
0x2015528	MATH_CountPopulation	0x44	arm	proven-byte	proven:byte-identical MATH_pop.c@dsi/1.2p1
0x201556c	SDK_thunk_to_02189868	0xc	arm	inferred-low	inferred:SdkOsCore:low:thunk ldr ip,=0x2189868; bx ip; single caller 0x20185c8
0x2015578	MI_SetWramBank	0x10	arm	proven-byte	proven:byte-identical MI_wram.c@dsi/1.2p1
0x2015588	MI_DmaFill32	0x84	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201560c	MI_DmaCopy32	0xa4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20156b0	MI_DmaCopy16	0xa8	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2015758	MI_DmaCopy32Async	0xfc	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2015854	MI_WaitDma	0x5c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20158b0	MI_StopDma	0x68	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2015918	MI_StopAllDma	0x28	arm	inferred-low	inferred:SdkOsCore:low:MI_StopDma(0..3)
0x2015940	MIi_CheckAnotherAutoDMA	0x8c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20159cc	MIi_CheckDma0SourceAddress	0x70	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2015a3c	MI_HBlankDmaCopy16	0x74	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2015ab0	MIi_CpuClear16	0x18	arm	proven-byte	proven:byte-identical MI_memory.c@dsi/1.2p1
0x2015ac8	MIi_CpuCopy16	0x1c	arm	proven-byte	proven:byte-identical MI_memory.c@dsi/1.2p1
0x2015ae4	INITi_CpuClear32	0x14	arm	proven-byte	proven:byte-identical crt0.c@dsi/1.2p1
0x2015af8	MIi_CpuCopy32	0x18	arm	proven-byte	proven:byte-identical MI_memory.c@dsi/1.2p1
0x2015b10	MIi_CpuClearFast	0x4c	arm	proven-byte	proven:byte-identical MI_memory.c@dsi/1.2p1
0x2015b5c	MIi_CpuCopyFast	0x38	arm	proven-byte	proven:byte-identical MI_memory.c@dsi/1.2p1
0x2015b94	MI_CpuFill8	0x94	arm	proven-byte	proven:byte-identical MI_memory.c@dsi/1.2p1
0x2015c28	MIi_CpuFillBytes	0xe4	arm	inferred-low	inferred:SdkOsCore:low:byte-store fill with <=8 jump table, then aligned stm blocks: (dst,val,n) memset-like SDK/CW routine
0x2015d0c	MI_CpuCopy8	0x130	arm	proven-byte	proven:byte-identical MI_memory.c@dsi/1.2p1
0x2015e3c	MIi_CpuCopyBytes	0xa4	arm	inferred-low	inferred:SdkOsCore:low:(src,dst,n) memcpy-like: <=8 jump-table ldrb/strb, alignment fix, 4 shifted-word loop variants conti
0x201612c	MIi_CpuMoveBytes	0xbc	arm	inferred-low	inferred:SdkOsCore:low:(src,dst,n) memmove-like: if dst<=src tail-jumps 0x2015e3c else backward copy with same jump-table s
0x2016440	MI_SwapWord	0x8	arm	proven-byte	proven:byte-identical MI_swap.c@dsi/1.2p1
0x2016448	MI_UncompressLZ8	0xe0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2016528	MI_UncompressLZ16	0x124	arm	inferred-med	inferred:SdkOsCore:med:same LZ77 but assembles bytes into halfword strh writes (VRAM-safe variant)
0x201664c	MIi_CardDmaCopy32	0x7c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20166c8	MI_Init	0x1c	arm	inferred-med	inferred:SdkOsCore:med:MI_SetWramBank(3), 0x2189338, MI_StopDma(0)
0x20166e4	SDK_BlockCache_Init_020166e4	0xa4	arm	inferred-low	inferred:SdkOsCore:low:(cache,blockSize,mem,total): shift=log2(blockSize), splits total/(bs+12) nodes (12-byte headers) via
0x2016788	SDK_BlockCache_Discard_02016788	0x178	arm	inferred-low	inferred:SdkOsCore:low:frees cache nodes matching mask/first-index, popcount(mask) (0x2015528) to fix free list sizes
0x2016900	SDK_BlockCache_Read_02016900	0x184	arm	inferred-low	inferred:SdkOsCore:low:for block range: moves cached nodes to head, memcpy (0x2015e3c) from node data into dest, fetches mi
0x2016a84	SDK_BlockCache_Fill_02016a84	0x70	arm	inferred-low	inferred:SdkOsCore:low:calls fill callback {arg,func} for each pending node then relinks node to used list
0x2016af4	SDK_deadtail_02016af4	0x4	arm	inferred-low	inferred:SdkOsCore:low:stray 'pop {r3-r7,pc}' 4 bytes; unreachable tail of 0x2016a84
0x2016af8	MIi_UncompressBackwardChecked	0x54	arm	inferred-low	inferred:SdkOsCore:low:validates footer (size<=len, type 8..11, end<=limit) then calls 0x2016b4c; returns 0 or -1/-4
0x2016b4c	MI_UncompressBackward	0xb4	arm	inferred-high	inferred:SdkOsCore:high:reads footer {size|len<<24, extra}, backward LZ (BLZ) decode with 3-byte (>>4 len) tokens, ends with
0x2016c00	OS_WaitIrq	0x7c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2016c7c	OS_IrqDummy	0x4	arm	inferred-high	inferred:SdkOsCore:high:bx lr
0x2016c80	OSi_IrqCallback	0x88	arm	proven-byte	proven:byte-identical OS_irqTable.c@dsi/1.2p1
0x2016d08	OSi_IrqDma0	0x10	arm	inferred-high	inferred:SdkOsCore:high:OSi_IrqCallback(0)
0x2016d18	OSi_IrqDma1	0x10	arm	proven-byte	proven:byte-identical OS_irqTable.c@dsi/1.2p1
0x2016d28	OSi_IrqDma2	0x10	arm	proven-byte	proven:byte-identical OS_irqTable.c@dsi/1.2p1
0x2016d38	OSi_IrqDma3	0x10	arm	proven-byte	proven:byte-identical OS_irqTable.c@dsi/1.2p1
0x2016d88	OSi_IrqTimer0	0x10	arm	proven-byte	proven:byte-identical OS_irqTable.c@dsi/1.2p1
0x2016d98	OSi_IrqTimer1	0x10	arm	proven-byte	proven:byte-identical OS_irqTable.c@dsi/1.2p1
0x2016da8	OSi_IrqTimer2	0x10	arm	proven-byte	proven:byte-identical OS_irqTable.c@dsi/1.2p1
0x2016db8	OSi_IrqTimer3	0x10	arm	proven-byte	proven:byte-identical OS_irqTable.c@dsi/1.2p1
0x2016dc8	OS_InitIrqTable	0x18	arm	proven-byte	proven:byte-identical OS_interrupt.c@dsi/1.2p1
0x2016de0	OS_SetIrqFunction	0xa4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2016e84	OSi_EnterDmaCallback	0x48	arm	proven-byte	proven:byte-identical OS_interrupt.c@dsi/1.2p1
0x2016ecc	OSi_EnterNDmaCallback	0xc	arm	inferred-low	inferred:SdkOsCore:low:thunk to 0x218a570 (NDMA module); sibling of EnterDmaCallback/EnterTimerCallback
0x2016ed8	OSi_EnterTimerCallback	0x44	arm	proven-byte	proven:byte-identical OS_interrupt.c@dsi/1.2p1
0x2016f1c	OS_SetIrqMask	0x2c	arm	proven-byte	proven:byte-identical OS_interrupt.c@dsi/1.2p1
0x2016f48	OS_EnableIrqMask	0x30	arm	proven-byte	proven:byte-identical OS_interrupt.c@dsi/1.2p1
0x2016f78	OS_DisableIrqMask	0x30	arm	proven-byte	proven:byte-identical OS_interrupt.c@dsi/1.2p1
0x2016fa8	OS_ResetRequestIrqMask	0x2c	arm	proven-byte	proven:byte-identical OS_interrupt.c@dsi/1.2p1
0x2016fd4	OS_SetIrqStackChecker	0x34	arm	proven-byte	proven:byte-identical OS_interrupt.c@dsi/1.2p1
0x2017008	OSi_CommonCallback	0x4c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017054	OSi_SendToPxi	0x2c	arm	proven-byte	proven:byte-identical OS_reset.c@dsi/1.2p1
0x2017080	OSi_InitLockHandshake	0xe0	arm	inferred-low	inferred:SdkOsCore:low:ARM9/ARM7 handshake through byte fields [+0..+3] of lock area (0x2ffffb0+0x40) with SVC_WaitByLoop(0
0x2017160	OS_InitLock	0x8c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20171ec	OSi_DoLockByWord	0x4c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017238	OS_LockByWord	0x10	arm	inferred-high	inferred:SdkOsCore:high:thunk: OSi_DoLockByWord(...,FIQ=0)
0x2017248	OSi_DoUnlockByWord	0x74	arm	proven-byte	proven:byte-identical OS_spinLock.c@dsi/1.2p1
0x20172bc	OS_UnlockByWord	0x10	arm	inferred-high	inferred:SdkOsCore:high:thunk: OSi_DoUnlockByWord(...,0)
0x20172cc	OSi_DoTryLockByWord	0x6c	arm	proven-byte	proven:byte-identical OS_spinLock.c@dsi/1.2p1
0x2017338	OS_TryLockByWord	0x10	arm	inferred-high	inferred:SdkOsCore:high:thunk: OSi_DoTryLockByWord(...,0)
0x2017348	OS_UnlockCard	0x1c	arm	inferred-high	inferred:SdkOsCore:high:OS_UnlockByWord(lockID, HW_CARD_LOCK_BUF 0x2ffffe0, OSi_FreeCardBus 0x20173c4)
0x2017364	OS_TryLockCard	0x1c	arm	inferred-high	inferred:SdkOsCore:high:OS_TryLockByWord(lockID, 0x2ffffe0, OSi_AllocateCardBus 0x2017380)
0x2017380	OSi_AllocateCardBus	0x44	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20173c4	OSi_FreeCardBus	0x18	arm	proven-byte	proven:byte-identical OS_spinLock.c@dsi/1.2p1
0x20173dc	OS_GetLockID	0x58	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017434	OS_ReleaseLockID	0x30	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017464	OSi_GetUnusedThreadId	0x18	arm	inferred-high	inferred:SdkOsCore:high:++[0x212991c+0x18], returns new value; matches pret
0x201747c	OSi_InsertLinkToQueue	0x78	arm	proven-byte	proven:byte-identical OS_thread.c@dsi/1.2p1
0x20174f4	OSi_RemoveLinkFromQueue	0x34	arm	proven-byte	proven:byte-identical OS_thread.c@dsi/1.2p1
0x2017528	OSi_RemoveSpecifiedLinkFromQueue	0x54	arm	proven-byte	proven:byte-identical OS_thread.c@dsi/1.2p1
0x201757c	OSi_RemoveMutexLinkFromQueue	0x30	arm	proven-byte	proven:byte-identical OS_thread.c@dsi/1.2p1
0x20175ac	OSi_InsertThreadToList	0x5c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017608	OSi_RemoveThreadFromList	0x48	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017650	OSi_RescheduleThread	0xc4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017714	OS_InitThread	0x14c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017860	OS_CreateThread	0xf0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017950	OS_ExitThread	0x20	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017970	OSi_ExitThread_ArgSpecified	0x58	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20179c8	OSi_ExitThread	0x38	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017a00	OSi_ExitThread_Destroy	0x5c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017a5c	OS_SleepThread	0x50	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017aac	OS_WakeupThread	0x68	arm	proven-byte	proven:byte-identical OS_thread.c@dsi/1.2p1
0x2017b14	OS_WakeupThreadDirect	0x28	arm	proven-byte	proven:byte-identical OS_thread.c@dsi/1.2p1
0x2017b3c	OS_SelectThread	0x2c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017b68	OS_RescheduleThread	0x1c	arm	proven-byte	proven:byte-identical OS_thread.c@dsi/1.2p1
0x2017b84	OS_YieldThread	0xb0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017c34	OSi_NopStub_02017c34	0x4	arm	inferred-low	inferred:SdkOsCore:low:bx lr, one caller
0x2017c38	OS_SetThreadPriority	0xa8	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017ce0	OS_GetThreadPriority	0x8	arm	proven-byte	proven:byte-identical OS_thread.c@dsi/1.2p1
0x2017ce8	OS_Sleep	0xa0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017d88	OSi_SleepAlarmCallback	0x20	arm	proven-byte	proven:byte-identical OS_thread.c@dsi/1.2p1
0x2017da8	OS_SetSwitchThreadCallback	0x28	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017dd0	OSi_IdleThreadProc	0x10	arm	inferred-high	inferred:SdkOsCore:high:OS_EnableInterrupts; loop OS_Halt (0x2019e64)
0x2017de0	OS_DisableScheduler	0x30	arm	proven-byte	proven:byte-identical OS_thread.c@dsi/1.2p1
0x2017e10	OS_EnableScheduler	0x34	arm	proven-byte	proven:byte-identical OS_thread.c@dsi/1.2p1
0x2017e44	OS_SetThreadDestructor	0x8	arm	proven-byte	proven:byte-identical OS_thread.c@dsi/1.2p1
0x2017e4c	OS_InitContext	0x6c	arm	proven-byte	proven:byte-identical OS_context.c@dsi/1.2p1
0x2017eb8	OS_SaveContext	0x4c	arm	proven-byte	proven:byte-identical OS_context.c@dsi/1.2p1
0x2017f04	OS_LoadContext	0x60	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2017f64	OS_GetConsoleType	0x38	arm	inferred-med	inferred:SdkOsCore:med:cached in [0x20dfb9c+4] (init -1): 0x1800004 | OSi table lookup; matches OS_GetConsoleType (TwlSDK)
0x2017f9c	OSi_GetConsoleTypeFromTable	0x18	arm	inferred-low	inferred:SdkOsCore:low:table 0x20cd26c[0x20197d8()]
0x2017fb4	OS_IsRunOnEmulator	0x18	arm	inferred-med	inferred:SdkOsCore:med:OS_GetConsoleType() & 0x10000000
0x2017fcc	OSi_ReturnTrue_02017fcc	0x8	arm	inferred-low	inferred:SdkOsCore:low:mov r0,#1; bx lr; 7 callers (availability check, e.g. OS_IsThreadAvailable-like)
0x2017fd4	OS_InitMessageQueue	0x28	arm	proven-byte	proven:byte-identical OS_message.c@dsi/1.2p1
0x2017ffc	OS_SendMessage	0x94	arm	proven-byte	proven:byte-identical OS_message.c@dsi/1.2p1
0x2018090	OS_ReceiveMessage	0xa0	arm	proven-byte	proven:byte-identical OS_message.c@dsi/1.2p1
0x2018130	OS_JamMessage	0x9c	arm	proven-byte	proven:byte-identical OS_message.c@dsi/1.2p1
0x20181cc	OS_InitMutex	0x24	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20181f0	OS_LockMutex	0x50	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2018240	OS_UnlockMutex	0x10	arm	inferred-high	inferred:SdkOsMi:high:tail-calls OSi_UnlockMutexCore(mutex,0x10000000)
0x2018250	OSi_UnlockAllMutex	0x48	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2018298	OS_TryLockMutex	0x94	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201832c	OSi_UnlockMutexCore	0xd8	arm	inferred-med	inferred:SdkOsMi:med:checks owner==current & type byte matches arg, --count, on zero OSi_DequeueItem + clear owner + wake
0x2018404	OSi_EnqueueTail	0x24	arm	proven-byte	proven:byte-identical OS_mutex.c@dsi/1.2p1
0x2018428	OSi_DequeueItem	0x24	arm	proven-byte	proven:byte-identical OS_mutex.c@dsi/1.2p1
0x201844c	DC_FlushAll	0x34	arm	proven-byte	proven:byte-identical OS_cache.c@dsi/1.2p1
0x2018480	DC_InvalidateRange	0x1c	arm	proven-byte	proven:byte-identical OS_cache.c@dsi/1.2p1
0x201849c	DC_StoreRange	0x1c	arm	proven-byte	proven:byte-identical OS_cache.c@dsi/1.2p1
0x20184b8	DC_FlushRange	0x24	arm	proven-byte	proven:byte-identical OS_cache.c@dsi/1.2p1
0x20184dc	DC_WaitWriteBufferEmpty	0xc	arm	proven-byte	proven:byte-identical OS_cache.c@dsi/1.2p1
0x20184e8	IC_InvalidateAll	0xc	arm	proven-byte	proven:byte-identical OS_cache.c@dsi/1.2p1
0x20184f4	IC_InvalidateRange	0x1c	arm	proven-byte	proven:byte-identical OS_cache.c@dsi/1.2p1
0x2018510	OSi_WaitVCount0	0x20	arm	inferred-low	inferred:SdkOsMi:low:save IME, disable IME, spin until VCOUNT(0x04000006)==0, restore IME
0x2018530	OS_Init_veneer	0xc	arm	inferred-high	inferred:SdkOsMi:high:ldr ip,=0x201853c; bx ip; called first from game main
0x201853c	OS_Init	0xac	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20185e8	OS_InitArena	0x11c	arm	proven-byte	proven:byte-identical OS_arena.c@dsi/1.2p1
0x2018704	OS_InitArenaEx	0x3c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2018740	OS_GetArenaHi	0x14	arm	inferred-high	inferred:SdkOsMi:high:returns [0x2fffdc4 + id*4] (arena hi table in shared work; 2fffdc4=0x2f00000+0xff000+0xdc4)
0x2018754	OS_GetArenaLo	0x14	arm	inferred-high	inferred:SdkOsMi:high:returns [0x2fffda0 + id*4] (arena lo table)
0x2018768	OS_GetInitArenaHi	0xd8	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2018840	OS_GetInitArenaLo	0xa0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20188e0	OS_SetArenaHi	0x14	arm	inferred-high	inferred:SdkOsMi:high:str hi to [0x2fffdc4 + id*4]
0x20188f4	OS_SetArenaLo	0x14	arm	inferred-high	inferred:SdkOsMi:high:str lo to [0x2fffda0 + id*4]
0x2018908	OS_AllocFromArenaLo	0x6c	arm	proven-byte	proven:byte-identical OS_arena.c@dsi/1.2p1
0x2018974	DLAddFront	0x1c	arm	proven-byte	proven:byte-identical OS_alloc.c@dsi/1.2p1
0x2018990	DLExtract	0x28	arm	proven-byte	proven:byte-identical OS_alloc.c@dsi/1.2p1
0x20189b8	DLInsert	0xa8	arm	proven-byte	proven:byte-identical OS_alloc.c@dsi/1.2p1
0x2018a60	OS_AllocFromHeap	0x108	arm	proven-byte	proven:byte-identical OS_alloc.c@dsi/1.2p1
0x2018b68	OS_FreeToHeap	0x68	arm	proven-byte	proven:byte-identical OS_alloc.c@dsi/1.2p1
0x2018bd0	OSi_IsAddrIn_0D000000_0E000000	0x1c	arm	inferred-low	inferred:SdkOsMi:low:returns 1 if 0x0d000000<=addr<0x0e000000; used by exception display
0x2018bec	OSi_IsAddrValidForExceptionDump	0x24	arm	inferred-low	inferred:SdkOsMi:low:returns 1 if addr<0x5000000 false else <0x7000800: VRAM/IO range check in exception display
0x2018c10	OS_EnableDTCM	0x10	arm	inferred-low	inferred:SdkOsMi:low:read CP15 c1,c0,0, set bit16, write back
0x2018c20	OS_GetDTCMAddress	0x14	arm	proven-byte	proven:byte-identical OS_tcm.c@dsi/1.2p1
0x2018c34	OS_EnableProtectionUnit	0x10	arm	proven-byte	proven:byte-identical OS_protectionUnit.c@dsi/1.2p1
0x2018c44	OS_DisableProtectionUnit	0x10	arm	proven-byte	proven:byte-identical OS_protectionUnit.c@dsi/1.2p1
0x2018c54	OS_SetProtectionRegionParam	0x1c	arm	inferred-med	inferred:SdkOsMi:med:indexed table (0x20dfba4) of OS_SetProtectionRegionN, calls fn(param)
0x2018c70	OS_SetProtectionRegion0	0x8	arm	inferred-med	inferred:SdkOsMi:med:mcr p15,0,r0,c6,c0,0 ; bx lr (data protection region 0 write; pointer in table 0x20dfba4)
0x2018c78	OS_SetProtectionRegion1	0x8	arm	proven-byte	proven:byte-identical OS_protectionRegion.c@dsi/1.2p1
0x2018c80	OS_SetProtectionRegion2	0x8	arm	proven-byte	proven:byte-identical OS_protectionRegion.c@dsi/1.2p1
0x2018c88	OS_SetProtectionRegion3	0x8	arm	inferred-med	inferred:SdkOsMi:med:mcr p15,0,r0,c6,c3,0 ; bx lr (data protection region 3 write; pointer in table 0x20dfba4)
0x2018c90	OS_SetProtectionRegion4	0x8	arm	inferred-med	inferred:SdkOsMi:med:mcr p15,0,r0,c6,c4,0 ; bx lr (data protection region 4 write; pointer in table 0x20dfba4)
0x2018c98	OS_SetProtectionRegion5	0x8	arm	inferred-med	inferred:SdkOsMi:med:mcr p15,0,r0,c6,c5,0 ; bx lr (data protection region 5 write; pointer in table 0x20dfba4)
0x2018ca0	OS_SetProtectionRegion6	0x8	arm	inferred-med	inferred:SdkOsMi:med:mcr p15,0,r0,c6,c6,0 ; bx lr (data protection region 6 write; pointer in table 0x20dfba4)
0x2018ca8	OS_SetProtectionRegion7	0x8	arm	inferred-med	inferred:SdkOsMi:med:mcr p15,0,r0,c6,c7,0 ; bx lr (data protection region 7 write; pointer in table 0x20dfba4)
0x2018cb0	OS_GetProtectionRegion0	0x8	arm	inferred-med	inferred:SdkOsMi:med:mrc p15,0,r0,c6,c0,0 ; bx lr (data protection region 0 read; table 0x20dfba4 entries 8-15)
0x2018cb8	OS_GetProtectionRegion1	0x8	arm	inferred-med	inferred:SdkOsMi:med:mrc p15,0,r0,c6,c1,0 ; bx lr (data protection region 1 read; table 0x20dfba4 entries 8-15)
0x2018cc0	OS_GetProtectionRegion2	0x8	arm	inferred-med	inferred:SdkOsMi:med:mrc p15,0,r0,c6,c2,0 ; bx lr (data protection region 2 read; table 0x20dfba4 entries 8-15)
0x2018cc8	OS_GetProtectionRegion3	0x8	arm	inferred-med	inferred:SdkOsMi:med:mrc p15,0,r0,c6,c3,0 ; bx lr (data protection region 3 read; table 0x20dfba4 entries 8-15)
0x2018cd0	OS_GetProtectionRegion4	0x8	arm	inferred-med	inferred:SdkOsMi:med:mrc p15,0,r0,c6,c4,0 ; bx lr (data protection region 4 read; table 0x20dfba4 entries 8-15)
0x2018cd8	OS_GetProtectionRegion5	0x8	arm	inferred-med	inferred:SdkOsMi:med:mrc p15,0,r0,c6,c5,0 ; bx lr (data protection region 5 read; table 0x20dfba4 entries 8-15)
0x2018ce0	OS_GetProtectionRegion6	0x8	arm	inferred-med	inferred:SdkOsMi:med:mrc p15,0,r0,c6,c6,0 ; bx lr (data protection region 6 read; table 0x20dfba4 entries 8-15)
0x2018ce8	OS_GetProtectionRegion7	0x8	arm	inferred-med	inferred:SdkOsMi:med:mrc p15,0,r0,c6,c7,0 ; bx lr (data protection region 7 read; table 0x20dfba4 entries 8-15)
0x2018cf0	OS_SetProtectionRegion	0x28	arm	inferred-med	inferred:SdkOsMi:med:computes base&mask|size|enable (param) then OS_SetProtectionRegionParam
0x2018d18	OS_InitException	0x60	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2018d78	OSi_ExceptionHandler	0x74	arm	proven-byte	proven:byte-identical OS_exception.c@dsi/1.2p1
0x2018dec	OSi_GetAndDisplayContext	0x14	arm	proven-byte	proven:byte-identical OS_exception.c@dsi/1.2p1
0x2018e00	OSi_SetExContext	0x80	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2018e80	OSi_DisplayExContext	0x7c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2018efc	OS_IsTickAvailable	0x10	arm	inferred-high	inferred:SdkOsMi:high:returns u16 OSi_UseTick @0x2129c60
0x2018f0c	OS_GetTick	0xa0	arm	proven-byte	proven:byte-identical OS_tick.c@dsi/1.2p1
0x2018fac	OS_GetTickLo	0x10	arm	proven-byte	proven:byte-identical OS_tick.c@dsi/1.2p1
0x2018fbc	OSi_SetTimer	0x88	arm	proven-byte	proven:byte-identical OS_alarm.c@dsi/1.2p1
0x2019044	OS_IsAlarmAvailable	0x10	arm	inferred-high	inferred:SdkOsMi:high:returns u16 OSi_UseAlarm @0x2129c70
0x2019054	OS_CreateAlarm	0x10	arm	proven-byte	proven:byte-identical OS_alarm.c@dsi/1.2p1
0x2019064	OSi_InsertAlarm	0x128	arm	proven-byte	proven:byte-identical OS_alarm.c@dsi/1.2p1
0x201918c	OS_SetAlarm	0x6c	arm	proven-byte	proven:byte-identical OS_alarm.c@dsi/1.2p1
0x20191f8	OSi_AlarmHandler	0x10	arm	proven-byte	proven:byte-identical OS_alarm.c@dsi/1.2p1
0x2019208	OSi_ArrangeTimer	0xec	arm	proven-byte	proven:byte-identical OS_alarm.c@dsi/1.2p1
0x20192f4	OS_InitVAlarm	0x40	arm	proven-byte	proven:byte-identical OS_valarm.c@dsi/1.2p1
0x2019334	OSi_InsertVAlarm	0x7c	arm	inferred-med	inferred:SdkOsMi:med:inserts VAlarm sorted by frame(+0xc)/vcount(+0x10) into list at 0x2129c7c+0xc/+0x10, arranges timer 
0x20193b0	OSi_AppendVAlarm	0x38	arm	inferred-med	inferred:SdkOsMi:med:append at tail of VAlarm list, arrange if list was empty
0x20193e8	OSi_DetachVAlarm	0x38	arm	inferred-med	inferred:SdkOsMi:med:unlinks VAlarm (+0x14/+0x18) from list, NULL-safe
0x2019420	OS_CreateVAlarm	0x14	arm	inferred-high	inferred:SdkOsMi:high:handler=NULL, tag=0, +0x20=0
0x2019434	OS_SetVAlarm	0x8c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20194c0	OSi_ArrangeVAlarm	0x40	arm	inferred-med	inferred:SdkOsMi:med:OS_SetIrqFunction(4=VCOUNT irq, handler 0x2019500), sets DISPSTAT vcount-match irq bit0x20, OS_Enabl
0x2019500	OSi_VAlarmHandler	0x168	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2019668	OSi_CompareVAlarmTime	0x4c	arm	inferred-low	inferred:SdkOsMi:low:returns 0/1/2 comparing alarm frame/vcount to current
0x20196b4	OSi_UpdateVFrame	0x3c	arm	inferred-low	inferred:SdkOsMi:low:OS_DisableInterrupts; if vcount decreased frame++; returns frame at 0x2129c7c+8
0x20196f0	OS_EnableInterrupts	0x14	arm	proven-byte	proven:byte-identical OS_system.c@dsi/1.2p1
0x2019704	OS_DisableInterrupts	0x14	arm	proven-byte	proven:byte-identical OS_system.c@dsi/1.2p1
0x2019718	OS_RestoreInterrupts	0x18	arm	proven-byte	proven:byte-identical OS_system.c@dsi/1.2p1
0x2019730	OS_DisableInterrupts_IrqAndFiq	0x14	arm	proven-byte	proven:byte-identical OS_system.c@dsi/1.2p1
0x2019744	OS_RestoreInterrupts_IrqAndFiq	0x18	arm	proven-byte	proven:byte-identical OS_system.c@dsi/1.2p1
0x201975c	OS_GetCpsrIrq	0xc	arm	proven-byte	proven:byte-identical OS_system.c@dsi/1.2p1
0x2019768	OS_GetProcMode	0xc	arm	proven-byte	proven:byte-identical OS_system.c@dsi/1.2p1
0x2019774	OS_SpinWait	0xc	arm	proven-byte	proven:byte-identical OS_system.c@dsi/1.2p1
0x2019780	OS_SpinWaitSysCycles	0x38	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20197b8	OS_WaitVBlankIntr	0x20	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20197d8	OS_GetBootType	0x10	arm	inferred-med	inferred:SdkOsMi:med:ldrh of pointer returned by 0x20197e8 (=0x2fffc40 boot check info)
0x20197e8	OSi_GetBootCheckInfoBuf	0xc	arm	inferred-low	inferred:SdkOsMi:low:returns constant 0x2fffc40 (HW_BOOT_CHECK_INFO_BUF-like)
0x20197f4	OS_InitReset	0x54	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2019848	OS_GetMacAddress	0x1c	arm	inferred-high	inferred:SdkOsMi:high:MI_CpuCopy8(0x2fffcf4 wifi MAC, dst, 6) tail call
0x2019864	OS_GetOwnerInfo	0x80	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20198e4	OS_GetOwnerInfo_TwlEx	0x84	arm	inferred-low	inferred:SdkOsMi:low:variant of OS_GetOwnerInfo reading extra language/country bytes from pointer at 0x2fffc80+0x17c (TWL
0x2019968	SDK_veneer_218a5d4_0x02019968	0xc	arm	inferred-low	inferred:SdkOsMi:low:ldr ip,=0x218a5d4; bx ip (target in runtime/bss region, not in arm9.bin); used by WM helper 0x201f39
0x2019974	SDK_veneer_218a5fc_0x02019974	0xc	arm	inferred-low	inferred:SdkOsMi:low:ldr ip,=0x218a5fc; bx ip (target outside arm9.bin image)
0x2019980	OsCountZeroBits	0x8	arm	proven-byte	proven:byte-identical OS_vramExclusive.c@dsi/1.2p1
0x2019988	OSi_InitVramExclusive	0x34	arm	proven-byte	proven:byte-identical OS_vramExclusive.c@dsi/1.2p1
0x20199bc	OSi_TryLockVram	0xc0	arm	proven-byte	proven:byte-identical OS_vramExclusive.c@dsi/1.2p1
0x2019a7c	OSi_UnlockVram	0x84	arm	proven-byte	proven:byte-identical OS_vramExclusive.c@dsi/1.2p1
0x2019b00	OS_InitDeliverArg	0x5c	arm	inferred-med	inferred:SdkOsMi:med:memset 0x300-byte buf, [+4]=3, size=0x2ec-arg at +0xc, arg ptr = buf+0x14: TWL os_argument deliver-a
0x2019b5c	OS_EncodeDeliverArg	0xb0	arm	inferred-med	inferred:SdkOsMi:med:if flag&1: copies titleid (ROM hdr 0x2ffe230) + maker code, SVC_GetCRC16(0x200457c) over 0x300 bytes
0x2019c0c	OS_DecodeDeliverArg	0xac	arm	inferred-med	inferred:SdkOsMi:med:copies 0x300 bytes from 0x2000000, recomputes CRC16, on mismatch clears buf (OSi_ClearDeliverArg), e
0x2019cb8	OS_ClearDeliverArgInfo	0x14	arm	inferred-low	inferred:SdkOsMi:low:zeroes flag word at 0x2129cac+4
0x2019ccc	OS_GetTitleIdAgent	0x24	arm	inferred-low	inferred:SdkOsMi:low:if flag&1 returns u64 at buf[0..8] else 0
0x2019cf0	OSi_IsDeliverArgFlagSet	0x18	arm	inferred-low	inferred:SdkOsMi:low:returns ([0x2000009] & 2) != 0
0x2019d08	OS_GetLowEntropyData	0xcc	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2019dd4	OS_Terminate_wrapper	0x80	arm	inferred-med	inferred:SdkOsMi:med:calls stored terminate hook (0x2129cc0), once-only flag, sets IME=1/enables IRQs, PXI notify (0x2017
0x2019e54	OS_Terminate	0x10	arm	inferred-high	inferred:SdkOsMi:high:OS_DisableInterrupts; while(1) OS_Halt() - matches OS_terminate_proc.c
0x2019e64	OS_Halt	0xc	arm	proven-byte	proven:byte-identical OS_terminate_proc.c@dsi/1.2p1
0x2019e70	OS_InitEvent	0x14	arm	inferred-med	inferred:SdkOsMi:med:zeroes 3-word event struct (flags@0, queue@4/8)
0x2019e84	OS_WaitEvent	0x10	arm	inferred-med	inferred:SdkOsMi:med:tail-calls OS_WaitEventEx(event,pattern,mode,clear=0)
0x2019e94	OS_WaitEventEx	0xa8	arm	inferred-med	inferred:SdkOsMi:med:mode 0: wait until (flags&pat)==pat, mode1: until (flags&pat)!=0, OS_SleepThread(event+4); clears cl
0x2019f3c	OS_SignalEvent	0x3c	arm	inferred-med	inferred:SdkOsMi:med:flags|=bits; OS_WakeupThread(event+4)
0x2019f78	OS_ClearEvent	0x28	arm	inferred-med	inferred:SdkOsMi:med:flags&=~bits under interrupts disabled
0x2019fa0	OSi_InitDeliverArgAndTitleIdAgent	0xc4	arm	inferred-low	inferred:SdkOsMi:low:OS_InitDeliverArg+DecodeDeliverArg, stores titleIdAgent at 0x21bfae0, validates id byte in '0'..'4' 
0x201a064	PXI_Init	0xc	arm	inferred-high	inferred:SdkOsMi:high:ldr ip,=0x201a070; bx ip; called first in OS_Init (PXI_Init before OS_InitLock)
0x201a070	PXI_InitFifo	0xfc	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201a16c	PXI_SetFifoRecvCallback	0x4c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201a1b8	PXI_IsCallbackReady	0x24	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201a1dc	PXI_SendWordByFifo	0x78	arm	proven-byte	proven:byte-identical PXI_fifo.c@dsi/1.2p1
0x201a254	PXIi_HandlerRecvFifoNotEmpty	0x100	arm	proven-byte	proven:byte-identical PXI_fifo.c@dsi/1.2p1
0x201a354	RTC_Init	0x6c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201a3c0	RTC_GetTimeAsync	0x70	arm	inferred-med	inferred:SdkOsMi:med:locks busy flag (0x2129d50+4), cmd index [0x18]=1(time), stores dst/callback/arg, RTCi_ReadRawTimeAs
0x201a430	RTC_GetTime	0x38	arm	inferred-med	inferred:SdkOsMi:med:RTC_GetTimeAsync with sync callback 0x201a920, then spin-wait on busy flag, returns result at +0x24
0x201a468	SDK_GetRtcState_0201a468	0xc	arm	inferred-low	inferred:SdkOsMi:low:returns constant address 0x2129d54 (RTC busy flag address)
0x201a474	RTCi_CommonCallback	0x444	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201a8b8	RTCi_ConvertBcdToBin	0x68	arm	inferred-med	inferred:SdkOsMi:med:rejects any nibble>=10 (returns 0), else sum(nibble*10^i) over 8 nibbles
0x201a920	RTCi_SyncCallback	0x10	arm	inferred-med	inferred:SdkOsMi:med:stores result r0 to [0x2129d50+0x24]
0x201a930	RTCi_WaitBusy	0x18	arm	inferred-med	inferred:SdkOsMi:med:spin while busy flag (0x2129d54)==1
0x201a948	RTCi_ReadRawTimeAsync	0x10	arm	proven-byte	proven:byte-identical RTC_internal.c@dsi/1.2p1
0x201a958	RTCi_WriteRawStatus2Async	0x10	arm	proven-byte	proven:byte-identical RTC_internal.c@dsi/1.2p1
0x201a968	RtcSendPxiCommand	0x2c	arm	proven-byte	proven:byte-identical RTC_internal.c@dsi/1.2p1
0x201a994	RTC_GetDayOfWeek	0xbc	arm	proven-byte	proven:byte-identical RTC_convert.c@dsi/1.2p1
0x201aa50	SDK_PXI_tag23_Init	0x28	arm	inferred-low	inferred:SdkOsMi:low:PXI_SetFifoRecvCallback(0x17,0x201aa78); clears busy 0x2129d78
0x201aa78	SDK_PXI_tag23_RecvCallback	0x118	arm	inferred-low	inferred:SdkOsMi:low:assembles 64-bit value from four 16-bit PXI chunks (type1) or single u16 (type2), then calls user cb
0x201ab90	SND_StopSeq	0x20	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201abb0	SND_PrepareSeq	0x28	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201abd8	SND_StartPreparedSeq	0x20	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201abf8	SND_PauseSeq	0x20	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201ac18	SND_SetPlayerTempoRatio	0x18	arm	inferred-med	inferred:SdkOsMi:med:tail-calls SNDi_SetPlayerParam(player, offset 0x1a, val, size 2)
0x201ac30	SND_SetPlayerVolume	0x18	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201ac48	SND_SetPlayerChannelPriority	0x18	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201ac60	SND_SetTrackPan	0x1c	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201ac7c	SND_SetTrackAllocatableChannel	0x28	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201aca4	SND_StartTimer	0x28	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201accc	SND_StopTimer	0x64	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201ad30	SND_LockChannel	0x20	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201ad50	SND_UnlockChannel	0x20	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201ad70	SND_SetChannelVolume	0x28	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201ad98	SND_SetChannelPan	0x20	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201adb8	SND_SetupChannelPcm	0x4c	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201ae04	SND_InvalidateSeqData	0x20	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201ae24	SND_InvalidateBankData	0x20	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201ae44	SND_InvalidateWaveData	0x20	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201ae64	SND_SetMasterVolume	0x20	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201ae84	SND_SetOutputSelector	0x28	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201aeac	SND_SetMasterPan	0x20	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201aecc	SND_ResetMasterPan	0x20	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201aeec	SND_ReadDriverInfo	0x20	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201af0c	SNDi_SetPlayerParam	0x28	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201af34	SNDi_SetTrackParam	0x28	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201af5c	SNDi_SetSurroundDecay	0x20	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201af7c	PushCommand_impl	0x44	arm	proven-byte	proven:byte-identical SND_interface.c@dsi/1.2p1
0x201afc0	SND_Init	0x38	arm	proven-byte	proven:byte-identical SND_main.c@dsi/1.2p1
0x201aff8	SNDi_LockMutex	0x14	arm	inferred-high	inferred:SdkOsMi:high:tail-calls OS_LockMutex(0x2129d94)
0x201b00c	SNDi_UnlockMutex	0x14	arm	inferred-high	inferred:SdkOsMi:high:tail-calls OS_UnlockMutex(0x2129d94)
0x201b020	SND_CommandInit	0xd0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201b0f0	SND_RecvCommandReply	0x100	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201b1f0	SND_AllocCommand	0x88	arm	proven-byte	proven:byte-identical SND_command.c@dsi/1.2p1
0x201b278	SND_PushCommand	0x38	arm	proven-byte	proven:byte-identical SND_command.c@dsi/1.2p1
0x201b2b0	SND_FlushCommand	0x19c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201b44c	SND_WaitForCommandProc	0x6c	arm	proven-byte	proven:byte-identical SND_command.c@dsi/1.2p1
0x201b4b8	SND_GetCurrentCommandTag	0x2c	arm	proven-byte	proven:byte-identical SND_command.c@dsi/1.2p1
0x201b4e4	SND_IsFinishedCommandTag	0x50	arm	proven-byte	proven:byte-identical SND_command.c@dsi/1.2p1
0x201b534	SND_CountFreeCommand	0x3c	arm	proven-byte	proven:byte-identical SND_command.c@dsi/1.2p1
0x201b570	SND_CountReservedCommand	0x3c	arm	proven-byte	proven:byte-identical SND_command.c@dsi/1.2p1
0x201b5ac	SND_CountWaitingCommand	0x1c	arm	proven-byte	proven:byte-identical SND_command.c@dsi/1.2p1
0x201b5c8	PxiFifoCallback	0x24	arm	proven-byte	proven:byte-identical SND_command.c@dsi/1.2p1
0x201b5ec	SND_InitPXI	0x64	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201b650	RequestCommandProc	0x28	arm	proven-byte	proven:byte-identical SND_command.c@dsi/1.2p1
0x201b678	AllocCommand	0x48	arm	proven-byte	proven:byte-identical SND_command.c@dsi/1.2p1
0x201b6c0	IsCommandAvailable	0x40	arm	proven-byte	proven:byte-identical SND_command.c@dsi/1.2p1
0x201b700	SND_AlarmInit	0x38	arm	proven-byte	proven:byte-identical SND_alarm.c@dsi/1.2p1
0x201b738	SNDi_IncAlarmId	0x20	arm	proven-byte	proven:byte-identical SND_alarm.c@dsi/1.2p1
0x201b758	SNDi_CallAlarmHandler	0x44	arm	proven-byte	proven:byte-identical SND_alarm.c@dsi/1.2p1
0x201b79c	SND_GetPlayerStatus	0x28	arm	proven-byte	proven:byte-identical SND_work.c@dsi/1.2p1
0x201b7c4	SND_GetChannelStatus	0x28	arm	proven-byte	proven:byte-identical SND_work.c@dsi/1.2p1
0x201b7ec	SND_ReadChannelInfo	0x17c	arm	inferred-med	inferred:SdkOsMi:med:fills channel info struct from driver info (0x54 stride, 16 channels, bit tests +0x1c4/+0x180)
0x201b968	SNDi_GetFinishedCommandTag	0x24	arm	proven-byte	proven:byte-identical SND_work.c@dsi/1.2p1
0x201b98c	SNDi_InitSharedWork	0x7c	arm	proven-byte	proven:byte-identical SND_work.c@dsi/1.2p1
0x201ba08	SND_CalcChannelVolume	0x70	arm	proven-byte	proven:byte-identical SND_util.c@dsi/1.2p1
0x201ba78	SND_AssignWaveArc	0xd0	arm	proven-byte	proven:byte-identical SND_bank.c@dsi/1.2p1
0x201bb48	SND_DestroyBank	0x98	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201bbe0	SND_DestroyWaveArc	0x48	arm	proven-byte	proven:byte-identical SND_bank.c@dsi/1.2p1
0x201bc28	SND_GetFirstInstDataPos	0x20	arm	proven-byte	proven:byte-identical SND_bank.c@dsi/1.2p1
0x201bc48	SND_GetNextInstData	0x1ac	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201bdf4	SND_GetWaveDataCount	0x8	arm	proven-byte	proven:byte-identical SND_bank.c@dsi/1.2p1
0x201bdfc	SND_SetWaveDataAddress	0x34	arm	proven-byte	proven:byte-identical SND_bank.c@dsi/1.2p1
0x201be30	SND_GetWaveDataAddress	0x3c	arm	proven-byte	proven:byte-identical SND_bank.c@dsi/1.2p1
0x201be6c	TPi_PxiCallback	0x274	arm	inferred-med	inferred:SdkOsMi:med:PXI tag-6 (touch panel) recv callback: reads touch sample 0x2ffffaa (x12/y12/valid/validity), ring b
0x201c0e0	TP_Init	0x74	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201c154	TP_GetUserInfo	0x94	arm	inferred-med	inferred:SdkOsMi:med:reads calibration words from NVRAM user info 0x2fffc80+0x58..0x63, TP_CalcCalibrateParam, else zeroe
0x201c1e8	TP_SetCalibrateParam	0xf0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201c2d8	TP_RequestAutoSamplingStart	0x108	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201c3e0	TP_RequestAutoSamplingStop	0xa0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201c480	GX_GetBankForOBJExtPltt	0x10	arm	proven-byte	proven:byte-identical GX_vramcnt.c@dsi/1.2p1
0x201c490	TP_CalcCalibrateParam	0x1ec	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201c67c	TP_GetCalibratedPoint	0x11c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201c798	TP_WaitBusy	0x18	arm	inferred-high	inferred:SdkOsMi:high:spin while ([0x212b8e4+0x3a] & flag)
0x201c7b0	TP_CheckBusy	0x14	arm	inferred-high	inferred:SdkOsMi:high:returns [0x212b8e4+0x38] & flag
0x201c7c4	PXI_PollFifoWhileBusy	0x84	arm	inferred-low	inferred:SdkOsMi:low:loops while flag@0x212b950 set: calls PXIi_HandlerRecvFifoNotEmpty when in IRQ mode/IRQ-disabled/IME
0x201c848	PMi_SyncResultCallback	0xc	arm	inferred-low	inferred:SdkOsMi:low:if r1 != 0 then *r1 = r0 (stores result)
0x201c854	PMi_CallCallback	0x30	arm	inferred-med	inferred:SdkOsMi:med:clears busy [0x212b920+0x30], calls saved callback [0x34](arg [0x38], result r0)
0x201c884	OSi_WaitVBlankCountChange	0x34	arm	inferred-low	inferred:SdkOsMi:low:reads 0x2fffc3c (vblank count) into volatile and spins until it changes
0x201c8b8	PM_Init	0xa0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201c958	PMi_PxiCallback	0x120	arm	inferred-med	inferred:SdkOsMi:med:PXI tag-8 recv: decode cmd (0x60..0x63,0x70) and subcommand, sets result/flag, calls PMi_CallCallbac
0x201ca78	PMi_SendPxiCommandAsync	0x84	arm	inferred-med	inferred:SdkOsMi:med:sets busy [0x30], result ptr [0x3c], callback [0x34], arg [0x38]; sends each command word via 0x201c
0x201cafc	PMi_SendPxiCommandSync	0xc4	arm	inferred-med	inferred:SdkOsMi:med:loops PMi_SendPxiCommandAsync with PMi_SyncResultCallback until sent, spin-waits with OS_SpinWaitSys
0x201cbc0	PMi_WriteRegister	0x8c	arm	inferred-low	inferred:SdkOsMi:low:SendPxiCommandSync(0x3006000) then waits 0x201d314, then sends (0x2006200|reg) and (0x1010000|value)
0x201cc4c	PMi_SendCommandAsync	0x48	arm	inferred-med	inferred:SdkOsMi:med:builds 2-word PXI msg (0x2006100|cmd8, 0x1010000|data16), calls PMi_SendPxiCommandAsync(msg,2,result
0x201cc94	PMi_SendCommandSync	0x38	arm	inferred-med	inferred:SdkOsMi:med:PMi_SendCommandAsync with PMi_SyncResultCallback, PXI_PollFifoWhileBusy, returns result
0x201cccc	PM_SetLEDPatternAsync	0x64	arm	inferred-med	inferred:SdkOsMi:med:maps pattern 1,2,3 -> cmd 1,3,2, invalid -> 0xffff, then PMi_SendCommandAsync(cmd,0,0,cb,arg)
0x201cd30	PM_SetLEDPattern	0x28	arm	inferred-med	inferred:SdkOsMi:med:sync wrapper: PM_SetLEDPatternAsync with sync callback, polls, returns result
0x201cd58	PM_SetBackLightAsync	0x88	arm	inferred-med	inferred:SdkOsMi:med:(target 0/1/2, sw 0/1) -> cmd 6/7,4/5,8/9 else 0xffff, PMi_SendCommandAsync
0x201cde0	PM_SetBackLight	0x28	arm	inferred-med	inferred:SdkOsMi:med:sync wrapper of PM_SetBackLightAsync
0x201ce08	PM_ForceToPowerOffAsync	0x4c	arm	inferred-med	inferred:SdkOsMi:med:sets state [0x212b920+0x14]=3, runs hooks (0x201d70c, 0x201d650), sends cmd 0xe
0x201ce54	PMi_ForceToPowerOffSync	0x4c	arm	inferred-low	inferred:SdkOsMi:low:PM_ForceToPowerOffAsync with sync cb; temporarily sets mask 0x20dfbe4=0xc, polls, restores 2
0x201cea0	PM_ForceToPowerOff	0x40	arm	inferred-med	inferred:SdkOsMi:med:retry until sync call succeeds (SpinWaitSysCycles 0x51d23), then irq disable, 0x2015918, 0x21894e4, 
0x201cee0	PM_SetAmpGain	0x30	arm	inferred-low	inferred:SdkOsMi:low:if 0x201d550 (amp enabled) then PMi_SendCommandSync(0x10, gain(u16), 0)
0x201cf10	PM_GetBackLight	0x60	arm	inferred-med	inferred:SdkOsMi:med:PMi_SendCommandSync(0xf,3,&val): top = bit3, bottom = bit2 of PMIC reg0
0x201cf70	PMi_SendPxiWord	0x2c	arm	inferred-med	inferred:SdkOsMi:med:loop PXI_SendWordByFifo(8=PM, word) until it succeeds
0x201cf9c	PMi_StopAllDmaForSleep	0x9c	arm	inferred-low	inferred:SdkOsMi:low:for DMA0-3 (0x040000b8+i*12): saves CNT, if timing is card/GXFIFO waits ROMCTRL busy (0x040001a4 bit
0x201d038	PM_GoSleepMode	0x2dc	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201d314	PMi_SetLCDPowerCore	0x200	arm	inferred-med	inferred:SdkOsMi:med:sw 0: PM_SetAmpGain(0), wait vblank, clear POWCNT1 bit0 (0x04000304); sw 1: set bit0, restore gain [
0x201d514	PM_SetLCDPower	0x3c	arm	inferred-med	inferred:SdkOsMi:med:if sw!=1: sw=0 and if GX display on (0x2012e58) turn off (0x2012e68); then PMi_SetLCDPowerCore(sw,0,
0x201d550	PMi_IsLCDPowerOn	0x1c	arm	inferred-low	inferred:SdkOsMi:low:returns POWCNT1 (0x04000304) bit0
0x201d56c	PMi_InsertCallbackInfo	0x8c	arm	inferred-med	inferred:SdkOsMi:med:sorted insert into singly linked callback list by priority (info+8), mode 0/1 changes tie-break; und
0x201d5f8	PMi_DeleteCallbackInfo	0x58	arm	inferred-med	inferred:SdkOsMi:med:removes info from singly linked list under irq disable
0x201d650	PMi_CallCallbackList	0x28	arm	inferred-med	inferred:SdkOsMi:med:walks list calling info->func(info->arg) (+0/+4), next at +0xc
0x201d678	PM_PrependPreSleepCallback	0x20	arm	inferred-med	inferred:SdkOsMi:med:PMi_InsertCallbackInfo(0x212b93c, info, -255, 1)
0x201d698	PM_AppendPostSleepCallback	0x20	arm	inferred-med	inferred:SdkOsMi:med:PMi_InsertCallbackInfo(0x212b924, info, 255, 0)
0x201d6b8	PM_InsertPreSleepCallback	0x24	arm	inferred-med	inferred:SdkOsMi:med:PMi_InsertCallbackInfo(0x212b93c, info, priority, 0)
0x201d6dc	PM_DeletePreSleepCallback	0x18	arm	inferred-med	inferred:SdkOsMi:med:PMi_DeleteCallbackInfo(0x212b93c, info)
0x201d6f4	PM_DeletePostSleepCallback	0x18	arm	inferred-med	inferred:SdkOsMi:med:PMi_DeleteCallbackInfo(0x212b924, info)
0x201d70c	PMi_ForceToPowerOffPrepare	0xa8	arm	inferred-low	inferred:SdkOsMi:low:SpinWait 0x360000 cycles, sets mask 0x20dfbe4=0xe, PM_SetBackLight(2,0) with retry, PM_SetLCDPower(1
0x201d7b4	PMi_RecordVBlankCount	0x1c	arm	inferred-low	inferred:SdkOsMi:low:state[0x10] = [0x2fffc3c]
0x201d7d0	STD_CopyString	0x34	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201d804	STD_CopyLString	0x104	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201d908	STD_SearchString	0x64	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201d96c	STD_GetStringLength	0x84	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201d9f0	STD_CompareString	0xb8	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201daa8	STD_CompareNString	0xe8	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201db90	string_put_char	0x2c	arm	proven-byte	proven:byte-identical OS_printf.c@dsi/1.2p1
0x201dbbc	string_fill_char	0x54	arm	proven-byte	proven:byte-identical OS_printf.c@dsi/1.2p1
0x201dc10	string_put_string	0x58	arm	proven-byte	proven:byte-identical OS_printf.c@dsi/1.2p1
0x201dc68	STD_TSPrintf	0x2c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201dc94	STD_TSNPrintf	0x28	arm	inferred-high	inferred:SdkOsMi:high:va_list setup then STD_TVSNPrintf(buf, len, fmt, va)
0x201dcbc	STD_TVSNPrintf	0x7dc	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201e498	STD_GetUnicodeConversionTables	0x2c	arm	inferred-low	inferred:SdkOsMi:low:returns two table pointers ([0x20dfbec] and [0x20dfbf0]) via out params if non-NULL
0x201e4c4	STD_ConvertStringSjisToUnicode	0x234	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201e6f8	STD_ConvertStringUnicodeToSjis	0x254	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201e94c	WM_Init	0x28	arm	inferred-med	inferred:SdkOsMi:med:calls WmInitCore(buf,dmaNo,0xf00); on failure clears wm sys buf field +0x16; 0x212b960 = WM sys-buf 
0x201e974	WmInitCore	0x264	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201ebd8	WM_Finish	0x70	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201ec48	WMi_SetCallbackTable	0x18	arm	inferred-high	inferred:SdkOsMi:high:sysBuf->callbackTable[id]=cb (sysBuf+0x18+id*4)
0x201ec60	WmGetCommandBuffer4Arm7	0x60	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201ecc0	WMi_SendCommand	0xac	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201ed6c	WMi_SendCommandDirect	0x70	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201eddc	WMi_GetSystemWork	0x10	arm	inferred-high	inferred:SdkOsMi:high:returns [0x212b960+4] (WM sys buffer pointer)
0x201edec	WMi_CheckInitialized	0x1c	arm	inferred-high	inferred:SdkOsMi:high:flag@0x212b960 !=0 ? 0(WM_ERRCODE_SUCCESS) : 3(WM_ERRCODE_ILLEGAL_STATE-uninitialized)
0x201ee08	WMi_CheckIdle	0x44	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201ee4c	WMi_CheckStateEx	0x90	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201eedc	WmReceiveFifo	0x3e8	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201f2c4	WmClearFifoRecvFlag	0x24	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201f2e8	WM_GetAID	0x30	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201f318	WM_GetConnectedAIDs	0x30	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201f348	WMi_InsertPreSleepCallback	0x34	arm	inferred-low	inferred:SdkOsMi:low:sets sleep-callback fields in 0x212b960 and PM_InsertPreSleepCallback(0x212b968, prio 0x3e8)
0x201f37c	WMi_DeletePreSleepCallback	0x14	arm	inferred-low	inferred:SdkOsMi:low:PM_DeletePreSleepCallback(0x212b968)
0x201f390	WMi_PreSleepCallback_veneer	0xc	arm	inferred-low	inferred:SdkOsMi:low:veneer ldr ip,=0x2019dd4 (OS_Terminate wrapper); WM pre-sleep hook terminates
0x201f39c	WMi_IsTwlWirelessAvailable	0x28	arm	inferred-low	inferred:SdkOsMi:low:veneer1()==1 && veneer2()==0 (TWL-only wireless mode checks via 0x218a5d4/0x218a5fc)
0x201f3c4	WM_SetPortCallback	0xd8	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201f49c	WM_GetMPSendBufferSize	0x70	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201f50c	WM_GetMPReceiveBufferSize	0xcc	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201f5d8	WM_GetAllowedChannel	0x30	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201f608	WM_GetLinkLevel	0x94	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201f69c	WM_GetDispersionBeaconPeriod	0x94	arm	inferred-med	inferred:SdkOsMi:med:sum of MAC bytes + vblank count, *7 mod 20 + 0xc8
0x201f730	WM_GetDispersionScanPeriod	0x98	arm	inferred-med	inferred:SdkOsMi:med:sum of MAC bytes + vblank count, *13 mod 10 + 0x1e
0x201f7c8	WM_GetNextTgid	0x70	arm	inferred-med	inferred:SdkOsMi:med:lazy init from RTC (RTC_Init/RTC_GetTime) into static 0x20f24c0 then increments and returns u16
0x201f838	WM_Enable	0x10	arm	inferred-med	inferred:SdkOsMi:med:tail-calls WMi_Enable(cb, 0)
0x201f848	WMi_Enable	0x6c	arm	inferred-med	inferred:SdkOsMi:med:Chk(1,0), sets cb[3], SendCommand(3, 4 params), WMi_InsertPreSleepCallback
0x201f8b4	WM_Disable	0x44	arm	inferred-med	inferred:SdkOsMi:med:Chk(1), SetCallbackTable, SendCommand(4,0)
0x201f8f8	WM_PowerOn	0x44	arm	inferred-med	inferred:SdkOsMi:med:Chk(1), SendCommand(5,0)
0x201f93c	WM_PowerOff	0x48	arm	inferred-med	inferred:SdkOsMi:med:Chk(1,2), SendCommand(6,0)
0x201f984	WM_Reset	0x3c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201f9c0	WM_SetParentParameter	0xec	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201faac	WmCheckParentParameter	0x50	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201fafc	WMi_StartParentEx	0x78	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201fb74	WM_StartParent	0x10	arm	inferred-high	inferred:SdkOsMi:high:tail-call WMi_StartParentEx(cb, 1)
0x201fb84	WM_EndParent	0x44	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201fbc8	WM_StartScanEx	0x164	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201fd2c	WM_EndScan	0x44	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201fd70	WM_StartConnectEx	0xe0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201fe50	WM_Disconnect	0xf0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x201ff40	WMi_StartMP	0x180	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20200c0	WM_StartMPEx	0x68	arm	inferred-med	inferred:SdkOsMi:med:small wrapper calling WMi_StartMP with extended args
0x2020128	WM_SetMPDataToPortEx	0x138	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2020260	WM_EndMP	0x78	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20202d8	WM_StartDataSharing	0x240	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2020518	WM_EndDataSharing	0x4c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2020564	WM_StepDataSharing	0x330	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2020894	WmDataSharingSetDataCallback	0xd8	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x202096c	WmDataSharingReceiveCallback_Parent	0x134	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2020aa0	WmDataSharingReceiveCallback_Child	0xe4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2020b84	WmDataSharingReceiveData	0xd0	arm	inferred-med	inferred:SdkOsMi:med:irq-disable, gathers per-aid shared data using WmGetSharedDataAddress and MI_CpuCopy, clears/fills
0x2020c54	WmDataSharingSendDataSet	0x150	arm	inferred-med	inferred:SdkOsMi:med:irq-disable, WM_GetConnectedAIDs, builds shared data set, WM_SetMPDataToPortEx, restores
0x2020da4	WM_GetSharedDataAddress	0x54	arm	inferred-med	inferred:SdkOsMi:med:wrapper computing address of aid's slot via WmGetSharedDataAddress
0x2020df8	WmGetSharedDataAddress	0x30	arm	inferred-med	inferred:SdkOsMi:med:small helper calling 0x2015528 (MI_CpuFill/Clear) to compute/clear shared slot address
0x2020e28	WM_SetGameInfo	0xc4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2020eec	WM_MeasureChannel	0x7c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2020f68	WM_SetEntry	0x54	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x2020fbc	SDK_veneer_to_0200df54_0x02020fbc	0xc	arm	inferred-low	inferred:SdkOsMi:low:ldr ip,=0x200df54; bx ip; result compared with 3 in WmInitCore (console/mode check)
0x2020fc8	GAME_vtable_method_02020fc8	0x3c	arm	inferred-low	inferred:SdkOsMi:low:not SDK: referenced from data pointer table at 0x2116594; if byte@0x212c4b8==0 calls fnptr table[obj
0x2024b28	FS_UnloadOverlayImage	0x10	arm	proven-byte	proven:byte-identical FS_overlay.c@dsi/1.2p1
0x2029a50	MI_CpuClearFast	0x18	arm	inferred-low	inferred:SdkMidGame:low:tail-calls 0x2015b10 (32B stm fill) with r0=0,(dst=r0,size=r1); 30 callers; single copy in game code
0x2049a28	GAME_InitIrqVBlankVCount	0x6c	arm	inferred-med	inferred:SdkMidGame:med:OS_SetIrqFunction(0x2016de0) x3 for masks 0x80,1,4 then OS_EnableIrqMask(5), DISPSTAT|=0x20, IME=1 v
0x2049a94	GAME_VBlankIrqHandler	0x144	arm	inferred-med	inferred:SdkMidGame:med:registered for mask 1 (V-blank) by 0x2049a28 via literal 0x2049a88; copies 0x2000-byte buffers to VR
0x20829d8	GAME_InitSystem	0xd0	arm	inferred-med	inferred:SdkMidGame:med:called first from NitroMain; calls OS_Init-thunk 0x2018530, GX_Init 0x2012c40, GX_DispOff 0x2012e68,
0x208455c	GAME_Rand_Thumb	0x12c	thumb	inferred-med	inferred:SdkMidGame:med:THUMB GBA-engine helper: state=ror(state*3,13); 377 arm_call_thumb callers; not compiler/SDK output
0x208e0b0	ntmv_HeapAllocIrqSafe	0x30	arm	inferred-med	inferred:SdkTail:med:clears IME (0x4000208), calls NNS_FndAllocFromExpHeapEx(heap=[r0],size,align=4), restores IME; game 
0x208e0e0	ntmv_HeapAllocExIrqSafe	0x2c	arm	inferred-med	inferred:SdkTail:med:same as 0x208e0b0 but forwards caller alignment; IME-protected NNS_FndAllocFromExpHeapEx
0x208e10c	ntmv_HeapFreeIrqSafe	0x2c	arm	inferred-med	inferred:SdkTail:med:IME-protected NNS_FndFreeToExpHeap(heap=[r0],ptr)
0x209003c	GAME_TextEnc_UTF16_Encode	0x78	arm	inferred-med	inferred:SdkMidGame:med:f(_,dst,n,wc): wc<0x10000 -> strh else surrogate pair 0xD800|..,0xDC00|..; returns bytes written
0x20900b4	GAME_TextDec_UTF16	0xb0	arm	inferred-med	inferred:SdkMidGame:med:decodes BMP or surrogate pair (0xD800/0xDC00 masks) returning code point and consumed length via r3
0x2090164	GAME_TextEnc_UTF8_Encode	0x12c	arm	inferred-med	inferred:SdkMidGame:med:1-4 byte UTF-8 emit with ranges 0x80/0x800/0x10000/0x200000 and 0xC0/0xE0/0xF0 lead bytes
0x2090290	GAME_TextDec_UTF8	0x108	arm	inferred-med	inferred:SdkMidGame:med:decodes 1-4 byte UTF-8 (0xE0/0xF0/0xF8 lead masks), returns code point, length via r3
0x2090398	GAME_TextEnc_Latin1_Encode	0x2c	arm	inferred-med	inferred:SdkMidGame:med:stores wc as one byte if wc<0x100 else returns 0
0x20903d4	GAME_TextDec_Latin1	0x50	arm	inferred-med	inferred:SdkMidGame:med:returns unsigned byte, length 1
0x2090424	GAME_TextEnc_ASCII_Encode	0x2c	arm	inferred-med	inferred:SdkMidGame:med:stores wc if wc<0x80 else 0
0x2090460	GAME_TextDec_SignedByte	0x50	arm	inferred-low	inferred:SdkMidGame:low:ldrsb decode, length 1
0x20a3798	OSi_CardLockPollAlarmProc	0x58	arm	inferred-low	inferred:SdkTail:low:VAlarm-style callback: calls fn ptr [r4+0x34](arg [r4+0x38]); on success OS_SignalEvent(ev,1) else r
0x20a37f0	OSi_CardTryLockCheck	0x1c	arm	inferred-low	inferred:SdkTail:low:returns (OS_TryLockCard(lockID)==0) via thunk 0x2017364; the poll predicate stored in [ctx+0x34]
0x20a380c	CARD_Init	0xf4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a3900	CARD_IsEnabled	0x10	arm	inferred-high	inferred:SdkTail:high:returns static CARDi_EnableFlag
0x20a3910	CARD_CheckEnabled	0x18	arm	proven-byte	proven:byte-identical CARD_common.c@dsi/1.2p1
0x20a3928	CARD_Enable	0x10	arm	inferred-high	inferred:SdkTail:high:stores arg into CARDi_EnableFlag
0x20a3938	CARDi_GetCardRomHeaderAddr	0xc	arm	inferred-med	inferred:SdkTail:med:returns constant 0x02fffa80 (HW_CARD_ROM_HEADER)
0x20a3944	CARDi_GetRomHeaderAddr	0xc	arm	inferred-med	inferred:SdkTail:med:returns constant 0x02fffe00 (HW_ROM_HEADER_BUF, TWL map)
0x20a3950	CARDi_GetTwlRomHeaderAddr	0xc	arm	inferred-med	inferred:SdkTail:med:returns constant 0x02ffe000 (HW_TWL_ROM_HEADER_BUF); [+0x1b4]=access control read by callers
0x20a395c	CARD_LockRom	0x70	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a39cc	CARD_UnlockRom	0x1c	arm	proven-byte	proven:byte-identical CARD_common.c@dsi/1.2p1
0x20a39e8	CARDi_LockResource	0x78	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a3a60	CARDi_UnlockResource	0x80	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a3ae0	CARDi_GetAccessLevel	0x74	arm	inferred-low	inferred:SdkTail:low:returns 7 if BootType==1 else bitmask (4,1,2) built from TWL header access-control word [0x1b4]; cal
0x20a3b54	CARDi_WaitAsync	0x20	arm	inferred-med	inferred:SdkTail:med:tail-calls CARDi_WaitTask(&cardi_common,0,0,0) (wait for idle, return result==SUCCESS)
0x20a3b74	CARDi_InitResourceLock	0x28	arm	inferred-low	inferred:SdkTail:low:sets lock_owner=-3, lock_ref=0, lock_target=0, lock counters in cardi_common (the first block of CAR
0x20a3b9c	CARDi_InitCommandArg	0x4c	arm	inferred-low	inferred:SdkTail:low:zero-fills 0x60B cardi_arg, DC_FlushRange, PXI_SetFifoRecvCallback(tag 0xb=FS, CARDi_OnFifoRecv) (re
0x20a3be8	CARDi_NotifyEventHooks	0x70	arm	inferred-low	inferred:SdkTail:low:irq-safe walk of a callback list, calls node->cb(node->arg,r0,r1); invoked from pulled-out callback 
0x20a3c58	CARDi_SetTask	0x74	arm	inferred-med	inferred:SdkTail:med:async: OS_SetThreadPriority+store task+flag|=8+WakeupThreadDirect; sync: call task then CARDi_EndTas
0x20a3ccc	CARDi_TaskThread	0x4c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a3d18	CARDi_WaitTask	0x78	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a3d90	CARDi_ReadEnd	0x4c	arm	inferred-med	inferred:SdkTail:med:clears flag bits 0x4c, OS_WakeupThread(busy_q), then invokes stored callback(arg)
0x20a3ddc	CARDi_GetDmaFuncTable	0x38	arm	inferred-low	inferred:SdkTail:low:maps DMA no (bit4=alt) to one of two function tables (0x20de6f0/next); [tbl+4] used as stop-DMA fn
0x20a3e14	CARDi_InvalidateICache	0x1c	arm	inferred-low	inferred:SdkTail:low:len>=threshold ? IC_InvalidateAll : IC_InvalidateRange (0x20184e8/0x20184f4)
0x20a3e30	CARDi_InvalidateDCache	0x5c	arm	inferred-low	inferred:SdkTail:low:len>=threshold ? DC_StoreAll-like : 32B-align + DC_StoreRange edges + DC_Invalidate + WaitWriteBuffe
0x20a3e8c	CARDi_OnFifoRecv	0x34	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a3ec0	CARDi_SetRomOp	0x80	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a3f40	CARDi_IsRomNormalMode	0x40	arm	inferred-low	inferred:SdkTail:low:0 if BootType==1 else TWL header access ctrl bit5 set && bit8 clear; selects NTR-normal vs game-mode
0x20a3f80	CARDi_SetRomOpReadPage	0x48	arm	inferred-med	inferred:SdkTail:med:opcode 0xB7 (or 0x00 in normal mode) + page addr via CARDi_SetRomOp, then ROMCTRL = [HW_ROMCTRL_ARG]
0x20a3fc8	CARDi_ReadRomIDCore	0x68	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a4030	CARDi_ReadRomStatusCore	0x68	arm	inferred-low	inferred:SdkTail:low:opcode 0xD6 (only if header flag 0x20000000), ROMCTRL 0xA7.. start, returns REG_CARD_DATA (status)
0x20a4098	CARDi_WaitRomStatus	0x60	arm	inferred-low	inferred:SdkTail:low:polls 0xD6 status until masked bits clear, issuing 0xB5 (0x20a40f8) once and yielding (0x2017ce8) wh
0x20a40f8	CARDi_SendRomOpB5	0x4c	arm	inferred-low	inferred:SdkTail:low:opcode 0xB5 via SetRomOp, ROMCTRL 0xA0.. start, waits busy clear (bit31)
0x20a4144	CARDi_ReadCard	0x11c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a4260	CARDi_OnReadCard	0xa0	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a4300	CARDi_SetCardDma	0x7c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a437c	CARDi_ReadRomAsyncEnd	0x30	arm	inferred-low	inferred:SdkTail:low:ReadRomIDCore + CheckPulledOut, WaitRomStatus(8), clear cmd result, CARDi_ReadEnd
0x20a43ac	CARDi_IsAsyncReadOk	0xb4	arm	inferred-med	inferred:SdkTail:med:dma<=3 && len!=0 && dst 32B aligned && dst..dst+len not TCM && (src|len)&0x1ff==0 -> TRUE; equals is
0x20a4460	CARDi_ReadRomSyncCore	0x4c	arm	inferred-med	inferred:SdkTail:med:calls rom_stat.read_func(ctx) with saved src/dst/len, ReadRomID, CheckPulledOut, WaitRomStatus(8), C
0x20a44ac	CARDi_ReadRom	0x188	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a4634	CARDi_InitRomAccess	0x7c	arm	inferred-low	inferred:SdkTail:low:sets rom_stat.read_func=CARDi_ReadCard; if BootType==1 && hdr[0x80]: CARD_LockRom, CARDi_ReadCard 0x
0x20a46b0	CARD_WaitRomAsync	0xc	arm	inferred-high	inferred:SdkTail:high:tail-thunk to CARDi_WaitAsync (0x20a3b54)
0x20a46bc	CARDi_GetRomSignature	0x18	arm	inferred-low	inferred:SdkTail:low:tail-calls MI copy with src=0x217e030 (signature buffer) len 0x88
0x20a46d4	CARD_InitPulledOutCallback	0x34	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a4708	CARDi_PulledOutCallback	0x90	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a4798	CARD_IsPulledOut	0x10	arm	inferred-high	inferred:SdkTail:high:returns pulled-out flag word [+4] of static block 0x217e2c0
0x20a47a8	CARD_TerminateForPulledOut	0x40	arm	inferred-med	inferred:SdkTail:med:checks fold bit 0x8000 of HW_BUTTON_XY(0x2ffffa8), PM_ForceToPowerOff(0x201cea0), then finalize/halt
0x20a47e8	CARDi_CheckPulledOut	0x50	arm	inferred-med	inferred:SdkTail:med:irq off; compares current HW_ROM_ID(0x2fffc00) with arg, on mismatch calls CARDi_PulledOutCallback(0
0x20a4838	CARDi_SendtoPxi	0x50	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20a8158	CARD_LockBackup	0x10	arm	proven-byte	proven:byte-identical CARD_common.c@dsi/1.2p1
0x20bf184	NNS_SndInit	0x7c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20bf200	NNS_SndMain	0x30	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20bf230	NNS_Snd_unknown_020bf230	0xc	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf23c	NNS_Snd_unknown_020bf23c	0x20	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf25c	NNS_SndStopAll	0x58	arm	inferred-low	inferred:SdkTail:low:stops players/streams, SND_StopTimer(0xffff,0xffff,0xffff,0) cmd 0xd, flush and wait reply
0x20bf2b4	NNS_SndUpdateDriverInfo	0xd4	arm	inferred-low	inferred:SdkTail:low:double-buffers 0x11e0B SND driver info block via SND_UpdateDriverInfo/DC_Invalidate
0x20bf388	NNS_Snd_unknown_020bf388	0x4c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf3d4	NNS_Snd_unknown_020bf3d4	0x38	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf40c	NNS_Snd_unknown_020bf40c	0xc	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf418	NNS_Snd_unknown_020bf418	0x44	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf45c	NNS_Snd_unknown_020bf45c	0x30	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf48c	NNS_Snd_unknown_020bf48c	0x1c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf4a8	NNS_Snd_unknown_020bf4a8	0x20	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf4c8	NNS_Snd_unknown_020bf4c8	0x1c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf4e4	NNS_Snd_unknown_020bf4e4	0x44	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf528	NNS_Snd_unknown_020bf528	0x18	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf540	NNS_Snd_unknown_020bf540	0x12c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf66c	NNS_Snd_unknown_020bf66c	0x3c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf6a8	NNS_Snd_unknown_020bf6a8	0x28	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf6d0	NNS_Snd_unknown_020bf6d0	0x24	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf6f4	NNS_Snd_unknown_020bf6f4	0x5c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf750	NNS_Snd_unknown_020bf750	0x78	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf7c8	NNS_Snd_unknown_020bf7c8	0x18	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf7e0	NNS_Snd_unknown_020bf7e0	0x20	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf800	NNS_Snd_unknown_020bf800	0x18	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf818	NNS_Snd_unknown_020bf818	0x84	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf89c	NNS_Snd_unknown_020bf89c	0x10	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf8ac	NNS_Snd_unknown_020bf8ac	0x40	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf8ec	NNS_Snd_unknown_020bf8ec	0x10	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf8fc	NNS_Snd_unknown_020bf8fc	0x58	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf954	NNS_Snd_unknown_020bf954	0xc	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf960	NNS_Snd_unknown_020bf960	0x1c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf97c	NNS_Snd_unknown_020bf97c	0x18	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf994	NNS_Snd_unknown_020bf994	0x14	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf9a8	NNS_Snd_unknown_020bf9a8	0x14	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf9bc	NNS_Snd_unknown_020bf9bc	0x20	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf9dc	NNS_Snd_unknown_020bf9dc	0x20	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bf9fc	NNS_Snd_unknown_020bf9fc	0x20	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bfa1c	NNS_Snd_unknown_020bfa1c	0x20	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bfa3c	NNS_Snd_unknown_020bfa3c	0x2c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bfa68	NNS_Snd_unknown_020bfa68	0xb4	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bfb1c	NNS_Snd_unknown_020bfb1c	0x164	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bfc80	NNS_Snd_unknown_020bfc80	0x9c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bfd1c	NNS_Snd_unknown_020bfd1c	0xc	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bfd28	NNS_Snd_unknown_020bfd28	0x50	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bfd78	NNS_Snd_unknown_020bfd78	0x50	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bfdc8	NNS_Snd_unknown_020bfdc8	0x28	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bfdf0	NNS_Snd_unknown_020bfdf0	0x58	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bfe48	NNS_Snd_unknown_020bfe48	0x48	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bfe90	NNS_Snd_unknown_020bfe90	0x50	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bfee0	NNS_Snd_unknown_020bfee0	0x54	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bff34	NNS_Snd_unknown_020bff34	0x38	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bff6c	NNS_Snd_unknown_020bff6c	0x6c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20bffd8	NNS_Snd_unknown_020bffd8	0x80	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0058	NNS_Snd_unknown_020c0058	0x50	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c00a8	NNS_Snd_unknown_020c00a8	0x60	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0108	NNS_Snd_unknown_020c0108	0x28	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0130	NNS_Snd_unknown_020c0130	0x54	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0184	NNS_Snd_unknown_020c0184	0x1c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c01a0	NNS_Snd_unknown_020c01a0	0x6c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c020c	NNS_Snd_unknown_020c020c	0x74	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0280	NNS_Snd_unknown_020c0280	0x30	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c02b0	NNS_Snd_unknown_020c02b0	0x20	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c02d0	NNS_Snd_unknown_020c02d0	0x80	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0350	NNS_Snd_unknown_020c0350	0xe4	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0434	NNS_Snd_unknown_020c0434	0x58	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c048c	NNS_Snd_unknown_020c048c	0x80	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c050c	NNS_SndArcInitImpl	0xb8	arm	inferred-low	inferred:SdkTail:low:copies 0x30B arc header, resolves SYMB/INFO/FAT offsets to pointers (+0x98/+0x90/+0x94), rewrites FA
0x20c05c4	NNS_SndArcSetCurrent	0x18	arm	inferred-med	inferred:SdkTail:med:swap global current arc (0x21848b0), returns previous
0x20c05dc	NNS_SndArcGetCurrent	0x10	arm	inferred-med	inferred:SdkTail:med:returns global current arc
0x20c05ec	NNS_SndArcGetSeqInfo	0x64	arm	inferred-med	inferred:SdkTail:med:arc[0x98]=INFO; record table [INFO+8] (SEQ), idx bounds-checked, returns record ptr
0x20c0650	NNS_SndArcGetSeqArcInfo	0x64	arm	inferred-med	inferred:SdkTail:med:INFO record table [+0xc]
0x20c06b4	NNS_SndArcGetBankInfo	0x64	arm	inferred-med	inferred:SdkTail:med:INFO record table [+0x10]
0x20c0718	NNS_SndArcGetWaveArcInfo	0x64	arm	inferred-med	inferred:SdkTail:med:INFO record table [+0x14]
0x20c077c	NNS_SndArcGetPlayerInfo	0x64	arm	inferred-med	inferred:SdkTail:med:INFO record table [+0x18]
0x20c07e0	NNS_SndArcGetGroupInfo	0x64	arm	inferred-med	inferred:SdkTail:med:INFO record table [+0x1c]
0x20c0844	NNS_SndArcGetFirstSymbol	0x30	arm	inferred-low	inferred:SdkTail:low:returns first entry of SYMB table
0x20c0874	NNS_Snd_unknown_020c0874	0x30	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c08a4	NNS_SndArcGetFileSize	0x28	arm	inferred-med	inferred:SdkTail:med:FAT[idx].size ([arc+0x90] +0xc+idx*16 +4)
0x20c08cc	NNS_SndArcReadFile	0xc8	arm	inferred-med	inferred:SdkTail:med:FS_SeekFile(0x2010c38)+FS_ReadFile(0x2010c84) chunked by [arc+0x9c], updates offsets; -1 on failure
0x20c0994	NNS_SndArcGetFileAddress	0x28	arm	inferred-med	inferred:SdkTail:med:FAT[idx] +0x14 loaded-file ptr (13 callers)
0x20c09bc	NNS_SndArcSetFileAddress	0x1c	arm	inferred-med	inferred:SdkTail:med:FAT[idx] +0x14 = ptr
0x20c09d8	NNS_Snd_unknown_020c09d8	0x74	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0a4c	NNS_Snd_unknown_020c0a4c	0x18	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0a64	NNS_Snd_unknown_020c0a64	0xbc	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0b20	NNS_Snd_unknown_020c0b20	0x68	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0b88	NNS_Snd_unknown_020c0b88	0x10	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0b98	NNS_Snd_unknown_020c0b98	0x34	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0bcc	NNS_Snd_unknown_020c0bcc	0x3c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0c08	NNS_Snd_unknown_020c0c08	0x20	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0c28	NNS_Snd_unknown_020c0c28	0x18	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0c40	NNS_Snd_unknown_020c0c40	0x30	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0c70	NNS_Snd_unknown_020c0c70	0xfc	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0d6c	NNS_Snd_unknown_020c0d6c	0x84	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0df0	NNS_Snd_unknown_020c0df0	0x60	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0e50	NNS_Snd_unknown_020c0e50	0x140	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c0f90	NNS_Snd_unknown_020c0f90	0x84	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1014	NNS_Snd_unknown_020c1014	0xa4	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c10b8	NNS_Snd_unknown_020c10b8	0x6c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1124	NNS_Snd_unknown_020c1124	0x6c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1190	NNS_Snd_unknown_020c1190	0x6c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c11fc	NNS_Snd_unknown_020c11fc	0x6c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1268	NNS_Snd_unknown_020c1268	0x128	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1390	NNS_Snd_unknown_020c1390	0x58	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c13e8	NNS_Snd_unknown_020c13e8	0x28	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1410	NNS_Snd_unknown_020c1410	0x30	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1440	NNS_Snd_unknown_020c1440	0x30	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1470	NNS_Snd_unknown_020c1470	0x20	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1490	NNS_Snd_unknown_020c1490	0x48	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c14d8	NNS_Snd_unknown_020c14d8	0xc8	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c15a0	NNS_Snd_unknown_020c15a0	0xc0	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1660	NNS_Snd_unknown_020c1660	0x98	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c16f8	NNS_Snd_unknown_020c16f8	0x48	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1740	NNS_Snd_unknown_020c1740	0x80	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c17c0	NNS_Snd_unknown_020c17c0	0xac	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c186c	NNS_Snd_unknown_020c186c	0x104	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1970	NNS_Snd_unknown_020c1970	0xc8	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1a38	NNS_Snd_unknown_020c1a38	0x44	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1a7c	NNS_Snd_unknown_020c1a7c	0x10c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1b88	NNS_Snd_unknown_020c1b88	0x2c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1bb4	NNS_Snd_unknown_020c1bb4	0x58	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1c0c	NNS_Snd_unknown_020c1c0c	0x98	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1ca4	NNS_Snd_unknown_020c1ca4	0x68	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1d0c	NNS_Snd_unknown_020c1d0c	0x24	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1d30	NNS_Snd_unknown_020c1d30	0x70	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1da0	NNS_Snd_unknown_020c1da0	0x2c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1dcc	NNS_Snd_unknown_020c1dcc	0x8	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1dd4	NNS_Snd_unknown_020c1dd4	0x40	arm	inferred-low	inferred:SdkTail:low:in NitroSystem sound (NNS_Snd) block: SND_* command wrappers/NNS_SndArc use (0x201a-0x201d), globals
0x20c1eb8	NNS_FndInitList	0x18	arm	proven-byte	proven:byte-identical NNS_FND_list.c@dsi/1.2p1
0x20c1ed0	SetFirstObject	0x2c	arm	proven-byte	proven:byte-identical NNS_FND_list.c@dsi/1.2p1
0x20c1efc	NNS_FndAppendListObject	0x54	arm	proven-byte	proven:byte-identical NNS_FND_list.c@dsi/1.2p1
0x20c1f50	NNS_FndPrependListObject	0x50	arm	proven-byte	proven:byte-identical NNS_FND_list.c@dsi/1.2p1
0x20c1fa0	NNS_FndInsertListObject	0x64	arm	proven-byte	proven:byte-identical NNS_FND_list.c@dsi/1.2p1
0x20c2004	NNS_FndRemoveListObject	0x60	arm	proven-byte	proven:byte-identical NNS_FND_list.c@dsi/1.2p1
0x20c2064	NNS_FndGetNextListObject	0x18	arm	proven-byte	proven:byte-identical NNS_FND_list.c@dsi/1.2p1
0x20c207c	NNS_FndGetPrevListObject	0x14	arm	proven-byte	proven:byte-identical NNS_FND_list.c@dsi/1.2p1
0x20c2090	FindContainHeap	0x68	arm	proven-byte	proven:byte-identical NNS_FND_heapcommon.c@dsi/1.2p1
0x20c20f8	FindListContainHeap	0x28	arm	proven-byte	proven:byte-identical NNS_FND_heapcommon.c@dsi/1.2p1
0x20c2120	NNSi_FndInitHeapHead	0x7c	arm	proven-byte	proven:byte-identical NNS_FND_heapcommon.c@dsi/1.2p1
0x20c219c	NNSi_FndFinalizeHeap	0x18	arm	proven-byte	proven:byte-identical NNS_FND_heapcommon.c@dsi/1.2p1
0x20c21b4	GetRegionOfMBlock	0x2c	arm	proven-byte	proven:byte-identical NNS_FND_expheap.c@dsi/1.2p1
0x20c21e0	RemoveMBlock	0x28	arm	proven-byte	proven:byte-identical NNS_FND_expheap.c@dsi/1.2p1
0x20c2208	InsertMBlock	0x30	arm	proven-byte	proven:byte-identical NNS_FND_expheap.c@dsi/1.2p1
0x20c2238	InitMBlock	0x2c	arm	proven-byte	proven:byte-identical NNS_FND_expheap.c@dsi/1.2p1
0x20c2264	InitExpHeap	0x70	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c22d4	NNSi_FndExpHeapAllocUsedBlockFromFree	0x16c	arm	inferred-med	inferred:SdkTail:med:splits a free block into leading free / used 'UD'(0x5544) / trailing free blocks, optionally DC fill
0x20c2440	AllocFromHead	0xb4	arm	proven-byte	proven:byte-identical NNS_FND_expheap.c@dsi/1.2p1
0x20c24f4	AllocFromTail	0xb0	arm	proven-byte	proven:byte-identical NNS_FND_expheap.c@dsi/1.2p1
0x20c25a4	RecycleRegion	0xf0	arm	proven-byte	proven:byte-identical NNS_FND_expheap.c@dsi/1.2p1
0x20c2694	NNS_FndCreateExpHeapEx	0x38	arm	proven-byte	proven:byte-identical NNS_FND_expheap.c@dsi/1.2p1
0x20c26cc	NNS_FndAllocFromExpHeapEx	0x30	arm	proven-byte	proven:byte-identical NNS_FND_expheap.c@dsi/1.2p1
0x20c26fc	NNS_FndFreeToExpHeap	0x40	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c273c	NNS_FndCreateFrmHeapEx	0x48	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c2784	NNSi_FndFrmHeapAllocFromHead	0x5c	arm	inferred-med	inferred:SdkTail:med:aligned head bump alloc, fail if > tail, optional zero-fill
0x20c27e0	NNSi_FndFrmHeapAllocFromTail	0x58	arm	inferred-med	inferred:SdkTail:med:tail-side bump alloc with negative alignment
0x20c2838	NNSi_FndFrmHeapFreeHead	0x14	arm	inferred-med	inferred:SdkTail:med:head=heap start, clears state list
0x20c284c	NNSi_FndFrmHeapFreeTail	0x2c	arm	inferred-med	inferred:SdkTail:med:walks saved-state list resetting tail to heap end
0x20c2878	NNS_FndCreateFrmHeap	0x38	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c28b0	NNS_FndDestroyFrmHeap	0xc	arm	inferred-med	inferred:SdkTail:med:tail thunk to NNSi_FndFinalizeHeap (0x20c219c)
0x20c28bc	NNS_FndAllocFromFrmHeapEx	0x34	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c28f0	NNS_FndFreeToFrmHeap	0x2c	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c291c	NNSi_FndUnitHeapPopFree	0x18	arm	inferred-med	inferred:SdkTail:med:pops first free unit from free list head
0x20c2934	NNS_FndAllocFromUnitHeap	0x40	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c2974	NNS_FndFreeToUnitHeap	0x10	arm	inferred-high	inferred:SdkTail:high:push unit on free list head
0x20c2c34	NNS_FndAllocFromAllocator	0x14	arm	proven-byte	proven:byte-identical NNS_FND_allocator.c@dsi/1.2p1
0x20c2c48	NNS_FndFreeToAllocator	0x14	arm	proven-byte	proven:byte-identical NNS_FND_allocator.c@dsi/1.2p1
0x20c2c5c	NNS_FndInitAllocatorForExpHeap	0x1c	arm	proven-byte	proven:byte-identical NNS_FND_allocator.c@dsi/1.2p1
0x20c2c78	NNS_G2dGetUnpackedAnimBank	0x3c	arm	inferred-high	inferred:SdkTail:high:finds 'KNBA'(ABNK) block and unpacks (fixes offsets), *out=block+8
0x20c2cb4	NNSi_G2dUnpackNANR_thunk	0xc	arm	inferred-low	inferred:SdkTail:low:tail thunk to another unpacker (0x20c2c78 sibling)
0x20c2cc0	NNSi_G2dUnpackANIM	0x140	arm	inferred-med	inferred:SdkTail:med:relocates ABNK: sequence/frame/pat tables offset->pointer (loops of 16B seq, 8B frame)
0x20c2e00	NNSi_G2dGetAnimSequenceByIdx	0x18	arm	inferred-low	inferred:SdkTail:low:idx<count ? base+idx*16 : NULL
0x20c2e18	NNSi_G2dGetCellBankCellArray	0x1c	arm	inferred-low	inferred:SdkTail:low:returns cell array base + count*(16 or 8) depending on flag bit0 (CEBK extended)
0x20c2e34	NNSi_G2dUnpackNCER_vram	0x10	arm	inferred-low	inferred:SdkTail:low:tail thunk (+8) to 0x20c3bxx unpack of vram transfer block
0x20c2e44	NNS_G2dGetUnpackedCellBank	0x3c	arm	inferred-high	inferred:SdkTail:high:finds 'KBEC'(CEBK) block, unpacks, *out=block+8
0x20c2e80	NNSi_G2dGetCellByIdx	0x28	arm	inferred-low	inferred:SdkTail:low:idx<count ? base+idx*(16|8) : NULL depending on flag bit0
0x20c2ea8	NNSi_G2dUnpackCEBK	0x9c	arm	inferred-med	inferred:SdkTail:med:relocates CEBK: cell array oam pointers, vramTransfer and mapping-mode tables
0x20c2f44	NNS_G2dGetUnpackedBGCharacterData	0x3c	arm	inferred-med	inferred:SdkTail:med:finds 'RAHC'(CHAR) block, relocates pixel-data pointer [+0x14]+=base
0x20c2f80	NNSi_G2dUnpackBGChar	0x10	arm	inferred-med	inferred:SdkTail:med:[r0+0x14] += r0 (pixel data offset->pointer)
0x20c2f90	NNS_G2dGetUnpackedCharacterData	0x3c	arm	inferred-med	inferred:SdkTail:med:identical body to BG variant: 'RAHC' find + relocate
0x20c2fcc	NNSi_G2dUnpackChar	0x10	arm	inferred-med	inferred:SdkTail:med:[r0+0x14] += r0
0x20c2fdc	NNS_G2dGetUnpackedPaletteData	0x3c	arm	inferred-high	inferred:SdkTail:high:finds 'TTLP'(PLTT) block, relocates [+0xc]
0x20c3018	NNSi_G2dUnpackPltt	0x10	arm	inferred-med	inferred:SdkTail:med:[r0+0xc] += r0
0x20c3028	NNS_G2dGetUnpackedScreenData	0x30	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c3058	NNS_G2dFindBinaryBlock	0x48	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c30a0	NNSi_G2dUnpackOffsetTable	0x48	arm	inferred-low	inferred:SdkTail:low:converts array of offsets to pointers (u16 count at [0])
0x20c30e8	NNSi_G2dAnimCtrlHandleBoundary	0x110	arm	inferred-low	inferred:SdkTail:low:AnimController: handles loop/ping-pong/reverse at sequence end, fires callback [+0x28]
0x20c31f8	NNS_G2dSetAnimCtrlCurrentElement	0x38	arm	inferred-low	inferred:SdkTail:low:sets current/active frame ptr from index in sequence table
0x20c3230	NNSi_G2dAnimCtrlGetCurrentFrameData	0xc	arm	inferred-low	inferred:SdkTail:low:*[r0+4] deref
0x20c323c	NNS_G2dTickAnimCtrl	0x194	arm	inferred-med	inferred:SdkTail:med:fixed-point (12bit) tick of AnimController: time+=speed*dt, steps frames, callbacks; NNSG2dAnimContr
0x20c33d0	NNS_G2d_unknown_020c33d0	0x1c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c33ec	NNS_G2d_unknown_020c33ec	0x40	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c342c	NNS_G2d_unknown_020c342c	0x18	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c3444	NNS_G2dResetAnimCtrlState	0x58	arm	inferred-med	inferred:SdkTail:med:reset to first (or last if reversed) frame, time=0, then tick 0 via 0x20c323c
0x20c349c	NNS_G2dBindAnimCtrl_seq	0x10	arm	inferred-low	inferred:SdkTail:low:stores sequence ptr [+0x1c] then resets state (tail 0x20c3444)
0x20c34ac	GXS_LoadOBJ_thunk1	0x14	arm	inferred-low	inferred:SdkTail:low:r1 += 0x7000400: OAM engine B affine area then tail
0x20c34c0	GXS_LoadOAM_thunk	0x10	arm	inferred-low	inferred:SdkTail:low:r1 += 0x7000000 (OAM engine B) then tail
0x20c34d0	NNS_G2dInitOamManagerModule	0xd4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c35a4	NNSi_G2dOamManagerReserveRanges	0x158	arm	inferred-med	inferred:SdkTail:med:checks OAM/affine index ranges free (0xFFFF) then claims them in per-manager buffers (stride 0x540)
0x20c36fc	NNS_G2dEntryOamManagerOam	0xcc	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c37c8	NNS_G2dApplyOamManagerToHW	0x1fc	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c39c4	NNS_G2dResetOamManagerBuffer	0x140	arm	inferred-med	inferred:SdkTail:med:fills unused OAM attr0 with 0xC0 (hidden) via DC/MI fill, resets counters
0x20c3b04	NNS_G2dGetOamManagerOamCapacity	0x40	arm	inferred-low	inferred:SdkTail:low:computes free slot count from range (u16 fields +4/+6/+8)
0x20c3b44	NNSi_G2dInitPlttRefs	0x1c	arm	inferred-low	inferred:SdkTail:low:fills 3 dwords with -1
0x20c3b60	NNSi_G2dSetPlttRef	0x8	arm	inferred-low	inferred:SdkTail:low:arr[idx]=val
0x20c3b68	NNSi_G2dInitPlttRefs2	0x20	arm	inferred-low	inferred:SdkTail:low:fills 3 dwords at +8 with -1
0x20c3b88	NNSi_G2dSetPlttRef2	0xc	arm	inferred-low	inferred:SdkTail:low:arr[8+idx*4]=val
0x20c3b94	NNS_G2dLoadImageCore	0x218	arm	inferred-low	inferred:SdkTail:low:sets DISPCNT obj mapping bits (0x4000000/0x4001000), DC_FlushRange, then GX(S)_LoadOBJ/BeginLoad/End
0x20c3dac	NNS_G2dLoadPaletteCore	0xf8	arm	inferred-low	inferred:SdkTail:low:DC_FlushRange + GX(S)_LoadOBJPltt/BGPltt via 0x20136cc.. by proxy type
0x20c3ea4	NNSi_G2dRndSetPosOffsetFlag	0x20	arm	inferred-low	inferred:SdkTail:low:if type==1 store pos, flags|=8
0x20c3ec4	NNSi_G2dRndSetRotFlag	0x1c	arm	inferred-low	inferred:SdkTail:low:if type==1 store rot, flags|=4
0x20c3ee0	NNSi_G2dRndSetScaleFlag	0x1c	arm	inferred-low	inferred:SdkTail:low:if type==1 store scale x/y, flags|=2
0x20c3efc	NNSi_G2dRndSetType	0x10	arm	inferred-low	inferred:SdkTail:low:store type then tail into 0x20c349c?
0x20c3f0c	NNSi_G2dRndInitTransform	0x28	arm	inferred-low	inferred:SdkTail:low:MI_CpuFill16 zero 0x18 bytes at +4, then +4/+8 = 0x1000 (1.0 fx)
0x20c3f34	NNSi_G2dCellAnimApplyCurrentFrame	0xdc	arm	inferred-low	inferred:SdkTail:low:fetches current frame data, sets per-frame transform (rot/scale/trans) and oam anim callback
0x20c4010	NNS_G2dInitCellAnimation	0x3c	arm	inferred-low	inferred:SdkTail:low:stores bank/sequence ptr, init transform, ResetAnimCtrl, ApplyCurrentFrame
0x20c404c	NNS_G2dSetCellAnimationSequence	0x18	arm	inferred-low	inferred:SdkTail:low:bind sequence then apply frame
0x20c4064	NNS_G2dTickCellAnimation	0x20	arm	inferred-low	inferred:SdkTail:low:if AnimCtrl tick returns changed, apply frame
0x20c4084	NNS_G2dSetCellAnimationCurrentFrame	0x20	arm	inferred-low	inferred:SdkTail:low:SetAnimCtrlCurrentElement then apply frame
0x20c40a4	NNSi_G2dMakeCellToOams	0x364	arm	inferred-med	inferred:SdkTail:med:copies cell OAM attrs (6B each) to 8B OAM entries with flip/affine/mosaic transform via tables 0x20d
0x20c4408	NNSi_G2dGetVramTransferTask	0x18	arm	inferred-low	inferred:SdkTail:low:0x2186fd0[8] + idx*0x30
0x20c4420	NNSi_G2dSetVramTransferTask	0x24	arm	inferred-low	inferred:SdkTail:low:sets [task+0x24]=-1, [+0x28],[+0x2c]
0x20c4444	NNSi_G2dLoadCharacterByEngine	0x130	arm	inferred-low	inferred:SdkTail:low:DC_FlushRange, selects GX/GXS BeginLoadBG/OBJ fn triple (0x2014034/0x20140c0/0x2014154 main; 0x20142
0x20c4574	NNS_G2d_unknown_020c4574	0x12c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c46a0	NNSi_G2dGetBGIndexOffset	0x2c	arm	inferred-low	inferred:SdkTail:low:adds 2 to bg idx if BGCNT (table 0x20df07c) has 256-color bit 0x2000
0x20c46cc	NNSi_G2dLoadCharDispatch	0x38	arm	inferred-low	inferred:SdkTail:low:chooses 1D/2D mapping loader
0x20c4704	NNSi_G2dLoadCharacterDispatch	0x70	arm	inferred-low	inferred:SdkTail:low:reads DISPCNT (0x4000000/0x4001000) bit30 (1D-mapping) and forwards
0x20c4774	NNS_G2d_unknown_020c4774	0xdc	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c4850	NNS_G2d_unknown_020c4850	0xcc	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c491c	NNS_G2d_unknown_020c491c	0x228	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c4b44	NNSi_G2dCopyCharRows8	0x68	arm	inferred-low	inferred:SdkTail:low:row copy loop using MI_CpuCopy8 (0x2015d0c): src stride from header width>>3
0x20c4bac	NNSi_G2dCopyCharRows16	0x6c	arm	inferred-low	inferred:SdkTail:low:row copy loop using 16-bit copy (0x2015ac8)
0x20c4c18	NNS_G2d_unknown_020c4c18	0x5c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c4c74	NNS_G2d_unknown_020c4c74	0x154	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c4dc8	NNSi_G2dFontGetGlyphIndexFromCMAP	0xc8	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c4e90	NNS_G2dFontInitAuto	0x30	arm	inferred-med	inferred:SdkTail:med:unpack NFTR (0x20c6c30) then set getChar fn = table[0x20df104][encoding byte]
0x20c4ec0	NNS_G2dFontInitUTF16	0x24	arm	inferred-low	inferred:SdkTail:low:unpack NFTR then fixed getChar fn (0x20c6f2c UTF16)
0x20c4ee4	NNS_G2dFontGetGlyphIndex	0x48	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c4f2c	NNS_G2dFontGetCharWidthsFromIndex	0x48	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c4f74	NNS_G2dFontGetTextWidthEx	0xac	arm	inferred-med	inferred:SdkTail:med:sum of per-char advance+hspace over string via getChar fn ptr; stops at '\n'(0xa), writes next-line 
0x20c5020	NNS_G2dFontGetTextHeight	0x74	arm	inferred-med	inferred:SdkTail:med:counts '\n' lines: (lines*(lineHeight+vspace))-vspace
0x20c5094	NNS_G2d_unknown_020c5094	0x58	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c50ec	NNS_G2d_unknown_020c50ec	0x94	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c5180	NNSi_G2dCharCanvasCalcTileOffset	0xe8	arm	inferred-low	inferred:SdkTail:low:z-order/tiled offset of (x,y) using per-size shift table 0x20df144
0x20c5268	NNSi_G2dGetGlyphDrawFunc	0x1c	arm	inferred-low	inferred:SdkTail:low:returns fn ptr from table 0x20df164[height][width] (4 bytes each)
0x20c5284	NNSi_G2dCharCanvasClearRect	0x130	arm	inferred-low	inferred:SdkTail:low:fills tile-row rect with pattern (4bpp/8bpp masks, shifts)
0x20c53b4	NNSi_G2dCharCanvasBlit	0x234	arm	inferred-low	inferred:SdkTail:low:large per-bpp blit with glyph bit masks; callers 0x20c6ecc bit reader
0x20c55e8	NNS_G2d_unknown_020c55e8	0x194	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c577c	NNS_G2d_unknown_020c577c	0x208	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c5984	NNS_G2d_unknown_020c5984	0x50	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c59d4	NNS_G2d_unknown_020c59d4	0x80	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c5a54	NNS_G2d_unknown_020c5a54	0x198	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c5bec	NNS_G2d_unknown_020c5bec	0x1ec	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c5dd8	NNSi_G2dCharCanvasInit	0x28	arm	inferred-med	inferred:SdkTail:med:stores 5 fields (vram ptr,w,h,format,funcs) into canvas struct
0x20c5e00	NNS_G2dCharCanvasDrawChar	0x11c	arm	inferred-med	inferred:SdkTail:med:glyph index+width lookup, alignment by font flags, calls canvas->funcs[0](canvas,font,x,y,color,&gly
0x20c5f1c	NNS_G2dCharCanvasInitForBG	0x2c	arm	inferred-low	inferred:SdkTail:low:InitCharCanvas with BG glyph func table 0x20df12c
0x20c5f48	NNS_G2dCharCanvasInitForOBJ1D	0x84	arm	inferred-low	inferred:SdkTail:low:computes log2 size indices, table 0x20df144, glyph fn 0x20df138
0x20c5fcc	NNS_G2dCharCanvasInitForOBJ2DRect	0x3c	arm	inferred-low	inferred:SdkTail:low:tile size 0x20/0x10 by bpp, fn table 0x20df120
0x20c6008	NNS_G2d_unknown_020c6008	0xb0	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c60b8	NNS_G2d_unknown_020c60b8	0xe0	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c6198	NNS_G2d_unknown_020c6198	0x5c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c61f4	NNS_G2d_unknown_020c61f4	0x5c	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c6250	NNS_G2d_unknown_020c6250	0x300	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c6550	NNS_G2d_unknown_020c6550	0x2d8	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c6828	NNS_G2d_unknown_020c6828	0xb4	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c68dc	NNS_G2d_unknown_020c68dc	0x150	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c6a2c	NNS_G2d_unknown_020c6a2c	0x124	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c6b50	NNS_G2d_unknown_020c6b50	0xe0	arm	inferred-low	inferred:SdkTail:low:in NitroSystem G2D block: magic-number unpackers, OAM manager, AnimCtrl, CharCanvas, Font
0x20c6c30	NNS_G2dGetUnpackedFont	0x1c4	arm	verified-sig	verified:sig-snapshot unique-masked-match+relocs
0x20c6df4	NNSi_G2dUnpackNFTR	0xd8	arm	inferred-med	inferred:SdkTail:med:relocates FINF/CWDH/PAMC/PLGC pointers (magic FNIF,HDWC,PAMC,PLGC)
0x20c6ecc	NNSi_G2dGetBits	0x60	arm	inferred-low	inferred:SdkTail:low:recursive bit-stream reader: consumes r1 bits from byte stream with carry state
0x20c6f2c	NNSi_G2dFontGetCharUTF16	0x14	arm	inferred-med	inferred:SdkTail:med:reads u16 from *cursor, advances 2
0x20c6f40	NNSi_G2dFontGetCharUTF8	0x70	arm	inferred-med	inferred:SdkTail:med:decodes 1-3 byte UTF-8 sequence to UTF-16 unit
0x20c6fb0	NNSi_G2dFontGetCharShiftJIS	0x54	arm	inferred-med	inferred:SdkTail:med:lead bytes 0x81-0x9f/0xe0+ two-byte, else single
0x20c7004	NNSi_G2dFontGetCharCP1252	0x14	arm	inferred-med	inferred:SdkTail:med:reads single byte, advances 1
0x20c7018	NNS_G2dGetBGScreenSizeFromCNT	0x94	arm	inferred-low	inferred:SdkTail:low:reads BGxCNT (table 0x20df1a4) size bits + DISPCNT BG mode -> width/height (16*2^n or 0x20/0x40)
0x20c8314	ntmv_RefCountIncIrqSafe	0x2c	arm	inferred-low	inferred:SdkTail:low:IME saved/cleared, ++[r0+8], IME restored; game refcount (3 callers), pattern of mwcc-inlined OS_Dis
0x20c8340	ntmv_RefCountDecIrqSafe	0x2c	arm	inferred-low	inferred:SdkTail:low:IME saved/cleared, --[r0+8], IME restored; game refcount
0x20c91fc	FX_SinCosTable_	0x0	?	inferred-high	inferred:SdkMidGame:high:DATA: interleaved s16 {sin,cos} pairs (0,4096),(6,4096),(13,4096)... 4096 entries; indexed (angle>>4
```

**Rows that sit on dsd entries the inventory calls defective.** Intersecting this table with
`docs/decomp/dsd_inventory_defects.tsv` (161 entries that are not self-contained, so no C can match
them under the current split) gives 12 rows, all outside the 0x0208 band where that defect
concentrates:

* `0x0200CAFC _dadd` (792 bytes) and `0x0200CE2C _dsub` (948 bytes), both `branch_out` — the dsd entry
  is a *lump*: it swallows the neighbouring CW runtime helpers, so the row's name is the entry point
  only and its size is not one function. Their `verified-sig` status means “this entry's bytes are
  the snapshot's bytes”, not “this is one function”. Re-materialising the internal starts is a
  prerequisite for matching them (same story as `0x020C91FC FX_SinCosTable_`, a **data** row that
  must not be read as a function at all).
* `0x0200B334 __cweh_FindFunctionExceptionInfo`, `0x0200CAB0 __rethrow` — same `branch_out` lump
  situation, `inferred-med`.
* the seven `0x0200DE08…0x0200DEC0 TWL_thumb_guarded_stub_*` rows (`inferred-low`) are flagged
  `branch_out` **by design**: they are 24–36-byte Thumb veneers whose `bl` goes into the ARM9i
  autoload block (`0x02187xxx`, outside `arm9.bin`), so a CFG walk leaves the module on every one of
  them — that flag is expected here and does not make the row wrong.
* `0x02012AD0 MTX_Rot22` is flagged `no_prolog` (Thumb, 12 bytes): the dsd entry is the tail of the
  preceding function, not an entry point. Treat that row as unverified.

## 12. Reconciliation with `dsd/arm9/symbols.txt`

**Re-measured after the renames of §12.1 (2026-09-29), against `dsd/arm9/symbols.txt` sha256
`68188a00b421c37b…`:** of the 1219 table rows, **254 are now named identically** and 964 differ
(almost all of them dsd placeholders `func_020c1eb8`-style that the table names better); **no table
name is used at two addresses**. `tools/sdk_sigs.py diff` over the 458-signature set reports
`same=33 new=220 conflict=2 dupname=0`. The history of this measurement, for the record: the first
one (snapshot `c8431ce0811cc29d…`, at the time the signatures were applied, 1215 rows) was 266 new /
13 conflicts / 0 duplicate names; the second (`29362617a5fe23c8…`, after other agents merged names)
was 90 identical / 995 new / 126 clashes / 5 duplicate names. The conflicts listed below are the
ones §12.1 resolved; the list is kept so the reasoning is not lost.

| address | merged-table name | `dsd/` currently | note |
|---|---|---|---|
| 0x02004800 | `_start` | `Entry` | crt0 naming convention, pick one |
| 0x02004a48 | `init_cp15` | `InitCp15Control` | TwlSDK crt0 name |
| 0x02004acc | `init_cp15_mpu_regions` | `InitProtectionUnit` | |
| 0x02004edc | `_start_AutoloadDoneCallback` | `AutoloadCallback` | |
| 0x02005084 | `NitroMain` | `main` | crt0 calls it `NitroMain` |
| 0x02005628 | `operator_delete` | `__dl__FPv` | MSL mangled vs C++ operator |
| 0x02007ee8 / 0x02007f14 | `__FileWrite` / `__StringWrite` | `__file_put` / `__string_put` | MSL names |
| 0x02010124 | `FS_WaitAsync` | `FS_Seek0` | SDK |
| 0x020102d4 | `FSi_InitCommandFile` | `FS_InitFile` | SDK |
| 0x02011158 … 0x02011f58 | `FSi_*Command`, `FSi_RomArchive_*` (23 fns) | `Cls_020c90c0_vfNN` | vtable-slot placeholders; SDK names are strictly better |
| 0x02012a38 | `FS_TryLoadTable` | `FS_LoadTable` | |
| 0x02015b5c | `MIi_CpuCopyFast` | `Mem_Copy` | **proven** name |
| 0x02015b94 | `MI_CpuFill8` | `Mem_Fill` | **proven** |
| 0x02016528 | `MI_UncompressLZ16` | `Decompress` | |
| 0x020184b8 | `DC_FlushRange` | `Cache_Flush` | |
| 0x02013a38 … | `GXS_LoadBG*Scr/Char` | `Cls_0211c138_vfNN` | vtable-slot placeholders |
| 0x020142dc/0x020142f4/0x02014388 | `GXS_*LoadBGExtPltt` | `GX_*LoadBGExtPltt` | SDK Async suffix |
| 0x020197b8 | `OS_WaitVBlankIntr` | `m2d_WaitVBlank` | SDK vs library wrapper |
| 0x02019f3c | `OS_SignalEvent` | `WakeThreads` | |
| 0x0201dc94 | `STD_TSNPrintf` | `snprintf` | |
| 0x0201fd70 | `WM_StartConnectEx` | `WM_StartConnect` | string anchor says `WM_StartConnect` — **string wins** |
| 0x020200c0 | `WM_StartMPEx` | `WM_StartMP` | string anchor says `WM_StartMP` — **string wins** |
| 0x020c3028 | `NNS_G2dGetUnpackedScreenData` | `parse_NSCR` | both inferred; NNS name preferred (same class as the other `NNS_G2d*` parsers) |
| 0x020c6c30 | `NNS_G2dGetUnpackedFont` | `parse_NFTR_header` | same |
| 0x020a3798–0x020a4838 | `CARD_*`/`CARDi_*` | mixed | |
| 0x020bf*/0x020c1*/0x020c2* | `NNS_*` | `Snd_Call23c`, `m2d_G2dFlushOam`, `parse_NANR`, … | SDK names, keep the local ones only where the SDK name is unknown |

Duplicate-name warnings: `long2str`/`longlong2str`/`round_decimal` (dsd has them on the `_wchar`
twins at 0x02008990/0x02008bdc/0x02009274 — the table keeps both and disambiguates with the
`_wchar` suffix), `FS_InitFile`/`FS_GetFileLength` (0x0200fce4 vs 0x020102d4 and
0x02010be0 vs 0x02010eec — the table's pairs are `FS_InitFile`/`FSi_InitCommandFile` and
`FS_GetFileLength`/`FS_GetLength`, i.e. public API vs internal command), `OS_WakeupThread`
(0x02017aac vs 0x02017b14 — internal vs `OS_WakeupThreadDirect`),
`GX_*LoadBGExtPltt`, `NNS_FndCreateExpHeapEx`.

### 12.1 The rename patch — APPLIED 2026-09-29

`dsd_sigtest/sdk_name_fixes.tsv` (`addr  old_name  new_name  confidence  note  priority`) is the
machine-readable form of the table above. `dsd_sigtest/apply_name_fixes.py` applies it (`--write`,
`--only-p1`; dry by default) and refuses any row whose `old_name` is not what `symbols.txt` actually
holds, so a concurrent edit shows up as `SKIP` instead of a wrong rename. Rows whose priority is not
`P1`/`P2` are ignored.

```bash
python3 dsd_sigtest/apply_name_fixes.py --symbols dsd/arm9/symbols.txt            # dry
python3 dsd_sigtest/apply_name_fixes.py --symbols dsd/arm9/symbols.txt --write
```

**This is the one place where a later task did write `dsd/`** (with the integrator's explicit
instruction; §16). What happened, in order:

1. **152 of the 154 proposed rows applied, 0 skipped** — the file's recorded measurement
   (`sha256 144b471c66954578…`) still matched, so every `old_name` was current. `P1` was not
   sufficient on its own in the end, but it was sufficient for the 14 conflicts: with all 152
   applied, `tools/sdk_sigs.py verify` goes from `{'MATCH': 443, 'NEAR': 14, 'no-match': 1}` to
   `{'MATCH': 457, 'no-match': 1}`.
2. **Two rows were rejected on evidence, before applying.** `WM_StartConnect` → `WM_StartConnectEx`
   and `WM_StartMP` → `WM_StartMPEx`: the ROM carries its own WM API-name table at 0x0211b150,
   0x0211b224 and 0x0211b254, containing `WM_StartConnect` and `WM_StartMP` and **no** `…Ex` spelling
   anywhere in the binary. dsd's names are the SDK's; renaming them would have installed a name the
   ROM contradicts. The rows are kept in the TSV with priority `REJECTED` and the reason.
3. **One row was corrected before applying**: `0x02017aac` had no symbol name at all
   (`func_02017aac`), so the row's `old_name` had to be that, not `OS_WakeupThread`.
4. **The libnns byte proofs (§7.3) then overturned two more applied renames**, and the tsv records
   the correction: `0x020c2694` is `NNS_FndCreateExpHeapEx` (proven) and `0x020c2264` is the internal
   `InitExpHeap`, the opposite of what the P1 rows had proposed. The two dsd signatures for these
   addresses were renamed to match (`InitExpHeap.yaml` is new; `NNS_FndCreateExpHeap.yaml` is
   deleted).
5. **16 further rows were added** from the libnns proofs, promoting `func_020c1eb8`-style
   placeholders to the reference names, and all 16 applied.

Net effect on `dsd/arm9/symbols.txt`: **162 addresses renamed**, no duplicate names introduced.

**These renames were reverted once and re-applied.** Later the same day, `dsd/arm9/symbols.txt`
came back with 94 of the 162 addresses at their pre-patch names (sha256 `5608f61add3542c07…`),
which put three signatures back into `NEAR` — `__pformatter`, `double2hex` and `float2str`, whose
relocations name `long2str`/`longlong2str`/`round_decimal`. The disambiguation is not a matter of
taste: `0x02006444` stores its digits with `strb`/`ldrb` and `0x02008990` with `strh`/`ldrh`, and
the callers split cleanly by range (0x02006c98/0x020078d8/0x020079f4 call the byte one,
0x020090e8/0x02009c28/0x02009d44 the halfword one). Re-running the applier restored 457 MATCH.
If a rename set is ever rebuilt from a pre-patch snapshot, re-run
`python3 dsd_sigtest/apply_name_fixes.py --symbols dsd/arm9/symbols.txt --write` afterwards and
re-check with `tools/sdk_sigs.py verify`; that pair is the regression test.

**A stale row survived in the TSV, and `old_name` matching did not catch it** (worth stating as a
rule, because both wrong-name classes in this file were invisible to that check). The predecessor's
original `0x020c2694 NNS_FndCreateExpHeapEx -> NNS_FndCreateExpHeap` row is still in the file at
line 120, superseded by the byte-proved row at the end. Its `old_name` is the *current, correct*
name, so the old-name check passes and it proposes to rename the address back to the discredited
one. It is now marked `REJECTED` like the two WM rows. The two appliers also disagree on duplicate
rows for one address: `apply_name_fixes.py` keys a dict by address so the **last** row wins, while
`tools/apply_name_tables.py` walks the file in order and mutates as it goes, so it renamed the
address twice and landed on the right answer by accident. With the stale row rejected, both report
`0 rename(s) … 167 already named`.

The corrected pair, re-derived from scratch to settle it:

| fact | value |
|---|---|
| reference `NNS_FndCreateExpHeap` (non-Ex) | **not a function** — it is a macro, `#define NNS_FndCreateExpHeap(startAddress, size) NNS_FndCreateExpHeapEx(startAddress, size, 0)` in `NNS_FND_expheap.h`, so no out-of-line body of that name exists to match against |
| only 0x38-byte function in `NNS_FND_expheap.c` | `NNS_FndCreateExpHeapEx` — and the ROM's 0x020c2694 (0x38) reproduces it exactly |
| argument check | the ROM forwards `r2` untouched; the macro's expansion would materialise `mov r2, #0` as the third argument. There is no `mov r2, #0` at 0x020c2694 |
| callee check | the ROM's 0x020c2694 calls 0x020c2264 (0x70) at +0x30; the reference `NNS_FndCreateExpHeapEx` calls `InitExpHeap` (0x78) at +0x30. 0x020c2264's own calls (+0x1c → `NNSi_FndInitHeapHead`, +0x48 → `InitMBlock`, both byte-proven) are the reference `InitExpHeap`'s pair (+0x1c/+0x4c), and no other function in that file calls both |

So 0x020c2694 is `NNS_FndCreateExpHeapEx` and 0x020c2264 is the internal `InitExpHeap`. The
reference `InitExpHeap` does not itself byte-match (0x78 vs 0x70, a DSi variant), so that one name
stays structural; it is in §17, not in the proven count.

One durability note: `.gitignore` line 47 (`/dsd_*/`) ignores the whole `dsd_sigtest/` tree, so the
458 signature YAMLs, the proof TSVs and `reloc_consistency.py` are **not** in git. The *names* are
durable — they are in `dsd/arm9/symbols.txt`, which is tracked — but the signature set is not. If it
should be, `.gitignore` needs an exception for `dsd_sigtest/signatures/`; that is the integrator's
call, not this task's.

### 12.2 Verification after the renames landed (measured 2026-09-29)

With the renames applied to `dsd/arm9/symbols.txt` (this task's `dsd_sigtest/sdk_name_fixes.tsv`
contributed 94 of them; the integrator's larger set is recorded in §12.1) the signature check was
re-run from that state, not from the scratch copy:

```
$ python3 tools/sdk_sigs.py verify --yamls dsd_sigtest/signatures --log dsd_sigtest/apply.log
# {'MATCH': 457, 'no-match': 1}
```

The single `no-match` is not a name problem: `__dorounddecup` at `0x0200A488` is 0x4C bytes in the
signature snapshot but `size=0x50` in the current `delinks.txt`, and dsd requires exact size
equality — it is blocked on that unit's split (re-cut it, then regenerate the signature). Every other
file in the 458-set still matches uniquely. `dsd/arm9/symbols.txt` sha256 after the rename:
`8a3d7dc434b8be6e…`; `relocs.txt` untouched.

Re-measured at the end of the round, against `dsd/arm9/symbols.txt` sha256 `796507b6cb3c3f59…`
(a snapshot copy, because the live file was being edited while the check ran):
`{'MATCH': 457, 'no-match': 1}` — unchanged, and the proven-byte gate is
`VERIFIED 237/237 (failed 0, skipped 0)`.

## 13. Proposed signature entries (not applied)

`dsd_sigtest/signatures_proposed/` holds 765 YAMLs generated with
`dsd sig new -c tools/archive/dsd_sigtest/arm9_union/config.yaml -f <name>` merged-table name
458-file snapshot does not cover. Verification (`tools/sdk_sigs.py verify` against the overlay
symbols, `dsd_sigtest/signatures_proposed_verify.tsv`):

* **616** match exactly one function and pass the relocation-consistency check → safe to merge.
* **149** are ambiguous (their masked pattern occurs at 2–159 addresses: `hits:2` ×47, `hits:50`
  ×22, `hits:4` ×20, `hits:159` ×14, …) → dsd itself would refuse them (`Multiple matching
  functions found`); do not ship them without a disambiguating relocation.
* **1** rejected: `FX_SinCosTable_` is data, not a function (`No function found with name`).

The archived overlay at `tools/archive/dsd_sigtest/arm9_union/` (symbols, relocations, and delinks with merged names) makes the proposed signatures reproducible; nothing is applied to `dsd/`.

## 14. What a `libs/nds` header/source set would need

To *compile* hand-written SDK units (or to keep using dsd signatures), you need, in order of value:

1. **`libs/nds/include/nitro/*.h`** — `nitro.h` plus per-module headers (`os`, `fs`, `mi`, `gx`,
   `fx`, `pxi`, `rtc`, `snd`, `wm`, `tp`, `cp`, `card`, `spi`, `exi`, `math`, `hw`).
   * **zeldaret/st** (Spirit Tracks — same engine family, DSi-enhanced, dsd-based) is the closest
     licensed match: its repo is **CC0-1.0** and it ships `libs/nitro/include/{nitro.h,twl.h}` plus
     `libs/nitro/include/nitro/{hw,os,card,fs,fx,g2,g3,gx,mb,mi,pad,pm,reg,rtc,snd,std,svc,tp,types,wm}.h`
     (verified by reading the repo tree; `libs/nitro/include/nitro/os` has its own subdir). `twl.h`
     existing at all is consistent with our TWL findings. This is the set to start a `libs/nds` from.
   * pret/pokediamond (`arm9/lib/NitroSDK/include`) and pret/pokeheartgold
     (`lib/include/nitro/**`, plus `nnsys/{snd,g2d,g3d,gfd,fnd}`) are NTR-era references — I did not
     verify their licenses here; check before vendoring.
2. **DSi/TwlSDK extensions that no public header set has** (must be written):
   `SCFG_*` (`0x04004000` A9ROM, `0x04004008`, `0x04004010`), `OS_IsRunOnTwl`, NDMA
   (`OSi_EnterNDmaCallback`, IRQs 0x1c–0x1f), the FATFS-over-PXI client (tag 0x14, 0x800-byte
   request blocks, `FATFS_*` command IDs 0x04/0x08/0x10/0x20…), the 35-slot
   `FSArchiveInterface`, `FS_OpenFileEx`/`FS_OpenDirectory`/`FS_CreateDirectoryAuto`, the WM
   `*Ex` entry points, and the 5th `enable` argument of `MI_DmaFill/Copy`.
3. **Struct layouts re-derived from the ROM** (public headers differ or are absent). From the
   analysis pass, e.g.: `OSThread` id +0x6c, priority +0x70, next +0x68, queue +0x78, link
   +0x7c/+0x80, mutex fields +0x84…, stackBottom/Top +0x94/+0x90, joinQueue +0x9c, destructor
   +0xb4; `OSi_ThreadInfo` = 0x02129938 {needRescheduling u16, irqDepth u16, current +4, list +8,
   switchCallback +0xc}; globals at 0x0212991c; IRQ tables at 0x02fe0020/0x02fe00a0; FATFS request
   block layout; FS archive list 0x02128924 with rom archive 0x021297c0 and its vtable 0x020c90fc.
4. **MSL_C / CodeWarrior runtime**: no public source reproduces it (see §7). These ~140 functions
   are analysis-named only; if they are needed as C, they must be written by hand from the
   disassembly (`__pformatter` at 0x02007638 is the big one).
5. **Sources worth vendoring as reference** (their functions are byte-identical here — 213 in total,
   126 of them under the pinned flags and the rest under pret's set, §7.1 — so they can be committed
   as reference with a `// rom: 0x… <symbol>` directive instead of being rewritten):
   `crt0.c` (INITi_CpuClear32), `MI_memory.c`, `MI_wram.c`, `MI_swap.c`, `OS_cache.c`,
   `OS_irqTable.c`, `OS_system.c`, `OS_tcm.c`, `OS_tick.c`, `OS_valarm.c`, `OS_arena.c`,
   `OS_context.c`, `OS_exception.c`, `OS_mutex.c`, `OS_terminate_proc.c`, `OS_protectionUnit.c`,
   `OS_protectionRegion.c`, `GX_bgcnt.c`, `GX_g2.c`, `GX_state.c`, `GX_load3d.c`, `GX_vramcnt.c`,
   `FX_cp.c`, `MATH_pop.c`, `CP_context.c`, `CARD_common.c`, `FS_rom.c`, `RTC_internal.c`,
   `SND_interface.c`, `SND_main.c`.
6. **Linker/delinks**: the SDK blocks are three contiguous spans (§9); carving them as units needs
   delinks entries and a data/rodata split per unit, which is the same pattern `src/crt0.c` already
   uses. Note dsd's module sections are `.text`/`.data`/`.bss` only, so literal pools (rodata) land
   inside `.data`.

## 15. Limitations

* 677 of the 1219 names are single-pass inference (§17 lists what is *not* proven). The
  `inferred-low` tier (350) is the least reliable;
  two of them were already refuted by byte matching (`OSi_IrqTimer0-3` — see below) and two more are
  probable false positives (`0x02029a50 MI_CpuClearFast` island, `FX_SinCosTable_` = data).
* Three of the 237 proven names were **wrong before this round and are now corrected** by the second
  gate (§7.4): the `NNS_FndCreateExpHeap`/`NNS_FndCreateExpHeapEx`/`InitExpHeap` triple, and two
  `WM_*` renames that were rejected before they were ever applied. A byte match is strong evidence,
  not proof of the *name* unless the call structure agrees too.
* **IRQ-trampoline naming conflict (resolved by byte match):** the analysis named
  `0x02016d48/58/68/78` `OSi_IrqTimer0-3`, but byte matching against `OS_irqTable.c` puts
  `OSi_IrqTimer0-3` at `0x02016d88/98/a8/b8` and `OSi_IrqDma1-3` at `0x02016d18/28/38`. The four
  veneers at `0x02016d48–0x02016d78` (`mov r0,#8/9/10/11 ; bx OSi_IrqCallback`) are unnamed by the
  reference source (pokediamond's own `OSi_IrqDma*` sit on immediates 0–3, i.e. its table is
  shifted 4 relative to the hardware IRQ bits); the table calls them `OSi_IrqHandler_irq8..11`,
  confidence `inferred-low`. Hardware IRQ 8–11 = DMA0-3.
* The renames have been applied to `dsd/arm9/symbols.txt` (§12.1, §16). What is still the main
  agent's decision is which of the §12 conflicts *not* covered by `sdk_name_fixes.tsv` to take —
  the 964 table rows whose name still differs from dsd's are almost all dsd placeholders, so they
  are not conflicts in any meaningful sense, but the ~20 real convention clashes are.
* Signature rows are not `verify_matches.py`-checkable (no source file). To promote a name from
  `inferred-*` to `verified-sig`, regenerate its signature with `dsd sig new` *after* merging the
  name — that is what the 458-file snapshot is.

## 16. `dsd/`: what was and was not written

**The first run of this task did not write `dsd/` at all** — everything went to `dsd_sigtest/`. The
follow-up run (2026-09-29, §12.1) *did* write `dsd/arm9/symbols.txt`, on the integrator's explicit
instruction, and only that file: 162 address-keyed renames through `apply_name_fixes.py`, which
refuses any row whose recorded `old_name` is not the name currently in the file. `delinks.txt` and
`relocs.txt` were not touched (`relocs.txt` is still `2913e950da3655d7…`, unchanged since 03:47).

Two things in the current `dsd/arm9/symbols.txt` are **not** from this work and are worth knowing
about before anyone treats the file as ground truth:

* `0x0200a488 __dorounddecup` is `size=0x50` and the 4-byte `bx lr` at `0x0200a4d4` is no longer a
  separate function, although the bytes say it is one (`b 0x200a498` at +0x48 ends the loop, then a
  standalone `bx lr`). This is why one signature reads `no-match` (§5) and why the table has a
  0-size row for 0x0200a4d4. Restoring the boundary is a `dsd/` fix, not a signature fix.
* Function *sizes* in general drift when another agent re-cuts a unit; a `proven-byte` row is about
  the bytes, so re-run `tools/verify_sdk.py` after any such change rather than trusting this table's
  `size` column.

The original evidence that the first run was not the writer is kept, because it is the reason the
second run was safe to do at all:

sha256 of `dsd/arm9/*.txt` (times are wall-clock, 2026-09-29):

| file | task start 04:12 | 04:47 | 04:48 (latest seen) |
|---|---|---|---|
| `delinks.txt` | `9995e19326a1b356…` | `7e21dc3224295bd9…` | `e3ca9c9833b878d2…` (mtime 04:48:40) |
| `relocs.txt` | `2913e950da3655d7…` | `2913e950da3655d7…` | `2913e950da3655d7…` (unchanged, mtime 03:47) |
| `symbols.txt` | `c8431ce0811cc29d…` | `29362617a5fe23c8…` | `29362617a5fe23c8…` (691 kB, mtime 04:47:33) |

`symbols.txt` and `delinks.txt` **changed during the task, written by other agents working on `dsd/`
concurrently** — the file kept changing every minute (`04:46:12`, `04:47:28`, `04:47:33`,
`04:48:40`) while this task's own writes all landed in `dsd_sigtest/`. It is *not* the case that
these hashes are stable; they were not stable before this task started either (the earlier naming
pass and the TU-splitting work both edit them). Evidence that this task was not the writer:

1. Every `dsd` invocation above passes a scratch config (`-c dsd_sigtest/arm9/config.yaml`, or
   `-c tools/archive/dsd_sigtest/arm9_union/config.yaml` for `sig new`); DSD resolves `symbols`, `delinks`, and
   relocations relative to each config, and `write_to_files` only ever writes the three files
   in that config directory (`cli/src/config/program.rs`).
2. `dsd_sigtest/arm9/symbols.txt` grew 678,660 B → 687,205 B through 508 renames
   (sha256 `13f9690e52bd0005…`); the applied-result snapshot is archived at
   `tools/archive/dsd_sigtest/arm9_applied/symbols.txt` (`55dd8b6827e2f8d3…`).
3. `tools/sdk_sigs.py` writes only the paths it is given (`--log`, `--out`, `--inject`, the YAML
   directory passed to `apply`); grep it for `write_text` — no path under `dsd/` appears.
4. `dsd/arm9/symbols.txt` contained names that no run of this task produced there, e.g.
   `Entry`, `parse_NSCR`, `Cls_020c90c0_vf13` — other agents' conventions, which a signature
   application started from this task's table could not create.

`relocs.txt` — the file signature application would have to touch to record relocation kinds — is
byte-identical to the task-start value.

## 17. Unverified: what is *not* proven, and why

Nothing in this section is proven. It is listed so that nobody reads an `inferred-*` name, an
ambiguous byte match, or a plausible story in §7.4 as a proven fact.

**Byte-identical but ambiguous** (the reference body occurs at more than one ROM address, so the
bytes cannot say which copy is which function — 46 NitroSDK + 54 pret-flag rows, of which these are
the ones inside the three SDK ranges):

| reference function | size | ROM candidates | note |
|---|---|---|---|
| `FSi_EmptyArchiveProc` | 0x8 | 0x020128d4, 0x020128dc | two vtable slots with identical bodies |
| `OSi_IrqDma0` | 0x10 | 0x02016d08, 0x0202809c, 0x0208d9b4 | the IRQ table's handler stubs are all identical; only the table order says which is DMA0 |
| `OS_SNPrintf` | 0x28 | 0x0200a324, 0x0201dc94 | one of the two is the public `STD_TSNPrintf` (0x0201dc94); the other is an identical private copy |
| `OSi_IdleThreadProc` | 0x10 | 0x02017dd0, 0x02019e54 | |
| `AllocatorAllocForExpHeap` | 0x14 | 0x020c2b90, 0x020c2bb4 | the ROM has two identical alloc/free pairs (0x020c2b90+0x14/0x020c2ba4+0x10 and 0x020c2bb4+0x14/0x020c2bec+0x10) |
| `AllocatorFreeForExpHeap` | 0x10 | 0x020c2ba4, 0x020c2bec | same pair |
| `NNS_FndDestroyExpHeap` | 0xc | 52 addresses | a `bx lr` thunk; matches every stub in the binary |
| `abs` (MSL_C `arith.c`) | 0xc | 0x020056a0, 0x02029a44 | the CodeWarrior runtime is not reproducible; 3 functions in `MSL_C/src` match nothing or everything |
| `srand` (MSL_C `rand.c`) | 0x10 | 0x02082c54, 0x0208e138, 0x020a3778, 0x020a3928 | |

**Names that are inference only** — 677 of the 1219 rows. The bulk are the C runtime
(`0x02005000–0x0200c8b0`: `__pformatter` at 0x02007638 and its neighbours), the WM/PXI/EXI
peripherals, and the NNS_G2d/NNS_SND middleware (0x020bf1xx–0x020c70xx), for which **no public
source exists at all**: pret's `libnns/include` ships the `NNS_G2d*` and `NNS_SND_*` headers but only
the four `NNS_FND_*` sources, and the DSi/TWL SDK the ROM was actually built from is not public. The
`NNSi_*`/`NNS_*` names in that range are the best available reading of the headers and of the call
structure, not evidence.

**SDK functions that are in the ROM but whose reference source does not match** (so they can be
named only by inference): `InitExpHeap` (0x020c2264, 0x70 here vs 0x78 in NTR — named from its call
pair, §7.4), `AllocUsedBlockFromFreeBlock` (0x020c22d4, 0x16c vs 0x1a4), and the whole `CARD_*` backup
API. 47 `CARD_backup.c` functions were compiled and **none** matched: CARD is a DSi addition, and
the NTR source is a different generation. The three `CARD_common.c` rows that do match are the
common-path ones.

**Seven Thumb guarded stubs now have byte-exact reconstructions, and they falsify a defect
classification.** `docs/decomp/dsd_inventory_defects.tsv` lists 0x0200de08, 0x0200de28, 0x0200de4c,
0x0200de64, 0x0200de84, 0x0200dea0 and 0x0200dec0 as `branch_out`, under a header that says such
entries "cannot be matched by any C under the current boundaries". All seven are **MATCH** rows in
`docs/decomp/r13_sdk.tsv` (`src/regions/r13_sdk.cpp`, gate `VERIFIED 12/12`), named
`TWL_guarded_stub_{1,2,3,4}arg_*` — they are the `OS_IsRunOnTwl` wrappers, and branching out of
your own range to call a function is what an ordinary C function does. The classification is wrong
for all seven; the defect file is not this task's, so it is reported rather than edited.

The same tsv also carries a byte-exact `__cweh_BinarySearchFunctionTable` at 0x0200b2d0, which
upgrades this table's `inferred-med` for that address — but note *why* it cannot be `proven-byte`
here: it is a CodeWarrior cweh runtime routine with **no reference source in the pret SDK**, so a
reconstruction from the disassembly is a different evidence class from a byte match against
upstream text, and the tier does not move on my side. The names and the byte-exactness are R13's;
the better names live in `docs/decomp/r13_sdk.tsv` and this table keeps its own, weaker ones
deliberately.
