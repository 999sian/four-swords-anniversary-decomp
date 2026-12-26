// The tag over each player that counts up to the rupees they have (s08_actor.cpp): func_02058460 sets it up,
// Ms_TickN counts, and five digits hang from it (Ms_Move).
#pragma once

struct MsAct;

struct RupeeTagDisplay {        // as MsFlags
    unsigned int mode : 2;      // 0 = hidden
    unsigned int      : 12;
    unsigned int f14  : 2;
    unsigned int      : 14;
    unsigned int f30  : 2;
};

// An MsAct, as the tag uses it.
struct RupeeTag {
    unsigned char   pad00[0x0b];
    unsigned char   player;         // +0x0b
    unsigned char   pad0c[8];
    unsigned char   state;          // +0x14
    unsigned char   pad15[7];
    RupeeTagDisplay display;        // +0x1c
    unsigned char   pad20[0x12];
    short           x;              // +0x32
    unsigned char   pad34[0x20];
    MsAct*          playerActor;    // +0x54
    unsigned char   pad58[8];
    int             rupees;         // +0x60  what it counts up to
    int             shownRupees;    // +0x64
};

// Frames of the tag's sprite. While the player is above the screen's edge, the ones 5 later are used.
enum {
    RUPEE_TAG_FRAME_PLAYER = 2,         // one per player
    RUPEE_TAG_FRAME_LOCAL = 6,          // this console's own player in a wireless game
    RUPEE_TAG_FRAME_PLAYER_EDGE = 7,
    RUPEE_TAG_FRAME_LOCAL_EDGE = 11
};

enum {
    SPRITE_RUPEE_TAG = 18,              // its index in gSpriteResource
    FRAME_PALETTE_2 = 0x0a,             // where a frame keeps the palettes of its second and third sprite
    FRAME_PALETTE_3 = 0x0f,
    FRAME_OWN_PALETTE = 0x80,
    PALETTE_PLAYER_COLORS = 8           // one palette per player colour from here on
};

// Actor type 13, by subtype
enum {
    ACTOR_RESULTS = 13,
    RESULTS_DIGIT_1 = 3,
    RESULTS_DIGIT_10 = 4,
    RESULTS_DIGIT_100 = 5,
    RESULTS_DIGIT_1000 = 6,
    RESULTS_DIGIT_10000 = 7
};

// The sprites' data: a table of offsets, one per sprite, to tables of offsets, one per frame.
#define gSpriteResource             data_02171e1c
#define SPRITE_FRAME(frames, frame) (gSpriteResource + ((u32*)(frames))[frame])

#define gPlayerActors               g_0212ced8
#define gLocalPlayer                data_0212c504
#define gPlayerRupees               ((u32*)(g_0212c7c8 + 0xc))
#define PLAYER_PALETTE(player)      ((g_0212ceb0[player].f8B_2 + PALETTE_PLAYER_COLORS) | FRAME_OWN_PALETTE)
#define RupeeTag_FollowPlayer(tag)  f20583e4((MsAct*)(tag))
#define Obj_SetFrame                ((void (*)(MsAct*, int))Obj_SetTile)
