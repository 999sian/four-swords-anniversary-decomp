#include "../region.h"
#include "stage_pick_next.h"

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
// Record the end of a stage, despite the name: count the win, set every player's progress flags, hand
// out the key they earned, then add the result to the selected save slot and save it. `playerIdx` is
// the player on this console. The result of the save stays in r0, where the caller reads it.
extern "C" void Mode2_UpdateHp(u32 playerIdx)
{
    // M2St: total the party's rupees, act[i].score player i's wins, act[i].face the keys held (two bits
    // per stage), gate the key the party is after. data_0212c7d4: each player's own rupees.
    // M2Slot: sum all rupees ever collected, best and best2 the party's and the player's own record,
    // add the stage counter summed up, tail the player's four progress bytes (M2St::bits).
    // Only the flags whose cause shows here have a name; the file select shows a mark for
    // FLAG_MODE_2, FLAG_STAGE_2B and FLAG_WINS_5_OR_RICH.
    enum {
        FLAG_WINS_10 = 4,
        FLAG_STAGE_2A = 8,
        FLAG_MODE_2 = 0x200,
        FLAG_STAGE_2B = 0x400,
        FLAG_WINS_5_OR_RICH = 0x1000,
        FLAG_HIGH_1 = 0x2000,            // from the high half of the first progress byte
        FLAG_HIGH_3 = 0x4000,
        FLAG_LOW_1 = 0x40000,            // from its two lowest bits
        FLAG_LOW_2 = 0x80000,
        FLAG_MODE_1 = 0x800000,
        FLAG_MODE_2B = 0x1000000
    };
    enum { SLOT_SIZE = 0x50, MAX_WINS = 999, MAX_RUPEES = 9999999, RICH_RUPEES = 30000 };
    M2St* stage;
    M2Slot* slot = (M2Slot*)(Slot50_table + data_02171df8[4] * SLOT_SIZE);
    M2Act8* player = &((M2Act8*)data_0212c7f0)[playerIdx];
    u8* progress = data_0212c858 + playerIdx * 4;
    u8 i;
    u32 keyGoal;
    MM06_SortInsert();      // rank the players by their rupees
    stage = (M2St*)g_0212c7c8;
    if (stage->total != 0) {
        GetGlobalContext();
        if (((int (*)(void))_Z11Game_IsBusyv)()) {
            for (i = 0; i < stage->count; i++) {
                // Mode6_ByteAt: the player's rank, 0 for the first. The limit is checked on this
                // console's own player, not on player i.
                if (((int (*)(int))Mode6_ByteAt)(i) == 0 && player->score < MAX_WINS) {
                    stage->act[i].score++;
                }
            }
        }
    }
    for (i = 0; i < stage->count; i++) {
        if (stage->type == 2) { stage->act[i].flags |= FLAG_STAGE_2A; stage->act[i].flags |= FLAG_STAGE_2B; }
        if (stage->act[i].score >= 5) stage->act[i].flags |= FLAG_WINS_5_OR_RICH;
        if (stage->act[i].score >= 10) stage->act[i].flags |= FLAG_WINS_10;
        if (stage->mode == 2) { stage->act[i].flags |= FLAG_MODE_2; stage->act[i].flags |= FLAG_MODE_2B; }
        if (stage->mode == 1) stage->act[i].flags |= FLAG_MODE_1;
        switch (stage->bits[i][0] & 3) {
        case 1:
            stage->act[i].flags |= FLAG_LOW_1;
            break;
        case 2:
            stage->act[i].flags |= FLAG_LOW_2;
            break;
        }
        // Bits 2-3 are set to 2 or 3 to go with the high half.
        switch ((stage->bits[i][0] & 0xf0) >> 4) {
        case 1:
            stage->act[i].flags |= FLAG_HIGH_1;
            stage->bits[i][0] = (u8)(stage->bits[i][0] & 0xf3) | 8;
            break;
        case 3:
            stage->act[i].flags |= FLAG_HIGH_3;
            stage->bits[i][0] = (u8)(stage->bits[i][0] & 0xf3) | 0xc;
            break;
        }
    }
    // Mode2_TimeGate: the best key the party's rupees are enough for.
    keyGoal = stage->gate;
    if (Mode2_TimeGate() >= keyGoal) Mode2_ApplyFaceDir(keyGoal);
    slot->flags = player->flags;
    slot->face = player->face;
    slot->score = player->score;
    GetGlobalContext();
    if (((int (*)(void))_Z11Game_IsBusyv)()) {
        slot->sum += data_0212c7d4[playerIdx];
    } else {
        slot->sum += stage->total;
    }
    if (slot->sum > MAX_RUPEES) slot->sum = MAX_RUPEES;
    slot->bonus += stage->bonus;
    slot->add += stage->add;
    if (slot->best < stage->total) slot->best = stage->total;
    if (slot->best2 < data_0212c7d4[playerIdx]) slot->best2 = data_0212c7d4[playerIdx];
    if (slot->sum >= RICH_RUPEES) {
        ((M2Act8*)data_0212c7f0)[playerIdx].flags |= FLAG_WINS_5_OR_RICH;
        slot->flags |= FLAG_WINS_5_OR_RICH;
    }
    func_02015af8(progress, slot->tail, 4);     // copy
    func_020a7410(data_02171df8[4]);            // save the slot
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

// Stage_PickNext: when a level is done, sets the stage and level to play next. Returns 1 if there is none, because
// the stage or the whole course is finished. In a sub area the exit the players took decides.
extern "C" int Mode2_ActorState7(void)
{
    if (gProgress->isSubArea != 0) {
        gProgress->isLastLevel = 0;
        if (gProgress->exitFlags >= EXIT_END)
            return 1;
        if (gProgress->exitFlags & EXIT_TO_LEVEL_1)
            gProgress->level = 1;
        if (gProgress->exitFlags & EXIT_START_AFRESH) {
            for (u8 i = 0; i < 4; i++) {
                gProgress->rupees[i] = 0;
                gProgress->rupeeShards[i] = 0;
                gProgress->item[i] = STARTING_ITEM;
                gProgress->health[i] = STARTING_HEALTH;
            }
            gProgress->totalRupees = gProgress->level = gProgress->fullHealthLatch = 0;
            Players_ClearKeepColors();
        }
        if (gProgress->exitFlags & EXIT_TO_NEXT_LEVEL)
            gProgress->level++;
    } else if (gProgress->stage >= STAGE_FIRST_EXTRA) {
        gProgress->level++;
        if (gProgress->level == LEVELS_PER_STAGE)
            return 1;
        for (int i = 0; i < gProgress->playerCount; i++)
            gProgress->item[i] = STARTING_ITEM;
    } else {
        gProgress->level++;
        switch (gProgress->course) {
        case COURSE_ONE_STAGE:
            if (gProgress->isLastLevel != 0)
                return 1;
            Level_UpdateIsLast();
            return 0;
        case COURSE_RANDOM_LEVELS:
            if (gProgress->isLastLevel != 0)
                return 1;
            Level_UpdateIsLast();
            if (gProgress->isLastLevel != 0)
                gProgress->stage = STAGE_FINAL;
            else
                Stage_PickRandom();
            return 0;
        case COURSE_ALL_STAGES:
            if (gProgress->isLastLevel != 0 && gProgress->stage == STAGE_FINAL)
                return 1;
            Stage_PickRandom();
            if (Level_UpdateIsLast() != 0) {
                gProgress->stage = STAGE_NONE;
                if (gProgress->level == COURSE_ALL_FINAL_LEVEL)
                    gProgress->stage = STAGE_FINAL;
                if (gProgress->stage == STAGE_FINAL)
                    return 0;
                // A last level comes from a stage whose last level wasn't played yet
                Stage_PickRandom();
                while (gProgress->stage == STAGE_FINAL || (gProgress->usedLastStages & (1 << gProgress->stage)))
                    Stage_PickRandom();
                gProgress->usedLastStages = gProgress->usedLastStages | (u8)(1 << gProgress->stage);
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
