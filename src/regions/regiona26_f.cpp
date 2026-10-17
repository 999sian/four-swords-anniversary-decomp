// Cluster band F: 0x0202F29C-0x0202FD78 -- the eight-direction sprite / four-way link driver.
//
// Fourteen ARM functions over one 0x94-stride record.  They rotate an entity through eight
// facing directions: f2a holds the current direction index, f2b the raw 5-bit angle, f74[8]
// eight packed nibble pairs (one per direction) and f7c a word with one 3-bit field per
// direction.  0x0202F29C / 0x0202F498 advance the angle; 0x0202F554 writes the accumulated
// offset back into the *link partner* at +0x58.
//
// regiona26.h carries only the shared typedefs, so every record layout, data global and callee
// prototype this band needs is declared here, under the a26f_ prefix.
#define EXTERN_C_DECL extern "C"

#include "regiona26.h"
#include "../region.h"

extern "C" void data_020d0340(...);
extern "C" void data_020d05d4(...);
extern "C" void Layout_ResolveHits(...);

extern "C" void data_020d02f4(...);
extern "C" void Ent_Free(...);
extern "C" void Thumb_02084a7c(...);
extern "C" void data_020d05ec(...);
extern "C" void Thumb_020849f4(...);
extern "C" void data_020d0574(...);
extern "C" void data_020d06d4(...);
extern "C" void data_020d0694(...);

extern "C" void L_0208ae78(void* p);              // 0x0208AE78 (Thumb)

extern "C" void data_020d06e8(...);

extern "C" void L_020849f4(void* p, void* tab);   // 0x020849F4 (Thumb)

extern "C" void data_020d04e8(...);

extern "C" s32 _Z11Game_IsBusyv(void* ctx);

extern "C" u8* WmManager_instance(void);

extern "C" void data_020d04f4(...);

extern "C" u8 L_02084fd0(void* p);               // 0x02084FD0 (Thumb)

extern "C" void data_020d04ec(...);

extern "C" void* Ent_AllocRaw(void* p, u8 a, u8 b);  // 0x02084F98 (Thumb)

extern "C" u8 Ent_InheritDir(void* e, void* target);

extern "C" u16 g_entTick;   // 0x0212C5BC

extern "C" void data_020d0348(...);

extern "C" void data_020d032e(...);

extern "C" void Obj_SetTile(void* p, u8 tile);   // 0x020859E0 (Thumb)
extern "C" void Obj_Commit(void* p);             // 0x02085980 (Thumb)
extern "C" void L_02084794(void* p);             // 0x02084794 (Thumb)
extern "C" void F_02084700(void* p);             // 0x02084700 (Thumb)
extern "C" u32  Ent_GetExitState(void* p);       // 0x02084A30 (Thumb)
extern "C" void L_0208ae30(void* p);             // 0x0208AE30 (Thumb)
extern "C" void L_020847f8(void* p);             // 0x020847F8 (Thumb)
extern "C" u32  L_020847b0(void* p);             // 0x020847B0 (Thumb)
extern "C" s32  L_020847a0(void* p);             // 0x020847A0 (Thumb)
extern "C" s32  L_02084ac8(void* p, s32 n);      // 0x02084AC8 (Thumb)

// The 0x94-stride record the fourteen drive.  Same base layout as the Ent of regiona21.h; only
// the fields this band touches are named.
struct Ent26F {
    u8      pad00[4];
    u32     f04;       // +0x04  0x0202F36C frees the record once its partner's is zero
    u8      pad08[2];
    u8      kind;      // +0x0A  byte selector; 1 picks one draw callback, anything else another
    u8      pad0b;
    u32     arg;       // +0x0C  set to 0x100 or 0x60 by 0x0202FCF4
    u8      pad10[4];
    u8      state;     // +0x14
    u8      pad15[2];
    u8      timer;     // +0x17
    u8      timer2;    // +0x18
    u8      pad19[3];
    union {
        u32 flags;     // +0x1C
        struct { u32 p0 : 14; u32 f14 : 2; u32 p16 : 14; u32 f30 : 2; } fb;
    };
    u8      pad20[9];
    u8      f29;       // +0x29
    u8      f2a;       // +0x2A  current direction index, compared against (f2b+4)&0x1C >> 2
    u8      f2b;       // +0x2B  direction, 0..0x1F
    u8      pad2c[2];
    u8      f2e;       // +0x2E
    u8      pad2f[3];
    s16     x;         // +0x32
    u8      pad34[2];
    s16     y;         // +0x36
    u8      pad38[2];
    s16     f3a;       // +0x3A  written as a halfword by 0x0202FCB0
    u8      f3c;       // +0x3C  0x80 is set into it by 0x0202F640
    u8      pad3d[4];
    u8      f41;       // +0x41  the 0x80 branch selector
    u8      f42;       // +0x42
    u8      f43;       // +0x43
    u8      pad44[4];
    u32     draw;      // +0x48  the draw callback pointer
    void*   f4c;       // +0x4C  the record 0x0202FB8C treats as an Ent26F
    u16     f50;       // +0x50
    u8      pad52[2];
    Ent26F* partner;   // +0x54
    Ent26F* side;      // +0x58  the record whose f74/f7c this one patches
    u16     f5c;       // +0x5C  0x0202FB8C writes 0x1AA ^ bit here
    u8      f5e;       // +0x5E
    u8      pad5f[5];
    u32     f64;       // +0x64
    u8      pad68[8];
    // +0x70 is stored as a halfword by 0x0202F498 and read as a byte by 0x0202FA80, while
    // +0x71 is an independent counter, so the halfword has to cover both bytes.
    union {
        u16 f70;                          // +0x70 as a halfword
        struct { u8 b70; u8 f71; } b;     // b70 at +0x70, f71 at +0x71
    } u70;
    u16     f72;       // +0x72
    u8      f74[8];    // +0x74..+0x7B  the eight per-direction nibble pairs
    // +0x7C is a word with one 3-bit field per direction; the signed step is its +1 byte.
    union {
        u32 f7c;
        struct { u8 lo; s8 f7d; } b;     // f7d at +0x7D
    } u7c;
    u8      pad7e[2];
};

// The 0x94-stride record at 0x0212CEB0, indexed by a player id (0x0202FB8C).
struct Rec26F {
    u8      pad00[0x26];
    u8      r26;       // +0x26  nonzero sends 0x0202FB8C straight to its tail call
    u8      pad27[0x0F];
    u16     r36;       // +0x36  tested against 0x0C80
    u8      pad38[0x5C];
};

// The 0x94-stride live-entity pointer table at 0x0212CED8.
struct Slot26F {
    void*   ent;
    u8      pad[0x90];
};

// 0x020D0348 / 0x020D032E / 0x020D0574 / 0x020D0694 are not loaded: each is an immediate address
// parked in the literal pool and stored straight into Ent26F::draw.
#define A26F_CB_0348 0x020D0348u
#define A26F_CB_032E 0x020D032Eu
#define A26F_CB_0574 0x020D0574u
#define A26F_CB_0694 0x020D0694u

// --- data ------------------------------------------------------------------------------------
extern "C" Rec26F En_table[];     // 0x0212CEB0  stride 0x94
extern "C" Slot26F En_fxTable[];  // 0x0212CED8  stride 0x94
// 0x020D04E8 is read with an asr #3 addressing shift, so its element stride is 8 bytes.
extern u8      a26f_dir_04e8[];  // 0x020D04E8  8-byte stride, indexed by (side->f2b+4)&0x18
extern s8      a26f_step_02f4[]; // 0x020D02F4  ldrsb after Rand32() & 1
extern u8      a26f_tab_04f4[];  // 0x020D04F4  indexed by Rand32() & 3
extern u8      a26f_tab_04ec[];  // 0x020D04EC  indexed by timer >> 4
// The ROM materialises 0x020D04EC twice (once per func_02084F98 call site), so it occupies two
// literal-pool slots.  Two names, or mwcc folds them into one and every later slot shifts.
extern u8      a26f_tab_04ec2[]; // 0x020D04EC
typedef void (*A26FHandler)(void*);
extern A26FHandler a26f_disp_06e8[];  // 0x020D06E8  indexed by func_02084a30's result
extern u16     a26f_w_c5bc;      // 0x0212C5BC  read twice in 0x0202F498 and twice in 0x0202F554
// 0x021348AC (bss; LCF alias data_021348ac) is two words: the last seen player id and a 90-tick
// cooldown.  Both are written through the same base register, so they are spelled as one object.
struct Cfg26F348AC {
    u32 seen;     // +0x00
    u32 timer;    // +0x04
};
extern "C" Cfg26F348AC data_021348ac;

// --- callees ---------------------------------------------------------------------------------
EXTERN_C_DECL u32   Rand32(void);                              // 0x0208455C
EXTERN_C_DECL void  func_020859e0(void* p, u8 arg);             // 0x020859E0
EXTERN_C_DECL void  func_02085980(void* p);                     // 0x02085980
EXTERN_C_DECL s32   func_020847a0(void* p);                     // 0x020847A0, tested against 0
EXTERN_C_DECL u32   func_020847b0(void* p);                     // 0x020847B0
EXTERN_C_DECL void  func_02084700(void* p);                     // 0x02084700
EXTERN_C_DECL void  func_020847f8(void* p);                     // 0x020847F8
EXTERN_C_DECL u32   func_02084a30(void* p);                     // 0x02084A30
EXTERN_C_DECL s32   func_02084ac8(void* p, s32 n);              // 0x02084AC8
EXTERN_C_DECL void* func_02084f98(void* p, u8 a, u8 b);         // 0x02084F98
EXTERN_C_DECL u8   func_02084fd0(void* p);                      // 0x02084FD0
EXTERN_C_DECL void  func_020849f4(void* p, void* tab);           // 0x020849F4
EXTERN_C_DECL void* GetGlobalContext(void);                     // 0x0208DA4C
EXTERN_C_DECL s32   func_0208de54(void* ctx);                   // 0x0208DE54
EXTERN_C_DECL void  func_0208ae30(void* p);                     // 0x0208AE30
EXTERN_C_DECL void  func_0208ae78(void* p);                     // 0x0208AE78
EXTERN_C_DECL u8*   func_02093b5c(void);                        // 0x02093B5C
EXTERN_C_DECL void* func_02045bd4(void* p, int a, int b);        // 0x02045BD4
EXTERN_C_DECL u8   func_0204fdf0(void* p, u32 v);               // 0x0204FDF0
EXTERN_C_DECL u32   func_02030108(void);                     // 0x02030108
EXTERN_C_DECL void  func_020300b4(void* p, u32 a);               // 0x020300B4

// Defined out of the top so every caller can reach them; all are in this file.
void EntF_WriteBack(Ent26F* e);
void EntF_Step(Ent26F* e, u32 n);
void EntF_Reset(Ent26F* e);

// rom: 0x0202f29c EntF_Advance
void EntF_Advance(Ent26F* e)
{
    e->timer = e->timer - 1;
    if (e->timer == 0) {
        e->timer = 4;
        e->timer2 = e->timer2 - 1;
        if (e->timer2 == 0) {
            e->timer2 = 8;
            e->u7c.b.f7d = ((s8*)data_020d02f4)[Rand32() & 1];
        }
        s32 a = e->f2b + e->u7c.b.f7d;
        e->f2b = a & 31;
        u8 d = ((e->f2b + 4) & 28) >> 2;
        if (d != e->f2a) {
            e->f2a = d;
            Obj_SetTile(e, d);
        }
    }
    if (L_020847b0(e)) {
        s32 t = (e->f2b + 4) & 28;
        e->f2a = t >> 2;
        Obj_SetTile(e, (u8)e->f2a);
    }
    Obj_Commit(e);
}

// rom: 0x0202f36c Calls_fn_0204be88_0202f36c
extern "C" void func_0202f36c(Ent26F* e)
{
    if (e->partner->f04 != 0) {
        Ent26F* p;
        ((void (**)(Ent26F*))data_020d0340)[e->state](e);
        p = e->partner;
        e->fb.f30 = p->fb.f30;
        e->fb.f14 = p->fb.f14;
        e->f50 = p->f50;
    } else {
        Ent_Free(e);
    }
}

// rom: 0x0202f3e4 EntF_Init
asm void EntF_Init(Ent26F* e)
{
    stmfd sp!, {r3, lr}
    ldrb r1, [r0, #0xa]
    mov ip, #0x88
    ldr r2, [r0, #0x1c]
    cmp r1, #1
    ldreq r1, =data_020d0348
    bic r2, r2, #3
    mov r3, #1
    ldrne r1, =data_020d032e
    orr r2, r2, #1
    strb r3, [r0, #0x14]
    str r2, [r0, #0x1c]
    str r1, [r0, #0x48]
    ldrb r2, [r0, #0x5e]
    ldrb r1, [r0, #0xa]
    ldr r3, [r0, #0x54]
    strb ip, [r0, #0x74]
    mov r1, r1, lsl #3
    strb ip, [r0, #0x75]
    strb ip, [r0, #0x76]
    strb ip, [r0, #0x77]
    strb ip, [r0, #0x78]
    strb ip, [r0, #0x79]
    strb ip, [r0, #0x7a]
    strb ip, [r0, #0x7b]
    bic r2, r2, #3
    ldrb lr, [r3, #0x2a]
    orr ip, r2, #1
    and r1, r1, #0xff
    orr r2, lr, lr, lsl #4
    orr r2, r2, lr, lsl #8
    orr r2, r2, lr, lsl #12
    orr r3, r2, lr, lsl #16
    add r2, lr, r1
    orr r1, r3, lr, lsl #20
    orr r1, r1, lr, lsl #24
    orr r3, r1, lr, lsl #28
    and r1, r2, #0xff
    strb ip, [r0, #0x5e]
    str r3, [r0, #0x7c]
    strb r2, [r0, #0x2a]
    dcd REGW(0xfa015954, 0xfa015954 - 8, 0xfa015954 - 0x19) // blx Obj_SetTile
    ldmia sp!, {r3, pc}
}

// rom: 0x0202f498 EntF_Turn
void EntF_Turn(Ent26F* e)
{
    s16 x = e->x;
    s16 y = e->y;
    e->u70.f70 = x;
    e->f72 = y;
    u8 v = e->f74[(g_entTick + 1) & 7];
    x = x + (s8)((v & 0x0f) - 8);
    y = y + (s8)(((v & 0xf0) >> 4) - 8);
    e->x = x;
    e->y = y;
    u32 sh = ((g_entTick + 1) & 7) * 4;
    u8 d = ((e->u7c.f7c >> sh) & 7) + (e->kind << 3);
    if (d != e->f2a) {
        e->f2a = d;
        Obj_SetTile(e, d);
    }
    if (e->kind != 3) {
        EntF_WriteBack(e);
    }
    Obj_Commit(e);
}

// rom: 0x0202f554 EntF_WriteBack
asm void EntF_WriteBack(Ent26F* e)
{
    stmfd sp!, {r3, r4, r5, lr}
    ldr r1, [r0, #0x58]
    cmp r1, #0
    ldmeqfd sp!, {r3, r4, r5, pc}
    ldr r2, =g_entTick
    ldrsh r5, [r0, #0x32]
    ldrh r4, [r0, #0x70]
    ldrh r3, [r2]
    ldrsh lr, [r0, #0x36]
    ldrh ip, [r0, #0x72]
    sub r4, r5, r4
    add r4, r4, #8
    sub ip, lr, ip
    add ip, ip, #8
    and r3, r3, #7
    and r4, r4, #0xf
    mov ip, ip, lsl #0x1c
    add r4, r4, ip, lsr #24
    add r1, r1, r3
    strb r4, [r1, #0x74]
    ldrh r1, [r2]
    ldr r2, [r0, #0x58]
    ldrb r0, [r0, #0x2a]
    mov r1, r1, lsl #0x1d
    mov r1, r1, lsr #0x1b
    and ip, r1, #0xff
    mov r1, #0xf
    mvn r3, r1, lsl ip
    ldr r1, [r2, #0x7c]
    and r0, r0, #7
    and r1, r3, r1
    orr r0, r1, r0, lsl ip
    str r0, [r2, #0x7c]
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x0202f5e0 Tail_fn_02084a7c_0202f5e0
extern "C" void func_0202f5e0(Ent26F* e)
{
    ((void (*)(Ent26F*, void*))Thumb_02084a7c)(e, (void*)data_020d05d4);
}

// rom: 0x0202f5f4 Tail_fn_02045cb0
extern "C" void func_0202f5f4(Ent26F* e)
{
    if (e->state != 0) {
        Layout_ResolveHits(e, 0x80);
    }
    ((void (**)(Ent26F*))data_020d05ec)[e->state](e);
}

// rom: 0x0202f62c Tail_fn_020849f4_0202f62c
extern "C" void func_0202f62c(Ent26F* e)
{
    ((void (*)(Ent26F*, void*))Thumb_020849f4)(e, (void*)data_020d05d4);
}

// rom: 0x0202f640 EntF_SpawnLink
void EntF_SpawnLink(Ent26F* e)
{
    
    Ent26F* s = (Ent26F*)func_02045bd4(e, 6, 0);
    if (s == 0) {
        return;
    }
    s->partner = e;
    e->side = s;
    e->flags = (e->flags & ~3u) | 1u;
    e->f2e = 5;
    e->f3c = e->f3c | 0x80;
    e->draw = (u32)data_020d0574;
    EntF_Reset(e);
    e->f2a = 0xff;
    e->f2b = Rand32() & 0x18;
    e->f64 = 0;
    data_021348ac.timer = 0;
    data_021348ac.seen = 0;
}

// rom: 0x0202f6cc EntF_Poll
void EntF_Poll(Ent26F* e)
{
    void* ctx;
    u8 t;
    EntF_Step(e, 0);
    ctx = GetGlobalContext();
    if (!_Z11Game_IsBusyv(ctx)) {
        if (data_021348ac.seen != *WmManager_instance()) {
            data_021348ac.seen = *WmManager_instance();
            data_021348ac.timer = 90;
        }
    }
    if (data_021348ac.timer != 0) {
        data_021348ac.timer = data_021348ac.timer - 1;
    }
    e->timer = e->timer - 1;
    if (e->timer == 0) {
        e->state = 2;
        e->timer = ((u8*)data_020d04f4)[Rand32() & 3];
        if (e->f64 != 0) {
            e->f2b = (L_02084fd0(e) + 4) & 0x18;
            return;
        }
        e->f2b = Rand32() & 0x18;
        return;
    }
    if (!_Z11Game_IsBusyv(ctx)) {
        t = ((u8*)data_020d04ec)[e->timer >> 4];
        e->f64 = (u32)Ent_AllocRaw(e, t, t);
        if (e->f64 == 0 || data_021348ac.timer == 0) {
            e->f64 = (u32)En_fxTable[*WmManager_instance()].ent;
        }
        if (e->f64 != 0) {
            e->f2b = (Ent_InheritDir(e, (void*)e->f64) + 4) & 0x18;
        }
    }
    if (e->f64 == 0) {
        t = ((u8*)data_020d04ec)[e->timer >> 4];
        e->f64 = (u32)Ent_AllocRaw(e, t, t);
        if (e->f64 != 0) {
            e->f2b = (Ent_InheritDir(e, (void*)e->f64) + 4) & 0x18;
        }
    }
}

// rom: 0x0202f868 EntF_Tick
void EntF_Tick(Ent26F* e)
{
    void* ctx = GetGlobalContext();
    if (!_Z11Game_IsBusyv(ctx)) {
        if (data_021348ac.seen != *WmManager_instance()) {
            data_021348ac.seen = *WmManager_instance();
            data_021348ac.timer = 90;
        }
    }
    if (data_021348ac.timer != 0) {
        data_021348ac.timer = data_021348ac.timer - 1;
    }
    EntF_Step(e, 16);
    if (e->u70.b.f71 != 0) {
        e->u70.b.f71 = e->u70.b.f71 - 1;
    }
    if (L_020847a0(e) == 0) {
        e->timer = 1;
    }
    e->timer = e->timer - 1;
    if (e->u70.b.f71 == 0) {
        s32 r = L_02084ac8(e, 16);
        if (r & 0x80) {
            if (!_Z11Game_IsBusyv(ctx)) {
                if (data_021348ac.timer != 0) {
                    return;
                }
                e->state = 3;
                e->timer = 16;
                e->timer2 = 1;
                e->f2b = (Ent_InheritDir(e, (void*)e->f64) + 4) & 0x18;
                return;
            }
            e->state = 3;
            e->timer = 16;
            e->timer2 = 1;
            e->f2b = r & 0x18;
            return;
        }
    }
    if (e->timer == 0) {
        EntF_Reset(e);
    }
}

// rom: 0x0202f9b4 Calls_fn_0202fa80_0202f9b4
extern "C" void func_0202f9b4(Ent26F* e)
{
    EntF_Step(e, 0);
    if (e->timer2 & 2) {
        e->state = 4;
        Obj_SetTile(e, e->f2a + 0x20);
    }
}

// rom: 0x0202f9f0 EntF_Flag
void EntF_Flag(Ent26F* e)
{
    if (e->timer2 & 2) {
        Obj_Commit(e);
        if (e->f29 & 0x20) {
            e->timer2 = e->timer2 & 0xfd;
            e->f29 = e->f29 & 0x0f;
        }
    }
    if (e->timer2 & 0x80) {
        e->state = 5;
        e->f2a = 0xff;
        EntF_Step(e, 0);
    }
}

// rom: 0x0202fa50 Calls_fn_0202fa80_0202fa50
extern "C" void func_0202fa50(Ent26F* e)
{
    EntF_Step(e, 0);
    if (e->timer2 == 0) {
        EntF_Reset(e);
        e->u70.b.f71 = 0x78;
    }
}

// rom: 0x0202fa80 EntF_Step
void EntF_Step(Ent26F* e, u32 n)
{
    u8 v = ((u8*)data_020d04e8)[((e->side->f2b + 4) & 0x18) >> 3];
    if (v == e->u70.b.b70 && (e->f2b >> 3) == e->f2a) {
        return;
    }
    e->u70.b.b70 = v;
    e->f2a = e->f2b >> 3;
    Obj_SetTile(e, e->u70.b.b70 + (n + (e->f2a << 2)));
}

// rom: 0x0202fae8 EntF_Reset
void EntF_Reset(Ent26F* e)
{
    e->state = 1;
    e->timer = 0x3c;
    e->timer2 = 0;
}

// rom: 0x0202fb04 EntF_Dispatch
void EntF_Dispatch(Ent26F* e)
{
    u32 k;
    F_02084700(e);
    k = Ent_GetExitState(e);
    ((void (**)(Ent26F*))data_020d06e8)[k](e);
    L_0208ae30(e);
    u32 c = e->flags;
    c = (c & ~0xC0000000u) | 0x40000000u;
    c = (c & ~0xC000u) | 0x4000u;
    e->flags = c;
    if (k == 0 && e->state == 4) {
        e->f2e = 0;
    } else {
        e->f2e = 4;
    }
}

// rom: 0x0202fb70 Dispatch_14_0202fb70
extern "C" void func_0202fb70(Ent26F* e)
{ typedef void (*StateHandler)(Ent26F*); ((StateHandler*)data_020d06d4)[((unsigned char*)e)[20]](e); }

// rom: 0x0202fb8c EntF_Contact
void EntF_Contact(Ent26F* e)
{
    if (e->f41 == 0x80) {
        Ent26F* o = (Ent26F*)e->f4c;
        Rec26F* r = &En_table[o->kind];
        if (r->r26 == 0 && !(r->r36 & 0xc80)) {
            e->side = o;
            e->f5c = 0x1aa ^ (1 << (o->kind * 2 + 1));
            e->state = 4;
            e->u70.f70 = 0x1e;
            e->f72 = 0x78;
            Obj_SetTile(e, 6);
        }
    } else {
        if (e->state == 4) {
            e->state = 1;
            e->f5c = 0x21ff;
            e->f50 |= 0xc000;
            L_0208ae78(e);
        }
        e->f42 = 0x18;
        Obj_SetTile(e, (e->f2b >> 4) + 4);
    }
    L_020849f4(e, (void*)data_020d06e8);
}

// rom: 0x0202fc74 Tiny_3C_0202fc74
extern "C" void func_0202fc74(Ent26F* e)
{
    Obj_Commit(e);
    L_02084794(e);
    if (e->f42 == 1 && e->state != 4) {
        Obj_SetTile(e, e->f2a);
    }
}

// rom: 0x0202fcb0 EntF_LinkReset
void EntF_LinkReset(Ent26F* e)
{
    s32 k = 4;
    e->state = 1;
    e->flags = (e->flags & ~3u) | 1u;
    e->f2e = k;
    e->draw = (u32)data_020d0694;
    e->f3a = k - 8;
    Obj_SetTile(e, 0);
}

// rom: 0x0202fcf4 EntF_Start
void EntF_Start(Ent26F* e)
{
    L_020847f8(e);
    e->timer = 0xb4;
    if ((Rand32() & 0xf) < 7) {
        e->state = 2;
        e->arg = 0x100;
        e->side = (Ent26F*)func_02030108();
        e->f2b = Ent_InheritDir(e, e->side);
        func_020300b4(e, 2);
    } else {
        e->state = 3;
        e->timer2 = 0x2d;
        e->arg = 0x60;
        func_020300b4(e, 0);
    }
}
