#ifndef TRAP_BLOCK_H
#define TRAP_BLOCK_H
// Names for the pushable trap block (PushableTrapBlock_* in g_205d874.cpp). The block marks the map tile
// it's on with TILE_STOP_MARKER; whatever acts on the block writes another tile there, which it then reads.

enum PushableTrapBlockState {       // StageEnt::state
    TRAP_BLOCK_INIT,
    TRAP_BLOCK_WAIT_PUSH,
    TRAP_BLOCK_SUBSTATE,            // StageEnt::subState says which
    TRAP_BLOCK_SLIDE,
    TRAP_BLOCK_CAPTURED             // a player is caught in it
};

enum {
    TILE_PUSH_UP         = 0x4003,  // TILE_PUSH_DIR_BASE + direction
    TILE_PUSH_RIGHT      = 0x4004,
    TILE_PUSH_DOWN       = 0x4005,
    TILE_PUSH_LEFT       = 0x4006,
    TILE_HIT_BY_PLAYER   = 0x401a,  // + the player's number
    TILE_ATTR_VANISH     = 0x43,    // attribute of the ground: pushed blocks only leave effect 0 on it
    TRAP_BLOCK_PLAYERS   = 4,
    TRAP_BLOCK_SLIDE_FRAMES = 0x20,
    TRAP_BLOCK_PRESS_TIMER = 5,     // StageEnt::timer17, set again by every press of the caught player
    SFX_BLOCK_STRUGGLE   = 0x229,
    SFX_BLOCK_PUSHED     = 0x22c
};

// The player record's +0x36 (En_flags)
enum {
    PLAYER_FLAG_TRAPPED         = 4,        // caught in a trap block
    PLAYER_FLAGS_LEAVE_TRAP     = 0x4c11    // states that free the player from the block
};

// The player record's +0x1e
enum { PLAYER_ACTION_LEAVES_TRAP = 0x20 };  // frees the player as well

#define Map_GetLayer          Func_02056f30     // (layer)
#define Ent_GetTile           L_02083c84        // (ent): the map tile it's on
#define Ent_GetTileAttr       L_02083cdc        // (ent): that tile's attribute
#define Ent_IsPointBlocked    thumb_02085890    // (ent, table of blocking tiles, x, y)
#define Ent_SpawnEffect       func_02076a20     // (ent, effect, variant): at the entity's position
#define gPushBlockingTiles    data_021185aa
#define gTrapBlockPushOffsets data_02115931     // x, y of the next tile: up, right, down, left
#define gPlayerEntities       g_0212ced8        // one per player record: the player's entity
#define gPlayerRecords        g_0212ceb0
#define gPlayerActionState    data_0212cece     // the records' +0x1e
#define gKeysPressed          data_0212c58c     // by player
#define gLocalPlayer          g_0212c504
#define gTrapBlockEscapePresses data_021158f0   // [0] presses (30) free the player
#define Sound_IsPlaying       _Z15Sound_IsPlayingj  // (sound)
#define Game_IsBusy           _Z11Game_IsBusyv

#endif
