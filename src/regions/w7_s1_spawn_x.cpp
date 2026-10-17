#include "s1_ent.h"
extern "C" s32 func_020248f0(Ent*, Ent*);

static inline u8 scale_of(u8 raw)
{
    return (u8)(raw & 0x80 ? (s8)raw + (s8)raw / 4 : -((s8)raw + (s8)raw / 4));
}

static inline u8 centre_of(u8 raw)
{
    return (u8)(raw & 0x80 ? -16 - (s8)raw : (s8)raw + 16);
}

extern "C" {
extern u8 En_table[];
extern EntSlot En_fxTable[];
void func_020249fc(Ent* a, Ent* b);
void func_020249b0(Ent* a, Ent* b);

// rom: 0x020251ec func_020251ec (Ent_GatedScale)
s32 func_020251ec(Ent* a, Ent* b)
{
    if (En_table[a->kind * 0x94] & 0x60) {
        b->f3c = (u8)(b->f3c & 0x7F);
    } else {
        a->f42 = b->f46;
        a->f3d = scale_of(b->f46);
    }
    return 1;
}

// rom: 0x02025254 func_02025254 (Ent_RecentreTagged)
s32 func_02025254(Ent* a, Ent* b)
{
    b->f45 = (u8)func_020248f0(b, a);
    b->f42 = a->f46;
    b->f3d = a->f46;
    b->f3d = centre_of(a->f46);
    b->f43 = 0xF0;
    if ((u8)a->f3d == 0)
        a->f3d = 0xFF;
    return 1;
}

// rom: 0x02025518 func_02025518 (Ent_ScaleSpawnShrink)
s32 func_02025518(Ent* a, Ent* b)
{
    Ent* o;

    a->f42 = b->f46;
    a->f3d = scale_of(b->f46);
    o = En_fxTable[a->kind].ent;
    if (o->f3d == 0)
        o->f3d = 0x80;
    func_020249fc(b, a);
    if ((u8)b->f3d == 0)
        b->f3d = 0xFF;
    func_020249b0(a, b);
    return 1;
}

// rom: 0x020255b0 func_020255b0 (Ent_ScaleSpawnOne)
s32 func_020255b0(Ent* a, Ent* b)
{
    Ent* o;

    b->f42 = a->f46;
    b->f3d = scale_of(a->f46);
    o = En_fxTable[b->kind].ent;
    if (o->f3d == 0)
        o->f3d = 0x80;
    if ((u8)a->f3d == 0)
        a->f3d = 0xFF;
    return 1;
}
}
