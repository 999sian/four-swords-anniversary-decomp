// MainMode05 (0x0207852C) re-spelled so mwcc emits the ROM's prologue: SIX callee-saved
// registers and NO stack frame, with the 4-byte buffer living in the callee-save area.
// Docs: CODen.md 13j (too-narrow prologue) and 13s2 (the un-bind lever).  PrologueNarrow.
//
// MEASURED (dsi/1.2p1, pinned flags, via tools/codegen_matrix.py and a compile of
// src/state/m_MainMode.cpp with this body spliced in - both give identical bytes):
//     before:  272 bytes, push {r3,r4,r5,r6,r7,r8,lr} + sub sp,#4
//     after:   268 bytes, push {r3,r4,r5,r6,r7,lr}, no stack frame
// Residue, counted with NOTHING masked (i*4 == i*4 byte comparison, no relocation
// masking at all): 29 of 61 code words identical.
// CAVEAT on the "before" line: it was measured against a snapshot of src/state/ taken
// earlier in the session, and that shape no longer produces a frame in the current TU
// (rebuilt: 260 B, frameless).  The before/after pair therefore spans two translation units
// and is NOT a controlled measurement.  The "after" line is current and independently
// confirmed - the 268 is dsd's own 0x10c, and the gate returns VERIFIED 0/1 on it.
//
// IMPORTANT - this does NOT reproduce the ROM's bytes.  Measured with
// `arm-none-eabi-objdump -r -j .text` (the pool words are unresolved relocations and
// read as zero; the relocation RECORDS name the symbol, so no link is needed):
//     obj  f4 g_mode500  f8 g_tab16728  fc g_0212C9A8
//          100 g_0212C7C8  104 g_020DC668  108 g_02171E1C
//     rom  f4 0212c500    f8 02116728    fc 0212c9a8
//          100 0212c7c8    104 02171e1c   108 020dc668
// Slots 0-3 are identical; g_020DC668 and g_02171E1C are transposed.  Slot geometry is
// the same on both sides - six consecutive R_ARM_ABS32, no gaps - and there are no
// R_ARM_PC24 entries here at all, because the only call is `blx r0` (register form).
// verify_matches masks pool words, so the acceptance gate cannot see this; only
// `make verify` can, and it is not applicable to this file (not a carved delinks unit).
// The transposition survives 15 source orderings including putting the whole arr/q
// computation before the buffer fill, so it tracks the same address-load batching that
// produces the 29/61 code residue rather than being an independent lever.
// NOT a MATCH claim.
//
// The two changes that matter, both in the direction "do not name a value the ROM
// re-derives":
//   1. the state block's address is written out at each of its three reads instead of
//      being bound to `u8* st` - a bound local is cached in one callee-saved register
//      that then lives from the mode test to the last case (this is the extra push);
//   2. the address literal is re-materialised inside the `lsrls` arm and again for the
//      body, which is what puts the `n == 2` arm's reload back and recovers 4 bytes.
//
// WHY, in the form that predicts rather than explains (probes: /tmp/pn/repro2.cpp, repro4.cpp):
// a callee-saved register is spent on a value whose live range CROSSES A CALL, and mwcc
// keeps a value across a call only when re-deriving it would need a register that is not
// otherwise live.  Re-deriving from a value already in a register is one instruction and
// free, so the register ends up spent on the OPERAND - the load result - not on the value
// derived from it.  Use count is irrelevant: three uses of a load taken after the calls
// cost nothing, and one use of a load taken before them costs two registers.
// Hence: prologue too wide -> find the value that spans a call and make the source
// re-derive it.  Prologue too narrow -> the ROM is keeping an operand your build
// re-loads, or keeping a derived value whose operand the ROM holds in a caller-saved reg.
//
// OWNERSHIP: MainMode05 is claimed by src/state/m_MainMode.cpp (docs/decomp/state_mainmode.tsv).
// This file is the EVIDENCE for the spelling, not a second claim - do not carve it twice.
// The owner should apply the body below to src/state/m_MainMode.cpp; it produces identical
// bytes there, so the result is not TU-local.
//
// STOPPING RULE (Slice11): if removing the named local leaves the prologue set unchanged,
// the register set was already decided and you are in the register-choice bucket (13cc),
// not here.  One compile decides it.
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" u8 g_mode500;                     // 0x0212C500
extern "C" u8 g_0212C9A8[];                  // 0x0212C9A8
extern "C" u8 g_0212C7C8;                    // 0x0212C7C8
extern "C" u32 g_02171E1C;                   // 0x02171E1C
extern "C" u8 g_020DC668[];                  // 0x020DC668
extern "C" void (*g_tab16728[])();          // 0x02116728

struct Bf2 {  // 16 x 2-bit selector fields packed in one word
    u32 f00:2, f01:2, f02:2, f03:2, f04:2, f05:2, f06:2, f07:2;
    u32 f08:2, f09:2, f10:2, f11:2, f12:2, f13:2, f14:2, f15:2;
};

// The function is deliberately NOT called `MainMode05`.  This file is in no delinks unit and
// in no LCF, so nothing links it today - but every band's build copies all of src/regions/,
// and a link-visible `MainMode05` here would collide with the real one in
// src/state/m_MainMode.cpp or with a `_dsd_gap@*.o` filler at 0x0207852C.  A unique prefix
// removes the class without giving up external linkage, which `static` would (it hides the
// symbol from `elf_func`, and the point of this file is to stay measurable).
void pn_MainMode05(void) {        // 0x0207852C
    g_tab16728[g_mode500]();
    if (g_mode500 >= 6 && g_mode500 <= 8) *(u32*)(g_0212C9A8 + 0x3c) = 1;

    int n = g_0212C7C8 - 2;
    if (n < 0) n = 0;
    u32 base = g_02171E1C;

    u8 buf[4];
    buf[0] = g_020DC668[0]; buf[1] = g_020DC668[1];
    buf[2] = g_020DC668[2]; buf[3] = g_020DC668[3];

    u32* arr = (u32*)(base + *(u32*)(base + 0x1a8));
    u8* q = (u8*)(base + arr[n + 0x34]);

    // The state block's address is re-derived at each use on purpose: binding it to a
    // local makes mwcc keep one copy live from the mode test to the last case, which
    // costs a callee-saved register AND a 4-byte stack frame the ROM does not have.
    q[20] = buf[((Bf2*)(g_0212C9A8 + 0xd0))->f00] | 0x80;
    if (n == 1) q[45] = buf[((Bf2*)(g_0212C9A8 + 0x104))->f00] | 0x80;
    if (n == 2) {
        q[45] = buf[((Bf2*)(g_0212C9A8 + 0x104))->f00] | 0x80;
        q[50] = buf[((Bf2*)(g_0212C9A8 + 0x138))->f00] | 0x80;
    }
}
