#ifndef MAP_DEBRIS_H
#define MAP_DEBRIS_H
// The debris thrown up on the map screen while area 5 appears (func_0207a3e4 in mm5/d_phase.cpp spawns it):
// map object 0x19, Chime_DispatchF, Chime_EnterF and Chime_TickF in g_0206dc1c.cpp.

struct MapDebris {
    unsigned char  pad00[0x0b];
    unsigned char  piece;               // +0x0b  MapDebrisPiece
    unsigned char  pad0c[0x0b];
    unsigned char  angle;               // +0x17  256 to the turn; map object 0x1b only
    unsigned char  pad18[3];
    unsigned char  spriteBank;          // +0x1b
    unsigned int   visible : 2;         // +0x1c
    unsigned int   : 12;
    unsigned int   priority : 2;
    unsigned int   palette : 4;
    unsigned int   basePalette : 4;     // the palette to use when it isn't changed for an effect
    unsigned int   : 6;
    unsigned int   mode : 2;
    unsigned char  pad20[0x12];
    short          x;                   // +0x32
    short          pad34;
    short          y;                   // +0x36
};

enum MapDebrisPiece {
    DEBRIS_LEFT = 0,
    DEBRIS_RIGHT = 1,
    DEBRIS_RIGHT_HIGH = 2,
    DEBRIS_LEFT_HIGH = 3,
    DEBRIS_UNSEEN = 7                   // spawned with the last step; only waits and goes
};

enum {
    MAP_DEBRIS_SPRITE_BANK = 0xb1,
    MAP_DEBRIS_PALETTE = 7,
    MAP_DEBRIS_UNSEEN_FRAMES = 90
};

// Frames since the top of each piece's arc, by piece; Chime_EnterF starts them at -10.
#define gMapDebrisTime ((s32*)g_02171d24)

// Map object 0x1b (Chime_DispatchH, Chime_EnterH, Chime_ArcH) has the same layout and the same counters. It circles
// a point of the map; Name5_PhaseMachine (mm5/c_mainmode5_update.cpp) spawns pieces 1 to 3, twice.
enum {
    MAP_ORBIT_SPRITE_BANK = 0xb0,
    MAP_ORBIT_PALETTE = 6,
    MAP_ORBIT_FRAMES = 0x400
};

#endif
