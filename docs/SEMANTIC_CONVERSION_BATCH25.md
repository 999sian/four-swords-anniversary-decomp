# Native conversion batch25

25 functions /3,044 bytes per region become matching C/C++:9 ARM9/1,532B,
8 ARM7/1,228B and8 ARM7i/284B. Five native data owners add36 reviewed bytes.

ARM9 list/parser and coordinate-follow methods retain original references,
metadata, allocated data and untouched owner functions. Installed proofs cover
69 functions per region, preserving60 unchanged functions.44 layout/type
assertions establish the ABI; the104-byte list-item stride and Configure return
value preserve the existing parser consumer. No aliases or data storage are added.

ARM7 gains seven sound-track/channel methods plus SND_ReadInstData. Original
callers and SDK field layouts prove the ABI. Complete reader extent is328B:
the prior292B annotation omitted36 instructions, including the late unlock.
TrackUpdateChannel/SND_Shutdown add12 literal-pool bytes. Current ARM7 coverage
is44/945 functions (4.66%) and3,464/131,936 function bytes (2.63%); the union
expands original131,832B by104B total. No native object allocates data.

ARM7i gains eight directly called leaf operations, with399 original direct
callers and24 complete unmasked regional function proofs. Its names describe
observed operations without asserting original SDK identities. Two halfword
copies use CodeWarrior2.0/sp2; six other functions use dsi/1.2p1.84B lie in
block0 and200B in block1, without external references or allocated data.
The shared ARM7/ARM7i backend validates sole native symbols, runtime addresses,
all segment extents, native source hashes and all concatenated image bytes.
ARM7 retains its original02380000 entry. ARM7i ELF entry0 comes from mwld's
empty-main option; TWL1d4 is a device-list pointer, not an execution entry.
The complete300,816B ARM7i image matches in all regions.284B (0.0944%) is
native code; full function inventory remains unknown, and raw gaps/data receive
no credit. The separate source audit prevents names in one processor inventory
from supplying another's extents. Its full-semantic exit status is boolean,
with a regression for256 remaining bytes that previously wrapped to success.

ARM9 native totals are2,199 functions/172,224B: PAL40.78%/21.45%,
USA40.83%/21.49%, JPN40.82%/21.48%. Full native reconstruction remains unfinished.
Focused/strict ARM9 checks pass9/9 per region, strict data201/201 and isolated
ARM9/data links39/39 across13 owners. Installed six ARM7/ARM7i complete images
and autoload slices match. Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with native ARM7/ARM7i linking. All 2,480 final tracked files agree after document synchronization; computational inputs and existing claim fields remain unchanged through testing. All 39 isolated ARM9/data links pass. Native ownership, source-audit, data-boundary and pointer regressions pass; final authoritative audits and regenerated models agree.

Evidence: `build/integration-next30/installed-proofs/`, installed-native-links.json,
class-next38/39, arm7-native-next4/5, arm7i-native-next1/selected and
arm7i-link-next1. All253 delivery hashes and102 original input guards were
verified before installation. Data proof retains frozen consumer and full-object
assertions; its exact adapter permits only the reviewed Make hash and two
ARM7/ARM7i generated fingerprint replacements. See[data batch23](SEMANTIC_DATA_BATCH23.md).
