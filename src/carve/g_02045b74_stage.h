#ifndef G_02045B74_STAGE_H
#define G_02045B74_STAGE_H

extern "C" unsigned char data_0212c5ec[];        // saved stage record
extern "C" unsigned short data_0212c540;
extern "C" unsigned int data_0212c54c;
extern "C" unsigned int data_0212c558;

// g_0212c7c8 view
struct StageState {
    unsigned char unk00, kind;
    unsigned char pad02[6];
    union { unsigned int stage; unsigned int totalRupees; };      // +0x08  all players' together
    union { unsigned int rec[4]; unsigned int rupees[4]; };       // +0x0c  each player's
    unsigned int timer;
    unsigned char pad20[6];
    union { unsigned short unk26; unsigned short bgmId; };        // +0x26
    unsigned char pad28[0x28];
    unsigned char count;
    unsigned char pad51;
    unsigned char unk52;
    unsigned char pad53[5];
    union { unsigned char b58[4]; unsigned char item[4]; };       // +0x58  what each player holds
    union { unsigned char v5c[4]; unsigned char keys[4]; };       // +0x5c
    union { unsigned char b60[4]; unsigned char health[4]; };     // +0x60  8 a heart
    union { unsigned char b64[4]; unsigned char maxHearts[4]; };  // +0x64
    union { unsigned char b68[4]; unsigned char rupeeShards[4]; };  // +0x68
    unsigned char unk6c;
    union { unsigned char flags6d; unsigned char markerFlags; };  // +0x6d  LOCAL_MARKER_* (s08_local_marker.h)
    unsigned char ready6e;
    unsigned char seen6f;
    unsigned char pad70[0x10];
    union { unsigned short unk80; unsigned short placeX; };       // +0x80  the map screen's place marker, both 0 = none
    union { unsigned short unk82; unsigned short placeY; };       // +0x82
    unsigned char pad84[8];
    union { unsigned char loaded; unsigned char restarting; };    // +0x8c  the stage is started again, from gSavedProgress
};

// data_0212c5ec
struct SavedStage {
    unsigned int stage;
    unsigned int rec[4];
    unsigned char b14[4];
    unsigned char b18[4];
    unsigned char b1c[4];
    unsigned char b20[4];
    unsigned char bits[4];
    unsigned char count;
};

// data_0212c5ec: what the players had when they started the stage, to start it again with
struct SavedProgress {
    unsigned int totalRupees;
    unsigned int rupees[4];
    unsigned char rupeeShards[4];
    unsigned char item[4];
    unsigned char health[4];
    unsigned char maxHearts[4];
    unsigned char upgrades[4];      // PlayerUpgrades, 2 bits each
    unsigned char count;            // StageState::count
};

// En_table record +0x3e: levels 0-2 (see item_pickup.h)
struct PlayerUpgrades { unsigned char a : 2; unsigned char defense : 2; unsigned char c : 2; };
struct PlayerUpgradesRecord {
    unsigned char pad00[0x3e];
    PlayerUpgrades upgrades;
    unsigned char pad3f[0x55];
};

#define gStageState      ((StageState*)g_0212c7c8)
#define gSavedProgress   ((SavedProgress*)data_0212c5ec)
#define gPlayerUpgrades  ((PlayerUpgradesRecord*)En_table)

enum { STAGE_PLAYERS = 4, BGM_NONE = 0xffff, STAGE_MARKER_OFF = 1 };
enum { SUB_MODE_MAP = 6 };      // the sub screen's map (src/state/c2_Screen6.cpp)

#define Display_Reset       func_0202a60c   // clears the sprites, the BG palette and the BG maps' buffers
#define TilePool_Clear      func_0202a5f4   // frees everything func_0202a568's allocator gave out
#define SubMode_Set         func_020827a8   // (subMode): leaves the sub screen's current one and enters this

extern "C" void func_02015b10(...);
// MI_CpuClear32-style wrapper
static inline void Stage_CpuClear32(void* dest, unsigned int size) { func_02015b10(0, dest, size); }
static inline void Stage_CpuFill32(void* dest, unsigned int data, unsigned int size) { func_02015b10(data, dest, size); }
static inline void Stage_CpuClear32b(void* dest, unsigned int size) { Stage_CpuFill32(dest, 0, size); }

// En_table record +0x3e
struct PFlags { unsigned char a : 2; unsigned char b : 2; unsigned char c : 2; };
struct StagePlayer {
    unsigned char pad00[0x3e];
    PFlags flags;
    unsigned char pad3f[0x55];
};

#endif
