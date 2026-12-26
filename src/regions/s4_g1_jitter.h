#pragma once
// Gel (enemy kind 3, state table data_020d1880 in s4_g1.cpp): hops toward a player, clings to
// them while immobilizing them until shaken off, then hops away.
//
// Ent_main_tick's jitter table, seen as the const s8 table it is (data_020d1844, .rodata):
// eight (dx, dy) pixel pairs cycled every 4 ticks while latched onto a player.
namespace s4j { extern "C" const s8 data_020d1844[]; }

#define gGelLatchJitter      s4j::data_020d1844
#define Ent_CopyPosition     Ent_RecalcBox      // (src, dst): copies pos/layer/room and refreshes sort state

// S4Ent viewed as a Gel (or the player actor it is latched onto).
struct S4Gel {
    u8     pad00[0x0a];
    u8     variant;         // +0x0a  Gel subtype; on a player actor, the player slot (0..3)
    u8     paired;          // +0x0b  1 while paired after a Zol split
    s32    speed;           // +0x0c  horizontal speed (8.8 pixels/frame)
    s32    velZ;            // +0x10  vertical velocity (16.16 pixels/frame)
    u8     state;           // +0x14  action state index
    u8     pad15[2];
    u8     holdTimer;       // +0x17  frames left clinging to the player (starts at 0xf0)
    u8     pad18[0x12];
    u8     facing;          // +0x2a  cardinal facing (0 up, 2 right, 4 down, 6 left)
    u8     direction;       // +0x2b  movement angle in 1/32 turns (0..31)
    u8     pad2c[2];
    u8     hitGroup;        // +0x2e  collision group (0 while latched, 2 while free)
    u8     pad2f[3];
    s16    x;               // +0x32  world X (pixels)
    u8     pad34[2];
    s16    y;               // +0x36  world Y (pixels)
    u8     pad38[5];
    u8     recoilTimer;     // +0x3d  signed post-detach contact cooldown (0xdc = -36 frames)
    u8     pad3e[0x1a];
    S4Gel* target;          // +0x58  player actor currently latched onto
    u16    collisionMask;   // +0x5c  per-player interaction mask (0x21ff while free)
    u8     drawPriority;    // +0x5e  low 2 bits: 3 while clinging on top of player, 2 when free
    u8     pad5f[0x0d];
    u16    despawnTimer;    // +0x6c  decremented by Ent_GetExitState; paused (+1/frame) while latched
};

enum {
    GEL_SHAKE_KEYS          = 0x0cf3,  // A, B, D-pad, X, Y: newly pressed buttons that shake the Gel off
    GEL_SHAKE_STEP          = 8,       // frames subtracted from holdTimer per button press
    GEL_JITTER_TICK_MASK    = 0x1c,    // 8 (dx, dy) pairs, advancing every 4 frames of g_entTick
    GEL_HIT_GROUP_FREE      = 2,       // hurtbox/collision group restored on detach
    GEL_DETACH_SPEED_BOOST  = 0x40,    // +0.25 px/frame added for the detach hop (removed on landing)
    GEL_DETACH_VEL_Z        = 0x1c000, // 1.75 px/frame upward hop velocity on detach
    GEL_DETACH_COOLDOWN     = 0xdc,    // -36 frames before it can latch again
    GEL_COLLISION_FREE      = 0x21ff,  // interaction mask restored on detach (all players)
    GEL_DRAW_PRIO_MASK      = 3,       // low 2 bits of drawPriority (+0x5e)
    GEL_DRAW_PRIO_LATCHED   = 3,       // drawn on top of the player while clinging
    GEL_FACING_MASK         = 6,       // cardinal facing bits (0 up, 2 right, 4 down, 6 left)
    GEL_FACING_OPPOSITE     = 4        // XOR mask to flip facing 180 degrees
};

// Player state/record values checked while a Gel is latched onto a player.
enum {
    PLAYER_STATE_CARRIED        = 2,    // player lifted/carried by another player
    PLAYER_STATE_UNAVAILABLE    = 15,   // player state in which the Gel must detach
    PLAYER_STATUS_IMMOBILIZED   = 0x80  // En_table +0x1a bit holding the player in place
};
