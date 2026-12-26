#pragma once
// Whirlwind pull/capture pass (Ent_Attach in s05_b3.cpp, called when Ent::type == 2).
// Ent::facing (+0x0c) is the whirlwind's suction speed in 8.8 px/frame (incremented in Ent_state5),
// and on tool actors it is their movement speed in 8.8 px/frame.

// Intrusive list bucket for player tools/items (kind 8) in the 8-bucket table at g_0212c6b0.
enum {
    ENT_LIST_TOOLS = 2
};

// Player tool subtypes (pad00[9], dispatched via data_02116588).
enum {
    TOOL_SUBTYPE_2  = 2, // pulled unconditionally (func_02083988)
    TOOL_BOW_ARROW  = 3, // bow / arrow (func_02020fc8; pulled while in flight, speed != 0)
    TOOL_BOMB       = 4, // bomb (BombActor_Update; pulled and caught into the whirlwind)
    TOOL_THROWN_OBJ = 5  // carried / thrown object (func_020802e4; pulled while moving, speed != 0)
};

// Bomb state/subState values from BombActor_Update (g_02023cc0.cpp / g_02023cc0_bomb.h).
enum {
    BOMB_STATE_HELD          = 2, // bomb is being picked up, carried, or dropped
    BOMB_SUBSTATE_RELEASED   = 2, // subState < 2 means init (0) or carried by a player (1)
    BOMB_SUBSTATE_DROP_CARRY = 3  // BombActor_DropFromCarry: release carry and cap fuse to 60f
};

// Tools are pulled 0x80 (0.5 px/frame in 8.8 fixed point) faster than players.
enum {
    WHIRLWIND_TOOL_PULL_BONUS = 0x80
};

// Overlay of Ent's fields as used by player tool actors (kind 8) on ENT_LIST_TOOLS.
struct ToolEnt {
    Ent* prevNode;      // +0x00  intrusive list prev
    Ent* nextNode;      // +0x04  intrusive list next
    u8   kind;          // +0x08  entity kind (8 = player tool)
    u8   subKind;       // +0x09  tool subtype (TOOL_*)
    u8   pad0a[2];      // +0x0a
    s32  speed;         // +0x0c  movement speed in 8.8 px/frame
    u8   pad10[4];      // +0x10
    u8   state;         // +0x14
    u8   subState;      // +0x15
    u8   pad16[0x4e];   // +0x16..+0x63
    u16  isChildEffect; // +0x64  non-zero on a bomb's fuse-spark child actor
};

#define AS_TOOL(e)                ((ToolEnt*)(e))
#define gPlayerCount              (g_0212c7c8[0])
#define gPlayers                  En_table
#define ENT_LIST_SENTINEL(list)   ((Ent*)(g_0212c6b0 + (list) * 8))
#define ENT_LIST_HEAD(list)       (*(Ent**)(g_0212c6b0 + (list) * 8 + 4))

#define Actor_MoveByAngle         Func_020852f8 // (actor, speed_8_8, angle_32)
#define Actor_AngleTo             Ent_InheritDir // (from, to) -> 1/32 turns clockwise from up
#define Whirlwind_CanPullPlayer   Ent_isTarget
#define Whirlwind_PullOrCatch     Ent_tryAttach
