// Object 0x53: the two-player rail handcar (main cart + child lever/rider controller, +0x0b != 0),
// and the En_table player record fields it inspects when players board or ride it.
// Macros are used rather than distinct structs so mwcc preserves the original's reloads of En_table fields.
#ifndef HANDCAR_H
#define HANDCAR_H

// Main handcar and helper actor fields.
#define HANDCAR_IS_HELPER(a)     ((a)[0x0b])             // 0 = cart body, 1 = rider/lever controller
#define HANDCAR_FRONT_SLOT(a)    ((a)[0x17])             // front seat player index, or HANDCAR_SEAT_EMPTY
#define HANDCAR_REAR_SLOT(a)     ((a)[0x18])             // rear seat player index, or HANDCAR_SEAT_EMPTY
#define HANDCAR_ANIM_FACING(a)   ((a)[0x23])             // last facing passed to Obj_SetTile
#define HANDCAR_FACING(a)        ((a)[0x2a])             // 8-way direction: 0 up, 2 right, 4 down, 6 left
#define HANDCAR_PARENT(a)        (*(u8**)((a) + 0x54))   // on helper: parent cart body
#define HANDCAR_HELPER(a)        (*(u8**)((a) + 0x58))   // on main cart: rider/lever controller
#define HANDCAR_BOARD_TIMERS(a)  ((a) + 0x64)            // u8[4]: per-player frames pushing into a seat
#define HANDCAR_FRONT_RIDER(a)   (HANDCAR_HELPER(a) + 0x64)
#define HANDCAR_REAR_RIDER(a)    (HANDCAR_HELPER(a) + 0x68)

// Actor fields read/written on the boarding player's actor.
#define PLAYER_INDEX(a)          ((a)[0x0a])             // player slot 0..3
#define PLAYER_VEL_Z(a)          (*(u32*)((a) + 0x10))   // 16.16 fixed-point vertical velocity
#define PLAYER_FACING(a)         ((a)[0x2a] >> 1)        // cardinal facing 0..3 (up, right, down, left)
#define PLAYER_MOVE_ANGLE(a)     ((a)[0x2b])             // 32-step movement angle, or PLAYER_ANGLE_NONE
#define ACTOR_X_U16(a)           (*(u16*)((a) + 0x32))
#define ACTOR_Y_U16(a)           (*(u16*)((a) + 0x36))

// Per-player En_table record fields (0x94-byte stride).
#define PLAYER_REC_HOP(e)        ((e)[0x02])             // hop/airborne state (bit 7 = active)
#define PLAYER_REC_SHIELD(e)     ((e)[0x03])             // non-zero while holding shield
#define PLAYER_REC_INPUT_DIR(e)  ((e)[0x0d])             // 32-step D-pad angle; bit 7 = neutral
#define PLAYER_REC_WEAPON(e)     ((e)[0x1b])             // weapon/charge state flags
#define PLAYER_REC_ACTOR(e)      (*(u8**)((e) + 0x28))   // player's actor pointer
#define PLAYER_REC_FLAGS(e)      (*(u16*)((e) + 0x36))   // En_flags halfword
#define PLAYER_REC_MOUNT(e)      (*(u8**)((e) + 0x90))   // vehicle/object the player is attached to

enum {
    HANDCAR_MAX_PLAYERS     = 4,
    PLAYER_REC_STRIDE       = 0x94,
    HANDCAR_SEAT_EMPTY      = 0xff,
    HANDCAR_BOARD_FRAMES    = 10,       // push frames before hopping on (> 10)
    HANDCAR_AXIS_HORIZ_MASK = 0xfb,     // non-zero unless facing straight up (0) or down (4)
    HANDCAR_DIR_FLIP_MIN    = 4,        // down (4) and left (6) reverse the front/rear axis test
    HANDCAR_HOP_VEL_Z       = 0x18000,  // 1.5 px/frame upward hop velocity (16.16 fixed)
    PLAYER_HOP_ACTIVE       = 0x80,     // PLAYER_REC_HOP bit: currently hopping
    PLAYER_HOP_START        = 0x81,     // starts a hop onto or off the handcar
    PLAYER_ANGLE_NONE       = 0xff,
    PLAYER_WEAPON_BUSY      = 0x40,     // weapon/charge flag preventing boarding
    PLAYER_FLAG_TRAPPED     = 0x0004,   // cleared on boarding
    PLAYER_FLAG_UNGROUNDED  = 0x0080,   // state flag preventing boarding
    PLAYER_FLAG_MOUNTED     = 0x1000    // attached to PLAYER_REC_MOUNT
};

#define Actor_CollideSolid   L_02085e08     // (solid, player): pushes player out; nonzero if touching
#define Player_CancelActions func_0208919c  // (player): cancels active item/action channels
#define Handcar_PostUpdate   func_02071ae0  // (cart): empty post-update hook

#endif
