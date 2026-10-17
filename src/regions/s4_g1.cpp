// Slice 4, group 1: 0x02037cb4-0x02039278, the 30 smallest members of the entity cluster.
#define EXTERN_C_DECL extern "C"

#include "../region.h"
#include "s4.h"

extern "C" S4Ent* Func_0204bcc8(...);
extern "C" u8 data_020d1450[];
extern "C" void data_020d1458(...);

extern "C" S4Ent* func_0204bd00(...);
extern "C" void func_0204fd40(...);
extern "C" u8 g_0212c7c8[];
extern "C" void data_020d195c(...);

extern "C" void func_02076a50(...);
extern "C" void F_02076858(...);
extern "C" void MM06_SlotInitAll(...);
extern "C" void func_0204c178(...);
extern "C" void g_entSlots(...);
extern "C" void func_02060a70(...);
extern "C" long long func_0200db54(...);
extern "C" u32 F_02086080(...);
extern "C" void L_02086200(...);
extern "C" u32 L_02084670(...);
extern "C" void data_020d1880(...);
extern "C" void Thumb_02084a7c(...);
extern "C" void data_020d18bc(...);
extern "C" void Thumb_020849f4(...);
extern "C" void data_020d18b4(...);
extern "C" u8 func_02045aa0(...);
extern "C" void data_020d19ec(...);
extern "C" void data_020d1a34(...);
extern "C" void func_02039278(...);

extern "C" void func_02053958(...);

extern "C" void func_020266f8(...);
extern "C" void GetGlobalContext(...);

extern "C" void a5_sound(...);
extern "C" u8 _Z11Game_IsBusyv(...);

// One 0x94-byte En_table record, only the bytes this file touches.
struct S4EnRec {
    u8 _00[2];
    u8 f02;
    u8 _03[0x17];
    u8 f1a;
    u8 _1b[0x19];
    u8 f34;
    u8 _35[0x5f];
};
extern "C" S4EnRec En_table[];
extern "C" u8* WmManager_instance(...);

extern "C" void Chan_pump(...);
extern "C" const u16 data_020d1820[];
extern "C" void En_fxTable(...);
extern "C" u32 Ent_AllocRaw(...);
extern "C" S4Ent* func_0204bdb8(...);

extern "C" void Pad_SetBlend(...);
extern "C" void data_020d1868(...);
extern "C" u8 L_02084fd0(...);
extern "C" u16 g_entTick;
extern "C" s32 L_02084ac8(...);
extern "C" void L_02084f54(...);
extern "C" u32 func_02045a8c(...);
extern "C" void Ent_RecalcBox(...);

extern "C" void func_02049eb8(...);
extern "C" void Ent_PlaySfx(...);
extern "C" void L_020849f4(...);
extern "C" void L_02083c84(...);
extern "C" s8 data_020d1844[];
extern "C" u16 g_edgeNew[];
extern "C" u32 L_020847a0(...);
extern "C" void data_020d19b8(...);

extern "C" void F_02084700(...);
extern "C" u32 Ent_IsBusy(...);
extern "C" void Ent_BeginExit(...);
extern "C" u32 Ent_GetExitState(...);
// --- helpers s4.h declares with the wrong shape (or not at all) --------------------------
extern "C" {
u32   s4_rng();                                  // 0x0208455C  thumb Rand32
void  s4_link(S4Ent* e, S4Ent* c);               // 0x0205031C  two-argument form
u32   s4_enter(S4Ent* e);                        // 0x020847A0
u32   s4_alloc(S4Ent* e, u32 a);                 // 0x020856CC
void  s4_sfx(s32 a);                             // 0x02085F80
u32   s4_4670(u32 a, u32 b);                     // 0x02084670
void  s4_4700(S4Ent* e);                         // 0x02084700
u32   s4_49c8(S4Ent* e);                         // 0x020849C8
u32   s4_4a30(S4Ent* e);                         // 0x02084A30
void  s4_4ab8(S4Ent* e, u32 a);                  // 0x02084AB8
u32   s4_6080(s32 a, s32 b, s32 c, s32 d);       // 0x02086080
void  s4_6200(S4Ent* e, u32 a);                  // 0x02086200
void  Ent_reset_all();                            // 0x020384F8 (this file)

S4Ent* fn_02076858(u32 a, u32 b, u32 c);         // 0x02076858
void  fn_02076a50(S4Ent* e, s32 a, s32 b, s32 c);// 0x02076A50
void  fn_0204fd40(S4Ent* e);                     // 0x0204FD40
void  fn_02060a70(S4Ent* e);                     // 0x02060A70
S4Ent* fn_0204bdb8(s32 a);                       // 0x0204BDB8
long long fn_0200db54(u32 a, u32 b);             // 0x0200DB54, quotient:r0 remainder:r1
void  fn_020547ec();                             // 0x020547EC
void  fn_02039278(S4Ent* e);                     // 0x02039278 (next group)
void  Ent_clear_id_pair(S4Ent* e);               // 0x02038A88 (group A)
s32   Ent_move_sel(S4Ent* e);                    // 0x020381EC (this file)
s32   Ent_slot_pick(S4Ent* e);                   // 0x020384B8 (this file)
// labels the asm transcriptions name
u32   Rand32(void);                              // 0x0208455C
void  Obj_SetTile(S4Ent* e, u8 arg);             // 0x020859E0
void  Obj_Commit(S4Ent* e);                      // 0x02085980
void  L_020847c8(S4Ent* e);                      // 0x020847C8
u32   L_020856cc(S4Ent* e, u32 arg);             // 0x020856CC
u32   Ent_InheritDir(S4Ent* e, u32 value);       // 0x0204FDF0
u32   Layout_FindNext(void);                     // 0x02045EB4
extern const void* const data_020d1448[2];      // 0x020D1448
extern const void* const data_020d1464[4];      // 0x020D1464
extern const void* const data_020d1474[4];      // 0x020D1474
extern u8 data_020d1828[8];                      // 0x020D1828
}

// --- data -----------------------------------------------------------------------------------
extern u8   g_s4_020d1432[];                     // 0x020D1432  byte pairs
extern u8   g_s4_020d1450[];                     // 0x020D1450  byte table
extern u8   g_s4_020d1458[];                     // 0x020D1458
extern "C" s16 data_020d7e58[]; // 0x020D7E58
extern void (*g_s4_020d1868[])(S4Ent* e);        // 0x020D1868  word table
extern u8   g_s4_020d18b4[4];                     // 0x020D18B4  stored by address
extern u8   g_s4_020d1a34[4];                     // 0x020D1A34  passed by address

// The +0x1c word's low two bits toggle throughout the block; a 2-bit bitfield is what produces
// the ROM's `lsl #30 / lsr #30` pair (a plain `(w >> 30) ^ 1` collapses to a single lsr).
struct Attr28 { u32 lo : 2; u32 hi : 30; };

// 0x020F26A8, this unit's .data: two 8-entry next-f71 rows (0xff = pick 0/1 at random)
u8 g_s4_020f26a8[16] = { 0, 1, 1, 1, 0, 1, 1, 0xff, 1, 0, 0, 0, 0, 1, 0, 0xff };
extern u16  g_s4_0212c5bc;                       // 0x0212C5BC
extern u8   g_s4_0212c7c8[8];                    // 0x0212C7C8  record count / flags
extern u8   g_s4_0212ceb0[];                     // 0x0212CEB0  0x94-stride records

// rom: 0x02037cb4 Ent_tick_and_dispatch
void Ent_tick_and_dispatch(S4Ent* e)
{
    s32 r;
    s32 t;

    Obj_Commit(e);
    t = e->f17;
    if (t != 0) {
        e->f17 = t - 1;
        return;
    }
    if ((g_entTick & 7) == 0)
        func_02076a50(e, 1, 1, 0x14);
    r = Ent_move_sel(e);
    if (r == 0) {
        t = e->f18 - 1;
        e->f18 = t;
        if ((t & 0xff) != 0) {
            e->f14 = 0x20;
            e->f17 = 0x3c;
            return;
        }
        e->f14 = 0xd;
        e->f17 = 0x3c;
        W(e, 0x0c) = 0x100;
        Obj_SetTile(e, 0);
        return;
    }
    if (r == 2)
        e->f17 = 0x1e;
}

// rom: 0x02037d68 Ent_walk_and_reset_children
void Ent_walk_and_reset_children(S4Ent* e)
{
    Attr28* at = (Attr28*) ((u8*) e + 0x1c);
    u32 n;
    u32 i;
    u8* rec;

    if (e->f3c != 0) {
        e->f3c = 0;
        e->f17 = 0xb4;
        func_02053958();
        func_020266f8();
        a5_sound(0x80010000);
        a5_sound(0x2e);
    }
    at->lo = at->lo ^ 1;
    if (e->f17 != 0) {
        e->f17 = e->f17 - 1;
        return;
    }
    n = g_0212c7c8[0];
    for (i = 0; i < n; i++) {
        rec = (u8*) &En_table[i];
        if ((*(u16*) (rec + 0x36) & 1) || rec[0x3c] != 0)
            return;
        if ((*(u8**) (rec + 0x28))[0x45] == 0)
            return;
    }
    for (i = 0; i < g_0212c7c8[0]; i++) {
        rec = (u8*) &En_table[i];
        *(u16*) (*(u8**) (rec + 0x28) + 0x3a) = 0;
        *(u32*) (*(u8**) (rec + 0x28) + 0x10) = 0;
        (*(u8**) (rec + 0x28))[0x2b] = 0xff;
        (*(u8**) (rec + 0x28))[0x3d] = 0x88;
        *(u16*) (rec + 0x36) &= 0xf3ff;
        Chan_pump(*(u8**) (rec + 0x28));
    }
    e->f14 = 0x24;
    e->f17 = 0x20;
    Obj_SetTile(e, 0);
    Pad_SetBlend(3, 0x10);
    func_02049eb8();
    Ent_reset_all();
}

// rom: 0x02037ed8 Ent_set_flag1_and_attach
void Ent_set_flag1_and_attach(S4Ent* e)
{
    Attr28* at = (Attr28*) ((u8*) e + 0x1c);
    S4Ent* target;

    Obj_Commit(e);
    at->lo = at->lo ^ 1;
    Ent_reset_all();
    if (e->f17 != 0) {
        e->f17 = e->f17 - 1;
        return;
    }
    target = fn_02076858(0x69, 0, 0);
    if (target == 0)
        return;
    W(target, 0x54) = (u32) e;
    e->f14 = 0x25;
    at->lo = 1;
}

// rom: 0x02037f54 func_02037f54
extern "C" void func_02037f54(S4Ent* e)
{
    MM06_SlotInitAll(e);
    Obj_Commit(e);
}

// rom: 0x02037f6c Ent_count_slots_and_advance
void Ent_count_slots_and_advance(S4Ent* e)
{
    u8 c[4];
    u8 r;
    u8 v;

    v = e->f7c;
    r = 0;
    c[0] = c[1] = c[2] = c[3] = 0;
    c[v & 3]++;
    c[(v >> 2) & 3]++;
    c[(v >> 4) & 3]++;
    if (c[1] != 0) {
        if (c[2] == 0)
            r = 1;
        else if (c[3] == 0)
            r = 2;
        else
            r = Rand32() % 3;
    }
    switch (r) {
    case 0:
        e->f14 = 0xe;
        Obj_SetTile(e, 1);
        Ent_PlaySfx(0xb2);
        break;
    case 1:
        e->f14 = 0x17;
        e->f17 = 0x3c;
        break;
    case 2:
        e->f14 = 0x1e;
        e->f17 = 0x3c;
        break;
    }
    e->f7c = (e->f7c << 2) | (r + 1);
    e->f18 = 3;
}

// rom: 0x0203808c func_0203808c
extern "C" u32 func_0203808c(S4Ent* e)
{
    S4Ent* a;
    S4Ent* b;

    a = Func_0204bcc8(e);
    if (a != 0) {
        b = func_0204bd00();
        if (b != 0) {
            a->f08 = 3;
            b->f08 = 3;
            a->f09 = 0x30;
            b->f09 = 0x30;
            a->f0b = 0;
            b->f0b = 1;
            a->f2b = 0xa0;
            b->f2b = 0x60;
            *(S4Ent**) ((u8*) a + 0x54) = e;
            *(S4Ent**) ((u8*) b + 0x54) = e;
            *(S4Ent**) ((u8*) a + 0x58) = b;
            *(S4Ent**) ((u8*) b + 0x58) = a;
            Ent_RecalcBox(e, a);
            Ent_RecalcBox(e, b);
            func_0204c178(4, a);
            func_0204c178(4, b);
            return 1;
        }
    }
    return 0;
}

// The +0x74 word is a cursor into a u16 path stream: {x, y, dir, ...}.
static inline u16 Ent_path_next(S4Ent* e)
{
    u16* p = *(u16**) ((u8*) e + 0x74);
    *(u16**) ((u8*) e + 0x74) = p + 1;
    return *p;
}

static inline void Ent_path_begin(S4Ent* e, const void* path)
{
    *(const void**) ((u8*) e + 0x74) = path;
    *(u16*) ((u8*) e + 0x78) = Ent_path_next(e);
    *(u16*) ((u8*) e + 0x7a) = Ent_path_next(e);
    e->f2b = Ent_path_next(e);
    e->f7e = 0x80;
}

// rom: 0x02038138 Ent_pick_from_table71
void Ent_pick_from_table71(S4Ent* e)
{
    u32 n;
    u32 k;
    u32 b;

    e->f14 = 0xf;
    n = Rand32();
    k = e->f71;
    b = (u32) &g_s4_020f26a8[k * 8];
    e->f71 = *(u8*) (b + (n & 7));
    if (e->f71 == 0xff)
        e->f71 = Rand32() & 1;
    k = e->f71;
    e->f70 = ((u32*) g_entSlots)[k];
}

// rom: 0x02038194 Ent_read_path3
void Ent_read_path3(S4Ent* e)
{
    Ent_path_begin(e, data_020d1464[Rand32() & 3]);
}

// rom: 0x020381ec Ent_move_sel
s32 Ent_move_sel(S4Ent* e)
{
    u8 v;
    s32 dx;
    s32 dy;
    u32 base;
    u32 h;
    u32 p;
    u32 a;
    u32 b;

    v = e->f7e;
    if (v != 0)
        e->f7e = v - 1;
    v = e->f7e;
    if ((data_020d1450[v >> 4] & g_entTick) == 0) {
        dx = H(e, 0x32);
        dy = H(e, 0x36);
        L_02086200(e, F_02086080(dx, dy, H(e, 0x78), H(e, 0x7a)));
    }
    func_0204fd40(e);
    func_02060a70(e);
    dx = (u16) H(e, 0x78) - (s16) H(e, 0x32) + 2;
    if ((u16) dx > 4)
        goto out;
    dy = (u16) H(e, 0x7a) - (s16) H(e, 0x36) + 2;
    if ((u16) dy > 4)
        goto out;
    base = W(e, 0x74);
    if (*(u16*) base == 0xffff)
        return 0;
    p = base + 2;
    W(e, 0x74) = p;
    h = *(vu16*) base;
    a = p + 2;
    b = a + 2;
    H(e, 0x78) = h;
    W(e, 0x74) = a;
    H(e, 0x7a) = *(u16*) (base + 2);
    W(e, 0x74) = b;
    e->f2b = *(u16*) (p + 2);
    e->f7e = 0x80;
    return 2;
out:
    return 1;
}

// rom: 0x020382fc Ent_spawn_sparkles
void Ent_spawn_sparkles(S4Ent* e)
{
    u32 r;
    u8* table;
    u32 i;
    u32 b;

    r = Rand32();
    table = &((u8*) data_020d1458)[r % 3 + Ent_slot_pick(e) * 4];
    for (i = 0; i < 8; i = (u16) (i + 1)) {
        S4Ent* o = func_0204bdb8(16);
        if (o != 0) {
            if (L_02084670(table, i) == 0)
                b = 0;
            else
                b = (u32) (func_0200db54(Rand32(), g_0212c7c8[0]) >> 32) + 1;
            o->f0a = b;
            o->f2b = i << 5;
            W(o, 0x54) = (u32) e;
            Ent_RecalcBox(e, o);
        }
    }
}

// rom: 0x020383bc Ent_read_path1
void Ent_read_path1(S4Ent* e)
{
    Ent_path_begin(e, data_020d1448[Rand32() & 1]);
}

// rom: 0x02038414 Ent_anim_advance
asm void Ent_anim_advance(S4Ent* e)
{
    stmfd sp!, {r3, lr}
    ldrh r3, [r0, #0x6e]
    ldrsb ip, [r0, #0x7d]
    ldr r1, =data_020d7e58
    mov r2, r3, lsl #1
    ldrsh r2, [r1, r2]
    add r1, r3, #1
    ldrb lr, [r0, #0x73]
    mov r2, r2, lsl #5
    and r3, ip, #0xff
    mov r2, r2, asr #8
    add r3, lr, r3
    add r2, r2, #0x20
    and r1, r1, #0x7f
    strb r3, [r0, #0x73]
    strb r2, [r0, #0x72]
    strh r1, [r0, #0x6e]
    ldmia sp!, {r3, pc}
}

// rom: 0x02038460 Ent_read_path3b
void Ent_read_path3b(S4Ent* e)
{
    Ent_path_begin(e, data_020d1474[Rand32() & 3]);
}

// rom: 0x020384b8 Ent_slot_pick
s32 Ent_slot_pick(S4Ent* e)
{
    u32 k;
    u32 v;
    s32 r;
    u8 b;

    k = g_s4_0212c7c8[3];
    v = e->f45;
    r = 0;
    if (g_s4_020d1432[k * 2] > v) {
        b = g_s4_020d1432[k * 2 + 1];
        r = 1;
        if (b > v)
            r = 2;
    }
    return r;
}

// rom: 0x020384f8 Ent_reset_all
void Ent_reset_all()
{
    S4Ent* rec;
    u32 n;
    u8 i;

    n = g_s4_0212c7c8[0];
    for (i = 0; i < n; i++)
        ((S4Ent*) (g_s4_0212ceb0 + i * 0x94))->f14 = 1;
    fn_020547ec();
}

// rom: 0x02038544 Ent_dispatch2
void Ent_dispatch2(S4Ent* e)
{
    u32 r;

    F_02084700(e);
    r = Ent_IsBusy(e);
    if (r != 0) {
        if ((e->f3c & 0x80) == 0 && e->f17 == 1)
            Ent_clear_id_pair(e);
        Ent_BeginExit(e, r);
        return;
    }
    ((void (**)(S4Ent*)) data_020d1868)[Ent_GetExitState(e)](e);
}

// rom: 0x020385b0 func_020385b0
extern "C" void func_020385b0(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d1880)[((unsigned char*)self)[20]](self); }

// rom: 0x020385cc Ent_f41_state
void Ent_f41_state(S4Ent* e)
{
    if (e->f45 == 0)
        Ent_clear_id_pair(e);
    if (e->f41 == 0x80) {
        u8* p = *(u8**)&e->f4c;
        u16 v = data_020d1820[p[0xa]];
        *(u16*)&e->f5c = v;
        e->f14 = 6;
        e->f17 = 0xf0;
        e->f2e = 0;
        *(u16*)&e->f3a = 0;
        if (*(u16*)&e->f6c != 0)
            (*(u16*)&e->f6c)++;
        *(u8**)&e->f58 = p;
        Obj_SetTile(e, 0);
        return;
    }
    ((void (*)(S4Ent*, void*))L_020849f4)(e, data_020d1868);
}

// rom: 0x02038660 Ent_setup_phase
void Ent_setup_phase(S4Ent* e)
{
    u32 w;
    u32 v;

    w = *(u32*) ((u8*) e + 0x1c);
    e->f2e = 2;
    *(u32*) ((u8*) e + 0x1c) = (((w & ~3u) | 1) & ~0x30u) | 0x10;
    *(u32*) ((u8*) e + 0x48) = (u32) data_020d1828;
    e->f14++;
    e->f17 = (Rand32() & 0x38) + 0x14;
    v = Layout_FindNext();
    *(u32*) ((u8*) e + 0x64) = v;
    e->f2b = Ent_InheritDir(e, v);
    Obj_SetTile(e, 0);
}

// rom: 0x020386d8 func_020386d8
extern "C" void func_020386d8(S4Ent* e)
{
    if (L_020856cc(e, 0x2000) != 0)
        return;
    Obj_Commit(e);
    if (--e->f17 != 0)
        return;
    e->f14++;
    Obj_SetTile(e, 1);
}

// rom: 0x02038728 Ent_f29_fire
void Ent_f29_fire(S4Ent* e)
{
    Obj_Commit(e);
    if (e->f29 != 0x80)
        return;
    e->f14++;
    *(u32*) ((u8*) e + 0x10) = 0x18000;
    Obj_SetTile(e, 2);
    GetGlobalContext();
    if (_Z11Game_IsBusyv() == 0)
        *(u32*) ((u8*) e + 0x64) = *(u32*) ((u8*) En_fxTable + *WmManager_instance() * 0x94);
    e->f2b = L_02084fd0(e, *(u32*) ((u8*) e + 0x64));
    L_02083c84(e);
    e->f15 = 0;
}

// rom: 0x020387b4 func_020387b4
extern "C" void func_020387b4(S4Ent* e)
{
    L_020847a0(e);
    L_020856cc(e, 0x2000);
    if (e->f15 == 0) {
        e->f15++;
        Ent_PlaySfx(0x31);
    }
    if (*(s32*) ((u8*) e + 0x10) < 0) {
        e->f14++;
        Obj_SetTile(e, 3);
    }
}

// rom: 0x02038810 func_02038810
extern "C" void func_02038810(S4Ent* e)
{
    L_020847a0(e);
    if (L_020856cc(e, 0x2000) != 0)
        return;
    e->f14++;
    Obj_SetTile(e, 4);
}

// rom: 0x0203884c func_0203884c
extern "C" void func_0203884c(S4Ent* e)
{
    Obj_Commit(e);
    if (e->f29 != 0x80)
        return;
    e->f14 = 1;
    e->f17 = (Rand32() & 0x38) + 0x14;
    Obj_SetTile(e, 0);
}

// rom: 0x0203888c Ent_main_tick
asm void Ent_main_tick(S4Ent* e)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r4, r0
    ldrh r0, [r4, #0x6c]
    ldrb r2, [r4, #0x17]
    ldrb r1, [r4, #0xa]
    cmp r0, #0
    addne r0, r0, #1
    strneh r0, [r4, #0x6c]
    sub r2, r2, #1
    ldr r0, =REGW(0x212c58c, 0x212c56c, 0x212c64c)
    strb r2, [r4, #0x17]
    mov r1, r1, lsl #1
    ldrh r1, [r0, r1]
    ldr r0, =0xcf3
    tst r1, r0
    beq _L20388e4
    and r0, r2, #0xff
    cmp r0, #8
    movlo r0, #0
    strlob r0, [r4, #0x17]
    subhs r0, r0, #8
    strhsb r0, [r4, #0x17]
_L20388e4:
    ldr r0, [r4, #0x58]
    ldrb r1, [r0, #0x14]
    cmp r1, #2
    cmpne r1, #0xf
    ldrneb r1, [r4, #0x17]
    cmpne r1, #0
    beq _L2038990
    ldrb r1, [r0, #0xa]
    mov r2, #0x94
    ldr lr, =REGW(0x212ceca, 0x212ceaa, 0x212cf8a)
    smulbb ip, r1, r2
    ldrb r5, [lr, ip]
    ldr r3, =REGW(0x212cee4, 0x212cec4, 0x212cfa4)
    mov r1, r4
    orr r5, r5, #0x80
    strb r5, [lr, ip]
    ldrb r5, [r0, #0xa]
    mov ip, #1
    smulbb r2, r5, r2
    strb ip, [r3, r2]
    bl Ent_RecalcBox
    ldr r0, =g_entTick
    ldr r5, =data_020d1844
    ldrh r2, [r0]
    ldrsh ip, [r4, #0x32]
    ldrb r1, [r4, #0x5e]
    and r2, r2, #0x1c
    mov r2, r2, asr #1
    ldrsb r2, [r5, r2]
    bic r1, r1, #3
    ldrsh r3, [r4, #0x36]
    add r2, ip, r2
    strh r2, [r4, #0x32]
    ldrh r2, [r0]
    orr r0, r1, #3
    and r1, r2, #0x1c
    mov r1, r1, asr #1
    add r1, r1, #1
    ldrsb r1, [r5, r1]
    strb r0, [r4, #0x5e]
    add r0, r3, r1
    strh r0, [r4, #0x36]
    ldmia sp!, {r3, r4, r5, pc}
_L2038990:
    ldrb r2, [r4, #0xb]
    mov r0, #0x94
    ldr r1, =REGW(0x212ceb2, 0x212ce92, 0x212cf72)
    smulbb r2, r2, r0
    ldrb r1, [r1, r2]
    cmp r1, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    ldrb r3, [r4, #0x14]
    mov r1, #2
    ldr r2, [r4, #0xc]
    add r3, r3, #1
    ldr lr, [r4, #0x58]
    strb r3, [r4, #0x14]
    strb r1, [r4, #0x2e]
    ldrb r3, [lr, #0x2a]
    ldr r1, =0x21ff
    add ip, r2, #0x40
    and r2, r3, #6
    eor r2, r2, #4
    mov r5, r2, lsl #2
    mov r3, #0x1c000
    mov r2, #0xdc
    strb r5, [r4, #0x2b]
    str ip, [r4, #0xc]
    str r3, [r4, #0x10]
    strb r2, [r4, #0x3d]
    strh r1, [r4, #0x5c]
    ldrb r2, [lr, #0xa]
    ldr r1, =REGW(0x212ceca, 0x212ceaa, 0x212cf8a)
    mov r3, #0
    mul r0, r2, r0
    strb r3, [r1, r0]
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x02038a34 Ent_phase4
void Ent_phase4(S4Ent* e)
{
    L_020847a0(e);
    if (L_020856cc(e, 0x2000) == 0) {
        e->f14 = 5;
        *(u32*) ((u8*) e + 0x0c) -= 0x40;
        e->f5e = (e->f5e & ~3) | 2;
        Obj_SetTile(e, 4);
    }
}

// rom: 0x02038a88 Ent_clear_id_pair
void Ent_clear_id_pair(S4Ent* e)
{
    S4Ent* p;
    /* ROM: ldrne/cmpne/bxeq lr -- the body runs only when BOTH operands are nonzero; the parent load is the && RHS. */
    if (W(e, 0x60) != 0 && (p = PARENT(e)) != 0) {
        if (e->f0b == 1) {
            e->f68 = 0;
            p->f0b = 0;
        }
    }
}

// rom: 0x02038ab4 func_02038ab4
extern "C" void func_02038ab4(void* e)
{
    Thumb_02084a7c(e, data_020d195c);
}

// rom: 0x02038ac8 func_02038ac8
extern "C" void func_02038ac8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d18bc)[((unsigned char*)self)[20]](self); }

// rom: 0x02038ae4 func_02038ae4
extern "C" void func_02038ae4(S4Ent* e)
{
    if (e->f14 == 3) {
        e->f14 = 1;
        *(u32*) ((u8*) e + 0x0c) = 0x80;
        e->f18 = 0x14;
    }
    Thumb_020849f4(e, data_020d195c);
}

// rom: 0x02038b1c Ent_setup_phase2
void Ent_setup_phase2(S4Ent* e)
{
    u32 w;

    w = *(u32*) ((u8*) e + 0x1c);
    *(u32*) ((u8*) e + 0x1c) = (w & ~3u) | 1;
    e->f2e = 2;
    *(u32*) ((u8*) e + 0x48) = (u32) data_020d18b4;
    Obj_SetTile(e, 0);
    e->f2a = 0;
    e->f14 = e->f14 + 1;
}

// rom: 0x02038b68 func_02038b68
extern "C" void func_02038b68(S4Ent* e)
{
    u8 r;

    e->f14++;
    e->f17 = (Rand32() & 0x30) + 0x3c;
    e->f2b = Rand32() & 0x18;
    r = func_02045aa0();
    if (r != e->f2a) {
        e->f2a = r;
        Obj_SetTile(e, r);
    }
}

// rom: 0x02038bbc Ent_pick_dir
void Ent_pick_dir(S4Ent* e)
{
    s32 t;
    s32 r;

    if (e->f18 == 0) {
        r = L_02084ac8(e, 0xc);
        if (r & 0x80) {
            e->f14 = 3;
            e->f17 = 0x10;
            *(u32*) ((u8*) e + 0x0c) = 0x1a0;
            e->f2b = r & 0x18;
            e->f2a = (r & 0x18) >> 3;
            Obj_SetTile(e, e->f2a + 4);
            return;
        }
    } else {
        e->f18--;
    }
    if (e->f17 == 0) {
        e->f14 = 1;
        return;
    }
    e->f17--;
    L_020847a0(e);
    Obj_Commit(e);
}

// rom: 0x02038c58 Ent_f17_gate
void Ent_f17_gate(S4Ent* e)
{
    u32 t;

    t = e->f17;
    if (t != 0) {
        e->f17 = t - 1;
        return;
    }
    Obj_Commit(e);
    if (L_020847a0(e) != 0)
        return;
    e->f14 = 1;
    *(u32*) ((u8*) e + 0x0c) = 0x80;
    e->f18 = 0x14;
    Obj_SetTile(e, e->f2a);
}

// rom: 0x02038cb0 func_02038cb0
extern "C" void func_02038cb0(void* e)
{
    Thumb_02084a7c(e, data_020d1a34);
}

// rom: 0x02038cc4 func_02038cc4
extern "C" void func_02038cc4(S4Ent* e)
{
    ((void (**)(S4Ent*)) ((u32*) data_020d19ec)[e->f0a])[e->f14](e);
}

// rom: 0x02038ce8 Ent_f43_pump
void Ent_f43_pump(S4Ent* e)
{
    u32 r;

    if (e->f43 != 0) {
        if (e->f14 == 2 || (e->f0a != 3 && e->f14 == 4)) {
            r = B(e, 0x14);
            e->f17 = 0;
            e->f14 = r + 1;
        }
        e->f7c = e->f3f;
        e->f3f = 6;
    }
    if (e->f15 == 0xff) {
        r = e->f2a;
        e->f14 = 2;
        e->f15 = 0;
        *(u32*) ((u8*) e + 0x10) = 0x18000;
        *(u32*) ((u8*) e + 0x0c) = 0x100;
        e->f2b = e->f3e;
        e->f3f = 6;
        Obj_SetTile(e, (r + 4) & 0xff);
        Ent_PlaySfx(0x31);
        return;
    }
    L_020849f4(e, data_020d1a34);
}

// rom: 0x02038da4 Ent_copy7c_to_3f
void Ent_copy7c_to_3f(S4Ent* e)
{
    L_02084f54(e);
    if (e->f43 == 0)
        e->f3f = e->f7c;
}

// rom: 0x02038dc4 Ent_start_move
void Ent_start_move(S4Ent* e)
{
    u32 w;

    w = *(u32*) ((u8*) e + 0x1c);
    if (e->f0a != 0)
        e->f3f = 9;
    *(u32*) ((u8*) e + 0x1c) = (w & ~3u) | 1;
    e->f2e = 6;
    e->f7d = e->f45;
    *(u32*) ((u8*) e + 0x48) = (u32) data_020d19b8;
    if (e->f0a == 3)
        e->f18 = (Rand32() & 0x7f) + 0x40;
    e->f14++;
    e->f17 = 1;
    e->f2a = 0;
    Obj_SetTile(e, 0);
    fn_02039278(e);
}

// rom: 0x02038e54 func_02038e54
extern "C" void func_02038e54(S4Ent* e)
{
    if (--e->f17 == 0) {
        e->f17 = (Rand32() & 0x1c) + 0x1e;
        func_02039278(e);
    }
    L_020847a0(e);
    Obj_Commit(e);
}

// rom: 0x02038e9c func_02038e9c
extern "C" void func_02038e9c(S4Ent* e)
{
    L_020847c8(e);
    Obj_Commit(e);
    if (L_020856cc(e, 0x1100) != 0)
        return;
    e->f14++;
    Obj_SetTile(e, e->f2a + 6);
}

// rom: 0x02038ee8 Ent_f29_start
void Ent_f29_start(S4Ent* e)
{
    u32 v;

    Obj_Commit(e);
    if ((e->f29 & 0x80) == 0)
        return;
    v = e->f3c;
    e->f14 = 1;
    e->f17 = 1;
    e->f2a = 0;
    *(u32*) ((u8*) e + 0x0c) = 0x80;
    e->f3c = v & 0xef;
    e->f3f = 9;
    Obj_SetTile(e, 0);
}

// rom: 0x02038f3c Ent_pick_sub
void Ent_pick_sub(S4Ent* e)
{
    u32 r;
    u32 x;

    r = 0;
    if (e->f18 != 0)
        e->f18--;
    else
        r = Ent_AllocRaw(e, 0x40, 0x30);
    if (r != 0) {
        e->f14 = 4;
        e->f2b = Ent_InheritDir(e, r);
        *(u32*) ((u8*) e + 0x10) = 0x1c000;
        *(u32*) ((u8*) e + 0x0c) = 0x180;
        e->f3c |= 0x10;
        e->f3f = 6;
        x = func_02045a8c(e->f2b);
        if (x != 0xff)
            e->f2a = x;
        Obj_SetTile(e, e->f2a + 4);
        Ent_PlaySfx(0x31);
        return;
    }
    if (--e->f17 == 0) {
        e->f17 = (Rand32() & 0x1c) + 0x1e;
        fn_02039278(e);
    }
    L_020847a0(e);
    Obj_Commit(e);
}

// rom: 0x0203901c Ent_f29_phase
void Ent_f29_phase(S4Ent* e)
{
    L_020847c8(e);
    L_020856cc(e, 0x1400);
    Obj_Commit(e);
    if ((e->f29 & 0x80) == 0)
        return;
    e->f14++;
    e->f17 = 0xc;
    Obj_SetTile(e, e->f2a + 8);
}

// rom: 0x02039074 Ent_f17_gate2
void Ent_f17_gate2(S4Ent* e)
{
    u32 t;

    t = e->f17;
    if (t != 0) {
        e->f17 = t - 1;
        return;
    }
    if (L_020856cc(e, 0x28000) == 0) {
        e->f14 = 3;
        e->f18 = 0x10;
        Obj_SetTile(e, e->f2a + 0xa);
        Ent_PlaySfx(0x5e);
    }
}

// rom: 0x020390d0 Ent_f18_timer
void Ent_f18_timer(S4Ent* e)
{
    u32 t;
    u32 v;

    t = e->f18;
    if (t != 0) {
        t = t - 1;
        e->f18 = t;
        if ((t & 0xff) == 0) {
            e->f14 = 4;
            e->f17 = 0x20;
            e->f18 = 0;
            e->f3f = 6;
            Obj_SetTile(e, 0xc);
            return;
        }
    }
    v = e->f17 - 1;
    e->f17 = v;
    if ((v & 0xff) == 0) {
        e->f17 = (Rand32() & 0x1c) + 0x1e;
        func_02039278(e);
    }
    L_020847a0(e);
    Obj_Commit(e);
}

// rom: 0x02039160 Ent_f29_dispatch
void Ent_f29_dispatch(S4Ent* e)
{
    u32 f;
    S4Ent* o;

    Obj_Commit(e);
    f = e->f29;
    if (f == 1) {
        if (*(u32*) ((u8*) e + 0x58) != 0)
            return;
        *(u32*) ((u8*) e + 0x58) = Ent_AllocRaw(e, e->f17, e->f17);
        if ((++e->f18 & 3) == 0)
            e->f17 += 0x20;
        return;
    }
    if (f == 2) {
        e->f29 = 0;
        o = func_0204bdb8(0);
        if (o != 0) {
            o->f2b = Rand32() & 0x1f;
            if (*(u32*) ((u8*) e + 0x58) != 0)
                o->f2b = Ent_InheritDir(e, *(u32*) ((u8*) e + 0x58));
            else
                o->f2b = Rand32() & 0x1f;
            if (e->f09 != 5)
                o->f0a = 1;
            Ent_RecalcBox(e, o);
            Ent_PlaySfx(0xc);
        }
        *(u32*) ((u8*) e + 0x58) = 0;
        return;
    }
    if (f & 0x80) {
        e->f14 = 1;
        e->f17 = 1;
        e->f18 = (Rand32() & 0x7f) + 0x40;
        e->f2a = 0;
        e->f3f = 9;
        Obj_SetTile(e, 0);
    }
}
