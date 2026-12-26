// Names for the entity pool code (src/regions/s6_ent3.cpp).
#pragma once

// Ent::m08, by the table that describes the entity's sprite
enum EntKind {
    ENT_ENEMY = 3,                  // counted by the spawner it came from (Ent::m60), if any
    ENT_KIND4 = 4,
    ENT_OBJECT = 6
};

// Sprite records: one per type (Ent::m09); [0] = graphics, [1] = palette, then the rest of the setup.
// With [0] == SPRITE_BY_SUBTYPE, [1] picks a table with one record per subtype (Ent::m0a) instead.
enum {
    SPRITE_BY_SUBTYPE = 0xffff,
    SPRITE_NONE = 0xfffe,           // objects only
    SPRITE_FIXED = 0x8000,          // in [0] or [1]: always loaded, so its users aren't counted
    SPRITE_ID_MASK = 0xff,
    ENEMY_RECORD_SIZE = 8,          // in halfwords
    KIND4_RECORD_SIZE = 8,
    OBJECT_RECORD_SIZE = 3
};

#define g_enemySprites         data_020d382c
#define g_enemySubtypeSprites  data_020d3738
#define g_kind4Sprites         data_020dd0d0
#define g_kind4SubtypeSprites  data_020dd068
#define g_objectSprites        data_020dc340
#define g_objectSubtypeSprites data_020dc1d0
#define g_bits                 g_entSlots     // 1 << n

#define EntPool_AllocPrimary   Func_0204bcc8  // (): a free entity record, or 0; not on a list yet
#define EntList_LinkTail       func_0204c178  // (list, ent)
#define g_entKindList          data_020d7c60  // EntKind -> the list its entities go on

#define g_tickedEnt            data_0212c52c  // the one EntPool_TickAll is at
#define g_freedEnts            data_02134dd0  // pool indices, emptied by EntPool_FlushDeferred
#define g_freedEntCount        data_021348d4
#define g_primaryEntCount      data_0212c4f4
#define g_secondaryEntCount    data_0212c4cc

#define Sprite_ReleaseGraphics F_02081160     // (ent): one user less for its graphics slots (Ent::m53)
#define Sprite_ReleasePalette  Msg_AgeAll     // (paletteId): one user less for that palette
#define Sprite_LoadGraphics    F_02081088     // (ent, graphicsId): use these graphics, loading them if needed
#define Sprite_LoadPalette     Msg_Select     // (paletteId): the same for a palette; returns its slot
