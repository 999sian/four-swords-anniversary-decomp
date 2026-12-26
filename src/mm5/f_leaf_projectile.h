#pragma once
// Names for a boss's projectiles in f_leaf.cpp: its update function and the states that runs.
#include "../carve/item_pickup.h"

// LeafActor::param of a projectile. Its state is this + 1, after Leaf_ProjectileInit in state 0.
enum {
    PROJECTILE_ENERGY_BALL = 0,         // handles its own hits, in Leaf_EnergyBallTick
    PROJECTILE_HOMING_SHOT = 1,
    PROJECTILE_BLAST_WAVE = 2,
    PROJECTILE_BARRIER_NODE = 3,
    PROJECTILE_ORBIT_FOLLOWER = 4
};

// LeafActor::hitStatus: PROJECTILE_HIT, and what hit the projectile
enum {
    PROJECTILE_HIT = 0x80,
    PROJECTILE_HIT_TYPE = 0x7f,         // mask of the HIT_TYPE_ values
    HIT_TYPE_TOUCH = 0,                 // a player ran into it
    HIT_TYPE_1 = 1,
    HIT_TYPE_4 = 4,                     // these three always have the same effect on projectiles
    HIT_TYPE_8 = 8,
    HIT_TYPE_12 = 12
};

enum {
    ENTITY_SHOCK_EFFECT = 0x55,         // subkind SHOCK_LIGHT; LeafActor::target is the shocked player
    SHOCK_LIGHT = 1,
    PLAYER_SHOCKED = 0x400              // En_flags
};

enum {
    BARRIER_PARENT_VULNERABLE = 5,      // the parent's state in which barrier nodes take damage
    BARRIER_HIT_DAMAGE = 4,
    BARRIER_HIT_FLASH = 0x10,
    SFX_BARRIER_HIT = 0x2d
};

#define gProjectileStateFns    data_020dcb48    // by LeafActor::state
#define Leaf_ProjectileUpdate  Cls_020dc918_vf15
#define Item_SpawnAt           func_020769d4    // (actor, ItemPickup): the item appears where the actor is
#define Actor_SpawnObject      F_02076858       // (type, subtype, param): null when there's no room for it
