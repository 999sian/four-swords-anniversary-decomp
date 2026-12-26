#pragma once
// The eight orbs that circle a boss (Ent_spawn_sparkles spawns them, a13_p7.cpp moves the boss meanwhile),
// and the energy balls they turn into. Their FollowActor::follow is the boss.

enum { ENTITY_ENERGY_BALL = 0x11 };     // Cls_020dc918_vf17

// FollowActor::variant of an orb: ORB_PLAIN, or 1 + the player it belongs to
enum { ORB_PLAIN = 0 };

// FollowActor::orbsState of the boss
enum {
    ORBS_CIRCLING = 0,
    ORBS_PLAYER_ORB_HIT = 1,            // the boss stops moving about
    ORBS_RELEASED = 0xff                // every orb flies outwards as an energy ball
};

// FollowActor::ballFlags of an energy ball
enum {
    BALL_LEAVES_TRAIL = 1,
    BALL_HURTS_BOSS = 2
};

// FollowActor::status41: what hit the actor in this frame
enum {
    HIT_ANY = 0x80,
    HIT_FIRST_ATTACK = 0x84,            // 0x80-0x83 don't count for the orbs
    ORB_HIT_RANGE = 0x9e
};

enum {
    ORB_ANIM_PLAIN = 0,
    ORB_ANIM_PLAYER = 1,
    ORB_PALETTE_FLICKER = 3,            // every other animation frame
    ORB_PALETTE_PLAIN = 6,
    ORB_PALETTE_PLAYER = 7,             // + player
    SFX_ENERGY_BALL_HIT = 0xb4
};

// Fields that FollowActor has no name for yet
#define BOSS_ORBS_STATE(boss)   (*(unsigned char*)((unsigned char*)(boss) + 0x70))
#define BOSS_ORBS_RADIUS(boss)  (*(unsigned char*)((unsigned char*)(boss) + 0x72))  // in pixels
#define BOSS_ORBS_ANGLE(boss)   (*(unsigned char*)((unsigned char*)(boss) + 0x73))
#define BOSS_ATTACKS_LEFT(boss) ((boss)->flags18)
#define ACTOR_ANIM(actor)       (*(unsigned char*)((unsigned char*)(actor) + 0x23))
#define ACTOR_HIT_DIR(actor)    ((actor)->field3e)
#define BALL_FLAGS(ball)        ((ball)->pad0b)

#define BossOrb_Circle          func_0207fc20

#define gSineTable              data_020d7e58       // 256 steps a turn, 0x100 = 1.0
#define SINE_QUARTER_TURN       0x40                // from an angle's sine to its cosine
#define gOrbBobHeights          data_02117bb0       // -2, -3, -2, -1

#define Ent_SpawnShot           func_0204bdb8       // (kind): null when there's no room for it
#define Ent_CopyPosition        Ent_RecalcBox       // (from, to)
#define Actor_AngleTo           Ent_InheritDir      // (from, to)
#define Obj_SetAnim             Obj_SetTile
#define Game_IsWireless         _Z11Game_IsBusyv    // (context): players on several consoles
