# Typed initialized-data batch23

Five native C owners replace36 raw bytes per region, all36 reviewed.

| Owner | Bytes | Original producer/consumer meaning |
|---|---:|---|
| Actor split offsets |16| Eight signed-byte coordinate pairs selected over0..7; added to related signed halfwords with target halfword wrap. |
| Ent26B tick reloads |4| Rand32&3 selects30/45/60/90; original byte decrement/zero transitions. |
| Ent26B roll reloads |4| Rand32&3 selects30/45/60/75; original byte countdown. |
| Node restart-event counts |4| Rand32&3 selects3/4/4/5; gated restart events decrement and reroll. |
| Node countdown reloads |8| Rand32&3 selects unsigned halfwords360/480/600/720. |

Countdowns describe invocation/event counts; fixed frame timing is unproven.
Actor offsets have no coordinate-unit or unrelated global-state claim. Original
coordinate-store wrap is exhausted across all65,536 halfword values. Byte zero
wraps255 and halfword zero wraps65535. The four-bytecffb0..cffb4 gap stays raw.

Three contiguous partitions produce11 exact native/raw owners: all33 complete
regional objects match, and154 unrelated generator owners remain identical.
No new symbols/aliases/boundaries, padding credit or model relocation changes.
All33 archived baseline pins and110 frozen original evidence files remain exact.
The installed adapter retains every original consumer, selector, pointer inventory,
width and complete-object assertion; it pins the reviewed Make change and permits
only two exact ARM7/ARM7i generated-source fingerprint substitutions.

Strict claims pass201/201, comparing35,931B and crediting31,479 claim bytes
per region. Total reviewed ARM9 initialized data is33,547B (8.67% PAL/USA,
8.66% JPN).96 native owners hold38,367B with4,820B unclear;69 raw owners hold
348,737B PAL/USA or348,901B JPN. Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with native ARM7/ARM7i linking. All 2,480 final tracked files agree after document synchronization; computational inputs and existing claim fields remain unchanged through testing. All 39 isolated ARM9/data links pass. Native ownership, source-audit, data-boundary and pointer regressions pass; final authoritative audits and regenerated models agree.
Run `python3 build/integration-next30/installed-data-native-adapter.py`.
