// R8 band A -- 0x02090C88-0x02093B34: the WM singleton state machine.
//
// WHAT THE BLOCK IS
// -----------------
// One object passed in r0.  Every entry point opens by saving and clearing the IWRAM half-word
// at 0x04000208 (IME) and closes by putting it back.  The `+0x1000` the code adds to `this` is
// kept INSIDE the sub-struct type, so `w->sub.fCC4` compiles to `add r0,r0,#0x1000` followed by
// `ldr r1,[r0,#0xcc4]` rather than one folded displacement -- that two-step address is the ROM's.
//
// SPELLING LEVERS, measured on this file (each one is a control, not a guess):
//   * IME is an ABSOLUTE `(*(volatile u16*)0x04000208)`, not an extern symbol.  Through a symbol
//     mwcc materialises the address into r1 and pushes the second live value to r2; the ROM has
//     the opposite register assignment.  Same instruction stream, different registers.
//   * IME is VOLATILE and every exit path carries a `ldrh` whose result is dead.  `u16 t = IME;`
//     with `t` unused is the cheapest way to ask mwcc to keep that read, and it is what turns a
//     five-instruction epilogue into the ROM's six.
//   * The zero written to IME must be a NAMED local read at the store, so the `mov r1,#0` lands
//     where the ROM puts it rather than being folded into the strh.
//
// The struct offsets this band reads are asserted, not assumed: see ASSERT_OFF below for why the
// array-bound form is the one that works on this compiler.
#include "r08_0209.h"

#define IME (*(volatile u16*)0x04000208)

// Offsets as the disassembly states them, i.e. already biased by the +0x1000 add.
struct R08WmSub {
    u8  pad000[0xC5C];
    s32 tbl[4];       // +0xC5C  4-byte-stride table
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

// 0xD0-stride row record, based at this+0xD04.  Reached by base pointer only.
struct R08Row {
    u8 pad00[0xC4];
    u8  fC4;
    u8  padC5[3];
    s32 fC8;
    u8  padCC[4];
};
struct R08Row28 { u8 b[0x28]; };

struct R08Wm {
    u8 pad000[0x104];
    u8 f104[0x100];   // +0x104
    u8 f204[0xDFC];   // +0x204
    R08WmSub sub;     // +0x1000
};
#define R08ROWS_D0(w) ((R08Row*)((u8*)(w) + 0x104 + 0xC00))
#define R08ROWS_28(w) ((R08Row28*)((u8*)(w) + 0x204 + 0x1800))

// The array-bound form is two-sided and cannot be dropped: a declaration's bound must be a
// constant expression whether or not the declaration is used, which is what makes the negative
// branch (a field landing ABOVE the expectation) a hard error.  A `- n + 1` bound is one-sided,
// and the `enum { chk = 1/(...) }` form is inert on this compiler -- unreferenced enumerators
// are dropped, so it passes for a right and a wrong expectation alike.
#define ASSERT_OFF(T, f, off) \
    typedef char assert_##f[((int)(long)&((T*)0)->f == (off)) ? 1 : -1]
ASSERT_OFF(R08WmSub, tbl, 0xC5C);
ASSERT_OFF(R08WmSub, fC9C, 0xC9C);
ASSERT_OFF(R08WmSub, fCA8, 0xCA8);
ASSERT_OFF(R08WmSub, fCAC, 0xCAC);
ASSERT_OFF(R08WmSub, fCB0, 0xCB0);
ASSERT_OFF(R08WmSub, fCB4, 0xCB4);
ASSERT_OFF(R08WmSub, fCB9, 0xCB9);
ASSERT_OFF(R08WmSub, fCC4, 0xCC4);
ASSERT_OFF(R08WmSub, fCD4, 0xCD4);
ASSERT_OFF(R08WmSub, fCD8, 0xCD8);
ASSERT_OFF(R08WmSub, fCDC, 0xCDC);
ASSERT_OFF(R08WmSub, fCE0, 0xCE0);
ASSERT_OFF(R08Wm, sub, 0x1000);
ASSERT_OFF(R08Row, fC4, 0xC4);
ASSERT_OFF(R08Row, fC8, 0xC8);

// The eight 4-byte leaf no-ops in this band live in r08_0209.cpp, which is where their tsv rows
// point; they are not repeated here.
// rom: 0x02090ea4 Game_MgrCheck
u32 Game_MgrCheck(R08Wm* w) {
    u16 s = IME;
    u16 z = 0;
    u32 v = w->sub.fCC4;
    IME = z;
    u16 t = IME;                  // the dead volatile read the ROM keeps
    IME = s;
    return v;
}
