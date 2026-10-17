# Native conversion batch26

23 functions/2,776 bytes per region become matching C/C++:6 ARM9/1,568B,
5 ARM7/684B and12 ARM7i/524B. Two native data owners add48 reviewed bytes.

ARM9 coordinate/state and OAM/BG-size methods retain full original relocation
identities, globals, allocated data and exact regionally resolved code/pools.
Installed proofs cover81 owner functions per region, preserving75 untouched
functions and7 internal references.35 owner type/layout assertions prove the
ABI; the unchanged external consumer preserves29 functions,3 references and
27 inherited assertions. The original coordinate updater writes x twice;
this behavior is preserved. No aliases or new references/storage are added.

ARM7 gains OS_SendMessage/ReceiveMessage/ReadMessage/JamMessage and
SND_InvalidateWave.15 independent regional objects prove72 actual references
and all684 bytes.474 original ARM7/ARM7i callers support the contracts;
OS_JamMessage has three ARM7i callers per region and no direct ARM7 caller.
Independent complete interrupt/thread/division/provider extents and558
noncandidate helper calls are preserved. The original16-channel SNDi_Work
BSS prefix is1344B, with SDK types, original initializer/update and CRT0
copy/clear semantics proved. Five helper/BSS aliases allocate no data and
receive zero credit. Wave invalidation includes a four-byte pointer pool
beyond the old120B annotation. Current ARM7 coverage is49/945 functions
(5.19%) and4,148/131,940 function bytes (3.14%). The union expands original
131,832B by108B:72 pools and36 previously omitted reader instructions.

ARM7i gains12 called leaf operations/524B: node insertion/unlink, halfword
copy, byte comparison, token-history clear/update, byte fill, ASCII lowercase
transforms, byte-pair copy/count and little-endian16 read.297 original callers,
36 complete unmasked objects, all internal branches, independently called/
address-taken next entries and two compiler type-only objects establish their
full extents and minimum ABI. History entries are32-bit tokens; original SDK
identities are unproven. No references, aliases or allocated data are added.
ARM7i now has20 native functions/808B,148B in block0 and660B in block1.
The total function inventory is unknown;808/300,816 image bytes (0.2686%)
receive native credit. Raw gaps/data remain uncredited. All six installed
ARM7/ARM7i images and independent autoload slices match complete regional bytes.
The shared backend and Make rules remain unchanged.

ARM9 current totals:2,205 functions/173,792B. PAL40.89%/21.64%,
USA40.94%/21.69%, JPN40.93%/21.68%. Full C/C++, understood data, ARM9i and
secure-area reconstruction remain unfinished; the full semantic gate must fail.
Focused/strict ARM9 checks pass6/6 per region; strict data207/207.
Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with native ARM7/ARM7i linking. All 2,489 final tracked files agree after document synchronization; computational inputs and existing claim fields remain unchanged through testing. All 21 isolated ARM9/data links pass. Native ownership, source-audit, data-boundary and pointer regressions pass; final authoritative audits and regenerated models agree.

Evidence: `build/integration-next31/installed-proofs/`, native-installed-pins.json,
installed-native-links.json and the frozen class-next40/41, arm7-native-next6,
arm7i-native-next2 and data-next39/combined3839 packages. The independent ARM7
review pins439 unique original/frozen inputs. Original installed data proof
passed before native fingerprint changes; its exact adapter permits only two
ARM7/ARM7i generated-source hash replacements, retaining every original
consumer/model/object/registry assertion. See[data batch24](SEMANTIC_DATA_BATCH24.md).
