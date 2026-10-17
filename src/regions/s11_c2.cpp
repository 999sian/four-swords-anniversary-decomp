// Slice 11, chunk 2 -- 0x02072638-0x020735c8 (19 functions, 2612 bytes): the tail of the
// animation/command state machine plus the first three virtuals of the 0x020DBCAC class.
//
// What the bytes say.  Everything here walks the same 0x94-byte per-player record (see
// src/regions/s11_rec.h, which carries the fully annotated layout; src/regions/a8_actor.cpp
// has the longer prose version).  Two base addresses carry all of the data:
//
//   0x0212CEB0  the four player records, stride 0x94.  Every "table" in the animation code is
//               a field of one of them, addressed as `g_actor[a->id]`, so 0x0212CEB8 is
//               `g_actor[].anim` (a u16), 0x0212CEBC is `g_actor[].f0C` read as a *byte*, and
//               0x0212CEB0+0x28/0x1C are the link pointer and the flag word.  The same storage
//               is declared twice -- once as a record and once as a byte view (g_actorB) --
//               because the ROM genuinely uses both widths of +0x0C and +0x38.
//   0x02134924 / 0x02134954  two independent global flag words, read with `ldr rN,[pc]` +
//               `ldr rN,[rN]`, so they are scalars, not pointers.
//
// The +0x1C/+0x28 flag words are 2-bit (and at 0x020730e0 4-bit) field groups; the shift
// pairs in the copy paths are mwcc's bit-field read/write, so they are declared as bit-fields
// and the shifts fall out for free.
//
// The functions 0x02072638-0x0207303C are the enter/tick pairs of an animation ladder: a
// byte counter at +0x14 picks a row, a byte sub-step at +0x15 drives a 0x1C-byte dispatch
// thunk, and the thunks themselves are already owned by src/trivial/gen/ -- so they are
// *called*, never redefined, from here.  0x020730e0-0x020732f4 are the three follow-on
// states (an on-screen position latch and a partner lookup), and 0x020733c8 onwards are
// Cls_020dbcac's virtuals, which spawn a kind-0x58 helper through F_02076858 and hand it
// back to the caller when the allocation fails.
//
// Every table address below was read out of this cluster's own literal pools.

#define EXTERN_C_DECL extern "C"

#include "s11_rec.h"

extern "C" void data_020dbb6f(...);

extern "C" void data_020dbb72(...);

// s11_rec.h's `Rec` is missing two bytes of padding after +0x2F, so every field from
// f32 onwards lands two bytes low (f32 at +0x30 instead of +0x32, the struct 146 bytes
// instead of 148) and the whole tail is shifted.  Measured against the ROM: 0x02072b38
// does `ldrsh r0,[r4,#50]`, 0x02072d7c `ldrsh r0,[r4,#54]`, 0x020731f0 `ldrh r0,[r4,#80]`
// and `str r0,[r4,#124]` -- every one of them two past the shared header's field.
// s11_rec.h is shared and off-limits, so this is the same layout with the two bytes
// restored.  If the header is ever fixed, this collapses to it.
struct RecX {
    u8     pad00[2]; // +0x00
    u8  f02;         // +0x02
    u8  f03;         // +0x03
    u8     pad04[4]; // +0x04
    u16 anim;        // +0x08
    u8  id;          // +0x0A
    u8  f0B;         // +0x0B
    u32 f0C;         // +0x0C
    u32 f10;         // +0x10
    u8  f14;         // +0x14  step counter
    u8  f15;         // +0x15  animation sub-step
    u8     pad16[1]; // +0x16
    u8  f17;         // +0x17  countdown
    u8  f18;         // +0x18
    u8     pad19[1]; // +0x19
    u8  f1A;         // +0x1A
    u8  f1B;         // +0x1B
    FL  f1C;         // +0x1C  flag word
    u8  f20;         // +0x20
    u8  f21;         // +0x21
    u8     pad22[1]; // +0x22
    u8  f23;         // +0x23
    u8  f24;         // +0x24
    u8     pad25[2]; // +0x25
    u8  f27;         // +0x27
    FL  f28;         // +0x28  link pointer (player view) / flag word (effect view)
    u8     pad2C[2]; // +0x2C
    u8  f2E;         // +0x2E
    u8  f2F;         // +0x2F
    u8     pad30[2]; // +0x30  <-- the two bytes s11_rec.h is missing
    u16 f32;         // +0x32  tile x, read signed
    u8     pad34[2]; // +0x34
    u16 f36;         // +0x36  tile y, read signed
    u8     pad38[2]; // +0x38
    u16 f3A;         // +0x3A  tile z, read signed
    u8  f3C;         // +0x3C
    u8  f3D;         // +0x3D
    u8     pad3E[1]; // +0x3E
    u8  f3F;         // +0x3F
    u8  f40;         // +0x40
    u8  f41;         // +0x41  0x80 = busy, else an animation class
    u8     pad42[5]; // +0x42
    u8  f47;         // +0x47
    s8* spd;          // +0x48
    RecX* mate;       // +0x4C
    u16 f50;         // +0x50  gfx page id
    u8     pad52[2]; // +0x52
    RecX* owner;     // +0x54
    RecX* aux;       // +0x58
    u16 f5C;         // +0x5C
    u8  f5E;         // +0x5E  a 2-bit group
    u8     pad5F[1]; // +0x5F
    u8  f60;         // +0x60
    u8  f61;         // +0x61
    u8     pad62[1]; // +0x62
    u8  f63;         // +0x63
    u16 f64;         // +0x64
    u8     pad66[4]; // +0x66
    u16 f6A;         // +0x6A
    u32 f6C;         // +0x6C
    u16 sx;          // +0x70
    u16 sy;          // +0x72
    u16 f74;         // +0x74
    u8     pad76[2]; // +0x76
    u8  f78;         // +0x78  written as a u16 by 0x020731f0
    u8     pad79[3]; // +0x79
    u32 f7C;         // +0x7C
    u16 f80;         // +0x80  gfx page
    u8     pad82[14];// +0x82
    RecX* f90;       // +0x90
};

// The 4-bit view of the same 4-byte word the 2-bit groups live in.  0x020730e0 and
// 0x020731f0 write a nibble at bits 16..19 and again at bits 24..27; the ROM's
// `bic #0xf0000` / `orr r,r1,lsr #12` pair is exactly that field.
union FL4 {
    u32 raw;
    struct { u32 lo:16; u32 b16:4; u32 b20:4; u32 b24:4; u32 hi:4; } b;
};

// +0x7C is written as a u16 by 0x020733c8 and 0x020734a4 and read as a 32-bit *pointer*
// by 0x020732f4, so it needs both views.
union W32 { u32 w; u16 h[2]; };

// +0x18 / +0x1A of the 0x18-stride tile record at 0x0212C648: the two tile-map words the
// on-screen position is measured against.
struct Tile { u8 pad[0x18]; u16 w; u16 h; };

// 0x0212CEB0 read as bytes: +0x0C and +0x38/+0x39 are single bytes here, and the
// animation ladder only ever touches those.
struct RecB {
    u8  pad00[0x0C];
    u8  f0C;             // +0x0C
    u8  f0D;             // +0x0D
    u8  pad0E[0x2A];
    u8  f38;             // +0x38
    u8  f39;             // +0x39
    u8  pad3A[0x5A];     // stride 0x94
};

extern "C" {
extern u32 g_02134954; // 0x02134954 flag word
extern u8  g_0212c7c8[];    // 0x0212C7C8  [1] is a row selector, [0x53] a nibble source
extern u8  g_02134aa8[];    // 0x02134AA8  six byte flags at +0x30..+0x36
extern s16 g_020dbc88[];    // 0x020DBC88  the pair of movement deltas
extern u16 g_020dbc9c[];    // 0x020DBC9C
extern u16 g_020dbc12[];    // 0x020DBC12

void  Ent_Free(RecX* a);                    // 0x0204BE88
void  func_02050390(RecX* a, RecX* t, int x, int y);   // 0x02050390
void  func_02029b38(u16 v);                // 0x02029B38
void  func_020742cc(RecX* a);               // 0x020742CC
RecX* F_02076858(int kind, int sub, int flg);   // 0x02076858
int   func_02081b64(void);                 // 0x02081B64

// rom: 0x020733c8 Cls_020dbcac_vf00
void Cls_020dbcac_vf00(RecX* a) {
    func_020742cc(a);
    g_02134aa8[0x30] = 0xFF;
    g_02134aa8[0x31] = 0xFF;
    g_02134aa8[0x32] = 0;
    g_02134aa8[0x34] = 0xFF;
    g_02134aa8[0x35] = 0xFF;
    g_02134aa8[0x36] = 0;
    a->f17 = 0;
    ((W32*)&a->f7C)->h[0] = 255 + 35;
    g_02134954 = 0;
    if (a->id == 11) {
        func_02029b38(g_020dbc9c[g_0212c7c8[1]]);
        return;
    }
    if (func_02081b64()) {
        RecX* t = F_02076858(0x58, 11, 0);
        if (t == 0) return;
        func_02050390(a, t, 0, 0);
        Ent_Free(a);
        return;
    }
    func_02029b38(g_020dbc12[g_0212c7c8[1]]);
}

// rom: 0x020734a4 Cls_020dbcac_vf01
void Cls_020dbcac_vf01(RecX* a) {
    if ((g_02134954 & 0x10) == 0) return;
    W32* w = (W32*)&a->f7C;
    if (w->h[0] != 0) {
        w->h[0] = (u16)(w->h[0] - 1);
    }
    switch (w->h[0]) {
    case 0:
        a->f14 = 2;
        return;
    case 130:
    case 150:
    case 170:
    case 210:
    case 289:
        break;
    case 260:
    default:
        return;
    }
    RecX* t = F_02076858(0x58, 6, 0);
    if (t == 0) return;
    s32 d0 = (s32)g_020dbc88[a->f17] << 16;
    s32 d1 = (s32)g_020dbc88[a->f17 + 1] << 16;
    func_02050390(a, t, d0, d1);
    a->f17 += 2;
}
}
