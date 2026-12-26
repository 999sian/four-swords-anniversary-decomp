#pragma once
// Names for Leaf_BarrierNodeTick (f_leaf.cpp): an object thrown out by its parent that players push around,
// and break by pushing it from two opposite sides or against a wall.
#include "../carve/item_pickup.h"

// LeafActor::subTimer here: the directions it's pushed in this frame, 1 << (facing >> 1)
enum {
    PUSHED_UP = 1,
    PUSHED_RIGHT = 2,
    PUSHED_DOWN = 4,
    PUSHED_LEFT = 8,
    PUSHED_ACROSS = PUSHED_RIGHT | PUSHED_LEFT,
    PUSHED_ALONG = PUSHED_UP | PUSHED_DOWN,
    PUSH_DIRECTIONS = 4
};

enum {
    BARRIER_PARENT_LAST_STATE = 4,      // the parent's states before this one make it vanish
    BARRIER_GRAVITY = 0x2000,
    BARRIER_REACH_X = 11,               // a player this close pushes it, in pixels
    BARRIER_REACH_Y = 10,
    BARRIER_ANIM_BREAK = 10,
    ANIM_FINISHED = 0x80,               // LeafActor::animFrame
    SFX_BARRIER_BREAK = 0xac
};

// Chances out of 256, for Rand_PickWeighted
#define gCrushedDropChances    data_020dcb13    // 0, 0, 0x80, 0x80
#define gWallDropChances       data_020dcb10    // a third each
#define gBarrierDrops          data_020dcb17    // ITEM_RUPEE_1, ITEM_RUPEE_5, ITEM_RUPEE_20, ITEM_RUPEE_50
#define gWallCollisionMasks    data_020dcb28    // LeafActor::collisionFlags of a wall, by push direction

#define Rand_PickWeighted      L_02085620       // (chances): index into the table
#define Obj_Fall               L_020856cc       // (actor, gravity): 0 once it's on the ground
#define Obj_MoveAndCollide     A6_Recompute
#define Obj_IsNear             A6_BoxOverlaps_bool  // (a, b, reachX, reachY)
#define Obj_SetAnim            Obj_SetTile
