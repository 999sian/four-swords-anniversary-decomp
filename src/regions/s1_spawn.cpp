// Slice 1, part 2: carved entity handlers at 0x02025344-0x02025470.
#include "s1_ent.h"
extern "C" s32 func_020248f0(Ent*, Ent*);

static inline u8 centre_of(u8 raw)
{
    return (u8)(raw & 0x80 ? -16 - (s8)raw : (s8)raw + 16);
}

// rom: 0x02025344 func_02025344 (Ent_RecentreOnly)
extern "C" s32 func_02025344(Ent* a, Ent* b)
{
    a->f45 = (u8)func_020248f0(a, b);
    a->f3d = centre_of(b->f46);
    if ((u8)b->f3d == 0)
        b->f3d = 0xFF;
    return 1;
}

// rom: 0x02025390 func_02025390 (Ent_RecentreIfMarked)
extern "C" s32 func_02025390(Ent* a, Ent* b)
{
    b->f45 = (u8)func_020248f0(b, a);
    b->f3d = centre_of(a->f46);
    if (b->f08 == 3)
        b->f42 = 1;
    if ((u8)a->f3d == 0)
        a->f3d = 0xFF;
    return 1;
}

// rom: 0x020253f4 func_020253f4 (Ent_RecentreBothMarked)
extern "C" s32 func_020253f4(Ent* a, Ent* b)
{
    a->f45 = (u8)func_020248f0(a, b);
    a->f3d = centre_of(b->f46);
    b->f45 = (u8)func_020248f0(b, a);
    b->f3d = centre_of(a->f46);
    if (b->f08 == 3)
        b->f42 = 1;
    return 1;
}
