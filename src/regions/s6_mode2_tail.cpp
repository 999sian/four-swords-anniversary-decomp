#include "../region.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#define M2ST ((M2St*)g_0212c7c8)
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
extern "C" struct M2RoomEntry* g_tbl19[];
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
struct M2Actor { u8 pad[5]; u8 face; u8 pad2[2]; };
struct M2Stage { u8 count; u8 type; u8 pad[0x26]; M2Actor actors[8]; };
extern "C" u8 data_02171df8[];
extern "C" u32 data_0212c7d4[];
extern "C" u8 data_0212c858[];
struct M2Act8 { u32 flags; u8 b4; u8 face; u16 score; };
struct M2St {
    /* 0x00 */ u8     count;
    /* 0x01 */ u8     type;
    /* 0x02 */ u8     b2;
    /* 0x03 */ u8     mode;
    /* 0x04 */ u8     add;
    /* 0x05 */ u8     pad5;
    /* 0x06 */ u8     gate;
    /* 0x07 */ u8     stageIdx7;
    /* 0x08 */ u32    total;
    /* 0x0C */ u32    subTotals[4];
    /* 0x1C */ u8     pad1c[4];
    /* 0x20 */ u32    bonus;
    /* 0x24 */ u8     override24;
    /* 0x25 */ u8     pad25;
    /* 0x26 */ u16    bgmId;
    /* 0x28 */ M2Act8 act[4];
    /* 0x48 */ u8     roomId;
    /* 0x49 */ u8     pad49[5];
    /* 0x4E */ u8     usedMask4e;
    /* 0x4F */ u8     stateFlags4f;
    /* 0x50 */ u8     pad50;
    /* 0x51 */ u8     override51;
    /* 0x52 */ u8     pad52[6];
    /* 0x58 */ u8     arr58[4];
    /* 0x5C */ u8     pad5c[4];
    /* 0x60 */ u8     arr60[4];
    /* 0x64 */ u8     arr64[4];
    /* 0x68 */ u8     arr68[4];
    /* 0x6C */ u8     pad6c;
    /* 0x6D */ u8     flag6d;
    /* 0x6E */ u8     state6e;
    /* 0x6F */ u8     pad6f[0x1F];
    /* 0x8E */ u8     paletteSlot;
    /* 0x8F */ u8     pad8f;
    /* 0x90 */ u8     bits[8][4];
};
struct M2Slot { u32 flags; u8 b4; u8 face; u16 score; u8 pad8[0x10]; u32 sum; u32 bonus; u32 add; u32 best; u32 best2; u8 pad2c[0x1c]; u8 tail[4]; };
struct M2ActorHeader {
    u8 pad00[0x0A];
    u8 slotIndex; // +0x0A
};
struct M2RoomRecord {
    u8 pad00;
    u8 paletteId; // +0x01
};
struct M2RoomEntry {
    M2RoomRecord* rec;
    u32 pad04;
};

extern "C" void Mode2_ApplyFaceDir(u32 dir)
{
    u8 idx = M2ST->type;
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
    switch (((M2St*)ST)->gate) {
    case 1: if (((M2St*)ST)->total >= 1000) return 1;
    case 2: if (((M2St*)ST)->total >= 3000) return 2;
    case 3: if (((M2St*)ST)->total >= 5000) return 3;
    }
    return 0;
}

// rom: 0x02049098 Mode2_ActorHasFlag2
extern "C" int Mode2_ActorHasFlag2(u8* st)
{
    return (((M2Act8*)data_0212c7f0)[((M2ActorHeader*)st)->slotIndex].flags & 2) ? 1 : 0;
}

// rom: 0x020490b8 Mode2_ActorHasFlag1
extern "C" int Mode2_ActorHasFlag1(u8* st)
{
    return (((M2Act8*)data_0212c7f0)[((M2ActorHeader*)st)->slotIndex].flags & 1) ? 1 : 0;
}
// rom: 0x020490d8 Mode2_UpdateHp
extern "C" void Mode2_UpdateHp(u32 idx)
{
    M2St* st;
    M2Slot* slot = (M2Slot*)(Slot50_table + data_02171df8[4] * 0x50);
    M2Act8* rec = &((M2Act8*)data_0212c7f0)[idx];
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
    M2ST->pad5 = (M2ST->add % 3 == 2) ? 0x81 : 0;
    return M2ST->pad5 != 0;
}

// rom: 0x0204942c func_0204942c
extern "C" int func_0204942c(void)
{
    M2St* st = M2ST;
    u8 old = st->type;
    u32 r;
    do {
        r = Rand32() & 3;
        st->type = r;
    } while (r == old);
    return r;
}

// rom: 0x02049454 Mode2_ActorState7
extern "C" int Mode2_ActorState7(void)
{
    if (M2ST->b2 != 0) {
        M2ST->pad5 = 0;
        if (M2ST->stateFlags4f >= 0xf0)
            return 1;
        if (M2ST->stateFlags4f & 0x10)
            M2ST->add = 1;
        if (M2ST->stateFlags4f & 0x20) {
            for (u8 i = 0; i < 4; i++) {
                M2ST->subTotals[i] = 0;
                M2ST->arr68[i] = 0;
                M2ST->arr58[i] = 9;
                M2ST->arr60[i] = 0x28;
            }
            M2ST->total = M2ST->add = M2ST->override24 = 0;
            MM06_BlitVram();
        }
        if (M2ST->stateFlags4f & 0x40)
            M2ST->add++;
    } else if (M2ST->type >= 5) {
        M2ST->add++;
        if (M2ST->add == 3)
            return 1;
        for (int i = 0; i < M2ST->count; i++)
            M2ST->arr58[i] = 9;
    } else {
        M2ST->add++;
        switch (M2ST->mode) {
        case 0:
            if (M2ST->pad5 != 0)
                return 1;
            Mode2_CycleDigit();
            return 0;
        case 1:
            if (M2ST->pad5 != 0)
                return 1;
            Mode2_CycleDigit();
            if (M2ST->pad5 != 0)
                M2ST->type = 2;
            else
                func_0204942c();
            return 0;
        case 2:
            if (M2ST->pad5 != 0 && M2ST->type == 2)
                return 1;
            func_0204942c();
            if (Mode2_CycleDigit() != 0) {
                M2ST->type = 0xff;
                if (M2ST->add == 0xb)
                    M2ST->type = 2;
                if (M2ST->type == 2)
                    return 0;
                // The pre-loop pick is cross-jumped into the loop body: ROM `b` to the next insn.
                func_0204942c();
                while (M2ST->type == 2 || (M2ST->usedMask4e & (1 << M2ST->type)))
                    func_0204942c();
                M2ST->usedMask4e = M2ST->usedMask4e | (u8)(1 << M2ST->type);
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
    u32 w = *(u32*)M2ST;
    u8 b8e = M2ST->paletteSlot;
    u8 b48;
    if (M2ST->type == 5 || M2ST->type == 6)
        b48 = M2ST->roomId;
    func_02015af8(data_0212c858, buf16, 0x10);
    func_02015af8(data_0212c7f0, buf32, 0x20);
    func_02015ae4(0, ST, 0xa0);
    *(u32*)M2ST = w;
    func_02015af8(buf32, data_0212c7f0, 0x20);
    M2ST->gate = Mode2_FaceBlocked();
    M2ST->stageIdx7 = M2ST->b2 != 0 ? 4 : M2ST->type;
    M2ST->arr58[0] = M2ST->arr58[1] = M2ST->arr58[2] = M2ST->arr58[3] = 9;
    M2ST->arr60[0] = M2ST->arr60[1] = M2ST->arr60[2] = M2ST->arr60[3] = 0x28;
    M2ST->arr64[0] = M2ST->arr64[1] = M2ST->arr64[2] = M2ST->arr64[3] = 6;
    M2ST->bgmId = 0xffff;
    if (M2ST->mode != 0)
        M2ST->type = Rand32() & 3;
    func_02015af8(buf16, data_0212c858, 0x10);
    M2ST->paletteSlot = b8e;
    if (M2ST->type == 5 || M2ST->type == 6)
        M2ST->roomId = b48;
    M2ST->flag6d = 1;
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
    if (M2ST->state6e >= 2) return;
    if (M2ST->pad5 != 0) return;
    cur = M2ST->bgmId;
    if (cur == 0x1a1) return;
    if (M2ST->type >= 5) {
        if (M2ST->type == 5) v = g_021036F8[M2ST->roomId];
        else v = g_0210371C[g_02103DA4[M2ST->stageIdx7][M2ST->roomId].rec->paletteId];
    } else v = g_021036DC[M2ST->stageIdx7];
    if (M2ST->override24 != 0) v = 0x1a9;
    if (M2ST->override51 != 0) v = 0x1aa;
    if (cur == (u16)v) return;
    if (cur == 0xffff) v = (u16)v; else func_02076fe0(0x80080000);
    M2ST->bgmId = v;
    func_02076fe0(v);
}

// 0x020498E0: pick the palette slot for the current stage/room combination.  The stage
// byte st[1] selects a 4-byte-stride row, the room byte st[0x48] a record inside it with
// 8-byte stride, and the palette is the byte at +1 of that record.
// rom: 0x020498e0 Mode2_PaletteByType
extern "C" void Mode2_PaletteByType(void) {
    volatile M2St* st = M2ST;
    u8 s;
    st->paletteSlot = 0;
    s = st->type;
    if (s < 5) return;
    switch (g_02103DA4[s][st->roomId].rec->paletteId) {
    case 7:  st->paletteSlot = 1; break;
    case 8:  st->paletteSlot = 2; break;
    case 6:  st->paletteSlot = 3; break;
    case 9:  st->paletteSlot = 4; break;
    case 10: st->paletteSlot = 5; break;
    case 11: st->paletteSlot = 6; break;
    case 12: st->paletteSlot = 7; break;
    case 13: st->paletteSlot = 8; break;
    case 14: st->paletteSlot = 9; break;
    }
}

// rom: 0x020499c8 func_020499c8
extern "C" int func_020499c8(void)
{
    _ZN9SoundData18loadStreamFilesForEt(data_021036c8[M2ST->roomId]);
    return _ZN9SoundData10markStreamEi(data_021036c8[M2ST->roomId]);
}
// rom: 0x02049a00 func_02049a00
extern "C" void func_02049a00(void)
{
    _ZN9SoundData12unmarkStreamEi(data_021036b6[M2ST->roomId]);
}
