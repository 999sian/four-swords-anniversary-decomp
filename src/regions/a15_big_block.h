#pragma once
// The blocks of a15_entity.cpp, which come in three sizes, and what's left of one when it breaks.
// Include after a15_entity.h.
#include "../carve/item_pickup.h"

// Ent::f0A
enum BlockSize {
    BLOCK_2X2 = 0,                      // in 16-pixel tiles
    BLOCK_3X3 = 1,
    BLOCK_4X4 = 2
};

enum { OBJECT_EFFECT = 15, EFFECT_BLOCK_BREAKS = 14 };      // Actor_Spawn's class, and the kind
enum { SFX_BLOCK_2X2_BREAKS = 0x6b, SFX_BLOCK_3X3_BREAKS = 0x6c, SFX_BLOCK_4X4_BREAKS = 0x6d };

enum {
    ANGLE_MASK = 0x1f,                  // a turn has 32 steps
    ANGLE_STILL = 0x80,                 // in Ent::f2B with an angle: func_0204fd40 doesn't move it that way
    BLOCK_ITEM_KINDS = 32
};

// Where the items come out, x and y from the block's middle
#define sBlock2x2ItemOffsets  data_020da86a     // 4 items
#define sBlock3x3ItemOffsets  data_020da872     // 5
#define sBlock4x4ItemOffsets  data_020da87c     // 6
#define sBlockItems           data_020da8d4     // ItemPickup: BLOCK_ITEM_KINDS of them, one is picked at random

#define PIXELS(n)             ((n) * 0x10000)   // as 16.16 fixed point

#define Actor_Spawn           F_02076858        // (class, kind, variant)
#define Ent_CopyPosition      Ent_RecalcBox     // (from, to)
#define Ent_PlaySfxAt         L_02085f98
