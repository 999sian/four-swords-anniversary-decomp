// The bomb (BombActor_* in g_02023cc0.cpp), a CarveActor: timer17 is the fuse, timer18 the flashing after it.
#ifndef G_02023CC0_BOMB_H
#define G_02023CC0_BOMB_H

// CarveActor::state of a bomb
enum {
    BOMB_INIT = 0,
    BOMB_IDLE = 1,
    BOMB_HELD = 2,
    BOMB_EXPLODED = 3               // hurts what it touches until timer17 runs out
};

enum {
    BOMB_CARRIED = 1,               // CarveActor::subState while BOMB_HELD
    BOMB_FLASH_FRAMES = 0x50,
    BOMB_BLAST_FRAMES = 15,
    BOMB_BLAST_TILE_HIT = 3         // Actor_BlastGrid's kind
};

enum {
    ENT_KIND_EFFECT = 6,            // CarveActor::kind, and the list it goes on
    EFFECT_EXPLOSION = 0x20,        // CarveActor::subKind
    SPRITE_AFFINE = 2,              // bits1c.b8
    SCALE_ONE = 0x100               // g_win: scale x, scale y, angle
};

#define gActorsPaused           data_0212c4b8[0]
#define BombActor_states        data_020ce50c   // by CarveActor::state
#define bomb_blast_collider     data_020ce4fc

// What the helpers with placeholder or misleading names do.
#define EntPool_AllocPrimary()  ((CarveActor*)((void* (*)(void))Func_0204bcc8)())
#define EntList_LinkTail(list, ent) ((void (*)(int, CarveActor*))func_0204c178)(list, ent)
#define Actor_BlastGrid(ent, hit)   ((void (*)(CarveActor*, int))func_02065588)(ent, hit)   // hits the 3x3 tiles around it
#define Obj_BeginScaling        Func_02085cf8
#define Obj_EndScaling          SDK_02085d34
#define Obj_SetScale            Win_Apply       // (g_win, ent)

#endif
