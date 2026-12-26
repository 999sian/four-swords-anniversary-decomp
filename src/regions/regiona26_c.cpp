// Band C: 0x0202DB30-0x0202E16C - the eight handlers that drive one 0x94-byte scene entity through
// its hit / thrown / airborne / landed states, in ascending address order.
//
// The record is the same object regiona21.cpp walks (struct Ent there), re-spelled here as
// Ent26C.  The shared header holds only the base typedefs, so every type and callee this band
// needs is declared locally below - nothing here can collide with a sibling band.
//
// 0x0202DDB8 and 0x0202DE80 gate on the same test - is the current-entity word at 0x0212C648
// still one of ours:
//     (busy && cur != slotc[idx].ent) || (!busy && cur != rec0->f28 && cur != rec0->fbc)
// which is why the ROM evaluates Game_IsBusy twice per site.  0x0202DE80 tests the same predicate a
// second time to decide whether to claim the word.
#include "regiona26.h"
#include "../region.h"
#include "regiona26_boss.h"

// The 0x94-byte record.  Only the members this band touches are named; the rest is padding so the
// offsets stay honest.  +0x70 is a u16 here: 0x0202E0EC counts it down and compares it against 0,
// which a byte field cannot express.
struct Ent26C {
    u8    pad00[0x10];
    u32   f10;       // +0x10
    u8    state;     // +0x14
    u8    f15;       // +0x15
    u8    pad16;
    u8    timer;     // +0x17
    u8    pad18[4];
    u32   flags;     // +0x1C
    u8    pad20[9];
    u8    f29;       // +0x29
    u8    pad2a;
    u8    f2b;       // +0x2B
    u8    pad2c[2];
    u8    f2e;       // +0x2E
    u8    pad2f[9];
    // +0x38 is a 32-bit counter that 0x0202DDB8 subtracts 0x8000 from, while +0x3A is the s16 the
    // same function range-checks against -64: the ROM really does load both widths out of one
    // word, so the union mirrors that instead of laying them out side by side.
    union {
        u32   f38;                     // +0x38
        struct { u16 lo; s16 f3a; } h;  // f3a at +0x3A
    } u38;
    u8    f3c;       // +0x3C
    u8    f3d;       // +0x3D
    u8    pad3e;
    u8    f3f;       // +0x3F
    u8    pad40;
    u8    f41;       // +0x41
    u8    pad42[3];
    u8    f45;       // +0x45
    u8    pad46[2];
    u32   f48;       // +0x48  draw callback / table address
    u8    pad4c[8];
    u32   f54;       // +0x54
    u32   f58;       // +0x58
    u8    pad5c[2];
    u8    f5e;       // +0x5E
    u8    pad5f[5];
    u32   f64;       // +0x64
    u8    pad68[2];
    u8    f6a;       // +0x6A
    u8    pad6b[5];
    u16   f70;       // +0x70
    u8    pad72[10];
    u8    f7c;       // +0x7C
    u8    f7d;       // +0x7D
    u8    pad7e;
    u8    f7f;       // +0x7F
};

// The 0x94-byte child 0x0204BD80 hands back.  This band writes +0x0A/+0x0B and the two links.
struct Kid26C {
    u8      pad0[0x0A];
    u8      ka;      // +0x0A
    u8      kb;      // +0x0B
    u8      pad0c[0x48];
    u32     f54;     // +0x54  owner
    u32     f58;     // +0x58  previous link
};

// The .bss tables this band reads (past the end of the ARM9 image; named via lcf_aliases):
//   0x0212C504 slot index (low byte)        0x0212C584 halfword block scanned for bit 12
//   0x0212C618 claim flag byte              0x0212C648 current-entity word
//   0x0212C7C8 live entity count            0x0212CEB0 0x94-stride per-slot record (+0x28 owner,
//   0x0212CED8 0x94-stride entity pointers              slot 0 also +0xBC second owner)
//   0x0217D384 flag byte (low 7 bits compared with 6)

// --- callees (exact dsd symbol names) ---------------------------------------------------------
EXTERN_C_DECL void    func_0202e58c(Ent26C* e);                         // 0x0202E58C
EXTERN_C_DECL void    MM06_SlotInitAll(void);                           // 0x020547EC
EXTERN_C_DECL u32     Layout_FindNext(int n);                           // 0x02045EB4
EXTERN_C_DECL void*   GetGlobalContext(void);                           // 0x0208DA4C
EXTERN_C_DECL s32     _Z11Game_IsBusyv(void* ctx);                      // 0x0208DE54 Game_IsBusy
EXTERN_C_DECL void    func_02049f0c(int n);                             // 0x02049F0C
EXTERN_C_DECL void    func_02049eb8(void);                              // 0x02049EB8
EXTERN_C_DECL u8*     WmManager_instance(void);                         // 0x02093B5C
EXTERN_C_DECL void    func_0205396c(void);                              // 0x0205396C
EXTERN_C_DECL void    Msg_StartBank(void);                              // 0x02026720
EXTERN_C_DECL void    a5_sound(int id);                                 // 0x02076FE0
EXTERN_C_DECL Kid26C* func_0204bd80(u32 n);                             // 0x0204BD80
EXTERN_C_DECL void    Ent_RecalcBox(Ent26C* e, Kid26C* k);              // 0x0205031C
// 0x0204FDF0 takes three arguments (it pushes {r0,r1,r2,r3} and reads r2 as an s8).
EXTERN_C_DECL u32     Ent_InheritDir(Ent26C* e, u32 v, s32 d);          // 0x0204FDF0
EXTERN_C_DECL void    func_0202e6b4(Ent26C* e, u32 v);                  // 0x0202E6B4
EXTERN_C_DECL void    func_0202db30(Ent26C* e);
EXTERN_C_DECL void    func_0202db98(Ent26C* e);
EXTERN_C_DECL void    func_0202dc74(Ent26C* e);
EXTERN_C_DECL void    func_0202dd14(Ent26C* e);
EXTERN_C_DECL void    func_0202ddb8(Ent26C* e);
EXTERN_C_DECL void    func_0202de80(Ent26C* e);
EXTERN_C_DECL void    func_0202e0b8(Ent26C* e);
EXTERN_C_DECL void    func_0202e0ec(Ent26C* e);
EXTERN_C_DECL void    L_02085980(...);    // Obj_Commit (Thumb)
EXTERN_C_DECL void    L_020859e0(...);    // Obj_SetTile (Thumb)
EXTERN_C_DECL void    func_02085f80(...); // Ent_PlaySfx (Thumb)
EXTERN_C_DECL void    L_020849f4(...);
EXTERN_C_DECL void    L_02086200(...);
EXTERN_C_DECL void    L_020847f8(...);
EXTERN_C_DECL u8      data_020d0038[];
EXTERN_C_DECL u8      g_0212c7c8;
// 0x94-byte per-slot record at 0x0212CEB0.
struct Slot26C { u8 pad0[8]; u16 f8; u8 pad0a[0x1e]; Ent26C* ent; u8 pad2c[0x68]; };
EXTERN_C_DECL Slot26C g_0212ceb0[];
// 0x0212CED8 is g_0212ceb0[0].ent, addressed by the ROM through its own pool word.
struct EntPtr26C { u32 ent; u8 pad[0x90]; };
EXTERN_C_DECL EntPtr26C g_0212ced8[];
EXTERN_C_DECL u8      data_020cffbc[];
EXTERN_C_DECL u8      data_0217d384[];
EXTERN_C_DECL u16     g_0212c584[];
EXTERN_C_DECL u8      g_0212c504;   // slot index
EXTERN_C_DECL u32     g_0212c648;   // current-entity word
EXTERN_C_DECL u8      g_0212c618;   // claim flag

// Is the current-entity word still someone else's (see the header comment)?
#define ENT26C_NOT_OURS(ctx) \
    ((_Z11Game_IsBusyv(ctx) && g_0212c648 != g_0212ced8[g_0212c504].ent) \
     || (!_Z11Game_IsBusyv(ctx) && g_0212c648 != (u32)g_0212ceb0[0].ent && g_0212c648 != (u32)g_0212ceb0[1].ent))

// rom: 0x0202db30 func_0202db30 (Ent_Hit)
// The ROM's `blx .L_020849f4` targets a dsd label no C identifier can name.
void func_0202db30(Ent26C* e)
{
    if (e->f7c != 0 && e->f41 == 0x96) {
        e->f3d = 0x3c;
        e->f7c--;
        e->f7f = 7;
        e->f10 = 0x8000;
        e->f7d = 0;
        L_020859e0(e, 0);
        func_02085f80(0x80);
    }
    L_020849f4(e, data_020d0038);
}

// rom: 0x0202db98 func_0202db98 (Ent_Thrown)
void func_0202db98(Ent26C* e)
{
    e->state = 1;
    e->f2e = 8;
    e->u38.h.f3a = -0x20;
    e->f3c |= 0x10;
    e->f48 = (u32)data_020cffbc;
    e->flags = (e->flags & ~3) | 1;
    e->flags = (e->flags & ~0x30) | 0x20;
    e->flags = (e->flags & ~0xc000) | 0x4000;
    e->flags = (e->flags & ~0xc0000000) | 0x40000000;
    e->f5e = (e->f5e & ~3) | 3;
    e->f6a = 1;
    e->f64 = Layout_FindNext(8);
    if (_Z11Game_IsBusyv(GetGlobalContext())) {
        switch (g_0212c7c8) {
        case 2: e->f45 = 0x4c; break;
        case 3: e->f45 = 0x60; break;
        case 4: e->f45 = 0x80; break;
        }
    }
    L_020859e0(e, 5);
    MM06_SlotInitAll();
}

// rom: 0x0202dc74 func_0202dc74 (Ent_Clear)
void func_0202dc74(Ent26C* e)
{
    u8 i;
    for (i = 0; i < g_0212c7c8; i++) {
        if (g_0212ceb0[i].ent->u38.h.f3a == 0) {
            g_0212ceb0[i].f8 = 0;
            g_0212ceb0[i].ent->f2b = 0xff;
        }
    }
    MM06_SlotInitAll();
    L_02085980(e);
    if (e->f29 & 0x80) {
        e->state = 2;
        e->f15 = 0;
        e->timer = 5;
        func_02049f0c(0x193);
    }
}

// rom: 0x0202dd14 func_0202dd14 (Ent_Wait)
// The counter is a u16 (the ROM's lsl #16 / lsr #16 pair on the increment).
void func_0202dd14(Ent26C* e)
{
    u16 i;
    MM06_SlotInitAll();
    if (e->timer != 0) {
        e->timer--;
        return;
    }
    if (e->f15 == 0) {
        if ((data_0217d384[0] & 0x7f) != 6) return;
        func_02049eb8();
        e->f15 = 1;
        return;
    }
    for (i = 0; i < g_0212c7c8; i++) {
        if (g_0212c584[i] & 0x1000) return;
    }
    e->state = 3;
}

// rom: 0x0202ddb8 func_0202ddb8 (Ent_Fall)
void func_0202ddb8(Ent26C* e)
{
    void* ctx = GetGlobalContext();
    if (ENT26C_NOT_OURS(ctx)) {
        MM06_SlotInitAll();
    }
    e->u38.f38 -= 0x8000;
    if (e->u38.h.f3a == -0x40) {
        e->state = 4;
        e->timer = 0x32;
        e->f3f = 1;
        L_020859e0(e, 0);
    }
}

// FloatBoss_GrowParts, the end of the boss's entrance: its three parts grow one after the other, then the fight
// starts: the camera goes back to the local player, the HUD comes on and the boss music plays. The players are held
// still (MM06_SlotInitAll) for as long as the camera isn't on one of them.
// Fields used here: f54 the boss's first part, f58 its latest, f7c how many it has. On a part: ka its number,
// kb set on the first, f54 the boss, f58 the part that comes after it.
void func_0202de80(Ent26C* boss)
{
    Kid26C* part;
    void* context = GetGlobalContext();
    if (ENT26C_NOT_OURS(context)) {
        MM06_SlotInitAll();
    }
    switch (--boss->timer) {
    case FLOAT_BOSS_PART_1_TIME:
        part = func_0204bd80(ENTITY_BOSS_PART);
        if (part) {
            part->kb = 1;
            Ent_RecalcBox(boss, part);      // puts it where the boss is
            part->f54 = (u32)boss;
            boss->f54 = (u32)part;
            boss->f58 = (u32)part;
            boss->f7c++;
        }
        break;
    case FLOAT_BOSS_PART_2_TIME:
        part = func_0204bd80(ENTITY_BOSS_PART);
        if (part) {
            part->ka = 1;
            Ent_RecalcBox(boss, part);
            part->f54 = (u32)boss;
            ((Kid26C*)boss->f58)->f58 = (u32)part;
            boss->f58 = (u32)part;
            boss->f7c++;
        }
        break;
    case FLOAT_BOSS_PART_3_TIME:
        part = func_0204bd80(ENTITY_BOSS_PART);
        if (part) {
            part->ka = 2;
            Ent_RecalcBox(boss, part);
            part->f54 = (u32)boss;
            ((Kid26C*)boss->f58)->f58 = (u32)part;
            boss->f7c++;
        }
        boss->state = FLOAT_BOSS_READY;
        boss->timer = FLOAT_BOSS_READY_TIME;
        context = GetGlobalContext();
        if (ENT26C_NOT_OURS(context)) {
            if (_Z11Game_IsBusyv(context)) g_0212c648 = g_0212ced8[g_0212c504].ent; else g_0212c648 = g_0212ced8[*WmManager_instance()].ent;
            g_0212c618 = 1;
            func_0205396c();
            Msg_StartBank();
            a5_sound(FLOAT_BOSS_MUSIC);
        }
        break;
    }
    L_02085980(boss);
}

// rom: 0x0202e0b8 func_0202e0b8 (Calls_fn_0202e6b4)
// Formerly src/trivial/gen/t0_020.c's Calls_fn_0202e6b4: decrement +0x17, on zero clear +0x2e and
// call 0x0202E6B4, then commit the object.
void func_0202e0b8(Ent26C* e)
{
    if (--e->timer == 0) {
        e->f2e = 0;
        func_0202e6b4(e, 0);
    }
    L_02085980(e);
}

// rom: 0x0202e0ec func_0202e0ec (Ent_Recover)
void func_0202e0ec(Ent26C* e)
{
    e->f70--;
    if (e->f70 != 0) {
        if (--e->timer == 0) {
            e->timer = 4;
            L_02086200(e, Ent_InheritDir(e, e->f64, 4));
        }
        func_0202e58c(e);
        L_020847f8(e);
    } else {
        e->state = 7;
        e->timer = 0x3c;
    }
    L_02085980(e);
}
