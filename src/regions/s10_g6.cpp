// Cluster 0x0206cc9c..0x0206dc1c -- the setup/teardown halves of the screen state machine that
// owns the 0x0206DC1C+ Chime/cog cluster (see src/regions/r06dc1c.cpp for the other half).
//
// Same idiom as that file: a state byte at +0x14 (with +0x0A as the "which variant" byte),
// the packed +0x1C control word, the +0x17/+0x18 timers, and the animation library at
// 0x0206D5E0 / 0x0208365C / 0x0208366C / 0x020859E0 (thumb) / 0x02085980 (thumb).  The shared
// "leave the state" tail `if (this->f0b != GetGlobalContext()->curChar) Ent_Free(this);`
// appears verbatim in func_0206dadc / func_0206db30 / func_0206dbe0.
#define EXTERN_C_DECL extern "C"

#include "s10.h"
 #include "../region.h"

extern "C" u32 g_entSlots[];

extern "C" u8 data_020dacf2[];
extern "C" u16 MapTileAt2(...);
extern "C" u32 L_020862a8(...);

extern "C" u8* g_tbl19[];
extern "C" s16 g_dirS8[];
extern "C" s32 L_02083d28(...);

extern "C" u8 En_table[];
extern "C" u16 data_020dad28[];
extern "C" void* F_02076858(...);

extern "C" void F_02081088(...);
extern "C" void Ent_RecalcBox(...);
extern "C" const s16 data_020dad18[];
extern "C" void Obj_SetTile(...);

extern "C" void Func_020852f8(...);
extern "C" s32 f2085ccc(...);
extern "C" u16 data_020dacfa[];
extern "C" u8 data_0212c7c8[];
extern "C" int Ent_Free(...);
extern "C" int A6_TileStore16(...);
extern "C" int A6_TileStore8(...);
extern "C" int Obj_Commit(...);
extern "C" void Ent_PlaySfx(...);

// ---------------------------------------------------------------- external callees
// Names differ from the header's only where s10.h already declares a different arity for the
// same address; the call-site relocation is masked, so the local name is free to differ.
extern "C" {
int func_0204fd40(...); // 0x0204FD40
void  func_0205031c(void* self);                      // 0x0205031C
void  func_02050390(void* a, void* b, s32 c, s32 d);  // 0x02050390
void  Scroll_SetTarget(void* a, void* b, s32 c);         // 0x0205069C
s32   Scroll_Update(void* a);                         // 0x020506D8
s32   func_0205b6f0(void);                            // 0x0205B6F0
void  func_0206cb84(void* self);                      // 0x0206CB84
// s10.h declares 0x02085CCC as void; the call sites here test its result, and a C-linkage
// redeclaration with a different return type is rejected, so it gets a local name.
s32   s10g6_f85ccc(void* a);                         // 0x02085CCC
// 0x02086120 cannot be spelled `func_02086120`: mwcc already carries a prototype for that
// address and rejects the redeclaration as C-linkage overloading.
void* L_02086120(void* a);                         // 0x02086120  thumb
void  func_020852f8(void* a, u32 b, u8 c);            // 0x020852F8  thumb
u16   A6_TileLoad16(u16 a, u16 b);                    // 0x0208367C  thumb
u8    MapTileAt(u16 a, u16 b);                    // 0x02083D4C  thumb
s32   s10g6_f83d28(void* a);                         // 0x02083D28  thumb, one argument
// Defined below, called from above.
void  func_0206d350(void* p);
int func_0206d3d0(int r0);
int func_0206d5e0(int r0);
void  func_02089988(void* a);                         // 0x02089988  thumb
void  func_02021c28(u16 a, u16 b, u16 c);             // 0x02021C28
}

// ---------------------------------------------------------------- external data
extern "C" {
u8 En_sharedState[];
u8 data_0212c648[];
u8 data_021349c0[];
char data_020dad08[];
char data_020dad54[];
char data_021161c0[];
char data_02115ee8[];
char data_02115ef8[];
char data_02115f00[];
char data_02115f20[];
char data_02115f50[];
s8    data_020dab5c[];   // 0x020DAB5C  s8 pairs (ldrsb), indexed 2*f0a / 2*f0a+1
u8    data_020dab54[];   // 0x020DAB54  u16 pairs, indexed f18 (explicit *2)
s16   g_020dad18[];   // 0x020DAD18  s16 pairs, indexed f2b>>2
u16   g_020dad28[];   // 0x020DAD28  u16
u16   data_020dad48[];   // 0x020DAD48  u16, indexed f0a
const s16 data_020daf6c[];  // 0x020DAF6C  s16 pairs, indexed f0a (const: it is what
                            //   makes mwcc hoist both loads above both stores)
u16   g_020dacfa[];   // 0x020DACFA  u16, indexed the actor count
void* g_02103da4[];   // 0x02103DA4  record base per player index
u32   data_021160ae[];   // 0x021160AE  4 bytes per character
u32   data_021160ca[];   // 0x021160CA  4 bytes per character
void* g_0212cf44[];   // 0x0212CF44
void* g_0212cfd8[];   // 0x0212CFD8
void* g_0212d06c[];   // 0x0212D06C
ActFn data_02115f48[];  // 0x02115F48
ActFn data_02115f98[];  // 0x02115F98
}

// The +0x1C control word seen as a 2-bit field.  Only through this view does mwcc emit the
// ROM's `lsl #30 / lsr #30` truncation; spelled as `(ctrl & 3) ^ 1` it folds to a single
// `and #3` and is two words short.
struct G6Bits { u32 lo : 2; u32 rest : 30; };
// The same word with the other packed fields the setup states write.
struct G6Ctrl { u32 lo : 2; u32 : 8; u32 b10 : 2; u32 : 2; u32 b14 : 2; u32 b16 : 4; u32 : 10; u32 b30 : 2; };

extern "C" {

// rom: 0x0206cc9c func_0206cc9c
static inline void s10g6_hit(void* p, void** slot, s16 x, s16 y)
{
    void* e;
    if (L_02086120(*slot) == 0)
        return;
    e = *slot;
    if (((F(u16, e, 0x50) & F(u16, p, 0x50)) >> 14) == 0)
        return;
    if (F(u16, p, 0x7c) >= (u16) (F(s16, e, 0x32) - x) && F(u16, p, 0x7e) >= (u16) (F(s16, e, 0x36) - y))
        Func_020852f8(e, F(u32, p, 0xc), F(u8, p, 0x2b));
}
void func_0206cc9c(void* p)
{
    s16 x, y;
    func_0206cb84(p);
    switch (F(u8, p, 0xa)) {
    case 0:
    case 3:
        x = F(s16, p, 0x78);
        y = F(s16, p, 0x7a);
        break;
    case 1:
        x = F(u16, p, 0x78) - F(u16, p, 0x7c);
        y = F(s16, p, 0x7a);
        break;
    case 2:
        x = F(s16, p, 0x78);
        y = F(u16, p, 0x7a) - F(u16, p, 0x7e);
        break;
    }
    s10g6_hit(p, &F(void*, En_table, 0x28), x, y);
    s10g6_hit(p, &F(void*, En_table, 0xbc), x, y);
    s10g6_hit(p, &F(void*, En_table, 0x150), x, y);
    s10g6_hit(p, &F(void*, En_table, 0x1e4), x, y);
}

// rom: 0x0206cea0 func_0206cea0
int func_0206cea0(void* p)
{
    if (F(u8, p, 0x72) != 0) {
        if (F(u32, p, 0x60) != (F(u32, p, 0x60) & F(u32, (En_sharedState + 0x30), F(u8, p, 0x52) * 4)))
            return 1;
    } else if (F(u32, p, 0x60) == (F(u32, p, 0x60) & F(u32, (En_sharedState + 0x30), F(u8, p, 0x52) * 4)))
        return 1;
    return 0;
}

// rom: 0x0206cef8 func_0206cef8
void func_0206cef8(void* p)
{
    void* o = F_02076858(0x4a, 0, 0);
    u32 a;
    if (o == 0)
        return;
    a = F(u8, p, 0x0a);
    func_02050390(p, o, (s32)data_020dab5c[a * 2] << 16,
                     (s32)data_020dab5c[a * 2 + 1] << 16);
    F(u8, o, 0x2b) = (F(u8, p, 0x0a) ^ 2) << 3;
    F(u32, o, 0x0c) = F(u16, data_020dab54, F(u8, p, 0x18) * 2);
}

// rom: 0x0206cf74 func_0206cf74 (Dispatch_14_0206cf74)
extern "C" int func_0206cf74(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_020dad08);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206cf90 func_0206cf90
void func_0206cf90(void* p)
{
    if (F(u8, p, 0xb) & g_entSlots[data_0212c7c8[0] - 1]) {
        Ent_Free(p);
        return;
    }
    F(u8, p, 0x14) = 1;
    F(u32, p, 0xc) = 0x80;
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    F(void*, p, 0x48) = data_020dacf2;
    func_0206d350(p);
    Obj_SetTile(p, 0);
    if (data_0212c7c8[1] >= 5)
        F_02081088(p, data_020dad28[(*(u8**) (g_tbl19[data_0212c7c8[1]] + data_0212c7c8[0x48] * 8))[1]]);
    else
        F_02081088(p, data_020dacfa[data_0212c7c8[1]]);
}

// rom: 0x0206d060 func_0206d060
void func_0206d060(void* p)
{
    u16 m;
    s32 d;
    if (f2085ccc(p) != 0)
        return;
    m = MapTileAt2(F(u16, p, 0x7c), F(u16, p, 0x50));
    if (m == 0x4009)
        return;
    d = m - 0x400a;
    if ((u16) d <= 3) {
        F(u8, p, 0x2b) = (u32) (d << 30) >> 27;
        F(u8, p, 0x14) = 2;
        F(u8, p, 0x17) = 0x20;
        Ent_PlaySfx(0x15);
        func_0206d3d0((int) p);
        m = MapTileAt2((u16) (F(u16, p, 0x7c) + g_dirS8[F(u8, p, 0x2b) >> 3]), F(u16, p, 0x50));
        if (m == 0x148 || m == 0x14a)
            F(s16, p, 0x3a) = -2;
        return;
    }
    {
        void* o = F_02076858(0xf, 4, 0);
        if (o != 0)
            Ent_RecalcBox(p, o);
    }
    Ent_Free(p);
}

// rom: 0x0206d154 func_0206d154
void func_0206d154(void* p)
{
    u32 f;
    func_0204fd40(p);
    f = L_020862a8(p);
    if (f != 0) {
        if (f & 1) {
            F(u8, F(void*, En_table, 0x28), 0x41) = 0xb8;
            func_02089988(En_table);
        }
        if (f & 2) {
            F(u8, F(void*, En_table, 0xbc), 0x41) = 0xb8;
            func_02089988(En_table + 0x94);
        }
        if (f & 4) {
            F(u8, F(void*, En_table, 0x150), 0x41) = 0xb8;
            func_02089988(En_table + 0x128);
        }
        if (f & 8) {
            F(u8, F(void*, En_table, 0x1e4), 0x41) = 0xb8;
            func_02089988(En_table + 0x1bc);
        }
    }
    F(u8, p, 0x17) = F(u8, p, 0x17) - 1;
    if (F(u8, p, 0x17) != 0)
        return;
    if (f2085ccc(p) != 0)
        return;
    F(s16, p, 0x3a) = 0;
    if (L_02083d28(p) != 0) {
        void* o = F_02076858(0xf, 4, 0);
        s32 i;
        if (o != 0)
            Ent_RecalcBox(p, o);
        i = F(u8, p, 0x2b) >> 2;
        ((G6Bits*)&F(u32, p, 0x1c))->lo = 0;
        F(s16, p, 0x32) = F(s16, p, 0x32) + data_020dad18[i];
        F(s16, p, 0x36) = F(s16, p, 0x36) + data_020dad18[i + 1];
        func_0206d350(p);
        A6_TileStore16(0, F(u16, p, 0x7c), F(u16, p, 0x50));
        F(u8, p, 0x14) = 3;
        F(u8, p, 0x17) = 0x3c;
        return;
    }
    F(u8, p, 0x14) = 1;
    func_0206d350(p);
}

// rom: 0x0206d2e0 func_0206d2e0
void func_0206d2e0(void* p)
{
    F(u8, p, 0x17) = F(u8, p, 0x17) - 1;
    if (F(u8, p, 0x17) != 0) {
        G6Bits* a = (G6Bits*)&F(u32, p, 0x1c);
        a->lo = a->lo ^ 1;
        return;
    }
    F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    F(u8, p, 0x14) = 1;
    A6_TileStore16(0x4009, F(u16, p, 0x7c), F(u16, p, 0x50));
}

// rom: 0x0206d350 func_0206d350
void func_0206d350(void* p)
{
    F(u16, p, 0x7c) = ((F(s16, p, 0x32) - F(u16, data_0212c648, 0x18)) >> 4)
                    | (((F(s16, p, 0x36) - F(u16, data_0212c648, 0x1a)) >> 4) << 6);
    F(u16, p, 0x78) = A6_TileLoad16(F(u16, p, 0x7c), F(u16, p, 0x50));
    F(u8, p, 0x7a) = MapTileAt(F(u16, p, 0x7c), F(u16, p, 0x50));
    A6_TileStore16(0x4009, F(u16, p, 0x7c), F(u16, p, 0x50));
    A6_TileStore8(0xf, F(u16, p, 0x7c), F(u16, p, 0x50));
}

// rom: 0x0206d3d0 func_0206d3d0 (Tiny_2C_0206d3d0)
int func_0206d3d0(int r0)
{
    A6_TileStore16(F(u16, r0, 0x78), F(u16, r0, 0x7c), F(u16, r0, 0x50));
    return A6_TileStore8(F(u8, r0, 0x7a), F(u16, r0, 0x7c), F(u16, r0, 0x50));
}

// rom: 0x0206d3fc func_0206d3fc (Dispatch_14_0206d3fc)
extern "C" int func_0206d3fc(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_020dad54);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206d418 func_0206d418
asm void func_0206d418(void* p)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r5, r0
    ldr r0, [r5, #0x1c]
    mov r4, #1
    bic r0, r0, #3
    orr r1, r0, #1
    mov r2, #0x3c
    str r1, [r5, #0x1c]
    ldr r0, [pc, #0x8c]
    strb r4, [r5, #0x14]
    strb r2, [r5, #0x17]
    ldrh r1, [r5, #0x50]
    ldrsh r3, [r5, #0x36]
    ldrh r2, [r0, #0x1a]
    ldrh r6, [r0, #0x18]
    mov r1, r1, asr #0xe
    sub r0, r3, r2
    ldrsh ip, [r5, #0x32]
    mov r0, r0, asr #4
    mov r0, r0, lsl #6
    sub r2, ip, r6
    orr r0, r0, r2, asr #4
    strh r0, [r5, #0x7c]
    cmp r1, #2
    ldrh r1, [r5, #0x7c]
    beq _L206d490
    mov r6, #0x4000
    mov r2, r6
    mov r0, #0x2f
    b _L206d49c
_L206d490:
    mov r6, #0x8000
    mov r2, r6
    mov r0, #0x58
_L206d49c:
    bl func_02021c28
    ldrh r1, [r5, #0x7c]
    mov r0, r4
    mov r2, r6
    dcd REGW(0xfa00586e, 0xfa005866, 0xfa005855)
    ldrb r1, [r5, #0xa]
    mov r0, r5
    and r1, r1, #3
    dcd REGW(0xfa006147, 0xfa00613f, 0xfa00612e)
    mov r0, #0x88
    dcd REGW(0xfa0062ad, 0xfa0062a5, 0xfa006294)
    ldmia sp!, {r4, r5, r6, pc}
    dcd REGW(0x0212c648, 0x0212c628, 0x0212c708)
}

// rom: 0x0206d4d0 func_0206d4d0
void func_0206d4d0(void* p)
{
    u16 m;
    Obj_Commit(p);
    F(u8, p, 0x17) = F(u8, p, 0x17) - 1;
    if (F(u8, p, 0x17) != 0)
        return;
    m = MapTileAt2(F(u16, p, 0x7c), F(u16, p, 0x50));
    if (m == 0x2f || m == 0x58) {
        F(u8, p, 0x14) = 3;
        F(u8, p, 0x17) = 0x1e;
        return;
    }
    F(u8, p, 0x14) = 2;
    Obj_SetTile(p, 4);
}

// rom: 0x0206d530 func_0206d530
void func_0206d530(void* p)
{
    Obj_Commit(p);
    if (!(F(u8, p, 0x29) & 0x80))
        return;
    if (F(u8, p, 0xa) > 4)
        F(u8, p, 0xa) = 4;
    func_02021c28(data_020dad48[F(u8, p, 0xa)], F(u16, p, 0x7c), F(u16, p, 0x50));
    Ent_Free(p);
}

// rom: 0x0206d584 func_0206d584
void func_0206d584(void* p)
{
    {
        G6Bits* a = (G6Bits*)&F(u32, p, 0x1c);
        a->lo = a->lo ^ 1;
    }
    F(u8, p, 0x17) = F(u8, p, 0x17) - 1;
    if (F(u8, p, 0x17) != 0)
        return;
    Ent_Free(p);
}

// rom: 0x0206d5c4 func_0206d5c4 (Dispatch_A_0206d5c4)
extern "C" int func_0206d5c4(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 10);
    r1 = ((int)data_021161c0);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206d5e0 func_0206d5e0 (Tiny_30)
extern "C" int func_0206d5e0(int r0)
{
    int r1, r2, r3;
    r1 = F(u8, r0, 10);
    r3 = ((int)data_020daf6c);
    r2 = r1 << 1;
    r1 = r2 + 1;
    r2 = r2 << 1;
    r1 = r1 << 1;
    r2 = F(s16, r3, r2);
    r1 = F(s16, r3, r1);
    F(u16, r0, 50) = r2;
    F(u16, r0, 54) = r1;
    return r0;
}

// rom: 0x0206d610 func_0206d610 (Dispatch_14_0206d610)
extern "C" int func_0206d610(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115ee8);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206d62c func_0206d62c
void func_0206d62c(void* p)
{
    G6Ctrl* c = (G6Ctrl*)&F(u32, p, 0x1c);
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    c->lo = 2;
    c->b14 = 0;
    c->b30 = 1;
    F(u8, p, 0x17) = 0x1e;
    func_0206d5e0((int) p);
    Obj_SetTile(p, F(u8, p, 0xa));
}

// rom: 0x0206d678 func_0206d678 (Calls_fn_0204be88_0206d678)
extern "C" int func_0206d678(int r0)
{
    int r1;
    r1 = F(u8, r0, 23);
    if (r1 != 0) {
        r1 = r1 - 1;
        F(u8, r0, 23) = r1;
        return r0;
    }
    r1 = F(s16, r0, 50);
    r1 = r1 - 2;
    F(u16, r0, 50) = r1;
    r1 = F(s16, r0, 50);
    if (r1 > -120) {
        return r0;
    }
    r0 = Ent_Free(r0, r1);
    return r0;
}

// rom: 0x0206d6b0 func_0206d6b0 (Dispatch_14_0206d6b0)
extern "C" int func_0206d6b0(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115ef8);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206d6cc func_0206d6cc (Calls_fn_0204be88_0206d6cc)
extern "C" int func_0206d6cc(int r0)
{
    int r1;
    r1 = F(u8, r0, 23);
    if (r1 != 0) {
        r1 = r1 - 1;
        F(u8, r0, 23) = r1;
        return r0;
    }
    r1 = F(s16, r0, 50);
    r1 = r1 + 2;
    F(u16, r0, 50) = r1;
    r1 = F(s16, r0, 50);
    if (r1 < 408) {
        return r0;
    }
    r0 = Ent_Free(r0, r1);
    return r0;
}

// rom: 0x0206d704 func_0206d704 (Dispatch_14_0206d704)
extern "C" int func_0206d704(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115f00);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206d720 func_0206d720
void func_0206d720(void* p)
{
    G6Ctrl* c = (G6Ctrl*)&F(u32, p, 0x1c);
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    c->lo = 1;
    c->b14 = 2;
    c->b30 = 2;
    c->b16 = 5;
    if (F(u8, p, 0xa) != 4)
        c->b10 = 1;
    func_0206d5e0((int) p);
    F(s16, p, 0x32) = F(s16, p, 0x32) + F(s16, data_021349c0, 0x26);
    Obj_SetTile(p, F(u8, p, 0xa));
}

// rom: 0x0206d7a0 func_0206d7a0
void func_0206d7a0(void* p)
{
    func_0206d5e0((int)p);
    F(s16, p, 0x32) = F(s16, p, 0x32) + F(s16, data_021349c0, 0x26);
    if (func_0205b6f0() == 0)
        F(u32, p, 0x1c) = F(u32, p, 0x1c) & ~0xc00u;
}

// rom: 0x0206d7dc func_0206d7dc
void func_0206d7dc(void* p)
{
    G6Ctrl* c = (G6Ctrl*)&F(u32, p, 0x1c);
    if (F(u8, p, 0x14) == 0) {
        F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
        F(u8, p, 0x1b) = 0x4e;
        c->b30 = 0;
        c->b14 = 0;
        F(u8, p, 0x5e) = (F(u8, p, 0x5e) & ~3) | 3;
        F(u8, p, 0x20) = 0x80;
        F(s16, p, 0x32) = F(s16, p, 0x32) + 8;
        F(s16, p, 0x36) = F(s16, p, 0x36) + 8;
        F(u8, p, 0x17) = 0;
        F(u8, p, 0x18) = 0;
        c->lo = 0;
    }
    c->b16 = 0;
    if (F(u8, p, 0x18) != 0) c->lo = 2; else c->lo = 0;
    F(u8, p, 0x17) = F(u8, p, 0x17) + 1;
    if (F(u8, p, 0x17) > 16) {
        F(u8, p, 0x18) = F(u8, p, 0x18) ^ 1;
        F(u8, p, 0x17) = 0;
    }
}

// rom: 0x0206d898 func_0206d898
void func_0206d898(void* p)
{
    if (F(u8, p, 0x14) == 0) {
        G6Ctrl* c = (G6Ctrl*)&F(u32, p, 0x1c);
        F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
        c->lo = 2;
        c->b14 = 1;
        c->b30 = 1;
        func_0206d5e0((int) p);
        Obj_SetTile(p, F(u8, p, 0xa));
        return;
    }
    Obj_Commit(p);
}

// rom: 0x0206d8f0 func_0206d8f0 (Dispatch_14_0206d8f0)
extern "C" int func_0206d8f0(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115f50);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206d90c func_0206d90c
void func_0206d90c(void* p)
{
    G6Ctrl* c = (G6Ctrl*)&F(u32, p, 0x1c);
    void* o;
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    c->lo = 1;
    c->b14 = 1;
    c->b30 = 1;
    F(u8, p, 0x16) = F(u8, GetGlobalContext(), 0xcb0);
    func_0206d5e0((int) p);
    Obj_SetTile(p, F(u8, p, 0xa));
    Scroll_SetTarget(p, &data_021160ae[F(u8, GetGlobalContext(), 0xcb0)], 1);
    c->lo = 0;
    o = F_02076858(0x46, 0x14, 0);
    F(void*, p, 0x58) = o;
    F(void*, o, 0x54) = p;
}

// rom: 0x0206d9a8 func_0206d9a8
void func_0206d9a8(void* p)
{
    Obj_Commit(p);
    ((G6Ctrl*)&F(u32, p, 0x1c))->lo = 1;
    if (F(u8, p, 0x16) != F(u8, GetGlobalContext(), 0xcb0)) {
        F(u8, p, 0x16) = F(u8, GetGlobalContext(), 0xcb0);
        Scroll_SetTarget(p, &data_021160ca[F(u8, GetGlobalContext(), 0xcb0)], 0x18);
        ((G6Ctrl*)&F(u32, F(void*, p, 0x58), 0x1c))->lo = 0;
    }
    if (Scroll_Update(p) == 0)
        return;
    if (F(u8, GetGlobalContext(), 0xcb0) == 0)
        return;
    if (F(u8, GetGlobalContext(), 0xcb0) < 6)
        ((G6Ctrl*)&F(u32, F(void*, p, 0x58), 0x1c))->lo = 1;
}

// rom: 0x0206da58 func_0206da58 (Dispatch_14_0206da58)
extern "C" int func_0206da58(int r0)
{
    int r1, r2;
    r2 = F(u8, r0, 20);
    r1 = ((int)data_02115f20);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    return r0;
}

// rom: 0x0206da74 func_0206da74
void func_0206da74(void* p)
{
    G6Ctrl* c = (G6Ctrl*)&F(u32, p, 0x1c);
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    c->b14 = 3;
    c->b30 = 1;
    F(u8, p, 0x17) = 0x78;
    F(u8, p, 0x18) = 8;
    if (F(u8, p, 0xa) == 0xa)
        c->b30 = 2;
    func_0206d5e0((int) p);
    Obj_SetTile(p, F(u8, p, 0xa));
}

// rom: 0x0206dadc func_0206dadc
void func_0206dadc(void* p)
{
    u8 t = F(u8, p, 0x18);
    if (t == 0) {
        F(u32, p, 0x1c) = (F(u32, p, 0x1c) & ~3u) | 1;
    } else {
        F(u8, p, 0x18) = t - 1;
        return;
    }
    Obj_Commit(p);
    if (F(u8, p, 0xb) == F(u8, GetGlobalContext(), 0xcb0))
        return;
    Ent_Free(p);
}

// rom: 0x0206db30 func_0206db30 (Calls_fn_0204be88_0206db30)
extern "C" int func_0206db30(int r0)
{
    int r1, r2, r4;
    r4 = r0;
    r2 = F(u8, r4, 20);
    r1 = ((int)data_02115f48);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    r0 = (int)GetGlobalContext();
    r1 = (F(u8, r4, 11));
    r0 = (F(u8, r0, 3248));
    if ((r1) == (r0)) {
        return r0;
    }
    r0 = r4;
    r0 = Ent_Free(r0, r1);
    return r0;
}

// rom: 0x0206db6c func_0206db6c
void func_0206db6c(void* p)
{
    G6Ctrl* c = (G6Ctrl*)&F(u32, p, 0x1c);
    F(u8, p, 0x14) = F(u8, p, 0x14) + 1;
    c->b14 = 1;
    c->b30 = 1;
    c->lo = 1;
    F(u8, p, 0x17) = 0xf0;
    Obj_SetTile(p, F(u8, p, 0xa));
}

// rom: 0x0206dbb0 func_0206dbb0 (Calls_fn_0204fd40_0206dbb0)
void func_0206dbb0(void* p)
{
    func_0204fd40(p);
    Obj_Commit(p);
    if (F(u8, p, 0x17)-- == 0)
        F(u8, p, 0xb) = 0xff;
}

// rom: 0x0206dbe0 func_0206dbe0 (Calls_fn_0204be88_0206dbe0)
extern "C" int func_0206dbe0(int r0)
{
    int r1, r2, r4;
    r4 = r0;
    r2 = F(u8, r4, 20);
    r1 = ((int)data_02115f98);
    r1 = (((int*)r1)[r2]);
    r0 = ((int (*)(int, int, int))(r1))(r0, r1, r2);
    r0 = (int)GetGlobalContext();
    r1 = (F(u8, r4, 11));
    r0 = (F(u8, r0, 3248));
    if ((r1) == (r0)) {
        return r0;
    }
    r0 = r4;
    r0 = Ent_Free(r0, r1);
    return r0;
}

}