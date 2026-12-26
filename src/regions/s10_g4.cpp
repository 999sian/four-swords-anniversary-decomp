// Group 4 of slice 0x02067040-0x0206DC1C: carved unit 0x0206AE0C..0x0206B068.
//
// The class-B tile builder and its party-overlap predicate.  The rest of the
// 0x0206A7B8..0x0206BA64 group lives in src/regions/a15_entity.cpp and
// src/regions/w7_a15_entity_x.cpp.
//
// Calls into Thumb code (A6_TileStore8, .L_02083ed8) go through BLX-capable relocations.
#include "s10.h"
 #include "../region.h"
#include "../carve/clear_square.h"

extern "C" {
void  A6_TileStore8(...);                                    // 0x0208365C  thumb
int   L_02083ed8(void*, void*);                            // 0x02083ED8  thumb

int   EntB_Overlaps(void* p);                               // 0x0206B000

// Second state of the clear square: once no player overlaps it, give its tiles their attribute back and free the
// object. All of them get the one the top left tile had.
void EntB_Build2(ClearSquare* square)
{
    if (EntB_Overlaps(square) != 0)
        return;
    // Each size adds its last column and row to the next smaller square.
    switch (square->size) {
    case SQUARE_4X4:
        RESTORE_TILE(square, 3, 0);
        RESTORE_TILE(square, 3, 1);
        RESTORE_TILE(square, 3, 2);
        RESTORE_TILE(square, 0, 3);
        RESTORE_TILE(square, 1, 3);
        RESTORE_TILE(square, 2, 3);
        RESTORE_TILE(square, 3, 3);
    case SQUARE_3X3:
        RESTORE_TILE(square, 2, 0);
        RESTORE_TILE(square, 2, 1);
        RESTORE_TILE(square, 0, 2);
        RESTORE_TILE(square, 1, 2);
        RESTORE_TILE(square, 2, 2);
    case SQUARE_2X2:
        RESTORE_TILE(square, 1, 0);
        RESTORE_TILE(square, 0, 1);
        RESTORE_TILE(square, 1, 1);
    case SQUARE_1X1:
        RESTORE_TILE(square, 0, 0);
        break;
    }
    func_0204be88(square);
}

// rom: 0x0206b000 EntB_Overlaps
int EntB_Overlaps(void* p)
{
    u16 i = 0;
    if (g_0212c7c8[0] > 0) {
        for (; i < g_0212c7c8[0]; i = i + 1) {
            if (L_02083ed8(p, F(void *, g_0212ceb0 + i * 0x94, 0x28)) != 0)
                return 1;
        }
    }
    return 0;
}

}
