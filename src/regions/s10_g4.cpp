// Group 4 of slice 0x02067040-0x0206DC1C: carved unit 0x0206AE0C..0x0206B068.
//
// The class-B tile builder and its party-overlap predicate.  The rest of the
// 0x0206A7B8..0x0206BA64 group lives in src/regions/a15_entity.cpp and
// src/regions/w7_a15_entity_x.cpp.
//
// Calls into Thumb code (A6_TileStore8, .L_02083ed8) go through BLX-capable relocations.
#include "s10.h"
 #include "../region.h"

extern "C" {
void  A6_TileStore8(...);                                    // 0x0208365C  thumb
int   L_02083ed8(void*, void*);                            // 0x02083ED8  thumb

int   EntB_Overlaps(void* p);                               // 0x0206B000

// rom: 0x0206ae0c EntB_Build2
void EntB_Build2(void* p)
{
    if (EntB_Overlaps(p) != 0)
        return;
    switch (F(u8, p, 0x0a)) {
    case 3:
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 3), F(u16, p, 0x50));
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 0x43), F(u16, p, 0x50));
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 0x83), F(u16, p, 0x50));
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 0xc0), F(u16, p, 0x50));
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 0xc1), F(u16, p, 0x50));
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 0xc2), F(u16, p, 0x50));
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 0xc3), F(u16, p, 0x50));
    case 2:
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 2), F(u16, p, 0x50));
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 0x42), F(u16, p, 0x50));
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 0x80), F(u16, p, 0x50));
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 0x81), F(u16, p, 0x50));
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 0x82), F(u16, p, 0x50));
    case 1:
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 1), F(u16, p, 0x50));
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 0x40), F(u16, p, 0x50));
        A6_TileStore8((void *)F(u8, p, 0x7b), (u16)(F(u16, p, 0x78) + 0x41), F(u16, p, 0x50));
    case 0:
        A6_TileStore8((void *)F(u8, p, 0x7b), F(u16, p, 0x78), F(u16, p, 0x50));
        break;
    }
    func_0204be88(p);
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
