// Plate_VramTiles helpers (included by s16_b2.cpp after Cls_021250d8 is declared).
#ifndef S16_B2_ROWPAL_H
#define S16_B2_ROWPAL_H

#if defined(REGION_JPN)
enum { PLATE_TILE_ROWS = 5, PLATE_TILE_HELD = 3, PLATE_TILE_W = 4 };
#else
enum { PLATE_TILE_ROWS = 4, PLATE_TILE_HELD = 2, PLATE_TILE_W = 5 };
#endif

// Pixel position of each tile row (ROM rodata).  s16_b2.cpp declares the same table without const,
// hence the namespace.
struct PlateTilePos { int x, y; };
namespace plate_rodata { extern "C" const PlateTilePos data_020deba8[]; }

// Palette of tile row i: 1 = highlighted (cursor row or held row), 2 = normal.
// A template so this header can come before Cls_021250d8 is declared.
template <class T>
static inline s32 Plate_RowPal(T* self, u32 i) {
    s32 pal = 2;
    if (self->f46 - 1 == i || self->f47 == i) {
        pal = 1;
    }
    if (i == PLATE_TILE_HELD && self->f48 != 0) {
        pal = 1;
    }
    return pal;
}

#endif
