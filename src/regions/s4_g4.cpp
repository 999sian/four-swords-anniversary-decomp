// Slice 4, part G4: the 0x0203c430-0x0203d474 band of the entity cluster.
#define EXTERN_C_DECL extern "C"

#include "s4.h"
#include "../region.h"

extern "C" void Obj_Commit(S4Ent* e);
extern "C" s32 func_0203d474(S4Ent* e);
extern "C" S4Ent* Ent_AllocRaw(...);
extern "C" const s16 data_020d2560[];
extern "C" s16 data_020d2420[];
extern "C" void Obj_SetTile(...);
extern "C" void En_table(...);
extern "C" u32 Rand32();
extern "C" u8 data_020d2400[];
extern "C" S4Ent* Layout_FindNext(...);
extern "C" void GetGlobalContext(...);
extern "C" s32 _Z11Game_IsBusyv(...);
extern "C" u8* WmManager_instance(...);
extern "C" u8 En_fxTable[];
extern "C" s32 Ent_InheritDir(S4Ent* e, S4Ent* t);
extern "C" s32 MapTileAt(s32 x, s32 y);
extern "C" void Ent_PlaySfx(...);
extern "C" long long func_0200db54(s32 a, s32 b);
extern "C" S4Ent* func_0204bdb8(s32 a);
extern "C" void Thumb_02084a7c(...);
extern "C" void Thumb_020849f4(...);
extern "C" u32 data_020d2360[];
extern "C" u32 data_020d23e0[];
extern "C" u32 data_020d24a0[];
extern "C" u32 data_020d2520[];
extern "C" u8 data_020d2708[];
extern "C" u32 data_020d2720[];
extern "C" S4Ent* func_02045bd4(...);
extern "C" void L_02084f54(S4Ent* e);
extern "C" void L_02085f98(S4Ent* e, s32 a);
extern "C" void L_0208ae30(S4Ent* e);
extern "C" u32 L_02083d28(S4Ent* e);
extern "C" s32 L_02084fd0(S4Ent* e, S4Ent* t);
extern "C" s32 L_020847a0(S4Ent* e);
extern "C" void L_02085990(S4Ent* e);
extern "C" void L_020849f4(S4Ent* e, void* tbl);


#define HU(e, off) (*(vu16 *) ((u8 *) (e) + (off)))
// Plain (non-volatile) views of the same fields, as in s4_g3.cpp.  The volatile H/W/HU pin
// mwcc's scheduling: some bodies here need that, others only match with ordinary loads/stores.
#define NH(e, off) (*(s16 *) ((u8 *) (e) + (off)))
#define NU(e, off) (*(u16 *) ((u8 *) (e) + (off)))
#define NW(e, off) (*(s32 *) ((u8 *) (e) + (off)))

// Data blocks reached through literal pools in range.
extern "C" const s8 data_020d2278[];
extern "C" const s16 data_020d22e0[];
extern "C" u8 data_020d2320[];
extern "C" u8 data_020d2460[];
extern "C" const u8 data_020d25a8[];
extern "C" const u8 data_020d25ac[];
extern "C" u8 data_020d25b8[];
extern "C" u16 data_0212c648[];

// Forward references between routines in file.
extern "C" void func_0203c6ec(S4Ent* e);
extern "C" void func_0203c694(S4Ent* e);
extern "C" void func_0203c798(S4Ent* e);
extern "C" s32 func_0203cbe4(S4Ent* e);
extern "C" s32 func_0203cf18(S4Ent* e);
extern "C" void func_0203d440(S4Ent* e);
extern "C" void func_0203c764(S4Ent* e);
extern "C" void func_0203ca40(S4Ent* e);
// rom: 0x0203c430 Ent_step_then_set4
extern "C" void func_0203c430(S4Ent* e)
{
    func_0203c6ec(e);
    if (e->f17 == 0) {
        e->f14 = 4;
        e->f17 = 0x10;
        e->f3c |= 0x80;
    }
}

// rom: 0x0203c468 func_0203c468 (Ent_spawn_f0a_child)
extern "C" void func_0203c468(S4Ent* e)
{
    S4Ent* c;
    if (--e->f17 != 0)
        return;
    c = func_0204bdb8(5);
    if (c == 0) {
        e->f17++;
        return;
    }
    c->f0a = e->f0a;
    c->f2b = e->f2b;
    NW(c, 0x54) = (s32) e;
    NW(e, 0x58) = (s32) c;
    e->f14 = 5;
    e->f17 = 0x3c;
    Obj_SetTile(e, (u8) (e->f2a + 4));
}

// rom: 0x0203c4e0 func_0203c4e0 (Calls_fn_0203c764_0203c4e0)
extern "C" void func_0203c4e0(S4Ent* e)
{
    Obj_Commit(e);
    if (--e->f17 == 0) {
        e->f14 = 6;
        func_0203c764(e);
    }
}

// rom: 0x0203c514 Act_0203c514
extern "C" void func_0203c514(S4Ent* e)
{
 func_0203c694(e);
 if (e->f17 != 0)
  return;
 e->f14 = 7;
 NH(e, 0x76) = (s16) NU(e, 0x74);
 NW(e, 0x1c) = NW(e, 0x1c) & ~3u;
}

// rom: 0x0203c54c Calls_fn_0203c798
extern "C" void func_0203c54c(S4Ent* e)
{
    HU(e, 0x76)--;
    if (HU(e, 0x76) == 0)
        func_0203c798(e);
}
// rom: 0x0203c570 func_0203c570 (Ent_place_on_grid)
extern "C" s32 func_0203c570(S4Ent* e)
{
    u16 cell = ((NH(e, 0x32) - data_0212c648[0xc]) >> 4) | (((NH(e, 0x36) - data_0212c648[0xd]) >> 4) << 6);
    cell = cell + data_020d22e0[Rand32() & 0x1f];
    if (MapTileAt(cell, 0x4000) == 0 && MapTileAt(cell, 0x8000) == 0) {
        u16 x = ((cell & 0x3f) << 4) + 8 + data_0212c648[0xc];
        u16 y = ((cell & 0xfc0) >> 2) + 8 + data_0212c648[0xd];
        if (NU(e, 0x7c) == 0 && NU(e, 0x7e) == 0) {
            NH(e, 0x70) = x;
            NH(e, 0x72) = y;
            return 1;
        }
        if ((u16) (x - NU(e, 0x78)) <= NU(e, 0x7c) && (u16) (y - NU(e, 0x7a)) <= NU(e, 0x7e)) {
            NH(e, 0x70) = x;
            NH(e, 0x72) = y;
            return 1;
        }
    } else {
        func_0203c798(e);
    }
    return 0;
}
#undef G
#undef G

// rom: 0x0203c694 Ent_step_axis
extern "C" void func_0203c694(S4Ent* e)
{
    s32 i;
    e->f17--;
    i = e->f17;
    if (e->f2a & 1)
        H(e, 0x36) = (s16) (HU(e, 0x72) + data_020d2278[15 - i]);
    else
        H(e, 0x32) = (s16) (HU(e, 0x70) + data_020d2278[15 - i]);
}

// rom: 0x0203c6ec Ent_step_motion
extern "C" void func_0203c6ec(S4Ent* e)
{
    s32 i;
    e->f17--;
    i = e->f17;
    if (i) {
        W(e, 0x1c) = (W(e, 0x1c) & ~3u) | 1;
        if (e->f2a & 1)
            H(e, 0x36) = (s16) (HU(e, 0x72) + data_020d2278[i]);
        else
            H(e, 0x32) = (s16) (HU(e, 0x70) + data_020d2278[i]);
    } else {
        u16 a = HU(e, 0x70);
        u16 b = HU(e, 0x72);
        H(e, 0x32) = (s16) a;
        H(e, 0x36) = (s16) b;
    }
}

// rom: 0x0203c764 func_0203c764 (Ent_commit_axes)
extern "C" void func_0203c764(S4Ent* e)
{
    e->f17 = 0x10;
    e->f3c &= 0x7f;
    NH(e, 0x70) = NH(e, 0x32);
    NH(e, 0x72) = NH(e, 0x36);
    Ent_PlaySfx(0x5c);
}

// rom: 0x0203c798 func_0203c798 (Ent_reset_from_room)
extern "C" void func_0203c798(S4Ent* e)
{
    if (NU(e, 0x7c) == 0 && NU(e, 0x7e) == 0) {
        u32 i = (u32) (func_0200db54(Rand32(), *(u8*) REGW(0x212c7c8, 0x212c7a8, 0x212c888)) >> 32);
        S4Ent* s = *(S4Ent**) (En_fxTable + i * 0x94);
        NH(e, 0x32) = NH(s, 0x32);
        NH(e, 0x36) = NH(s, 0x36);
    }
    e->f14 = 1;
}

// rom: 0x0203c7f8 Tail_fn_02084a7c_0203c7f8
extern "C" void func_0203c7f8(S4Ent* e)
{
    typedef void (*Fn)(void*, void*);
    if (NU(e, 0x6c) == 1)
        e->f6b = 0;
    ((Fn) Thumb_02084a7c)(e, data_020d2360);
}

// rom: 0x0203c81c Dispatch_14_0203c81c
extern "C" void func_0203c81c(S4Ent* e)
{
    typedef void (*Fn)(S4Ent*);
    ((Fn*) data_020d23e0)[e->f14](e);
}

// rom: 0x0203c838 Tail_fn_020849f4_0203c838
extern "C" void func_0203c838(S4Ent* e)
{
    typedef void (*Fn)(void*, void*);
    ((Fn) Thumb_020849f4)(e, data_020d2360);
}

// rom: 0x0203c84c Ent_flag43_then_h3a_b
extern "C" void func_0203c84c(S4Ent* e)
{
    L_02084f54(e);
    if (e->f43 == 0)
        NH(e, 0x3a) = -2;
}
// rom: 0x0203c86c Ent_start_anim
extern "C" void func_0203c86c(S4Ent* e)
{
    e->f14 = 1;
    NH(e, 0x3a) = (s16) (1 - 3);
    NH(e, 0x74) = (s16) ((e->f17 + 1) * 30);
    e->f2e = 5;
    NW(e, 0x48) = (s32) data_020d2320;
}

// rom: 0x0203c8ac Tail_fn_0203ca40_0203c8ac
extern "C" void func_0203c8ac(S4Ent* e)
{
    e->f14 = 2;
    func_0203ca40(e);
}
// rom: 0x0203c8c0 Ent_try_jump_anchor
extern "C" void func_0203c8c0(S4Ent* e)
{
    if (func_0203cbe4(e)) {
        e->f14 = 3;
        e->f17 = 0x10;
        L_02085f98(e, 0x5c);
    }
}

// rom: 0x0203c8f4 func_0203c8f4 (Ent_step_then_set4_b)
extern "C" void func_0203c8f4(S4Ent* e)
{
    Obj_Commit(e);
    func_0203c6ec(e);
    if (e->f17 == 0) {
        e->f14 = 4;
        e->f17 = 0x10;
        e->f3c |= 0x80;
    }
}

// rom: 0x0203c934 func_0203c934 (Ent_spawn_type2_child)
extern "C" void func_0203c934(S4Ent* e)
{
    S4Ent* c;
    Obj_Commit(e);
    if (--e->f17 != 0)
        return;
    c = func_0204bdb8(5);
    if (c == 0) {
        e->f17++;
        return;
    }
    c->f0a = 2;
    c->f2b = e->f2b;
    NW(c, 0x54) = (s32) e;
    e->f14 = 5;
    e->f17 = 0x3c;
    Obj_SetTile(e, (u8) (e->f2a + 4));
}

// rom: 0x0203c9ac func_0203c9ac (Calls_fn_0203c764_0203c9ac)
extern "C" void func_0203c9ac(S4Ent* e)
{
    Obj_Commit(e);
    if (--e->f17 == 0) {
        e->f14 = 6;
        func_0203c764(e);
    }
}
// rom: 0x0203c9e0 func_0203c9e0 (Ent_step_then_set7_b)
extern "C" void func_0203c9e0(S4Ent* e)
{
    Obj_Commit(e);
    func_0203c694(e);
    if (e->f17 != 0)
        return;
    e->f14 = 7;
    NH(e, 0x76) = (s16) NU(e, 0x74);
    NW(e, 0x1c) = NW(e, 0x1c) & ~3u;
}

// rom: 0x0203ca20 Tiny_20_0203ca20
extern "C" void func_0203ca20(S4Ent* e)
{
    HU(e, 0x76)--;
    if (HU(e, 0x76) == 0)
        e->f14 = 1;
}
// rom: 0x0203ca40 func_0203ca40 (Ent_choose_target)
extern "C" u16 data_0212c584[];
extern "C" u8 data_0212c7c8[];
extern "C" void func_0203ca40(S4Ent* e)
{
    u8 mode = data_0212c7c8[0];
    S4Ent* p0 = *(S4Ent**) ((u8*) En_table + 0x28);
    S4Ent* p1 = *(S4Ent**) ((u8*) En_table + 0xbc);
    S4Ent* p2 = *(S4Ent**) ((u8*) En_table + 0x150);
    S4Ent* p3 = *(S4Ent**) ((u8*) En_table + 0x1e4);
    S4Ent* t;
    S4Ent* s;
    u8 v;
    switch (mode) {
    case 4:
        if (p0->f45 > p1->f45) { t = p0; p0 = p1; p1 = t; }
        if (p1->f45 > p2->f45) { t = p1; p1 = p2; p2 = t; }
        if (p2->f45 > p3->f45) { t = p2; p2 = p3; p3 = t; }
    case 3:
        if (p0->f45 > p1->f45) { t = p0; p0 = p1; p1 = t; }
        if (p1->f45 > p2->f45) { t = p1; p1 = p2; p2 = t; }
    case 2:
        if (p0->f45 > p1->f45) { t = p0; p0 = p1; p1 = t; }
    }
    switch (v = ((u8 (*)[8]) data_020d2400)[data_0212c7c8[0] - 1][Rand32() & 7]) {
    default:
        if (v != 3)
            NW(e, 0x58) = (s32) p0;
        else
            NW(e, 0x58) = (s32) p3;
        break;
    case 1:
        NW(e, 0x58) = (s32) p1;
        break;
    case 2:
        NW(e, 0x58) = (s32) p2;
        break;
    }
    s = (S4Ent*) NW(e, 0x58);
    if (s->f45 == 0 || (data_0212c584[s->f0a] & 0x1000))
        NW(e, 0x58) = (s32) Layout_FindNext();
    GetGlobalContext();
    if (!_Z11Game_IsBusyv())
        NW(e, 0x58) = *(s32*) (En_fxTable + *WmManager_instance() * 0x94);
    e->f2b = (Ent_InheritDir(e, (S4Ent*) NW(e, 0x58)) + 4) & 0x18;
}

// rom: 0x0203cbe4 func_0203cbe4 (Ent_pick_anchor)
extern "C" asm s32 func_0203cbe4(S4Ent* e)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    dcd REGW(0xfa011e5a, 0xfa011e52, 0xfa011e41) // blx Rand32
    ldr r1, =0xaaaaaaab
    mov r3, #3
    umull r1, r2, r0, r1
    mov r2, r2, lsr #1
    umull r1, r2, r3, r2
    ldr r3, [r4, #0x58]
    sub r2, r0, r1
    ldrb r1, [r3, #0x2a]
    sub r0, r2, #1
    add r0, r1, r0, lsl #1
    and r0, r0, #6
    mov r1, r0, lsl #2
    and r0, r1, #0xff
    mov r0, r0, asr #3
    strb r1, [r4, #0x2b]
    strb r0, [r4, #0x2a]
    dcd REGW(0xfa011e49, 0xfa011e41, 0xfa011e30) // blx Rand32
    and r0, r0, #2
    ldrb r1, [r4, #0x2b]
    ldr ip, [r4, #0x58]
    ldr r2, =data_020d2420
    add r0, r0, r1, asr #1
    mov r1, r0, lsl #1
    add r0, r2, r0, lsl #1
    ldrsh r3, [ip, #0x32]
    ldrsh r2, [r2, r1]
    ldrsh r1, [r0, #2]
    mov r0, r4
    add r2, r3, r2
    strh r2, [r4, #0x32]
    ldrsh r2, [ip, #0x36]
    add r1, r2, r1
    strh r1, [r4, #0x36]
    ldrh r1, [ip, #0x50]
    strh r1, [r4, #0x50]
    dcd REGW(0xfa01386b, 0xfa013863, 0xfa013852) // blx L_0208ae30
    mov r0, r4
    dcd REGW(0xfa011c27, 0xfa011c1f, 0xfa011c0e) // blx L_02083d28
    cmp r0, #0
    beq _L203cc9c
    cmp r0, #0x20
    movlo r0, #0
    ldmlofd sp!, {r4, pc}
_L203cc9c:
    ldrsh r3, [r4, #0x32]
    ldrsh r2, [r4, #0x36]
    ldrb r1, [r4, #0x2a]
    mov r0, r4
    strh r3, [r4, #0x70]
    strh r2, [r4, #0x72]
    dcd REGW(0xfa012349, 0xfa012341, 0xfa012330) // blx Obj_SetTile
    mov r0, #1
    ldmia sp!, {r4, pc}
}

// rom: 0x0203ccc8 Tail_fn_02084a7c_0203ccc8
extern "C" void func_0203ccc8(S4Ent* e)
{
    typedef void (*Fn)(void*, void*);
    if (NU(e, 0x6c) == 1)
        e->f6b = 0;
    ((Fn) Thumb_02084a7c)(e, data_020d24a0);
}

// rom: 0x0203ccec Dispatch_14_0203ccec
extern "C" void func_0203ccec(S4Ent* e)
{
    typedef void (*Fn)(S4Ent*);
    ((Fn*) data_020d2520)[e->f14](e);
}

// rom: 0x0203cd08 Tail_fn_020849f4_0203cd08
extern "C" void func_0203cd08(S4Ent* e)
{
    typedef void (*Fn)(void*, void*);
    ((Fn) Thumb_020849f4)(e, data_020d24a0);
}

// rom: 0x0203cd1c Ent_flag43_then_h3a_c
extern "C" void func_0203cd1c(S4Ent* e)
{
    L_02084f54(e);
    if (e->f43 == 0)
        NH(e, 0x3a) = -2;
}
// rom: 0x0203cd3c Ent_start_anim_b
extern "C" void func_0203cd3c(S4Ent* e)
{
    e->f14 = 1;
    NH(e, 0x3a) = (s16) (1 - 3);
    NH(e, 0x74) = (s16) ((e->f17 + 1) * 30);
    e->f2e = 5;
    NW(e, 0x48) = (s32) data_020d2460;
}

// rom: 0x0203cd7c Tail_fn_0203ca40_0203cd7c
extern "C" void func_0203cd7c(S4Ent* e)
{
    e->f14 = 2;
    func_0203ca40(e);
}
// rom: 0x0203cd90 Ent_try_jump_anchor_b
extern "C" void func_0203cd90(S4Ent* e)
{
    if (func_0203cf18(e)) {
        e->f14 = 3;
        e->f17 = 0x10;
        L_02085f98(e, 0x5c);
    }
}

// rom: 0x0203cdc4 func_0203cdc4 (Ent_step_then_set4_c)
extern "C" void func_0203cdc4(S4Ent* e)
{
    Obj_Commit(e);
    func_0203c6ec(e);
    if (e->f17 == 0) {
        e->f14 = 4;
        e->f17 = 0x10;
        e->f3c |= 0x80;
    }
}

// rom: 0x0203ce04 func_0203ce04 (Ent_spawn_type3_child)
extern "C" void func_0203ce04(S4Ent* e)
{
    S4Ent* c;
    Obj_Commit(e);
    if (--e->f17 != 0)
        return;
    c = func_0204bdb8(5);
    if (c == 0) {
        e->f17++;
        return;
    }
    c->f0a = 3;
    c->f2b = (e->f2b - 3) & 0x1f;
    NW(c, 0x54) = (s32) e;
    e->f14 = 5;
    e->f17 = 0x69;
    Obj_SetTile(e, (u8) (e->f2a + 4));
}

// rom: 0x0203ce84 func_0203ce84 (Calls_fn_0203c764_0203ce84)
extern "C" void func_0203ce84(S4Ent* e)
{
    Obj_Commit(e);
    if (--e->f17 == 0) {
        e->f14 = 6;
        func_0203c764(e);
    }
}
// rom: 0x0203ceb8 func_0203ceb8 (Ent_step_then_set7_c)
extern "C" void func_0203ceb8(S4Ent* e)
{
    Obj_Commit(e);
    func_0203c694(e);
    if (e->f17 != 0)
        return;
    e->f14 = 7;
    NH(e, 0x76) = (s16) NU(e, 0x74);
    NW(e, 0x1c) = NW(e, 0x1c) & ~3u;
}

// rom: 0x0203cef8 Tiny_20_0203cef8
extern "C" void func_0203cef8(S4Ent* e)
{
    HU(e, 0x76)--;
    if (HU(e, 0x76) == 0)
        e->f14 = 1;
}

// rom: 0x0203cf18 func_0203cf18 (Ent_pick_slot)
extern "C" s32 func_0203cf18(S4Ent* e)
{
    const s16* d = &data_020d2560[Rand32() & 0x1e];
    S4Ent* t = (S4Ent*)NW(e, 0x58);
    NH(e, 0x32) = NH(t, 0x32) + d[0];
    NH(e, 0x36) = NH(t, 0x36) + d[1];
    NU(e, 0x50) = NU(t, 0x50);
    L_0208ae30(e);
    u32 v = L_02083d28(e);
    if (v != 0 && v < 0x20) return 0;
    NH(e, 0x70) = NH(e, 0x32);
    NH(e, 0x72) = NH(e, 0x36);
    s32 dir = (L_02084fd0(e, (S4Ent*)NW(e, 0x58)) + 4) & 0x18;
    e->f2b = dir;
    e->f2a = dir >> 3;
    Obj_SetTile(e, e->f2a);
    return 1;
}

// rom: 0x0203cfcc Tail_fn_02084a7c_0203cfcc
extern "C" void func_0203cfcc(S4Ent* e)
{
    typedef void (*Fn)(void*, void*);
    ((Fn) Thumb_02084a7c)(e, data_020d2708);
}

// rom: 0x0203cfe0 Dispatch_14_0203cfe0
extern "C" void func_0203cfe0(S4Ent* e)
{
    typedef void (*Fn)(S4Ent*);
    ((Fn*) data_020d2720)[e->f14](e);
}
// rom: 0x0203cffc func_0203cffc (Ent_check_overlap)
extern "C" void func_0203cffc(S4Ent* e)
{
    if (e->f14 - 1 <= 1 && e->f41 > 0x83) {
        s32 d;
        e->f14 = 5;
        e->f17 = 0x10;
        if (NW(e, 0x58) != 0)
            NW(NW(e, 0x58), 0x54) = 0;
        d = ((e->f3e ^ 0x10) + 4) & 0x18;
        e->f2b = d;
        Obj_SetTile(e, data_020d25ac[(u8) (e->f2a = d >> 3)]);
    }
    L_020849f4(e, data_020d2708);
}

// rom: 0x0203d088 func_0203d088 (Ent_begin_slide)
extern "C" void func_0203d088(S4Ent* e)
{
    NW(e, 0x1c) = (NW(e, 0x1c) & ~3u) | 1;
    e->f2e = 5;
    NW(e, 0x48) = (s32) data_020d25b8;
    e->f2b = Rand32() & 0x18;
    func_0203d440(e);
}

// rom: 0x0203d0cc func_0203d0cc (Ent_pick_nearest)
extern "C" void func_0203d0cc(S4Ent* e)
{
    S4Ent* t;
    Obj_Commit(e);
    if (!func_0203d474(e))
        return;
    t = Ent_AllocRaw(e, 0x40, 0x40);
    if (t != 0) {
        switch (e->f2a) {
        case 0:
            if (NH(t, 0x36) < NH(e, 0x36))
                NW(e, 0x64) = (s32) t;
            break;
        case 1:
            if (NH(t, 0x32) > NH(e, 0x32))
                NW(e, 0x64) = (s32) t;
            break;
        case 2:
            if (NH(t, 0x36) > NH(e, 0x36))
                NW(e, 0x64) = (s32) t;
            break;
        case 3:
            if (NH(t, 0x32) < NH(e, 0x32))
                NW(e, 0x64) = (s32) t;
            break;
        }
    }
    if (e->f29 & 0x80) {
        e->f14 = 2;
        e->f17 = 0x1e;
        Obj_SetTile(e, e->f2a);
    }
}

// rom: 0x0203d188 Tiny_1C_0203d188
extern "C" void func_0203d188(S4Ent* e)
{
    if (--e->f17 == 0)
        e->f14 = 3;
}
// rom: 0x0203d1a4 func_0203d1a4 (Ent_pick_dir)
extern "C" asm void func_0203d1a4(S4Ent* e)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    mov r0, #4
    strb r0, [r4, #0x14]
    dcd REGW(0xfa011ce8, 0xfa011ce0, 0xfa011ccf) // blx Rand32
    ldr r1, [r4, #0x64]
    ldr r2, =data_020d25a8
    and r0, r0, #3
    ldrb r0, [r2, r0]
    cmp r1, #0
    strb r0, [r4, #0x17]
    bne _L203d1dc
    dcd REGW(0xfa011ce0, 0xfa011cd8, 0xfa011cc7) // blx Rand32
    b _L203d1e8
_L203d1dc:
    mov r0, r4
    bl Ent_InheritDir
    add r0, r0, #4
_L203d1e8:
    and r0, r0, #0x18
    mov r1, r0
    mov r2, r1, asr #3
    and r1, r2, #0xff
    add r1, r1, #8
    strb r0, [r4, #0x2b]
    mov r0, r4
    and r1, r1, #0xff
    strb r2, [r4, #0x2a]
    dcd REGW(0xfa0121f3, 0xfa0121eb, 0xfa0121da) // blx Obj_SetTile
    ldmia sp!, {r4, pc}
}

// rom: 0x0203d218 func_0203d218 (Ent_try_retarget)
extern "C" void func_0203d218(S4Ent* e)
{
    Obj_Commit(e);
    if (!func_0203d474(e))
        return;
    if (L_020847a0(e) == 0) {
        u8 d = Rand32() & 0x18;
        if (e->f2b == d)
            return;
        e->f2b = d;
        Obj_SetTile(e, (u8) ((u8) (e->f2a = d >> 3) + 8));
        return;
    }
    if (--e->f17 == 0)
        func_0203d440(e);
}

// rom: 0x0203d29c func_0203d29c (Ent_branch_on_target)
extern "C" void func_0203d29c(S4Ent* e)
{
    Obj_Commit(e);
    if (--e->f17 != 0)
        return;
    if (NW(e, 0x64) != 0) {
        e->f14 = 8;
        NW(e, 0xc) = 0x200;
        e->f46 = 0x14;
        Obj_SetTile(e, (u8) (e->f2a + 8));
    } else {
        e->f14 = 6;
        NW(e, 0x58) = 0;
        Obj_SetTile(e, (u8) (e->f2a + 0xc));
    }
}

// rom: 0x0203d31c func_0203d31c (Calls_fn_0203d440)
extern "C" void func_0203d31c(S4Ent* e)
{
    Obj_Commit(e);
    if (e->f29 & 0x80) {
        if (NW(e, 0x58) != 0) {
            e->f14 = 7;
            Obj_SetTile(e, e->f2a);
        } else {
            func_0203d440(e);
        }
    } else if (e->f29 != 0) {
        S4Ent* c = func_02045bd4(e, 7, 0);
        if (c != 0) {
            c->f2b = e->f2b;
            NW(c, 0x54) = (s32) e;
            e->f29 = 0;
            NW(e, 0x58) = (s32) c;
            NW(e, 0x64) = 0;
            NH(e, 0x70) = 0x3c;
        }
    }
}
// rom: 0x0203d3ac func_0203d3ac (Ent_resume_slide)
extern "C" void func_0203d3ac(S4Ent* e)
{
    if (NW(e, 0x58) != 0) {
        if (NW(e, 0x64) == 0)
            return;
        e->f14 = 8;
        NW(e, 0xc) = 0x200;
        e->f46 = 0x14;
        Obj_SetTile(e, (u8) (e->f2a + 8));
        return;
    }
    func_0203d440(e);
}

// rom: 0x0203d3fc Ent_flip_then_enter
extern "C" void func_0203d3fc(S4Ent* e)
{
    L_02085990(e);
    if (L_020847a0(e) != 0)
        return;
    NW(e, 0xc) = 0x80;
    e->f46 = 0xc;
    e->f2b ^= 0x10;
    func_0203d440(e);
}

// rom: 0x0203d440 func_0203d440 (Ent_enter_state1)
extern "C" void func_0203d440(S4Ent* e)
{
    e->f14 = 1;
    NW(e, 0x64) = 0;
    Obj_SetTile(e, (u8) ((u8) (e->f2a = e->f2b >> 3) + 4));
}
