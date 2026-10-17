# Related projects and tooling

Research notes for the Four Swords Anniversary Edition (KQ9, DSiWare) decomp. Every URL below was
opened during this research (HTML page, `raw.githubusercontent.com` file, or a local checkout).
decomp.me and tcrf.net were not used (Cloudflare-blocked).

Conventions:

- **[V]** = verified by reading the page/file/ROM in this session (quote or command noted).
- **[I]** = inference from verified facts; how to test it is given.
- `web_search` returns model-written summaries. Nothing from those summaries is recorded here
  unless the underlying page was opened. Two search summaries were wrong or unverifiable and are
  listed under "Rejected claims".

## 0. Findings that change our working assumptions

1. **The `0x800` "opaque vendor blob" is most likely the KEY1-encrypted Nitro secure area. [I]**
   Verified facts: the block is 0x800 bytes, entropy 7.92 bits/byte with 256 distinct byte values
   and only 4 zero bytes (`extract/arm9/arm9.bin[:0x800]`), no `encryObj` text, and the entry
   function sits at `base + 0x800` (`0x02004800`). In `ds-rom`
   ([lib/src/rom/arm9.rs](https://raw.githubusercontent.com/AetiasHax/ds-rom/main/lib/src/rom/arm9.rs))
   the secure area is `0x4000` bytes of which only `[0..0x800]` is Blowfish-encrypted (level 3,
   plus level 2 on the first 8 bytes) and `is_encrypted()` flags a block with fewer than 256 zeros.
   That matches our block exactly; the plaintext code after it is normal for a secure area. In
   Phantom Hourglass the same region holds the Thumb SVC stubs `Mod`, `IntrWait`, `CpuSet`, `Div`,
   `Halt`, … (`config/eur/arm9/symbols.txt`, `0x02000066..0x02000800`, then `Entry` at
   `0x02000800`).
   Why the local docs said otherwise: `docs/ROM_LAYOUT.md` argues "the code that follows is
   plaintext and the header CRC checks out". I checked: the header's secure-area CRC16 at `0x06C`
   is `0x1CC0` and equals CRC16 of `ROM[0x4000:0x8000]` as stored, so it holds either way and does
   not discriminate; plaintext code after the first 2 KB is also what a real secure area looks like.
   **Test:** decrypt with `dsd rom extract --arm7-bios <your own ARM7 BIOS>`
   ([README](https://github.com/AetiasHax/ds-decomp), `-7/--arm7-bios`); success = the first
   8 bytes become `encryObj` and the rest turns into Thumb SVC wrappers (`svc 0x0e`, `0x0b`, …).
   PH's INSTALL.md lists two accepted ARM7 BIOS SHA-1s (`6ee830c7f552c5bf194c20a2c13d5bb44bdb5c03`,
   `24f67bdea115a2c847c8813a262502ee1607b7df`). Whether a DSi-side ARM7 BIOS works for this
   DSiWare title is **unverified**. Decrypting would give `Div`/`Sqrt`/`CpuSet`/`CpuFastSet`
   names for free.
2. **The "0xFF padding" tail cut by the trim is the TWL region, not padding. [V]**
   Header fields of the untrimmed EUR `.nds` (read with Python): NTR size `0xDDAE00`, TWL total
   size `0xE29000`, ARM9i at `0xDDB000` (load `0x02400000`, size `0x4794`), ARM7i at `0xDDF800`
   (load `0x02E80000`, size `0x49710`), modcrypt areas cover both. `0xE29000 - 0xDDAE00 = 0x4E200`,
   exactly the "extra" length in `docs/ROM_LAYOUT.md`. Entropy of both blobs is 7.99–7.999 (still
   modcrypt-encrypted) and only 0.7% of the tail bytes are `0xFF`. Trimming to the header's
   `rom_size` therefore drops the ARM9i/ARM7i modules. ds-rom has no DSi support
   ([ds-rom #11 "DSi Support"](https://github.com/AetiasHax/ds-rom/issues/11), open). dsibrew says
   modcrypt has to be reversed with `twltool` before Ghidra can read DSi binaries
   ([Using Ghidra with the DSi](https://dsibrew.org/wiki/Using_Ghidra_with_the_DSi)).
   Consequence: the untrimmed image, not the trim, is the correct baseline for a bit-exact
   rebuild, and ARM9i/ARM7i hold code we have never looked at.
3. **`ntmv::m2d` is the DSi digital-manual library, not game/engine code. [V + I]**
   [V] the ROM ships `m2dres_narc.blz` and `manpages_narc_eu.blz` (`extract/files/`), and the RTTI
   list includes `ManualButton`, `ManualTocPanel`, `PageHeaderPanel` (`docs/RTTI_AND_DATA.md`).
   [V] RetroReversing's write-up of the 2020 Nintendo leak
   ([platinumleak](https://www.retroreversing.com/platinumleak)) says a `TWL-ManualTools 3.1`
   package for building DSi manuals contains a "Makefile for LibM2d", "Source code for the m2d
   library" and a `data` folder holding a file named `m2dres_narc.blz`. [I] So `ntmv::m2d` ≈
   Nintendo's DSi manual viewer library linked into the app; the ~20 RTTI classes are one middleware
   module and probably one contiguous block of the ARM9, and can be split off from Zelda gameplay
   code. Do not consult the leaked package itself; this note only records what a public article says.
4. **The ARM-mode return idiom is `pop {…, pc}`, i.e. a v5T `-interworking` build, not
   `mwccarm 1.2`. [V]** Counts over the ARM code region (`0x02004800..0x020C8DE0` disassembled as
   ARM with `arm-none-eabi-objdump`): 5657 `pop {…, pc}`, 3888 `push {…, lr}`, 1338 `bx lr`,
   only 122 `pop` of `lr` without `pc`, 12 `ldm sp, {…, pc}`, 0 `mov pc, lr`. Local test compile
   of a loop function with `-O4,p -interworking -enum int -char signed -str noreuse -proc arm946e`:
   `2.0/sp1p5` and `dsi/1.2p1` emit `push {r3-r7, lr}` … `pop {r3-r7, pc}`; `1.2/sp2p3` emits
   `push {r4-r7, lr}` … `pop {r4-r7, lr}` (then `bx lr`). The ROM's `0x0208be04` function
   (`push {r4,r5,r6,lr}` … `pop {r4,r5,r6,pc}`) has the 2.0/dsi shape. This resolves the earlier
   "0 `mov pc,lr`" worry: it does not argue against CodeWarrior. It narrows the compiler to
   the `2.0/*` or `dsi/*` families. `bx lr` is used by leaf functions.
5. **Full Nintendo SDK sources exist publicly only as a leaked-SDK mirror; pret has matching
   *decompiled* SDK sources instead (see §1).** The mirror is referenced by pret/pokeplatinum but
   is proprietary code. Prefer pret/pokediamond's decompiled SDK and zeldaret/st's headers.

## 1. DS / TWL decompilations

### Zelda DS decomps (closest relatives)

| project | URL | compiler / flags | takeaway |
|---|---|---|---|
| zeldaret/st (Spirit Tracks) | https://github.com/zeldaret/st | `dsi/1.2p1`, `-O4,p -enum int -char signed -str noreuse -proc arm946e -gccext,on -fp soft -inline noauto -lang=c++ -Cpp_exceptions off -RTTI off -interworking -w off -sym on -gccinc -nolink -msgstyle gcc -ipa file`; asm `-proc arm5TE`; link `-proc arm946e -dead -nostdlib -interworking -map closure,unused` [V, `tools/configure.py`] | **Best template.** Same DSi-era compiler family we have in `tools/bin/mwccarm/dsi/`. Uses per-lib `mw_version` (dsprot lib on `2.0/sp2p3`), C++ with RTTI off for game code, `-lang c` for `libs/nitro`, `-str reuse` for game code vs `-str noreuse` in the base flags. |
| zeldaret/ph (Phantom Hourglass) | https://github.com/zeldaret/ph | `2.0/sp1p5`; same flag list minus `-ipa file`; decomp.me preset `mwcc_30_131` [V, `tools/configure.py`] | Same as above with an older service pack. `docs/build_system.md` gives the LCF section order (main module: `.text .init .rodata .ctor .data .bss .sbss`) and the rule that `.init` = static initializers, `.sbss` via `#pragma section sbss begin/end`. |

Layout of `libs/` (verified via the GitHub contents API):

- ST: `libs/nitro/include/{nitro.h,twl.h,nitro/{card,fs,fx,g2,g3,gx,hw,math,mb,mi,os,pad,pm,reg,rtc,snd,std,svc,tp,types,wm}.h}`,
  `libs/nns/{include,src/g3d/sbc.c}`, `libs/runtime/include/MWException.h`,
  `libs/cpp/include/` (a small MSL-C++ subset: `vector`, `shared_ptr.hpp`, `type_traits`, …),
  `libs/dsprot/`, `libs/c/`.
- PH: `libs/nds/{include/nds/*.h,src/{heap.c,sbc.c,itcm/}}`, `libs/c`, `libs/cpp`.
- ST's `wm.h` declares `WM_Initialize/SetEntry/SetParentParameter/StartParent/StartConnect/
  StartScan/EndScan/MeasureChannel/StartMP/EndMP/Disconnect/Reset/End/ReadStatus`
  [V, `libs/nitro/include/nitro/wm.h`, 6 KB]; our ARM9 strings contain the same names plus
  `WM_Enable/Disable/PowerOn/PowerOff/StartScanEx/SetGameInfo/StartDataSharing/StepDataSharing/
  EndDataSharing/EndParent/EndMP` (`strings extract/arm9/arm9.bin | grep ^WM_`). ST's header is
  incomplete for us but is a valid starting point for the `WM_` declarations.
- License: both repos are CC0 [V, `LICENSE`], so headers can be copied.

Delink/symbol handling (PH and ST, same `dsd` layout) [V]:
`config/<ver>/arm9/{config.yaml,delinks.txt,symbols.txt,relocs.txt}`; `delinks.txt` = one block per
translation unit with `complete` flag and `.text/.rodata/.data/.bss start:… end:…` ranges;
`symbols.txt` lines are `NAME kind:function(arm|thumb,size=0x…) addr:0x…` (format doc:
https://raw.githubusercontent.com/AetiasHax/ds-decomp/main/docs/symbols.md). Mixed ARM/Thumb is
therefore handled by **symbol kind, not by file**; the C source picks the mode with a per-file flag
or pragma (below).

Mixed ARM/Thumb in source [V]:

- pret/pokediamond: `include-mw/code32.h` = `#pragma thumb off`, `code16.h` = `#pragma thumb on`;
  SDK files toggle them with `#include "code32.h"` / `#include "code16.h" //following func is thumb`
  (e.g. `arm9/lib/NitroSDK/src/MI_memory.c`).
- pret/pokeplatinum `meson.build`: whole objects get an extra `-thumb` compiler flag
  (`trainer_ai_o` target); base flags include `-interworking`; link adds `-nopic -nopid
  -interworking -map closure,unused -symtab sort -m _start`.
- I did not find an mwccarm manual. NXP link surfaced by search
  (`CWMCUGCCCMPREF.pdf`) was not opened and is for MCU/GCC, not `mwccarm`.

### Pokémon (pret) — the only public SDK-source material

| project | URL | compiler | takeaway |
|---|---|---|---|
| pret/pokediamond | https://github.com/pret/pokediamond | game `2.0/sp1`, SDK sources `1.2/sp2p3`; `-O4,p -sym on -gccext,on -proc arm946e -msgstyle gcc -gccinc -ipa file -fp soft -lang c99 -Cpp_exceptions off -inline on,noauto … -interworking -enum int`; asm `-proc arm5te`; link `-proc v5te -interworking -map -symtab -m _start` [V, `Makefile`, `arm9/lib/NitroSDK/Makefile`] | `arm9/lib/NitroSDK/{include,src}` = **decompiled NitroSDK 3.2 source**, 99 files: `OS_*` (alarm, alloc, arena, cache, context, exception, interrupt, irq, message, mutex, printf, protection*, reset, spinLock, system, tcm, thread, tick, timer, valarm, vramExclusive), `FS_*` (archive, command, file, overlay, rom), `MI_*`, `CARD_*`, `CP_*`, `CTRDG_*`, `FX_*`, `GX_*`, `MATH_*`, `PXI_*`, `RTC_*`, `SND_*` (alarm, bank, command, interface, main, util, work), `crt0`, plus `WM_ks.c`/`WIFI_stubs`. Also `libnns` (NNS), `MSL_C`, `syscall` (`secure.s`, `_svc_mw.s`). **No full WM library** (only `WM_ks.c`). |
| pret/pokeheartgold | https://github.com/pret/pokeheartgold | `2.0/sp2p2` [V, INSTALL.md] | `lib/{NitroSDK,NitroDWC,MSL_C,dsprot,syscall,include}`; `lib/include/nitro/` has `card fs fx gx hw math mb mi os pad pxi rtc snd spi std types` + section headers `code16.h code32.h itcm_begin.h dtcm_begin.h wram_begin.h`. Newer SDK vintage than pokediamond. |
| pret/pokeplatinum | https://github.com/pret/pokeplatinum | meson build [V] | Pulls the SDK as **meson wraps** from `github.com/ntrtwl/{NitroSDK,NitroSystem,NitroWiFi,NitroDWC,libvct}` at pinned revisions (`NitroSDK-4.2.30001`, `NitroSystem-071126.1`, `NitroWiFi-2.1.30003`, `NitroDWC-2.2.30008`) [V, `subprojects/*.wrap`; org page https://github.com/ntrtwl lists "Nintendo DS Software Development Kit" etc.]. I confirmed only that this org exists and that pokeplatinum consumes it. **It hosts Nintendo's proprietary SDK; I did not open or mirror any file.** Legal/ethical review needed before we depend on it; the pret NitroSDK decomp is the clean alternative. |

### Other DS decomps (all verified to exist by opening the repo page)

- https://github.com/Yokimitsuro/khdays-decomp — KH 358/2 Days EUR. `mwccarm 3.0 build 139` [V, README],
  built with `dsd`. **Reusable idea: its `sdk/` harness names NitroSDK functions by compiling
  pret/pokediamond's SDK sources with the project compiler and byte-searching the ROM**
  (`sdk/README.md`: 979 ROM functions named, ~4.2 % of 23,240; MI 31/35, OS 124/173, FS 59/71,
  GX 124/170, SND 49/65). Masks the 4 bytes at each relocation and requires the same reloc-offset
  shape. Steal `sdk/build_all.py`/`match_sdk.py` logic (CC0 repo) and stub headers
  (`code16.h`, `code32.h`, `function_target.h`, `ALIGN` / `ENUMS_ALWAYS_INT_*` macros). Also has a
  per-file compiler override (`config/arm9/file_compilers.json`) for middleware built with an
  older compiler; we will need the same for `ntmv::m2d`.
- https://github.com/tangosdev/sm64ds-decomp — SM64DS. Pinned "`mwccarm 2004/b56`", linker `1.2/sp2p3`,
  flags `-O4,p -enum int -lang c99 -char signed -interworking -proc arm946e -gccext,on -msgstyle gcc`
  (C++ swaps in `-lang c++ -Cpp_exceptions off`) [V, README]. Documents "HAND-ASM PRIMITIVE" files
  for routines C cannot express. Our `tools/bin/mwccarm/1.2/b56` exists; this is the only project
  using it.
- https://github.com/NSMB-Decomp/nsmb — NSMB, CC0, "early stages, unable to be compiled into a full
  rom" [V]; has `tools/Ghidra/nsmb.h` and `lib/Nitro/{Nitro.cpp,Nitro.hpp,crt0.cpp}`. Low value for us.
- https://github.com/cntrl-alt-lenny/gx-spirit-caller — Yu-Gi-Oh! GX Spirit Caller, `dsd` + mwccarm +
  objdiff, 3 regions [V, README]. Filed
  [ds-decomp #58](https://github.com/AetiasHax/ds-decomp/issues/58) (overlay-swap game).
- https://github.com/XorTroll/mkds-re — Mario Kart DS EUR RE (ASM hacks, save editor, `mkdsutil`); not a
  decomp [V, README].
- https://decomp.wiki/platforms/nintendo-ds — overview page; text fetched was short and only
  said "most decomps are Pokémon by pret; dsd sparked a recent push" [V].

## 2. GBA Zelda decomps and whether this DS game shares anything

- https://github.com/zeldaret/tmc — Minish Cap (GBA), 898 stars at read time [V page]. GBA/agbcc
  lineage.
- https://github.com/camthesaxman/zeldaalttp — "Disassembly of Legend of Zelda A Link to the Past and
  Four Swords" (GBA), 77 commits, dirs `asm asminclude data disasm_tools graphics/alttp include src
  tools`, files `ldscript.txt`, `sym_iwram.txt`, `sym_ewram.txt`, `asmdiff.sh` [V repo page]. It is
  the only public RE of the GBA Four Swords code; it is a disassembly, not a decomp of the DS game.
- No Four Swords Adventures (GameCube) decomp was found; a search summary claimed no centralized one
  exists and I did not find one either [inference, negative result].
- Grezzo is credited on Wikipedia as the DSi developer ("Developers: Nintendo R&D2, Flagship, Grezzo
  (DSi)") [V, https://en.wikipedia.org/wiki/The_Legend_of_Zelda:_A_Link_to_the_Past_and_Four_Swords ;
  https://en.wikipedia.org/wiki/Grezzo says Grezzo "released a DSiWare version of Four Swords that
  allowed for singleplayer gameplay"].

**Shared code / formats / naming with the GBA lineage? No evidence. [I]**

- GBA games are agbcc C on ARM7TDMI with Thumb-only game code; our ROM is C++ (RTTI in the `m2d`
  classes, vtable-style names), ARM-dominant, `-interworking` mwccarm on ARM946E-S. Different
  compiler, ISA, and language; source-level reuse is implausible.
- Data: the DS game uses `KMSG` scripts (`docs/DATA_FORMATS.md`), BLZ NARCs, SDAT/`.wave`, NFTR.
  TMC/zeldaalttp use their own tile/OAM/LZ formats. I did not diff formats. **Untested.**
- Naming: `ntmv::m2d` (see §0.3) is a Nintendo SDK manual library, not a Zelda engine namespace,
  so it says nothing about the gameplay code lineage.
- Where TMC/ALttP could still help: naming for gameplay concepts (Force Gems, rupee/item enums,
  Tri Force Heroes-style level terms) if the DS port kept original data tables; check by diffing
  `zeldat.bin` / `subtask.cmp` structure against zeldaalttp's Four Swords data once the formats
  are decoded.

## 3. TWL / DSiWare specifics

- DSi header layout, field-by-field: https://dsibrew.org/wiki/DSi_Cartridge_Header [V page]. Relevant
  fields for our ROM: unit code 3 (NTR+TWL), ARM9i/ARM7i offsets and sizes at `0x1C0..0x1DC`,
  modcrypt areas at `0x220..0x22C`, title id at `0x230` (ours: `00030004 4B513956`), public save size
  at `0x238` (`0x4000`), HMACs at `0x300..0x3B4` (`0x300` = "ARM9 with encrypted secure area").
- DSiWare/TAD: https://dsibrew.org/wiki/Tad (redirects from "SD title export"): exported `.bin`
  files are AES-CCM encrypted with console-specific keys; the app binary is console-specific and
  the banner/public save use a shared key [V page, first paragraph]. https://dsibrew.org/wiki/DSiWare
  opened for title only; not read further. The `.cia` present in the repo directory is the 3DS
  container of the same title; no reading of it was done for this note.
- DSi SDK library names: no page found. What the ROM itself gives: `WM_*` names (above),
  `ntmv::m2d`, `DataManager.cpp`/`DatalinkReader.cpp` (`docs/RTTI_AND_DATA.md`). No SDK version
  string in the ARM9 (`strings -n 6 extract/arm9/arm9.bin | grep -iE 'twl|nitro|sdk'` returns
  nothing meaningful; ARM7 also empty).
- Why no build-info: unknown. The header still says `has_arm9_build_info_offset: true` with a zero
  effective location in the extract (`build_info: 4294967295` sentinel from our local patch).
  Nobody appears to have reported a ROM with **no** Nitro footer. I searched the open/closed issue
  lists of both trackers (titles only for the `build info` query; detail pages for #11, #13, #15,
  #29 in ds-rom and #27, #36, #58 in ds-decomp):
  - ds-rom: #11 DSi support (open), #13 devkitPro-built ROM cannot be extracted (open, not read
    in detail), #15 overlay file ID order (open), **#29** "0x1000–0x4000 area left empty" (open;
    relevant to header/secure-area fidelity), #26/#27 Mario Kart DS rebuild padding (closed).
  - ds-decomp: **#27** NSMBDS panic in `analysis/ctor.rs:70` "range start index out of range" is the
    same crash our local patch fixes (`.ctor` pointer outside the slice); **#36** Gyakuten Kenji 2,
    `no symbol at … to rename to 'main'` after `.text`/`.init` mismatch; #58 overlay-swap game.
  So a new upstream issue/PR for "no build info" is legitimate; this is not a known duplicate
  (only titles + selected pages were checked; not exhaustive).

## 4. Tooling

| tool | URL | what to reuse |
|---|---|---|
| dsd / ds-decomp | https://github.com/AetiasHax/ds-decomp (MIT) | Commands `rom extract/build/config`, `init`, `delink`, `dis`, `objdiff`, `lcf`, `check modules/symbols`, `apply`, `sig apply/list`, `format` [V README]. `sig apply --all` renames functions by known signatures (list with `dsd sig list`; I did not read the signature table). `lib/src/analysis/functions.rs::is_thumb_function`: at a 4-aligned address, top nibble of the last byte of the first word == `0xE` (AL) means ARM, else Thumb; odd alignment or <4 bytes means Thumb [V]. `analysis/secure_area.rs` recognizes SVC wrapper stubs (`svc` + `bx lr`), which is what a decrypted secure area contains [V]. |
| ds-rom | https://github.com/AetiasHax/ds-rom (MIT) | Extract/build. Secure-area decrypt/encrypt code above; `is_encrypted` heuristic (< 256 zeros in first 0x800). Open issue #29 about the `0x1000..0x4000` area. |
| dsd-ghidra | https://github.com/AetiasHax/dsd-ghidra | **Separate external checkout (not part of this repository), commit `8ba110e`, dsd-0.12.0.** `ghidra_scripts/SyncDsd.java` applies dsd config to a Ghidra program; `SyncFunction.disassemble()` sets the `TMode` register per function `dsdFunction.thumb` via `DisassembleCommand.setInitialContext(...)` [V, lines 134–138]. The README says **not** to auto-analyze before syncing. This fixes the "TMode forced Thumb over `0x02005470–0x021275ff`" issue by clearing the context override.
| NTRGhidra | https://github.com/pedro-javierf/NTRGhidra | NDS loader plugin; README says latest supported Ghidra 12.0.4 (ours is 12.1.4, so unverified) [V]. dsibrew: it handles ARM7 and ARM9 separately, and DSi modcrypt must be undone first [V]. Not needed if we keep the raw `arm9.bin` import. |
| pmdsky-debug Ghidra guide | https://github.com/UsernameFodder/pmdsky-debug (file `docs/ghidra-setup.md`) | Raw-binary ARM946E import recipe and a warning that Ghidra 10.2's ARMv5 disassembler was broken [V]. Opened as raw file only. |
| objdiff | https://github.com/encounter/objdiff | Diffs **two relocatable `.o` files**, `objdiff.json` units have `target_path` (delinked ROM object) and `base_path` (our compiled object), `custom_make` for the build command, ARM supported [V README]. So raw-binary base ROMs cannot be diffed directly; they must first be delinked to per-TU ELF `.o` with `dsd delink` (or our own splitter). `dsd objdiff --scratch --compiler <decomp.me id> --c-flags …` generates the config [V]. |
| wibo | https://github.com/decompals/wibo | Wine-free runner used by ST (`1.1.0`) and PH (`0.6.16`); ST/PH download `mwccarm` from `http://decomp.aetias.com/files/mwccarm.zip` [V, `tools/download_tool.py`]. |
| decomp-toolkit | https://github.com/encounter/decomp-toolkit | GameCube/Wii only [V description]; no DS use. |

## 5. Published information about the game itself

- Hidden Palace lists a build named "Sep 15, 2011 Debug prototype" of the Japanese release:
  "Build date Sep 15, 2011 15:35:12", "Origin: 2018 Nintendo data breach", file
  `SPD-05577_KQ9J_DEBUG_2011_0915_1547.tad`, "Japanese localization build", "Doesn't seem to boot
  into melonDS 0.9.5", and "This prototype has a research article on TCRF"
  ([page](https://hiddenpalace.org/The_Legend_Of_Zelda:_Four_Swords_Anniversary_Edition_(Sep_15,_2011_Debug_prototype))). [V]
- **The page does not say the build has symbols.** That claim ("reportedly carries symbols") is
  unconfirmed. I did not read the TCRF article (blocked) and did not look for the build. Record
  only: a debug build exists per Hidden Palace; its contents are unverified.
- Developer: Grezzo (DSi), see §2 [V]. Release date `2011-09-28` appears on the Hidden Palace and
  Wikipedia pages [V].
- Region facts: `KQ9V` (EUR) and `KQ9E` (USA) from the local dumps; the `.cia` in the repo is
  `KQ9J` per its filename. Not otherwise researched.

## 6. Rejected claims (search summaries that did not hold up)

- "`ntmv` = Nitro Manual Viewer, `m2d` = manual 2D, files named `.ntpg`" (search summary citing
  retroreversing). The retroreversing page actually says the `m2d` library came with the
  `TWL-ManualTools` package and does not mention `.ntpg`. Use §0.3 only.
- "`mwccarm 3.0` decomp.me preset for these games": PH's `DECOMP_ME_COMPILER` is `mwcc_30_131`,
  but `mwcc_30_131` is decomp.me's name for a compiler preset; the actual build compilers are
  `2.0/sp1p5` (PH) and `dsi/1.2p1` (ST). Do not read `30_131` as "mwccarm 3.0".
- Any statement that an SDK "reimplementation" repo exists beyond pret's decomp: none found
  besides the proprietary mirror in §1.

## 7. Do this next (prioritized)

1. **Fix the compiler pin: ARM mode uses `pop {…, pc}`.** Build a small corpus of real ROM ARM
   functions and compile equivalents with `2.0/sp1p5`, `2.0/sp2p*`, and `dsi/1.2p1` using ST's
   exact flag list (§1 table); pick the family that reproduces `0x0208be04`-style prologues
   (`push {r4-r6,lr}`, r3-pad rules). Start from ST's flags, not the Thumb-only recipe in
   `docs/TOOLCHAIN.md`.
2. **Fix Ghidra mode state `SyncDsd.java`.** In the external dsd-ghidra checkout at commit `8ba110e`, clear the `TMode=1` context range and set mode from per-function `arm|thumb` symbols before analysis.
3. **Attempt secure-area decryption** with `dsd rom extract --arm7-bios <own ARM7 BIOS>` and
   check for `encryObj` (§0.1). If it works, keep the decrypted `0x800` bytes as source
   (`libsyscall` stubs) instead of an opaque blob; extract names `Div`, `CpuSet`, …
4. **Change the baseline to the untrimmed `.nds`** and add ARM9i/ARM7i handling (at minimum copy them
   verbatim into the rebuild; decrypt with `twltool`-style modcrypt reversal to study them).
   Update `docs/ROM_LAYOUT.md`: the tail is TWL modules, not padding.
5. **Steal khdays-decomp's SDK-identification harness** (`sdk/build_all.py`, `match_sdk.py`) and
   feed it pret/pokediamond's `NitroSDK/src` plus `nitro/*.h`, compiled with the pinned compiler.
   Expect MI/OS/FS/FX/GX/SND/CARD hits (khdays: 520/700 source files matched). Name those functions
   in `dsd/arm9/symbols.txt` via `dsd apply` or a script. Confirms the SDK version by which
   pokediamond/pokeheartgold revision matches.
6. **Vendor headers**: copy `libs/nitro/include` from zeldaret/st (CC0) as our `libs/nitro/include`,
   fill in the missing `WM_*`/`WMi_*` prototypes from the strings in our ARM9, and add pokediamond's
   `arm9/lib/NitroSDK/include` files for `OS_*`, `FS_*`, `SND_*` as needed. Use pret's `NNS` sources
   (`arm9/lib/libnns`) for `NNS_*`.
7. **Treat `ntmv::m2d` as middleware**: locate its address range from the 20 RTTI vtables, delink it as
   its own library object set, and give it its own compiler pin (khdays shows per-file compiler
   override is a supported pattern). Mark its data (`m2dres_narc` accessors) separately.
8. **Delink pipeline for objdiff**: run `dsd init` on the patched tools, take the resulting
   `delinks.txt`/`symbols.txt`, generate LCF with `dsd lcf`, link with `mwldarm -proc arm946e -dead
   -nostdlib -interworking -map closure,unused`, then `dsd objdiff` for `objdiff.json` (objdiff
   needs `.o` units, not the raw blob). Open an upstream issue/PR on ds-decomp/ds-rom for
   "no build-info trailer / TWL app without autoloads".
