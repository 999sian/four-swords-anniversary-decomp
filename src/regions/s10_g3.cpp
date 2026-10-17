// Group G3 -- carved unit 0x02069d64..0x02069e44 plus its .data 0x02115cf8..0x02115d08.
//
// The class-A sweep that re-links every live actor of type 0x32 to the player's follower, and the
// +0x0a screen dispatcher with its four-entry table.  The rest of the 0x020694f4..0x0206a7b8
// cluster lives in src/regions/w7_a15_entity_x.cpp, src/regions/a15b_page.cpp,
// src/regions/a15_entity.cpp and src/regions/w7_s10_g3_x.cpp.

#include "s10.h"

extern "C" {

void* func_02076898(int a, int b, int c);                     // 0x02076898
extern u8  s10g3_0212c504[];   // 0x0212C504  u8
extern u8  s10g3_0212c618[];   // 0x0212C618  u8 at +5

// The four +0x0a screens (src/regions/w7_a15_entity_x.cpp).
void EntA_Follow(void* p);     // 0x02069E44
void EntA_Stick(void* p);      // 0x02069EA0
void EntA_Stick2(void* p);     // 0x02069F5C
void EntA_Stick3(void* p);     // 0x02069FFC

// rom: 0x02069d64 EntA_Sweep
void EntA_Sweep(void)
{
    u8 i;
    void *a, *b;
    func_02076898(0x32, 1, 0);
    func_02076898(0x32, 3, 0);
    for (i = 0; i < F(u8, g_0212c7c8, 0); i++) {
        a = func_02076898(0x32, 2, i);
        if (a != 0 && i == F(u8, s10g3_0212c504, 0)) {
            b = func_02076898(0x32, 0, 0);
            if (b != 0)
                F(u32, b, 0x58) = (u32)a;
        }
    }
}

// 0x02115CF8  per-screen table, indexed by +0x0a
ActFn s10g3_t02115cf8[4] = { EntA_Follow, EntA_Stick, EntA_Stick2, EntA_Stick3 };

// rom: 0x02069e0c func_02069e0c
void func_02069e0c(void* p)
{
    if (F(u8, s10g3_0212c618, 5) == 0) {
        func_0204be88(p);
        return;
    }
    s10g3_t02115cf8[F(u8, p, AC_F0A)](p);
}

}
