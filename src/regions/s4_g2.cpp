// Slice 4, group 2: the entity cluster's main state dispatcher and its tick family.
#define EXTERN_C_DECL extern "C"

#include "../region.h"
#include "s4.h"

extern "C" void func_0203aa40(...);

extern "C" void GetGlobalContext(...);

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void func_0208919c(...);

extern "C" void func_02050390(...);

extern "C" void data_020d1d96(...);

extern "C" void data_020d1d93(...);

extern "C" void Msg_ShakeHp(...);

extern "C" void a5_sound(...);

extern "C" void data_020d1db4(...);

extern "C" void Thumb_020859e0(...);

extern "C" void Ent_CommitDir(...);

extern "C" void En_fxTable(...);

extern "C" void Layout_FindNext(...);

extern "C" void func_0203aa58(S4Ent* e);

extern "C" void En_flags(...);

extern "C" void data_020d1dac(...);

extern "C" void Ent_InheritDir(...);

extern "C" void L_02083c74(...);

extern "C" void func_02039ed4(S4Ent* e);

extern "C" void func_0204bd80(...);

extern "C" void Pad_Feedback_Move(...);

extern "C" void F_02076858(...);

extern "C" void Ent_RecalcBox(...);

extern "C" void Ent_Free(...);

// A second record kind, walked at +0x08 / +0x0a / +0x2e / +0x3c / +0x45.
struct S4Unit {
    u8 pad00[8];
    u8 f08;
    u8 f09;
    u8 f0a;
    u8 pad0b[0x2e - 0x0b];
    u8 f2e;
    u8 pad2f[0x3c - 0x2f];
    u8 f3c;
    u8 pad3d[0x45 - 0x3d];
    u8 f45;
};
struct S4FxSlot {
    union {
        S4Ent*       ent;
        volatile u32 word;
    };
    u8 pad04[0x90];
};
struct S4HalfAt {
    volatile u16 val;
};
// Plain views of the same fields. The header's W()/H() are volatile, which pins mwcc's
// scheduling; the setup blocks (+0x1c/+0x48 masks, the phase-enter stores) only match with
// ordinary loads and stores.
#define NW(e, off) (*(s32 *) ((u8 *) (e) + (off)))
#define NH(e, off) (*(s16 *) ((u8 *) (e) + (off)))
// The +0x1c control word as the ROM's bitfield code reads it (mwcc allocates LSB-first):
// a field read is an lsl/lsr shift pair and a write is bic plus lsl / orr-lsr, which the
// equivalent mask-and-shift C canonicalises into a single and/orr.
struct S4Ctrl {
    u32 c0 : 2;
    u32 : 4;
    u32 c6 : 2;
    u32 : 6;
    u32 c14 : 2;
    u32 c16 : 4;
    u32 c20 : 4;
    u32 : 6;
    u32 c30 : 2;
};
#define CTRL(e) (*(S4Ctrl *) ((u8 *) (e) + 0x1c))
#define HU(e, off) (*(vu16 *) ((u8 *) (e) + (off)))

typedef void (*S4Fn)(S4Ent*);
typedef u32 (*S4Raw)(S4Ent*);

// Callee names are free: every call site is a relocation and the verifier masks it, so only
// the call *shape* - which argument registers get set - has to be right.
extern "C" {
s32 s4_rand();                     // 0x0208455c  xorshift PRNG
// 0x020859e0 is the shared Obj_SetTile entry.
#define s4_act2 Thumb_020859e0
void Thumb_02084700(S4Ent* e); // 0x02084700 Thumb: reads the entity from r0
void s4_020847a0(S4Ent* e);
void s4_020847b0(S4Ent* e);
void s4_020847f8(S4Ent* e);
u8 Thumb_02084a30(S4Ent* e);
u32 Thumb_020849c8(S4Ent* e);
void Thumb_02084ab8(S4Ent* e, u32 a);
u32 s4_02084fd0(S4Ent* e, u32 a);
void s4_02085a60(S4Ent* e, u32 a);
void Thumb_02085f80(s32 a); // 0x02085f80
#define s4_02085f80 Thumb_02085f80
// Link calls to Thumb entry points through their odd-valued dsd aliases.
#define Obj_SetTile Thumb_020859e0
#define F_02084700 Thumb_02084700
#define Ent_GetExitState Thumb_02084a30
#define Ent_IsBusy Thumb_020849c8
#define Ent_BeginExit Thumb_02084ab8
s32 s4_020856cc(S4Ent* e, s32 a);
s32 s4_02083c74(S4Ent* e, s32 a, s32 b);
void s4_0208919c();
void s4_0208da4c();
s32 s4_0208de54();
void* s4_02093b5c();
u32 s4_02076858(s32 a, s32 b, s32 c);
void s4_020768d8(S4Ent* e);
void s4_02076fe0(s32 a);
void s4_020260c8(void* a, s32 b, s32 c);
void s4_02050390(S4Ent* e, s32 b, s32 c);
u32 s4_02045a8c();
u32 s4_02045eb4();
void* s4_0204bd80(s32 a);
void s4_02045c20(S4Ent* e, void* a, void* b);
u32 s4_0204fdf0(S4Ent* e, u32 a);
void s4_0203aa40(S4Ent* e);
void s4_0203a9f8(S4Ent* e);
void s4_02039e58(S4Ent* e);
void s4_0204be88(S4Ent* e);
}

extern "C" void func_02039e8c(S4Ent* e, s32 v);
extern "C" void func_02039f24(S4Ent* e);
extern "C" u32 func_0203a07c(S4Ent* e);
extern "C" void func_0203a168(S4Ent* e);
extern "C" void func_0203a1a4(S4Ent* e);
#define Ent_bump_2a func_02039e8c
#define Ent_phase_enter4 func_02039ed4
#define Ent_f2c_probe func_02039f24
#define Ent_tick74 func_0203a07c
#define Ent_phase_enter5 func_0203a168
#define Ent_owner_dispatch func_0203a1a4
extern "C" void func_0203a43c(S4Ent* e);
#define Ent_copy_parent func_0203a43c

extern "C" {

extern s8 g_s4_020d1b7c[];
extern s8 g_s4_020d1d93[];
extern s8 g_s4_020d1d96[];
extern u8 g_s4_020d1d90[];
// 0x020d1d8c is the {4, 3, 2} template the ROM copies onto the stack byte by byte.
struct S4Tri { u8 v[3]; };
extern const S4Tri g_s4_020d1d8c;
extern s8 g_s4_020d1998[];
extern u8 g_s4_0212c7c8[];
extern u8 g_s4_0212ceca[];
extern u32 En_table[];
extern u8 data_0212ceb2[];

// Byte-stride views: the ROM indexes these with a raw byte offset (`ldr rX,[base,idx]`, no
// shift), so the element type has to be u8 and the load width comes from a cast. Declaring one
// of these as u16[]/u32[] instead makes mwcc emit an lsl on the index and costs a word.
extern S4Fn g_s4_020d1a64[];
extern volatile s8 data_020d1cbc[];
#define g_s4_020d1cbc_b data_020d1cbc
extern S4Fn g_s4_020d1d58[];
// const: the ROM schedules the dispatch load above the entity stores, which mwcc only does
// when the table cannot alias them.
extern const S4Fn data_020d1da4[];
extern S4Fn data_020d1e14[];
extern u8 g_s4_020d1ccc_b[];
extern u8 g_s4_0212c58c_b[];
extern u8 g_s4_0212cee6_b[];
extern u8 g_s4_0212ced8_b[];
extern u8 g_s4_020d1dac_b[];
extern u8 g_s4_020d1cdc_b[];

extern u16 g_s4_0212c540[4];

extern u32 g_s4_020d1d40;
// +0x48 holds a callback ADDRESS, not a value loaded from these words.
extern "C" void g_s4_020d1b8c();
extern "C" void g_s4_020d1bcc();
extern "C" void g_s4_020d1cd4();
extern "C" void g_s4_020d1d9b();
extern "C" void g_s4_020d1db4();
#define g_s4_0212ceb0 En_table
extern void* g_s4_0212c7d4[];
}

#ifdef W7_S4_G2_STRAYS_ONLY
// rom: 0x02039278 Ent_seed_phase
void Ent_seed_phase(S4Ent* e)
{
    e->f2b = s4_rand() & 31;
    s32 v = s4_02045a8c();
    if (v != 255) {
        if (v != e->f2a) {
            e->f2a = v;
            s4_act2(e, v);
        }
    }
}

// rom: 0x020392b4 Ent_f78_dispatch
void Ent_f78_dispatch(S4Ent* e)
{
    switch (e->f78) {
    case 0:
        if (s4_020856cc(e, 0x20000) != 0)
            return;
        e->f43 = 0;
        e->f78 = e->f78 + 1;
        H(e, 0x7e) = 0x1e0;
        e->f3c = e->f3c | 0x80;
        e->f3f = 0x44;
        s4_act2(e, 2);
        s4_02085f80(22);
        return;
    case 1:
        s4_common_2085980(e);
        HU(e, 0x7e) = HU(e, 0x7e) - 1;
        u16 t = HU(e, 0x7e);
        if (t == 0) {
            e->f78 = e->f78 + 1;
            s4_act2(e, 3);
        } else if (t < 0x3c) {
            H(e, 0x32) = H(e, 0x32) + g_s4_020d1998[t & 3];
        }
        return;
    case 2:
        s4_common_2085980(e);
        if (!(e->f29 & 0x80))
            return;
        e->f78 = 0;
        e->f14 = 1;
        e->f17 = 1;
        e->f18 = 16;
        W(e, 0x0c) = 0x80;
        e->f2a = 0;
        e->f3f = 6;
        e->f45 = e->f7d;
        s4_act2(e, 0);
        return;
    }
}

// rom: 0x020393e8 Ent_f0b_zero_pick
void Ent_f0b_zero_pick(S4Ent* e)
{
    if (g_s4_0212c540[1] > 1)
        F_02084700(e);
    u32 v = Ent_IsBusy(e);
    if (v != 0) {
        Ent_BeginExit(e, v);
    } else {
        s32 k = Ent_GetExitState(e);
        S4Fn f = g_s4_020d1a64[k];
        f(e);
    }
}

// rom: 0x020394c4 Ent_phase_enter
void Ent_phase_enter(S4Ent* e)
{
    NW(e, 0x1c) = (NW(e, 0x1c) & ~3u) | 1;
    e->f2e = 0;
    NW(e, 0x48) = (u32) g_s4_020d1b8c;
    e->f14 = e->f14 + 1;
    e->f2b = s4_rand() & 31;
    s4_act2(e, 0);
}

// rom: 0x02039518 Ent_pick_then_3a
void Ent_pick_then_3a(S4Ent* e)
{
    s4_common_2085980(e);
    if (e->f29 & 0x80) {
        e->f2b = s4_rand() & 31;
        s4_act2(e, 0);
    } else {
        s4_020847f8(e);
    }
    H(e, 0x3a) = g_s4_020d1b7c[e->f29];
}

// rom: 0x020395cc Ent_phase_enter_copy
void Ent_phase_enter_copy(S4Ent* e)
{
    NW(e, 0x1c) = (NW(e, 0x1c) & ~3u) | 1;
    e->f2e = 2;
    NW(e, 0x48) = (u32) g_s4_020d1bcc;
    e->f7c = e->f45;
    s4_act2(e, 0);
    e->f14 = e->f14 + 1;
    W(e, 0x58) = g_s4_0212ceb0[10];
    u32 v = s4_02045eb4();
    W(e, 0x64) = v;
    e->f2b = s4_0204fdf0(e, v);
}

// rom: 0x02039704 Ent_flag80_meter
void Ent_flag80_meter(S4Ent* e)
{
    s4_common_2085980(e);
    if (!(e->f29 & 0x80))
        return;
    e->f14 = e->f14 + 1;
    NW(e, 0x10) = 0x12000;
    H(e, 0x3a) = -8;
    s4_0208da4c();
    if (s4_0208de54() == 0)
        W(e, 0x64) = ((S4FxSlot*)g_s4_0212ced8_b)[*(u8*)s4_02093b5c()].word;
    e->f2b = (u8) s4_02084fd0(e, W(e, 0x64));
    s4_act2(e, 2);
    s4_02085f80(0x31);
}

// rom: 0x02039818 Ent_f29_dispatch
void Ent_f29_dispatch(S4Ent* e)
{
    s4_common_2085980(e);
    if (e->f29 == 1) {
        e->f29 = 0;
        e->f3c = e->f3c & 0x7f;
        return;
    }
    if (e->f29 & 0x80) {
        e->f14 = e->f14 + 1;
        e->f17 = (s4_rand() & 0x70) + 30;
        W(e, 0x1c) = W(e, 0x1c) & ~3u;
    }
}

// rom: 0x0203987c Ent_tick17
void Ent_tick17(S4Ent* e)
{
    e->f17 = e->f17 - 1;
    if (e->f17 == 0) {
        e->f14 = e->f14 + 1;
        W(e, 0x1c) = (W(e, 0x1c) & ~3u) | 1;
        s4_act2(e, 5);
    }
}

// rom: 0x020398bc Ent_f29_or
void Ent_f29_or(S4Ent* e)
{
    s4_common_2085980(e);
    if (e->f29 == 1) {
        e->f29 = 0;
        e->f3c = e->f3c | 0x80;
        return;
    }
    if (e->f29 & 0x80) {
        e->f14 = 1;
        s4_act2(e, 0);
    }
}


// rom: 0x0203990c Ent_spawn_pair
asm void Ent_spawn_pair(S4Ent* e)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r7, r0
    mov r0, #3
    mov r4, #0
    bl func_0204bd80
    movs r5, r0
    beq _L2039940
    add r0, r4, #1
    strh r4, [r5, #0x3a]
    mov r0, r0, lsl #0x18
    mov r1, #0xf0
    strb r1, [r5, #0x3d]
    mov r4, r0, asr #0x18
_L2039940:
    mov r0, #3
    bl func_0204bd80
    movs r6, r0
    beq _L203996c
    add r0, r4, #1
    mov r1, #0
    mov r0, r0, lsl #0x18
    strh r1, [r6, #0x3a]
    mov r1, #0xf0
    strb r1, [r6, #0x3d]
    mov r4, r0, asr #0x18
_L203996c:
    mov r0, r7
    mov r1, r5
    mov r2, r6
    bl Pad_Feedback_Move
    cmp r4, #2
    streq r6, [r5, #0x54]
    moveq r0, #1
    streqb r0, [r5, #0xb]
    streq r5, [r6, #0x54]
    streqb r0, [r6, #0xb]
    ldr r2, [r7, #0x60]
    cmp r2, #0
    ldrneh r1, [r2, #0x62]
    movne r0, r4, lsl #0x10
    addne r0, r1, r0, lsr #16
    strneh r0, [r2, #0x62]
    mov r0, #0xf
    mov r1, #2
    mov r2, #0
    bl F_02076858
    movs r1, r0
    beq _L20399cc
    mov r0, r7
    bl Ent_RecalcBox
_L20399cc:
    mov r0, r7
    bl Ent_Free
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}
// rom: 0x020399ec Ent_f14_tick
void Ent_f14_tick(S4Ent* e)
{
    S4Fn f = g_s4_020d1d58[e->f14];
    f(e);
    u16 p = HU(e, 0x76);
    if (p == 0)
        return;
    u16 u = p - 1;
    HU(e, 0x76) = u;
    u16 t = HU(e, 0x76);
    if (t == 0) {
        s4_02039e58(e);
        return;
    }
    if (t < 0x3c && (t & 1)) {
        if (CTRL(e).c16 == CTRL(e).c20)
            CTRL(e).c16 = 0xe;
        else
            CTRL(e).c16 = CTRL(e).c20;
    }
}

// rom: 0x02039a7c Ent_f41_dispatch
void Ent_f41_dispatch(S4Ent* e)
{
    switch (e->f41 & 0x7f) {
    case 0x16:
        s4_02039e58(e);
        return;
    case 1:
    case 2:
    case 3: {
        if ((u8) (e->f2a - 4) >= 2) {
            u8 k = ((e->f3e + 4) & 0x18) >> 3;
            s4_02085a60(e, ((u16*)g_s4_020d1ccc_b)[k]);
            if (e->f14 < 5)
                Ent_bump_2a(e, 0);
            else
                Ent_bump_2a(e, 2);
        }
        return;
    }
    case 0x36:
        Ent_phase_enter4(e);
        return;
    default:
        if (e->f14 == 1) {
            NW(e, 0x10) = 0x16000;
            NH(e, 0x74) = 0x1e0;
            Ent_phase_enter5(e);
        }
        break;
    case 0:
        break;
    }
    s4_common_20849f4(e, (void*) &g_s4_020d1d40);
}

// rom: 0x02039b88 Ent_phase_enter2
void Ent_phase_enter2(S4Ent* e)
{
    NW(e, 0x1c) = (NW(e, 0x1c) & ~3u) | 1;
    e->f2e = 2;
    NW(e, 0x48) = (u32) g_s4_020d1cd4;
    e->f14 = e->f14 + 1;
    e->f17 = 1;
    e->f2a = 0;
    e->f73 = 1;
    e->f1a = 0;
    s4_act2(e, 0);
}

// rom: 0x02039c68 Ent_f0b_slots
void Ent_f0b_slots(S4Ent* e)
{
    e->f15 = 1;
    H(e, 0x5c) = 0x3100;
    S4Ent* q = ((S4FxSlot*)g_s4_0212ced8_b)[e->f0b].ent;
    e->f71 = q->f2a;
    e->f72 = 0;
    e->f2e = 0;
}

// rom: 0x02039ca8 Ent_f71_toggle
void Ent_f71_toggle(S4Ent* e)
{
    S4Ent* q = ((S4FxSlot*)g_s4_0212ced8_b)[e->f0b].ent;
    u8 cur = q->f2a;
    if ((e->f71 ^ cur) & 4) {
        // no `v` local: naming the value that is both the store destination and the call
        // argument costs the register the ROM keeps free
        e->f71 = cur;
        e->f2a = e->f2a ^ 1;
        s4_act2(e, e->f2a);
    }
}

// rom: 0x02039cf4 Ent_f72_gate
void Ent_f72_gate(S4Ent* e)
{
    e->f2e = 2;
    u8 v = e->f72;
    if (v == 0) {
        e->f72 = 1;
        S4Ent* q = ((S4FxSlot*)g_s4_0212ced8_b)[e->f0b].ent;
        H(e, 0x2c) = ((S4HalfAt*)&g_s4_020d1cdc_b[q->f2a & ~1])->val;
    }
    Ent_f2c_probe(e);
}

// rom: 0x02039d90 Ent_phase_enter3
void Ent_phase_enter3(S4Ent* e)
{
    u32 v = NW(e, 0x1c);
    v = (v & ~0xc000u) | 0x4000;
    v &= ~0xc0000000u;
    v |= 0x40000000u;
    NW(e, 0x1c) = v;
    if (s4_020856cc(e, 0x1800) != 0)
        return;
    e->f14 = 5;
    v = NW(e, 0x1c);
    v = (v & ~0xc000u) | 0x8000;
    v &= ~0xc0000000u;
    NW(e, 0x1c) = v | 0x80000000u;
    NW(e, 0x0c) = 0x200;
    e->f2b = (s4_rand() & 0x18) + 4;
    Ent_bump_2a(e, 2);
}
#endif
#ifndef W7_S4_G2_STRAYS_ONLY

// rom: 0x02039e8c func_02039e8c (Ent_bump_2a)
void Ent_bump_2a(S4Ent* e, s32 v)
{
    if (e->f2b > 0x10) {
        if (e->f2a == v)
            return;
        e->f2a = v;
        Obj_SetTile(e, e->f2a);
    } else {
        s32 n = v + 1;
        if (e->f2a == n)
            return;
        e->f2a = n;
        Obj_SetTile(e, e->f2a);
    }
}

// rom: 0x02039ed4 func_02039ed4 (Ent_phase_enter4)
void Ent_phase_enter4(S4Ent* e)
{
    e->f14 = 4;
    e->f3d = 0xfc;
    e->f70 = 1;
    e->f3f = 0x11;
    NW(e, 0x10) = 0x20000;
    NH(e, 0x5c) = 0x21ff;
    NH(e, 0x76) = 0xf0;
    Ent_bump_2a(e, 2);
    s4_02085f80(0x2a);
}

// rom: 0x02039f24 func_02039f24 (Ent_f2c_probe)
void Ent_f2c_probe(S4Ent* e)
{
    s32 a, b;
    u16 m;
    if (e->f70 != 0)
        return;
    m = NH(e, 0x2c);
    if (m & 0xe) {
        a = ((s32 (*)(S4Ent*, s32, s32)) L_02083c74)(e, 2, -6);
        b = ((s32 (*)(S4Ent*, s32, s32)) L_02083c74)(e, -2, -6);
        if (a == 0x10e || b == 0x10e) {
            Ent_phase_enter4(e);
            return;
        }
    } else if (m & 0xe0) {
        a = ((s32 (*)(S4Ent*, s32, s32)) L_02083c74)(e, 2, 6);
        b = ((s32 (*)(S4Ent*, s32, s32)) L_02083c74)(e, -2, 6);
        if (a == 0x10e || b == 0x10e) {
            Ent_phase_enter4(e);
            return;
        }
    }
    m = NH(e, 0x2c);
    if (m & 0xe000) {
        a = ((s32 (*)(S4Ent*, s32, s32)) L_02083c74)(e, 8, 2);
        b = ((s32 (*)(S4Ent*, s32, s32)) L_02083c74)(e, 8, -2);
        if (a == 0x10e || b == 0x10e)
            Ent_phase_enter4(e);
    } else if (m & 0xe00) {
        a = ((s32 (*)(S4Ent*, s32, s32)) L_02083c74)(e, -8, 2);
        b = ((s32 (*)(S4Ent*, s32, s32)) L_02083c74)(e, -8, -2);
        if (a == 0x10e || b == 0x10e)
            Ent_phase_enter4(e);
    }
}

// rom: 0x0203a07c func_0203a07c (Ent_tick74)
u32 Ent_tick74(S4Ent* e)
{
    HU(e, 0x74) = HU(e, 0x74) - 1;
    u16 t = HU(e, 0x74);
    if (t == 0) {
        if (e->f14 == 2 && data_0212ceb2[e->f0b * 0x94])
            HU(e, 0x74) = 4;
        else {
            u32 one = 1;
            e->f14 = one;
            e->f17 = one;
            e->f1a = 0;
            e->f3d = 0xfc;
            e->f46 = 0x0c;
            e->f3f = 0x10;
            H(e, 0x5c) = 0x3200 - one;
            Ent_bump_2a(e, 0);
            e->f2e = 2;
            return 0;
        }
    } else {
        if (t == 0x3c)
            e->f1a = 2;
        u16 v = HU(e, 0x74);
        if (v < 0x3c && (v & 1))
            H(e, 0x32) = H(e, 0x32) + g_s4_020d1cbc_b[(v & 6) >> 1];
    }
    return 1;
}

// rom: 0x0203a168 func_0203a168 (Ent_phase_enter5)
void Ent_phase_enter5(S4Ent* e)
{
    e->f14 = 3;
    e->f46 = 3;
    e->f3f = 0x47;
    H(e, 0x5c) = 0x31ff;
    Ent_bump_2a(e, 4);
    e->f2e = 2;
}

// rom: 0x0203a1a4 func_0203a1a4 (Ent_owner_dispatch)
void Ent_owner_dispatch(S4Ent* e)
{
    u32 b;
    if (e->f0b == 0) {
        F_02084700(e);
        b = Ent_IsBusy(e);
        if (b != 0) {
            if (e->f14 == 4)
                func_0203aa58(e);
            Ent_BeginExit(e, b);
        } else {
            data_020d1e14[Ent_GetExitState(e)](e);
        }
    } else {
        Ent_copy_parent(e);
    }
}
#endif

#ifdef W7_S4_G2_STRAYS_ONLY
// rom: 0x0203a238 Ent_f3f_dispatch
asm void Ent_f3f_dispatch(S4Ent* e)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    mov r4, r0
    ldrb r1, [r4, #0x3f]
    cmp r1, #0x14
    bne _L203a330
    ldrb r1, [r4, #0x7d]
    ldr r3, [r4, #0x1c]
    ldrh r2, [r4, #0x7e]
    bic r3, r3, #0xf00000
    mov r1, r1, lsl #0x1c
    orr r1, r3, r1, lsr #8
    mov r3, r1, lsl #8
    mov r8, r3, lsr #0x1c
    and r3, r2, #0xff00
    bic sb, r1, #0xf0000
    mov r1, r8, lsl #0x1c
    orr r1, sb, r1, lsr #12
    ldr ip, =data_020d1db4
    mov r6, #0x2c
    ldrb r5, [r4, #0x3c]
    mov r7, r3, asr #8
    bic r8, r1, #0xc0
    mov r1, r7, lsl #0x1e
    orr r7, r8, r1, lsr #24
    and r3, r5, #0x7f
    ldrb lr, [r4, #0x14]
    mov r1, #2
    str ip, [r4, #0x48]
    add r5, lr, #1
    mov lr, #0x13
    strb lr, [r4, #0x3f]
    strb r3, [r4, #0x3c]
    strb r2, [r4, #0x20]
    str r7, [r4, #0x1c]
    strb r6, [r4, #0x1b]
    strb r5, [r4, #0x14]
    bl Obj_SetTile
    ldr r2, [r4, #0x54]
    mov r1, #5
    ldr r0, [r2, #0x1c]
    bic r0, r0, #3
    orr r0, r0, #1
    str r0, [r2, #0x1c]
    ldr r0, [r4, #0x54]
    bl Obj_SetTile
    mov r0, r4
    bl Ent_CommitDir
    ldr r1, [r4, #0x4c]
    ldrb r0, [r1, #8]
    cmp r0, #8
    cmpne r0, #1
    bne _L203a324
    ldrb r2, [r1, #0xa]
    mov r0, #0x94
    ldr r1, =En_fxTable
    smulbb r0, r2, r0
    ldr r0, [r1, r0]
    str r0, [r4, #0x58]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L203a324:
    bl Layout_FindNext
    str r0, [r4, #0x58]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
_L203a330:
    ldrb r1, [r4, #0x14]
    cmp r1, #4
    bne _L203a340
    bl func_0203aa58
_L203a340:
    ldr r1, [r4, #0x4c]
    ldrb r0, [r1, #8]
    cmp r0, #1
    bne _L203a3e4
    ldrb r2, [r1, #0xa]
    mov r0, #0x94
    ldr r1, =En_flags
    smulbb r0, r2, r0
    ldrh r0, [r1, r0]
    tst r0, #2
    bne _L203a3e0
    ldrb r0, [r4, #0x14]
    cmp r0, #2
    bne _L203a390
    mov r0, r4
    mov r1, #0
    bl Obj_SetTile
    ldr r0, [r4, #0x54]
    mov r1, #3
    bl Obj_SetTile
_L203a390:
    ldr ip, [r4, #0x4c]
    ldr r3, =data_020d1dac
    str ip, [r4, #0x58]
    ldrb r0, [ip, #0x3c]
    mov r2, #4
    mov r1, #0
    and r0, r0, #0x7f
    strb r0, [ip, #0x3c]
    ldr lr, [r4, #0x58]
    mov r0, #0x2d
    ldrb ip, [lr, #0x2e]
    strb ip, [r4, #0x78]
    ldrb ip, [lr, #0xa]
    mov ip, ip, lsl #1
    ldrh r3, [r3, ip]
    strb r2, [r4, #0x14]
    strb r1, [r4, #0x18]
    strh r3, [r4, #0x5c]
    strb r0, [r4, #0x7c]
    b _L203a40c
_L203a3e0:
    b _L203a404
_L203a3e4:
    cmp r0, #8
    bne _L203a404
    ldrb r2, [r1, #0xa]
    mov r0, #0x94
    ldr r1, =En_fxTable
    smulbb r0, r2, r0
    ldr r0, [r1, r0]
    b _L203a408
_L203a404:
    bl Layout_FindNext
_L203a408:
    str r0, [r4, #0x58]
_L203a40c:
    ldr r1, [r4, #0x58]
    mov r0, r4
    bl Ent_InheritDir
    strb r0, [r4, #0x2b]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}

// rom: 0x0203a43c func_0203a43c (Ent_copy_parent)
void Ent_copy_parent(S4Ent* e)
{
    S4Ent* p = PARENT(e);
    H(e, 0x32) = H(p, 0x32);
    H(e, 0x36) = H(p, 0x36) + 1;
    H(e, 0x3a) = H(p, 0x3a) - 1;
    CTRL(e).c30 = CTRL(p).c30;
    CTRL(e).c14 = CTRL(p).c14;
    data_020d1da4[e->f14](e);
}

// rom: 0x0203a4b0 Ent_adopt
void Ent_adopt(S4Ent* e)
{
    S4Ent* n = (S4Ent*) s4_0204bd80(9);
    if (n == 0)
        return;
    W(e, 0x54) = (u32) n;
    W(n, 0x54) = (u32) e;
    n->f0a = e->f0a;
    n->f0b = 1;
    u8 old = CTRL(e).c16;
    CTRL(e).c20 = g_s4_020d1d90[e->f0a];
    e->f7d = old;
    CTRL(e).c16 = CTRL(e).c20;
    if (g_s4_0212c7c8[0x8e] == 2) {
        S4Tri t = g_s4_020d1d8c;
        CTRL(e).c20 = t.v[e->f0a];
        CTRL(e).c16 = CTRL(e).c20;
    }
    CTRL(e).c0 = 1;
    e->f2e = 2;
    e->f3c = e->f3c | 0x80;
    NW(e, 0x48) = (u32) g_s4_020d1d9b;
    NH(e, 0x7e) = e->f20 | (CTRL(e).c6 << 8);
    e->f20 = 0x28;
    CTRL(e).c6 = 3;
    e->f14 = e->f14 + 1;
    e->f17 = 0x78;
    s4_act2(e, 0);
}

// rom: 0x0203a64c Ent_f29_meter
void Ent_f29_meter(S4Ent* e)
{
    s4_0203aa40(e);
    u8 f = e->f29;
    if (f & 0x80) {
        e->f14 = e->f14 + 1;
        e->f17 = 8;
        e->f2a = 0;
        e->f2b = s4_02084fd0(e, W(e, 0x58));
        e->f2a = e->f2b >> 4;
        s4_act2(e, e->f2a);
        s4_act2(PARENT(e), (u8) (e->f2a + 3));
        return;
    }
    if (f == 1) {
        e->f29 = 0;
        e->f3c = e->f3c | 0x80;
    }
}

// rom: 0x0203a6dc Ent_tick17_pick
void Ent_tick17_pick(S4Ent* e)
{
    e->f17 = e->f17 - 1;
    if (e->f17 == 0) {
        e->f17 = 8;
        s4_0208da4c();
        if (s4_0208de54() == 0)
            W(e, 0x58) = ((S4FxSlot*)g_s4_0212ced8_b)[*(u8*)s4_02093b5c()].word;
        e->f2b = (u8) s4_02084fd0(e, W(e, 0x58));
        s4_0203a9f8(e);
    }
    s4_020847a0(e);
    s4_0203aa40(e);
}

// rom: 0x0203a75c Ent_f18_walk
asm void Ent_f18_walk(S4Ent* e)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r7, r0
    bl func_0203aa40
    mov r0, r7
    bl func_0203aa40
    ldr r1, [r7, #0x58]
    ldr r0, =REGW(0x212c58c, 0x212c56c, 0x212c64c)
    ldrb r1, [r1, #0xa]
    mov r1, r1, lsl #1
    ldrh r0, [r0, r1]
    cmp r0, #0
    ldrneb r0, [r7, #0x18]
    addne r0, r0, #1
    strneb r0, [r7, #0x18]
    bl GetGlobalContext
    ldr r6, [r7, #0x58]
    ldr r4, =REGW(0x212c7d4, 0x212c7b4, 0x212c894)
    ldrb r1, [r6, #0xa]
    ldr r5, [r4, r1, lsl #2]
    bl _Z11Game_IsBusyv
    cmp r0, #0
    cmpeq r5, #0
    bne _L203a7e4
    ldr r0, [r7, #0x58]
    ldrb r0, [r0, #0xa]
    eor r0, r0, #1
    and r3, r0, #0xff
    ldr r2, [r4, r3, lsl #2]
    cmp r2, #0
    movne r0, #0x94
    mulne r1, r3, r0
    ldrne r0, =En_fxTable
    movne r5, r2
    ldrne r6, [r0, r1]
_L203a7e4:
    ldrb r0, [r7, #0x18]
    cmp r0, #0x37
    bhi _L203a804
    cmp r5, #0
    ldrne r0, [r7, #0x58]
    ldrneb r1, [r0, #0x45]
    cmpne r1, #0
    bne _L203a810
_L203a804:
    mov r0, r7
    bl func_0203aa58
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
_L203a810:
    bl func_0208919c
    ldr r1, [r7, #0x58]
    mov r0, #0x94
    ldrb r2, [r1, #0xa]
    ldr ip, =REGW(0x212ceca, 0x212ceaa, 0x212cf8a)
    mov r4, #0
    smulbb r5, r2, r0
    ldrb r3, [ip, r5]
    mov r0, r7
    mov r2, r4
    orr r3, r3, #0x80
    strb r3, [ip, r5]
    mov r3, #1
    bl func_02050390
    ldrb r2, [r7, #0x29]
    ldr r1, =data_020d1d96
    ldr r0, [r7, #0x58]
    and r2, r2, #7
    ldrsb r1, [r1, r2]
    strh r1, [r0, #0x3a]
    ldr r0, [r7, #0x58]
    strb r4, [r0, #0x2e]
    ldrb r0, [r7, #0x7c]
    sub r0, r0, #1
    strb r0, [r7, #0x7c]
    tst r0, #0xff
    ldmnefd sp!, {r3, r4, r5, r6, r7, pc}
    ldrb r1, [r7, #0xa]
    ldr r0, =data_020d1d93
    mov r2, #0x2d
    ldrsb r1, [r0, r1]
    mov r0, r6
    strb r2, [r7, #0x7c]
    bl Msg_ShakeHp
    mov r0, #0x95
    bl a5_sound
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}
#endif