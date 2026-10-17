
#include "../region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
#define F8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F16(p, o) (*(u16*)((u8*)(p) + (o)))
#define F32(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" void* GetGlobalContext(void);
extern "C" u8* func_0204bd80(u32);

extern "C" void Pad_Feedback_Move(u8*, u8*, u8*);

extern "C" u32 F_02076858(u32, u32, u32);

extern "C" u32 Layout_FindNext(u32);
extern "C" void Ent_RecalcBox(u8*, u32);
extern "C" void func_02039ed4(u8*);
extern "C" void func_02039f24(u8*);

extern "C" u8 Ent_InheritDir(u8*, u32);
extern "C" void Ent_Free(u8*);
extern "C" u32 func_0203a07c(u8*);
extern "C" void func_0203a168(u8*);
extern "C" void func_02039e8c(u8*, u32);
extern "C" void func_02039e58(u8*);
extern "C" void Obj_SetTile(u8*, u8);
extern "C" void Obj_Commit(u8*);
extern "C" u32 Rand32(void);
extern "C" void Ent_PlaySfx(u32);
extern "C" void L_02084a7c(u8*, const void*);
extern "C" void L_02085a60(u8*, u16);
extern "C" void L_020849f4(u8*, const void*);
extern "C" void L_02084788(u8*);
extern "C" void L_020847a0(u8*);
extern "C" u32 L_020856cc(u8*, u32);
extern "C" void func_02086044(u8*, u32);
extern "C" u8 L_02084fd0(u8*, u32);
extern "C" u32 L_020847b0(u8*);
extern "C" void L_02089524(u8*);
extern "C" void* WmManager_instance(void);
extern "C" u32 _Z11Game_IsBusyv(void*);
extern "C" u8 data_020d1bcc[];
extern "C" u8 data_020d1bd4[];
extern "C" u8 data_020d1d40[];
extern "C" void (*data_020d1d58[])(u8*);
extern "C" u16 data_020d1ccc[];
extern "C" u8 data_020d1cd4[];
extern "C" void (*data_020d1d2c[])(u8*);
extern "C" u8 data_020d1cdc[];
extern "C" u8 En_table[];
extern "C" u8 En_fxTable[];
#pragma cplusplus off

// rom: 0x20395cc func_020395cc
void func_020395cc(u8* p)
{
    u32 v;
    u32 r;
    F32(p, 0x1c) = (F32(p, 0x1c) & ~3) | 1;
    F8(p, 0x2e) = 2;
    F32(p, 0x48) = (u32)data_020d1bcc;
    F8(p, 0x7c) = F8(p, 0x45);
    Obj_SetTile(p, 0);
    F8(p, 0x14)++;
    v = F32(En_table, 0x28);
    F32(p, 0x58) = v;
    r = Layout_FindNext(v);
    F32(p, 0x64) = r;
    F8(p, 0x2b) = Ent_InheritDir(p, r);
}

// rom: 0x2039640 func_02039640
void func_02039640(u8* p)
{
    F8(p, 0x14)++;
    F8(p, 0x17) = (Rand32() & 0x30) + 0x20;
    Obj_SetTile(p, 0);
}

// rom: 0x2039674 func_02039674
void func_02039674(u8* p)
{
    Obj_Commit(p);
    if (--F8(p, 0x17) != 0)
        return;
    switch (data_020d1bd4[Rand32() & 7]) {
    case 0:
        F8(p, 0x17) = (Rand32() & 0x30) + 0x20;
        return;
    case 1:
        F8(p, 0x14)++;
        Obj_SetTile(p, 1);
        return;
    default:
        F8(p, 0x14) = 6;
        Obj_SetTile(p, 4);
        return;
    }
}

// rom: 0x2039704 func_02039704
void func_02039704(u8* p)
{
    Obj_Commit(p);
    if (!(F8(p, 0x29) & 0x80))
        return;
    F8(p, 0x14)++;
    F32(p, 0x10) = 0x12000;
    *(short*)(p + 0x3a) = -8;
    if (!_Z11Game_IsBusyv(GetGlobalContext()))
        F32(p, 0x64) = F32(En_fxTable, *(u8*)WmManager_instance() * 0x94);
    F8(p, 0x2b) = L_02084fd0(p, F32(p, 0x64));
    Obj_SetTile(p, 2);
    Ent_PlaySfx(0x31);
}

// rom: 0x2039790 func_02039790
void func_02039790(u8* p)
{
    L_020847a0(p);
    Obj_Commit(p);
    if (L_020856cc(p, 0x1800))
        return;
    F8(p, 0x14)++;
    Obj_SetTile(p, 3);
}

// rom: 0x20397d4 func_020397d4
void func_020397d4(u8* p)
{
    Obj_Commit(p);
    if (!(F8(p, 0x29) & 0x80))
        return;
    if (Rand32() & 1) {
        F8(p, 0x14) = 1;
        return;
    }
    F8(p, 0x14) = 3;
    Obj_SetTile(p, 1);
}

// rom: 0x2039818 func_02039818
void func_02039818(u8* p)
{
    u8 v;
    Obj_Commit(p);
    v = F8(p, 0x29);
    if (v == 1) {
        F8(p, 0x29) = 0;
        F8(p, 0x3c) &= 0x7f;
        return;
    }
    if (!(v & 0x80))
        return;
    F8(p, 0x14)++;
    F8(p, 0x17) = (Rand32() & 0x70) + 0x1e;
    F32(p, 0x1c) &= ~3;
}

// rom: 0x203987c func_0203987c
void func_0203987c(u8* p)
{
    if (--F8(p, 0x17) != 0)
        return;
    F8(p, 0x14)++;
    F32(p, 0x1c) = (F32(p, 0x1c) & ~3) | 1;
    Obj_SetTile(p, 5);
}

// rom: 0x20398bc func_020398bc
void func_020398bc(u8* p)
{
    u8 v;
    Obj_Commit(p);
    v = F8(p, 0x29);
    if (v == 1) {
        F8(p, 0x29) = 0;
        F8(p, 0x3c) |= 0x80;
        return;
    }
    if (!(v & 0x80))
        return;
    F8(p, 0x14) = 1;
    Obj_SetTile(p, 0);
}

// rom: 0x203990c func_0203990c
void func_0203990c(u8* p)
{
    s8 n = 0;
    u8* a;
    u8* b;
    u32 r;
    a = func_0204bd80(3);
    if (a) {
        F16(a, 0x3a) = 0;
        F8(a, 0x3d) = 0xf0;
        n++;
    }
    b = func_0204bd80(3);
    if (b) {
        F16(b, 0x3a) = 0;
        F8(b, 0x3d) = 0xf0;
        n++;
    }
    Pad_Feedback_Move(p, a, b);
    if (n == 2) {
        F32(a, 0x54) = (u32)b;
        F8(a, 0xb) = 1;
        F32(b, 0x54) = (u32)a;
        F8(b, 0xb) = 1;
    }
    if (F32(p, 0x60))
        F16(F32(p, 0x60), 0x62) += (u16)n;
    r = F_02076858(0xf, 2, 0);
    if (r)
        Ent_RecalcBox(p, r);
    Ent_Free(p);
}

// rom: 0x20399d8 func_020399d8
void func_020399d8(u8* p)
{
    L_02084a7c(p, data_020d1d40);
}

// rom: 0x20399ec func_020399ec
void func_020399ec(u8* p)
{
    u16 t;
    struct Bits { u32 lo : 16; u32 a : 4; u32 b : 4; u32 hi : 8; } * f;
    data_020d1d58[F8(p, 0x14)](p);
    if (F16(p, 0x76) == 0)
        return;
    F16(p, 0x76)--;
    t = F16(p, 0x76);
    if (t == 0) {
        func_02039e58(p);
        return;
    }
    if (t >= 0x3c)
        return;
    if (!(t & 1))
        return;
    f = (struct Bits*)(p + 0x1c);
    if (f->a == f->b)
        f->a = 14;
    else
        f->a = f->b;
}

// rom: 0x2039a7c func_02039a7c
void func_02039a7c(u8* p)
{
    switch (F8(p, 0x41) & 0x7f) {
    case 0x16:
        func_02039e58(p);
        return;
    case 1:
    case 2:
    case 3:
        if ((u8)(F8(p, 0x2a) - 4) < 2)
            return;
        L_02085a60(p, data_020d1ccc[(u8)(((F8(p, 0x3e) + 4) & 0x18) >> 3)]);
        if (F8(p, 0x14) < 5)
            func_02039e8c(p, 0);
        else
            func_02039e8c(p, 2);
        return;
    case 0x36:
        func_02039ed4(p);
        return;
    case 0:
        break;
    default:
        if (F8(p, 0x14) == 1) {
            F32(p, 0x10) = 0x16000;
            F16(p, 0x74) = 0x1e0;
            func_0203a168(p);
        }
        break;
    }
    L_020849f4(p, data_020d1d40);
}

// rom: 0x2039b70 func_02039b70
void func_02039b70(u8* p)
{
    func_02039f24(p);
    L_02084788(p);
}

// rom: 0x2039b88 func_02039b88
void func_02039b88(u8* p)
{
    F32(p, 0x1c) = (F32(p, 0x1c) & ~3) | 1;
    F8(p, 0x2e) = 2;
    F32(p, 0x48) = (u32)data_020d1cd4;
    F8(p, 0x14)++;
    F8(p, 0x17) = 1;
    F8(p, 0x2a) = 0;
    F8(p, 0x73) = 1;
    F8(p, 0x1a) = 0;
    Obj_SetTile(p, 0);
}

// rom: 0x2039bdc func_02039bdc
void func_02039bdc(u8* p)
{
    if (L_020856cc(p, 0x1800))
        return;
    Obj_Commit(p);
    if (--F8(p, 0x17) == 0) {
        F8(p, 0x17) = 0x1e;
        F8(p, 0x2b) = (Rand32() & 0x18) + 4;
        func_02039e8c(p, 0);
    }
    L_020847a0(p);
}

// rom: 0x2039c40 func_02039c40
void func_02039c40(u8* p)
{
    data_020d1d2c[F8(p, 0x15)](p);
    func_0203a07c(p);
}

// rom: 0x2039c68 func_02039c68
void func_02039c68(u8* p)
{
    F8(p, 0x15) = 1;
    F16(p, 0x5c) = 0x3100;
    F8(p, 0x71) = F8(*(u8**)(En_fxTable + F8(p, 0xb) * 0x94), 0x2a);
    F8(p, 0x72) = 0;
    F8(p, 0x2e) = 0;
}

// rom: 0x2039ca8 func_02039ca8
void func_02039ca8(u8* p)
{
    u8 d = F8(*(u8**)(En_fxTable + F8(p, 0xb) * 0x94), 0x2a);
    if (!((F8(p, 0x71) ^ d) & 4))
        return;
    F8(p, 0x71) = d;
    Obj_SetTile(p, F8(p, 0x2a) ^= 1);
}

// rom: 0x2039cf4 func_02039cf4
void func_02039cf4(u8* p)
{
    F8(p, 0x2e) = 2;
    if (F8(p, 0x72) == 0) {
        F8(p, 0x72) = 1;
        F16(p, 0x2c) = F16(data_020d1cdc, F8(*(u8**)(En_fxTable + F8(p, 0xb) * 0x94), 0x2a) & ~1);
    }
    func_02039f24(p);
}

// rom: 0x2039d4c func_02039d4c
void func_02039d4c(u8* p)
{
    func_0203a168(p);
    F8(p, 0x1a) = 0;
}

// rom: 0x2039d64 func_02039d64
void func_02039d64(u8* p)
{
    func_02086044(p, 0x2000);
    if (func_0203a07c(p))
        L_02089524(p);
}

// rom: 0x2039d90 func_02039d90
void func_02039d90(u8* p)
{
    F32(p, 0x1c) = (((F32(p, 0x1c) & ~0xc000) | 0x4000) & ~0xc0000000) | 0x40000000;
    if (L_020856cc(p, 0x1800))
        return;
    F8(p, 0x14) = 5;
    F32(p, 0x1c) = (((F32(p, 0x1c) & ~0xc000) | 0x8000) & ~0xc0000000) | 0x80000000;
    F32(p, 0xc) = 0x200;
    F8(p, 0x2b) = (Rand32() & 0x18) + 4;
    func_02039e8c(p, 2);
}

// rom: 0x2039e08 func_02039e08
void func_02039e08(u8* p)
{
    Obj_Commit(p);
    if (L_020847b0(p))
        func_02039e8c(p, 2);
    if (--F8(p, 0x73) == 0) {
        F8(p, 0x73) = 0x1e;
        Ent_PlaySfx(0x53);
    }
}

// rom: 0x2039e58 func_02039e58
void func_02039e58(u8* p)
{
    u32 r = F_02076858(0x20, 0xff, 0);
    if (r)
        Ent_RecalcBox(p, r);
    Ent_Free(p);
}
