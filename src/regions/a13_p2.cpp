// Slice 0x0203432C-0x02034FD8 - the spawn / despawn half of the 0x02030A14 object family.
// Same 0x94-byte `Actor` record as a13_actor.h; every offset below is measured.
//
// The allocator entry points are shared with the rest of the slice and their prototypes in
// a13_actor.h are the whole-slice guesses, so the calls here go through narrow function
// pointers that carry only the argument shape this call site actually sets up.
#define EXTERN_C_DECL extern "C"

#include "a13_actor.h"

extern "C" void func_02035d50(...);
extern "C" void GetGlobalContext(...);

extern "C" void data_020f266e(...);
extern "C" s32 _Z11Game_IsBusyv(void);

extern "C" void Func_0204bcc8(...);
extern "C" void data_020f266b(...);
extern "C" u8* WmManager_instance(void);
extern "C" void func_02035a8c(Actor* self);

extern "C" void func_0204bd00(...);
extern "C" void data_020f2668(...);
extern "C" void* Layout_FindNext(void);
struct A13Fx { void* p; u8 pad[0x90]; };
extern "C" A13Fx En_fxTable[];

extern "C" void Ent_RecalcBox(...);
extern "C" u8 L_02086220(s16 dx, s16 dy);
extern "C" s32 Rand32(void);
extern "C" u16 data_020f267a[];
extern "C" s32 L_02084fd0(Actor* self, void* target);
extern "C" void L_02086200(Actor* self, s32 dir);

extern "C" void func_0204c178(...);
extern "C" void data_020d7e58(...);
extern "C" void data_020d119c(...);
extern "C" void func_02050390(Actor* parent, Actor* self, s32 x, s32 y);
extern "C" u32 g_entSlots[];
extern "C" void Ent_PlaySfx(u32 id);
extern "C" void Obj_SetTile(Actor* self, u8 tile);
extern "C" void func_0204fd40(Actor* self);

extern "C" u8 data_0212c7c8[];

// ---- cross-file entry points, called by the other a13_p*.cpp units ----------------
EXTERN_C_DECL void F_02034730(Actor* self, Actor* other);
EXTERN_C_DECL void F_020347a8(Actor* self);

// ---- in-slice callees above 0x02034FD8, defined by the unit that owns them --------
EXTERN_C_DECL s32 F_020358c4(Actor* self);
EXTERN_C_DECL void F_02035a8c(Actor* self);
EXTERN_C_DECL void F_02035c3c(Actor* self);
EXTERN_C_DECL void F_02035c98(Actor* self);
EXTERN_C_DECL void F_02035ce8(Actor* self);
EXTERN_C_DECL s32 F_02035d50(Actor* self);
EXTERN_C_DECL void F_02035f18(Actor* self);
EXTERN_C_DECL void F_02035f9c(Actor* self);
EXTERN_C_DECL void F_02036064(Actor* self);
EXTERN_C_DECL void F_020360c0(Actor* self);

// ---- globals this range touches that a13_actor.h does not name --------------------
EXTERN_C_DECL s16    g_020d7e58[];  // 0x020D7E58  the 128-entry s16 direction table
EXTERN_C_DECL void*  g_020d11c0[];  // 0x020D11C0  per-state update table, phase != 0
EXTERN_C_DECL void*  g_020d11e0[];  // 0x020D11E0  per-state update table, phase == 0
EXTERN_C_DECL u8     g_020f2668[];  // 0x020F2668
EXTERN_C_DECL u8     g_020f266b[];  // 0x020F266B
EXTERN_C_DECL u8     g_020f266e[];  // 0x020F266E
EXTERN_C_DECL u16    g_020f267a[];  // 0x020F267A
EXTERN_C_DECL u32    g_021348c0[];  // 0x021348C0  [0] a countdown, [1] a tag byte

// The placement helpers take argument shapes the shared header does not describe.  These
// are exactly the shapes the call sites below set up.
typedef Actor* (*AllocFn)(void);
typedef void  (*PlaceFn)(s32, Actor*);
typedef void  (*Set5Fn)(Actor*, Actor*, s32, s32, s32);
typedef void  (*Set4Fn)(Actor*, Actor*, s32, s32);
typedef s32   (*Atan2Fn)(s32, s32);
typedef u32   (*ProbeFn)(Actor*, u32);
typedef Actor* (*MakeFn)(Actor*, s32);
typedef u8    (*FacingFn)(Actor*, s32);
typedef void  (*CallFn)(Actor*);

// 0x0212CED8 indexed by record number: the index is a byte, the stride is 0x94.
#define REC(n) (g_0212ced8[(n)].f00.p)

// rom: 0x0203432c F_0203432c
asm s32 F_0203432c(Actor* self)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov r10, r0
    bl Func_0204bcc8
    movs sb, r0
    beq _L2034500
    bl func_0204bd00
    movs r8, r0
    beq _L2034500
    bl func_0204bd00
    movs r7, r0
    beq _L2034500
    bl func_0204bd00
    movs r6, r0
    beq _L2034500
    bl func_0204bd00
    movs r5, r0
    beq _L2034500
    bl func_0204bd00
    movs r4, r0
    beq _L2034500
    mov r2, #3
    strb r2, [sb, #8]
    strb r2, [r8, #8]
    strb r2, [r7, #8]
    strb r2, [r6, #8]
    strb r2, [r5, #8]
    strb r2, [r4, #8]
    mov r1, #0x2c
    strb r1, [sb, #9]
    strb r1, [r8, #9]
    mov r0, #0x2d
    strb r0, [r7, #9]
    strb r0, [r6, #9]
    strb r1, [r5, #9]
    strb r1, [r4, #9]
    mov r11, #1
    strb r11, [sb, #0xa]
    strb r11, [r8, #0xa]
    strb r2, [r5, #0xa]
    strb r2, [r4, #0xa]
    strb r11, [r7, #0xb]
    strb r11, [r6, #0xb]
    strb r11, [r5, #0xb]
    strb r11, [r4, #0xb]
    str r10, [sb, #0x54]
    str r10, [r8, #0x54]
    str r10, [r7, #0x54]
    str r10, [r6, #0x54]
    str r10, [r5, #0x54]
    str r10, [r4, #0x54]
    str r5, [sb, #0x58]
    str r4, [r8, #0x58]
    str r5, [r7, #0x58]
    str r4, [r6, #0x58]
    mov r0, #0
    strb r0, [sb, #0x75]
    strb r11, [r8, #0x75]
    mov r0, #0x80
    strb r0, [sb, #0x76]
    strb r0, [r8, #0x76]
    str r7, [sb, #0x7c]
    str r6, [r8, #0x7c]
    mov r0, r10
    mov r1, sb
    strb r11, [r6, #0x7e]
    bl Ent_RecalcBox
    mov r0, r10
    mov r1, r8
    bl Ent_RecalcBox
    mov r2, #0
    mov r3, r2
    sub r3, r3, #0x180000
    mov r0, r10
    mov r1, r7
    str r3, [sp]
    bl func_02050390
    mov r0, r10
    mov r1, r6
    mov r2, #0
    mov r3, #0x180000
    bl func_02050390
    ldr r3, [sp]
    mov r0, r10
    mov r1, r5
    mov r2, #0
    bl func_02050390
    mov r3, #0x180000
    mov r0, r10
    mov r1, r4
    mov r2, #0
    bl func_02050390
    mov r1, sb
    mov sb, #4
    mov r0, sb
    bl func_0204c178
    mov r1, r8
    mov r0, sb
    bl func_0204c178
    mov r0, sb
    mov r1, r7
    bl func_0204c178
    mov r0, sb
    mov r1, r6
    bl func_0204c178
    mov r6, #5
    mov r0, r6
    mov r1, r5
    bl func_0204c178
    mov r0, r6
    mov r1, r4
    bl func_0204c178
    mov r1, #2
    strb r1, [r10, #0x7c]
    mov r1, #0
    mov r0, r11
    strb r1, [r10, #0x7d]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2034500:
    mov r0, #0
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x02034508 F_02034508
asm s32 F_02034508(Actor* self)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    mov r10, r0
    bl Func_0204bcc8
    movs sb, r0
    beq _L2034644
    bl func_0204bd00
    movs r8, r0
    beq _L2034644
    bl func_0204bd00
    movs r7, r0
    beq _L2034644
    bl func_0204bd00
    movs r6, r0
    beq _L2034644
    mov r2, #3
    strb r2, [sb, #8]
    strb r2, [r8, #8]
    strb r2, [r7, #8]
    strb r2, [r6, #8]
    mov r1, #0x2c
    strb r1, [sb, #9]
    strb r1, [r8, #9]
    mov r0, #0x2d
    strb r0, [r7, #9]
    strb r1, [r6, #9]
    mov r5, #1
    strb r5, [sb, #0xa]
    strb r5, [r8, #0xa]
    strb r2, [r6, #0xa]
    mov r0, #2
    strb r0, [r7, #0xb]
    strb r0, [r6, #0xb]
    str r10, [sb, #0x54]
    str r10, [r8, #0x54]
    str r10, [r7, #0x54]
    str r10, [r6, #0x54]
    str r6, [sb, #0x58]
    str r6, [r8, #0x58]
    str r6, [r7, #0x58]
    mov r4, #0
    strb r4, [sb, #0x75]
    strb r5, [r8, #0x75]
    mov r0, #0x80
    strb r0, [sb, #0x76]
    mov r0, #0x40
    strb r0, [r8, #0x76]
    str r7, [sb, #0x7c]
    mov r0, r10
    mov r1, sb
    str r7, [r8, #0x7c]
    bl Ent_RecalcBox
    mov r0, r10
    mov r1, r8
    bl Ent_RecalcBox
    mov r0, r10
    mov r1, r7
    bl Ent_RecalcBox
    mov r0, r10
    mov r1, r6
    bl Ent_RecalcBox
    mov r1, sb
    mov sb, #4
    mov r0, sb
    bl func_0204c178
    mov r1, r8
    mov r0, sb
    bl func_0204c178
    mov r0, sb
    mov r1, r7
    bl func_0204c178
    mov r1, r6
    mov r0, #5
    bl func_0204c178
    mov r0, #0x20
    strb r0, [r7, #0x2b]
    strb r4, [r10, #0x7d]
    strb r5, [r10, #0x7c]
    mov r0, r5
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L2034644:
    mov r0, #0
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x0203464c F_0203464c
asm void F_0203464c(Actor* self, Actor* other, u16 v)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r5, r1
    mov r6, r0
    ldrsh r4, [r5, #0x32]
    ldrsh r0, [r6, #0x32]
    ldrsh r3, [r5, #0x36]
    ldrsh r1, [r6, #0x36]
    sub r0, r4, r0
    mov r0, r0, lsl #0x10
    sub r1, r3, r1
    mov r1, r1, lsl #0x10
    mov r0, r0, asr #0x10
    mov r1, r1, asr #0x10
    mov r4, r2
    bl L_02086220
    cmp r4, #4
    ldr r1, =data_020d7e58
    mov r2, r0, lsl #1
    ldrsh r1, [r1, r2]
    movlo r4, #4
    ldr r3, [r5, #0x30]
    ldr r2, [r6, #0x30]
    mul r1, r4, r1
    sub r2, r3, r2
    movs r3, r1, lsl #8
    sub r1, r2, r3
    rsbmi r3, r3, #0
    cmp r2, #0
    rsblt r2, r2, #0
    sub r2, r2, r3
    cmp r2, #0
    add r2, r0, #0x40
    ldr r0, =data_020d7e58
    mov r2, r2, lsl #1
    ldrsh r0, [r0, r2]
    ldr r3, [r6, #0x30]
    movle r1, #0
    mul r0, r4, r0
    add r1, r3, r1
    str r1, [r6, #0x30]
    mov r0, r0, lsl #8
    ldr r2, [r6, #0x34]
    ldr r1, [r5, #0x34]
    rsbs r0, r0, #0
    sub r1, r1, r2
    sub r2, r1, r0
    rsbmi r0, r0, #0
    cmp r1, #0
    rsblt r1, r1, #0
    sub r0, r1, r0
    cmp r0, #0
    ldr r0, [r6, #0x34]
    movle r2, #0
    add r0, r0, r2
    str r0, [r6, #0x34]
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x02034730 F_02034730
void F_02034730(Actor* self, Actor* other) {
    F_0203464c(other, self, other->parent->f7c.h);
    Actor* b = (Actor*)other->prev;
    F_0203464c(b, other, b->parent->f7c.h);
    Actor* c = (Actor*)b->prev;
    F_0203464c(c, b, c->parent->f7c.h);
    Actor* d = (Actor*)c->prev;
    F_0203464c(d, c, d->f7c.h);
    ((Set4Fn)F_02050390)(d, (Actor*)d->f70.p, 0, 1);
}

// rom: 0x020347a8 F_020347a8
void F_020347a8(Actor* self) {
    Actor* a = F_0204bd80(0x2C);
    if (!a) return;
    a->phase = 4;
    a->f17 = self->f17;
    F_0205031c(self, a);
}

// rom: 0x020347dc F_020347dc
void F_020347dc(Actor* self) {
    if (self->phase == 0) {
        ((CallFn)g_020d11e0[self->f14])(self);
        self->f7c.s.b7f = self->f7c.s.b7f - 1;
    } else {
        ((CallFn)g_020d11c0[self->f14])(self);
    }
    F_0208da4c();
    if (F_0208de54()) return;
    if (g_021348c0[1] != F_02093b5c()[0]) {
        u8 i = F_02093b5c()[0];
        g_021348c0[0] = 0xB4;
        g_021348c0[1] = i;
    }
    if (g_021348c0[0] != 0) g_021348c0[0] = g_021348c0[0] - 1;
}

// rom: 0x02034878 F_02034878
asm void F_02034878(Actor* self)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    bl func_02035d50
    cmp r0, #0
    ldmeqfd sp!, {r4, pc}
    ldrb r0, [r4, #0xb]
    cmp r0, #0
    beq _L20348ac
    cmp r0, #1
    beq _L20348fc
    cmp r0, #2
    beq _L203495c
    b _L20349e8
_L20348ac:
    mov ip, #1
    mov r3, #0x78
    mov r2, #0x96
    mov r1, #0x100
    ldr r0, =0x212c7c8
    strb ip, [r4, #0x14]
    strb r3, [r4, #0x17]
    strb r2, [r4, #0x18]
    str r1, [r4, #0xc]
    ldrb r1, [r0, #6]
    mov r2, #0x10
    ldr r0, =data_020f266e
    sub r1, r1, #1
    ldrb r3, [r0, r1]
    mov r0, r4
    mov r1, #3
    strb r3, [r4, #0x45]
    strh r2, [r4, #0x7c]
    bl Obj_SetTile
    b _L20349e8
_L20348fc:
    mov r2, #7
    mov r1, #0x3c
    strb r2, [r4, #0x14]
    ldr r0, =0x212c7c8
    strb r1, [r4, #0x17]
    ldrb r1, [r0, #6]
    ldr r0, =data_020f266b
    mov r2, #0x10
    sub r1, r1, #1
    ldrb r3, [r0, r1]
    mov r0, r4
    mov r1, #3
    strb r3, [r4, #0x45]
    strh r2, [r4, #0x7c]
    bl Obj_SetTile
    mov r0, #0xf
    mov r1, #2
    mov r2, #0x20
    bl F_02076858
    movs r1, r0
    beq _L20349e8
    mov r0, r4
    bl Ent_RecalcBox
    b _L20349e8
_L203495c:
    mov r3, #0xe
    mov r1, #0x100
    mov r2, #0x96
    str r1, [r4, #0xc]
    ldr r0, =0x212c7c8
    strb r3, [r4, #0x14]
    strb r2, [r4, #0x17]
    ldrb r2, [r0, #6]
    mov r0, #0x10
    ldr r1, =data_020f2668
    sub r2, r2, #1
    ldrb r1, [r1, r2]
    strh r0, [r4, #0x7c]
    strb r1, [r4, #0x45]
    bl Rand32
    and r3, r0, #0x1f
    add r0, r3, #2
    mov r0, r0, asr #2
    and r2, r0, #7
    add r1, r2, #0x14
    mov r0, r4
    and r1, r1, #0xff
    strb r3, [r4, #0x2b]
    strb r2, [r4, #0x2a]
    bl Obj_SetTile
    mov r0, #0xf
    mov r1, #2
    mov r2, #0x20
    bl F_02076858
    movs r1, r0
    beq _L20349e0
    mov r0, r4
    bl Ent_RecalcBox
_L20349e0:
    mov r0, #0x9e
    bl Ent_PlaySfx
_L20349e8:
    ldr r0, [r4, #0x54]
    ldr r2, [r4, #0x1c]
    ldr r1, [r0, #0x1c]
    ldr r0, =data_020d119c
    mov r1, r1, lsl #0xc
    mov r1, r1, lsr #0x1c
    bic r2, r2, #0xf00000
    mov r1, r1, lsl #0x1c
    orr r2, r2, r1, lsr #8
    mov r1, r2, lsl #8
    mov r1, r1, lsr #0x1c
    bic r2, r2, #0xf0000
    mov r1, r1, lsl #0x1c
    orr r1, r2, r1, lsr #12
    bic r1, r1, #3
    orr r1, r1, #1
    str r1, [r4, #0x1c]
    str r0, [r4, #0x48]
    bl Rand32
    ldr r1, =0x21348c0
    strb r0, [r4, #0x7f]
    mov r0, #0
    str r0, [r1]
    str r0, [r1, #4]
    ldmia sp!, {r4, pc}
}

// rom: 0x02034a64 F_02034a64
void F_02034a64(Actor* self)
{
    if (data_0212c7c8[5] & 0x80) return;
    if (self->f17 != 0) {
        if (--self->f17 != 0) return;
        self->f28.s.f2a = ((self->f28.s.dir + 0x10) >> 5) & 7;
        Obj_SetTile(self, self->f28.s.f2a + 0x14);
        Ent_PlaySfx(0x9e);
    }
    {
        u8 d = self->f28.s.dir;
        s16 y = -4 - ((self->f7c.h * g_020d7e58[d + 0x40]) >> 8);
        s16 x = (self->f7c.h * g_020d7e58[d]) >> 8;
        func_02050390(self->parent, self, x << 16, y << 16);
    }
    self->f7c.h++;
    if (self->f7c.h >= 0x40) {
        self->f14 = 2;
        self->f17 = 0x3c;
    }
}

// rom: 0x02034b44 F_02034b44
asm void F_02034b44(Actor* self)
{
    ldrb r1, [r0, #0x17]
    sub r1, r1, #1
    strb r1, [r0, #0x17]
    tst r1, #0xff
    bxne lr
    mov r3, #3
    mov r2, #0x5a
    ldr r1, =0x212c7c8
    strb r3, [r0, #0x14]
    strb r2, [r0, #0x17]
    ldrb r3, [r1, #6]
    ldr r1, =data_020f267a
    ldrb r2, [r0, #0x7e]
    sub r3, r3, #1
    mov r3, r3, lsl #1
    ldrh ip, [r1, r3]
    ldr r1, =g_entSlots
    ldr r3, [r0, #0x54]
    str ip, [r0, #0xc]
    ldr r0, [r1, r2, lsl #2]
    ldrb r1, [r3, #0x7d]
    and r0, r0, #0xff
    orr r0, r1, r0
    strb r0, [r3, #0x7d]
    bx lr
}

// rom: 0x02034c2c F_02034c2c
void F_02034c2c(Actor* self) {
    F_02036064(self);
    if (self->f70.p) F_02085980((Actor*)self->f70.p);
    F_02085980(self);
    if (!(self->f28.s.flag29 & 0x80)) return;
    self->f14 = 5;
    self->f17 = 0x5A;
    F_02035c3c(self);
}

// rom: 0x02034cf4 F_02034cf4
void F_02034cf4(Actor* self) {
    F_02036064(self);
    if (self->f70.p) F_02085980((Actor*)self->f70.p);
    F_02085980(self);
    if (!(self->f28.s.flag29 & 0x80)) return;
    self->f14 = 3;
    self->f17 = 0x3C;
    F_02035ce8(self);
    s32 a = (self->f28.s.dir + 2) >> 2 & 7;
    self->f28.s.f2a = a;
    F_020859e0(self, (a + 20) & 0xFF);
}

// rom: 0x02034d64 F_02034d64
asm void F_02034d64(Actor* self)
{
    stmfd sp!, {r3, lr}
    ldrb r1, [r0, #0x17]
    sub r1, r1, #1
    strb r1, [r0, #0x17]
    tst r1, #0xff
    ldmnefd sp!, {r3, pc}
    ldrb r2, [r0, #0x7e]
    mov ip, #8
    ldr r1, =g_entSlots
    ldr r3, [r0, #0x54]
    strb ip, [r0, #0x14]
    ldr r0, [r1, r2, lsl #2]
    ldrb r2, [r3, #0x7d]
    and r1, r0, #0xff
    mov r0, #0x9e
    orr r1, r2, r1
    strb r1, [r3, #0x7d]
    bl Ent_PlaySfx
    ldmia sp!, {r3, pc}
}

// rom: 0x02034db4 F_02034db4
void F_02034db4(Actor* self)
{
    if (self->f17 != 0) {
        self->f17--;
        return;
    }
    self->f14 = 9;
    self->f17 = (Rand32() & 0x3f) + 0xb4;
    self->f0c.w = (data_0212c7c8[0] != 2) ? 0x120 : 0x100;
    GetGlobalContext();
    if (_Z11Game_IsBusyv() == 0) {
        if (g_021348c0[0] == 0) self->f64.p = En_fxTable[*WmManager_instance()].p;
        if (self->f64.p == 0) self->f64.p = Layout_FindNext();
    } else {
        self->f64.p = Layout_FindNext();
    }
    if (self->f64.p == 0) return;
    self->f28.s.dir = L_02084fd0(self, self->f64.p);
    self->f28.s.f2a = ((self->f28.s.dir + 2) >> 2) & 7;
    Obj_SetTile(self, self->f28.s.f2a + 0x14);
}

// rom: 0x02034ea0 F_02034ea0
void F_02034ea0(Actor* self)
{
    u8 t;
    if (self->f6e & 0x80) {
        self->f14 = 0xb;
        func_02035a8c(self);
        return;
    }
    if (self->f41 & 0x80) {
        u8 k = self->owner->phase;
        if (k < 4) self->f64.p = En_fxTable[k].p;
    }
    t = --self->f17;
    if (t != 0) {
        if ((t & 3) == 0) {
            s32 a;
            L_02086200(self, L_02084fd0(self, self->f64.p));
            a = ((self->f28.s.dir + 2) >> 2) & 7;
            if (a != self->f28.s.f2a) {
                self->f28.s.f2a = a;
                Obj_SetTile(self, self->f28.s.f2a + 0x14);
            }
        }
        func_0204fd40(self);
    } else {
        self->f14 = 0xa;
    }
}

// rom: 0x02034fd8 F_02034fd8
void F_02034fd8(Actor* self) {
    if (self->f70.p) F_02085980((Actor*)self->f70.p);
    F_02085980(self);
    if (!(self->f28.s.flag29 & 0x80)) return;
    self->f14 = 12;
    self->f17 = 0xF0;
    F_02035c3c(self);
}
