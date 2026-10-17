// R8 band B -- 0x02090C88-0x02092518: the WM singleton state machine (second half).
//
// Same block as r08_0209_a.cpp; this file owns the addresses 0x02090C88-0x02092518.  The
// record layout is copied from there rather than re-derived, and every field this file
// touches is asserted with the two-sided array-bound probe (`enum { chk = 1/(...) }` is
// INERT on this compiler -- unreferenced enumerators are dropped).
//
// IME is an ABSOLUTE volatile, not an extern symbol: through a symbol mwcc materialises the
// address into r1 and pushes the second live value to r2.  `u16 t = IME;` with `t` unused is
// the cheapest way to keep the dead volatile read that every exit path carries in the ROM.
#define EXTERN_C_DECL extern "C"

#include "r08_0209.h"

extern "C" void func_02092528(...);

extern "C" void func_0201f49c(...);

extern "C" void func_02019dd4(...);
extern "C" void data_0211b0d4(...);

extern "C" void func_0201f50c(...);
extern "C" void func_0201f2e8(...);
extern "C" void func_02015d0c(...);
extern "C" void func_0201f318(...);

#define IME (*(volatile u16*)0x04000208)
#define GUARD_VT ((void**)0x0211B0D4)

// Offsets as the disassembly states them, i.e. already biased by the +0x1000 add.
struct R08bWmSub {
    u8  pad000[0xC5C];
    s32 tbl[4];       // +0xC5C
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
    s32 fCD8;         // +0xCD8
    u8  fCDC;         // +0xCDC
    u8  fCDD;         // +0xCDD
    u8  padCDE[2];
    u16 fCE0;         // +0xCE0
    u8  padCE2[2];
    s32 fCE4;         // +0xCE4
};

struct R08bRow {
    u8 pad00[0xC4];
    u8  fC4;
    u8  padC5[3];
    s32 fC8;
    u8  padCC[4];
};
struct R08bRow28 { u8 b[0x28]; };

struct R08bWm {
    u8 pad000[0xA0];
    u16 fA0;         // +0xA0  written as a raw u16, outside the +0x1000 sub-struct
    u16 fA2;         // +0xA2
    u8 pad0A4[0x60];
    u8 f104[0x100];
    u8 f204[0xDFC];
    R08bWmSub sub;    // +0x1000
};
#define R08bROWS_D0(w) ((R08bRow*)((u8*)(w) + 0x104 + 0xC00))
#define R08bROWS_28(w) ((R08bRow28*)((u8*)(w) + 0x204 + 0x1800))

// Two-sided: a field landing either side of the expected offset is a negative array bound,
// and a declaration's bound is a constant expression whether or not it is ever used.
#define ASSERT_OFF(T, f, off) \
    typedef char assert_##f[((int)(long)&((T*)0)->f == (off)) ? 1 : -1]
ASSERT_OFF(R08bWmSub, tbl, 0xC5C);
ASSERT_OFF(R08bWmSub, fCA4, 0xCA4);
ASSERT_OFF(R08bWmSub, fCB8, 0xCB8);
ASSERT_OFF(R08bWmSub, fCBC, 0xCBC);
ASSERT_OFF(R08bWmSub, fCC0, 0xCC0);
ASSERT_OFF(R08bWmSub, fCC4, 0xCC4);
ASSERT_OFF(R08bWmSub, fCC8, 0xCC8);
ASSERT_OFF(R08bWmSub, fC9C, 0xC9C);
ASSERT_OFF(R08bWmSub, fCA8, 0xCA8);
ASSERT_OFF(R08bWmSub, fCAC, 0xCAC);
ASSERT_OFF(R08bWmSub, fCB0, 0xCB0);
ASSERT_OFF(R08bWmSub, fCB4, 0xCB4);
ASSERT_OFF(R08bWmSub, fCCC, 0xCCC);
ASSERT_OFF(R08bWmSub, fCD4, 0xCD4);
ASSERT_OFF(R08bWmSub, fCD8, 0xCD8);
ASSERT_OFF(R08bWmSub, fCDC, 0xCDC);
ASSERT_OFF(R08bWmSub, fCE0, 0xCE0);
ASSERT_OFF(R08bWmSub, fCE4, 0xCE4);
ASSERT_OFF(R08bWm, fA0, 0xA0);
ASSERT_OFF(R08bWm, fA2, 0xA2);
ASSERT_OFF(R08bWm, sub, 0x1000);
ASSERT_OFF(R08bRow, fC4, 0xC4);
ASSERT_OFF(R08bRow, fC8, 0xC8);

extern "C" s32 r08b_at_02090ecc(void);
extern "C" s32 r08b_at_02019968(void);
extern "C" void r08b_at_02020518(void*);
extern "C" s32 r08b_at_02020260(void*);
extern "C" s32 r08b_at_0201f838(void*);
extern "C" s32 r08b_at_0201f984(void*);
extern "C" s32 r08b_at_02020f68(s32);
extern "C" void r08b_at_02020e28(void*, void*, u16);
extern "C" s32 r08b_at_02092758(R08bWm*, s32, s32, s32);
extern "C" s32 r08b_at_020922d0(R08bWm*);
extern "C" s32 r08b_at_0201f318(void);
extern "C" void r08b_at_02015d0c(s32, void*, s32);
extern "C" s32 r08b_at_0201f2e8(void);
extern "C" void r08b_at_02092820(R08bWm*);
extern "C" void r08b_at_0209099c(void*);
extern "C" void r08b_at_02092940(R08bWm*);
extern "C" void r08b_at_020929dc(R08bWm*);
extern "C" void r08b_at_020929f4(R08bWm*);
extern "C" void r08b_at_02092aac(R08bWm*);
extern "C" void r08b_at_02092ad8(R08bWm*);
extern "C" void r08b_at_02092be0(R08bWm*);
extern "C" void r08b_at_02092c0c(R08bWm*);
extern "C" void r08b_at_02092e0c(R08bWm*);
extern "C" void r08b_at_02092f24(R08bWm*);
extern "C" void r08b_at_02092fd8(R08bWm*);
extern "C" void r08b_at_020930d8(R08bWm*);
extern "C" void r08b_at_02093200(R08bWm*);
extern "C" void r08b_at_02093294(R08bWm*);
extern "C" void r08b_at_020932f4(R08bWm*);
extern "C" void r08b_at_020932f8(R08bWm*);
extern "C" s32 r08b_at_0201f49c(void);
extern "C" s32 r08b_at_0201f50c(void);
extern "C" void r08b_at_02019dd4(void);
extern "C" void r08b_at_02092528(R08bWm*);

// rom: 0x02090ea4 -- 40  Game_MgrCheck
u32 r08b_at_02090ea4(R08bWm* w) {
    u16 s = IME;
    u16 z = 0;
    u32 v = w->sub.fCC4;
    IME = z;
    u16 t = IME;
    IME = s;
    return v;
}

