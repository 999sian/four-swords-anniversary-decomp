// Cluster 0x02057ccc..0x0205f848, carved unit 0x02059848..0x02059ae8: the "length 2" play
// states of the bit-test state machine (pair done, play init / tick / done) and their two helpers.
// The rest of the chunk (0x02058f18..0x02059be4) is outside this extent and is claimed from
// src/regions/w7_s08_c1_x.cpp, which also carries the provenance notes for the whole chunk.
//
// The per-slot record is documented there.  0x02134954 is the per-slot mask table
// (g_02134954, an LCF alias); MapTileAt2 / Rand32 are Thumb, reached with `blx` by the linker.
#include "../region.h"
#define EXTERN_C_DECL extern "C"

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

struct MsAct {
    u8    f00[0x0A];
    u8    f0A;    // kind / class id
    u8    f0B;    // 6-bit hit mask
    u8    f0C[0x14 - 0x0C];
    u8    f14;    // state index
    u8    f15;
    u8    f16;
    u8    f17;    // sub-step timer
    u8    f18;    // step index
    u8    f19[0x32 - 0x19];
    s16   f32;    // 12.4 screen x
    s16   f34;
    s16   f36;    // 12.4 screen y
    u8    f38[0x4C - 0x38];
    MsAct* f4C;   // paired record
    u16   f50;    // coordinate
    u8    f52;    // slot index into the 0x02134954 mask table
    u8    f53[0x58 - 0x53];
    MsAct* f58;
    u8    f5C[0x60 - 0x5C];
    union {
        u32 w;                        // bit mask (0x02059B40 / 0x02059BE4)
        u16 h[12];                    // the flat 12-entry view
        struct { u16 h[6]; u16 k[6]; } s;   // 6 x / 6 hit entries, all ldrh in the ROM
    } f60;
};

// Callees, under their dsd symbol names.
extern "C" {
void  a5_sound(int id);                     // 0x02076FE0 (sound effect)
void  Ent_Free(MsAct* a);                   // 0x0204BE88 ("on hit": retire the actor)
void  func_02059ae8(MsAct* a);              // 0x02059AE8 (11-frame animation)
void  func_02021c28(int id, u16 x, u16 y);  // 0x02021C28 (spawn an animation)
u32   MapTileAt2(u16 cell, u16 page);       // 0x02083CA8 Thumb: tile id at a cell/page
u32   Rand32(void);                         // 0x0208455C Thumb
extern u32 g_02134954[];                    // 0x02134954 per-slot mask table
void  func_02059848(MsAct* a);
void  func_02059878(MsAct* a);
void  func_02059898(MsAct* a);
void  func_02059950(MsAct* a);
void  func_02059a28(MsAct* a);
u8    func_02059a74(MsAct* a);
}

// rom: 0x02059848 func_02059848 (Ms_PairDone)
extern "C" void func_02059848(MsAct* a)
{
    u32 m = g_02134954[a->f52];
    if ((m & 0x14) == 0x14 || (m & 0x40))
        Ent_Free(a);
}

// rom: 0x02059878 func_02059878 (Ms_PlayInit)
extern "C" void func_02059878(MsAct* a) {
    a->f17 = 60;
    a->f18 = 0;
    a->f14 = a->f14 + 1;
}

// rom: 0x02059898 func_02059898 (Ms_PlayTick)
extern "C" void func_02059898(MsAct* a)
{
    if (--a->f17 != 0)
        return;
    a->f17 = 0x3c;
    a5_sound(0x2a);
    func_02021c28(0x10e, a->f4C->f60.h[a->f18], a->f50);
    if (++a->f18 < 6)
        return;
    a->f17 = func_02059a74(a);
    if (a->f17 == 0) {
        a->f14++;
        return;
    }
    a5_sound(3);
    g_02134954[a->f52] |= 4;
    func_02059ae8(a);
    a->f14 = 0;
}

// rom: 0x02059950 func_02059950 (Ms_PlayDone)
extern "C" void func_02059950(MsAct* a)
{
    u8 n = func_02059a74(a);
    if (n != a->f17) {
        u16* tbl = (u16*)((u8*)a->f4C + 0x6c);
        while (a->f17 != n) {
            if (MapTileAt2(tbl[a->f17], a->f50) == 0x10e) {
                a5_sound(9);
                a->f17++;
            } else {
                a5_sound(3);
                g_02134954[a->f52] |= 4;
                func_02059ae8(a->f4C);
                a->f14 = 0;
                return;
            }
        }
    }
    if (a->f17 == 6) {
        a5_sound(0x10);
        g_02134954[a->f52] |= 8;
        a->f14 = 0;
    }
}

// rom: 0x02059a28 func_02059a28 (Ms_Shuffle)
extern "C" void func_02059a28(MsAct* a)
{
    u32 i;
    for (i = 5; i != 0; i--) {
        u32 j = Rand32() % i;
        u16 t = a->f60.h[i];
        a->f60.h[i] = a->f60.h[j];
        a->f60.h[j] = t;
        t = a->f60.s.k[i];
        a->f60.s.k[i] = a->f60.s.k[j];
        a->f60.s.k[j] = t;
    }
}

// rom: 0x02059a74 func_02059a74 (Ms_Count6)
extern "C" u8 func_02059a74(MsAct* a)
{
    u16* tbl = (u16*)((u8*)a->f4C + 0x6c);
    u8 cnt = 0;
    u8 i;
    a->f0B = 0;
    for (i = 0; i < 6; i++) {
        if (MapTileAt2(tbl[i], a->f50) == 0x10e) {
            a->f0B |= (u8)(1 << i);
            cnt++;
        }
    }
    return cnt;
}
