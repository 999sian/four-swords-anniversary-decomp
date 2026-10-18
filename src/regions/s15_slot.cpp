// rom: 0x020a72b0 func_020a72b0 (s15_a72b0)
// rom: 0x020a72f0 func_020a72f0 (s15_a72f0)
// rom: 0x020a7324 func_020a7324 (s15_a7324)
// rom: 0x020a7370 func_020a7370 (s15_a7370)
// rom: 0x020a73ec func_020a73ec (s15_a73ec)
// rom: 0x020a7410 func_020a7410 (s15_a7410)
// rom: 0x020a7480 func_020a7480 (s15_a7480)
#define EXTERN_C_DECL extern "C"

#include "s15_slot.h"
#include "../region.h"

EXTERN_C_DECL void func_020a74cc(...);

struct SlotCountEntry {
    u16 count; // +0x00 (offset +0x08 within 0x50-byte slot)
};

extern u8 Slot50_table[];
extern u8 data_021350b8[];
extern u8 data_021350dc[];
extern u8 data_021350dd[];
extern s8 g_nameRows2[];
struct S15Slot { u8 pad00[4]; u8 f04; u8 pad05[0x27]; u8 f2c; u8 f2d; u8 pad2e[0x19]; s8 state; u8 pad48[8]; };
extern "C" S15Slot g_021350b0[];
EXTERN_C_DECL s32 func_0205614c(s32 n, void* d);

EXTERN_C_DECL void func_02029a50(...);
EXTERN_C_DECL void func_020a74d0(...);
EXTERN_C_DECL void func_020561a4(s32 v);
EXTERN_C_DECL void func_020a723c(s32 slot);

extern "C" s32 func_020a7324(u32 slot);
extern "C" s32 func_020a7410(s32 slot);

// Clears a slot's 0x50-byte record through 0x02029a50 and raises its two dirty flags (+0x2c/+0x2d).
extern "C" void func_020a72b0(s32 slot)
{
    s32 off = (s16)(slot & 7) * (s16)0x50;
    func_02029a50((u8*)g_021350b0 + off, 0x50);
    data_021350dc[off] = 1;
    data_021350dd[off] = 1;
}

// Total quantity across the three summary slots, truncated to a byte at each step.
extern "C" s32 func_020a72f0()
{
    s32 t = (s32)(u8)(func_020a7324(0) + func_020a7324(1));
    return (s32)(u8)(t + func_020a7324(2));
}

// A slot counts only if its selector byte is 0 or -0x80 and its u16 quantity is nonzero.
extern "C" s32 func_020a7324(u32 slot)
{
    if (slot < 3) {
        s32 off = slot * 0x50;
        s8 sel = g_nameRows2[off];
        if ((sel == 0x80 || sel == 0) && ((SlotCountEntry*)(data_021350b8 + off))->count != 0)
            return 1;
    }
    return 0;
}

extern "C" void func_020a7370(s32 a, s32 b)
{
    a &= 7;
    b &= 7;
    func_020a74cc();
    func_020a723c(a);
    s32 off = (s16)a * (s16)0x50;
    if (g_nameRows2[off] == 0)
        func_0205614c(b, Slot50_table + off);
    func_020a723c(b);
    off = b * 0x50;
    if (g_nameRows2[off] != 0)
        g_nameRows2[off] = 7;
    func_020a74d0();
}

extern "C" void func_020a73ec(s32 slot)
{
    func_020a74cc();
    func_020561a4(slot);
    func_020a72b0(slot);
    func_020a74d0();
}

extern "C" s32 func_020a7410(s32 slot)
{
    u8 flag = slot & 0xc0;
    s32 r;
    slot &= 7;
    if (!flag) func_020a74cc();
    g_021350b0[slot].f04 = REGW(0x21, 0x11, 1);
    g_021350b0[slot].state = -0x80;
    r = func_0205614c(slot, &g_021350b0[slot]);
    if (!flag) func_020a74d0();
    return r;
}

extern "C" void func_020a7480(s32 slot)
{
    s32 off = slot * 0x50;
    data_021350dc[off] = 1;
    data_021350dd[off] = 1;
    func_020a74cc();
    slot |= 0x80;
    func_020a7410(slot);
    func_020a723c(slot);
    func_020a74d0();
}
