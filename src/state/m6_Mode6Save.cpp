// Main mode 6 (the save / story-progress mode) — the two leaf helpers at the tail of its
// sub-state table. MainMode06 itself (0x02055170) is the trampoline in m_MainMode.cpp; the
// sub-state handlers it dispatches to live at 0x02055194..0x020562EC and are not carved yet.
//
// The mode's state block lives at 0x0212C7D0 (the save file header) and the per-slot record
// stride is 0x94 (see decomp/0x020539a4_0x0205614c.c for the Ghidra view of the neighbours).
//
// rom: 0x0205610c Mode6_ByteAt
// rom: 0x0205611c func_0205611c
// rom: 0x02056120 Save_Sum16
#include "state.h"

// 0x02171D01: four bytes per slot, indexed by the caller's slot number.
extern "C" u8 g_mode6Slots[];  // 0x02171D01

// One byte out of the mode-6 per-slot table. The ROM forms the address as
// `ldrb r0,[r1, r0, lsl #2]` off a single 32-bit literal, so the table is a `u8[]` walked
// with a scaled index rather than a struct pointer.
extern "C" u8 Mode6_ByteAt(u32 slot) {  // 0x0205610C
    return g_mode6Slots[slot * 4];
}

// rom: 0x0205611c func_0205611c
extern "C" void func_0205611c(void) {}

// The save-file checksum: XOR every 16-bit word with the *remaining* byte count, accumulate,
// and fold the result down to 16 bits. Note the running counter is the length itself, not the
// offset — that is what makes each word's contribution depend on its position.
extern "C" u32 Save_Sum16(u16* p, u32 n) {  // 0x02056120
    u32 sum = 0;
    for (; n != 0; n -= 2) {
        sum += (*p ^ n);
        p++;
    }
    return sum & 0xffff;
}
