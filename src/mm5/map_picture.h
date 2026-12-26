#pragma once
// The map screen's picture of the areas (BG 2's tilemap): areas 4 and 5 are only on it once they're open, and area 4
// looks different while it's selected.

enum { MAP_AREA_4 = 4, MAP_AREA_5 = 5, MAP_AREA_6 = 6 };

// FileFlag::lo
enum {
    PROGRESS_AREA_4_OPEN = 0x800,
    PROGRESS_AREA_5_OPEN = 0x8000
};

// The tilemaps' ids in the game's data
enum {
    MAP_PICTURE_BASIC = 0x1c4,
    MAP_PICTURE_AREA_4 = 0x1c5,
    MAP_PICTURE_AREA_4_SELECTED = 0x1c6,
    MAP_PICTURE_AREA_5 = 0x1c7,
    MAP_PICTURE_BOTH = 0x1c8,
    MAP_PICTURE_BOTH_4_SELECTED = 0x1c9
};
enum { MAP_PICTURE_OFFSET = 0x2000 };       // in BG VRAM

#define gLocalPlayer        data_0212c504
#define gPlayerProgress     data_0212c7f0
#define Map_LoadTilemap     func_02078638       // (data id, offset in BG VRAM): FileIcon_WriteBgCtrl
#define Game_IsWireless     _Z11Game_IsBusyv    // players on several consoles
