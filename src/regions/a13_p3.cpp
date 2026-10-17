// Slice 0x02032FD8-0x02037CB4, part 3: 0x0203507C-0x02035F9C.
// The lane-switching / waypoint-row state machine of the 0x94-byte `Actor` (see a13_actor.h).
//
// The header's external list is loose about nine callees: the ROM reads a result, or sets up
// fewer arguments, than the declaration admits.  a13_actor.h is read-only, so those nine symbols
// are renamed out of the way around the include and re-declared with the shape the call sites
// actually set up.  The rename touches only the declaration - the header never calls them - and
// a declaration emits no reference, so the object still resolves them by their real names.
#define EXTERN_C_DECL extern "C"

#define F_0200db54 A13_HDR_UNUSED_0200db54
#define F_0204bcc8 A13_HDR_UNUSED_0204bcc8
#define F_0204bd00 A13_HDR_UNUSED_0204bd00
#define F_02045eb4 A13_HDR_UNUSED_02045eb4
#define F_0204fdf0 A13_HDR_UNUSED_0204fdf0
#define F_0204c178 A13_HDR_UNUSED_0204c178
#define F_02050390 A13_HDR_UNUSED_02050390
#define F_02084fd0 A13_HDR_UNUSED_02084fd0
#define F_02086200 A13_HDR_UNUSED_02086200
#include "a13_actor.h"

extern "C" void func_02035a8c(...);

extern "C" void func_02035ba4(...);
extern "C" void data_020f2671(...);

extern "C" void WmManager_instance(...);
extern "C" void func_0204bdb8(...);
extern "C" void Func_0204bcc8(...);

extern "C" void Layout_FindNext(...);
extern "C" void En_fxTable(...);
extern "C" void Ent_InheritDir(...);
extern "C" void GetGlobalContext(...);
extern "C" void func_0204bd00(...);
extern "C" void data_020f2686(...);

extern "C" void data_020f2680(...);
extern "C" void L_02084fd0(...);
extern "C" void L_02086200(...);
extern "C" void Ent_RecalcBox(...);
extern "C" void _Z11Game_IsBusyv(...);
extern "C" void func_0200db54(...);
extern "C" void func_02050390(...);

extern "C" void g_entSlots(...);
extern "C" void Obj_SetTile(...);
extern "C" void func_0204fd40(...);
extern "C" void data_020f2675(...);
extern "C" void Rand32(...);
extern "C" void func_02035860(...);
extern "C" void Ent_PlaySfx(...);
extern "C" void data_020d119f(...);
extern "C" void func_0204c178(...);
#undef F_0200db54
#undef F_0204bcc8
#undef F_0204bd00
#undef F_02045eb4
#undef F_0204fdf0
#undef F_0204c178
#undef F_02050390
#undef F_02084fd0
#undef F_02086200

// 0x0200DB54 - a two-argument shift/clamp helper that returns a value in r0.
EXTERN_C_DECL long long F_0200db54(s32 a, s32 b);
// 0x0204BCC8 / 0x0204BD00 - the 0x80-stride slot allocator; both return a pointer, take one arg.
EXTERN_C_DECL void* F_0204bcc8(void* p);
EXTERN_C_DECL void* F_0204bd00(void* p);
EXTERN_C_DECL void* F_02045eb4(void);
EXTERN_C_DECL u8    F_0204fdf0(void* a, void* b);
EXTERN_C_DECL void  F_0204c178(s32 which, void* rec);
EXTERN_C_DECL void  F_02050390(void* self, s32 a, s32 b);
EXTERN_C_DECL u8    F_02084fd0(void* self);
EXTERN_C_DECL u8    F_02086200(void* self, u8 v);

// The slice's own cross-file entry points, and one out-of-slice callee (0x0203614C).
// The four state-callback setters take only r0 at every call site in the slice, so they are
// declared and defined with one argument: mwcc rejects a short call, and passing a dummy would
// add a `mov` the ROM does not have.  The ABI is unchanged for a caller that declares the wider
// form and ignores the extras.
EXTERN_C_DECL void  F_0203614c(Actor* self);
EXTERN_C_DECL s32   F_020358c4(Actor* self);
EXTERN_C_DECL void  F_02035a8c(Actor* self);
EXTERN_C_DECL void  F_02035ba4(Actor* self);
EXTERN_C_DECL void  F_02035c3c(Actor* self);
EXTERN_C_DECL void  F_02035c98(Actor* self);
EXTERN_C_DECL void  F_02035ce8(Actor* self);
EXTERN_C_DECL s32   F_02035d50(Actor* self);
EXTERN_C_DECL void  F_02035f18(Actor* self);

// 0x021348C0 - a pointer-sized global (the ROM does `ldr r0,[pc]` + `ldr r0,[r0]`)
EXTERN_C_DECL u32*  g_021348c0;

// data blocks addressed directly out of the literal pool (CODegen.md 13u)
#define T_020F2671 ((s8*)0x020F2671)
#define T_020F2675 ((s8*)0x020F2675)
#define T_020F2680 ((u16*)0x020F2680)
#define T_020F2686 ((s8*)0x020F2686)

// `+0x1C` field moves.  The ROM extracts a 4-bit field as `lsl #(28-S) ; lsr #28` and inserts it
// as `lsl #28 ; orr lsr #(28-D)`, so the extraction has to be *spelled* as the shift pair and the
// destination shift has to be a multiply - a `<<` on the left of a `|` is absorbed into the `orr`
// (13r-bis), and `(v >> S) & 0xF` folds to a bare `lsr` because the insert re-truncates anyway.
#define FLD16(v) (((v) << 12) >> 28)   // bits 16-19
#define FLD20(v) (((v) <<  8) >> 28)   // bits 20-23
#define M_16TO20(o) ((FLD16((o)->f1c) & 0xF) * 0x100000)
#define M_20TO16(o) ((FLD20((o)->f1c) & 0xF) * 0x10000)

// The four "sibling" records 0x02035D50 hands out are NOT `Actor`s: they carry a 3-byte header,
// a different +0x54/+0x58 pair, and a three-way link at +0x70/+0x74/+0x78.  Only these ten slots
// are touched, so the record is modelled out to +0x7C and nothing further.
struct Ldr {
    u32   f00;
    u32   f04;
    u8    f08, f09, f0a, f0b;
    u8    pad0c[0xB];
    u8    f17;
    u8    pad18[0x3C];
    void* f54;          // +0x54
    void* f58;          // +0x58
    u8    pad5c[0x14];
    void* f70;          // +0x70
    void* f74;          // +0x74
    void* f78;          // +0x78
};

// rom: 0x0203507c Actor_EnterState8
void Actor_EnterState8(Actor* self) {
    if (self->f70.p) F_02085980((Actor*)self->f70.p);
    F_02085980(self);
    if (!(self->f28.s.flag29 & 0x80)) return;
    self->f14 = 8;
    self->f17 = 30;
    self->f7c.h = 16;
    F_02035ce8(self);
}

// rom: 0x020350cc Actor_TickState15
asm void Actor_TickState15(Actor* self)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    bl func_0204fd40
    ldrb r0, [r4, #0x17]
    sub r0, r0, #1
    strb r0, [r4, #0x17]
    tst r0, #0xff
    ldmnefd sp!, {r4, pc}
    mov r1, #0xf
    ldr r0, =0x212c7c8
    strb r1, [r4, #0x14]
    ldrb r1, [r0, #6]
    mov r3, #1
    ldr r0, =data_020f2680
    sub r1, r1, #1
    mov r1, r1, lsl #1
    ldrh ip, [r0, r1]
    ldrb r1, [r4, #0x7e]
    ldr r0, =g_entSlots
    ldr r2, [r4, #0x54]
    ldr r0, [r0, r1, lsl #2]
    str ip, [r4, #0xc]
    strh r3, [r4, #0x6e]
    ldrb r1, [r2, #0x7d]
    and r0, r0, #0xff
    orr r0, r1, r0
    strb r0, [r2, #0x7d]
    ldmia sp!, {r4, pc}
}

// rom: 0x02035194 Actor_EnterState17
void Actor_EnterState17(Actor* self) {
    if (self->f70.p) F_02085980((Actor*)self->f70.p);
    F_02085980(self);
    if (!(self->f28.s.flag29 & 0x80)) return;
    self->f14 = 17;
    self->f17 = 240;
    F_02035c3c(self);
}

// rom: 0x020351dc Actor_TickState18
void Actor_TickState18(Actor* self) {
    if (self->f17 != 0) {
        self->f17 = self->f17 - 1;
        if (!F_020358c4(self)) return;
        if (self->f45 != 0) return;
        self->f45 = 255;
        self->f14 = 22;
        self->f17 = 180;
        self->f3c = self->f3c & 0x7F;
        self->f5e = (self->f5e & ~3) | 3;
        if (self->f70.p) {
            ((Actor*)self->f70.p)->f3c = ((Actor*)self->f70.p)->f3c & 0x7F;
            ((Actor*)self->f70.p)->f5e = (((Actor*)self->f70.p)->f5e & ~3) | 3;
        }
        self->f28.s.dir = (u8)(F_0208455c() & 15);
        self->f0c.w = 1024;
        self->f7c.h = 15;
        self->parent->f6e = 0xFFFF;
        return;
    }
    if (self->f3d != 0) return;
    self->f14 = 18;
    self->f6e = self->f6e ^ 2;
    F_02035c98(self);
}

// rom: 0x020352c8 Actor_EnterState14
void Actor_EnterState14(Actor* self) {
    if (self->f70.p) F_02085980((Actor*)self->f70.p);
    F_02085980(self);
    if (!(self->f28.s.flag29 & 0x80)) return;
    self->f7c.h = 16;
    F_02035ce8(self);
    if (self->f6e & 2) {
        self->f14 = 19;
        self->f17 = 30;
        return;
    }
    self->f14 = 14;
    self->f17 = 150;
    self->f0c.w = 256;
    s32 v = F_0204fdf0(self->parent, self);
    self->f28.s.dir = v;
    u8 lane = (u8)(((((s32)v & 0xFF) + 2) >> 2) & 7);
    self->f28.s.f2a = lane;
    F_020859e0(self, (lane + 20) & 0xFF);
}

// rom: 0x02035370 Actor_EnterState20
asm void Actor_EnterState20(Actor* self)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    ldrb r0, [r4, #0x17]
    cmp r0, #0
    subne r0, r0, #1
    strneb r0, [r4, #0x17]
    ldmnefd sp!, {r4, pc}
    mov r2, #0x14
    mov r1, #0x78
    mov r0, #0x120
    strb r2, [r4, #0x14]
    strb r1, [r4, #0x17]
    str r0, [r4, #0xc]
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    bne _L20353f0
    ldr r0, =0x21348c0
    ldr r0, [r0]
    cmp r0, #0
    bne _L20353e0
    bl WmManager_instance
    ldrb r2, [r0]
    mov r0, #0x94
    ldr r1, =En_fxTable
    smulbb r0, r2, r0
    ldr r0, [r1, r0]
    str r0, [r4, #0x64]
_L20353e0:
    ldr r0, [r4, #0x64]
    cmp r0, #0
    bne _L20353f8
    b _L20353f0
_L20353f0:
    bl Layout_FindNext
    str r0, [r4, #0x64]
_L20353f8:
    ldr r1, [r4, #0x64]
    mov r0, r4
    bl L_02084fd0
    and r1, r0, #0xff
    add r1, r1, #2
    mov r1, r1, asr #2
    and r2, r1, #7
    add r1, r2, #0x14
    strb r0, [r4, #0x2b]
    mov r0, r4
    and r1, r1, #0xff
    strb r2, [r4, #0x2a]
    bl Obj_SetTile
    ldmia sp!, {r4, pc}
}

// rom: 0x02035438 Actor_TickState21
asm void Actor_TickState21(Actor* self)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    ldrh r1, [r4, #0x6e]
    and r2, r1, #0xc0
    cmp r2, #0xc0
    bne _L2035474
    mov r1, #0x10
    strb r1, [r4, #0x14]
    bl func_02035a8c
    mov r0, r4
    bl func_02035ba4
    ldr r0, [r4, #0x58]
    mov r1, r4
    bl Ent_RecalcBox
    ldmia sp!, {r4, pc}
_L2035474:
    ldrb r0, [r4, #0x41]
    and r1, r1, #0x3f
    strh r1, [r4, #0x6e]
    tst r0, #0x80
    beq _L2035500
    ldr r0, [r4, #0x4c]
    ldrb r0, [r0, #0xa]
    cmp r0, #4
    bhs _L2035500
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    bne _L20354e4
    ldr r0, =0x21348c0
    ldr r0, [r0]
    cmp r0, #0
    bne _L20354d4
    bl WmManager_instance
    ldrb r2, [r0]
    mov r0, #0x94
    ldr r1, =En_fxTable
    smulbb r0, r2, r0
    ldr r0, [r1, r0]
    str r0, [r4, #0x64]
_L20354d4:
    ldr r0, [r4, #0x64]
    cmp r0, #0
    bne _L2035500
    b _L20354e4
_L20354e4:
    ldr r1, [r4, #0x4c]
    mov r0, #0x94
    ldrb r2, [r1, #0xa]
    ldr r1, =En_fxTable
    smulbb r0, r2, r0
    ldr r0, [r1, r0]
    str r0, [r4, #0x64]
_L2035500:
    ldrb r0, [r4, #0x17]
    sub r0, r0, #1
    strb r0, [r4, #0x17]
    ands r0, r0, #0xff
    beq _L2035574
    tst r0, #3
    bne _L2035568
    ldr r1, [r4, #0x64]
    mov r0, r4
    bl L_02084fd0
    mov r1, r0
    mov r0, r4
    bl L_02086200
    ldrb r1, [r4, #0x2b]
    ldrb r0, [r4, #0x2a]
    add r1, r1, #2
    mov r1, r1, asr #2
    and r2, r1, #7
    cmp r2, r0
    beq _L2035568
    and r0, r2, #0xff
    add r1, r0, #0x14
    mov r0, r4
    and r1, r1, #0xff
    strb r2, [r4, #0x2a]
    bl Obj_SetTile
_L2035568:
    mov r0, r4
    bl func_0204fd40
    ldmia sp!, {r4, pc}
_L2035574:
    mov r0, #0x15
    strb r0, [r4, #0x14]
    ldmia sp!, {r4, pc}
}

// rom: 0x02035658 Actor_Wobble
asm void Actor_Wobble(Actor* self)
{
    ldrb r2, [r0, #0x17]
    ldr r1, =data_020f2675
    ldrsh ip, [r0, #0x32]
    and r3, r2, #3
    ldrsb r3, [r1, r3]
    add r2, r2, #1
    and r1, r2, #0xff
    add r3, ip, r3
    cmp r1, #0x3c
    strb r2, [r0, #0x17]
    movhs r2, #0x1e
    movhs r1, #0x18
    strh r3, [r0, #0x32]
    strhsb r2, [r0, #0x17]
    strhsb r1, [r0, #0x14]
    bx lr
}

// rom: 0x020356bc Actor_EnterState1
void Actor_EnterState1(Actor* self) {
    self->f14 = 1;
    self->f45 = 255;
    self->f3c = self->f3c & 0x7F;
    self->f3f = 63;
    self->cb = (void*)0x020D11AC;
}

// rom: 0x020356f4 Actor_TickState2
asm void Actor_TickState2(Actor* self)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    ldr r1, [r4, #0x54]
    ldrb r0, [r1, #0xb]
    cmp r0, #0
    ldreq r0, [r1, #0x54]
    ldreqb r0, [r0, #0x7c]
    cmpeq r0, #1
    ldmnefd sp!, {r4, pc}
    ldrb r0, [r4, #0x3c]
    tst r0, #0x80
    ldmeqfd sp!, {r4, pc}
    mov r0, #2
    strb r0, [r4, #0x14]
    bl Rand32
    add r0, r0, #0x1e
    and r0, r0, #0xf
    strb r0, [r4, #0x17]
    ldmia sp!, {r4, pc}
}

// rom: 0x02035740 Actor_TickState3
void Actor_TickState3(Actor* self) {
    self->f17 = self->f17 - 1;
    if (self->f17 == 0) {
        self->f14 = 3;
        F_020859e0(self, 9);
    }
    if (!(self->f3c & 0x80)) self->f14 = 1;
}

// rom: 0x02035780 Actor_TickState1
asm void Actor_TickState1(Actor* self)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r4, r0
    ldrb r2, [r4, #0x29]
    ldr r1, =data_020f2671
    ldr r0, [r4, #0x54]
    mov r2, r2, asr #4
    and r2, r2, #3
    ldrsb r1, [r1, r2]
    strh r1, [r4, #0x3a]
    ldrsh r1, [r4, #0x3a]
    strh r1, [r0, #0x3a]
    ldrb r0, [r4, #0x29]
    tst r0, #1
    beq _L2035814
    mov r0, #0xd
    bl func_0204bdb8
    movs r5, r0
    beq _L2035840
    bl Rand32
    ldr r1, =0x212c7c8
    ldrb r1, [r1]
    bl func_0200db54
    mov r0, #0x94
    mul r2, r1, r0
    ldr r1, =En_fxTable
    mov r0, r4
    ldr r1, [r1, r2]
    bl Ent_InheritDir
    strb r0, [r5, #0x2b]
    mov r0, r4
    mov r1, r5
    bl Ent_RecalcBox
    mov r1, #0
    mov r0, #0xa5
    strb r1, [r4, #0x29]
    bl Ent_PlaySfx
    b _L2035840
_L2035814:
    cmp r0, #0x80
    bne _L2035840
    mov r0, #2
    strb r0, [r4, #0x14]
    bl Rand32
    add r0, r0, #0x1e
    and r2, r0, #0xf
    mov r0, r4
    mov r1, #8
    strb r2, [r4, #0x17]
    bl Obj_SetTile
_L2035840:
    ldrb r0, [r4, #0x3c]
    tst r0, #0x80
    moveq r0, #1
    streqb r0, [r4, #0x14]
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x02035860 Actor_PhaseTick
asm void Actor_PhaseTick(Actor* self, Actor* other)
{
    ldrh r3, [r0, #0x6e]
    ldrb r2, [r0, #0x45]
    ldr ip, =0x2085f81
    orr r3, r3, #1
    strh r3, [r0, #0x6e]
    ldr r3, [r1, #0x4c]
    ldrb r3, [r3, #0x44]
    cmp r2, r3
    movlo r2, #0
    subhs r2, r2, r3
    strb r2, [r0, #0x45]
    ldr r1, [r1, #0x4c]
    ldrsb r2, [r1, #0x46]
    cmp r2, #0
    mvnlt r1, #0xf
    sublt r2, r1, r2
    addge r2, r2, #0x10
    ldr r1, [r0, #0x70]
    strb r2, [r0, #0x3d]
    cmp r1, #0
    andne r0, r2, #0xff
    strneb r0, [r1, #0x3d]
    mov r0, #0x2d
    bx ip
}

// rom: 0x020358c4 F_020358c4
asm s32 F_020358c4(Actor* self)
{
    stmfd sp!, {r3, lr}
    ldr r1, [r0, #0x70]
    cmp r1, #0
    beq _L203598c
    ldr r2, [r1, #0x1c]
    ldr r3, [r0, #0x1c]
    mov r2, r2, lsl #8
    mov ip, r3, lsl #8
    mov r3, r2, lsr #0x1c
    cmp r3, ip, lsr #28
    mov ip, ip, lsr #0x1c
    bne _L203598c
    ldrb r2, [r0, #0x41]
    tst r2, #0x80
    beq _L2035948
    sub r2, r2, #0x84
    mov r2, r2, lsl #0x10
    mov r2, r2, lsr #0x10
    cmp r2, #0x9f
    bhi _L2035938
    ldr r1, [r0, #0x4c]
    sub r2, ip, #7
    ldrb r1, [r1, #0xa]
    cmp r2, r1
    bne _L2035a84
    mov r1, r0
    bl func_02035860
    mov r0, #1
    ldmia sp!, {r3, pc}
_L2035938:
    mov r2, #0xf8
    strb r2, [r0, #0x3d]
    strb r2, [r1, #0x3d]
    b _L2035a84
_L2035948:
    ldrb r2, [r1, #0x41]
    tst r2, #0x80
    beq _L2035a84
    sub r2, r2, #0x84
    mov r2, r2, lsl #0x10
    mov r2, r2, lsr #0x10
    cmp r2, #0x9f
    bhi _L2035988
    ldr r2, [r1, #0x4c]
    sub r3, r3, #7
    ldrb r2, [r2, #0xa]
    cmp r3, r2
    bne _L2035a84
    bl func_02035860
    mov r0, #1
    ldmia sp!, {r3, pc}
_L2035988:
    b _L2035938
_L203598c:
    ldrb r3, [r0, #0x41]
    mov r2, #0
    tst r3, #0x80
    beq _L20359d4
    sub r3, r3, #0x84
    mov r3, r3, lsl #0x10
    mov r3, r3, lsr #0x10
    cmp r3, #0x9f
    bhi _L20359d4
    ldr r3, [r0, #0x1c]
    ldr r2, [r0, #0x4c]
    mov r3, r3, lsl #8
    mov ip, r3, lsr #0x1c
    ldrb r3, [r2, #0xa]
    sub ip, ip, #7
    mov r2, #0x10
    cmp ip, r3
    orreq r2, r2, #1
_L20359d4:
    cmp r1, #0
    beq _L2035a20
    ldrb r3, [r1, #0x41]
    tst r3, #0x80
    beq _L2035a20
    sub r3, r3, #0x84
    mov r3, r3, lsl #0x10
    mov r3, r3, lsr #0x10
    cmp r3, #0x9f
    bhi _L2035a20
    ldr ip, [r1, #0x1c]
    ldr r3, [r1, #0x4c]
    mov ip, ip, lsl #8
    mov ip, ip, lsr #0x1c
    ldrb r3, [r3, #0xa]
    sub ip, ip, #7
    orr r2, r2, #0x20
    cmp ip, r3
    orreq r2, r2, #2
_L2035a20:
    cmp r2, #0
    beq _L2035a84
    and r2, r2, #3
    cmp r2, #3
    bne _L2035a68
    mov ip, r0
    cmp r1, #0
    beq _L2035a58
    ldr r3, [r0, #0x4c]
    ldr r2, [r1, #0x4c]
    ldrb r3, [r3, #0x44]
    ldrb r2, [r2, #0x44]
    cmp r3, r2
    movlo ip, r1
_L2035a58:
    mov r1, ip
    bl func_02035860
    mov r0, #1
    ldmia sp!, {r3, pc}
_L2035a68:
    cmp r2, #0
    bne _L2035a84
    ldr r1, [r0, #0x70]
    mov r2, #0xf8
    strb r2, [r0, #0x3d]
    cmp r1, #0
    strneb r2, [r1, #0x3d]
_L2035a84:
    mov r0, #0
    ldmia sp!, {r3, pc}
}

// rom: 0x02035a8c F_02035a8c
asm void F_02035a8c(Actor* self)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r4, r0
    bl Rand32
    ldr r5, =0x212c7c8
    ldrb r1, [r5]
    bl func_0200db54
    ldr r2, [r4, #0x1c]
    add r1, r1, #7
    ldr r0, [r4, #0x70]
    bic r2, r2, #0xf00000
    mov r1, r1, lsl #0x1c
    orr r2, r2, r1, lsr #8
    mov r1, r2, lsl #8
    mov r1, r1, lsr #0x1c
    bic r2, r2, #0xf0000
    mov r1, r1, lsl #0x1c
    orr r1, r2, r1, lsr #12
    str r1, [r4, #0x1c]
    cmp r0, #0
    beq _L2035b88
    bl GetGlobalContext
    ldrh r1, [r4, #0x6e]
    cmp r1, #0
    beq _L2035b24
    bl _Z11Game_IsBusyv
    cmp r0, #0
    beq _L2035b24
    bl Rand32
    ldrb r1, [r5]
    ldr r5, [r4, #0x70]
    bl func_0200db54
    ldr r2, [r5, #0x1c]
    add r0, r1, #7
    bic r1, r2, #0xf00000
    mov r0, r0, lsl #0x1c
    orr r0, r1, r0, lsr #8
    str r0, [r5, #0x1c]
    b _L2035b48
_L2035b24:
    ldr r2, [r4, #0x70]
    ldr r0, [r4, #0x1c]
    ldr r1, [r2, #0x1c]
    mov r0, r0, lsl #0xc
    mov r0, r0, lsr #0x1c
    bic r1, r1, #0xf00000
    mov r0, r0, lsl #0x1c
    orr r0, r1, r0, lsr #8
    str r0, [r2, #0x1c]
_L2035b48:
    ldr r2, [r4, #0x70]
    ldr r1, [r2, #0x1c]
    mov r0, r1, lsl #8
    mov r0, r0, lsr #0x1c
    bic r1, r1, #0xf0000
    mov r0, r0, lsl #0x1c
    orr r0, r1, r0, lsr #12
    str r0, [r2, #0x1c]
    ldr r2, [r4, #0x70]
    mov r1, #5
    ldr r0, [r2, #0x1c]
    bic r0, r0, #3
    orr r0, r0, #1
    str r0, [r2, #0x1c]
    ldr r0, [r4, #0x70]
    bl Obj_SetTile
_L2035b88:
    mov r0, r4
    mov r1, #4
    bl Obj_SetTile
    mov r0, #0xa2
    bl Ent_PlaySfx
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x02035ba4 F_02035ba4
asm void F_02035ba4(Actor* self)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r5, r0
    ldr r0, [r5, #0x70]
    cmp r0, #0
    ldmeqfd sp!, {r3, r4, r5, pc}
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    ldmeqfd sp!, {r3, r4, r5, pc}
    bl Rand32
    ldr r1, =0x212c7c8
    ldr r4, [r5, #0x70]
    ldrb r1, [r1]
    sub r1, r1, #1
    bl func_0200db54
    ldr r0, [r5, #0x1c]
    ldr r3, [r4, #0x1c]
    mov r0, r0, lsl #0xc
    mov r2, r0, lsr #0x1c
    ldr r0, =data_020d119f
    add r2, r2, r2, lsl #1
    add r0, r0, r2
    ldrb r0, [r1, r0]
    bic r1, r3, #0xf00000
    mov r0, r0, lsl #0x1c
    orr r0, r1, r0, lsr #8
    str r0, [r4, #0x1c]
    ldr r2, [r5, #0x70]
    ldr r1, [r2, #0x1c]
    mov r0, r1, lsl #8
    mov r0, r0, lsr #0x1c
    bic r1, r1, #0xf0000
    mov r0, r0, lsl #0x1c
    orr r0, r1, r0, lsr #12
    str r0, [r2, #0x1c]
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x02035c3c F_02035c3c
void F_02035c3c(Actor* self) {
    if (!self->f70.p) return;
    self->f3f = 63;
    self->cb = (void*)0x020D11A4;
    ((Actor*)self->f70.p)->f3c = ((Actor*)self->f70.p)->f3c | 0x80;
    F_020859e0((Actor*)self->f70.p, 8);
    u32 d = F_0208455c();
    ((Actor*)self->f70.p)->f28.b = ((Actor*)self->f70.p)->f28.b + (d & 7);
}

// rom: 0x02035c98 F_02035c98
void F_02035c98(Actor* self) {
    self->f3f = 64;
    self->cb = (void*)0x020D119C;
    if (self->f70.p) {
        ((Actor*)self->f70.p)->f3c = ((Actor*)self->f70.p)->f3c & 0x7F;
        F_020859e0((Actor*)self->f70.p, 7);
    }
    F_020859e0(self, 6);
}

// rom: 0x02035ce8 F_02035ce8
void F_02035ce8(Actor* self) {
    self->f6e = self->f6e & 0x3F;
    self->f1c = (self->f1c & ~0xF00000u) | M_16TO20(self->parent);
    self->f1c = (self->f1c & ~0xF0000u) | M_20TO16(self);
    if (self->f70.p) ((Actor*)self->f70.p)->f1c &= ~3u;
    F_020859e0(self, 3);
}

// rom: 0x02035d50 F_02035d50
asm s32 F_02035d50(Actor* self)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    mov sb, r0
    bl Func_0204bcc8
    movs r7, r0
    beq _L2035f10
    bl func_0204bd00
    movs r6, r0
    beq _L2035f10
    bl func_0204bd00
    movs r5, r0
    beq _L2035f10
    bl func_0204bd00
    movs r8, r0
    beq _L2035f10
    mov r0, #3
    strb r0, [r7, #8]
    strb r0, [r6, #8]
    strb r0, [r5, #8]
    strb r0, [r8, #8]
    mov r4, #0x2d
    strb r4, [r7, #9]
    mov r0, #0x2c
    strb r0, [r6, #9]
    strb r0, [r5, #9]
    strb r0, [r8, #9]
    mov r0, #1
    strb r0, [r7, #0xa]
    mov r0, #2
    strb r0, [r6, #0xa]
    strb r0, [r5, #0xa]
    strb r0, [r8, #0xa]
    ldrb r2, [sb, #0xb]
    mov r0, sb
    mov r1, r7
    mov r2, r2, lsl #4
    orr r2, r2, #3
    strb r2, [r6, #0xb]
    ldrb r2, [sb, #0xb]
    mov r2, r2, lsl #4
    orr r2, r2, #2
    strb r2, [r5, #0xb]
    ldrb r2, [sb, #0xb]
    mov r2, r2, lsl #4
    orr r2, r2, #1
    strb r2, [r8, #0xb]
    str sb, [r7, #0x54]
    str sb, [r6, #0x54]
    str sb, [r5, #0x54]
    str sb, [r8, #0x54]
    str sb, [r6, #0x58]
    str r6, [r5, #0x58]
    str r5, [r8, #0x58]
    bl Ent_RecalcBox
    mov r0, sb
    mov r1, r6
    bl Ent_RecalcBox
    mov r0, sb
    mov r1, r5
    bl Ent_RecalcBox
    mov r0, sb
    mov r1, r8
    bl Ent_RecalcBox
    mov r10, #4
    mov r0, r10
    mov r1, r7
    bl func_0204c178
    mov r0, r10
    mov r1, r6
    bl func_0204c178
    mov r0, r10
    mov r1, r5
    bl func_0204c178
    mov r0, r10
    mov r1, r8
    bl func_0204c178
    ldrb r0, [sb, #0xb]
    str r7, [sb, #0x70]
    cmp r0, #2
    movne r0, #0xf
    strneb r0, [r6, #0x17]
    movne r0, #0x1e
    strneb r0, [r5, #0x17]
    strneb r4, [r8, #0x17]
    bne _L2035eb8
    mov r0, #0x1e
    strb r0, [r6, #0x17]
    mov r0, #0x3c
    strb r0, [r5, #0x17]
    mov r0, #0x5a
    strb r0, [r8, #0x17]
_L2035eb8:
    ldr r1, [sb, #0x58]
    ldr r0, [r1, #0x70]
    cmp r0, #0
    bne _L2035ee0
    str r8, [r1, #0x70]
    ldr r1, [sb, #0x58]
    mov r0, #1
    add r1, r1, #0x70
    str r1, [sb, #0x74]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L2035ee0:
    ldr r0, [r1, #0x74]
    cmp r0, #0
    streq r8, [r1, #0x74]
    ldreq r1, [sb, #0x58]
    mov r0, #1
    addeq r1, r1, #0x74
    streq r1, [sb, #0x74]
    strne r8, [r1, #0x78]
    ldrne r1, [sb, #0x58]
    addne r1, r1, #0x78
    strne r1, [sb, #0x74]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L2035f10:
    mov r0, #0
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x02035f18 F_02035f18
void F_02035f18(Actor* self) {
    *(u32*)self->f74.p = 0;
    self->parent->f7c.b = self->parent->f7c.b - 1;
    Actor* q = (Actor*)F_02076858(15, 1, 0);
    if (q) F_0205031c(self, q);
    F_0203614c(self);
    self->f14 = 25;
    self->f1c = self->f1c & ~3u;
    self->f3c = self->f3c & 0x7F;
    self->f45 = 0;
    if (self->f70.p) F_0204be88((Actor*)self->f70.p);
}

// rom: 0x02035f9c F_02035f9c   // Actor_SpawnFx
void F_02035f9c(Actor* self) {
    Actor* n = (Actor*)F_0204bdb8(14);
    if (!n) return;
    n->f28.s.dir = (u8)(self->f28.s.f2a << 2);
    F_02050390(self,
               (s32)T_020F2686[self->f28.s.f2a * 2] << 16,
               (s32)T_020F2686[self->f28.s.f2a * 2 + 1] << 16);
    F_02085f80(165);
}

// rom: 0x2035f9c Actor_SpawnFx
asm void Actor_SpawnFx(void)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    mov r0, #0xe
    bl func_0204bdb8
    movs r1, r0
    ldmeqfd sp!, {r4, pc}
    ldrb r2, [r4, #0x2a]
    ldr r3, =data_020f2686
    mov r0, r4
    mov r2, r2, lsl #2
    strb r2, [r1, #0x2b]
    ldrb r2, [r4, #0x2a]
    mov ip, r2, lsl #1
    add r2, ip, #1
    ldrsb ip, [r3, ip]
    ldrsb r3, [r3, r2]
    mov r2, ip, lsl #0x10
    mov r3, r3, lsl #0x10
    bl func_02050390
    mov r0, #0xa5
    bl Ent_PlaySfx
    ldmia sp!, {r4, pc}
}
