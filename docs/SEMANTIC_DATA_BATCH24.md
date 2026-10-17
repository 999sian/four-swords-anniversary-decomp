# Typed initialized-data batch24

Two native C arrays replace48 raw bytes per region, all48 reviewed.

| Owner | Bytes | Original meaning |
|---|---:|---|
| Ent random direction offsets |16| Signed offsets selected by Rand32&3 when flag zero, &15 otherwise; added to an inherited five-bit direction, masked&31 and stored. |
| Packed bit-run masks |32| Eight unsigned words1,3,7,15,31,63,127,255; descriptor upper3 low-byte bits select length1..8 and lower5 select start0..31. |

The direction flag XOR1 toggles bit0 only; universal alternation is unproven.
The original ARM veneer/Thumb coordinate quantizer and all40 helper indices
are preserved, with outputs0..31.131,072 flag/base/RNG combinations per region
exhaust all16 data bytes. No degrees/radians or random uniformity is asserted.

Pad_BitMask unconditionally copies all32 table bytes before selection. Original
32-bit LSL discards overflow; descriptor0xff returns0x80000000. All256 low-byte
classes are exhausted, with exact original AND masks proving upper24 input
bits irrelevant. No palette or gameplay-enum interpretation is claimed.

One original raw owner becomes prefix/native/middle/native/tail. All15 complete
regional objects match and164 unaffected generator sources/bounds/counts remain
identical. No new symbols/aliases/boundaries, model relocation changes or padding
credit. All31 archived baseline pins and1139 original evidence pins remain exact;
the frozen combined package has69 review pins. Original installed proof passed
before native generator fingerprints changed. Its separate adapter permits only
two exact ARM7/ARM7i generated-source hash replacements; Make is unchanged.

Strict claims pass207/207, comparing35,979B and crediting31,527 claim bytes
per region. Total reviewed ARM9 initialized data is33,595B (8.68% PAL/USA,
8.67% JPN).98 native owners hold38,415B with4,820B unclear;71 raw owners hold
348,689B PAL/USA or348,853B JPN. Main and fresh tracked-copy CI each pass **19/19**, including exact PAL/USA/JPN complete ROM rebuilds with native ARM7/ARM7i linking. All 2,489 final tracked files agree after document synchronization; computational inputs and existing claim fields remain unchanged through testing. All 21 isolated ARM9/data links pass. Native ownership, source-audit, data-boundary and pointer regressions pass; final authoritative audits and regenerated models agree.
Run `python3 build/integration-next31/installed-data-native-adapter.py`.
