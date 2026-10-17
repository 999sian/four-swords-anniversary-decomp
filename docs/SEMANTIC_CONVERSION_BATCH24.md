# Native conversion batch 24

Nine ARM9 assembly functions become matching C/C++: three linked/child actor
methods (352 B), three path virtual methods (668 B), and three parser/list
methods (1,232 B). The ledger records all 2,252 bytes per region. Actual installed
proofs compare all 142 owner functions, preserving 133 untouched functions,
raw relocation identities, global metadata and all allocated non-code sections.
The combined parser proof uses the actual installed baseline rather than an
intermediate proposal. Every changed instruction/pool resolves to regional ROM
bytes; no aliases or data storage are added.

ARM7 gains 36 native C functions / 2,236 bytes: nine queue/mutex/thread/heap-list
methods (596 B), ten hardware sound/LFO/wave methods (420 B), and seventeen
sound timer/volume/envelope/channel methods (1,220 B). Independent SDK types,
original consumers and complete regional objects prove the ABI. Eight verified
external aliases retain original helper/table addresses and receive no native
or data credit. No native ARM7 object allocates data.

`tools/link_arm7.py` compiles one selector into each CodeWarrior ARM7TDMI
object, checks its sole allocated global function/name/extent, then links it
among raw gap objects with mwldarm. The three runtime segments start at
0x02380000, 0x037c0000 and 0x023a5850. The original load entry, every native
address/size, all segment lengths and all 153,696 final bytes are verified.
Source, registry, aliases, raw object, raw assembly and generator/linker hashes
must remain stable through each link. The native ownership regression rejects
ambiguous/overlapping/out-of-range slots. The source audit isolates ARM7 names
from ARM9 and rejects nonempty native ownership without an original inventory.

ARM9 audit: 2,190 / 5,393 native functions and 170,692 / 802,994 function bytes PAL
(40.61% / 21.26%); USA 40.66% / 21.30%; JPN 40.65% / 21.29%. ARM7 audit separately
reports 36 / 945 functions (3.81%) and 2,236 / 131,888 function bytes (1.70%). The
ARM7 denominator unions original inventory extents plus 56 reviewed native
literal-pool bytes. Raw gaps, helpers and tables remain uncredited. Full
ARM7/TWL/secure-area semantic reconstruction and full understood data are
unfinished; the full semantic gate must still fail.

Four data owners add 408 native/reviewed bytes. Twenty-four complete regional
native/raw objects match and 149 unrelated generator outputs/bounds/counts stay
identical. Original models, symbols, aliases, relocation lines and consumer
instructions remain exact. RGB555 runtime activation is unproven; the credited
meaning is conditional. See [the data review](SEMANTIC_DATA_BATCH22.md).

Focused/strict ARM9 checks pass 9/9 per region. Strict data claims pass 186/186.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with the native ARM7 link. All 2,465 final tracked files agree after document synchronization; computational inputs and existing claim fields stay unchanged through testing. All 36 isolated regional links pass. Source-audit, ARM7 ownership, byte-boundary generator and pointer regressions pass, and final authoritative audits agree.

Evidence: `build/integration-next29/installed-proofs/`, the frozen
`build/class-next34/`, `build/class-next35/`, `build/class-next37/combined/`,
`build/arm7-native-next1/selected/` through `build/arm7-native-next3/selected/`, and
`build/data-next34/combined/`. The original installed data proof ran before
ARM7 Make changes. Its separate adapter pins the old/new exact Make hashes
and permits only the reviewed ARM7 generated-source fingerprint replacement;
all original proof assertions and frozen evidence remain retained.
