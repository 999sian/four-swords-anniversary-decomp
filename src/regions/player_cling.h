// The effect that clings to a player (object 0x55, variant 1), and the player fields it uses.
// These are macros and not a struct because struct members let mwcc reuse loads that the original repeats.
#ifndef PLAYER_CLING_H
#define PLAYER_CLING_H

#define ACTOR_VARIANT(a)      ((a)[0xa])            // on a player: player index; on the effect: bit 7 = display only
#define ACTOR_X(a)            (*(s16*)((a) + 0x32))
#define ACTOR_Y(a)            (*(s16*)((a) + 0x36))
#define ACTOR_Z_WORD(a)       (*(u32*)((a) + 0x38))
#define ACTOR_FACING(a)       ((a)[0x2a] >> 1)      // 0..3
#define ACTOR_HURT_TIMER(a)   ((a)[0x3d])
#define ACTOR_HIT_CODE(a)     ((a)[0x41])           // 0x80 | code once something touched it
#define ACTOR_TOUCHED_BY(a)   (*(u8**)((a) + 0x4c))
#define ACTOR_LAYER(a)        (*(u16*)((a) + 0x50)) // map layer: 0x4000 or 0x8000
#define CLING_DAMAGE_TIMER(a) ((a)[0x17])
#define CLING_PRESS_COUNT(a)  ((a)[0x18])
#define CLING_PLAYER(a)       (*(u8**)((a) + 0x58))
#define CLING_FRAMES_LEFT(a)  (*(u16*)((a) + 0x64))

enum {
    PLAYER_FLAG_CLING     = 0x400,   // a clinging effect is attached
    PLAYER_FLAGS_NO_CLING = 0x1810,  // states that end it
    ACTOR_DISPLAY_ONLY    = 0x80,
    ACTOR_WAS_HIT         = 0x80,
    KIND_PLAYER_EFFECT    = 0x55,
    CLING_VARIANT         = 1,
    CLING_DAMAGE_PERIOD   = 120,
    CLING_DAMAGE          = 4,       // half a heart
    CLING_PRESSES_TO_FREE = 30
};

// Variant 0 holds the player: it stands in for them (the camera follows it) until a hit or another player ends it.
#define ACTOR_STATE(a)        ((a)[0x14])
#define PLAYER_ACTION(a)      EN_DIRTY(a)            // what the player is busy with, 0 = nothing
#define PLAYER_ACTOR(a)       (*(u8**)(En_fxTable + ACTOR_VARIANT(a) * 0x94))
#define camera_target         (*(u8**)data_0212c648)
#define local_player          (data_0212c504[0])     // in a wireless game

enum {
    PLAYER_FLAG_HELD      = 0x800,   // a holding effect is attached
    PLAYER_FLAG_READING   = 0x1000,  // the player has a message box open
    PLAYER_FLAGS_NO_HOLD  = 0x1881,  // states in which it can't take the player
    PLAYER_ACTION_HELD    = 0xd,
    PLAYER_STATE_NORMAL   = 1,
    HOLD_VARIANT          = 0,
    HIT_CODE_MASK         = 0x7f     // ACTOR_HIT_CODE: 0 = touched by a player
};

#define Player_AddHealth    func_02025d9c
#define Actor_Spawn         F_02076858
#define cling_offset_x      ((s8*)(void*)data_020dbb60)  // by facing
#define player_keys_pressed g_pflagB                     // by player index

#endif
