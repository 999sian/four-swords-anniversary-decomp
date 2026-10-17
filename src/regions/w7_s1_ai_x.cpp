// Companion of src/regions/s1_ai.cpp: the Ent pair handlers that sit OUTSIDE its carved extent
// (0x02024E9C-0x020250C4).  Same family and idioms; see the notes at the top of s1_ai.cpp.
#include "s1_ent.h"

static inline u8 scale_of(u8 raw)
{
    return (u8)(raw & 0x80 ? (s8)raw + (s8)raw / 4 : -((s8)raw + (s8)raw / 4));
}

static inline u8 centre_of(u8 raw)
{
    return (u8)(raw & 0x80 ? -16 - (s8)raw : (s8)raw + 16);
}

// rom: 0x020241e0 Ent_DecState
void Ent_DecState(Ent* e)
{
    e->state = e->state - 1;
    e->f15 = 0;
    if (e->timer > 60)
        e->timer = 60;
}

// rom: 0x020249b0 Ent_HalveSelf
void Ent_HalveSelf(Ent* a, Ent* b)
{
    if (a->f08 == 8 && a->f09 == 9) {
        a->f3d = (u8)(S3D(a) >> 1);
        a->f42 = (u8)(S42(a) >> 1);
    } else {
        b->f3d = (u8)(S3D(b) >> 1);
        b->f42 = (u8)(S42(b) >> 1);
    }
}

// rom: 0x020249fc Ent_ShrinkOne
void Ent_ShrinkOne(Ent* a, Ent* b)
{
    if (a->f08 == 8 || a->f08 == 1) {
        if (b->f08 == 8 || b->f08 == 1) {
            b->f3d = (u8)((S3D(b) >> 1) + (S3D(b) >> 2));
            b->f42 = (u8)((S42(b) >> 1) + (S42(b) >> 2));
        }
    }
}

// rom: 0x02024a44 Ent_ShrinkBoth
void Ent_ShrinkBoth(Ent* a, Ent* b)
{
    if (a->f08 == 8 || a->f08 == 1) {
        if (b->f08 == 8 || b->f08 == 1) {
            a->f3d = (u8)((S3D(a) >> 1) + (S3D(a) >> 2));
            a->f42 = (u8)((S42(a) >> 1) + (S42(a) >> 2));
            b->f3d = (u8)((S3D(b) >> 1) + (S3D(b) >> 2));
            b->f42 = (u8)((S42(b) >> 1) + (S42(b) >> 2));
        }
    }
}

// rom: 0x02024ab0 Ent_SpawnMid
void Ent_SpawnMid(Ent* a, Ent* b)
{
    Ent* m = (Ent*)func_02076858(15, 16, 0);

    if (m == 0)
        return;
    m->x = (s16)((a->x + b->x) >> 1);
    m->u34.h.y = (s16)((a->u34.h.y + b->u34.h.y) >> 1);
    m->f3a = (s16)((a->f3a + b->f3a) >> 1);
    m->f50 = a->f50;
    func_0208ae78(m);
}

// rom: 0x02024b38 Ent_RecentreA
s32 Ent_RecentreA(Ent* a, Ent* b)
{
    a->f45 = (u8)func_020248f0(a, b);
    a->f42 = b->f46;
    a->f3d = centre_of(b->f46);
    if ((u8)b->f3d == 0)
        b->f3d = 0xFF;
    return 1;
}

// rom: 0x02024b8c Ent_RecentreB
s32 Ent_RecentreSwapB(Ent* a, Ent* b)
{
    b->f45 = (u8)func_020248f0(b, a);
    b->f42 = a->f46;
    b->f3d = centre_of(b->f46);
    if ((u8)a->f3d == 0)
        a->f3d = 0xFF;
    return 1;
}

// rom: 0x02024be8 Ent_RecentrePair
s32 Ent_RecentrePair(Ent* a, Ent* b)
{
    a->f45 = (u8)func_020248f0(a, b);
    a->f42 = b->f46;
    a->f3d = centre_of(b->f46);
    b->f45 = (u8)func_020248f0(b, a);
    b->f42 = a->f46;
    b->f3d = centre_of(b->f46);
    return 1;
}

// rom: 0x020250d4 Ent_TagPair
s32 Ent_TagPair(Ent* a, Ent* b)
{
    b->f15 = 0xFF;
    b->f3d = 0xF4;
    if ((u8)a->f3d == 0)
        a->f3d = 0xFF;
    return 1;
}

// rom: 0x02025470 Ent_ClearHitA
s32 Ent_ClearHitA(Ent* a, Ent* b)
{
    a->f45 = 0;
    a->f3c = (u8)(a->f3c & 0x7F);
    if ((u8)b->f3d == 0)
        b->f3d = 0xFF;
    return 1;
}

// rom: 0x0202549c Ent_ClearHitB
s32 Ent_ClearHitB(Ent* a, Ent* b)
{
    b->f45 = 0;
    b->f3c = (u8)(b->f3c & 0x7F);
    if ((u8)a->f3d == 0)
        a->f3d = 0xFF;
    return 1;
}

// rom: 0x02025ce8 Ent_ScaleA
s32 Ent_ScaleA(Ent* a, Ent* b)
{
    a->f3d = scale_of(b->f46);
    b->f3d = 0xFF;
    Ent_SpawnMid(a, b);
    return 1;
}
