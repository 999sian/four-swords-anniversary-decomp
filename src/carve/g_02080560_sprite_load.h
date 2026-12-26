#pragma once
// Loading the sprites' graphics into VRAM, one file per frame (func_02080ed4 in g_02080560.cpp).
// Sprite VRAM is divided into slots of 0x200 bytes; gSpriteTileSlots says who uses them.

struct SpriteGraphicsLoad {                     // the lists in data_02117bc4, one per kind of graphics
    unsigned int            file;               // for getDataSize, with GRAPHICS_LOAD_MORE when another entry follows
    unsigned int            size;               // in bytes; the next entry goes to the first slot after it
};
enum { GRAPHICS_LOAD_MORE = 0x80000000, GRAPHICS_LOAD_FILE = 0xffffff };

enum {
    SPRITE_SLOT_FIRST = 8,                      // the slots before and after these are reserved
    SPRITE_SLOT_END = 0x2b,
    SPRITE_SLOT_SHIFT = 9                       // 0x200 bytes each
};
enum {                                          // FairySceneTileSlot::slot
    TILE_SLOT_INDEX = 0x3f,                     // the first slot of the graphics this one is part of
    TILE_SLOT_LOADING = 0x40                    // sprites wait for it (func_020811a8); cleared after the last file
};
enum { GRAPHICS_VARIANT_6 = 6, GRAPHICS_VARIANTS = 59 };

#define SPRITE_VRAM             0x6400000
#define gGraphicsVariant        ((&g_count_0212c7c8)[0x8e])     // which replacements of the graphics are used
#define gGraphicsVariantFiles   data_020dd1f0                   // see src/data/object_vram_resource_variants.c
#define gSpriteLoadQueue        ((SpriteGraphicsLoad**)data_020f2a1c)   // by slot: what is still to be loaded there

#define VramCommands_HasRoom    func_02080d70                   // for one more copy in this frame's queue
#define Graphics_GetVariantFile func_02029ab8                   // (file, table, entries)
#define Vram_Copy               L_020845b0                      // (dst, src, size)
