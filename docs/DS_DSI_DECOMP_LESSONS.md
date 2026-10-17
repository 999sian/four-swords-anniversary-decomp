# Lessons from DS and DSi decompilation projects

Primary-source review on 2026-10-04. These are implementation references, not
independently reproduced builds of the other projects. Their reported progress
and scope must not be treated as Four Swords semantic credit.

## Closest references

| Project | Verified scope and useful practice | Application to Four Swords |
|---|---|---|
| [nitro-decomp/nitro](https://github.com/nitro-decomp/nitro) | Work-in-progress NitroSDK reconstruction from supported user-supplied ROMs; multi-game library identities and documented name provenance. Its configuration includes Diamond Trust with `dsi/1.3p1` and SDK version `0x5057533`, alongside older DS/compiler combinations. | Compare SND, OS, FS, FX, RTC and PXI layouts and control flow; retain our `dsi/1.2p1` and prove each candidate in PAL/USA/JPN. Stable SDK identities can map equivalent functions without assuming addresses coincide. |
| [pret/pokeplatinum](https://github.com/pret/pokeplatinum) | Contribution guide says the repository is 100% C but much remains obfuscated. Typed structures, enums, module APIs, generated constants and whole-ROM revision checks are concrete examples. Its build also links prebuilt MSL libraries and obtains ARM7 through NitroSDK. | Recover behavior, structures and data together. Keep native-C, understood-data and complete-ROM proof as separate measurements; do not import another project's percentage denominator. |
| [DQIX/dqix-decomp](https://github.com/DQIX/dqix-decomp) | DSD-based C/C++ project for USA/JPN. Build generates decomp.me contexts/objdiff configuration and checks modules plus the complete ROM when the BIOS is supplied. Game-side script consumers help recover opcode behavior. Compiler currently configured as `2.0/sp2p2`. | Reuse our existing DSD, diff and regional model infrastructure. Decode Four Swords scripts from handlers and consumers; preserve region-dependent constants and storage. |
| [tangOS-decomps/pictochat-decomp](https://github.com/tangOS-decomps/pictochat-decomp) | Targets the standalone DSi PictoChat title, whose application is not one flat ARM9 image. The README documents byte evidence for the `2.0/*` compiler family instead of its former DSi-family guess. It explicitly separates matching and nonmatching candidates. | Platform/release date is insufficient to identify a compiler. Keep module/ARM/Thumb identity and literal pools in function extents; prove every reference rather than trusting a masked match. |
| [patataofcourse/rhgold](https://github.com/patataofcourse/rhgold) | WIP Rhythm Heaven USA Rev0 project. README excludes tracked game assets and assembly; setup regenerates from local ROM. Full-ROM checksum matching additionally needs the ARM7 BIOS. | Keep metadata and semantic sources tracked, regenerate opaque local assets, and retain exact whole-ROM tests alongside native-code accounting. Generated opaque bytes receive no understanding credit. |
| [Yokimitsuro/khdays-decomp](https://github.com/Yokimitsuro/khdays-decomp) | Previously reviewed matching C++/resource reconstruction reference; [our earlier analysis](KHDAYS_LESSONS.md) records its scope and specific source lessons. | Recover binary record layouts, fixed-point arithmetic and consumer-defined resource domains without moving proven object boundaries. |

## C++ and hardware-data references

| Project | Observed scope | Useful practice and acceptance boundary |
|---|---|---|
| [tangosdev/sm64ds-decomp](https://github.com/tangosdev/sm64ds-decomp/tree/5f2290c68d77be893a98a901651348b803c34a48) | Active matching/native C++ work with separate matched, converted and linked reporting. Uses an older compiler and linker. | Constructor/destructor callers, vtable address points and explicit field evidence support inheritance recovery. Some ctor migration uses object-section isolation, and linkcheck accepts certain BENIGN differences; neither replaces our whole-unit `-nodead` and exact-image requirements. |
| [RushRE/SonicRushAdventure-Decomp](https://github.com/RushRE/SonicRushAdventure-Decomp/tree/b449036259b8eff92ceb2b226474149bcf8a0a30) | WIP EU Rev00 hybrid C/C++/assembly, not shiftable; game and SDK compiler pins differ. | [Named GPU command lists](https://github.com/RushRE/SonicRushAdventure-Decomp/blob/b449036259b8eff92ceb2b226474149bcf8a0a30/src/hub/cvi3dObject.cpp#L42) show how raw graphics words become hardware-format data. Some matching C++ branches still expand to assembly; inspect bodies and conditional branches before counting them as native. |
| [NSMB-Decomp/nsmb](https://github.com/NSMB-Decomp/nsmb/tree/9c7c0b341ae87f860df090e1e35d720f06c70bfa) | Early native C++ actor recovery, DSD and objdiff workflow; README says full-ROM compilation is not yet available. | [Native StageActor source](https://github.com/NSMB-Decomp/nsmb/blob/9c7c0b341ae87f860df090e1e35d720f06c70bfa/src/Bases/StageActor.cpp) and Ghidra header import connect decompiler types to source definitions. Constructor writes, explicit base calls and manager/collision subobjects provide evidence for layout. |
| [ntrtwl/NitroSDK](https://github.com/ntrtwl/NitroSDK/tree/ccbbcc8b6db4c4dbba3d503d2026978d78977840) and [NitroSystem](https://github.com/ntrtwl/NitroSystem/tree/d636fb5d2b212e8736f09859fff447be2bd0ac85) | SDK4.2.30001 and NNS071126.1 layouts; consumers select Metrowerks versions. NitroSDK retains asm functions and prebuilt archives. Inspected root trees do not establish reconstruction provenance. | Sound commands, wave/bank links, instrument records, heap sections and disposal callbacks provide behavioral/layout hypotheses. Do not describe these as complete clean-room or exact DSi1.2p1 decompilations. Preserve attribution and the existing legal-review boundary. |

SM64DS' [type-recovery notes](https://github.com/tangosdev/sm64ds-decomp/blob/5f2290c68d77be893a98a901651348b803c34a48/notes/runbook-type-reconstruction.md)
make an essential distinction: pointer/integer or guessed-field declarations can
produce the same instructions while explaining different behavior. Record field
offset/width, signedness, constructor writes and consumer evidence before treating
a layout as understood. Preserve vtable key-function ownership and all emitted
constructor/destructor variants. Its [measured C++ class forms](https://github.com/tangosdev/sm64ds-decomp/blob/5f2290c68d77be893a98a901651348b803c34a48/notes/cpp-class-form.md)
suggest a bounded native inline-destructor/same-TU factory experiment where the
original TU actually contains that instantiation; do not manufacture a factory or
strip extra sections just to obtain an isolated match.

## Data and script reconstruction

| Project | Concrete transferable practice | Scope boundary |
|---|---|---|
| [pret/pokeheartgold](https://github.com/pret/pokeheartgold/tree/9d8b7591f09b65804da2fb2dfd56f320633e0d36) | [Event-data build recipe](https://github.com/pret/pokeheartgold/blob/9d8b7591f09b65804da2fb2dfd56f320633e0d36/files/fielddata/eventdata/zone_event.mk) converts named JSON through an explicit-width layout template into binary archive members. Script macros and bounded handler dispatch explain opcode widths and relative branches together. | WIP disassembly/source project; many NARC/SDAT/binary assets remain opaque. A readable data serializer is useful only after our field meanings and formats are proven. |
| [pret/pmd-sky](https://github.com/pret/pmd-sky/tree/fc85040831b248ecb690a71898010fe837091613) and [pmdsky-debug](https://github.com/UsernameFodder/pmdsky-debug/tree/0903ed3e239b45d4182b27ae5ff0bb09802d49c0) | [Header conventions](https://github.com/UsernameFodder/pmdsky-debug/blob/0903ed3e239b45d4182b27ae5ff0bb09802d49c0/headers/README.md) require sizes, offsets, explicit unknowns, regional layouts and synchronized symbols. Distinguish file offsets from relocated RAM pointers. | Debug annotations are not an executable decompilation. Typed consumers coexist with binary assets. The documented115-entry script-variable table has an initializer loop visiting114 entries: one loop alone need not establish the entire semantic domain. |
| [6elphegor/acww-decomp](https://github.com/6elphegor/acww-decomp/tree/f0ebcb0d561f24a79f3fd12b0b204d8e29177923) | [Whole-module linking guide](https://github.com/6elphegor/acww-decomp/blob/f0ebcb0d561f24a79f3fd12b0b204d8e29177923/tools/pipeline/linking.md) retains real helper targets, table interiors, vtable ABI headers and original extents. | Its documentation separates source-built code from unowned data and extraction exceptions. An instruction match can hide the wrong signed/unsigned helper target; final linked comparisons must decide. |

Apply explicit-width serializers to Four Swords assets only after their format,
field meaning and counts are established. Use symbolic script labels and
relative-offset formulas when the interpreter proves them. Reconstructed asset
archives remain a separate scope from ARM9 initialized `.data`; neither opaque
extraction nor a typed loader earns full-asset semantic credit.

The palette-head table remains uncredited until its selector domain is proven.
Do not assume its57-word candidate extent is understood because50 original
heads select now-decoded palette records. Retain the unreachable intervening
word as explicitly unknown rather than assigning padding or record meaning.

## Nitro's strongest lessons

The [sound header](https://github.com/nitro-decomp/nitro/blob/016547c86cbb41875426bac6b377338ae4fd187b/include/nitro/snd.h)
and [sound implementation](https://github.com/nitro-decomp/nitro/blob/016547c86cbb41875426bac6b377338ae4fd187b/src/snd/snd.c)
show command records, alarm callbacks, queue/ring storage and packed command
fields. These are useful hypotheses for Four Swords sound functions. A similar
record or loop is not an exact-version match; the actual regional ROMs decide.
The source still contains unknown field/function names, so WIP source availability
must not be described as a complete semantic reconstruction.

[Stable identifiers](https://github.com/nitro-decomp/nitro/blob/016547c86cbb41875426bac6b377338ae4fd187b/docs/stable-identifiers.md)
map equivalent library functions across games without putting one game's address
in the canonical identity. The [name-source ledger](https://github.com/nitro-decomp/nitro/blob/016547c86cbb41875426bac6b377338ae4fd187b/docs/name-sources.md)
records which names come from another game's symbols, which are inferred and
which are invented. Four Swords should preserve that distinction when naming
SDK routines; aliases and recovered names alone do not add semantic-byte credit.

Its [compiler configurations](https://github.com/nitro-decomp/nitro/blob/016547c86cbb41875426bac6b377338ae4fd187b/tools/configure.py)
use version-specific macros and game-specific compiler/mode settings. Its linker
uses `-dead`; our established complete-layout `-nodead` is intentional and must
remain. Similar flags are diagnostic evidence, not instructions to replace the
working toolchain or build system.

The [upstream README](https://github.com/nitro-decomp/nitro/blob/016547c86cbb41875426bac6b377338ae4fd187b/README.md)
says it does not use leaked source/original object distributions and requires
contributors' own ROMs. It also explicitly rejects LLM-generated contributions.
This research does not submit anything upstream. Keep source provenance and any
future contribution policy separate from locally verified matching behavior.

## Verification lessons

PictoChat's [tooling notes](https://github.com/tangOS-decomps/pictochat-decomp/blob/897c5f150ce39faa9abb5759d7ac34491a5a5cc2/notes/tooling.md)
document a concrete failure: relocation wildcards could accept the wrong callee
or global. Its current notes also identify unresolved naming cases that cannot
be fully verified by that mechanism. Our complete resolved-reference proofs and
actual linked ARM9 comparisons remain the authority. In particular, preserve
Thumb pointer low bits, RELA addends, literal-pool extent and repeated ELF section
identity; a masked function comparison alone is insufficient.

Cross-project byte reuse should target substantial SDK/runtime functions with
behavior and relocation targets that agree. A shared empty return or setter
cannot identify a library version or meaningful subsystem. Confirm source
shape, names, caller/consumer behavior and the complete regional linked bytes.

## Current application and next actions

Batch sixteen uses SDK source/layout comparisons to recover wave-archive and
bank backlinks, PCM packing and instrument iteration. It also replaces the
remaining SoundChannel ABI bodies and sound-volume wrappers with native C++.
These conversions pass complete regional resolved proofs, installed isolated
links and main/fresh CI 17/17, including exact regional ROM rebuilds. The
checkpoint adds fifteen native functions /1,472 bytes and 348 reviewed data bytes.

Prioritize remaining coherent SDK groups and game-side state/resource systems.
Recover typed data from explicit consumer bounds and field access; do not infer
an array's semantic extent solely from the next symbol. Keep uncertain members
and generated data uncredited. Continue using the existing compiler, tools and
regional proof layers; no build-system migration is needed for these lessons.

## Evidence snapshots

Root-reviewed commits:

- Nitro: `016547c86cbb41875426bac6b377338ae4fd187b`.
- PictoChat: `897c5f150ce39faa9abb5759d7ac34491a5a5cc2`.
- Dragon Quest IX: `94cc9c872266f0a6d15d3fb037fba24b8d3696d6`.
- Rhythm Heaven: `bb9d0fe86926fdce3752262155b6efe51d903f72`.

Scratch primary files and blob/hash checks are under `build/research-ds-dsi/`.
No external project was built or modified in this review. This report contains
method comparisons and links, not game instruction or asset payloads.
