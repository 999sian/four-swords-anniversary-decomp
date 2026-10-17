#include "../region.h"
// Main mode 2 ("in-game"): the carved unit 0x02048de8..0x02048fa0 - the facing-direction probes
// of the per-stage block at 0x0212C7C8 (four 8-byte actor records, u32 flags at +0x28, u8 face
// bits at +0x2D).  The rest of the mode-2 handler set lives in w7_m_Mode2InGame_x.cpp.
//
// rom: 0x02048de8 Mode2_FaceBlocked
// rom: 0x02048ea8 Mode2_FaceBits
// rom: 0x02048ee4 Mode2_FaceCount
#define EXTERN_C_DECL extern "C"

#include "state.h"

// C linkage: every caller (r11_i, r06dc1c, w5_f5, s6_mode2, a_icon) declares them extern "C".
extern "C" int Mode2_FaceBits(int v, int idx);

// The per-stage block: a u8 count at +0, then 8-byte records with flags at +0x28, face at +0x2D.
struct M2Rec { u32 flags; u8 pad04; u8 face; u8 pad06[2]; };
struct M2Stage { u8 count; u8 pad01[0x27]; M2Rec rec[4]; };
extern "C" M2Stage g_0212c7c8;

// rom: 0x02048de8 Mode2_FaceBlocked
extern "C" int Mode2_FaceBlocked(void)
{
    M2Stage* b = &g_0212c7c8;
    int x;
    int f1, f2, f3;
    u8 i;
    u8 n;
    f3 = 0xF;
    n = 0;
    f2 = f3;
    f1 = f3;
    for (i = 0; i < b->count; i++) {
        if (!(b->rec[i].flags & 8))
            return 1;
        if (!(b->rec[i].flags & 0x800000))
            n++;
        x = b->rec[i].face;
        f1 &= Mode2_FaceBits(x, 1);
        f2 &= Mode2_FaceBits(x, 2);
        f3 &= Mode2_FaceBits(x, 3);
    }
    if (f1 != 7)
        return 1;
    if (f2 != 7)
        return 2;
    return n ? 2 : 3;
}

// Two bits per direction, three directions; returns the mask of directions that compare
// >= idx.  `int` so the first >> 2 is the ROM's asr; the second is forced logical.
// rom: 0x02048ea8 Mode2_FaceBits
extern "C" int Mode2_FaceBits(int v, int idx)
{
    int r = 0;
    if ((v & 3) >= idx)
        r |= 1;
    v = (u8)(v >> 2);
    if ((v & 3) >= idx)
        r |= 2;
    v = (u32)v >> 2;
    if ((v & 3) >= idx)
        r |= 4;
    return r;
}

// rom: 0x02048ee4 Mode2_FaceCount
extern "C" int Mode2_FaceCount(void)
{
    M2Stage* b = &g_0212c7c8;
    u8 i;
    int x;
    u8 c1, c2, c3;
    c3 = 0;
    c2 = c3;
    c1 = c3;
    for (i = 0; i < b->count; i++) {
        x = b->rec[i].face;
        if (Mode2_FaceBits(x, 1) == 7)
            c1++;
        if (Mode2_FaceBits(x, 2) == 7)
            c2++;
        if (Mode2_FaceBits(x, 3) == 7)
            c3++;
    }
    if (c3 == b->count)
        return 3;
    if (c2 == b->count)
        return 2;
    return c1 == b->count;
}
