# Typed initialized-data batch 19

One native C owner replaces exactly 51 generated animation-sequence selector
bytes per region. All 51 receive consumer-reviewed meaning credit. The original
copy reads 25 byte pairs and one final byte; the subsequent loop visits all
indices 0..50. Each byte becomes the runtime sequence selector at offset +0x48
and is passed to `NNSi_G2dGetAnimSequenceByIdx` before animation initialization.
JPN preserves selector 35 at index 35; PAL and USA preserve selector 36 there.

The following zero byte is outside both producer and consumer extents. It
remains in the raw tail and receives no native or semantic credit. The new
inert boundary `data_020de997` is PAL 0x020de997, USA 0x020de977 and JPN
0x020de9b3. Original modeled references and a complete aligned-ROM pointer
scan find no incoming pointer to this boundary.

Three spans per region retain the original raw prefix, own the exact 51-byte
native array, and retain the raw tail. The source compiles as a complete
51-byte initialized object in every region. All bytes, incoming references,
original consumer/source hashes and exact reviewed offsets are checked.
Existing symbols, relocation files and original alias values are preserved;
the independent code conversions add only two existing-BSS aliases.

The raw tail begins at a byte boundary. `gen_data_unit.py` preserves
leading/trailing bytes and absolute aligned pointer words. The assembler adds
three zero end-padding bytes to the 1,901-byte tail; the Make recipe removes
only this checked implicit padding by changing the ELF `.data` section size.
It requires modeled data-only ownership, exact word-rounded size, at most
three zero bytes, and no symbol or relocation touching the discarded bytes.
Payload, symbols, relocations and all other file bytes remain unchanged.
Existing aligned generated owners retain their output. Ten regression tests
and isolated real regional links verify this path. Baseline linker scripts
now also respect each owner's individual section alignment in PAL, USA and
JPN; the previous PAL global four-byte alignment padded the new raw tail.
The generated-source registry changes only the shortened prefix and new tail.

A separate 52-byte static-constructor list proposal is withheld. Its PAL end
shares an address with the mount string, while JPN has 24 raw bytes between
the list and string. The current address-based regional port cannot express
both exact ends independently. No constructor-list source, boundary or new
meaning credit is installed; immutable evidence remains in
`build/data-next26/extra/PORT_BOUNDARY_BLOCKED.md`.

Whole-ledger data claims pass 159/159, comparing 35,319 bytes and crediting
30,867 reviewed claim bytes per region. Main and fresh tracked-copy CI each pass **17/17**, including exact PAL/USA/JPN source links and complete ROM rebuilds. All 2,436 final tracked files agree; build inputs and function claim fields remain unchanged since testing. Data-pointer and raw-generator regressions pass in both copies, and final authoritative audits agree. Twenty-one isolated links cover all seven changed/new owners in all regions.
Installed proof is reproducible with `python3 build/data-next26/verify_installed.py`.

Initialized ownership has 82 tracked C/C++ owners (37,755 bytes) and 59
generated ADS owners (349,349 bytes PAL/USA, 349,513 JPN). The reviewed lower
bound is 32,935 bytes; 4,820 native bytes remain uncredited. Full understood
data reconstruction remains incomplete.
