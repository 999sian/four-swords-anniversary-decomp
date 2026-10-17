# Semantic initialized data: actor phase steps, collision probes and drop kinds

Three C owners replace 28 initialized bytes with consumer-derived data:
`src/data/actor_phase_y_steps.c` owns 4 bytes,
`src/data/actor_direction_hit_probes.c` owns 16 bytes, and
`src/data/actor_drop_spawn_selectors.c` owns 8 bytes. Fresh verification in
`build/data-next22/` compares every byte of their complete native `.data`
sections against PAL, USA and JPN. The strict claim verifier passes all15 installed claims for the three new
actor owners and existing scroll/bob owners. Those claims compare and credit56
bytes per region; no opaque bytes are credited.

## Consumer domains

`Ent_Update` decrements the actor timer byte, narrows it back to a byte, masks
with3, reads a signed table byte and adds it to the signed Y-coordinate halfword
at actor+0x36. The four phases are decrease, increase, increase, decrease.
The mask proves the whole four-entry domain without assumptions about timer
producers. The source uses named signed-step constants.

`Ent_Aim` masks its direction result with0x18, writes actor+0x2b and immediately
calls `Ent_TestHit`. The hit consumer shifts the flags right by1, yielding row
byte offsets0,4,8,12. Each row contains two signed XY collision probes. Their
coordinates are added to the actor's signed coordinate halfwords, passed to the
collision query and used to select quadrant bits. All16 bytes have a proved
producer and consumer domain. The four-byte struct has a compile-time size
check. No pixel or fixed-point unit convention is inferred.

All original modeled direct callers of `Ent_TestHit` were inventoried in every
region: the one direct caller is this immediately masked `Ent_Aim` path.
This is a proof of the modeled call path; it makes no claim about corrupted
actor state or an unmodeled external writer.

## Additional drop-kind owner

`src/data/actor_drop_spawn_selectors.c` is an installed, independently verified
8-byte owner, with proof artifacts under `build/data-next22/`. `Ent_Drop` makes
two independent random selections, each explicitly masked with7. Both byte
loads use the same original literal pointer. Their unsigned values become the
second argument to `F_02076858`; the allocator saves that argument into the
allocated actor's kind byte at+0x0a. The source preserves the eight weighted
entries: kind2 appears five times, kind3 twice and kind6 once. No unproved
human-readable actor names are assigned to those numeric kinds.

The count8 follows the consumer masks, not the following label. All modeled
incoming references were inventoried; the one shared table literal is at
0202d188 in all regions. There are no outgoing pointer relocations, interior
labels, new symbols or required aliases. All three complete native `.data`
sections match. The installed source, model boundary and ledger entry are
also checked by the coordinated integration proofs.

| Owner | PAL range | USA range | JPN range | Understood bytes |
|---|---|---|---|---:|
| Actor phase steps |020cfd50..020cfd54|020cfd30..020cfd34|020cfd6c..020cfd70|4|
| Direction hit probes |020cfdfc..020cfe0c|020cfddc..020cfdec|020cfe18..020cfe28|16|
| Drop kinds |020cfe48..020cfe50|020cfe28..020cfe30|020cfe64..020cfe6c|8|

## Existing scene scroll targets

The existing12-byte `data_020f29e4` in `src/regions/s05_b5.cpp` is now declared
as three `SceneScrollTarget` records with signed halfword fields `x` and `y`.
`Scene_SpawnRow` passes the explicit record addresses0,+4,+8 to
`Scroll_SetTarget` for its three row actors. The setter copies both halfwords
into target-coordinate fields+0x7c/+0x7e. `Scroll_Update` reads them as signed
halfwords and eventually writes the actor's X/Y fields+0x32/+0x36. This proves
the negative X value-20 as well as the other five coordinates. The complete
three-record domain follows these explicit calls; there is no inferred index
bound and no padding.

All three original labels and incoming references remain intact. A compile-time
record-size check preserves four-byte records and alignment2. Full native object
bytes before and after the definition change are identical in all three regions,
including every function and relocation in each object. This explains12 existing
native bytes without growing native ownership or changing a model boundary.
The frozen original source is kept under `build/data-next22/scroll/baseline/`;
its hash agrees with the pin taken before the source edit.

## Existing vertical bob phases

The first16 bytes in `src/regions/s08_c02.cpp`, symbol `data_0211565c`, now use
signed phase bytes rather than four packed unsigned words. The sole modeled
consumer `Ms_Place` masks the timer byte with15, loads a signed offset, adds its
stored base Y byte and writes the actor's Y-coordinate halfword. The phase
advances only when the frame-counter low five bits are zero. The complete
sixteen-byte domain follows the explicit mask; positive and negative offsets
form the original bob cycle0,1,2,3,3,2,1,0,0,-1,-2,-3,-3,-2,-1,0.

A union's unused word member preserves original alignment4; the sixteen-byte
signed member provides the interpretation of every byte. There is no padding
or extra storage. All original incoming references and labels are preserved,
and all three complete native objects are byte-identical before and after the
change. The aggregate200-byte initialized payload still matches the regional
ROMs; the compiler emits separate16-byte and184-byte `.data` sections.
The prior184-byte placement claim remains separate. This change explains16
existing native bytes with no ownership growth or model edits.

## Reproduction and scope

Run from the checkout root:

```sh
python3 build/data-next22/check_actor_data.py
python3 build/data-next22/check_scroll_targets.py
python3 build/data-next22/check_bob_phases.py
python3 tools/verify_data.py --claims build/data-next22/installed-claims.tsv --json
```

The first command checks native symbol sizes, complete section extents,
section alignment1, zero outgoing relocations, original incoming reference
sets and explicit consumer instructions in all three original regional ROMs.
It also exhausts the byte-sized phase and direction producer domains. Its9
complete section comparisons cover28 distinct bytes per region, all understood
and zero opaque. Original linked model boundaries remain four-byte aligned.

Evidence: `consumer-proof.json`, `object-checks.json`, `source-pins.json`,
`strict-actor-claims.json`, `candidate.json`, `ownership-edits.tsv`,
`summary.json` and `proof.log` in `build/data-next22/`. The earlier next21
proof is retained. Additional scroll evidence is `scroll-object-checks.json`,
`scroll-consumer-proof.json`, `scroll-source-pins.json` and `scroll-proof.log`.
Together the three new owners contribute28 native/understood bytes, and the
existing scroll and bob owners add28 understood bytes:56 newly understood
bytes, with zero new opaque bytes. Additional bob evidence is
`bob-object-checks.json`, `bob-consumer-proof.json`, `bob-source-pins.json` and
`bob-proof.log`. The final coordinated 51 isolated links are exact, covering
all 17 changed/new owners in every region, including the three new data owners,
all four raw residuals and the scroll/bob owners; results are in
`build/integration-next22/final-isolated-results.json`. The whole-ledger data
verifier passes 126/126 claims, comparing 29,416 bytes and crediting 29,404
understood bytes per region; results are in
`build/integration-next22/data-claims-final.json`. Complete source links and ROM
rebuilds pass in PAL, USA and JPN: main and fresh tracked-copy CI each pass
17/17, with both data-pointer regressions passing. The fresh copy regenerates
ignored assets, all 2,412 final tracked inputs agree, and final authoritative
audits agree. This establishes integration equality without crediting the
remaining generated/opaque data as understood.

The adjacent movement-vector table remains withheld: the local consumer does
not bound its direction index, and a full actor state/producer proof has not
been established here. The12-byte `g_tab_0f2630` timer>>1 domain also remains
withheld until all relevant timer producers establish a maximum23. Their
apparent element types alone receive no additional understood-byte credit.
