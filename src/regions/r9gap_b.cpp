// Band 0x02027DC4-0x020281B0 of the 0x02020000-0x02030000 gap.
//
// Three globals of four-byte slots: 0x02134AA8 (16 slots, the 0x40-byte span both loops walk),
// 0x02134AD4 (4 slots, the span the second loop of the reset walks) and 0x0212C9A8 (one
// 0x10-byte record).  Every slot is 4 bytes and only bytes 0..2 are ever stored.
#include "r9gap.h"

struct Slot9B {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad3;
};
extern Slot9B g_r9b_slots[16];           // 0x02134AA8
extern Slot9B g_r9b_slots2[4];           // 0x02134AD4, = &g_r9b_slots[11]

extern Rec9C g_r9c_rec;                   // 0x0212C9A8

// rom: 0x02027dc4 Slots_Reset
void Slots_Reset(void)
{
    Slot9B* p = g_r9b_slots;
    do {
        p->b0 = 0xff;
        p->b1 = 0xff;
        p->b2 = 0;
        p++;
    } while (p < g_r9b_slots + 16);
    Slot9B* q = g_r9b_slots2;
    do {
        q->b1 = 0;
        q->b0 = 0;
        q++;
    } while (q < g_r9b_slots2 + 4);
}

// rom: 0x02027fe8 Slots_Tick
void Slots_Tick(u8 want)
{
    Slot9B* p = g_r9b_slots;
    do {
        if (p->b1 == want) {
            if (p->b0 != 0)
                p->b0 = p->b0 - 1;
        }
        p++;
    } while (p < g_r9b_slots + 16);
}

// rom: 0x02028078 Rec9C_Set
u32 Rec9C_Set(u8 v)
{
    g_r9c_rec.b0 = v;
    g_r9c_rec.b1 = 0;
    g_r9c_rec.w4 = 1;
    g_r9c_rec.w8 = 0;
    g_r9c_rec.wC = 0;
    return 1;
}
