#include "../region.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#define F(T, p, o) (*(T *)((char *)(p) + (o)))
#define ST g_0212c7c8
#define g_0212C7C8 g_0212c7c8
#define g_021036C8 data_021036c8
#define g_021036DC data_021036dc
#define g_021036F8 data_021036f8
#define g_0210371C data_0210371c
#define g_02103DA4 g_tbl19
extern "C" u8 g_0212c7c8[];
extern "C" u16 data_021036c8[];
extern "C" u16 data_021036b6[];
extern "C" u32 data_021036dc[];
extern "C" u32 data_021036f8[];
extern "C" u32 data_0210371c[];
extern "C" u32 g_tbl19[];
extern "C" u8 data_021036a8[];
extern "C" u32 data_0212c7f0[];
extern "C" int _ZN9SoundData12unmarkStreamEi(...);

extern "C" u8 Slot50_table[];
extern "C" void MM06_SortInsert(...);
extern "C" void GetGlobalContext(...);
extern "C" void _Z11Game_IsBusyv(...);
extern "C" void Mode6_ByteAt(...);
extern "C" int Mode2_TimeGate(void);
extern "C" void Mode2_ApplyFaceDir(u32 dir);
extern "C" int Mode2_CycleDigit(void);
extern "C" int Mode2_FaceBlocked(...);
extern "C" int func_0204942c(void);
extern "C" void func_02015af8(...);
extern "C" void func_02015ae4(...);
extern "C" void func_020a7410(...);
extern "C" void MM06_BlitVram(...);
extern "C" u32 Rand32(void);
extern "C" void func_02076fe0(...);
extern "C" int _ZN9SoundData18loadStreamFilesForEt(...);
extern "C" int _ZN9SoundData10markStreamEi(...);
extern "C" int Mode2_ActorHasFlag2(u8* st);
extern "C" int Mode2_ActorHasFlag1(u8* st);
extern "C" int Mode2_ActorState7(void);
extern "C" void Mode2_StageSetup(void);
extern "C" void Mode2_PickPalette(void);
extern "C" void Mode2_PaletteByType(void);
extern "C" int func_020499c8(void);
extern "C" void func_02049a00(void);
// 0x02048FA0: for every actor, if the two face bits selected by stage st[1] are below
// `dir << g_021036A8[st[1]*2+1]`, raise them to that value; the other four bits are kept.
// rom: 0x02048fa0 Mode2_ApplyFaceDir
// The stage record: count, stage type, then 8-byte actor records from +0x28 (face bits at +5).
struct M2Actor { u8 pad[5]; u8 face; u8 pad2[2]; };
struct M2Stage { u8 count; u8 type; u8 pad[0x26]; M2Actor actors[8]; };
extern "C" void Mode2_ApplyFaceDir(u32 dir)
{
    u8 idx = ST[1];
    u8 mask;
    u8 v;
    if (idx >= 5)
        return;
    mask = data_021036a8[idx * 2];
    v = dir << data_021036a8[idx * 2 + 1];
    for (u8 i = 0; i < ((M2Stage*)ST)->count; i++) {
        u8 b = ((M2Stage*)ST)->actors[i].face;
        if ((b & mask) < v)
            ((M2Stage*)ST)->actors[i].face = v | (b & ~mask);
    }
}

// rom: 0x02049020 Mode2_TimeGate
int Mode2_TimeGate(void) {
    switch (ST[6]) {
    case 1: if (*(u32*)(ST + 8) >= 1000) return 1;
    case 2: if (*(u32*)(ST + 8) >= 3000) return 2;
    case 3: if (*(u32*)(ST + 8) >= 5000) return 3;
    }
    return 0;
}

// rom: 0x02049098 Mode2_ActorHasFlag2
extern "C" int Mode2_ActorHasFlag2(u8* st)
{
    return (*(u32*)((u8*)data_0212c7f0 + st[0xa] * 8) & 2) ? 1 : 0;
}

// rom: 0x020490b8 Mode2_ActorHasFlag1
extern "C" int Mode2_ActorHasFlag1(u8* st)
{
    return (*(u32*)((u8*)data_0212c7f0 + st[0xa] * 8) & 1) ? 1 : 0;
}

// The stage record (g_0212c7c8): per-actor 8-byte records at +0x28, per-actor bit bytes at +0x90;
// Slot50_table rows are 0x50 bytes.
extern "C" u8 data_02171df8[];
extern "C" u32 data_0212c7d4[];
extern "C" u8 data_0212c858[];
struct M2Act8 { u32 flags; u8 b4; u8 face; u16 score; };
struct M2St { u8 count; u8 type; u8 b2; u8 mode; u8 add; u8 pad5; u8 gate; u8 pad7; u32 total; u8 pad0c[0x14]; u32 bonus; u8 pad24[4]; M2Act8 act[8]; u8 pad68[0x28]; u8 bits[8][4]; };
struct M2Slot { u32 flags; u8 b4; u8 face; u16 score; u8 pad8[0x10]; u32 sum; u32 bonus; u32 add; u32 best; u32 best2; u8 pad2c[0x1c]; u8 tail[4]; };
// rom: 0x020490d8 Mode2_UpdateHp
extern "C" void Mode2_UpdateHp(u32 idx)
{
    M2St* st;
    M2Slot* slot = (M2Slot*)(Slot50_table + data_02171df8[4] * 0x50);
    M2Act8* rec = (M2Act8*)((u8*)data_0212c7f0 + idx * 8);
    u8* src = data_0212c858 + idx * 4;
    u8 i;
    u32 gate;
    MM06_SortInsert();
    st = (M2St*)g_0212c7c8;
    if (st->total != 0) {
        GetGlobalContext();
        if (((int (*)(void))_Z11Game_IsBusyv)()) {
            for (i = 0; i < st->count; i++) {
                if (((int (*)(int))Mode6_ByteAt)(i) == 0 && rec->score < 999) {
                    st->act[i].score++;
                }
            }
        }
    }
    for (i = 0; i < st->count; i++) {
        if (st->type == 2) { st->act[i].flags |= 8; st->act[i].flags |= 0x400; }
        if (st->act[i].score >= 5) st->act[i].flags |= 0x1000;
        if (st->act[i].score >= 10) st->act[i].flags |= 4;
        if (st->mode == 2) { st->act[i].flags |= 0x200; st->act[i].flags |= 0x1000000; }
        if (st->mode == 1) st->act[i].flags |= 0x800000;
        switch (st->bits[i][0] & 3) {
        case 1:
            st->act[i].flags |= 0x40000;
            break;
        case 2:
            st->act[i].flags |= 0x80000;
            break;
        }
        switch ((st->bits[i][0] & 0xf0) >> 4) {
        case 1:
            st->act[i].flags |= 0x2000;
            st->bits[i][0] = (u8)(st->bits[i][0] & 0xf3) | 8;
            break;
        case 3:
            st->act[i].flags |= 0x4000;
            st->bits[i][0] = (u8)(st->bits[i][0] & 0xf3) | 0xc;
            break;
        }
    }
    gate = st->gate;
    if (Mode2_TimeGate() >= gate) Mode2_ApplyFaceDir(gate);
    slot->flags = rec->flags;
    slot->face = rec->face;
    slot->score = rec->score;
    GetGlobalContext();
    if (((int (*)(void))_Z11Game_IsBusyv)()) {
        slot->sum += data_0212c7d4[idx];
    } else {
        slot->sum += st->total;
    }
    if (slot->sum > 9999999) slot->sum = 9999999;
    slot->bonus += st->bonus;
    slot->add += st->add;
    if (slot->best < st->total) slot->best = st->total;
    if (slot->best2 < data_0212c7d4[idx]) slot->best2 = data_0212c7d4[idx];
    if (slot->sum >= 30000) {
        ((M2Act8*)data_0212c7f0)[idx].flags |= 0x1000;
        slot->flags |= 0x1000;
    }
    func_02015af8(src, slot->tail, 4);
    func_020a7410(data_02171df8[4]);
}

// rom: 0x020493e0 Mode2_CycleDigit
int Mode2_CycleDigit(void) {
    ST[5] = (ST[4] % 3 == 2) ? 0x81 : 0;
    return ST[5] != 0;
}

// rom: 0x0204942c func_0204942c
extern "C" int func_0204942c(void)
{
    u8* st = ST;
    u8 old = st[1];
    u32 r;
    do {
        r = Rand32() & 3;
        st[1] = r;
    } while (r == old);
    return r;
}

// rom: 0x02049454 Mode2_ActorState7
extern "C" int Mode2_ActorState7(void)
{
    if (ST[2] != 0) {
        ST[5] = 0;
        if (ST[0x4f] >= 0xf0)
            return 1;
        if (ST[0x4f] & 0x10)
            ST[4] = 1;
        if (ST[0x4f] & 0x20) {
            for (u8 i = 0; i < 4; i++) {
                F(u32, ST + i * 4, 0xc) = 0;
                ST[0x68 + i] = 0;
                ST[0x58 + i] = 9;
                ST[0x60 + i] = 0x28;
            }
            F(u32, ST, 8) = ST[4] = ST[0x24] = 0;
            MM06_BlitVram();
        }
        if (ST[0x4f] & 0x40)
            ST[4]++;
    } else if (ST[1] >= 5) {
        ST[4]++;
        if (ST[4] == 3)
            return 1;
        for (int i = 0; i < ST[0]; i++)
            ST[0x58 + i] = 9;
    } else {
        ST[4]++;
        switch (ST[3]) {
        case 0:
            if (ST[5] != 0)
                return 1;
            Mode2_CycleDigit();
            return 0;
        case 1:
            if (ST[5] != 0)
                return 1;
            Mode2_CycleDigit();
            if (ST[5] != 0)
                ST[1] = 2;
            else
                func_0204942c();
            return 0;
        case 2:
            if (ST[5] != 0 && ST[1] == 2)
                return 1;
            func_0204942c();
            if (Mode2_CycleDigit() != 0) {
                ST[1] = 0xff;
                if (ST[4] == 0xb)
                    ST[1] = 2;
                if (ST[1] == 2)
                    return 0;
                // The pre-loop pick is cross-jumped into the loop body: ROM `b` to the next insn.
                func_0204942c();
                while (ST[1] == 2 || (ST[0x4e] & (1 << ST[1])))
                    func_0204942c();
                ST[0x4e] |= (u8)(1 << ST[1]);
            }
            break;
        }
    }
    return 0;
}

extern "C" u8 data_0212c858[];
// 0x0212C5EC: per-slot defaults the stage setup clears.
struct M2SlotDefaults { u32 head; u32 w[4]; u8 a[4]; u8 b[4]; u8 c[4]; u8 d[4]; u8 e[4]; u8 tail; };
extern "C" M2SlotDefaults data_0212c5ec;
// rom: 0x02049654 Mode2_StageSetup
extern "C" void Mode2_StageSetup(void)
{
    u8 buf16[0x10];
    u8 buf32[0x20];
    u32 w = *(u32*)ST;
    u8 b8e = ST[0x8e];
    u8 b48;
    if (ST[1] == 5 || ST[1] == 6)
        b48 = ST[0x48];
    func_02015af8(data_0212c858, buf16, 0x10);
    func_02015af8(data_0212c7f0, buf32, 0x20);
    func_02015ae4(0, ST, 0xa0);
    *(u32*)ST = w;
    func_02015af8(buf32, data_0212c7f0, 0x20);
    ST[6] = Mode2_FaceBlocked();
    ST[7] = ST[2] != 0 ? 4 : ST[1];
    ST[0x58] = ST[0x59] = ST[0x5a] = ST[0x5b] = 9;
    ST[0x60] = ST[0x61] = ST[0x62] = ST[0x63] = 0x28;
    ST[0x64] = ST[0x65] = ST[0x66] = ST[0x67] = 6;
    *(u16*)(ST + 0x26) = 0xffff;
    if (ST[3] != 0)
        ST[1] = Rand32() & 3;
    func_02015af8(buf16, data_0212c858, 0x10);
    ST[0x8e] = b8e;
    if (ST[1] == 5 || ST[1] == 6)
        ST[0x48] = b48;
    ST[0x6d] = 1;
    for (int i = 0; i < 4; i++) {
        data_0212c5ec.w[i] = 0;
        data_0212c5ec.a[i] = 0;
        data_0212c5ec.b[i] = 9;
        data_0212c5ec.c[i] = 0x28;
        data_0212c5ec.d[i] = 6;
        data_0212c5ec.e[i] = 0;
    }
    data_0212c5ec.head = 0;
    data_0212c5ec.tail = 0;
}

// 0x020497E4: advance the running "field" value.  st[0x26] holds the current value; the
// source table is chosen by st[1] (<5, ==5, >5) and overridden by st[0x24]/st[0x51].
// rom: 0x020497e4 Mode2_PickPalette (field advance)
extern "C" void Mode2_PickPalette(void) {
    u16 cur;
    u32 v;
    if (g_0212C7C8[0x6e] >= 2) return;
    if (g_0212C7C8[5] != 0) return;
    cur = *(u16*)(g_0212C7C8 + 0x26);
    if (cur == 0x1a1) return;
    if (g_0212C7C8[1] >= 5) {
        if (g_0212C7C8[1] == 5) v = g_021036F8[g_0212C7C8[0x48]];
        else v = g_0210371C[*(u8*)(*(u32*)(g_02103DA4[g_0212C7C8[7]] + g_0212C7C8[0x48] * 8) + 1)];
    } else v = g_021036DC[g_0212C7C8[7]];
    if (g_0212C7C8[0x24] != 0) v = 0x1a9;
    if (g_0212C7C8[0x51] != 0) v = 0x1aa;
    if (cur == (u16)v) return;
    if (cur == 0xffff) v = (u16)v; else func_02076fe0(0x80080000);
    *(u16*)(g_0212C7C8 + 0x26) = v;
    func_02076fe0(v);
}

// 0x020498E0: pick the palette slot for the current stage/room combination.  The stage
// byte st[1] selects a 4-byte-stride row, the room byte st[0x48] a record inside it with
// 8-byte stride, and the palette is the byte at +1 of that record.
// rom: 0x020498e0 Mode2_PaletteByType
extern "C" void Mode2_PaletteByType(void) {
    u8* st = g_0212C7C8;
    u8 s;
    st[0x8e] = 0;
    s = st[1];
    if (s < 5) return;
    switch (*(u8*)(*(u32*)(g_02103DA4[s] + st[0x48] * 8) + 1)) {
    case 7:  st[0x8e] = 1; break;
    case 8:  st[0x8e] = 2; break;
    case 6:  st[0x8e] = 3; break;
    case 9:  st[0x8e] = 4; break;
    case 10: st[0x8e] = 5; break;
    case 11: st[0x8e] = 6; break;
    case 12: st[0x8e] = 7; break;
    case 13: st[0x8e] = 8; break;
    case 14: st[0x8e] = 9; break;
    }
}

// rom: 0x020499c8 func_020499c8
extern "C" int func_020499c8(void)
{
    int r0, r4, r5;
    r4 = (REGW(0x212c7c8, 0x212c7a8, 0x212c888));
    r5 = ((int)data_021036c8);
    r0 = F(u8, r4, 72);
    r0 = r0 << 1;
    r0 = F(u16, r5, r0);
    r0 = _ZN9SoundData18loadStreamFilesForEt(r0);
    r0 = F(u8, r4, 72);
    r0 = r0 << 1;
    r0 = F(u16, r5, r0);
    r0 = _ZN9SoundData10markStreamEi(r0);
    return r0;
}
// rom: 0x02049a00 func_02049a00
extern "C" void func_02049a00(void)
{
    _ZN9SoundData12unmarkStreamEi(data_021036b6[ST[0x48]]);
}
