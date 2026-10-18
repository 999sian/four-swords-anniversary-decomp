// ============================================================================
// Four Swords Anniversary Edition (DSiWare ARM9)
// Unit: src/carve/g_2062bb8.cpp (ROM 0x02062BB8..0x02062E20)
// Stage Spawner / Switch-Triggered Enemy Wave Controller
// ============================================================================

extern "C" void* state_handlers_020d9f38[];
#include "region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

struct StageSpawnerActor {
    /* 0x00 */ u8   pad00[9];
    /* 0x09 */ u8   entityKind;     // +0x09: entity subtype (9, 0x70, 0x71)
    /* 0x0A */ u8   variant;        // +0x0A: 0xFF skips switch wait
    /* 0x0B */ u8   pad0B[9];
    /* 0x14 */ u8   state;          // +0x14: primary state index (0..4)
    /* 0x15 */ u8   pad15;
    /* 0x16 */ u8   announceFlag;   // +0x16: non-zero plays stage cue 0x1A1
    /* 0x17 */ u8   maxSpawnCount;  // +0x17: capped by spawn table entry count
    /* 0x18 */ u8   pad18[0x1A];
    /* 0x32 */ s16  durationTimer;  // +0x32: initial parameter (x60 frames), then countdown
    /* 0x34 */ u8   pad34[2];
    /* 0x36 */ s16  entryIndex;     // +0x36: low byte selects spawn table entry
    /* 0x38 */ u8   pad38[0x1A];
    /* 0x52 */ u8   roomSlot;       // +0x52: room/area index into g_02134954
    /* 0x53 */ u8   pad53[0x11];
    /* 0x64 */ u16  activeMask;     // +0x64: bitmask of active spawned children
    /* 0x66 */ u8   pad66[2];
    /* 0x68 */ u32  triggerMask;    // +0x68: required switch bitmask from Pad_BitMask()
    /* 0x6C */ u8   pad6C[4];
    /* 0x70 */ u16* spawnTable;     // +0x70: pointer to 4-halfword spawn records
};

struct StageGlobalInfo {
    /* 0x00 */ u8  pad00[0x26];
    /* 0x26 */ u16 pendingCueId;    // +0x26: queued audio cue ID (0x1A1)
    /* 0x28 */ u8  pad28[0x2A];
    /* 0x52 */ u8  clearedWaves;    // +0x52: incremented when subtype 9 triggers
};

typedef void (*SpawnerStateHandler)(void*);

#define Spawner_Dispatch       func_02062bb8
#define Spawner_Init           func_02062bd4
#define Spawner_WaitTrigger    func_02062ce4
#define Spawner_SpawnInitial   func_02062d90
#define Spawner_MaintainWave   func_02062dc4

extern "C" void Spawner_Dispatch(void* self);
extern "C" void Spawner_Init(StageSpawnerActor* this_);
extern "C" void Spawner_WaitTrigger(StageSpawnerActor* this_);
extern "C" void Spawner_SpawnInitial(StageSpawnerActor* this_);
extern "C" void Spawner_MaintainWave(StageSpawnerActor* this_);

extern "C" u16* GetEntryField(u8 roomSlot, u8 entryIdx);
extern "C" void _Z12GetCachedRotttt(u16 a, u16 b, u16 c);
extern "C" u32 Rand_Spread(u16 v);
extern "C" u32 Pad_BitMask(void);
extern "C" void a5_sound(u32 id);
extern "C" void Ctx_Spawn(StageSpawnerActor* this_, u32 delay);
extern "C" u32 g_02134954[];
extern "C" StageGlobalInfo g_stageInfo;

// rom: 0x2062bb8 func_02062bb8
#define EXTERN_C_DECL extern "C"

extern "C" void Spawner_Dispatch(void* self)
{
    ((SpawnerStateHandler*)state_handlers_020d9f38)[((StageSpawnerActor*)self)->state](self);
}

// rom: 0x2062bd4 func_02062bd4
extern "C" void Spawner_Init(StageSpawnerActor* this_)
{
    s16 a = this_->durationTimer;
    s16 b = this_->entryIndex;
    u16* p;
    u16 n;
    this_->state = 1;
    this_->announceFlag = a;
    this_->durationTimer = a * 60;
    p = GetEntryField(this_->roomSlot, b & 0xff);
    this_->spawnTable = p;
    n = 0;
    while (p[0] != 0xffff) {
        if ((u16)((u16)((p[0] & 0xe000) >> 13) + 0xfffe) <= 1)
            _Z12GetCachedRotttt(((p[2] & 0xfc0) >> 6) + (p[3] & 0xfc0), (p[2] & 0x3f) + 1, (p[3] & 0x3f) + 1);
        p += 4;
        n++;
    }
    if (this_->maxSpawnCount == 0 || n < this_->maxSpawnCount)
        this_->maxSpawnCount = n;
    if (this_->variant == 0xff) {
        this_->state++;
        return;
    }
    this_->triggerMask = Pad_BitMask();
}

// rom: 0x2062ce4 func_02062ce4
extern "C" void Spawner_WaitTrigger(StageSpawnerActor* this_)
{
    u32 m = this_->triggerMask;
    if (m != (m & g_02134954[this_->roomSlot]))
        return;
    if (this_->entityKind != 0x70 && this_->entityKind != 0x71) {
        a5_sound(0x80020000);
        a5_sound(0x800d01a7);
    }
    if (this_->announceFlag) {
        if (this_->entityKind != 0x70 && this_->entityKind != 0x71) {
            a5_sound(0x1a1);
            g_stageInfo.pendingCueId = 0x1a1;
        }
        if (this_->entityKind == 9)
            g_stageInfo.clearedWaves++;
    }
    this_->state = 2;
}

// rom: 0x2062d90 func_02062d90
extern "C" void Spawner_SpawnInitial(StageSpawnerActor* this_)
{
    if (Rand_Spread(this_->activeMask) >= this_->maxSpawnCount) {
        this_->state = 3;
        return;
    }
    Ctx_Spawn(this_, 0);
}

// rom: 0x2062dc4 func_02062dc4
extern "C" void Spawner_MaintainWave(StageSpawnerActor* this_)
{
    if (Rand_Spread(this_->activeMask) < this_->maxSpawnCount)
        Ctx_Spawn(this_, 0x5a);
    if (this_->durationTimer == 0)
        return;
    this_->durationTimer--;
    if (this_->durationTimer == 0)
        this_->state = 4;
}
