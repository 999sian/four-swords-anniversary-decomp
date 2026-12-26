// The boss of 0x0202DB00-0x0202E904 (regiona26_c.cpp, regiona26_d.cpp): it floats on up to three parts and sinks
// a step for each one the players destroy; on the ground it can be hurt, then it rises and grows them back.
#pragma once

enum { ENTITY_BOSS_PART = 0x29 };

// Its state (+0x14), which indexes data_020d0068. These are the entrance's.
enum {
    FLOAT_BOSS_START = 0,
    FLOAT_BOSS_APPEAR = 1,          // plays its first animation, the players held still
    FLOAT_BOSS_WAIT_PLAYERS = 2,
    FLOAT_BOSS_RISE = 3,
    FLOAT_BOSS_GROW_PARTS = 4,
    FLOAT_BOSS_READY = 5            // a last pause before it attacks
};

// Its timer (+0x17) in FLOAT_BOSS_GROW_PARTS, counting down from 50: when each part grows
enum {
    FLOAT_BOSS_PART_1_TIME = 48,
    FLOAT_BOSS_PART_2_TIME = 24,
    FLOAT_BOSS_PART_3_TIME = 0,
    FLOAT_BOSS_READY_TIME = 60      // frames in FLOAT_BOSS_READY
};

// FLOAT_BOSS_RISE again after this one: it grows its parts back as in the entrance
enum { FLOAT_BOSS_GROUNDED = 0x10 };

// Its +0x7F: not 0 from the hit that destroys a part until it's back up
enum { FLOAT_BOSS_SUNK = 0x80 };    // it has come down to the height for the parts it has left

enum {
    FLOAT_BOSS_MAX_HEIGHT = -0x40,          // in pixels, up is negative
    FLOAT_BOSS_REGROW_2_HEIGHT = -0x21,     // a pixel above gFloatBossHeights[1]: its second part grows back
    FLOAT_BOSS_REGROW_3_HEIGHT = -0x31,
    FLOAT_BOSS_GRAVITY = 0x1800,
    FLOAT_BOSS_RISE_SPEED = 0x8000,         // half a pixel per frame
    FLOAT_BOSS_GROUNDED_TIME = 240,
    FLOAT_BOSS_SUNK_TIME = 180,             // frames it stays down before it rises
    FLOAT_BOSS_RISEN_TIME = 90,             // frames it waits at the top before it attacks again
    FLOAT_BOSS_ANIM_GROUNDED = 2
};

#define FLOAT_BOSS_MUSIC 0x19c

#define FloatBoss_GrowParts func_0202de80
#define FloatBoss_TickPartLost Node_Scatter

#define gFloatBossHeights       data_020cffb0   // where it floats, by how many parts it has
#define gFloatBossAttacks       data_020cffd4   // what starts each of its actions, by the high half of +0x76

#define Obj_Fall                L_020856cc      // (actor, gravity): 0 once it's on the ground
#define Obj_SetAnim             L_020859e0      // (actor, animation)
#define Obj_Animate             L_02085980
#define Ent_SpawnEnemy          func_0204bd80   // (kind): null when there's no room for it
#define Ent_CopyPosition        Ent_RecalcBox   // (from, to)
