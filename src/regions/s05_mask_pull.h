#ifndef S05_MASK_PULL_H
#define S05_MASK_PULL_H

// Names for Obj_chooseDir (0x0203EF24): players pulling the mask off actor 0x20.
// The accessors stay macros over the offsets: s05_obj.h declares these bytes as raw arrays.
#define OBJ_LAYER(o)        (*(u16*)((u8*)(o) + 0x50))  // the top two bits are the floors it is on
#define PULL_FRAMES(o)      (*(u8*)((u8*)(o) + 0x71))   // frames pulled in the same direction
#define PULL_DIR(o)         (*(u8*)((u8*)(o) + 0x72))   // that direction, or PULL_NONE

#define gPlayerCount        g_count_0212c7c8
#define sPullShakeX         data_020d2a80               // -1, 1, 1, -1
#define Ent_DirectionTo     func_0204fdf0_2             // 0..31, from the first to the second
#define Actor_Spawn         func_0204bd80

enum {
    PLAYER_RECORD_SIZE = 0x94,
    // EnRec::flags bits that don't count as pulling. Bit 0 is set while the item's own actor is
    // out, bit 1 picks one of its two modes; the others are not known.
    PULL_IGNORED_FLAGS = 0xd2,

    PULL_NONE = 0xff,
    PULL_REACH = 0xc,               // how far off the object's row or column a player may stand
    PULL_FRAMES_NEEDED = 30,

    ACTOR_MASKED = 0x20,            // type 0: the enemy, type 1: its mask flying off
    MASKED_TYPE_MASK = 1,
    MASKED_STATE_UNMASKED = 7,
    MASKED_KIND_UNMASKED = 6,       // Obj::kind once the mask is gone
    UNMASKED_ROWS = 4               // animation rows without the mask follow the four with it
};

#endif
