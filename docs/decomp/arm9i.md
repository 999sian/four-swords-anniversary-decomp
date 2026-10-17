# The ARM9i module (KQ9V, DSi)

`0x4794`-byte TWL-SDK LTD autoload is copied by ARM9 crt0 at the region's ARM9i base. The full decrypted block is now assembled from region-specific ADS word sources; see `docs/ARM9I.md` for its build and byte-identity gate. This file retains the earlier toolchain research and function inventory.

Labels: **[VERIFIED]** = reproduced by a command quoted here. **[INFERENCE]** = reasoning.

## 1. What the module is **[VERIFIED structure, INFERENCE role]**

`extract_twl/arm9i.bin` = `[4 bytes 0][payload 0x4780][16-byte autoload entry]`. The entry
is `{load 0x021870C0, size 0x4780, sinit 0x021870C0, bss 0x34420}`. The payload is mixed
ARM/Thumb code+data; `.bss` is `0x0218B840..0x021BFC60`.

**It is the DSi-mode half of the TWL-SDK.** Every one of the 69 ARM9 call sites is DSi-gated:
the ARM9 wrapper calls `OS_DisableInterrupts`-shaped code, compares the result, and tail-calls
into the ARM9i only when the console is in DSi mode (`docs/TWL.md` §ARM9i). The ARM9 carries
the NTR half; the ARM9i carries the DSi half, so that no DSi-only BIOS call is ever linked
into the NTR image. Two independent confirmations:

* `docs/SDK_FUNCTIONS.md` §1 records **0 `SVC`/`SWI` instructions in the whole analysed ARM9**
  (5392 functions, 206 449 instructions). The ARM9i has a dense cluster of them (§3).
* The ARM9i is where `docs/TWL.md` located the DSi BIOS crypto thunks, and the ARM9's crypto
  wrappers at `0x0200DE08..0x0200DED8` are pure DSi-gate-and-tail-call shims over them.

## 2. Toolchain: the module stands up and relinks byte-exactly **[VERIFIED]**

ds_rom/dsd have no "ARM9i program" concept. The only slot they have for a second
ARM9-resident module is an **unknown autoload** of the ARM9, and this ROM's ARM9 has no
NitroSDK build-info trailer, so the autoload list has to be supplied from the extract config.

New files, all additive:

| file | what it is |
|---|---|
| `extract_twl/arm9i/config.yaml` | extract-side ROM config; declares the ARM9i as `unknown_autoloads[0]` |
| `extract_twl/arm9i/arm9i_autoload0.yaml` | the `AutoloadInfo`: the TWL LTD entry at `arm9i.bin+0x4784` verbatim (load/size/bss; ds_rom has no `sinit` field) |
| `extract_twl/arm9i/carrier.bin` | 36 bytes: nothing but a NitroSDK `BuildInfo` block |
| `extract_twl/arm9i/carrier.yaml` | the carrier's build config |
| `dsd/arm9i/config.yaml` | dsd config; the ARM9i is `autoloads[0]`, kind `Unknown(0)` |
| `dsd/arm9i/autoload_0/{delinks,symbols,relocs}.txt` | `.text 0x021870c0..0x0218b840`, `.bss 0x0218b840..0x021bfc60` |

**The carrier is toolchain glue, not content.** ds_rom's `Arm9::with_autoloads` only writes an
autoload list into a `BuildInfo` that is already present in the ARM9 image, and this ROM has
none. So the ARM9 of *this* config is a 36-byte `BuildInfo` and nothing else; its bytes are
never delinked as a source, never linked into anything shipped, and never compared. The image
dsd actually delinks and links is `extract_twl/arm9i_autoload0_021870C0.bin`, unmodified.
`extract/config.yaml` is **untouched**, so the ARM9 build cannot be affected.

`dsd/arm9i/autoload_0/symbols.txt` holds one label, `_arm9i_start` at `0x021870c0`. It exists
because **mwldarm drops a module's sections unless the `-main` entry symbol lives inside that
module** — with the entry in the carrier, the autoload section is silently not emitted and the
link still exits 0.

### The gate

```sh
make verify-arm9i REGION=pal
```

`make verify-arm9i REGION=pal` is the current PAL-only ARM9i relink/comparison gate. It uses the per-checkout build paths and serialized Make lock; see `docs/ARM9I.md` for source ownership and image boundaries.

## 3. Function inventory: 132 functions **[VERIFIED counts]**

Function starts and their instruction set were derived by a branch walk seeded from the 35
ARM9 call targets (whose mode the caller's `bl`/`blx` already gives), grown by call targets
only, then extended with prologue-shaped words. Boundaries are the distance to the next start.
Full table with per-function notes: **`docs/decomp/arm9i.tsv`** (132 rows).

Of the 35 ARM9 call targets, 21 are ARM and 14 are Thumb. The densest are:

| target | size | ARM9 call sites | what it is |
|---|---|---|---|
| `0x021876F4`..`0x0218771C` | 4-12 each | 1 each | 7 **DSi BIOS SWI thunks**: `svc 0x20 / 0x22 / 0x24 / 0x25 / 0x26 / 0x27 / 0x28`, each `svc N; bx lr`, three of them with a register shuffle or a `*(r0+0x60)=0` first. These are the only `svc`s in the whole TWL code image. |
| `0x021893A0` | 0x58 | **18** | builds a 5-word request struct on the stack and calls `0x021890D0` |
| `0x021893F8` | 0x64 | 7 | same, with two extra stack words |
| `0x0218947C` | 0x30 | 7 | spin on a status word with interrupts disabled (`0x02019704`/`0x02019718`) |
| `0x02189338` | 0x18 | 1 | `arm9i_init_memory()`: `create+lock` a **0x60000-byte arena at 0x80000000** — the DSi's extra WRAM |
| `0x0218A860` / `0x0218A870` | 0x10 each | 3 / 1 | setter/getter pair on the **ARM9** global at `0x020DFBE8` |
| `0x0218A7B8` | 0x10 | 1 | `return tail(0x0218A880, 1)` |
| `0x02187338` | 0x140 | 1 | the `drive:`-prefix path parser (`docs/TWL.md`) |

## 4. Finding: none of it is stock *NTR* SDK — 0 of 132 **[VERIFIED]**

I compiled all **99** pret/pokediamond sources (NitroSDK 3.2 `src/` + `libnns/src/`) with
`dsi/1.2p1` under both flag sets `tools/verify_sdk.py` uses, then compared every compiled
function's masked body against every ARM9i function.

```
132 ARM9i functions over 132 distinct sizes
...
0 ARM9i functions matched a stock SDK source:
SDK-identical: 0/132 ARM9i functions, 0 bytes
7 sources did not compile: FX_sincos.c, version_1_dwc.c, version_2_wifi.c,
                           version_3_cps.c, version_4_ssl.c, version_5_vct.c, version_6_backup.c
```

**Positive control** — the same comparison run on the ARM9 reproduces a known proven-byte row
from `docs/SDK_FUNCTIONS.md`:

```
CP_context 0x0200EEC8 -> ['CP_SaveContext']
```

So the 0/132 is a real result, not a broken harness. The reason is §1: this block is the
DSi-mode half, and pret's NitroSDK 3.2 is the **NTR** SDK. Its DSi-only BIOS calls do not
exist in those sources, and the functions here are the DSi twins of functions the ARM9 already
carries.

**What this means for effort, stated plainly:**

* There is **no SDK reference to decompile against** for this module, and no `proven-byte`
  path to it. `docs/SDK_FUNCTIONS.md`'s 237 proven rows cannot be extended here the way they
  were for the ARM9. Any ARM9i function has to be decompiled from the disassembly.
* It is **small**: 132 functions, 0x4780 bytes of code+data, 0x34420 of `.bss`. That is
  0.3 % of the ARM9's 0x123600. It is not where the remaining 524 KB of ARM9 work is.
* **Do not hand-write it to make it look decompiled.** The SWI thunks, the arena init, the
  mutex/IRQ helpers and the path parser are TWL-SDK library code; if a TWL-SDK library ever
  becomes linkable, that is where they come from. What the project needs from the ARM9i is
  the *interface* — the 35 names — not 132 hand-copies.

## 5. Source coverage and full-image ownership

`docs/decomp/arm9i.tsv` has 146 MATCH rows, all verified by:

```sh
python3 tools/verify_matches.py --module arm9i docs/decomp/arm9i.tsv
```

Those semantic C++ assembly bodies are function-level match references; 0/146 feed the current full-image source. The complete `0x4794` block is emitted by `src/arm9i/arm9i_{pal,usa,jpn}.s` as ADS `DCD` words and byte-compared in all three regions by `make arm9i-source REGION=<region>`. `make rom-rebuild` consumes that source-built image; details and current plaintext hashes are in `docs/ARM9I.md`.

## 6. Reproducing the analysis

* disassembly and the function table: seeded branch walk + prologue scan over
  `extract_twl/arm9i_autoload0_021870C0.bin`, one mode-correct `objdump` run per
  contiguous same-mode run (the module is 5 runs: ARM, Thumb, ARM, Thumb, ARM).
* Ghidra: imported `extract_twl/arm9i_autoload0_021870C0.bin` as `ARM:LE:32:v5t` at base
  `0x21870c0`. Its auto-analysis finds only the ARM half (81 functions, all before
  `0x021877c4`) because it never switches to Thumb here — do not trust it for boundaries.
* verification: `python3 tools/verify_matches.py docs/decomp/arm9i.tsv --module arm9i`
