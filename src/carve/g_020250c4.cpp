
#include "../region.h"

extern "C" void GetGlobalContext(...);

extern "C" void func_02050390(...);
extern "C" int func_020248f0(...);
extern "C" int _Z11Game_IsBusyv(...);
extern "C" void L_02085e08(...);
extern "C" int SDK_020860dc(...);

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct ObjBits1c {
    u32 p0 : 14;
    u32 f14 : 2;
    u32 p16 : 14;
    u32 f30 : 2;
} ObjBits1c;
#define OBJ_BITS(p) (*(ObjBits1c*)((p) + 0x1c))
typedef struct EnEntry {
    u8 pad0[2];
    u8 f02;
    u8 pad3[7];
    u8 f0a;
    u8 padb[0xf];
    u8 f1a;
    u8 pad1b[3];
    u8 f1e;
    u8 pad1f[7];
    u8 f26;
    u8 pad27[0xf];
    u16 f36;
    u8 pad38[0x5c];
} EnEntry;
extern "C" EnEntry En_table[];
extern "C" u16 En_flags[];
extern "C" u8 g_objkind_0212ced6[];
extern "C" u8 g_0212ceba[];
extern "C" u8 g_0212ceb2[];
extern "C" u8 data_0212cece[];
extern "C" u8 data_0212ceca[];
#pragma cplusplus off

// rom: 0x20250c4 func_020250c4
int func_020250c4(void* a, void* b)
{
    L_02085e08(a, b);
    return 0;
}

// rom: 0x20250d4 func_020250d4
int func_020250d4(u8* a, u8* b)
{
    b[0x15] = 0xff;
    b[0x3d] = 0xf4;
    if (a[0x3d] == 0)
        a[0x3d] = 0xff;
    return 1;
}

// rom: 0x20250f8 func_020250f8
int func_020250f8(u8* a, u8* b)
{
    if (SDK_020860dc(a, b) != 0) {
        if (!(En_table[a[0xa]].f36 & 0x81) && En_table[a[0xa]].f26 == 0) {
            En_table[a[0xa]].f1a |= 0x80;
            En_table[a[0xa]].f0a |= 0x80;
            En_table[a[0xa]].f36 |= 0x10;
            En_table[a[0xa]].f02 = 0;
            func_02050390(b, a, 0, 1);
            OBJ_BITS(a).f14 = OBJ_BITS(b).f14;
            OBJ_BITS(a).f30 = OBJ_BITS(b).f30;
            a[0x3d] = 0xff;
            b[0x3d] = 0xf8;
            return 1;
        }
    }
    return 0;
}

// rom: 0x20251ec func_020251ec
int func_020251ec(u8* a, u8* b)
{
    if (data_0212cece[a[0xa] * 0x94] & 0x60) {
        b[0x3c] &= 0x7f;
    } else {
        a[0x42] = b[0x46];
        a[0x3d] = (b[0x46] & 0x80) ? (s8)b[0x46] + (s8)b[0x46] / 4 : -((s8)b[0x46] + (s8)b[0x46] / 4);
    }
    return 1;
}

// rom: 0x2025254 func_02025254
int func_02025254(u8* a, u8* b)
{
    b[0x45] = func_020248f0(b, a);
    b[0x42] = a[0x46];
    b[0x3d] = a[0x46];
    b[0x3d] = (a[0x46] & 0x80) ? -16 - (s8)a[0x46] : (s8)a[0x46] + 16;
    b[0x43] = 0xf0;
    if (a[0x3d] == 0)
        a[0x3d] = 0xff;
    return 1;
}

// rom: 0x20252c0 func_020252c0
int func_020252c0(u8* a, u8* b)
{
    GetGlobalContext();
    if (_Z11Game_IsBusyv() != 0 && a[0x70] == 0 && b[0x70] == 0) {
        a[0x42] = b[0x46];
        a[0x70] = (b[0x46] & 0x80) ? (s8)b[0x46] : -(s8)b[0x46];
        b[0x42] = a[0x46];
        b[0x70] = (a[0x46] & 0x80) ? (s8)a[0x46] : -(s8)a[0x46];
        return 1;
    }
    return 0;
}
