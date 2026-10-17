# Typed initialized-data batch 20

Three complete native C owners replace exactly 96 raw initialized bytes per
region, with all 96 supported by original consumer review.

| Owner | Reviewed bytes | Original consumer evidence |
|---|---:|---|
| Static-constructor list | 52 | Startup reads 12 callback pointers and the null terminator, invoking entries through BLX. |
| ExpHeap allocator callbacks | 8 | Initializer publishes the record; allocation/free wrappers dispatch the function pointers at offsets 0 and 4. |
| Screen3 animation selectors and positions | 36 | Entry copies four selector bytes; update reads three pixel-coordinate pairs and a signed Q12 transition pair. |

The constructor-list end is PAL 0x020df5a0, USA 0x020df580 and JPN 0x020df648.
PAL's following mount-string label coincides with this end; JPN's string remains
at 0x020df660. The 24 intervening JPN zero bytes stay in the raw tail and receive
no credit. Named ownership roles preserve both meanings independently without
moving an original symbol or runtime reference. The new inert end markers
`data_020df5a0` and `data_020df034` have no incoming modeled reference or aligned
ROM pointer in any region. Four aliases retain the original Screen3 interior
labels at offsets +4, +12, +20 and +28 of its single 36-byte record.

Two previous raw owners are partitioned into three and five contiguous spans.
The shared Screen3/constructor owner retains a raw prefix, both exact native
records, the raw interval between them and the final raw tail. The allocator
carve keeps the following unreviewed callback pair raw. Every original symbol
line, relocation file, prior alias and unrelated ownership interval is retained.
All 139 unrelated initialized-owner generator outputs, bounds and counts agree.

All 24 complete regional native/raw objects equal their original ROM sections,
with all 12 constructor references and both allocator references resolved against
actual models. The Screen3 object has no relocations. Reviewed offsets cover
every native byte, including the constructor terminator; assembler end padding
receives no credit. The odd raw prefix uses the checked section-size-only
normalization introduced in batch21. Original consumer instruction assertions
and complete ROM hashes remain unchanged. Five SDK aliases name existing BSS
views and add no initialized storage or meaning credit.

Installed read-only proof: `python3 build/data-next30/installed/verify_installed.py`.
Eighteen generator/boundary regression tests and 41 mixed-BSS checks pass.
Strict data claims pass 168/168, comparing 35,415 bytes and crediting 30,963
reviewed claim bytes per region. All 45 changed-owner regional links pass.
Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,443 final tracked files agree; computational inputs and existing function claim fields remain unchanged since testing. Eighteen generator/boundary regressions and the data-pointer regressions pass in both copies, and final authoritative audits agree. All 45 isolated links cover the 15 changed/new owners in every region.

Initialized ownership now has 85 tracked C/C++ owners (37,851 bytes) and 62
generated ADS owners (349,253 bytes PAL/USA, 349,417 JPN). The reviewed lower
bound is 33,031 bytes, approximately 8.53% in all regions. The existing 4,820
unclear native bytes remain uncredited. Full understood data is incomplete.
