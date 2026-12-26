// The enemy that chases a player, holds on to them and drains their health (g_0202fd78.cpp).
#ifndef ATTACH_ENEMY_H
#define ATTACH_ENEMY_H

// AttachActor::state
enum {
    ATTACH_STATE_CHOOSE = 1,        // picks chasing or wandering
    ATTACH_STATE_CHASE = 2,
    ATTACH_STATE_WANDER = 3,
    ATTACH_STATE_LATCHED = 4
};

enum {
    ATTACH_TURN_FRAMES = 0x2d,      // wandering: frames between turns
    ATTACH_WANDER_SPEED = 0x60,
    ATTACH_COLLISION_FREE = 0x21ff, // +0x5C while it isn't holding on to a player
    ATTACH_BOTH_LAYERS = 0xc000,    // +0x50
    ATTACH_DAMAGE_PERIOD = 120,     // frames
    ATTACH_DAMAGE = 4,              // half a heart
    ATTACH_HURT_COOLDOWN = 16,      // given to the player, +0x3D
    ATTACH_HIT_CODE = 0xa4,         // given to the player, +0x41
    ATTACH_THROWN_COOLDOWN = 0xf4,  // -12, its own +0x3D once shaken off
    ATTACH_THROWN_FRAMES = 16,      // its own knockback, +0x42
    ATTACH_TILE_THROWN = 4          // + 1 facing the other way
};

// The player record's +0x36
enum {
    PLAYER_FLAG_1 = 1,              // the enemy waits while it's set
    PLAYER_FLAGS_NO_LATCH = 0xc80   // states in which it can't hold on to the player
};

#define gKeysPressed data_0212c58c  // by player

#endif
