// Cluster 0x02093a68-0x020954f0 - the tail of Cls_0211b0cc's method set.
// Layout, class recovery and the reasoning behind every field live in a22_guard.h.
//
// The block is the actor-overlap resolver: given two actors that still overlap, decide whether
// they may separate this frame (and if so in which direction and by how much), write the result
// back, then hand the pair to the per-kind fixups.  Two records recur throughout - Actor (the
// moving box, this unit's r0) and Pair (the overlap record, r1 in the small helpers) - and every
// offset below is the one the ROM's own ldr/str uses.
//
// The class proper is tiny: an 8-byte guard that saves g_wmState on entry and restores it on
// exit, with a destructor pair as its only virtuals.
// rom: 0x02093a68 Actor_Touch
// rom: 0x02093adc func_02093adc
// rom: 0x02093b00 Cls_0211b0cc__dt2
// rom: 0x02093b34 Cls_0211b0ac_vf01
// rom: 0x02093b48 Cls_0211b09c_vf01
// rom: 0x02093b5c Wm_Get
// rom: 0x02093bbc Actor_ctor
// rom: 0x02093c48 Actor_ResolvePair
// rom: 0x02093ef4 Actor_ResolveSimple
// rom: 0x02094044 Actor_Sweep
// rom: 0x02094a88 Actor_QueryTile21
// rom: 0x02094b08 Actor_QueryMode
// rom: 0x02094b64 Actor_OverlapTest
// rom: 0x02094b94 func_02094b94
// rom: 0x02094bc4 Actor_MaskTest
// rom: 0x02094c0c Actor_MaskCells
// rom: 0x02094ca0 Actor_SameKind
// rom: 0x02094d08 Actor_Separate
// rom: 0x02095148 Actor_Separate2
#define EXTERN_C_DECL extern "C"

#include "a22_guard.h"
#include "../region.h"

extern "C" void func_0209a2e0(...);

extern "C" void func_0209a480(...);

extern "C" void func_0209a31c(...);

extern "C" void func_0209a060(...);

extern "C" void func_0209a330(...);

extern "C" void data_0211b298(...);

extern "C" void func_0209a358(...);

extern "C" void func_0209a39c(...);

extern "C" void Rule_AdvancePattern(...);

extern "C" void func_020956ec(...);

extern "C" void func_020956f4(...);

extern "C" void func_02095878(...);

extern "C" void func_02095ca4(...);

extern "C" void Cls_0211b0cc_Build(...);

extern "C" void Link_Commit(...);

extern "C" s32 Link_MayCoexist(...);
extern "C" void func_02099f5c(...);

extern "C" void Link_Run(...);
extern "C" void Link_ClearFields(...);
extern "C" void Link_Tick(...);

extern "C" void Link_Bind(...);
extern "C" u8 g_entTick[];
extern "C" void func_02096e40(...);
extern "C" void En_table(...);

extern "C" void func_02094044(...);
extern "C" void Rule_SetLink(...);
extern "C" void Cls_0211b0cc_Solve(...);
extern "C" void Ent_RecalcBox(...);

extern "C" void Link_Check(...);
extern "C" void Cls_0211b0cc_Resolve(...);
extern "C" void Ent_CommitDir(...);
struct WmManager;
WmManager* getWmManager(void); // 0x020909c8
extern "C" u32 L_02083c8c(s32 x, s32 y, s32 flags); // 0x02083C8C (Thumb)

// The 0x40-byte link context Link_ClearFields/Link_Bind fill: +0/+4 are the two bound records.
struct LinkCtx {
    u8* p0; u8* p1; u8 pad08[8];
    u8* q0; u8* q1;               // +0x10/+0x14 the two hi records
    u16 w18; u16 w1a; u16 w1c;    // +0x18 mask, +0x1A caller arg, +0x1C saved Actor::f14
    u8 pad1e[0x22];
};
// The byte at record +0x8B: bits 0..1 the cell index, bits 4..6 a 3-bit counter.
struct Rec8B { u8 lo:2; u8 b2:2; u8 b4:3; u8 b7:1; };
#define REC8B(p) (*(Rec8B*)((p) + 0x8B))

// ============================================================================================
// Cls_0211b0cc - the guard class.  Its dtor puts the saved half-word back into g_wmState and,
// being the deleting variant, frees the object.  The complete dtor is the identical body
// without the operator delete and lives in the unit below 0x02093A68.
// ============================================================================================

// The vtable at 0x0211B0D4 is an OBJECT, not a pointer variable holding that address: the ROM's
// `ldr r1,[pc]` IS the address, so declaring it as `void*[1]` and letting it decay is what keeps
// the pool slot and drops the extra `ldr` a `void*` extern would emit.
EXTERN_C_DECL void* g_vtbl_0211b0d4[1];   // 0x0211B0D4, the deleting-dtor vtable

// The dead read of the IME half-word is only kept if the access is volatile; the restore is one
// statement, so without it mwcc folds the read away and the ROM's `ldrh r1,[r2]` disappears.
// The IME half-word is a22_guard.h's g_wmState, which that header places at 0x04000208 (IWRAM).
// It is named by its address rather than through the extern on purpose: spelled `&g_wmState` the
// body is still 52 bytes, but mwcc allocates the two pool values to r2/r1 the other way round
// and 6 words differ, so the symbol form does not reproduce the ROM.
#define A22_IME (*(volatile u16*)0x04000208)

// a22_guard.h's Cls_0211b0cc also declares `virtual ~Cls_0211b0cc()`, and mwcc gives a class
// with a virtual its own vptr slot AHEAD of the declared members - so the declared vptr/saved
// land at +4/+8 and the object measures 12, where the header's own record (vptr @ +0x00,
// saved @ +0x04, sizeof == 8) and the ROM's own `str [r4] / ldr [r4,#4]` both say 8.  The
// fields are therefore reached through the layout itself rather than through the class.
struct A22Guard { void** vptr; u32 saved; };

// rom: 0x02093a68 Actor_Touch
void Actor_Touch(Actor* a)
{
    u8 z = 0;
    Wm* wm = (Wm*)getWmManager();

    wm->sub1000.fCDC = z;
    if (func_020927c0(wm, a) == 0) {
        return;
    }
    if (*(u16*)&a->f2 == 0) {
        if (wm->sub1000.fCCC != 0) {
            wm->sub100.fAE = 1;
        } else {
            wm->sub100.fAE = z;
        }
        return;
    }
    wm->sub1000.fCCC = (u8)(wm->sub100.fAE != 0);
}

// Actor_Touch's prefix on its own: clear the Wm flag, then ask 0x020927C0 about the actor.
// rom: 0x02093adc func_02093adc
extern "C" s32 func_02093adc(Actor* a)
{
    u8 z = 0;
    Wm* wm = (Wm*)getWmManager();

    wm->sub1000.fCDC = z;
    return func_020927c0(wm, a);
}

// rom: 0x02093b00 Cls_0211b0cc__dt2
void* Cls_0211b0cc__dt2(Cls_0211b0cc* self)
{
    A22Guard* g = (A22Guard*)self;

    g->vptr = g_vtbl_0211b0d4;
    u16 t = A22_IME; (void)t;
    A22_IME = (u16)g->saved;
    operator_delete_array(self);
    return self;
}

// The deleting destructors (vtable slot 1) of the two empty classes whose vtables sit at
// 0x0211B0AC and 0x0211B09C.
// rom: 0x02093b34 Cls_0211b0ac_vf01
extern "C" void* Cls_0211b0ac_vf01(void* self)
{
    operator_delete_array(self);
    return self;
}

// rom: 0x02093b48 Cls_0211b09c_vf01
extern "C" void* Cls_0211b09c_vf01(void* self)
{
    operator_delete_array(self);
    return self;
}

// ============================================================================================
// The singleton at 0x02178DF4.  func_02093b5c builds it with Actor_ctor (0x02093BBC - the ROM's
// bl, not the WmManager ctor 0x02092334), so it is an Actor-layout record; the Wm block that
// Actor_Touch writes is the separate WmManager singleton from getWmManager (0x020909C8).
// Its body is mwcc's guard-and-construct sequence for a lazily built singleton.
// The guard word is the second word of the sentinel at 0x02178DE0, and the ROM reloads it
// after every call rather than caching it - which is the literal-rematerialisation rule.
// ============================================================================================

void Actor_ctor(Actor* a);
// rom: 0x02093b5c Wm_Get
// All four addresses are OBJECTS reached by address, not pointer variables holding those
// addresses: the ROM's `ldr r4,[pc]` IS 0x02178DE0, and the init flag and the dso are passed BY
// VALUE (their own addresses), not dereferenced.
Actor* Wm_Get(void)
{
    if ((((u32*)&g_wmSentinel)[1] & 1) == 0) {
        func_0209a02c((void*)&g_wmInitFlag);
        Actor_ctor((Actor*)&g_wmInstance);
        __cxa_atexit((void*)&g_wmInstance, Wm_dtor_02070dbc, (void*)&g_wmDso);
        ((u32*)&g_wmSentinel)[1] = ((u32*)&g_wmSentinel)[1] | 1;
    }
    return (Actor*)&g_wmInstance;
}

// ============================================================================================
// The actor constructor.  Only the fields the ROM writes are written, in the ROM's order -
// the object is much larger (the sweep end is at +0xC38) and the rest is left alone.
// ============================================================================================

// rom: 0x02093bbc Actor_ctor
void Actor_ctor(Actor* a)
{
    a->side   = 0;
    a->alt    = 0;
    a->f14    = 0;
    a->f2     = 0;
    a->f3     = 0;
    a->pad04  = 0;
    a->slot0  = 0;
    a->pad06  = 0;
    a->pad08  = 0;
    a->pad09  = 0;
    a->state  = 0;
    a->f2A    = 0;
    a->f28    = 0;
    a->f26    = 0;
    a->f24    = 0;
    a->pad0B  = 0;
    a->idle   = 0;
    a->flag   = 0;
    a->f1C    = 0;
    // +0x20 is a s16 in a22_guard.h and the ROM pool-loads 0xFFFF into it (`ldr r1,=0xffff`),
    // which mwcc only emits for a u16 destination - a plain s16 store is `sub r1,r2,#1` off the
    // zero register and drops the pool slot (136 bytes).  The field stays s16; the store does not.
    *(u16*)&a->lastX = 0xFFFF;
    a->reject = 0;    // +0x0E, the slot the ROM's store order reaches here; +0x0F is never written
    a->f11    = 0;
    a->f10    = 0;
    a->f2E    = 0;
    a->f2C    = 0;
    a->f30    = 0;
    a->mode   = 0;
    a->f1A    = 0;
    Sweep_Reset((Sweep*)((u8*)a + 0x34));
}

// rom: 0x2093c48 Actor_ResolvePair
void Actor_ResolvePair(Actor* l, u8* a, u8* b, u16 mask, u16 arg)
{
    LinkCtx c;
    Link_ClearFields(&c);
    if (*(u8**)(a + 0x28) != 0 && *(u8**)(b + 0x28) != 0) {
        *(s16*)(*(u8**)(a + 0x28) + 0x36) -= (s8)a[0x3f];
        *(s16*)(*(u8**)(b + 0x28) + 0x36) -= (s8)b[0x3f];
    }
    c.w1c = l->f14;
    c.w18 = mask;
    c.w1a = arg;
    l->f14 = 0;
    l->f16 = 0;
    l->f2 = 0;
    l->flags = 0;
    if (Link_MayCoexist(l, a, b))
        Link_Run(l, a, b);
    if (l->flags & 4)
        l->save = mask;
    Link_Bind(&c, l->side, a, b);
    REC8B(c.p1).lo = 0;
    REC8B(c.p0).lo = REC8B(c.p1).lo;
    REC8B(c.p0).b4 = (u8)(REC8B(c.p0).b4 << 1);
    REC8B(c.p1).b4 = (u8)(REC8B(c.p1).b4 << 1);
    c.p1[0x31] = 0;
    c.p0[0x31] = c.p1[0x31];
    if (c.q0 != 0 && c.q1 != 0) {
        if (*(s16*)(c.q1 + 0x36) == *(s16*)(c.q0 + 0x36)) {
            s16 v = *(s16*)(c.q0 + 0x34);
            if (*(u16*)(c.q1 + 0x34) >= (u16)v) {
                if (v != 0) {
                    *(u16*)(c.q1 + 0x34) = (u16)v - 1;
                } else {
                    *(s16*)(c.q1 + 0x34) = v;
                    *(u16*)(c.q0 + 0x34) += 1;
                }
            }
        }
        l->f10 = (*(u8**)(a + 0x28))[0x14];
        l->f11 = (*(u8**)(b + 0x28))[0x14];
    }
    if (l->alt) {
        func_02094044(l, &c);
        if (c.p1[0x14] == 0) {
            u8 k = c.q0[0x14];
            if (k != 3 && k != 0x11 && k != 0x12)
                c.p1[0x14] = 1;
        }
    } else {
        Link_Check(l, c.p0, c.p1);
    }
    l->mask = 0;
    l->f2E = 0;
    l->f2C = 0;
    l->f30 = 0;
    l->mode = 0;
    if (*(u8**)(a + 0x28) != 0 && *(u8**)(b + 0x28) != 0) {
        *(s16*)(*(u8**)(a + 0x28) + 0x36) += (s8)a[0x3f];
        *(s16*)(*(u8**)(b + 0x28) + 0x36) += (s8)b[0x3f];
    }
    l->f1A &= mask;
    l->f16 |= l->f1A;
}

// rom: 0x2093ef4 Actor_ResolveSimple
void Actor_ResolveSimple(Actor* l, u8* a, u8* b)
{
    LinkCtx c;
    Link_ClearFields(&c);
    l->f14 = 0;
    l->f16 = 0;
    l->f2 = 0;
    l->flags = 0;
    Link_Bind(&c, l->side, a, b);
    REC8B(c.p1).lo = 0;
    REC8B(c.p0).lo = REC8B(c.p1).lo;
    REC8B(c.p0).b4 = (u8)(REC8B(c.p0).b4 << 1);
    REC8B(c.p1).b4 = (u8)(REC8B(c.p1).b4 << 1);
    c.p1[0x31] = 0;
    c.p0[0x31] = c.p1[0x31];
    if (l->alt) {
        if (g_entTick[0x13])
            Rule_SetLink(l, l->side);
    } else {
        Link_Check(l, c.p0, c.p1);
    }
    l->mask = 0;
    l->f2E = 0;
    l->f2C = 0;
    l->f30 = 0;
    l->mode = 0;
    l->f1A = 0;
    l->f16 = 0;
}

// rom: 0x2094044 Actor_Sweep
asm void Actor_Sweep(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, lr}
    sub sp, sp, #0x44
    mov r4, r1
    ldr r1, [r4, #0x10]
    mov r5, r0
    cmp r1, #0
    ldrne r0, [r4, #0x14]
    mov r6, #1
    cmpne r0, #0
    mov r7, #0
    addeq sp, sp, #0x44
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
    ldrb r1, [r1, #0x2a]
    mov r8, #0x12
    add r0, r5, #0x34
    mov r1, r1, asr #1
    add r1, r1, #1
    mov r2, r1, lsr #0x1f
    rsb r1, r2, r1, lsl #30
    add r1, r2, r1, ror #30
    add r1, r1, #1
    strb r1, [r5, #1]
    ldr r1, [r4, #0x10]
    str r8, [sp]
    ldrsh r2, [r5, #0x2c]
    str r2, [sp, #4]
    ldrsh r2, [r5, #0x2e]
    str r2, [sp, #8]
    ldrh r2, [r4, #0x18]
    ldr r3, [r1, #0xc]
    bl func_0209a2e0
    cmp r0, #0
    beq _L2094110
    ldrb r0, [r5, #0xa]
    cmp r0, #0
    bne _L20940f0
    ldrb r0, [r4, #0x3a]
    cmp r0, #0
    beq _L209410c
    ldrb r0, [r5]
    cmp r0, #0
    streqb r6, [r5, #0xa]
    b _L209410c
_L20940f0:
    mov r1, r8
    add r0, r5, #0x34
    bl func_0209a480
    add r0, r5, #0x34
    bl func_0209a31c
    ldrh r0, [r0]
    strh r0, [r4, #0x1e]
_L209410c:
    strb r6, [r4, #0x3b]
_L2094110:
    ldr r0, [r4, #4]
    ldr r2, [r4, #0x10]
    ldrb r0, [r0, #0x3e]
    ldr r1, [r4, #0x14]
    ldr r2, [r2, #0xc]
    mov r0, r0, lsl #0x18
    ldr r1, [r1, #0xc]
    mov r0, r0, lsr #0x1e
    cmp r2, r1, asr r0
    strneb r6, [r4, #0x3c]
    ldrb r0, [r5, #0xa]
    cmp r0, #0x10
    bgt _L2094168
    bge _L20941c8
    cmp r0, #2
    bgt _L20943d4
    cmp r0, #0
    blt _L20943d4
    beq _L20941a4
    cmp r0, #2
    beq _L20941dc
    b _L20943d4
_L2094168:
    cmp r0, #0x13
    bgt _L20943d4
    cmp r0, #0x11
    blt _L20943d4
    cmpne r0, #0x12
    beq _L20941c8
    cmp r0, #0x13
    bne _L20943d4
    ldr r2, [r4, #0x10]
    add r0, r5, #0x34
    ldrsh r1, [r2, #0x32]
    strh r1, [r4, #0x20]
    ldrsh r1, [r2, #0x36]
    strh r1, [r4, #0x22]
    b _L20947b8
_L20941a4:
    ldrb r1, [r5, #0x35]
    add r2, r5, #0x38
    mov r0, #0x18
    mla r2, r1, r0, r2
    ldrsh r0, [r2, #6]
    strh r0, [r4, #0x20]
    ldrsh r0, [r2, #0xa]
_L20941c0:
    strh r0, [r4, #0x22]
    b _L20947bc
_L20941c8:
    ldr r1, [r4, #0x14]
    ldrsh r0, [r1, #0x32]
    strh r0, [r4, #0x20]
    ldrsh r0, [r1, #0x36]
    b _L20941c0
_L20941dc:
    ldr r2, [r4, #0x14]
    ldrb r0, [r2, #0x14]
    cmp r0, #6
    bne _L209420c
    ldrsh r1, [r2, #0x32]
    add r0, r5, #0x34
    strh r1, [r4, #0x20]
    ldrsh r1, [r2, #0x36]
    strh r1, [r4, #0x22]
    bl func_0209a060
    strh r7, [r4, #0x1e]
    b _L20947bc
_L209420c:
    ldrb r0, [r2, #0x42]
    cmp r0, #0
    bne _L209438c
    ldrsh r1, [r4, #0x28]
    cmp r1, #4
    ldrltsh r0, [r4, #0x2a]
    cmplt r0, #4
    blt _L2094244
    cmp r1, #0x24
    ldrltsh r0, [r4, #0x2a]
    cmplt r0, #0x24
    ldrlt r0, [r5, #0xc38]
    cmplt r0, #0x12000
    blt _L2094258
_L2094244:
    add r0, r5, #0x34
    mov r1, #0x12
    bl func_0209a480
    strb r6, [r5, #0xa]
    b _L20943d4
_L2094258:
    add r0, r5, #0x34
    bl func_0209a330
    strh r0, [sp, #0x18]
    mov r0, r0, lsr #0x10
    strh r0, [sp, #0x1a]
    ldrh r2, [sp, #0x1a]
    ldrh r3, [sp, #0x18]
    add r0, sp, #0x38
    mov r6, #0
    add r1, sp, #0x2c
    strh r2, [sp, #0x2a]
    strh r3, [sp, #0x28]
    ldrsh sb, [sp, #0x2a]
    ldrsh r8, [sp, #0x28]
    str r6, [r0, #4]
    mov r2, sb, lsl #0xc
    str r6, [r0]
    mov r3, r8, lsl #0xc
    str r6, [r0, #8]
    str r2, [sp, #0x3c]
    str r6, [r1]
    str r6, [r1, #4]
    str r6, [r1, #8]
    str r3, [sp, #0x38]
    ldr r3, [r4, #0x14]
    ldrsh r2, [r3, #0x32]
    mov r2, r2, lsl #0xc
    str r2, [sp, #0x2c]
    ldrsh r2, [r3, #0x36]
    mov r2, r2, lsl #0xc
    str r2, [sp, #0x30]
    bl func_02012bc0
    ldr r2, [r5, #0xc38]
    mov r1, r6
    add r0, r0, r2
    cmp r0, #0x12000
    blt _L2094370
    ldr r2, [r4, #0x14]
    ldr r0, =data_0211b298
    ldrsh r3, [r2, #0x36]
    ldrsh r10, [r2, #0x32]
    ldrsh r2, [r0, #0x2e]
    sub r3, sb, r3
    sub r0, r8, r10
    mov r0, r0, lsl #0x10
    mov r3, r3, lsl #0x10
    cmp r2, r0, asr #16
    mov r8, r0, asr #0x10
    mov r0, r3, asr #0x10
    ldrlth r3, [r4, #0x1e]
    orrlt r3, r3, #0x10
    strlth r3, [r4, #0x1e]
    blt _L2094344
    rsb r3, r2, #0
    cmp r8, r3
    ldrlth r3, [r4, #0x1e]
    movge r6, r8
    orrlt r3, r3, #0x20
    strlth r3, [r4, #0x1e]
_L2094344:
    cmp r0, r2
    ldrgth r0, [r4, #0x1e]
    orrgt r0, r0, #0x80
    strgth r0, [r4, #0x1e]
    bgt _L2094370
    rsb r2, r2, #0
    cmp r0, r2
    ldrlth r0, [r4, #0x1e]
    orrlt r0, r0, #0x40
    strlth r0, [r4, #0x1e]
    movge r1, r0
_L2094370:
    ldr r2, [r4, #0x14]
    ldrsh r0, [r2, #0x32]
    add r0, r0, r6
    strh r0, [r4, #0x20]
    ldrsh r0, [r2, #0x36]
    add r0, r0, r1
    b _L20941c0
_L209438c:
    beq _L20943d4
    ldrsh r1, [r2, #0x32]
    add r0, r5, #0x34
    strh r1, [r4, #0x20]
    ldrsh r1, [r2, #0x36]
    strh r1, [r4, #0x22]
    bl func_0209a060
    strh r7, [r4, #0x1e]
    mov r0, #2
    strb r0, [r5, #0xa]
    ldr r0, [r4, #4]
    ldrb r0, [r0, #0xb]
    cmp r0, #0
    ldreq r1, [r4, #0x10]
    ldreq r0, [r4, #0x14]
    ldreqb r1, [r1, #0x2a]
    streqb r1, [r0, #0x2a]
    b _L20947bc
_L20943d4:
    ldrb r1, [r5]
    ldrb r2, [r5, #0xd]
    tst r2, r6, lsl r1
    beq _L20943f4
    ldr r0, [r4, #4]
    ldrh r0, [r0, #0x36]
    tst r0, #0x80
    bne _L2094798
_L20943f4:
    eor r0, r1, #1
    cmp r2, r6, lsl r0
    beq _L2094798
    add r0, r5, #0x34
    bl func_0209a330
    strh r0, [sp, #0x14]
    mov r0, r0, lsr #0x10
    strh r0, [sp, #0x16]
    ldrh r0, [sp, #0x16]
    ldrh r2, [sp, #0x14]
    ldr r1, [r4]
    strh r0, [sp, #0x26]
    strh r2, [sp, #0x24]
    ldrsh r2, [sp, #0x24]
    ldrsh sb, [sp, #0x26]
    ldr r0, =0xfffffe8a
    strh r2, [r4, #0x20]
    strh sb, [r4, #0x22]
    ldrh r2, [r1, #0x24]
    ldrb r1, [r1, #0x8b]
    add r2, r2, r0
    mov r0, r1, lsl #0x1c
    cmp r2, r0, lsr #30
    bne _L2094484
    ldrb r0, [r4, #0x3a]
    cmp r0, #0
    bne _L209446c
    ldrb r0, [r5, #0x12]
    tst r0, #2
    beq _L2094484
_L209446c:
    ldr r1, [r4, #0x14]
    ldrsh r0, [r1, #0x32]
    strh r0, [r4, #0x20]
    ldrsh r0, [r1, #0x36]
    strh r0, [r4, #0x22]
    b _L20944dc
_L2094484:
    ldrb r0, [r4, #0x3b]
    cmp r0, #0
    bne _L20944e0
    ldrh r0, [r4, #0x18]
    tst r0, #0xf0
    bne _L20944e0
    ldrb r0, [r5, #0x12]
    and r0, r0, #3
    cmp r0, #2
    beq _L20944c0
    cmp r0, #1
    bne _L20944e0
    ldrb r0, [r5, #0xd]
    tst r0, #1
    bne _L20944e0
_L20944c0:
    ldr r2, [r4, #0x10]
    add r0, r5, #0x34
    ldrsh r1, [r2, #0x32]
    strh r1, [r4, #0x20]
    ldrsh r1, [r2, #0x36]
    strh r1, [r4, #0x22]
    bl func_0209a060
_L20944dc:
    strh r7, [r4, #0x1e]
_L20944e0:
    ldr r1, [r4, #4]
    ldrb r0, [r1, #0x12]
    cmp r0, #0x6c
    bne _L20947bc
    ldrb r0, [r4, #0x3b]
    cmp r0, #0
    beq _L20947bc
    ldrh r0, [r1, #0x36]
    tst r0, #0x80
    bne _L20947bc
    ldr r1, [r4, #0x14]
    ldr r0, [r4, #0x10]
    ldrh r1, [r1, #0x50]
    ldrh r0, [r0, #0x50]
    and r1, r1, #0xc000
    and r0, r0, #0xc000
    cmp r1, r0
    bne _L20947bc
    ldrb r0, [r5, #0xa]
    cmp r0, #4
    beq _L20947bc
    ldr r0, [r4]
    ldrb r0, [r0, #0x1e]
    tst r0, #0x40
    bne _L20947bc
    add r0, r5, #0x34
    bl func_0209a358
    strh r0, [sp, #0x10]
    mov r0, r0, lsr #0x10
    strh r0, [sp, #0x12]
    ldrsh r0, [r4, #0x22]
    ldr r2, [r4, #0x14]
    ldrh r3, [sp, #0x12]
    add r0, r0, #3
    mov r1, r0, lsl #0x10
    ldrh r6, [sp, #0x10]
    ldrsh r0, [r4, #0x20]
    ldrh r2, [r2, #0x50]
    strh r3, [sp, #0x22]
    mov r1, r1, asr #0x10
    strh r6, [sp, #0x20]
    dcd 0xfaffbdd6
    dcd 0xfaffd4c9
    ldrsh r1, [sp, #0x22]
    ldr r2, [r4, #0x14]
    mov r6, r0
    add r1, r1, #3
    mov r1, r1, lsl #0x10
    ldrsh r0, [sp, #0x20]
    ldrh r2, [r2, #0x50]
    mov r1, r1, asr #0x10
    dcd 0xfaffbddf
    cmp r6, #0x6c
    bne _L20947bc
    cmp r0, #0x21
    cmpne r0, #0x25
    beq _L20947bc
    add r0, r5, #0x34
    bl func_0209a39c
    strh r0, [sp, #0xc]
    ldrh r2, [sp, #0xc]
    mov r0, r0, lsr #0x10
    ldr r1, [r4, #0x14]
    strh r2, [sp, #0x1c]
    strh r0, [sp, #0xe]
    ldrh r2, [sp, #0xe]
    ldrsh r6, [sp, #0x1c]
    ldrsh r0, [r1, #0x32]
    strh r2, [sp, #0x1e]
    sub r0, r6, r0
    bl func_02029a44
    cmp r0, #2
    bge _L20947bc
    ldr r0, [r4, #0x14]
    ldrsh r8, [sp, #0x1e]
    ldrsh r0, [r0, #0x36]
    sub r0, r8, r0
    bl func_02029a44
    cmp r0, #2
    bge _L20947bc
    ldrsh r0, [sp, #0x24]
    sub r0, r0, r6
    bl func_02029a44
    mov r6, r0, lsl #0x10
    sub r0, sb, r8
    bl func_02029a44
    mov r0, r0, lsl #0x10
    mov r0, r0, asr #0x10
    add r0, r0, r6, asr #16
    cmp r0, #5
    bge _L20947bc
    cmp r0, #0
    beq _L20947bc
    ldr r1, [r4, #0x14]
    ldrsh r0, [r4, #0x20]
    ldrh r6, [r1, #0x2c]
    ldrsh r8, [r1, #0x32]
    ldrsh sb, [r1, #0x36]
    strh r0, [r1, #0x32]
    ldrsh r1, [r4, #0x22]
    ldr r0, [r4, #0x14]
    strh r1, [r0, #0x36]
    ldr r0, [r4, #0x14]
    dcd 0xfaffd67a
    ldr r1, [r4, #0x14]
    ldrh r0, [r1, #0x2c]
    tst r0, #0xee00
    strneh r8, [r1, #0x32]
    ldr r1, [r4, #0x14]
    ldrh r0, [r1, #0x2c]
    tst r0, #0xee
    strneh sb, [r1, #0x36]
    ldr r0, [r4, #0x14]
    strh r6, [r0, #0x2c]
    ldr r0, [r4, #4]
    ldrb r0, [r0, #0xb]
    cmp r0, #0
    bne _L20947bc
    add r0, r5, #0x34
    bl func_0209a31c
    ldrb r2, [r5, #0x37]
    add r3, r5, #0x38
    mov r1, #0x18
    mla r1, r2, r1, r3
    ldr r3, [r1, #4]
    ldr r6, [r0, #4]
    ldr r2, [r0, #8]
    ldr r1, [r1, #8]
    sub r6, r6, r3
    mov r0, r6
    sub r8, r2, r1
    mov sb, #0
    bl func_02029a44
    mov r10, r0
    mov r0, r8
    bl func_02029a44
    cmp r10, r0
    ble _L209472c
    ldr r0, =REGW(0x2178de0, 0x2178dc0, 0x2178ea0)
    ldrsh r0, [r0]
    cmp r6, r0
    orrgt sb, sb, #0x10
    bgt _L209474c
    rsb r0, r0, #0
    cmp r6, r0
    orrlt sb, sb, #0x20
    b _L209474c
_L209472c:
    ldr r0, =REGW(0x2178de0, 0x2178dc0, 0x2178ea0)
    ldrsh r0, [r0]
    cmp r8, r0
    orrgt sb, sb, #0x80
    bgt _L209474c
    rsb r0, r0, #0
    cmp r8, r0
    orrlt sb, sb, #0x40
_L209474c:
    tst sb, #0x10
    ldrne r0, [r4, #0x14]
    movne r1, #2
    strneb r1, [r0, #0x2a]
    bne _L20947bc
    tst sb, #0x20
    ldrne r0, [r4, #0x14]
    movne r1, #6
    strneb r1, [r0, #0x2a]
    bne _L20947bc
    tst sb, #0x40
    ldrne r0, [r4, #0x14]
    strneb r7, [r0, #0x2a]
    bne _L20947bc
    tst sb, #0x80
    ldrne r0, [r4, #0x14]
    movne r1, #4
    strneb r1, [r0, #0x2a]
    b _L20947bc
_L2094798:
    ldr r3, [r4, #0x10]
    add r0, r5, #0x34
    ldrsh r2, [r3, #0x32]
    mov r1, #7
    strh r2, [r4, #0x20]
    ldrsh r2, [r3, #0x36]
    strh r2, [r4, #0x22]
    strb r1, [r4, #0x38]
_L20947b8:
    bl func_0209a060
_L20947bc:
    ldr r6, [r4, #4]
    ldr r0, =data_0211b298
    ldrb r3, [r6, #0x3e]
    ldrsh r1, [r0, #0x18]
    mov r2, #1
    bic r0, r3, #0xc0
    strb r0, [r6, #0x3e]
    ldmia r4, {r0, r3}
    ldrb r3, [r3, #0x3e]
    ldrb r6, [r0, #0x3e]
    mov r3, r3, lsl #0x18
    mov r3, r3, lsr #0x1e
    bic r6, r6, #0xc0
    mov r3, r3, lsl #0x1e
    orr r3, r6, r3, lsr #24
    strb r3, [r0, #0x3e]
    strb r2, [r5, #2]
    ldmia r4, {r0, r6}
    strh r1, [r4, #0x34]
    strh r1, [r4, #0x36]
    ldrh r3, [r6, #0x36]
    ldrh r2, [r0, #0x36]
    orr r1, r2, r3
    tst r1, #0xc10
    beq _L2094860
    tst r3, #0x810
    bne _L209484c
    tst r2, #0x810
    beq _L209484c
    ldrb r1, [r5]
    mov r0, r5
    eor r1, r1, #1
    and r1, r1, #0xff
    bl Rule_SetLink
    add sp, sp, #0x44
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
_L209484c:
    ldrb r1, [r5]
    mov r0, r5
    bl Rule_SetLink
    add sp, sp, #0x44
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
_L2094860:
    ldrb r1, [r0, #7]
    tst r1, #0x80
    beq _L209488c
    ldrb r1, [r6, #7]
    tst r1, #0x80
    beq _L209488c
    ldrb r1, [r5]
    mov r0, r5
    bl Rule_SetLink
    add sp, sp, #0x44
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
_L209488c:
    ldrb r2, [r0, #0x8b]
    ldr r1, =g_entTick
    bic r2, r2, #3
    orr r2, r2, #1
    strb r2, [r0, #0x8b]
    ldr r2, [r4, #4]
    ldrb r0, [r2, #0x8b]
    bic r0, r0, #3
    orr r0, r0, #3
    strb r0, [r2, #0x8b]
    ldrb r0, [r1, #0x11]
    cmp r0, #0
    addne sp, sp, #0x44
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
    ldrh r1, [r4, #0x18]
    ldrh r0, [r4, #0x1e]
    orr r0, r1, r0
    tst r0, #0xf0
    bne _L20948f0
    ldrsh r1, [r4, #0x34]
    ldrsh r0, [r4, #0x36]
    sub r1, r1, #1
    sub r0, r0, #1
    strh r1, [r4, #0x34]
    strh r0, [r4, #0x36]
_L20948f0:
    mov r0, r5
    mov r1, r4
    bl Rule_AdvancePattern
    cmp r0, #0
    addne sp, sp, #0x44
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
    mov r0, r5
    mov r1, r4
    bl func_020956ec
    cmp r0, #0
    addne sp, sp, #0x44
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
    mov r0, r5
    mov r1, r4
    bl func_020956f4
    cmp r0, #0
    addne sp, sp, #0x44
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
    ldrb r0, [r5]
    cmp r0, #0
    bne _L209495c
    mov r0, r5
    mov r1, r4
    bl func_02095878
    cmp r0, #0
    addne sp, sp, #0x44
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
_L209495c:
    ldrb r0, [r5]
    cmp r0, #0
    bne _L2094980
    mov r0, r5
    mov r1, r4
    bl func_02095ca4
    cmp r0, #0
    addne sp, sp, #0x44
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
_L2094980:
    ldrb r0, [r5]
    mov r1, r4
    cmp r0, #0
    mov r0, r5
    bne _L20949a8
    bl Cls_0211b0cc_Build
    cmp r0, #0
    beq _L20949b8
    add sp, sp, #0x44
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
_L20949a8:
    bl Link_Commit
    cmp r0, #0
    addne sp, sp, #0x44
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
_L20949b8:
    mov r0, r4
    bl func_02099f5c
    ldr r0, [r4, #4]
    ldrh r1, [r5, #0x20]
    ldrh r0, [r0, #0x22]
    cmp r1, r0
    strneb r7, [r5, #5]
    ldrne r0, [r4, #4]
    mov r1, r4
    ldrneh r0, [r0, #0x22]
    strneh r0, [r5, #0x20]
    mov r0, r5
    bl Link_Tick
    cmp r0, #0
    addne sp, sp, #0x44
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
    mov r0, r5
    mov r1, r4
    bl func_02096e40
    cmp r0, #0
    addne sp, sp, #0x44
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
    ldrsh r1, [r4, #0x30]
    ldrsh r0, [r4, #0x34]
    cmp r1, r0
    ldrltsh r1, [r4, #0x32]
    ldrltsh r0, [r4, #0x36]
    cmplt r1, r0
    bge _L2094a50
    ldr r0, [r4]
    ldrb r0, [r0, #0x1e]
    tst r0, #0x40
    bne _L2094a50
    mov r0, r5
    mov r1, r4
    bl Cls_0211b0cc_Solve
    add sp, sp, #0x44
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
_L2094a50:
    ldr r0, [r4]
    ldrh r0, [r0, #0x36]
    tst r0, #0x200
    addne sp, sp, #0x44
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
    mov r0, r5
    mov r1, r4
    bl Cls_0211b0cc_Resolve
    add sp, sp, #0x44
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
}

// ============================================================================================
// The two small "may these still touch" predicates.  Both resolve a cell index through the
// 0x94-stride record table, compare it against the constant 0x176 exactly, and then test a
// 16-bit window around it.
// ============================================================================================

// rom: 0x02094a88 Actor_QueryTile21
s32 Actor_QueryTile21(void* self, s32 kind, u8* hi, void* probe, s16 param)
{
    s32 hit;
    s32 want;
    if (kind != 0x21 && kind != 0x25) {
        return 0;
    }
    hit = L_02083c8c((s32)probe, param, *(u16*)(hi + 0x50));
    want = (s32)(((u32)((const Rec94*)((u8*)g_rec94 + hi[0x0A] * 0x94))->flags << 28) >> 30);
    if (hit + (s32)0xFFFFFE8A == want) {
        goto zero;
    }
    if ((u16)(hit + 0xBFEA) > 1) {
        goto one;
    }
zero:
    return 0;
one:
    return 1;
}

// rom: 0x02094b08 Actor_QueryMode
s32 Actor_QueryMode(void* self, u8* p)
{
    s32 want;
    s32 cell;
    u16 w;

    if (p[0x12] != 4 && p[0x12] != 0x94) {
        return 0;
    }
    want = (s32)(((u32)p[0x8B] << 28) >> 30);
    cell = (s32)*(u16*)(p + 0x24);
    if (cell + (s32)0xFFFFFE8A == want) {
        goto zero;
    }
    w = (u16)(cell + 0xBFEA);
    if (w > 1) {
        goto one;
    }
zero:
    return 0;
one:
    return 1;
}

// rom: 0x02094b64 Actor_OverlapTest
s32 Actor_OverlapTest(void* self, u8* p, s32 dx, s32 dy)
{
    s16 x = (s16)((s16)*(u16*)(p + 0x32) + dx);
    s16 y = (s16)((s16)*(u16*)(p + 0x36) + dy);

    return func_02094b94(self, x, y, (s32)*(u16*)(p + 0x50));
}

// rom: 0x02094b94 func_02094b94
extern "C" s32 func_02094b94(void* self, s16 x, s16 y, s32 flags)
{
    u32 t = L_02083c8c(x, y, flags);
    if (t >= 0x16 && t <= 0x1f) return 1;
    return 0;
}

s32 Actor_MaskCells(void* self, u32 mask, u32 kind, s32 x, s16 y, u16 flags);
// rom: 0x02094bc4 Actor_MaskTest
s32 Actor_MaskTest(void* self, s32 mask, s32 kind, u8* p, s16 dx, s16 dy)
{
    s16 y = (s16)(dy + (s16)*(u16*)(p + 0x36));
    u16 flags = *(u16*)(p + 0x50);
    s16 x = (s16)(dx + (s16)*(u16*)(p + 0x32));

    return Actor_MaskCells(self, mask, kind, x, y, flags);
}

// rom: 0x02094c0c Actor_MaskCells
s32 Actor_MaskCells(void* self, u32 mask, u32 kind, s32 x, s16 y, u16 flags)
{
    s16 cx = (s16)(((x >> 3) & 1) ^ 1);
    s16 cy = (s16)(((y >> 3) & 1) ^ 1);
    s32 cells;
    // Truncating this temporary before the limit check is codegen-significant.
    u8 m;

    cells = ((1 << cx) << (cy << 1)) & 0xFF;
    if (mask == 0x1E) {
        mask = 10;
    } else if (mask == 0x1F) {
        mask = 5;
    }
    if (kind < 2) {
        m = cells | ((cells & 10) >> 1) | ((cells & 5) << 1);
    } else {
        m = cells | ((cells & 0x0C) >> 2) | ((cells & 3) << 2);
    }
    s32 result;

    if (mask > 14) {
        goto zero;
    }
    if ((mask & m) != 0) {
        result = 1;
        goto done;
    }
zero:
    result = 0;
done:
    return result;
}

// ============================================================================================
// Walk the parent chain: the first candidate and one parent are peeled before
// the remaining loop. The shared null exit preserves the ROM's branch layout.
// ============================================================================================

// rom: 0x02094ca0 Actor_SameKind
s32 Actor_SameKind(void* self, Actor* other, s32 entry)
{
    s32 layer = 2;
    u8* p;

    p = (u8*)func_0204c250((void*)entry, layer);
    if (p == 0) {
        goto zero;
    }
    if (p[0x0A] == other->state) {
        return (s32)(long)p;
    }
    p = (u8*)func_0204c28c((void*)p, layer);
    if (p == 0) {
        goto zero;
    }
    do {
        if (p[0x0A] == other->state) {
            return (s32)(long)p;
        }
        p = (u8*)func_0204c28c((void*)p, layer);
    } while (p != 0);
zero:
    return 0;
}

// The entity record the resolvers snapshot before a trial move: its implicit copy is memberwise
// (ldrb/ldrh/ldr per field, then the trailing 0x20-byte block), so the scalar layout below is
// what the ROM's copy sequence spells out.  +0x30/+0x34 are 16.16 positions.
union A22Fx { s32 w; struct { s16 frac; s16 i; } s; };
struct A22Blk { u32 w[8]; };
struct A22Ent {
    u32 f00; u32 f04; u8 f08, f09, f0a, f0b; u32 f0c; u32 f10;
    u8 f14, f15, f16, f17, f18, f19, f1a, f1b; u32 f1c;
    u8 f20, f21, f22, f23; u32 f24; u8 f28, f29, f2a, f2b; u16 f2c; u8 f2e, f2f;
    A22Fx x; A22Fx y; u32 f38;
    u8 f3c, f3d, f3e, f3f, f40, f41, f42, f43, f44, f45, f46, f47;
    u32 f48; u32 f4c; u16 f50; u8 f52, f53; u32 f54; u32 f58; u16 f5c; u8 f5e, f5f;
    A22Blk f60;
    A22Ent();
};
extern "C" u8 L_02083d18(A22Ent* e, s32 a, s32 b);                    // 0x02083D18 (Thumb)
extern "C" u8 func_02083d30(s32 x, s16 y, u16 z);                     // 0x02083D30 (Thumb)
extern "C" s32 L_02083c74(A22Ent* e, s32 a, s32 b);                   // 0x02083C74 (Thumb)
extern "C" s32 Actor_sameKindChain(void* self, A22Ent* e, s32 kind);  // 0x02094CA0

// Push b's entity one step off a: refuse locked/special pairs, same-kind chains and blocking
// tiles, test a snapshot of the move, then commit it and clear the pair's push state.
// rom: 0x2094d08 Actor_Separate
s32 Actor_Separate(u8* self, u8* a, u8* b)
{
    A22Ent* ea = *(A22Ent**)(a + 0x28);
    A22Ent* eb = *(A22Ent**)(b + 0x28);

    if ((*(u16*)(a + 0x36) & 0x341) || (*(u16*)(b + 0x36) & 0x341) || b[0xa] != 0 ||
        (b[0x1e] & 0x40) || ea->f14 == 3 || eb->f14 == 3 || ea->f14 == 0x11 || eb->f14 == 0x11 ||
        ea->f14 == 0x12 || eb->f14 == 0x12 || ea->f14 == 6 || eb->f14 == 6 ||
        *(u16*)(a + 8) == 0x2c1 || *(u16*)(b + 8) == 0x2c1 || a[2] != 0 || b[2] != 0 ||
        ea->f14 == 0xf || eb->f14 == 0xf || (*(u16*)(b + 0x36) & 0x1000) ||
        Actor_sameKindChain(self, eb, 2))
        return 0;

    u8 t = L_02083d18(ea, 0, 3);
    if (t == 0x21 || t == 0x25) {
        s32 k = L_02083c74(ea, 0, 3);
        if (k - 0x176 == REC8B((u8*)&g_rec94[ea->f0a]).b2)
            return 0;
        if (a[0x14] == 0 || ((self[0xd] & (1 << self[0])) && !(*(u16*)(b + 0x36) & 0x80))) {
            if (k != 0x4016 && k != 0x4017)
                return 0;
        }
    } else if (t == 0x14 || t == 0x15) {
        if (!(*(u16*)(b + 0x36) & 0x80))
            return 0;
    }

    A22Ent trial = *eb;
    Ent_RecalcBox(ea, &trial);
    if (b[0x26] == 0) {
        if (func_020954f0((Actor*)self, &trial))
            return 0;
    }
    Ent_RecalcBox(ea, eb);
    if (b[0xb] == 0)
        eb->f2a = ea->f2a;
    eb->y.s.i++;
    Ent_CommitDir(eb);
    eb->y.s.i--;
    self[5] = 0;
    b[0x26] = 0;
    if (a[0x26] != 0)
        *(u16*)(b + 0x36) &= 0xff7f;
    self[0xc] = 0;
    eb->f42 = 0;
    *(u16*)(b + 0x8c) = 0;
    *(u16*)(b + 0x8e) = 0;
    func_02099cec((Actor*)self);
    return 1;
}

// Try to move b's entity to (x, y): refuse locked/special pairs and blocking tiles, test a
// snapshot at the new spot, then commit the move and clear the pair's push state.
// y is read as the low half of its stack slot at every use (the ROM never keeps it in a register).
// rom: 0x2095148 Actor_Separate2
s32 Actor_Separate2(u8* self, u8* a, u8* b, s32 x, s32 y)
{
    A22Ent* ea = *(A22Ent**)(a + 0x28);
    A22Ent* eb = *(A22Ent**)(b + 0x28);

    if ((*(u16*)(a + 0x36) & 0x341) || (*(u16*)(b + 0x36) & 0x341) || b[0xa] != 0 ||
        (b[0x1e] & 0x40) || ea->f14 == 3 || eb->f14 == 3 || ea->f14 == 0x11 || eb->f14 == 0x11 ||
        ea->f14 == 0x12 || eb->f14 == 0x12 || *(u16*)(a + 8) == 0x2c1 || *(u16*)(b + 8) == 0x2c1)
        return 0;

    u8 t = func_02083d30(x, *(s16*)&y + 3, ea->f50);
    if (t == 0x21 || t == 0x25) {
        s32 k = L_02083c74(ea, 0, 3);
        if (k != 0x4016 && k != 0x4017)
            return 0;
    } else if (t == 0x14 || t == 0x15) {
        if (!(*(u16*)(b + 0x36) & 0x80))
            return 0;
    }

    A22Ent trial = *eb;
    Ent_RecalcBox(ea, &trial);
    trial.x.s.i = x;
    trial.y.s.i = *(s16*)&y;
    if (b[0x26] == 0) {
        if (func_020954f0((Actor*)self, &trial))
            return 0;
    }
    Ent_RecalcBox(ea, eb);
    eb->x.s.i = x;
    eb->y.s.i = *(s16*)&y + 1;
    Ent_CommitDir(eb);
    eb->y.s.i--;
    self[5] = 0;
    b[0x26] = 0;
    if (a[0x26] != 0)
        *(u16*)(b + 0x36) &= 0xff7f;
    self[0xc] = 0;
    eb->f42 = 0;
    *(u16*)(b + 0x8c) = 0;
    *(u16*)(b + 0x8e) = 0;
    func_02099cec((Actor*)self);
    return 1;
}
