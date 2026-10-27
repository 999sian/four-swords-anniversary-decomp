// Group G5 -- 0x0206BA80-0x0206CC9C, the "cog / 8-peg" minigame half of the screen
// state-machine block.  Same idioms as r06dc1c.cpp: bump the state byte, reprogram the
// +0x1C control word, reset the +0x17/+0x18 timers, hand over to the animation library
// (0x02085xxx) and the +0x0C "goto animation" helper (0x020859xx, thumb).
#define EXTERN_C_DECL extern "C"

#include "s10.h"
#include "../region.h"

extern "C" void Ent_Free(...);
extern "C" void a5_sound(...);
extern "C" void Win_Apply(...);

extern "C" void* Func_0204bcc8(void);

extern "C" void Ent_RecalcBox(...);

extern "C" u8 data_020daa83[];
extern "C" void data_020daa0f(...);
extern "C" void WmManager_instance(...);

extern "C" u8 data_020daaac[];
extern "C" void Func_020852f8(...);
extern "C" void L_02085fac(...);
extern "C" void En_fxTable(...);
extern "C" s32 Func_02056f30(u16 a);

extern "C" u8 data_020daa94[];
extern "C" void data_020d7e58(...);
extern "C" u8 data_02115dc4[];
extern "C" void g_entSlots(...);
extern "C" u8 data_020dab6c[];

extern "C" u8 data_020daa0c[];
extern "C" void Ent_PlaySfx(...);
extern "C" u8 data_020dab34[];
extern "C" u32 Ent_InheritDir(void* a, void* b);
extern "C" u32 Pad_BitMask(u8 a);

extern "C" void Obj_SetTile(...);
extern "C" char D_02115db0[];
extern "C" char D_02115dcc[];
extern "C" char D_02115e1c[];
extern "C" char D_020dac94[];
extern "C" void _Z11Game_IsBusyv(...);
extern "C" void g_mode500(...);
extern "C" void Obj_Commit(...);

extern "C" {

// ---------------------------------------------------------------- extra globals
extern ActFn s10g5_020daa9c[];   // 0x020DAA9C  dispatch table, indexed by f15-5
extern ActFn s10g5_020daab4[];  // 0x020DAAB4  mode-0 dispatch table, indexed by f14
extern ActFn s10g5_020daa8c[];  // 0x020DAA8C  mode-1 dispatch table, indexed by f14
extern u16 s10g5_021349a0[];   // 0x021349A0  per-peg halfword log
extern u8  s10g5_0212ced8[];   // 0x0212CED8  per-peg actor pointers, stride 0x94
extern u8  s10g5_0212ced2[];   // 0x0212CED2  per-peg u16 seed, byte stride 0x94
extern u8  s10g5_020daaa4[];    // 0x020DAAA4  s8 step table
extern u8  s10g5_020daa94[];    // 0x020DAA94  s8 pair table
extern u8  s10g5_020daa0c[];    // 0x020DAA0C  u8 lut indexed by f17
extern u8  s10g5_020daa83[];    // 0x020DAA83  collision block (odd -> thumb)
extern u8  s10g5_020daaac[];    // 0x020DAAAC  collision block (odd -> thumb)
extern u32 s10g5_02115dc4[1];     // 0x02115DC4  collision block
extern u8  s10g5_020dab34[12]; // 0x020DAB34  12-byte s16-pair table
extern u8  s10g5_020daa0f[];    // 0x020DAA0F  u8 lut indexed by f0a
extern s16 s10g5_020d7e58[];    // 0x020D7E58  s16 lut indexed by 8*k
extern u8  s10g5_0212cebb[];    // 0x0212CEBB  per-peg flags, stride 0x94
extern u32 s10g5_020cf9b8[];    // 0x020CF9B8  per-player u32 team masks
extern u8  g_0212c504[];        // 0x0212C504
extern u32 data_02134900[];     // 0x02134900
extern u8  g_0212c500[];        // 0x0212C500
extern u16 s10g5_020dab6c[];    // 0x020DAB6C  u16 lut indexed by f70
extern u16 s10g5_0212c648[];    // 0x0212C648  camera box halfwords

// ---------------------------------------------------------------- extra callees
void  func_02076a20(void* p, int a, int b);            // 0x02076A20
void  func_020768d8(void* p);                           // 0x020768D8


typedef struct { u8 b[12]; } S10G5_12;

typedef void (*NoArgFn)(void);
typedef struct { u8 lo : 2; u8 rest : 6; } S10G5Lo2;

void  func_0206bae4(void* p);                           // 0x0206BAE4
void  func_0206c18c(void* p);                           // 0x0206C18C
void  func_0206c328(void* p);                           // 0x0206C328
void  func_0206c1c8(void* p);                           // 0x0206C1C8
int   func_0206cea0(void* p);                           // 0x0206CEA0
void  func_0206cc9c(void* p);                           // 0x0206CC9C

void  func_02050840(void* p);                           // 0x02050840
void  func_0204fd40(void* p);                           // 0x0204FD40
void  func_0205063c(void* a, void* b);                  // 0x0205063C
void* func_0204bcc8(void);                              // 0x0204BCC8
void* func_0204bd00(void);                              // 0x0204BD00
void  func_0204c178(int a, void* b);                    // 0x0204C178
void  func_0205031c(void* a, void* b);                  // 0x0205031C
void  func_02085934(void* p, int a);                    // 0x02085934  thumb
int   func_02083d30(int a, int b, int c);               // 0x02083D30  thumb
void  func_020852f8(void* a, u32 b, u8 c);              // 0x020852F8
u32   func_02086078(void* a, void* b);                  // 0x02086078
void  func_02049f0c(u16 a);                             // 0x02049F0C
void  func_02029b38(int a);                             // 0x02029B38
void  func_020859a0(void* p, int a, int b);             // 0x020859A0  thumb
s32   func_02056f30(u16 a);                             // 0x02056F30
void  func_0206cef8(void* p);                           // 0x0206CEF8
void  L_02089524(void* p);                              // 0x02089524  thumb
void  L_0208ae78(void* p);                              // 0x0208AE78  thumb
extern u16 g_0212c5bc;                                  // 0x0212C5BC
extern s16 g_0212c574[3];                               // 0x0212C574

typedef void (*VoidFn)(void*);
typedef u32 (*U32Fn1)(void*);


// rom: 0x0206ba80 func_0206ba80
void func_0206ba80(void* p)
{
    F(u32, F(void*, p, 0x54), 0x58) = 0;
    func_02085fac(F(int, p, 0x54));
    func_020859e0(p, 0);
    F(u8, p, 0x15)++;
}

// rom: 0x0206bab8 func_0206bab8
void func_0206bab8(void* p)
{
}

// rom: 0x0206babc func_0206babc
void func_0206babc(void* p)
{
    if (F(s16, p, 0x3a) == 0)
        func_0206bae4(p);
    F(u8, F(u32, p, 0x54), 0x17) = 2;
}

// rom: 0x0206bae4 func_0206bae4
void func_0206bae4(void* p)
{
    if (((int (*)(void*))func_02085c28)(p) == 0)
        func_02076a20(p, 0xd, 0);
    F(u32, p, 0x1c) &= ~3u;
    F(u8, p, 0x14) = 3;
    F(u8, p, 0x17) = 0x1e;
}

// rom: 0x0206bb28 func_0206bb28
void func_0206bb28(void* p)
{
    func_0206bae4(p);
}

// rom: 0x0206bb34 func_0206bb34
void func_0206bb34(void* p)
{
    void* o;
    u32 v;
    func_0205031c(F(void*, p, 0x54), p);
    v = 1;
    func_020859e0(p, v);
    if ((F(u16, g_0212c594, 0) & 1) == 0)
        v = 0;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | (v & 3u);
    if (F(u8, p, 0x17)-- != 0)
        return;
    F(void*, F(void*, p, 0x54), 0x58) = p;
    o = F(void*, p, 0x54);
    g_02134954[F(u8, o, 0x52)] |= F(u32, o, 0x7c);
    func_02085fd0(o);
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    F(u8, p, 0x14) = 1;
    F(u8, p, 0x15) = 0;
    F(u8, p, 0x17) = 0xf;
    func_02085f80(0x22d);
}

// rom: 0x0206bbf4 func_0206bbf4
void func_0206bbf4(void* p)
{
    void* o = Alloc_Class(0x39, 0, 0);
    u16 t;
    if (o == 0)
        return;
    t = F(u16, s10g5_0212ced2 + F(u8, p, 0x0a) * 0x94, 0) >> 1;
    F(u16, o, 0x32) = (u16)(((t & 0x3f) << 4) | 8);
    F(u16, o, 0x36) = (u16)(((t & 0xfc0) >> 2) | 8);
    F(u16, o, 0x50) = F(u16, p, 0x50);
}

// rom: 0x0206bc60 func_0206bc60
int func_0206bc60(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)D_02115db0);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206bc7c func_0206bc7c
void func_0206bc7c(void* p)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0xc000u) | 0xc000;
    F(u8, p, 0x14)++;
    F(u8, p, 0x17) = 7;
    func_020859e0(p, 0);
}

// rom: 0x0206bcb8 func_0206bcb8
void func_0206bcb8(void* p)
{
    func_02085980(p);
    if (--F(u8, p, 0x17) == 0)
        func_0204be88(p);
}

// rom: 0x0206bce4 func_0206bce4
void func_0206bce4(void* p)
{
    switch (F(u16, p, 0x7e)) {
    case 0:
        s10g5_020daab4[F(u8, p, 0x14)](p);
        func_02085d78(p);
        s10g5_021349a0[F(u8, p, 0x74)] = F(u16, p, 0x7c);
        break;
    case 1:
        s10g5_020daa8c[F(u8, p, 0x14)](p);
        break;
    case 2:
        if (F(u8, p, 0x14) == 0)
            func_0206c18c(p);
        break;
    }
}

// rom: 0x0206bd70 func_0206bd70
void func_0206bd70(void* p)
{
    void* a;
    void* b;
    a = Func_0204bcc8();
    if (a == 0)
        return;
    b = func_0204bd00();
    if (b == 0)
        return;
    F(u8, a, 8) = 6;
    F(u8, b, 8) = 6;
    F(u8, a, 9) = 0x40;
    F(u8, b, 9) = 0x40;
    F(u8, a, 0x0a) = F(u8, p, 0x0a);
    F(u8, b, 0x0a) = F(u8, p, 0x0a);
    F(void*, a, 0x54) = p;
    F(void*, b, 0x54) = p;
    F(u16, a, 0x7e) = 1;
    F(u16, b, 0x7e) = 2;
    Ent_RecalcBox(p, b);
    F(u16, b, 0x50) = (u16)(F(u16, p, 0x50) | 3);
    func_0204c178(6, a);
    func_0204c178(6, b);
    F(u8, p, 0x14) = 1;
    if (F(u8, p, 0x0a) & 1)
        F(void*, p, 0x48) = data_020daa83;
    else
        F(void*, p, 0x48) = data_020daaac;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    F(u32, p, 0x0c) = 0x80;
    {
        int k = F(u8, p, 0x0a) * 2;
        int dx = ((volatile s8*)data_020daa94)[k];
        int x = F(s16, p, 0x32);
        int y = F(s16, p, 0x36);
        int dy = ((volatile s8*)data_020daa94)[k + 1];
        F(s16, p, 0x32) = x + dx;
        F(s16, p, 0x36) = y + dy;
    }
    F(u8, p, 0x1a) = 1;
    F(s16, p, 0x78) = F(s16, p, 0x32);
    F(s16, p, 0x7a) = F(s16, p, 0x36);
    Ent_RecalcBox(p, a);
    F(u16, a, 0x50) = F(u16, p, 0x50);
    int tile = data_020daa0c[F(u8, p, 0x17)];
    F(u8, p, 0x74) = F(u8, p, 0x0b);
    F(u16, p, 0x76) = tile;
    Obj_SetTile(p, F(u8, p, 0x0a));
}

// rom: 0x0206bec4 func_0206bec4
void func_0206bec4(void* p)
{
    L_02089524(p);
    if (F(u16, p, 0x7c) == 0)
        return;
    F(u8, p, 0x2b) = F(u8, p, 0x0a) << 3;
    func_0204fd40(p);
    func_0206c328(p);
}

// rom: 0x0206befc func_0206befc
void func_0206befc(void* p)
{
    func_02050840(p);
    s10g5_020daa9c[F(u8, p, 0x15) - 5](p);
}

// rom: 0x0206bf28 func_0206bf28
void func_0206bf28(void* p)
{
    void* peg = *(void **)(s10g5_0212ced8 + F(u8, p, 0x0b) * 0x94);
    if (F(u8, p, 0x75) == 0) {
        u8 i = F(u8, peg, 0x2a);
        if (i == F(u8, p, 0x0a) * 2) {
            u16 ux = (u16)(F(s16, p, 0x32) + F(s8, s10g5_020daaa4, i));
            u16 uy = (u16)(F(s16, p, 0x36) + F(s8, s10g5_020daaa4, i + 1));
            int res = func_02083d30((s16)ux, (s16)uy, F(u16, peg, 0x50));
            if (res == 0 || (u8)(res - 15) >= 17) {
                F(s16, peg, 0x32) = (s16)ux;
                F(s16, peg, 0x36) = (s16)uy;
            }
        }
        F(u8, p, 0x75) = 1;
        F(u8, p, 0x18) = 2;
    }
    if (F(u8, peg, 0x2a) >> 1 != F(u8, p, 0x0a))
        return;
    if (F(u8, peg, 0x29) == 0)
        return;
    func_0206c1c8(p);
    if (F(u8, p, 0x75) != 1)
        return;
    F(u8, p, 0x75) = 2;
    func_02085f80(0xa4);
}

// rom: 0x0206c02c func_0206c02c
void func_0206c02c(void* p)
{
    F(u8, p, 0x75) = 0;
    if (F(u16, p, 0x72) == 0) {
        F(u8, p, 0x14)--;
        return;
    }
    L_02089524(p);
    F(u16, p, 0x72)--;
}

// rom: 0x0206c068 func_0206c068
void func_0206c068(void* p)
{
    F(u8, p, 0x14) = 1;
    F(S10G5Lo2, p, 0x5e).lo = 0;
    F(s16, p, 0x36)--;
    func_020859e0(p, (u8)(F(u8, F(void*, p, 0x54), 0x0a) + 8));
    L_0208ae78(p);
}

// rom: 0x0206c0b0 func_0206c0b0
void func_0206c0b0(void* p)
{
    void* o = F(void*, p, 0x54);
    if (F(u16, o, 0x7c) < 8) {
        F(u32, p, 0x1c) &= ~3u;
        return;
    }
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    u16 d = (F(u16, o, 0x7c) - 8) & 7;
    switch (F(u8, p, 0x0a)) {
    case 0: F(s16, p, 0x36) = F(s16, o, 0x36) - d - 0x10; break;
    case 1: F(s16, p, 0x32) = F(s16, o, 0x32) + d + 0x11; break;
    case 2: F(s16, p, 0x36) = F(s16, o, 0x36) + d + 0x10; break;
    case 3: F(s16, p, 0x32) = F(s16, o, 0x32) - d - 0x11; break;
    }
    u16 t = (u16)((F(u16, F(void*, p, 0x54), 0x7c) - 8) >> 4);
    if (t != F(u8, p, 0x2a)) {
        F(u8, p, 0x2a) = t;
        func_020859e0(p, (u8)(F(u8, p, 0x0a) + t * 4 + 8));
    }
}

// rom: 0x0206c18c func_0206c18c
void func_0206c18c(void* p)
{
    F(u8, p, 0x14) = 1;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    func_020859e0(p, (u8)(F(u8, p, 0x0a) + 4));
    L_0208ae78(p);
}

// rom: 0x0206c1c8 func_0206c1c8
void func_0206c1c8(void* p)
{
    struct Motion {
        u8 pad00[0xa]; u8 f0a, f0b; u32 f0c;
        u8 pad10[8]; u8 f18; u8 pad19[0x17];
        union { s32 x; struct { u16 xFraction; s16 xInteger; }; };
        union { s32 y; struct { u16 yFraction; s16 yInteger; }; };
        u8 pad38[0x3a]; u16 f72, f74, f76;
        u8 pad78[4]; u16 f7c;
    };
    struct Slot { Motion* actor; u8 pad04[0x90]; };
    Motion* actor;
    int dir;
    s16 x, y, delta;
    Motion* self = (Motion*)p;
    actor = ((Slot*)En_fxTable)[self->f0b].actor;
    dir = ((u8*)data_020daa0f)[self->f0a];
    if (self->f76 > self->f7c) {
        x = actor->xInteger;
        y = actor->yInteger;
        Func_020852f8(actor, self->f0c, dir);
        if (x != actor->xInteger || y != actor->yInteger) {
            switch (self->f0a) {
            case 0: delta = actor->yInteger - y; break;
            case 1: delta = x - actor->xInteger; break;
            case 2: delta = y - actor->yInteger; break;
            case 3: delta = actor->xInteger - x; break;
            }
            s16 amount = delta << 8;
            u32 nextX = self->x + amount * ((s16*)data_020d7e58)[dir * 8];
            u32 nextY = self->y - amount * ((s16*)data_020d7e58)[dir * 8 + 64];
            self->x = nextX;
            self->y = nextY;
            func_0206c328(self);
            if (self->f76 <= self->f7c) Ent_PlaySfx(0x12);
            else if (--self->f18 == 0) {
                self->f18 = 8;
                Ent_PlaySfx(0x8b);
            }
        }
    }
    GetGlobalContext();
    if (((int (*)(void))_Z11Game_IsBusyv)() == 0) self->f72 = 600;
}

// rom: 0x0206c328 func_0206c328
void func_0206c328(void* p)
{
    switch (F(u8, p, 0x0a)) {
    case 0: F(s16, p, 0x7c) = F(s16, p, 0x36) - F(u16, p, 0x7a); break;
    case 1: F(s16, p, 0x7c) = F(u16, p, 0x78) - F(s16, p, 0x32); break;
    case 2: F(s16, p, 0x7c) = F(u16, p, 0x7a) - F(s16, p, 0x36); break;
    case 3: F(s16, p, 0x7c) = F(s16, p, 0x32) - F(u16, p, 0x78); break;
    }
}

// rom: 0x0206c398 func_0206c398
int func_0206c398(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)D_02115dcc);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206c3b4 func_0206c3b4
void func_0206c3b4(void* p)
{
    F(u8, p, 0x16) = (F(u8, p, 0x0a) >> 3) & 0x1f;
    F(u8, p, 0x0a) = F(u8, p, 0x0a) & 7;
    if (F(u8, p, 0x0a) & 7) {
        F(u8, p, 0x14) = 1;
    } else {
        F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
        func_02085fac((int)p);
        F(u8, p, 0x14) = 3;
    }
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~0x30u) | 0x10;
    F(u8, p, 0x2e) = 4;
    F(s16, p, 0x3a)--;
    F(void*, p, 0x48) = data_02115dc4;
    F(u32, p, 0x60) = Pad_BitMask(F(u8, p, 0x0b));
    F(u16, p, 0x64) = F(u8, p, 0x17);
    if (Game_IsBusy(GetGlobalContext()) == 0) {
        S10G5_12 t = *(S10G5_12*)data_020dab34;
        u32 i;
        for (i = 0; i < 12; i++) {
            if (t.b[i] == F(u8, p, 0x17)) {
                F(u16, p, 0x64) += 500;
                break;
            }
        }
    }
    func_020859e0(p, 0);
}

// rom: 0x0206c4c0 func_0206c4c0
void func_0206c4c0(void* p)
{
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    F(u8, p, 0x17) = 20;
    func_020768d8(p);
}

// rom: 0x0206c4e0 func_0206c4e0
void func_0206c4e0(void* p)
{
    if (F(u8, p, 0x0a) == 1) {
        u8 i;
        for (i = 0; i < 4; i++) {
            if (F(u8, g_0212c7c8 + i, 0x5c) != 0) {
                func_0206c4c0(p);
                return;
            }
        }
        return;
    }
    if (F(u8, p, 0x0a) != 2)
        return;
    if (F(u32, p, 0x60) != (F(u32, p, 0x60) & g_02134954[F(u8, p, 0x52)]))
        return;
    func_0206c4c0(p);
}

// rom: 0x0206c558 func_0206c558
void func_0206c558(void* p)
{
    if (--F(u8, p, 0x17) != 0)
        return;
    F(u8, p, 0x14)++;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    func_02085fac((int)p);
}

// rom: 0x0206c594 func_0206c594
void func_0206c594(void* p)
{
    func_02085980(p);
    if (F(u8, p, 0x47) != 0) {
        void* peg;
        void* ctx;
        u32 d;
        ctx = GetGlobalContext();
        if (Game_IsBusy(ctx) == 0 && F(u8, p, 0x47) == 2 && *(u8*)func_02093b5c() == 0) {
            (g_0212ceb0 + 0xb)[(F(u8, p, 0x47) - 1) * 0x94] = 0;
            F(u8, p, 0x47) = 0;
            return;
        }
        peg = *(void**)(s10g5_0212ced8 + (F(u8, p, 0x47) - 1) * 0x94);
        g_02134954[F(u8, p, 0x52)] |= ((u32*)g_020cf9b8)[F(u8, p, 0x16)];
        d = Ent_InheritDir(p, peg);
        if (d & 0xf) {
            if (d < 0x10)
                F(u32, p, 0x1c) |= 4;
            else
                F(u32, p, 0x1c) &= ~4u;
        }
        if (g_0212c504[0] == F(u8, peg, 0x0a) || Game_IsBusy(ctx) == 0) {
            func_02049f0c(F(u16, p, 0x64));
            F(u8, p, 0x18) = 1;
        }
        F(u8, p, 0x47) = 0;
        F(u8, peg, 0x3d) = 0xf8;
        return;
    }
    if (data_02134900[0] == 0)
        return;
    if (g_0212c500[0] == 9 && F(u16, p, 0x64) == 0x292) {
        func_02049f0c(F(u16, p, 0x64));
        data_02134900[0] = 0;
    }
}

// rom: 0x0206c704 func_0206c704
int func_0206c704(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)D_02115e1c);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206c720 func_0206c720
void func_0206c720(void* p)
{
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    F(u8, p, 0x14)++;
    F(u32, p, 0x1c) &= ~0xc000u;
    F(S10G5Lo2, p, 0x5e).lo = 0;
    F(u32, p, 0x1c) &= ~0xc0000000u;
    F(u8, p, 0x17) = 0xfc;
    func_02085cf8(p);
    g_0212c574[0] = g_0212c574[1] = 0x200;
    g_0212c574[2] = 0;
    func_0205063c(g_0212c574, p);
    F(s16, p, 0x3a) = 0x10;
    func_02029b38(0x1b);
    if (F(u8, p, 0x0a) == 0) {
        func_020859a0(p, 0, 3);
        func_02076fe0(0x19);
    } else {
        func_020859e0(p, 0);
    }
}

// rom: 0x0206c7cc func_0206c7cc
void func_0206c7cc(void* p)
{
    if (F(u8, p, 0x0a) == 0)
        func_02085934(p, 3);
    else
        func_02085980(p);
    if (F(u8, p, 0x17) != 0) {
        g_0212c574[0] = g_0212c574[1] = F(u8, p, 0x17) + 0x100;
        g_0212c574[2] = 0;
        func_0205063c(g_0212c574, p);
        F(s16, p, 0x3a) = F(u8, p, 0x17) >> 4;
        F(u8, p, 0x17) -= 4;
        return;
    }
    F(u8, p, 0x14)++;
    F(u8, p, 0x17) = 0x5a;
}

// rom: 0x0206c850 func_0206c850
void func_0206c850(void* p)
{
    if (F(u8, p, 0x17) == 0)
        g_0212c7c8[0x6e] = 4;
    else
        F(u8, p, 0x17)--;
    if (F(u8, p, 0x0a) == 0)
        func_02085934(p, 3);
    else
        func_02085980(p);
}

// rom: 0x0206c894 func_0206c894
int func_0206c894(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)D_020dac94);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206c8b0 func_0206c8b0
void func_0206c8b0(void* p)
{
    struct TileActor {
        u8 pad00[0xA]; u8 f0a, f0b; u32 f0c; u8 pad10[4];
        u8 f14, f15, f16, f17, f18; u8 pad19[3]; u32 f1c;
        u8 pad20[0xB]; u8 f2b; u8 pad2c[6]; s16 x; u8 pad34[2]; s16 y;
        u8 pad38[0x18]; u16 f50; u8 pad52[0xE]; u32 f60;
        u16 f64, f66; u8 f68; u8 pad69[7]; u16 f70;
        u8 f72, pad73; u32 f74; s16 f78, f7a; u16 f7c, f7e;
    };
    TileActor* a = (TileActor*)p;
    a->f66 = a->f17 * 60;
    a->f1c = (a->f1c & ~3u) | 1;
    a->f64 = a->f66;
    a->f17 = 16;
    a->f18 = 0;
    u32 base = Func_02056f30(a->f50) + 4;
    s32 x = a->x - s10g5_0212c648[12];
    s32 y = a->y - s10g5_0212c648[13];
    u8 flags = a->f0a;
    a->f70 = (flags >> 4) & 3;
    a->f74 = base + 0x2000 + ((y >> 4) * 64 | (x >> 4));
    a->f0c = ((u16*)data_020dab6c)[a->f70];
    if (!(flags & 8)) a->f14 = 2;
    else {
        a->f14 = 1;
        a->f60 = Pad_BitMask(a->f0b);
    }
    flags = a->f0a;
    u8 dir = flags & 3;
    a->f0a = dir;
    a->f68 = (flags >> 6) & 1;
    a->f72 = (flags >> 2) & 1;
    a->f2b = (dir ^ 2) * 8;
    Obj_SetTile(a, (u8)(dir * 4));
    switch (a->f0a) {
    case 0: case 2:
        a->f78 = a->x - 16; a->f7a = a->y; a->f7c = 32; break;
    case 1: case 3:
        a->f78 = a->x; a->f7a = a->y - 16; a->f7e = 32; break;
    default: break;
    }
}

// rom: 0x0206ca20 func_0206ca20
void func_0206ca20(void* p)
{
    if (func_0206cea0(p)) {
        F(u8, p, 0x14) = 2;
        if (F(u8, p, 0x68) != 0)
            F(u32, p, 0x60) = 0;
    }
}

// rom: 0x0206ca4c func_0206ca4c
void func_0206ca4c(void* p)
{
    if (F(u16, p, 0x64) != 0) {
        F(u16, p, 0x64)--;
        return;
    }
    if (--F(u8, p, 0x17) == 0) {
        F(u8, p, 0x17) = 0x10;
        if (F(u8, p, 0x18) >= F(u16, p, 0x70)) {
            F(u8, p, 0x14) = 3;
            F(u8, p, 0x18) = F(u16, p, 0x70);
        } else {
            func_020859e0(p, (u8)((F(u8, p, 0x0a) << 2) + ++F(u8, p, 0x18)));
        }
    }
    func_02085980(p);
}

// rom: 0x0206cac8 func_0206cac8
void func_0206cac8(void* p)
{
    if ((g_0212c5bc & 0x3f) == 0)
        func_0206cef8(p);
    if (F(u32, p, 0x60) != 0 && func_0206cea0(p) == 0)
        F(u8, p, 0x14) = 4;
    func_0206cc9c(p);
    func_02085980(p);
}

// rom: 0x0206cb1c func_0206cb1c
void func_0206cb1c(void* p)
{
    if (--F(u8, p, 0x17) == 0) {
        F(u8, p, 0x17) = 0x10;
        if (F(u8, p, 0x18) == 0) {
            F(u8, p, 0x14) = 1;
            F(u16, p, 0x64) = F(u16, p, 0x66);
        } else {
            func_020859e0(p, (u8)((F(u8, p, 0x0a) << 2) + --F(u8, p, 0x18)));
        }
    }
    func_02085980(p);
}

// rom: 0x0206cb84 func_0206cb84
void func_0206cb84(void* p)
{
    u8 *q = *(u8 **)((char *)p + 0x74);
    u8 *base = q;
    switch (F(u8, p, 0x0a)) {
    case 0:
        for (;;) {
            u8 v = *(q += 0x40);
            if (v == 0xff || !((u8)(v - 1) >= 31))
                break;
        }
        F(s16, p, 0x7e) = (u32)(q - base) / 4 - 8;
        F(u8, p, 0x73) = (u8)(F(u16, p, 0x7e) >> 4);
        break;
    case 1:
        for (;;) {
            u8 v = *(--q);
            if (v == 0xff || !((u8)(v - 1) >= 31))
                break;
        }
        F(s16, p, 0x7c) = (base - q) * 16 - 8;
        F(u8, p, 0x73) = (u8)(F(u16, p, 0x7c) >> 4);
        break;
    case 2:
        for (;;) {
            u8 v = *(q -= 0x40);
            if (v == 0xff || !((u8)(v - 1) >= 31))
                break;
        }
        F(s16, p, 0x7e) = (u32)(base - q) / 4 - 8;
        F(u8, p, 0x73) = (u8)(F(u16, p, 0x7e) >> 4);
        break;
    case 3:
        for (;;) {
            u8 v = *(++q);
            if (v == 0xff || !((u8)(v - 1) >= 31))
                break;
        }
        F(s16, p, 0x7c) = (q - base) * 16 - 8;
        F(u8, p, 0x73) = (u8)(F(u16, p, 0x7c) >> 4);
        break;
    }
}
}
