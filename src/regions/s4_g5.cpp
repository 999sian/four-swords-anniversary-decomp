// Slice 4, group 5: the mid-block members of the entity cluster (0x0203d474-0x0203e950).
#define EXTERN_C_DECL extern "C"

#include "s4.h"
#include "../region.h"

extern "C" long long func_0200db54(...);
extern "C" void data_020d2b3c(...);
extern "C" s32 _Z13Obj_chooseDirP3Obj(...);

extern "C" void data_020d25ac(...);
extern "C" void Thumb_02084a7c(...);
extern "C" void data_020d2844(...);
extern "C" void data_020d27fc(...);
extern "C" void data_020d2968(...);
extern "C" void data_020d2944(...);
extern "C" void Thumb_020849f4(...);
extern "C" void func_02045ac0(...);
extern "C" void data_020d294c(...);
extern "C" void En_fxTable(...);
extern "C" void Ent_Free(...);
extern "C" void data_020d293c(...);
extern "C" void g_0212c7c8(...);
extern "C" void data_020d299c(...);
extern "C" void data_020d2a38(...);
extern "C" void data_020d29d4(...);
extern "C" u8 data_020d2982[];
extern "C" void Thumb_020859e0(...);
extern "C" void data_020d2a90(...);
extern "C" void data_020d2b54(...);

extern "C" void L_020847c8(...);
extern "C" S4Ent* Func_0204bcc8(...);

extern "C" u32 Ent_AllocRaw(...);
extern "C" void L_02084a7c(...);
typedef void (*S4Fn)(S4Ent*);
extern "C" s32 L_02084ae8(...);
extern "C" void L_020847b0(...);
extern "C" void L_02085990(...);
extern "C" void L_020847f8(...);
extern "C" void L_0208ae30(...);
extern "C" void F_02084700(...);
extern "C" s32 Ent_GetExitState(...);
extern "C" void L_02084788(...);
extern "C" void L_02085a60(...);
extern "C" void L_02084a20(...);
extern "C" s32 L_02084fd0(...);
extern "C" void L_02089524(...);
extern "C" void data_020d27c8(...);
extern "C" S4Ent* func_0204bd00(...);
extern "C" void data_020d298a(...);
extern "C" void* func_0204bd80(...);

extern "C" void data_020d2810(...);
extern "C" void L_020847a0(...);
extern "C" void data_020d27f2(...);
extern "C" s32 L_020856cc(...);
extern "C" s32 func_02086044(...);
extern "C" void data_020d27e9(...);
extern "C" void func_0204c178(...);
extern "C" void data_020d1b8c(...);
extern "C" s32 Ent_InheritDir(...);
extern "C" void data_020d29e8(...);
extern "C" const u16 data_020d2986[];
extern "C" s32 L_02084ac8(...);
extern "C" void func_02045b74(...);
extern "C" void func_02050390(...);
extern "C" void data_020d2a88(...);

extern "C" void L_020849f4(...);
extern "C" void Obj_SetTile(...);
extern "C" void Obj_Commit(...);
extern "C" void data_020d27e0(...);
extern "C" void Ent_PlaySfx(...);
extern "C" void data_020d27b4(...);
extern "C" void func_0203e038(S4Ent* e);
extern "C" void data_020d2958(...);
extern "C" u32 Rand32(...);
extern "C" void func_0203e720(S4Ent* e, s32 a);
extern "C" void func_0203e784(S4Ent* e);
extern "C" const s8 data_020d2992[];

EXTERN_C_DECL void data_020d2980(...);
EXTERN_C_DECL void* F_02076858(...);



extern "C" void Ent_RecalcBox(S4Ent* e, S4Ent* c);

// Callee signatures do not have to be right: calls are relocations and the verifier masks
// them, so only the argument registers that actually get materialised matter.
extern "C" s32 g5_2084ac8(S4Ent* e, s32 a);
extern "C" u32 g5_2084f98(S4Ent* e, s32 a, s32 b);
extern "C" s32 g5_208455c();
extern "C" void g5_2085980(S4Ent* e);
extern "C" void g5_20859e0(S4Ent* e, s32 a, s32 b);
extern "C" void g5_20859e02(S4Ent* e, s32 a);
extern "C" s32 g5_20847f8(S4Ent* e);
extern "C" s32 g5_20856cc(S4Ent* e, s32 a);
extern "C" s32 g5_204fdf0_pair(S4Ent* e, u32 a);
extern "C" long long g5_200db54(s32 a, s32 b);   // 0x0200db54: 32.32 fixed point, the caller reads r1


// defined below in this TU; the ROM reaches them by bl, so a forward decl keeps
// one symbol per address (two names for one function invites a gap-filler collision at link)
void Ent_f70_jitter(S4Ent* e);
void Ent_free_child15(S4Ent* e);

// literal-pool targets
extern u8  g5_020d25ac[];    // 0x020d25ac  u8 table
extern u32 g5_020d27e9[];    // 0x020d27e9  word
extern s8  g5_020d293c[];    // 0x020d293c  s8 table
extern u8  g5_0212c7c8[];    // 0x0212c7c8  u8 table
extern u32 g5_0212ced8[];    // 0x0212ced8  word table

#define UH(e, off) (*(vu16 *) ((u8 *) (e) + (off)))
extern u8 data_0212ceb2[];
#define NW(e, off) (*(s32 *) ((u8 *) (e) + (off)))
#define NPARENT(e) (*(S4Ent **) ((u8 *) (e) + 0x54))

// forward declarations for asm bodies that call ahead
s32 Ent_timer_tick(S4Ent* e);
extern "C" void func_0203dcc8(void* self);
void Ent_xor_parent_id(S4Ent* e);
void Ent_push_anim_to_parent(S4Ent* e);
void Ent_clear_ctrl_flags(S4Ent* e);

// rom: 0x0203d474 Ent_phase_tick_pick
//   s32 Ent_phase_tick_pick(S4Ent* e)
//   {
//       u16 p = H(e, 0x70);
//       if (p == 0) {
//           if ((e->f2b | 0x80) == g5_2084ac8(e, 12)) {
//               u32 v = g5_2084f98(e, 0x38, 0x38);
//               if (v != 0) {
//                   W(e, 0x64) = v;
//                   e->f17 = 30;
//               } else {
//                   W(e, 0x64) = 0;
//                   e->f17 = 16;
//               }
//               e->f14 = 5;
//               g5_20859e0(e, g5_020d25ac[e->f2a], 5);
//               return 0;
//           }
//           goto one;
//       }
//       H(e, 0x70) = p - 1;
//   one:
//       return 1;
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
s32 Ent_phase_tick_pick(S4Ent* e)
{
    u16 p = UH(e, 0x70);
    if (p == 0) {
        if ((e->f2b | 0x80) == L_02084ac8(e, 12)) {
            u32 v = Ent_AllocRaw(e, 0x38, 0x38);
            if (v != 0) {
                W(e, 0x64) = v;
                e->f17 = 30;
            } else {
                W(e, 0x64) = 0;
                e->f17 = 16;
            }
            e->f14 = 5;
            Obj_SetTile(e, ((u8*)data_020d25ac)[e->f2a], 5);
            return 0;
        }
        goto one;
    }
    UH(e, 0x70) = p - 1;
one:
    return 1;
}

// rom: 0x0203d508 func_0203d508
extern "C" void func_0203d508(S4Ent* e)
{
    Thumb_02084a7c(e, data_020d2810);
}

// rom: 0x0203d51c func_0203d51c
extern "C" void func_0203d51c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d2844)[((unsigned char*)self)[20]](self); }

// rom: 0x0203d538 Ent_f41_f3f_dispatch
void Ent_f41_f3f_dispatch(S4Ent* e)
{
    u8 a = e->f41;
    if (a != 0x93) {
        u8 b = e->f3f;
        if (b == 0x25 && a >= 0x84) {
            e->f14 = 4;
            NW(e, 0x10) = 0x10000;
            e->f3f = 0x26;
            e->f46 = 4;
            NW(e, 0x48) = (s32)data_020d27e9;
            e->f2a = 1;
            Obj_SetTile(e, 1);
            Ent_PlaySfx(0x238);
        } else if (b == 0x26 && a != 0x80) {
            e->f3d = 0xfa;
            e->f42 = 0x20;
            Ent_PlaySfx(0x60);
        } else if (b == 7 && a >= 0x84) {
            Ent_PlaySfx(4);
        }
    }
    L_020849f4(e, data_020d2810);
}

// rom: 0x0203d5f0 func_0203d5f0
extern "C" void func_0203d5f0(S4Ent* e)
{
    L_02084788(e);
    if (e->f3f == 0x26) {
        e->f2b = e->f3e;
        L_02085a60(e, *(u16*)&e->f2c);
        e->f3e = e->f2b;
    }
}

// rom: 0x0203d628 Ent_init_move_state
void Ent_init_move_state(S4Ent* e)
{
    e->f14 = 1;
    e->f17 = 1;
    NW(e, 0x1c) = (NW(e, 0x1c) & ~3) | 1;
    e->f2e = 5;
    NW(e, 0x48) = (s32)data_020d27e0;
    e->f1a = 0;
    e->f3c |= 0x10;
    e->f2a = 0;
    Obj_SetTile(e, 0);
}

// rom: 0x0203d67c Ent_target_pick_loop
void Ent_target_pick_loop(S4Ent* e)
{
    if (L_020856cc(e, 0x1800) != 0)
        return;
    u32 v = Ent_AllocRaw(e, 0x38, 0x38);
    if (v != 0) {
        if (NW(e, 0x64) != 0)
            NW(e, 0x58) = NW(e, 0x64);
        e->f72 = 1;
        e->f73 = 4;
        if (v == NW(e, 0x64))
            NW(e, 0x58) = 0;
        NW(e, 0x64) = v;
    } else if (e->f73 != 0) {
        if (--e->f73 == 0) {
            NW(e, 0x64) = 0;
            NW(e, 0x58) = 0;
            e->f72 = 0;
            e->f17 = 1;
        }
    }
    if (e->f72 != 0) {
        e->f2b = (Ent_InheritDir(NW(e, 0x64), e) + 4) & 0x1f;
        if (NW(e, 0x58) != 0)
            e->f2b = ((s32)(e->f2b + Ent_InheritDir(NW(e, 0x58), e) - 4) / 2) & 0x1f;
    } else if (--e->f17 == 0) {
        e->f17 = 30;
        e->f2b = (Rand32() & 0x18) + 4;
    }
    L_020847a0(e);
    Obj_Commit(e);
}

// rom: 0x0203d7a8 func_0203d7a8
extern "C" void func_0203d7a8(S4Ent* e)
{
    ((S4Fn*)data_020d27fc)[e->f15](e);
    if (e->f15 < 2)
        Ent_timer_tick(e);
}

// rom: 0x0203d7dc Ent_reset_anim
//   void Ent_reset_anim(S4Ent* e)
//   {
//       e->f15 = 1;
//       e->f17 = 4;
//       e->f3c &= 0x7f;
//       e->f2a = 6;
//       g5_20859e0(e, 6, e->f3c);
//       e->f2e = 0;
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Ent_reset_anim(S4Ent* e)
{
    e->f15 = 1;
    e->f17 = 4;
    e->f3c &= 0x7f;
    e->f2a = 6;
    Obj_SetTile(e, 6, e->f3c);
    e->f2e = 0;
}

// rom: 0x0203d818 Act_0203d818
// A bare `bx lr`; an unused parameter emits no code, so the nullary declaration is a choice.
void Act_0203d818(void) { }

// rom: 0x0203d81c Ent_f2b_ff_respawn
void Ent_f2b_ff_respawn(S4Ent* e)
{
    e->f2e = 5;
    if (e->f2b == 0xff)
        return;
    if (--e->f17 != 0)
        return;
    e->f1a = 0;
    e->f14 = 3;
    NW(e, 0x0c) = 0x180;
    NW(e, 0x10) = 0;
    e->f3c |= 0x80;
    e->f3f = 7;
    e->f46 = 12;
    e->f3d = 0xf8;
    NW(e, 0x48) = (s32)data_020d27f2;
    e->f70 = 0;
    e->f2a = 8;
    Obj_SetTile(e, 8);
}

// rom: 0x0203d8a8 Ent_set_anim5
//   void Ent_set_anim5(S4Ent* e)
//   {
//       e->f14 = 6;
//       e->f1a = 0;
//       e->f3c |= 0x80;
//       W(e, 0x48) = (u32)g5_020d27e9;
//       e->f2a = 5;
//       g5_20859e0(e, 5, (s32)g5_020d27e9);
//       e->f2e = 5;
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Ent_set_anim5(S4Ent* e)
{
    e->f14 = 6;
    e->f1a = 0;
    e->f3c |= 0x80;
    W(e, 0x48) = (s32)data_020d27e9;
    e->f2a = 5;
    Obj_SetTile(e, 5, data_020d27e9);
    e->f2e = 5;
}

// rom: 0x0203d8f0 Ent_mask_then_restart
void Ent_mask_then_restart(S4Ent* e)
{
    L_020847c8(e);
    Obj_Commit(e);
    if (*(u16*)&e->f2c & ((u16*)data_020d27c8)[e->f2b >> 3]) {
        e->f70 = 1;
        e->f3f = 0x26;
        e->f46 = 4;
        e->f2a = 5;
        Obj_SetTile(e, 5);
    }
    if (e->f70 == 0)
        NW(e, 0x38) += 0x4000;
    else
        L_020856cc(e, 0x1800);
    if (H(e, 0x3a) == 0) {
        e->f14 = 1;
        e->f17 = 1;
        NW(e, 0x0c) = 0x100;
        e->f3f = 0x25;
        e->f46 = 12;
        NW(e, 0x48) = (s32)data_020d27e0;
        e->f2a = 0;
        Obj_SetTile(e, 0);
    }
}

// rom: 0x0203d9c4 Ent_restart_anim2
//   void Ent_restart_anim2(S4Ent* e)
//   {
//       g5_2085980(e);
//       if (e->f2a != 2) {
//           H(e, 0x3a) = -4;
//           e->f2a = 2;
//           g5_20859e0(e, 2, -4);
//       }
//       g5_20856cc(e, 0x1800);
//       if ((s32)W(e, 0x10) < 0) {
//           e->f14 = 5;
//           e->f2a = 3;
//           g5_20859e0(e, 3, 5);
//       }
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Ent_restart_anim2(S4Ent* e)
{
    Obj_Commit(e);
    if (e->f2a != 2) {
        H(e, 0x3a) = -4;
        e->f2a = 2;
        Obj_SetTile(e, 2, -4);
    }
    L_020856cc(e, 0x1800);
    if (W(e, 0x10) < 0) {
        e->f14 = 5;
        e->f2a = 3;
        Obj_SetTile(e, 3, 5);
    }
}

// rom: 0x0203da28 Ent_pick_action4
void Ent_pick_action4(S4Ent* e)
{
    switch (func_02086044(e, 0x1800)) {
    case 0:
        e->f14 = 6;
        H(e, 0x70) = 600;
        e->f2a = 5;
        Obj_SetTile(e, 5);
        Ent_PlaySfx(0x31);
        break;
    case 1:
        e->f2a = 4;
        Obj_SetTile(e, 4);
        Ent_PlaySfx(0x31);
        break;
    }
    if (e->f2a == 4 && W(e, 0x10) < 0) {
        e->f2a = 3;
        Obj_SetTile(e, 3);
    }
}

// rom: 0x0203daac func_0203daac
extern "C" void func_0203daac(S4Ent* e)
{
    Obj_Commit(e);
    if (Ent_timer_tick(e))
        L_02089524(e);
}

// rom: 0x0203dad4 Ent_f29_bit7_start
//   void Ent_f29_bit7_start(S4Ent* e)
//   {
//       g5_2085980(e);
//       if (e->f29 & 0x80) {
//           e->f14 = 1;
//           e->f17 = 1;
//           e->f2a = 0;
//           g5_20859e0(e, 0, 1);
//       }
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Ent_f29_bit7_start(S4Ent* e)
{
    Obj_Commit(e);
    if (e->f29 & 0x80) {
        e->f14 = 1;
        e->f17 = 1;
        e->f2a = 0;
        Obj_SetTile(e, 0);
    }
}

// rom: 0x0203db0c Ent_timer_tick
s32 Ent_timer_tick(S4Ent* e)
{
    UH(e, 0x70) = UH(e, 0x70) - 1;
    u16 t = UH(e, 0x70);
    if (t == 0) {
        if (e->f14 == 2 && data_0212ceb2[e->f0b * 0x94])
            UH(e, 0x70) = 4;
        else {
            e->f14 = 7;
            e->f1a = 0;
            e->f3c |= 0x80;
            e->f3f = 0x25;
            e->f46 = 12;
            NW(e, 0x48) = (s32)data_020d27e9;
            e->f2a = 7;
            Obj_SetTile(e, 7);
            e->f2e = 5;
            return 0;
        }
    } else {
        u16 v = UH(e, 0x70);
        if (t == 0x3c)
            e->f1a = 2;
        if ((v < 0x3c) & (v & 1))
            H(e, 0x32) = H(e, 0x32) + *(volatile s8*) ((u8*)data_020d27b4 + ((v & 6) >> 1));
    }
    return 1;
}

// rom: 0x0203dc04 func_0203dc04
extern "C" void func_0203dc04(S4Ent* e)
{
    if (e->f0a != 0) {
        F_02084700(e);
        ((S4Fn*)data_020d2968)[Ent_GetExitState(e)](e);
        L_0208ae30(e);
        W(e, 0x1c) = (((W(e, 0x1c) & ~0xc0000000) | 0x40000000) & ~0xc000) | 0x4000;
    } else {
        func_0203dcc8(e);
    }
}

// rom: 0x0203dc68 func_0203dc68
extern "C" void func_0203dc68(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d2944)[((unsigned char*)self)[20]](self); }

// rom: 0x0203dc84 func_0203dc84
extern "C" void func_0203dc84(S4Ent* e)
{
    Thumb_020849f4(e, data_020d2968);
}

// rom: 0x0203dc98 func_0203dc98
extern "C" void func_0203dc98(S4Ent* e)
{
    Ent_xor_parent_id(e);
    func_02045ac0(e);
}

// rom: 0x0203dcb0 func_0203dcb0
extern "C" void func_0203dcb0(S4Ent* e)
{
    Ent_xor_parent_id(e);
    L_02084a20(e);
}

// rom: 0x0203dcc8 func_0203dcc8
extern "C" void func_0203dcc8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d294c)[((unsigned char*)self)[20]](self); }

// rom: 0x0203dce4 Ent_spawn_four_children
void Ent_spawn_four_children(S4Ent* e)
{
    S4Ent* a = Func_0204bcc8();
    if (a == 0) return;
    S4Ent* b = func_0204bd00();
    if (b == 0) return;
    S4Ent* c = func_0204bd00();
    if (c == 0) return;
    S4Ent* d = func_0204bd00();
    if (d == 0) return;
    e->f0b = 15;
    UH(e, 0x50) |= 0xc000;
    NW(e, 0x48) = (s32)data_020d1b8c;
    a->f08 = 3; b->f08 = 3; c->f08 = 3; d->f08 = 3;
    a->f09 = 0x18; b->f09 = 0x18; c->f09 = 0x18; d->f09 = 0x18;
    a->f0a = 1; b->f0a = 1; c->f0a = 1; d->f0a = 1;
    a->f0b = 0; b->f0b = 1; c->f0b = 2; d->f0b = 3;
    NW(a, 0x54) = (s32)e; NW(b, 0x54) = (s32)e; NW(c, 0x54) = (s32)e; NW(d, 0x54) = (s32)e;
    func_02045b74(e, a);
    func_02045b74(e, b);
    func_02045b74(e, c);
    func_02045b74(e, d);
    func_0204c178(4, a);
    func_0204c178(4, b);
    func_0204c178(4, c);
    func_0204c178(4, d);
    func_0203e038(e);
}

// rom: 0x0203de10 Ent_alloc_slot50
//   void Ent_alloc_slot50(S4Ent* e)
//   {
//       u32 v = g5_2084f98(e, 0x50, 0x40);
//       W(e, 0x58) = v;
//       e->f17--;
//       if (e->f17 == 0 || v != 0) {
//           if (W(e, 0x58) == 0)
//               W(e, 0x58) = *(u32 *)((u8 *)g5_0212ced8 + (s32)(g5_200db54(g5_208455c(), g5_0212c7c8[0]) >> 32) * 0x94);
//           e->f14 = 2;
//           e->f17 = 15;
//           e->f18 = 0x3c;
//           e->f2b = g5_204fdf0_pair(e, W(e, 0x58));
//       }
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Ent_alloc_slot50(S4Ent* e)
{
    u32 v = Ent_AllocRaw(e, 0x50, 0x40);
    W(e, 0x58) = v;
    e->f17--;
    if (e->f17 == 0 || v != 0) {
        if (W(e, 0x58) == 0)
            W(e, 0x58) = *(s32*)((u8*)En_fxTable + (s32)(func_0200db54(Rand32(), *(u8*)g_0212c7c8) >> 32) * 0x94);
        e->f14 = 2;
        e->f17 = 15;
        e->f18 = 0x3c;
        e->f2b = Ent_InheritDir(e, W(e, 0x58));
    }
}

// rom: 0x0203dea8 func_0203dea8
extern "C" void func_0203dea8(S4Ent* e)
{
    if (--e->f18 != 0) {
        if (e->f0b != 0) {
            if (--e->f17 == 0) {
                e->f17 = 15;
                e->f2b = L_02084fd0(e, W(e, 0x58));
            }
            L_020847f8(e);
        } else {
            Ent_Free(e);
        }
    } else {
        func_0203e038(e);
    }
}

// rom: 0x0203df14 Ent_reset_ctrl_state
void Ent_reset_ctrl_state(S4Ent* e)
{
    NW(e, 0x1c) = (NW(e, 0x1c) & ~3) | 1;
    e->f2e = 0;
    NW(e, 0x48) = (s32)data_020d1b8c;
    e->f14 = 1;
    Ent_f70_jitter(e);
    Obj_SetTile(e, 0);
}

// rom: 0x0203df5c Ent_f29_branch_restart
//   void Ent_f29_branch_restart(S4Ent* e)
//   {
//       g5_2085980(e);
//       if (e->f29 & 0x80) {
//           Ent_f70_jitter(e);
//           g5_20859e02(e, 0);
//       } else {
//           g5_20847f8(e);
//       }
//       H(e, 0x3a) = g5_020d293c[e->f29];
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Ent_f29_branch_restart(S4Ent* e)
{
    Obj_Commit(e);
    if (e->f29 & 0x80) {
        Ent_f70_jitter(e);
        Obj_SetTile(e, 0);
    } else {
        L_020847f8(e);
    }
    H(e, 0x3a) = ((s8*)data_020d293c)[e->f29];
}

// rom: 0x0203dfa8 Ent_xor_parent_id
void Ent_xor_parent_id(S4Ent* e)
{
    S4Ent* p = PARENT(e);
    p->f0b = p->f0b ^ (u8) g_s4_020cf9b8[e->f0b];
}

// rom: 0x0203dfd0 Ent_f70_jitter
void Ent_f70_jitter(S4Ent* e)
{
    if (e->f70) {
        s32 d = Ent_InheritDir(e, NPARENT(e));
        e->f2b = (d + ((s8*)data_020d2958)[Rand32() & 0xf]) & 0x1f;
    } else {
        s32 d = Ent_InheritDir(e, NPARENT(e));
        e->f2b = (d + ((s8*)data_020d2958)[Rand32() & 3]) & 0x1f;
    }
    e->f70 ^= 1;
}

// rom: 0x0203e038 func_0203e038
extern "C" void func_0203e038(S4Ent* e)
{
    e->f14 = 1;
    e->f17 = *(u8*)g_0212c7c8;
    W(e, 0x58) = 0;
}

// rom: 0x0203e05c func_0203e05c
extern "C" void func_0203e05c(S4Ent* e)
{
    if (e->f0a == 2) {
        L_02084a7c(e, data_020d29e8);
        if (W(e, 0x54) != 0)
            Ent_push_anim_to_parent(e);
    } else {
        ((S4Fn*)data_020d299c)[e->f14](e);
    }
}

// rom: 0x0203e0ac func_0203e0ac
extern "C" void func_0203e0ac(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d2a38)[((unsigned char*)self)[20]](self); }

// rom: 0x0203e0c8 Ent_detach_parent
void Ent_detach_parent(S4Ent* e)
{
    if (e->f42 != 0 && e->f14 != 3 && e->f14 < 7) {
        e->f14 = 3;
        e->f17 = 0;
        NW(e, 0x1c) = (NW(e, 0x1c) & ~3) | 1;
        e->f2a = 2;
        Obj_SetTile(e, 2);
    }
    if (e->f72 != e->f45 || e->f43 != 0) {
        S4Ent* p = NPARENT(e);
        if (p != 0) {
            Ent_free_child15(p);
            NPARENT(e)->f45 = 0;
            NW(e, 0x54) = 0;
            if (e->f43 != 0) {
                NW(e, 0x1c) = (NW(e, 0x1c) & ~3) | 1;
                e->f2a = 2;
                Obj_SetTile(e, 2);
            }
        }
        if (e->f14 < 7)
            e->f14 = 7;
        e->f72 = e->f45;
    }
    if (NW(e, 0x10) == 0x18000 && e->f41 == 0x80)
        NW(e, 0x10) = 0;
    L_020849f4(e, data_020d29e8);
}

// rom: 0x0203e1c4 Ent_adopt_from_parent
void Ent_adopt_from_parent(S4Ent* e)
{
    e->f14 = 1;
    e->f2e = 2;
    NW(e, 0x48) = (s32)data_020d298a;
    u16 v = data_020d2986[NPARENT(e)->f0a];
    e->f72 = e->f45;
    e->f3f = v;
    e->f73 = (Rand32() & 0x1f) + 30;
}

// rom: 0x0203e220 Ent_slot68_timer
void Ent_slot68_timer(S4Ent* e)
{
    u16 p = UH(e, 0x70);
    if (p != 0) {
        UH(e, 0x70) = p - 1;
        return;
    }
    if (Ent_AllocRaw(e, 0x68, 0x48) == 0) {
        if (e->f73 != 0) {
            e->f73--;
            return;
        }
        e->f73 = 60;
        if (Rand32() & 0x1f)
            return;
        e->f14 = 2;
        NW(e, 0x1c) = (NW(e, 0x1c) & ~3) | 1;
        e->f2a = 0;
        Obj_SetTile(e, 0);
    } else {
        s32 r = L_02084ac8(e, 14);
        if (r & 0x80) {
            NW(e, 0x1c) = (NW(e, 0x1c) & ~3) | 1;
            func_0203e720(e, r);
        }
    }
}

// rom: 0x0203e2d8 func_0203e2d8
extern "C" void func_0203e2d8(S4Ent* e)
{
    Obj_Commit(e);
    if (!(e->f29 & 0x80)) {
        s32 r = L_02084ae8(e, 14, W(e, 0x58));
        if (r & 0x80)
            func_0203e720(e, r);
    } else {
        Ent_clear_ctrl_flags(e);
    }
}

// rom: 0x0203e324 Ent_edge_resolve
void Ent_edge_resolve(S4Ent* e)
{
    L_020847a0(e);
    Obj_Commit(e);
    if (e->f17 != 0) {
        e->f17--;
        return;
    }
    u8 d = e->f2b;
    if (d & 8) {
        if ((H(e, 0x32) & 0xf) == 8) {
            s32 y = H(e, 0x36) & 0xf;
            if (y == 8) {
                func_0203e784(e);
                return;
            }
            e->f14 = 4;
            if (y < 8)
                e->f2b = 0x10;
            else
                e->f2b = 0;
        } else if (*(u16*)&e->f2c & 0xee00) {
            e->f2b = d ^ 0x10;
        }
    } else {
        if ((H(e, 0x36) & 0xf) == 8) {
            s32 x = H(e, 0x32) & 0xf;
            if (x == 8) {
                func_0203e784(e);
                return;
            }
            e->f14 = 4;
            if (x < 8)
                e->f2b = 8;
            else
                e->f2b = 0x18;
        } else if (*(u16*)&e->f2c & 0xee) {
            e->f2b = d ^ 0x10;
        }
    }
}

// rom: 0x0203e410 func_0203e410
extern "C" void func_0203e410(S4Ent* e)
{
    L_020847a0(e);
    Obj_Commit(e);
    if (e->f2b & 8) {
        if ((H(e, 0x32) & 0xf) == 8)
            func_0203e784(e);
    } else {
        if ((H(e, 0x36) & 0xf) == 8)
            func_0203e784(e);
    }
}

// rom: 0x0203e468 Ent_f29_then_slot14
void Ent_f29_then_slot14(S4Ent* e)
{
    Obj_Commit(e);
    if (e->f29 & 0x80) {
        e->f14 = 6;
        e->f2a = 4;
        Obj_SetTile(e, 4);
        return;
    }
    s32 r = L_02084ac8(e, 14);
    if (r & 0x80)
        func_0203e720(e, r);
}

// rom: 0x0203e4c0 func_0203e4c0
extern "C" void func_0203e4c0(S4Ent* e)
{
    Obj_Commit(e);
    if (e->f29 & 0x80)
        Ent_clear_ctrl_flags(e);
}

// rom: 0x0203e4e4 Ent_set_state8
//   void Ent_set_state8(S4Ent* e)
//   {
//       e->f14 = 8;
//       e->f17 = 15;
//       W(e, 0x1c) = (W(e, 0x1c) & ~3u) | 1;
//       e->f3f = 6;
//       e->f2a = 2;
//       g5_20859e0(e, 2, 6);
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Ent_set_state8(S4Ent* e)
{
    e->f14 = 8;
    e->f17 = 15;
    W(e, 0x1c) = (W(e, 0x1c) & ~3) | 1;
    e->f3f = 6;
    e->f2a = 2;
    Obj_SetTile(e, 2);
}

// rom: 0x0203e520 Ent_slot2000_poll
//   void Ent_slot2000_poll(S4Ent* e)
//   {
//       if (e->f17 != 0) {
//           e->f17--;
//           return;
//       }
//       if (g5_20856cc(e, 0x2000) == 0) {
//           e->f14 = 9;
//           e->f17 = 1;
//       }
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Ent_slot2000_poll(S4Ent* e)
{
    if (e->f17 != 0) {
        e->f17--;
        return;
    }
    if (L_020856cc(e, 0x2000) == 0) {
        e->f14 = 9;
        e->f17 = 1;
    }
}

// rom: 0x0203e55c func_0203e55c
extern "C" void func_0203e55c(S4Ent* e)
{
    if (--e->f17 == 0)
        e->f2b = (Rand32() & 0x18) + 4;
    L_020847b0(e);
    L_02085990(e);
}

// rom: 0x0203e59c Ent_spawn_child25
void Ent_spawn_child25(S4Ent* e)
{
    S4Ent* c = (S4Ent*)func_0204bd80(0x19);
    if (c == 0)
        return;
    func_02045b74(e, c);
    W(e, 0x60) = 0;
    e->f68 = 0;
    e->f69 = 0;
    e->f6b = 0;
    H(e, 0x6c) = 0;
    c->f0a = 2;
    W(c, 0x54) = (s32)e;
    W(e, 0x54) = (s32)c;
    e->f14 = 1;
    NW(e, 0x1c) = (NW(e, 0x1c) & ~3) | 1;
    e->f1a = 0;
    Obj_SetTile(e, 0);
}

// rom: 0x0203e610 Ent_pick_parent_branch
//   void Ent_pick_parent_branch(S4Ent* e)
//   {
//       if (e->f45 != 0 && PARENT(e)->f45 != 0)
//           s4_common_2089524();
//       else
//           func_0204be88(e);
//   }
// Transcribed because the call is an ARM->Thumb blx, which mwldarm never makes from a C `bl`.
void Ent_pick_parent_branch(S4Ent* e)
{
    if (e->f45 != 0 && PARENT(e)->f45 != 0)
        L_02089524(e);
    else
        Ent_Free(e);
}

// rom: 0x0203e63c func_0203e63c
extern "C" void func_0203e63c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d29d4)[((unsigned char*)self)[21]](self); }

// rom: 0x0203e658 Ent_hand_parent_to_self
void Ent_hand_parent_to_self(S4Ent* e)
{
    e->f15 = 1;
    e->f2e = 2;
    S4Ent* p = PARENT(e);
    if (p->f45 == 0)
        return;
    p->f14 = 7;
    W(PARENT(e), 0x54) = 0;
    W(PARENT(e), 0x10) = 0x18000;
}

// rom: 0x0203e69c Act_0203e69c
void Act_0203e69c(void) { }

// rom: 0x0203e6a0 func_0203e6a0
extern "C" void func_0203e6a0(S4Ent* e)
{
    if (H(e, 0x3a) == 0) {
        Ent_free_child15(e);
        Ent_Free(e);
    }
}

// rom: 0x0203e6c4 Act_0203e6c4
void Act_0203e6c4(void) { }

// The ROM tests the 2-bit selector at +0x1c (the `lsl #30 / lsrs #30` pair feeds the beq),
// not the parent pointer, and both callees take (e, parent).
struct G5Ctl { u32 lo2 : 2; u32 rest : 30; };

// rom: 0x0203e6c8 Ent_push_anim_to_parent
void Ent_push_anim_to_parent(S4Ent* e)
{
    if (((G5Ctl*)((u8*)e + 0x1c))->lo2 != 0) {
        func_02050390(e, NPARENT(e), 0, 0x10000);
        H(NPARENT(e), 0x3a) = data_020d2992[e->f2a + e->f2a + (e->f29 & 1)];
    } else {
        Ent_RecalcBox(e, NPARENT(e));
    }
}

// rom: 0x0203e720 func_0203e720
extern "C" void func_0203e720(S4Ent* e, s32 a)
{
    e->f14 = 3;
    e->f2b = a & 0x1f;
    u8 v = data_020d2982[Rand32() & 3];
    e->f2a = 2;
    e->f17 = v;
    Obj_SetTile(e, e->f2a);
}

// rom: 0x0203e764 Ent_clear_ctrl_flags
void Ent_clear_ctrl_flags(S4Ent* e)
{
    u8 one = 1;
    u16 h = 0x3c;
    u32 c = W(e, 0x1c);
    u32 d = c & ~3u;
    B(e, 0x14) = one;
    H(e, 0x70) = h;
    W(e, 0x1c) = d;
}

// rom: 0x0203e784 func_0203e784
extern "C" void func_0203e784(S4Ent* e)
{
    e->f14 = 5;
    e->f2a = 3;
    Thumb_020859e0(e, 3);
}

// rom: 0x0203e7a0 Ent_free_child15
void Ent_free_child15(S4Ent* e)
{
    S4Ent* c = (S4Ent*)F_02076858(15, ((u8*)data_020d2980)[e->f0a], 0);
    if (c)
        Ent_RecalcBox(e, c);
}

// rom: 0x0203e7d8 func_0203e7d8
extern "C" void func_0203e7d8(S4Ent* e)
{
    if (e->f0a == 0)
        L_02084a7c(e, data_020d2b3c);
    else
        ((S4Fn*)data_020d2a90)[e->f14](e);
}

// rom: 0x0203e810 func_0203e810
extern "C" void func_0203e810(S4Ent* e)
{
    if (_Z13Obj_chooseDirP3Obj(e) == 0)
        ((S4Fn*)data_020d2b54)[e->f14](e);
}

// rom: 0x0203e840 func_0203e840
extern "C" void func_0203e840(S4Ent* e)
{
    Thumb_020849f4(e, data_020d2b3c);
}

// rom: 0x0203e854 Ent_pick_jittered_anim
void Ent_pick_jittered_anim(S4Ent* e)
{
    e->f14 = 1;
    NW(e, 0x1c) = (NW(e, 0x1c) & ~3) | 1;
    e->f2e = 5;
    NW(e, 0x48) = (s32)data_020d2a88;
    e->f70 = Rand32();
    e->f72 = 0xff;
    s32 r = Rand32() & 0x18;
    e->f2b = r;
    e->f2a = r >> 3;
    Obj_SetTile(e, e->f2a);
}

// The f2a write reads back the just-stored f2b byte (the `and #0xff` in the Rand32 path).
static inline void Ent_set_dir2(S4Ent* e, s32 d)
{
    e->f14 = 2;
    e->f2b = d;
    e->f2a = e->f2b >> 3;
    Obj_SetTile(e, e->f2a);
}

// rom: 0x0203e8bc Ent_slot16_poll
void Ent_slot16_poll(S4Ent* e)
{
    if (e->f17 == 0) {
        s32 r = L_02084ac8(e, 0x10);
        if (r & 0x80) {
            Ent_set_dir2(e, r & 0x18);
        } else {
            u8 d = Rand32() & 0x18;
            if (d != e->f2b)
                Ent_set_dir2(e, d);
        }
    } else {
        e->f17--;
    }
}
