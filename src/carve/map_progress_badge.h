#ifndef MAP_PROGRESS_BADGE_H
#define MAP_PROGRESS_BADGE_H
// World-map progress badge sprite (map object 0x46, variant 0x21: Chime_DispatchN /
// Chime_EnterN / Chime_TickN in g_0206dc1c.cpp), spawned by mm5_sliceB.cpp when the
// cursor selects Area 4 (extra mode A), Area 5 (extra mode B), or Area 6 (Vaati's Palace).

struct MapProgressBadge {
    unsigned char  pad00[0x0a];
    unsigned char  baseTile;        // +0x0a  first animation/tile index for this badge
    unsigned char  areaSlot;        // +0x0b  MapBadgeAreaSlot (0=area 4, 1=area 5, 2=area 6)
    unsigned char  pad0c[0x08];
    unsigned char  state;           // +0x14  0 = enter (Chime_EnterN), 1 = tick (Chime_TickN)
    unsigned char  pad15[2];
    unsigned char  timer;           // +0x17  frames until visible (12 in Chime_TickN)
    unsigned char  pad18[3];
    unsigned char  spriteBank;      // +0x1b  0xb4 in Chime_TickN
    unsigned int   visible : 2;     // +0x1c  bits  0..1 (0 = hidden, 1 = shown)
    unsigned int   : 12;
    unsigned int   priority : 2;    // +0x1c  bits 14..15
    unsigned int   palette : 4;     // +0x1c  bits 16..19
    unsigned int   basePalette : 4; // +0x1c  bits 20..23
    unsigned int   : 6;
    unsigned int   mode : 2;        // +0x1c  bits 30..31
    unsigned char  pad20[0x12];
    unsigned short x;               // +0x32  screen X coordinate
    unsigned short pad34;
    unsigned short y;               // +0x36  screen Y coordinate
};

// Stage progress block at g_0212c7c8 (player count + four 8-byte player progress records).
struct MapPlayerProgress {
    unsigned int  flags;            // +0x00  MapProgressFlag bits
    unsigned char pad04;
    unsigned char keys;             // +0x05  2 bits per story stage (0..3: none/silver/golden/hero)
    unsigned char pad06[2];
};

struct MapStageProgress {
    unsigned char     playerCount;  // +0x00
    unsigned char     pad01[0x27];
    MapPlayerProgress players[4];   // +0x28  (0x0212c7f0)
};

enum MapBadgeAreaSlot {
    MAP_BADGE_AREA_4 = 0,           // extra mode A (stage 5)
    MAP_BADGE_AREA_5 = 1,           // extra mode B (stage 6)
    MAP_BADGE_AREA_6 = 2            // Vaati's Palace (stage 2)
};

// Bits of MapPlayerProgress::flags (see Mode2_UpdateHp in s6_mode2_tail.cpp).
enum MapProgressFlag {
    PROGRESS_AREA6_CLEARED = 0x00000008, // cleared Area 6 (stage type 2)
    PROGRESS_AREA5_TIER1   = 0x00002000, // Area 5 progress tier 1
    PROGRESS_AREA5_TIER2   = 0x00004000, // Area 5 progress tier 2
    PROGRESS_AREA4_TIER1   = 0x00040000, // Area 4 progress tier 1
    PROGRESS_AREA4_TIER2   = 0x00080000, // Area 4 progress tier 2
    PROGRESS_AREA6_MODE1   = 0x00800000, // cleared Area 6 on Golden Key (mode 1)
    PROGRESS_AREA6_MODE2   = 0x01000000  // cleared Area 6 on Hero's Key (mode 2)
};

enum MapBadgeTile {
    BADGE_OAM_HIDDEN               = 0,
    BADGE_OAM_PALETTE              = 0,
    BADGE_OAM_PRIORITY             = 3,
    BADGE_OAM_MODE                 = 1,
    BADGE_TILE_AREA6_CLEARED_BASE  = 3, // added to (bestKey - 1) when all players cleared Area 6
    BADGE_TILE_AREA6_MODE1_BASE    = 5, // added to (bestKey - 1) when all players cleared mode 1
    BADGE_TILE_AREA6_ALL_CLEARED   = 8  // tile offset when all players cleared mode 2
};

#define gMapBadgePosX           data_020dade8   // { 0xa0, 0xbc, 0xa0 }
#define gMapBadgePosY           data_020dade0   // { 0x5c, 0x5c, 0x1c }
#define gMapStageProgress       ((MapStageProgress*)g_0212c7c8)
#define gMapPlayerCount         g_0212c7c8[0]   // matches Chime_CountPlayersWith's u8[] access for CSE
#define Players_GetBestKey      Mode2_FaceCount // best key (0..3) all players hold across all 3 stages
#define Players_CountWithFlag   Chime_CountPlayersWith

#endif
