#pragma once
// Names for Actor_BlastCollide (regiona25f.cpp): an actor that follows a recorded path and carries
// the players touching it. Same directions and step unit as regiona18.h.

// Movement directions: a 32-step angle, clockwise from up.
enum { DIR_UP = 0x00, DIR_RIGHT = 0x08, DIR_DOWN = 0x10, DIR_LEFT = 0x18 };

enum {
    ACTOR_RIDERS = 0xf,  // Actor::mask: one bit per player touching the actor
    LINK_PLAYERS = 2     // players Link_ApplyDelta handles
};

// Where the actor was before it moved this frame.
#define ACTOR_OLD_X(a) (*(u16*)(a)->w7c)
#define ACTOR_OLD_Y(a) (*(u16*)(a)->w7e)

// Func_020852f8 takes the distance in 1/256 pixel.
#define PIXELS_TO_STEP(pixels) ((pixels) << 8)

// Moves one player by step if they ride the actor and func_020650a0 allows it.
#define MOVE_RIDER(riders, player, step, dir) \
    if (((riders) & (1 << (player))) != 0 && func_020650a0(&g_party[player]) != 0) \
        Func_020852f8(g_party[player].sub, (int)(step), (dir))

#define MOVE_RIDERS(riders, step, dir) \
    MOVE_RIDER(riders, 0, step, dir); \
    MOVE_RIDER(riders, 1, step, dir); \
    MOVE_RIDER(riders, 2, step, dir); \
    MOVE_RIDER(riders, 3, step, dir)
