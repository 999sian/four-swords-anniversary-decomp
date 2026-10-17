// w3_b20c0 slice scr.  See w3_b20c0_scr.h.
#include "w3_b20c0_scr.h"

// rom: 0x020c7da0 ManpagesNarc_Load
void ManpagesNarc_Load(void)
{
    void* list[3];
    ManpagesNarcName name = g_020df1e8;
    for (s32 i = 0; i < 3; i++) list[i] = &g_02187070[i];
    func_020befd0(&g_0218704c, g_02187050, &name, g_021271ac, list);
}

// rom: 0x020c7e3c func_020c7e3c
void func_020c7e3c(void)
{
    func_020bf06c(&g_0218704c, g_02187050);
}

// rom: 0x020c7e58 func_020c7e58
void func_020c7e58(void)
{
    for (s32 i = 0; i < 3; i++) {
        if (g_0218704c.slots[i]) {
            func_020c8094(g_0218704c.slots[i]);
            g_0218704c.slots[i] = 0;
        }
    }
    if (g_0218704c.f14) {
        func_020c8094(g_0218704c.f14);
        g_0218704c.f14 = 0;
    }
    Sound_Reset();
    func_020c7ed4();
    MI_CpuFill8(&g_0218704c, 0, 64);
    func_020c8340(func_020c8104());
}

// rom: 0x020c7ed4 func_020c7ed4
void func_020c7ed4(void)
{
    func_02012c40();
    func_02012e68();
    REG_DISPCNT_SUB = REG_DISPCNT_SUB & ~0x10000u;
    func_0201500c(0x1ff);
    func_02015b10(0, 0x06800000, 0xa4000);
    func_02015448();
    func_02015b10(0xc0, 0x07000000, 0x400);
    func_02015b10(0, 0x05000000, 0x400);
    func_02015b10(0xc0, 0x07000400, 0x400);
    func_02015b10(0, 0x05000400, 0x400);
    func_020148f0(1);
    func_02014af4(2);
    func_02012eec(1, 0, 0);
    REG_DISPCNT_MAIN = (REG_DISPCNT_MAIN & 0xffcfffefu) | 0x10;
    GX_SetBankForSubBG(4);
    func_02015120(8);
    func_0201c0e0();
    if (!func_0201c154(g_0212c57c)) func_02019dd4();
    func_0201c1e8(g_0212c57c);
    u8* ctx = GetGlobalContext();
    func_0209a674(ctx + 4, 1, 15);
    ctx[24] = 1;
    *(s32*)(ctx + 16) = 0;
    *(s32*)(ctx + 20) = 0;
    func_02049a28();
    g_0212c524 = 0;
    func_0202a60c();
    PAL_MAIN0 = 0x6739;
    g_021355a0 = 0x6739;
    func_0204bb9c();
    func_0204bbb8();
    func_0204a048();
    func_0204a0b4();
    Msg_ResetAll();
    func_02082ee0(7);
    Screen3_SetVariant2();
    func_020827a8(3);
    g_0212c4dc = 1;
}

// rom: 0x020c806c func_020c806c
void* func_020c806c(s32 n)
{
    if (n <= 0) n = 1;
    void* p = NNS_FndAllocFromAllocator(g_02187050, n);
    if (p == 0) return 0;
    return p;
}

// rom: 0x020c80b0 func_020c80b0
void func_020c80b0(void)
{
    u8 buf[28];
    func_0200eec8(buf);
    volatile u32* irqFlags = (volatile u32*)&g_02fe0000;
    irqFlags += 0xc00;
    irqFlags[0x3fe] |= 1;
    func_0200ef08(buf);
    while (REG_DIVCNT & 0x8000) {}
}

// rom: 0x020c8100 func_020c8100
void func_020c8100(void) {}

// rom: 0x020c8104 func_020c8104
Cls_021271bc* func_020c8104(void)
{
    if (!(g_0218708c & 1)) {
        Cls_021271bc__ct((Cls_021271bc*)g_0218709c);
        func_0200c574(g_0218709c, (void*)Cls_021271bc_vf00, g_02187090);
        g_0218708c |= 1;
    }
    return (Cls_021271bc*)g_0218709c;
}

// rom: 0x020c8170 func_020c8170
void func_020c8170(Cls_021271bc* t)
{
    t->f4 = 0;
    t->f8 = 0;
    t->fc = 1;
    t->fd = 0;
    t->fe = 0;
    t->ff = 0;
    t->f10 = 0;
}

// rom: 0x020c81a0 func_020c81a0
void func_020c81a0(Cls_021271bc* t)
{
    if (!func_020c8198(t)) return;
    bool active = (s32)(REG_MANUAL_STATUS & 0x8000) >> 15 != 0;
    t->ff = !t->fe && active;
    t->f10 = t->fe && !active;
    t->fe = active;
    if (t->ff) {
        func_0208d9b4();
        if (func_0201d550() == 1) {
            t->fd = func_02012e58() != 0;
            func_0201d514(0);
        }
    }
    if (t->fe) {
        func_020909c8();
        s32 pending = func_02090ea4();
        if (t->f8 == 0 && pending == 0)
            func_0201d038(12, 0x8000, 0);
    }
    if (t->f10) func_0208d9b4();
    if (t->fe) return;
    if (t->fc) {
        if (func_0201d550() == 0) {
            if (func_0201d514(1) && t->fd) {
                func_02012ea8();
                REG_DISPCNT_SUB |= 0x10000;
            }
        }
    } else {
        if (func_0201d550() == 1) {
            t->fd = func_02012e58() != 0;
            func_0201d514(0);
        }
    }
}

// rom: 0x020c836c Cls_021271bc__ct
void Cls_021271bc__ct(Cls_021271bc* t)
{
    t->vt = g_021271c4;
    t->f4 = 0;
    t->f8 = 0;
    t->fc = 1;
    t->fd = 0;
    t->fe = 0;
    t->ff = 0;
    t->f10 = 0;
}

// rom: 0x020c83a0 Cls_021271bc_vf00
void Cls_021271bc_vf00(Cls_021271bc*) {}
