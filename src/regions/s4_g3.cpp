// Slice 4, group 3: the 0x0203a8ec-0x0203c430 run of the entity cluster.
//
// One entity's state machine: a `f14` state byte, a `f29` mode byte, a `f2a/f2b` 3-bit-index
// pair, and a `+0x1c` control word whose high nibbles are rewritten from byte tables.  Three
// families recur: the "shared helper, test a byte field, set f14/f17" one-liner; the layout-
// record picker (0x94-byte records at 0x0212CEB0); and the map-cell blitter
// (cell = ((y - g_y) >> 4) * 64 | ((x - g_x) >> 4), byte plane at <map> + 0x2000).
#define EXTERN_C_DECL extern "C"

#include "s4.h"
#include "../region.h"

extern "C" void data_020d1eac(...);
extern "C" void data_020d2044(...);

extern "C" void Ent_Free(S4Ent* e);
extern "C" u32 func_02045a8c(u8 a);
extern "C" void Thumb_02084a7c(...);
extern "C" void data_020d1f48(...);
extern "C" void data_020d1ec8(...);
extern "C" void data_020d1ec0(...);
extern "C" void data_020d1eb0(...);
extern "C" void data_020d1eb8(...);
extern "C" void data_020d205c(...);
extern "C" void Thumb_020849f4(...);
extern "C" void data_020d2000(...);
extern "C" u32 Layout_FindNext(s32 a);
extern "C" void data_020d1ff4(...);
extern "C" void data_020d21dc(...);
extern "C" void a5_alloc(...);
extern "C" void data_020d2288(...);
extern "C" void data_020d22a0(...);
extern "C" s32 func_0203c570(S4Ent* e);

extern "C" void data_020d2248(...);

extern "C" void func_0203c798(...);

extern "C" void En_table(...);

extern "C" void data_020d2144(...);

extern "C" void L_02083c8c(...);

extern "C" void data_020d2124(...);

extern "C" void Obj_HitTest(S4Ent* e, s32 k, u16 x, u16 y);

extern "C" s32 L_020847a0(S4Ent* e);
extern "C" void L_02084f54(S4Ent* e);
extern "C" s32 L_02083d28(S4Ent* e);
extern "C" s32 L_02085f98(S4Ent* e, s32 a);
extern "C" S4Ent* Ent_AllocRaw(S4Ent* e, s32 a, s32 b);

extern "C" void Obj_Commit(S4Ent* e);
extern "C" u32 Rand32(void);

extern "C" void func_0203bca4(...);

extern "C" s32 F_02086080(s16 x, s16 y, s16 tx, s16 ty);

extern "C" u8 L_02084fd0(S4Ent* e, u32 t);

extern "C" void func_0203baf4(...);

extern "C" s32 L_020856cc(S4Ent* e, s32 a);

extern "C" void func_0203ba28(...);

extern "C" void g_entTick(...);

extern "C" void En_fxTable(...);

extern "C" void func_0203bc2c(...);

extern "C" void* GetGlobalContext(void);

extern "C" void _Z11Game_IsBusyv(...);
s32 Game_IsBusy(void);

extern "C" u8* WmManager_instance(void);

extern "C" u32 Ent_InheritDir(S4Ent* e, u32 t);

extern "C" void Obj_SetTile(S4Ent* e, s32 a);

extern "C" void data_020d2088(...);

extern "C" u32 Pad_BitMask(u8 a);

extern "C" void L_0208ae30(S4Ent* e);

extern "C" void data_020f26b8(...);

extern "C" u32 Msg_Select(u8 a);

extern "C" s32 Ent_PlaySfx(s32 a);

extern "C" void data_020d215c(...);

extern "C" void L_020849f4(void* e, void* tbl);


// --- data blocks read out of this range's literal pools -------------------------------
extern u8  g_020d1d88[];   // 3 bytes copied to the stack, then indexed by +0x0a
extern u8  g_020d1d90[];   // byte table indexed by +0x0a
extern s8  g_020d1eac[];   // s8 pair indexed by (f17 & 6) >> 1 (ldrsb)
extern u8  g_020d1eb0[];
extern u8  g_020d1eb8[];   // u16 table indexed by f2b >> 3
extern u8  g_020d1ec0[];
extern u8  g_020d1ec8[];
extern u8  g_020d1f48[];
extern u8  g_020d2044[];
extern u8  g_020d205c[];
extern u8  g_020d2088[];
extern s8  g_020d2114[];   // s8 quad indexed by f2a * 4
extern s8  g_020d2124[];   // s8 quad indexed by f2a * 4
extern u16 g_020d2144[];   // u16 scan list
extern u8  g_020d215c[];
extern u8  g_020d21dc[];
extern u8  g_020d2248[];
extern u8  g_020d2288[];
extern u8  g_020d22a0[];
extern u8  g_020f26b8[];
extern u16 g_0212c584[];   // u16 per layout record
extern u16 g_0212c5bc[];   // u16: live-record cursor
extern u8  g_0212c648[];   // map origin: +0x18 u16 x, +0x1a u16 y
extern u8  g_0212c7c8[];   // byte: number of live layout records
extern u8  g_0212ceb2[];   // layout record +0x02
extern u8  g_0212ceba[];   // layout record +0x0a
extern u8  g_0212cee6[];   // layout record +0x36 (u16)
extern u8  g_0212ceb0[];   // layout records, stride 0x94
extern u8  g_0212ced8[];   // ... +0x28: the record pointer table
extern u16 g_0213492c[];   // u16 per room: x base / ...
extern u16 g_0213492e[];   // u16 per room: y base / ...
extern u8  g_02171e0c[];   // u8* -> u8 tile table

// --- callees that are not in s4.h -----------------------------------------------------
extern "C" void s4_g3_setanim(S4Ent* e, s32 a);          // 0x20859e0  (two arguments)
extern "C" void s4_g3_bind(S4Ent* e, S4Ent* r);           // 0x0205031c (two arguments)
extern "C" u32  Rand32_g3(void);                          // 0x208455c
extern "C" void fn_0204be88(S4Ent* e);                    // 0x204be88
extern "C" s32  fn_02021c28(s32 tile, u16 x, s32 w);      // 0x2021c28
extern "C" s32  fn_02027ec4(s32 a);                       // 0x2027ec4
extern "C" void* fn_02076858(s32 a, s32 b, s32 c);       // 0x2076858
extern "C" s32  fn_02083c8c(s16 x, s16 y, s16 d, u16 w);  // 0x2083c8c
extern "C" s32  fn_02083d28(S4Ent* e);                    // 0x2083d28
extern "C" s32  fn_020847a0(S4Ent* e);                    // 0x20847a0
extern "C" u8   fn_02084fd0(S4Ent* e, u32 t);              // 0x2084fd0: r0 = e, r1 = target
extern "C" S4Ent* fn_02084f98(S4Ent* e, s32 a, s32 b);    // 0x2084f98
extern "C" s32  fn_020856cc(S4Ent* e, s32 a);             // 0x20856cc
extern "C" s32  fn_02085f80(s32 a);                       // 0x2085f80
extern "C" s32  fn_02085f98(S4Ent* e, s32 a);             // 0x2085f98
extern "C" s32  fn_02086080(s16 x, s16 y, s16 tx, s16 ty);  // 0x2086080
extern "C" s32  fn_02089e34(s16 x, u16 y, u16 dx, u16 dy);   // 0x2089e34
extern "C" void fn_0208ae30(S4Ent* e);                    // 0x208ae30
extern "C" s32  fn_0208da4c(void);                         // 0x208da4c
extern "C" s32  fn_0208de54(void);                         // 0x208de54
extern "C" u8*  fn_02093b5c(void);                         // 0x2093b5c
extern "C" s32  fn_0203c570(S4Ent* e);                    // 0x0203c570
extern "C" void fn_0203c798(S4Ent* e);                    // 0x0203c798
extern "C" u32  fn_02045a8c(u8 a);                         // 0x2045a8c
extern "C" u32  fn_02045eb4(s32 a);                       // 0x2045eb4
extern "C" u32  fn_020460e8(u8 a);                        // 0x20460e8
extern "C" u32  fn_0204fdf0(void* a, void* b);            // 0x204fdf0
extern "C" u32  fn_02056f30(u16 a);                       // 0x2056f30

#define U16(e, off) (*(vu16 *) ((u8 *) (e) + (off)))
// Plain (non-volatile) views of the same fields.  The volatile H/W/U16 pin mwcc's scheduling:
// some bodies here need that, others only match with ordinary loads and stores.
#define NH(e, off) (*(s16 *) ((u8 *) (e) + (off)))
#define NU(e, off) (*(u16 *) ((u8 *) (e) + (off)))
#define NW(e, off) (*(s32 *) ((u8 *) (e) + (off)))
#define NMAPX   NU((void *) g_0212c648, 24)
#define NMAPY   NU((void *) g_0212c648, 26)
#define LIVE    g_0212c5bc[0]
// the +0x58 record pointer, re-read at each use: plain loads, so mwcc's own aliasing decides
// which reads survive (the ROM keeps one across the table writes, then reloads after each store)
#define REC(e)  ((S4Ent *) NW(e, 0x58))

// forward declarations: the file is laid out in ascending ROM order, so callers come first
void Ent_map_read_cell(S4Ent* e);          // 0x0203af20
void Ent_map_write_cell(S4Ent* e);         // 0x0203af7c
s32  Ent_tile_ok(S4Ent* e);                // 0x0203afd0
void Ent_step_dir(S4Ent* e);               // 0x0203b02c
void Ent_enter_state6(S4Ent* e);           // 0x0203b0a8
void Ent_enter_state4(S4Ent* e);           // 0x0203b258
void Ent_enter_state4b(S4Ent* e);          // 0x0203b638
void Ent_spawn_wander(S4Ent* e);           // 0x0203ba28
void Ent_drift_pair(S4Ent* e);             // 0x0203baf4
s32  Ent_in_range(S4Ent* e, S4Ent* p);     // 0x0203bc2c
void Ent_pick_target(S4Ent* e);            // 0x0203bca4
void Ent_blit_tiles_a(S4Ent* e);           // 0x0203c044
void Ent_blit_tiles_b(S4Ent* e);           // 0x0203c158

// forward declarations for asm bodies that call ahead
void Ent_update_dir_mask(S4Ent* e);
extern "C" void func_0203b31c(S4Ent* e);

// rom: 0x0203a8ec Ent_rewrite_ctrl_and_advance
void Ent_rewrite_ctrl_and_advance(S4Ent* e)
{
    u32 c = W(e, 0x1c);
    c = (c & ~0xF00000u) | ((u32) (g_020d1d90[e->f0a] & 0xF) << 20);
    c = (c & ~0xF0000u) | ((((c << 8) >> 28) & 0xF) << 16);
    W(e, 0x1c) = c;

    if (g_0212c7c8[0x8e] == 2) {
        // copied whole: a struct assignment gives the ROM's lr/ip/r3/r2 allocation
        struct B3 { u8 b[3]; } loc = *(struct B3 *) g_020d1d88;
        u32 d = c;
        d = (d & ~0xF00000u) | ((u32) (loc.b[e->f0a] & 0xF) << 20);
        d = (d & ~0xF0000u) | ((((d << 8) >> 28) & 0xF) << 16);
        W(e, 0x1c) = d;
    }

    S4Ent* p = PARENT(e);
    e->f2e = 0;
    e->f20 = (u8) U16(p, 0x7e);
    W(e, 0x1c) = (W(e, 0x1c) & ~0xC0u) | ((u32) ((((s32) (U16(p, 0x7e) & 0xff00u)) >> 8) & 3) << 6);
    e->f1b = 44;
    e->f14 = e->f14 + 1;
}

// rom: 0x0203a9dc func_0203a9dc
extern "C" void func_0203a9dc(S4Ent* e)
{
    if (W(PARENT(e), 4) == 0)
        Ent_Free(e);
}

// rom: 0x0203a9f8 Ent_push_anim_pair
void Ent_push_anim_pair(S4Ent* e)
{
    u32 v = func_02045a8c(e->f2b);
    if (v != 0xff && v != e->f2a) {
        e->f2a = v;
        Obj_SetTile(e, v);
        Obj_SetTile(PARENT(e), (v + 3) & 0xff);
    }
}

// rom: 0x0203aa40 func_0203aa40
extern "C" void func_0203aa40(S4Ent* e)
{
    Obj_Commit(e);
    Obj_Commit(PARENT(e));
}

// rom: 0x0203aa58 Ent_room_setup
void Ent_room_setup(S4Ent* e)
{
    g_0212ceb2[REC(e)->f0a * 0x94] = 0x41;
    g_0212ceba[REC(e)->f0a * 0x94] = 0;
    *(u16 *) &g_0212cee6[REC(e)->f0a * 0x94] &= 0xffef;
    NW(REC(e), 0x10) = 0x18000;
    REC(e)->f3c |= 0x80;
    REC(e)->f3d = 0xdc;
    NH(REC(e), 0x3a) = 0;
    REC(e)->f2e = e->f78;
    REC(e)->f2b = REC(e)->f2a * 4;
    NH(e, 0x5c) = 0x21ff;
    e->f14 = e->f14 + 1;
    e->f18 = 60;
    if (e->f3d == 0)
        e->f3d = 0xf4;
}

// rom: 0x0203ab30 func_0203ab30
extern "C" void func_0203ab30(S4Ent* e)
{
    if (e->f14 == 4)
        Ent_room_setup(e);
}

// rom: 0x0203ab48 func_0203ab48
extern "C" void func_0203ab48(void* self)
{
    typedef void (*Fn)(void*, void*);
    ((Fn) Thumb_02084a7c)(self, data_020d1ec8);
}

// rom: 0x0203ab5c func_0203ab5c
extern "C" void func_0203ab5c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d1f48)[((unsigned char*)self)[20]](self); }

// rom: 0x0203ab78 Ent_state1_pick_layout
void Ent_state1_pick_layout(S4Ent* e)
{
    if (e->f14 == 1) {
        S4Ent* p = (S4Ent *) W(e, 0x4c);
        e->f14 = 2;
        if (p->f08 == 1) {
            W(e, 0x64) = (u32) p;
        } else if (p->f0a < g_0212c7c8[0]) {
            W(e, 0x64) = *(u32 *) ((u8 *) En_fxTable + p->f0a * 0x94);
        } else {
            W(e, 0x64) = Layout_FindNext(g_0212c7c8[0]);
        }
        e->f2b = Ent_InheritDir(e, W(e, 0x4c));
        Ent_PlaySfx(48);
    }
    L_020849f4(e, data_020d1ec8);
}

// rom: 0x0203ac0c Ent_enter_state1
void Ent_enter_state1(S4Ent* e)
{
    NW(e, 0x1c) = (NW(e, 0x1c) & ~3u) | 1;
    e->f2e = 2;
    NW(e, 0x48) = (u32) data_020d1ec0;
    Obj_SetTile(e, 4);
    e->f14 = 1;
    e->f2a = 0xff;
    Ent_map_read_cell(e);
}

// rom: 0x0203ac5c Act_0203ac5c
void Act_0203ac5c(void)
{
}

// rom: 0x0203ac60 Ent_tick_state
void Ent_tick_state(S4Ent* e)
{
    Obj_Commit(e);
    u8 mode = e->f29;
    if (mode == 1) {
        e->f17 = e->f17 + 1;
        if ((e->f17 & 1) == 0)
            return;
        NH(e, 0x32) = NH(e, 0x32) + ((s8 *) data_020d1eac)[(e->f17 & 6) >> 1];
        return;
    }
    if (mode == 2) {
        e->f29 = 0;
        NH(e, 0x5c) = 0x21ff;
        e->f3f = 28;
        NW(e, 0x48) = (u32) data_020d1eb0;
        Ent_map_write_cell(e);
        return;
    }
    if ((mode & 0x80) == 0)
        return;
    e->f14 = 3;
    e->f18 = 16;
    NH(e, 0x7c) = 600;
    u32 n = L_02084fd0(e, NW(e, 0x64));
    e->f2b = (n + 4) & 24;
    e->f2a = e->f2b >> 3;
    Obj_SetTile(e, e->f2a);
}

// rom: 0x0203ad40 func_0203ad40
extern "C" void func_0203ad40(S4Ent* e)
{
    Obj_Commit(e);
    L_020847a0(e);
    if (--e->f18 == 0) {
        u32 d;
        e->f18 = 16;
        Ent_update_dir_mask(e);
        d = (e->f2b >> 3) & 0xff;
        if (d != e->f2a) {
            e->f2a = d;
            Obj_SetTile(e, d);
        }
    }
    U16(e, 0x7c) = U16(e, 0x7c) - 1;
    if (U16(e, 0x7c) == 0)
        e->f14 = 4;
}

// rom: 0x0203adbc Ent_tick_facing
void Ent_tick_facing(S4Ent* e)
{
    Obj_Commit(e);
    if (Ent_tile_ok(e)) {
        Ent_step_dir(e);
        return;
    }
    if (L_020847a0(e))
        return;
    if (L_02083d28(e) == 15) {
        e->f45 = 0;
        return;
    }
    e->f2b = e->f2b ^ 16;
    Obj_SetTile(e, (e->f2b >> 3) & 0xff);
}

// rom: 0x0203ae2c Ent_tick_facing_b
void Ent_tick_facing_b(S4Ent* e)
{
    Obj_Commit(e);
    if (Ent_tile_ok(e)) {
        Ent_enter_state6(e);
        return;
    }
    if (L_020847a0(e))
        return;
    if (L_02083d28(e) == 15) {
        e->f45 = 0;
        return;
    }
    e->f2b = e->f2b ^ 16;
    Obj_SetTile(e, (e->f2b >> 3) & 0xff);
}

// rom: 0x0203ae9c Ent_mode1_tick
void Ent_mode1_tick(S4Ent* e)
{
    Obj_Commit(e);
    u8 mode = e->f29;
    if (mode == 1) {
        if (L_02083d28(e) == 15) {
            e->f45 = 0;
            return;
        }
        e->f29 = 0;
        NH(e, 0x5c) = 0x2055;
        e->f3f = 1;
        NW(e, 0x48) = (u32) data_020d1ec0;
        Ent_map_read_cell(e);
        return;
    }
    if ((mode & 0x80) == 0)
        return;
    e->f14 = 1;
    Obj_SetTile(e, 4);
}

// rom: 0x0203af20 Ent_map_read_cell
void Ent_map_read_cell(S4Ent* e)
{
    u32 base = fn_02056f30(U16(e, 0x50));
    s32 yc = (NH(e, 0x36) - NMAPY) >> 4;
    s32 xc = (NH(e, 0x32) - NMAPX) >> 4;
    u8* cell = (u8 *) (base + 0x2004) + (u16) (yc * 64 | xc);
    e->f7a = *cell;
    *cell = 15;
}

// rom: 0x0203af7c Ent_map_write_cell
void Ent_map_write_cell(S4Ent* e)
{
    u32 base = fn_02056f30(U16(e, 0x50));
    s32 yc = (NH(e, 0x36) - NMAPY) >> 4;
    s32 xc = (NH(e, 0x32) - NMAPX) >> 4;
    u8* cell = (u8 *) (base + 0x2004) + (u16) (yc * 64 | xc);
    *cell = e->f7a;
}

// rom: 0x0203afd0 Ent_tile_ok
s32 Ent_tile_ok(S4Ent* e)
{
    vu16* p = (vu16 *) ((e->f2b & 8) ? (u8 *) e + 0x32 : (u8 *) e + 0x36);
    s16 v = *p;
    u16 k = v & 15;
    if (W(e, 0x0c) <= 0x100) {
        if (k == 8)
            return 1;
    } else if (k >= 7 && k <= 9) {
        *p = (u16) ((v & 0x3f0) + 8);
        return 1;
    }
    return 0;
}

// rom: 0x0203b02c Ent_step_dir
void Ent_step_dir(S4Ent* e)
{
    u32 k;
    if (e->f2b & 8) {
        k = H(e, 0x36) & 15;
        if (k == 8) {
            Ent_enter_state6(e);
            return;
        }
        if (k < 8)
            e->f2b = 16;
        else
            e->f2b = 0;
    } else {
        k = H(e, 0x32) & 15;
        if (k == 8) {
            Ent_enter_state6(e);
            return;
        }
        if (k < 8)
            e->f2b = 8;
        else
            e->f2b = 24;
    }
    e->f14 = 4;
    Obj_SetTile(e, (e->f2b >> 3) & 0xff);
}

// rom: 0x0203b0a8 Ent_enter_state6
void Ent_enter_state6(S4Ent* e)
{
    e->f14 = 6;
    Obj_SetTile(e, 5);
    Ent_PlaySfx(48);
}

// rom: 0x0203b0c8 Ent_update_dir_mask
void Ent_update_dir_mask(S4Ent* e)
{
    u8 n = L_02084fd0(e, NW(e, 0x64));
    u8 idx = e->f2b;
    if (NU(e, 0x2c) & ((u16 *) data_020d1eb8)[idx >> 3]) {
        if (((n + 4) & 24) == idx) {
            S4Ent* o = (S4Ent *) NW(e, 0x64);
            if (idx & 8) {
                if (NH(o, 0x36) > NH(e, 0x36))
                    n = 16;
                else if (NH(o, 0x36) < NH(e, 0x36))
                    n = 0;
                else
                    n = Rand32() & 16;
            } else {
                if (NH(o, 0x32) > NH(e, 0x32))
                    n = 8;
                else if (NH(o, 0x32) < NH(e, 0x32))
                    n = 24;
                else
                    n = (Rand32() & 16) + 8;
            }
        }
    }
    e->f2b = (n + 4) & 24;
}

// rom: 0x0203b17c func_0203b17c
extern "C" void func_0203b17c(void* self)
{
    typedef void (*Fn)(void*, void*);
    ((Fn) Thumb_02084a7c)(self, data_020d2044);
}

// rom: 0x0203b190 func_0203b190
extern "C" void func_0203b190(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d205c)[((unsigned char*)self)[20]](self); }

// rom: 0x0203b1ac func_0203b1ac
extern "C" void func_0203b1ac(void* self)
{
    typedef void (*Fn)(void*, void*);
    ((Fn) Thumb_020849f4)(self, data_020d2044);
}

// rom: 0x0203b1c0 func_0203b1c0
extern "C" void func_0203b1c0(S4Ent* e)
{
    NW(e, 0x1c) = (NW(e, 0x1c) & ~3u) | 1;
    e->f2e = 2;
    NW(e, 0x48) = (u32) data_020d2000;
    func_0203b31c(e);
}

// rom: 0x0203b1f0 func_0203b1f0
extern "C" void func_0203b1f0(S4Ent* e)
{
    Obj_Commit(e);
    if (--e->f17 == 0) {
        e->f14 = 2;
        Obj_SetTile(e, 1);
    }
}

// rom: 0x0203b228 func_0203b228
extern "C" void func_0203b228(S4Ent* e)
{
    Obj_Commit(e);
    if (e->f29 & 0x80) {
        e->f14 = 3;
        Obj_SetTile(e, 2);
    }
}

// rom: 0x0203b258 Ent_enter_state4
void Ent_enter_state4(S4Ent* e)
{
    Obj_Commit(e);
    if ((e->f29 & 0x80) == 0)
        return;
    e->f14 = 4;
    W(e, 0x10) = 0x16000;
    e->f2b = Ent_InheritDir(e, Layout_FindNext(0x16000));
    Obj_SetTile(e, 3);
    Ent_PlaySfx(49);
}

// rom: 0x0203b2ac func_0203b2ac
extern "C" void func_0203b2ac(S4Ent* e)
{
    if (!(e->f29 & 0x80))
        Obj_Commit(e);
    L_020847a0(e);
    if (L_020856cc(e, 0x1200) == 0) {
        e->f14 = 5;
        Obj_SetTile(e, 4);
    }
}

// rom: 0x0203b2f8 func_0203b2f8
extern "C" void func_0203b2f8(S4Ent* e)
{
    Obj_Commit(e);
    if (e->f29 & 0x80)
        func_0203b31c(e);
}

// rom: 0x0203b31c func_0203b31c
extern "C" void func_0203b31c(S4Ent* e)
{
    e->f14 = 1;
    e->f17 = ((u8 *) data_020d1ff4)[Rand32() & 3];
    Obj_SetTile(e, 0);
}

// rom: 0x0203b354 func_0203b354
extern "C" void func_0203b354(void* self)
{
    typedef void (*Fn)(void*, void*);
    ((Fn) Thumb_02084a7c)(self, data_020d215c);
}

// rom: 0x0203b368 func_0203b368
extern "C" void func_0203b368(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d21dc)[((unsigned char*)self)[20]](self); }

// rom: 0x0203b384 Ent_touch_probe
void Ent_touch_probe(S4Ent* e)
{
    if (e->f41 == 0x95) {
        u32 d = e->f2a;
        S4Ent* p = (S4Ent *) NW(e, 0x4c);
        if (d == (((p->f2b + 4) & 0x18) ^ 0x10) >> 3) {
            if (d & 1) {
                if ((u32) (NH(p, 0x36) + NH(p, 0x3a) - NH(e, 0x36) - NH(e, 0x3a) + 8) >= 0x11)
                    goto done;
            } else {
                if ((u32) (NH(p, 0x32) - NH(e, 0x32) + 8) >= 0x11)
                    goto done;
            }
            e->f45--;
            e->f3d = 15;
            Ent_PlaySfx(4);
        }
    }
done:
    L_020849f4(e, data_020d215c);
}

// rom: 0x0203b434 Ent_place_in_room
void Ent_place_in_room(S4Ent* e)
{
    struct Ctl { u32 lo : 16; u32 b : 4; u32 a : 4; u32 hi : 8; };
    u32 r;
    e->f14 = 1;
    e->f2e = 14;
    NW(e, 0x48) = (u32) data_020d2088;
    NW(e, 0x70) = Pad_BitMask(e->f0a);
    
    r = e->f52 * 4;
    NU(e, 0x78) = ((NH(e, 0x32) & 0xfc0) >> 2) + NMAPX + *(u16 *) ((u8 *) g_0213492c + r);
    NU(e, 0x7c) = ((u32) (NH(e, 0x32) << 26) >> 22) + 0x20;
    NU(e, 0x7a) = ((NH(e, 0x36) & 0xfc0) >> 2) + NMAPY + *(u16 *) ((u8 *) g_0213492e + r);
    NU(e, 0x7e) = ((u32) (NH(e, 0x36) << 26) >> 22) + 0x20;
    NH(e, 0x32) = (e->f0b << 4) + NMAPX + *(u16 *) ((u8 *) g_0213492c + r);
    NH(e, 0x74) = NH(e, 0x32);
    NH(e, 0x36) = (e->f17 << 4) + NMAPY + *(u16 *) ((u8 *) g_0213492e + r);
    NH(e, 0x76) = NH(e, 0x36);
    L_0208ae30(e);
    {
        u32 m = Msg_Select(((u8 *) data_020f26b8)[g_0212c7c8[1]]);
        struct Ctl c = *(struct Ctl *) &e->f1c;
        c.a = m;
        c.b = c.a;
        *(struct Ctl *) &e->f1c = c;
    }
}

extern u32 g_s4_2134954[];

// rom: 0x0203b56c Ent_masked_self_test
void Ent_masked_self_test(S4Ent* e)
{
    u32 v = W(e, 0x70);
    if ((v & g_s4_2134954[e->f52]) == v)
        e->f14 = 2;
}

// rom: 0x0203b594 Ent_pick_peer
void Ent_pick_peer(S4Ent* e)
{
    struct LRec { S4Ent* p; u8 pad[0x90]; };
    
    if (!Ent_in_range(e, ((struct LRec *) En_fxTable)[*(u16 *) g_entTick & 3].p))
        return;
    e->f14 = 3;
    GetGlobalContext();
    if (Game_IsBusy())
        NW(e, 0x58) = (u32) ((struct LRec *) En_fxTable)[*(u16 *) g_entTick & 3].p;
    else
        NW(e, 0x58) = (u32) ((struct LRec *) En_fxTable)[*WmManager_instance()].p;
    e->f2b = (Ent_InheritDir(e, (u32) REC(e)) + 4) & 0x18;
    NW(e, 0x1c) = (NW(e, 0x1c) & ~3u) | 1;
    Obj_SetTile(e, 10);
}

// rom: 0x0203b638 Ent_enter_state4b
void Ent_enter_state4b(S4Ent* e)
{
    Obj_Commit(e);
    if ((e->f29 & 0x80) == 0)
        return;
    e->f14 = 4;
    e->f3c |= 0x80;
    e->f71 = 0;
    e->f70 = 0;
    e->f72 = 0;
    e->f2a = 2;
    Obj_SetTile(e, 2);
    Ent_blit_tiles_a(e);
}

// rom: 0x0203b690 Ent_mode_tick
#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
void Ent_mode_tick(S4Ent* e)
{
    u32 d;
    s32 m;

    Obj_Commit(e);
    m = e->f29;
    switch (m & 7) {
    case 1:
        e->f29 = 0;
        NW(e, 0x10) = 0x11800;
        Ent_pick_target(e);
        m = (e->f2b + 4) & 0x18;
        if (e->f2a == m >> 3) {
            e->f70 = 1;
        } else {
            d = (e->f2b - e->f2a * 8) & 0x1f;
            e->f70 = 0;
            if (d == 0x10) {
                if (e->f71 != 0)
                    d = F_02086080(NH(e, 0x32), NH(e, 0x36), NH(e, 0x74), NH(e, 0x76));
                else
                    d = L_02084fd0(e, NW(e, 0x58));
                d = (e->f2b - d) & 0x1f;
            }
            if (d > 0x10)
                e->f2a = (e->f2a - 1) & 3;
            else
                e->f2a = (e->f2a + 1) & 3;
        }
        e->f2b = (e->f2b + 4) & 0x18;
        NH(e, 0x30) = 0;
        NH(e, 0x34) = 0;
        Ent_PlaySfx(0x5d);
        return;
    case 2:
        if (m & 0x80)
            Obj_SetTile(e, (u8) (e->f2a + 4));
        if (e->f70 != 0)
            Ent_drift_pair(e);
        if (L_020856cc(e, 0x1c00) != 0)
            return;
        Ent_spawn_wander(e);
        Ent_PlaySfx(0x5e);
        return;
    default:
        if (!(m & 0x80))
            return;
        Obj_SetTile(e, e->f2a);
        if (!(e->f71 & 0x80))
            return;
        e->f14 = 5;
        e->f2b = 0x10;
        e->f70 = 0;
        return;
    }
}
#pragma pop
// rom: 0x0203b81c Ent_mode_tick_b
void Ent_mode_tick_b(S4Ent* e)
{
    Obj_Commit(e);
    s32 k = (*(u16 *) g_entTick & 3) % g_0212c7c8[0];
    S4Ent* rec = *(S4Ent **) ((u8 *) En_fxTable + k * 0x94);
    u8 f;
    if ((u32) (NH(rec, 0x32) - NU(e, 0x78)) <= NU(e, 0x7c)
        && (u32) (NH(rec, 0x36) - NU(e, 0x7a)) <= NU(e, 0x7e)) {
        GetGlobalContext();
        NW(e, 0x58) = Game_IsBusy() ? *(u32 *) ((u8 *) En_fxTable + k * 0x94)
                                    : *(u32 *) ((u8 *) En_fxTable + *WmManager_instance() * 0x94);
        f = 0xff;
    } else {
        f = 0;
    }
    B(e, 0x71) = f;

    u8 mode = B(e, 0x29);
    s32 d;
    switch (mode & 7) {
    case 1:
        e->f29 = 0;
        NW(e, 0x10) = 0x11800;
        if ((((e->f2b + 4) & 24) >> 3) != e->f2a) {
            d = (e->f2b - e->f2a * 8) & 31;
            if (d > 16)
                e->f2a = (e->f2a - 1) & 3;
            else
                e->f2a = (e->f2a + 1) & 3;
        }
        Ent_PlaySfx(93);
        return;
    case 2:
        if (mode & 0x80)
            Obj_SetTile(e, (e->f2a + 4) & 0xff);
        if (L_020856cc(e, 0x1c00))
            return;
        Ent_spawn_wander(e);
        Ent_PlaySfx(94);
        return;
    }
    if ((mode & 0x80) == 0)
        return;
    Obj_SetTile(e, e->f2a);
    if (e->f71 == 0xff) {
        e->f14 = 4;
        e->f71 = 0;
        e->f70 = 0;
        e->f72 = 0;
        return;
    }
    if ((((e->f2b + 4) & 24) >> 3) != e->f2a)
        return;
    e->f14 = 6;
    e->f3c &= 0x7f;
    Obj_SetTile(e, 14);
    Ent_blit_tiles_b(e);
}

// rom: 0x0203b9fc Ent_flag80_set_action2
void Ent_flag80_set_action2(S4Ent* e)
{
    Obj_Commit(e);
    if (e->f29 & 0x80) {
        e->f14 = 2;
        W(e, 0x1c) &= ~3u;
    }
}

// rom: 0x0203ba28 Ent_spawn_wander
void Ent_spawn_wander(S4Ent* e)
{
    S4Ent* r = (S4Ent *) fn_02076858(15, 2, 0);
    if (r) {
        s4_g3_bind(e, r);
        H(r, 0x32) = H(r, 0x32) + g_020d2114[e->f2a * 4];
        H(r, 0x36) = H(r, 0x36) + g_020d2114[e->f2a * 4 + 1];
    }
    r = (S4Ent *) fn_02076858(15, 2, 0);
    if (r) {
        s4_g3_bind(e, r);
        H(r, 0x32) = H(r, 0x32) + g_020d2114[e->f2a * 4 + 2];
        H(r, 0x36) = H(r, 0x36) + g_020d2114[e->f2a * 4 + 3];
    }
}

// rom: 0x0203baf4 Ent_drift_pair
void Ent_drift_pair(S4Ent* e)
{
    Obj_HitTest(e, 9, NH(e, 0x32) + ((s8 *) data_020d2124)[e->f2a * 4], NH(e, 0x36) + ((s8 *) data_020d2124)[e->f2a * 4 + 1]);
    Obj_HitTest(e, 9, NH(e, 0x32) + ((s8 *) data_020d2124)[e->f2a * 4 + 2], NH(e, 0x36) + ((s8 *) data_020d2124)[e->f2a * 4 + 3]);
    if (e->f71 != 0) {
        u32 fl = 0;
        
        if ((u32) (NH(e, 0x32) - NU(e, 0x74) + 2) <= 4) {
            NH(e, 0x32) = NU(e, 0x74);
            fl = 0x80;
        }
        if ((u32) (NH(e, 0x36) - NU(e, 0x76) + 2) <= 4) {
            NH(e, 0x36) = NU(e, 0x76);
            e->f71 |= (u8) (fl & 0x80);
        }
        if (e->f71 & 0x80)
            return;
        if (L_020847a0(e))
            return;
        if (e->f72 & 0x80)
            e->f72 |= 2;
        e->f72 |= 1;
    } else {
        L_020847a0(e);
    }
}

// rom: 0x0203bc2c Ent_in_range
s32 Ent_in_range(S4Ent* e, S4Ent* p)
{
    if (p == 0)
        return 0;
    if (((vu16 *) g_0212c584)[p->f0a] & 0x1000)
        return 0;
    if (p->f45 == 0)
        return 0;
    if ((u32) (H(p, 0x32) - U16(e, 0x78)) > U16(e, 0x7c))
        return 0;
    return (u32) (H(p, 0x36) - U16(e, 0x7a)) <= U16(e, 0x7e);
}

// rom: 0x0203bca4 Ent_pick_target
#pragma push
#pragma opt_propagation off
void Ent_pick_target(S4Ent* e)
{
    struct LayoutRecord { u8 pad[0x28]; S4Ent* p; u8 tail[0x68]; };
    struct TargetRecord { S4Ent* p; u8 tail[0x90]; };
    u16 i;
    s32 index;
    if (e->f71 == 0) {
        if (Ent_in_range(e, REC(e))) {
            e->f2b = Ent_InheritDir(e, (u32)REC(e));
            return;
        }
        index = *(u16*)g_entTick & 3;
        i = index;
        do {
            if ((s32)g_0212c7c8[0] > i) {
                if (Ent_in_range(e, ((LayoutRecord*)En_table)[i].p)) {
                    GetGlobalContext();
                    if (Game_IsBusy()) NW(e, 0x58) = (u32)((TargetRecord*)En_fxTable)[i].p;
                    else NW(e, 0x58) = (u32)((TargetRecord*)En_fxTable)[*WmManager_instance()].p;
                    e->f2b = Ent_InheritDir(e, (u32)REC(e));
                    return;
                }
            }
            i = (i + 1) & 3;
        } while (index != i);
        e->f71 = 1;
        e->f72 = 0;
        e->f2b = F_02086080(NH(e, 0x32), NH(e, 0x36), NH(e, 0x74), NH(e, 0x76));
        return;
    }
    index = *(u16*)g_entTick & 3;
    i = 4;
    do {
        if (Ent_in_range(e, ((LayoutRecord*)En_table)[index].p)) {
            e->f71 = 0;
            GetGlobalContext();
            if (Game_IsBusy()) NW(e, 0x58) = (u32)((TargetRecord*)En_fxTable)[index].p;
            else NW(e, 0x58) = (u32)((TargetRecord*)En_fxTable)[*WmManager_instance()].p;
            e->f2b = Ent_InheritDir(e, (u32)REC(e));
            break;
        }
        index = (index + 1) & 3;
        --i;
    } while (i);
    if (i) return;
    if (e->f72) {
        if (e->f72 == 1) {
            e->f2b = F_02086080(NH(e, 0x32), NH(e, 0x36), NH(e, 0x74), NH(e, 0x76));
            e->f73 = (e->f2b + 4) & 0x18;
            if ((u32)e->f73 < e->f2b)
                e->f2b = (e->f73 + 8) & 0x18;
            else
                e->f2b = (e->f73 - 8) & 0x18;
            e->f72 |= 0x80;
        } else if (e->f72 & 2) {
            e->f2b ^= 0x10;
        }
        s32 timer = e->f72 & 0x70;
        if (timer) {
            e->f72 = (e->f72 & 0x87) | (timer >> 1);
            if (e->f72 & 0x10) {
                e->f2b = e->f73;
                return;
            }
            if (e->f72 & 8) e->f72 = 0;
            return;
        }
        u16* scan;
        u32 offset = (u32)(e->f73 << 15) >> 16;
        s32 blocked = 1;
        scan = (u16*)data_020d2144;
        s32 tile1 = ((s32(*)(s16,s16,u16))L_02083c8c)((s16)(NH(e,0x32) + ((s8*)data_020d2124)[offset]), (s16)(NH(e,0x36) + ((s8*)data_020d2124)[offset + 1]), NU(e,0x50));
        s32 tile2 = ((s32(*)(s16,s16,u16))L_02083c8c)((s16)(NH(e,0x32) + ((s8*)data_020d2124)[offset + 2]), (s16)(NH(e,0x36) + ((s8*)data_020d2124)[offset + 3]), NU(e,0x50));
        u8* tiles = *(u8**)REGW(0x2171e0c, 0x2171dec, 0x2171ecc);
        if (!tiles[tile1] && !tiles[tile2]) blocked = 0;
        i = 11;
        do {
            u16 tile = *scan;
            if (tile == tile1 || tile == tile2) { blocked = 1; break; }
            --i;
            ++scan;
        } while (i);
        if (blocked) {
            if ((e->f2b >> 3) == e->f2a) {
                e->f72 |= 0x20;
                return;
            }
            e->f72 |= 0x40;
            return;
        }
        e->f2b = F_02086080(NH(e, 0x32), NH(e, 0x36), NH(e, 0x74), NH(e, 0x76));
        return;
    }
    e->f2b = F_02086080(NH(e, 0x32), NH(e, 0x36), NH(e, 0x74), NH(e, 0x76));
}
#pragma pop
// rom: 0x0203c044 Ent_blit_tiles_a
void Ent_blit_tiles_a(S4Ent* e)
{
    s32 yc = (NH(e, 0x36) - 8 - NMAPY) >> 4;
    s32 xc = (NH(e, 0x32) - 8 - NMAPX) >> 4;
    s32 cell = (u16) (yc * 64 | xc);
    if ((NU(e, 0x50) >> 14) != 2) {
        fn_02021c28(82, cell, 0x4000);
        fn_02021c28(83, (u16) (cell + 1), 0x4000);
        fn_02021c28(84, (u16) (cell + 64), 0x4000);
        fn_02021c28(85, (u16) (cell + 65), 0x4000);
    } else {
        fn_02021c28(123, cell, 0x8000);
        fn_02021c28(124, (u16) (cell + 1), 0x8000);
        fn_02021c28(125, (u16) (cell + 64), 0x8000);
        fn_02021c28(126, (u16) (cell + 65), 0x8000);
    }
}

// rom: 0x0203c158 Ent_blit_tiles_b
void Ent_blit_tiles_b(S4Ent* e)
{
    s32 yc = (NH(e, 0x36) - 8 - NMAPY) >> 4;
    s32 xc = (NH(e, 0x32) - 8 - NMAPX) >> 4;
    s32 cell = (u16) (yc * 64 | xc);
    fn_02021c28(338, cell, NU(e, 0x50));
    fn_02021c28(339, (u16) (cell + 1), NU(e, 0x50));
    fn_02021c28(340, (u16) (cell + 64), NU(e, 0x50));
    fn_02021c28(341, (u16) (cell + 65), NU(e, 0x50));
}

// rom: 0x0203c208 func_0203c208
extern "C" void func_0203c208(S4Ent* e)
{
    typedef void (*Fn)(void*, void*);
    if (NU(e, 0x6c) == 1)
        e->f6b = 0;
    ((Fn) Thumb_02084a7c)(e, data_020d2288);
}

// rom: 0x0203c22c func_0203c22c
extern "C" void func_0203c22c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d22a0)[((unsigned char*)self)[20]](self); }

// rom: 0x0203c248 func_0203c248
extern "C" void func_0203c248(void* self)
{
    typedef void (*Fn)(void*, void*);
    ((Fn) Thumb_020849f4)(self, data_020d2288);
}

// rom: 0x0203c25c Ent_flag43_then_h3a
void Ent_flag43_then_h3a(S4Ent* e)
{
    L_02084f54(e);
    if (e->f43 == 0)
        H(e, 0x3a) = -2;
}

// rom: 0x0203c27c Ent_spawn_at
void Ent_spawn_at(S4Ent* e)
{
    s32 y; s32 x = NH(e, 0x32);
    if (x == 0 && NH(e, 0x36) == 0) {
        e->f0b = 2;
    } else {
        u32 r = e->f52 * 4;
        
        NU(e, 0x78) = ((x & 0xfc0) >> 2) + NMAPX + *(u16 *) ((u8 *) g_0213492c + r);
        NU(e, 0x7c) = ((u32) (NH(e, 0x32) << 26) >> 22) + 0x10;
        y = NH(e, 0x36);
        NU(e, 0x7a) = ((y & 0xfc0) >> 2) + NMAPY + *(u16 *) ((u8 *) g_0213492e + r);
        NU(e, 0x7e) = ((u32) (y << 26) >> 22) + 0x10;
        NH(e, 0x32) = NU(e, 0x78) + (NU(e, 0x7c) >> 1);
        NH(e, 0x36) = NU(e, 0x7a) + (NU(e, 0x7e) >> 1);
    }
    NH(e, 0x3a) = -2;
    NU(e, 0x74) = (e->f0b + 1) * 30;
    e->f2e = 5;
    NW(e, 0x48) = (u32) data_020d2248;
    func_0203c798(e);
}

// rom: 0x0203c36c Ent_respawn
void Ent_respawn(S4Ent* e)
{
    if (!func_0203c570(e))
        return;
    e->f14 = 2;
    e->f17 = 17;
    NH(e, 0x32) = NU(e, 0x70);
    NH(e, 0x36) = NU(e, 0x72);
    L_0208ae30(e);
}

// rom: 0x0203c3ac Ent_respawn_tick
void Ent_respawn_tick(S4Ent* e)
{
    e->f17 = e->f17 - 1;
    if ((e->f17 & 0xff) != 0) {
        S4Ent* t = Ent_AllocRaw(e, 96, 64);
        if (t != 0) {
            u32 n = Ent_InheritDir(e, (u32) t);
            e->f2b = (n + 4) & 24;
            e->f2a = e->f2b >> 3;
            e->f14 = 3;
            e->f17 = 16;
            Obj_SetTile(e, e->f2a);
            L_02085f98(e, 92);
        }
    } else {
        e->f14 = 1;
    }
}
