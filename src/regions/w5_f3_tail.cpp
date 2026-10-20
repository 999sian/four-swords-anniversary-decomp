#include "../region.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#define F(T, p, o) (*(T *)((char *)(p) + (o)))

typedef signed short s16;
extern "C" void GetGlobalContext(...);
extern "C" int _Z11Game_IsBusyv(...);
extern "C" void* F_02076858(int, int, int);
extern "C" void Ent_RecalcBox(void*, void*);
extern "C" void Msg_ShakeHp(void*, int);
extern "C" void* En_fxTable[];
extern "C" u32 Rand32(void);
extern "C" int data_0212c7d4[];   // per-player funds
extern "C" int _Z15FX_SetRotMatrixPKsPs(...);

// rom: 0x020503d0 func_020503d0
extern "C" void func_020503d0(int player, int amount, u32 dir)
{
    int kind;
    void* ctx = ((void* (*)(void))GetGlobalContext)();
    int off = player * 0x94;
    void* owner = *(void**)((u8*)En_fxTable + off);
    if (data_0212c7d4[player] - amount < 0) {
        if (_Z11Game_IsBusyv(ctx)) return;
        int other = player ^ 1;
        if (data_0212c7d4[other] - amount < 0) return;
        owner = *(void**)((u8*)En_fxTable + other * 0x94);
    }
    if (amount > 50) goto upper;
    if (amount >= 50) goto fifty;
    if (amount > 5) goto twentyCheck;
    if (amount < 1) return;
    if (amount == 1) goto one;
    if (amount == 5) goto five;
    return;
twentyCheck:
    if (amount == 20) goto twenty;
    return;
upper:
    if (amount > 100) goto twoHundredCheck;
    if (amount == 100) goto hundred;
    return;
twoHundredCheck:
    if (amount == 200) goto twoHundred;
    return;
one:
    kind = 1;
    goto spawn;
five:
    kind = 2;
    goto spawn;
twenty:
    kind = 3;
    goto spawn;
fifty:
    kind = 6;
    goto spawn;
hundred:
    kind = 8;
    goto spawn;
twoHundred:
    kind = 9;
spawn:
    {
        void* fx = F_02076858(0, kind, 1);
        if (!fx) return;
        Ent_RecalcBox(*(void**)((u8*)En_fxTable + off), fx);
        ((u8*)fx)[0x2b] = dir | 0x80;
        *(u32*)((u8*)fx + 0x10) = 0x20000;
        *(s16*)((u8*)fx + 0x3a) -= 4;
        Msg_ShakeHp(owner, (s16)-amount);
    }
}

// rom: 0x02050504 func_02050504
extern "C" void func_02050504(int player, u16 amount)
{
    s16 n = amount / 20;
    amount %= 20;
    while (n--) { u32 d = Rand32() & 0x1f; ((void (*)(int, int, u32))func_020503d0)(player, 20, d); }
    n = amount / 5;
    while (n--) { u32 d = Rand32() & 0x1f; ((void (*)(int, int, u32))func_020503d0)(player, 5, d); }
    n = amount % 5;
    while (n--) { u32 d = Rand32() & 0x1f; ((void (*)(int, int, u32))func_020503d0)(player, 1, d); }
}

// rom: 0x0205063c Win_Apply
extern "C" int Win_Apply(int r0, int r1)
{
    int r2, r4, r5;
    r5 = r1;
    r1 = (F(int, r5, 28));
    r4 = REGW(0x212dd90, 0x212dd70, 0x212de50);
    r1 = ((r1) << 2);
    r1 = ((u32)(r1) >> 27);
    r1 = (r4 + ((r1) << 5));
    r0 = _Z15FX_SetRotMatrixPKsPs(r0, r1);
    r0 = (F(int, r5, 28));
    r0 = ((r0) << 2);
    r0 = ((u32)(r0) >> 27);
    r0 = (r4 + ((r0) << 5));
    r2 = ((r0) + 6);
    r0 = (F(u16, r0, 6));
    r1 = ((r2) + 1024);
    F(u16, r1, 0) = (r0);
    r0 = (F(u16, r2, 8));
    F(u16, r1, 8) = (r0);
    r0 = (F(u16, r2, 16));
    F(u16, r1, 16) = (r0);
    r0 = (F(u16, r2, 24));
    F(u16, r1, 24) = (r0);
    return r0;
}
