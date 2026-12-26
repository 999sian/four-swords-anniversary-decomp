// Slice 13 - the WM / wifi state machine at 0x02090C88-0x02093A68.
//
// dsd/arm9/delinks.txt carves this file as 0x02090E80-0x02090ECC: Cls_0211b0cc_dt1 and
// Game_MgrCheck, exported under those C names.  The block's other verified bodies live in
// w7_s13_wifi_x.cpp.
//
// WHAT THE BLOCK IS
// -----------------
// One object - the WM singleton, passed in r0 - with a small state machine hung off two
// fields: 0x1CC4 (`st`) and 0x1CD8 (the sub-state).  Almost every entry point opens by saving
// and clearing the IWRAM half-word at 0x04000208 (IME) and closes by putting it back,
// through an 8-byte scoped guard { vptr, saved }.  The guard's vtable is at 0x0211B0CC and
// the value stored in `vptr` is its address point, 0x0211B0D4.
//
// The offsets in `WmSub` are the disassembly's own, i.e. already biased by the +0x1000 the
// code adds to `this`.  Keeping that +0x1000 inside the type is what makes `w->sub.fCC4`
// compile to `add r0,r0,#0x1000` + `ldr r1,[r0,#0xcc4]` instead of one folded `ldr`.
//
// THREE SPELLING LEVERS, all measured rather than guessed
// --------------------------------------------------------
//  * `IME` is addressed as an ABSOLUTE, not through an extern symbol.  With a symbol mwcc
//    materialises the address first and hands it r1, which pushes the vtable pointer into r2;
//    with the absolute it is the other way round, which is what the ROM has.  Identical
//    instruction stream either way, different registers.
//  * `IME` is VOLATILE, and every exit path carries a `ldrh` whose result is dead.  mwcc
//    keeps a volatile read that C would otherwise delete, and that read is a whole
//    instruction in the ROM.  `u16 t = IME;` with `t` unused is the cheapest way to ask for
//    it, and it is what turns a five-instruction epilogue into the ROM's six.
//  * `Cls_0211b0cc_dt1` RETURNS its argument.  Not cosmetic: it keeps r0 live to the end,
//    which is what forces the field load into r1 instead of back into r0.
//
// The row table is reached through an explicit cast rather than a member, because it sits
// at +0xD04 and would otherwise overlap the +0x1000 block: `ROWS(w)[i]` is
// `((Row*)((u8*)w + 0xD04))[i]`, and naming it that way is also what makes mwcc fold the
// base and the field offset into one immediate, which is what the ROM does.

#include "../region.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define IME (*(volatile u16*)0x04000208)
#define GUARD_VT ((void**)REGW(0x0211B0D4, 0x0211B0B4, 0x0211B194))

struct WmSub {
    u8  pad000[0xC5C];
    s32 tbl[4];       // +0xC5C  4-byte-stride table, indexed by a parameter
    u8  padC6C[0x30];
    s32 fC9C;         // +0xC9C
    u8  padCA0[4];
    s32 fCA4;         // +0xCA4
    s32 fCA8;         // +0xCA8
    s32 fCAC;         // +0xCAC
    s32 fCB0;         // +0xCB0
    s32 fCB4;         // +0xCB4
    u8  fCB8;         // +0xCB8
    u8  fCB9;         // +0xCB9
    u8  padCBA[2];
    s32 fCBC;         // +0xCBC
    s32 fCC0;         // +0xCC0
    s32 fCC4;         // +0xCC4  the state
    s32 fCC8;         // +0xCC8
    u8  fCCC;         // +0xCCC
    u8  padCCD[7];
    s32 fCD4;         // +0xCD4
    s32 fCD8;         // +0xCD8  the sub-state the small helpers switch on
    u8  fCDC;         // +0xCDC
    u8  fCDD;         // +0xCDD
    u8  padCDE[2];
    u16 fCE0;         // +0xCE0
    u8  padCE2[2];
    s32 fCE4;         // +0xCE4
};

// 0xD0-stride record, based at this+0xD04.  Only +0xC4 and +0xC8 are read in this block.
// Two 16-entry tables hang off the object, reached through two different bases.  The code
// spells them `this + 0x104 + 0xC00` (0xD0 stride) and `this + 0x204 + 0x1800` (0x28
// stride); mwcc keeps the two `add`s separate only when the source keeps the two offsets
// separate, so the macros do.  Only +0xC4 and +0xC8 of the 0xD0 record are read here.
struct Row {
    u8 pad00[0xC4];
    u8  fC4;
    u8  padC5[3];
    s32 fC8;
    u8  padCC[4];
};
struct Row28 { u8 b[0x28]; };

struct Wm {
    u8 pad000[0x104];
    u8 f104[0x100];  // +0x104, the 4-byte-stride slot table's first entry
    u8 f204[0xDFC];  // +0x204, the 0x1800-sized block both row tables sit in
    WmSub sub;       // +0x1000
};
#define ROWS_D0(w) ((Row*)((u8*)(w) + 0x104 + 0xC00))
#define ROWS_28(w) ((Row28*)((u8*)(w) + 0x204 + 0x1800))

// mwcc inserts padding a struct's real layout does not have (docs/CODegen.md 13l and the
// three recorded instances), and a wrong displacement is invisible at the claim gate - it
// only shows up as a near-miss.  So assert the offsets rather than trust them.
//
// The form matters and I got it wrong twice.  Both findings are measurements on this file.
//
//  1. `typedef char a[OFF(f) - n + 1]` is only a ONE-SIDED check.  A field landing ABOVE the
//     asserted offset gives a negative bound and the build fails; a field landing BELOW gives
//     a small positive bound, which is a perfectly legal array, and the assertion passes
//     SILENTLY.  Measured: moving fCD4's assertion from 0xCD4 to 0xCD0 compiled clean and all
//     thirteen functions still built.
//  2. The `enum { chk = 1 / (OFF(f) == n) }` form is two-sided but VACUOUS here.  mwcc
//     dsi/1.2p1 drops unreferenced enumerators, and the `static int` sum meant to keep them
//     alive is itself an unused static, dropped along with its initialiser.  Measured: with
//     that form, asserting fCD4 at 0xCD0 AND at 0xCD8 both compiled clean - a probe that
//     cannot fail, which is the most dangerous shape a check can have.
//
// What is left is the array bound again - which (1) proved mwcc does evaluate, since a
// negative bound failed the build - carrying an equality, so it fires in BOTH directions and
// cannot be dropped: a declaration's array bound must be a constant expression whether or not
// the declaration is ever used.  `(long)` rather than a `(char*)` pointer difference, which is
// reported compiler-sensitive.
//
// Controls run against THIS form, all three of which must fail the build and do:
//   fCD4 asserted at 0xCD0 (below the real 0xCD4)  -> illegal constant expression
//   fCD4 asserted at 0xCD8 (above)                 -> illegal constant expression
//   fCD4 asserted at 0x0000 (far)                  -> illegal constant expression
//   all eight correct                              -> builds, gate VERIFIED 4/4
// A guard that has never been seen to fail is not a guard; these are the reason the numbers
// above can be read as measurements rather than as arithmetic on paper.
//
// The struct SIZES are measured too, not asserted, by returning sizeof from a probe TU:
// WmSub 0xCE8, Wm 0x1CE8, Row 0xD0, Row28 0x28.  WmSub's last member is a 4-byte s32 at
// +0xCE4, so its tail is already aligned and there is no hidden pad - unlike the 0x81->0x84
// case, where the last member was a u8.  Nothing in this unit allocates any of these types
// (no sizeof, no new, no malloc anywhere in the file), so a tail discrepancy could not reach
// the codegen even if one existed.  For the four MATCH rows the instrument of record is the
// byte equality, not this probe; the probe covers the offsets a NEAR row cannot reach.
#define ASSERT_OFF(T, f, off) \
    typedef char assert_##f[((int)(long)&((T*)0)->f == (off)) ? 1 : -1]
// Every field this unit actually TOUCHES is asserted, not just the ones that happened to
// fail first.  Asserting only part of the set is how the s05_obj.h labels went wrong twice:
// a `pad` byte in the run already occupies the nominal offset, so the named field lands one
// byte later and the comment disagrees with the ROM while the struct stays self-consistent.
// The two `Row` asserts pin the record layout, which this unit reaches by base pointer only.
ASSERT_OFF(WmSub, tbl, 0xC5C);
ASSERT_OFF(WmSub, fC9C, 0xC9C);
ASSERT_OFF(WmSub, fCA8, 0xCA8);
ASSERT_OFF(WmSub, fCAC, 0xCAC);
ASSERT_OFF(WmSub, fCB0, 0xCB0);
ASSERT_OFF(WmSub, fCB4, 0xCB4);
ASSERT_OFF(WmSub, fCB9, 0xCB9);
ASSERT_OFF(WmSub, fCC4, 0xCC4);
ASSERT_OFF(WmSub, fCD4, 0xCD4);
ASSERT_OFF(WmSub, fCD8, 0xCD8);
ASSERT_OFF(WmSub, fCDC, 0xCDC);
ASSERT_OFF(WmSub, fCE0, 0xCE0);
ASSERT_OFF(Wm, sub, 0x1000);
ASSERT_OFF(Row, fC4, 0xC4);
ASSERT_OFF(Row, fC8, 0xC8);

// rom: 0x02090e80 Cls_0211b0cc_dt1
extern void (* const data_0211b0d4[2])();
extern "C" u32* Cls_0211b0cc_dt1(u32* p) {
    p[0] = (u32)data_0211b0d4;

    u16 t = IME;                  // the dead volatile read
    IME = (u16)p[1];
    return p;
}

// rom: 0x02090ea4 Game_MgrCheck
#pragma optimization_level 1
extern "C" u32 Game_MgrCheck(Wm* w) {
    volatile u16* ime = &IME;
    WmSub* s = &w->sub;
    u16 saved = *ime;
    u16 zero = 0;
    u32 st = s->fCC4;
    *ime = zero;
    u16 t = *ime;
    *ime = saved;
    return st;
}
