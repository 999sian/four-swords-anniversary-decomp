// Slice 05, band b1: 0x0203ef24..0x02040d60 -- the state handlers of the 0x80-byte gameplay
// object.  See s05_obj.h for the layout and docs/CODegen.md for the codegen rules.
//
// NOTE on s05_obj.h: measured with a compile-time offset probe, the struct's tail is laid out
// one byte late from +0x42 on (dir42 lands at 0x43, pad44 at 0x45, flags45 at 0x46, and the
// +0x7d/+0x7e/+0x7f triple at 0x7e/0x7f/0x80).  The header is read-only, so those are reached
// by raw offset through the macros below; every other field is used through the struct member.
#define EXTERN_C_DECL extern "C"

#include "s05_obj.h"
#include "../region.h"
#include "s05_mask_pull.h"

extern "C" Obj* Func_0204bcc8(void);

extern "C" Obj* func_0204bd00(Obj* prev);
extern "C" void WmManager_instance(...);

extern "C" void GetGlobalContext(...);
extern "C" void func_02040d60(Obj* o, Obj* n);
extern "C" void En_fxTable(...);

extern "C" void _Z11Game_IsBusyv(...);
extern "C" u16 En_flags[];
extern "C" void Ent_CommitDir(Obj* o);
extern "C" void F_02076858(...);
extern "C" const s8 data_020d319c[];

extern "C" void data_020d2c68(...);
extern "C" void data_020d2c80(...);
extern "C" void Thumb_020849f4(...);
extern "C" void data_020d2ba8(...);
extern "C" void Thumb_02084a7c(...);
extern "C" void data_020d2ce8(...);
extern "C" void data_020d2d44(...);
extern "C" void data_020d2cd7(...);
extern "C" const u8 data_020d2ccf[];
extern "C" const u8 data_020d2cdf[];
extern "C" const u8 data_020d2ccc[];
extern "C" void data_020d2dd4(...);
extern "C" void data_020d2da0(...);
extern "C" void data_020d2d98(...);
extern "C" void g_entTick(...);
extern "C" void Ent_Free(...);
extern "C" void data_020d2fcc(...);
extern "C" void data_020d2ffc(...);
extern "C" void data_020d2e0c(...);
extern "C" void Thumb_020859e0(...);
extern "C" void data_020d2fb4(...);
extern "C" void data_020d2fe4(...);
extern "C" void data_020d31b8(...);
extern "C" void data_020d31a8(...);
extern "C" void data_020d31a0(...);
extern "C" void g_0212c7c8(...);
extern "C" void Ent_RecalcBox(...);
extern "C" u8 En_table[];
extern "C" const s8 data_020d2a80[];

#define O42(o)  (*(s8  *)((u8*)(o) + 0x42))
#define O44(o)  (*(u8  *)((u8*)(o) + 0x44))
#define O45(o)  (*(u8  *)((u8*)(o) + 0x45))
#define O7D(o)  (*(u8  *)((u8*)(o) + 0x7d))
#define O7E(o)  (*(u8  *)((u8*)(o) + 0x7e))
#define O7F(o)  (*(u8  *)((u8*)(o) + 0x7f))
#define AT6C(o) (*(u16 *)((u8*)(o) + 0x6c))
#define AT7C(o) (*(u8  *)((u8*)(o) + 0x7c))
#define AT7Ch(o) (*(u16 *)((u8*)(o) + 0x7c))
#define AT7Cs(o) (*(s16 *)((u8*)(o) + 0x7c))
#define AT74(o) (*(u16 *)((u8*)(o) + 0x74))
#define AT76(o) (*(u16 *)((u8*)(o) + 0x76))
#define AT78(o) (*(u16 *)((u8*)(o) + 0x78))
#define AT7A(o) (*(u16 *)((u8*)(o) + 0x7a))
#define AT7Ew(o) (*(u16 *)((u8*)(o) + 0x7e))
#define AT7Es(o) (*(s16 *)((u8*)(o) + 0x7e))

// --- globals -----------------------------------------------------------------------------------
// 0x94-stride record table; +0x0f is a flag byte, +0x26 a class byte, +0x28 an Obj pointer.
EXTERN_C_DECL u8   g_objs_0212ceb0[];
// The same table seen through its +0x26 and +0x28 fields -- separate symbols so the index
// arithmetic does not pick up an extra displacement.  Records sit at the BYTE offset k*0x94, so
// the Obj* view is `*(Obj**)((u8*)g_objptr_0212ced8 + k*0x94)`; a plain subscript scales by 4.
EXTERN_C_DECL u8   g_objkind_0212ced6[];
EXTERN_C_DECL Obj* g_objptr_0212ced8[];
// 0x94-stride u16 flag word, at byte offset type*0x94 (same caveat).
EXTERN_C_DECL u16  g_objflag_0212cee6[];
// u16 table indexed by type (byte offset type*2).
EXTERN_C_DECL u16  g_kindflag_0212c584[];
// u16 tables indexed by (room pad52)*2.
EXTERN_C_DECL u16  data_0213492c[];
EXTERN_C_DECL u16  data_0213492e[];
// A plain u16 global, read directly (the ROM's `ldr rX,[pc]` + `ldrh rX,[rX]` pair).
EXTERN_C_DECL u16  g_0212c5bc;

EXTERN_C_DECL const s8 g_ofs_020d2a80[];
EXTERN_C_DECL const s8 g_ofs_020d2d94[];
EXTERN_C_DECL void*    g_anchor_020d310c[];
EXTERN_C_DECL const s8 g_ofs_020d319c[];
EXTERN_C_DECL const s8 g_ofs_020d2e64[];
EXTERN_C_DECL const s8 g_ofs_020d2e3c[];
EXTERN_C_DECL const u8 g_ofs_020d2ccf[];
// Hit boxes handed straight to the gfx commit call, and the state tables.
EXTERN_C_DECL const u8 g_box_020d2ba8[];
EXTERN_C_DECL const u8 g_box_020d2cd7[];
EXTERN_C_DECL const u8 g_box_020d2d98[];
EXTERN_C_DECL const u8 g_box_020d2e0c[];
EXTERN_C_DECL const u8 g_box_020d31a0[];
EXTERN_C_DECL void*       g_state_020d2d44[];
EXTERN_C_DECL void*       g_state_020d2dd4[];
EXTERN_C_DECL void*       g_state_020d31b8[];

// --- callees outside the range -----------------------------------------------------------------
// A Thumb callee goes by a name dsd/arm9 models as Thumb (symbols.txt or lcf_aliases.txt): the
// link step (tools/arm9_interworking.py) turns the compiler's `bl` into the ROM's `blx`.
EXTERN_C_DECL u32   func_0208455c(void);
EXTERN_C_DECL void  func_02085980(Obj* o);
EXTERN_C_DECL u32   func_0204be88(Obj* o);
EXTERN_C_DECL Obj*  func_0204bd80(u32 n);
EXTERN_C_DECL Obj*  func_0204bdf0(u32 n);
EXTERN_C_DECL void  func_02045ac0(Obj* o);
EXTERN_C_DECL Obj*  Layout_FindNext(Obj* o);                     // 0x02045eb4
EXTERN_C_DECL void  func_0205031c(Obj* child, Obj* parent);
// 0x02050390 takes its two offsets left-justified in the argument registers: the ROM
// call sites do `lsl rX, rX, #16` on the sign-extended bytes.
EXTERN_C_DECL void  func_02050390(Obj* o, Obj* t, s32 a, s32 b);
EXTERN_C_DECL void  func_0207695c(Obj* o);
EXTERN_C_DECL Obj*  func_02076858(u32 a, u32 b, u32 c);
EXTERN_C_DECL void  F_02084700(void);
EXTERN_C_DECL s32   func_020847a0(Obj* o);
EXTERN_C_DECL void  L_02084828(Obj* o);
EXTERN_C_DECL void  func_020849f4(Obj* o, const void* t);
EXTERN_C_DECL s32   Ent_GetExitState(Obj* o);                    // 0x02084a30
EXTERN_C_DECL Obj*  Ent_IsBusy(Obj* o);                          // 0x020849c8
EXTERN_C_DECL void  Ent_BeginExit(Obj* o, Obj* t);               // 0x02084ab8
EXTERN_C_DECL s32   L_02084ac0(Obj* o, u32 a, Obj* t);
EXTERN_C_DECL s32   L_02084ae8(Obj* o, u32 a, Obj* t);
EXTERN_C_DECL Obj*  Ent_AllocRaw(Obj* o, u32 a, u32 b);          // 0x02084f98
EXTERN_C_DECL u32   L_02084fd0(Obj* o, Obj* t);
EXTERN_C_DECL s32   L_020856cc(Obj* o, u32 a);
EXTERN_C_DECL void  func_02085f80(u32 a);
EXTERN_C_DECL u32   F_02086080(s32 x, s32 y, s16 tx, s16 ty);
EXTERN_C_DECL void  L_0208ae30(Obj* o);
EXTERN_C_DECL void  func_0208da4c(void);
EXTERN_C_DECL s32   func_0208de54(void);
EXTERN_C_DECL u8*   func_02093b5c(void);
EXTERN_C_DECL void  func_0200db54(u32 seed, u8 count);
EXTERN_C_DECL Obj*  func_0204bdb8(u32 n);
EXTERN_C_DECL void  func_02040d00(Obj* o);
EXTERN_C_DECL void  L_02084a7c(Obj* o, const void* t);
EXTERN_C_DECL void  Func_020852f8(Obj* o, u32 a, u32 b);
EXTERN_C_DECL void  L_02086200(Obj* o, u32 a);
EXTERN_C_DECL void  L_020847f8(Obj* o);
EXTERN_C_DECL void  func_020847c8(Obj* o);

// 0x0204fdf0 is called both with one and with two arguments; both forms of the same entry.
EXTERN_C_DECL u32 Ent_InheritDir(Obj* o);                        // 0x0204fdf0
EXTERN_C_DECL u32 func_0204fdf0_2(Obj* o, Obj* t);              // 0x0204fdf0

// 0x020859e0 likewise: this band calls it with two, three and four arguments and the ROM only
// ever materialises as many argument registers as the source passed.
EXTERN_C_DECL void func_020859e0(Obj* o, s32 a);
EXTERN_C_DECL void f20859e0(Obj* o, s32 a, s32 b);               // 0x020859e0
EXTERN_C_DECL void Obj_SetTile(Obj* o, s32 a, s32 b, s32 c);    // 0x020859e0

// The +0x1c control word as 2-bit fields; the bitfield form is what produces the ROM's
// lsl #30 / lsr #30 pair (see s05_obj.h and COGen.md 13z).
struct AttrHi {
    u32 f : 2;   // bits 0-1
    u32 g : 12;  // 2-13
    u32 h : 2;   // 14-15
    u32 i : 14;  // 16-29
    u32 j : 2;   // 30-31
};
// The type-1 path duplicates attr bits 20-23 into bits 16-19; this bitfield view keeps mwcc's
// source-nibble extraction separate from its destination-nibble update.
struct AttrNib {
    u32 lo : 16;
    u32 dst : 4;
    u32 src : 4;
    u32 hi : 8;
};

static void Obj_animStep(Obj* o, u32 base);
void Obj_setAnchor(Obj* o);
void Obj_st31(Obj* o);
static u8  Obj_aligned(Obj* o);
static u8  Obj_dirPick(Obj* o);

// forward declarations for asm bodies that call ahead
void Obj_bobStep(Obj* o);
void Obj_depthDrift(Obj* o);
void Obj_st16(Obj* o);
void Obj_st22(Obj* o);
extern "C" void Tail_fn_020859e0_020402e0(Obj* o);
void Obj_st24(Obj* o);
void Obj_st25(Obj* o);
void Obj_st26(Obj* o);
void Obj_st36(Obj* o);
extern "C" void Calls_fn_020859e0(Obj* o);
extern "C" u8 Tiny_3C_02040708(Obj* o);
extern "C" void Calls_fn_0204bdb8_02040744(Obj* o);

struct EnRec { u8 pad00[0xf]; u8 flags; u8 pad10[0x18]; Obj* obj; u8 pad2c[0x68]; };

extern "C" u32 Rand32(void);
#define AT50(o) (*(u16 *)((u8*)(o) + 0x50))
#define AT71(o) (*(u8  *)((u8*)(o) + 0x71))
#define AT72(o) (*(u8  *)((u8*)(o) + 0x72))
// Lets players pull the mask off this enemy. Collects the directions of the players who are
// pulling while lined up with it and facing it; two opposite pulls cancel out. Pulled the same way
// for more than 30 frames the mask flies off that way, until then the enemy shakes.
// Returns nonzero while it is being pulled, which keeps its normal state from running.
u8 Obj_chooseDir(Obj* o)
{
    u8 dirs[4];
    EnRec* rec;
    u8 dirCount;
    u8 player;
    u8 i;
    u8 j;
    u8 k;
    if (o->state == 0 || o->kind == MASKED_KIND_UNMASKED)
        return 0;
    player = Rand32() % gPlayerCount;
    i = 0;
    dirCount = 0;
    dirs[3] = PULL_NONE;
    dirs[2] = PULL_NONE;
    dirs[1] = PULL_NONE;
    dirs[0] = PULL_NONE;
    do {
        rec = (EnRec*)(En_table + player * PLAYER_RECORD_SIZE);
        if (rec->flags & ~PULL_IGNORED_FLAGS) {
            Obj* puller = rec->obj;
            if ((u16)(puller->x - o->x + PULL_REACH) <= 2 * PULL_REACH || (u16)(puller->y - o->y + PULL_REACH) <= 2 * PULL_REACH) {
                if ((OBJ_LAYER(o) & OBJ_LAYER(puller)) >> 14) {
                    s32 dir = (Ent_DirectionTo(o, puller) + 4) & 0x18;
                    if ((rec->obj->row ^ 4) == dir >> 2) {
                        dirs[dirCount] = dir;
                        dirCount++;
                    }
                }
            }
        }
        player++;
        i++;
        if (player >= gPlayerCount)
            player = 0;
    } while (i < gPlayerCount);
    if (dirCount != 0) {
        for (j = 0; j < dirCount - 1; j++) {
            for (k = j + 1; k < dirCount; k++) {
                if ((dirs[j] ^ 0x10) == dirs[k]) {
                    dirCount -= 2;
                    dirs[j] = PULL_NONE;
                    dirs[k] = PULL_NONE;
                }
            }
        }
        if (dirCount != 0) {
            if (PULL_DIR(o) != PULL_NONE) {
                for (k = 0; k < 4; k++) {
                    if (PULL_DIR(o) == dirs[k]) {
                        u8 frames = ++PULL_FRAMES(o);
                        if (frames > PULL_FRAMES_NEEDED) {
                            Obj* mask;
                            o->state = MASKED_STATE_UNMASKED;
                            o->timer = 90;
                            o->attr10 = 0x18000;
                            o->kind = MASKED_KIND_UNMASKED;
                            ((void (*)(Obj*, u8))Obj_SetTile)(o, o->row + UNMASKED_ROWS);
                            mask = Actor_Spawn(ACTOR_MASKED);
                            if (mask != 0) {
                                mask->type = MASKED_TYPE_MASK;
                                mask->tile = dirs[k];
                                Ent_RecalcBox(o, mask);
                            }
                        } else if (frames & 1) {
                            o->x += sPullShakeX[(frames & 6) >> 1];
                        }
                        return 1;
                    }
                }
            }
            PULL_FRAMES(o) = 0;
            i = 0;
            while (dirs[i] == PULL_NONE)
                i++;
            PULL_DIR(o) = dirs[i];
        }
    } else {
        PULL_DIR(o) = PULL_NONE;
    }
    return dirCount;
}

// rom: 0x0203f1d0 Tail_fn_02084a30
extern "C" void Tail_fn_02084a30(Obj* o)
{
    ((void (**)(Obj*))data_020d2c68)[Ent_GetExitState(o)](o);
}

// rom: 0x0203f1f8 Dispatch_14_0203f1f8
extern "C" void Dispatch_14_0203f1f8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d2c80)[((unsigned char*)self)[20]](self); }

// rom: 0x0203f214 Tail_fn_020849f4_0203f214
extern "C" void Tail_fn_020849f4_0203f214(Obj* o)
{
    ((void (*)(Obj*, const void*))Thumb_020849f4)(o, (const void*)data_020d2c68);
}

// rom: 0x0203f228 Obj_probeTile
void Obj_probeTile(Obj* o) {
    u16 keepf;
    u8 keep;
    // +0x42 is u8 storage tested signed: the ldrsb test and the ldrb update are separate loads.
    if ((s8)o->pad42b > 0) o->pad42b--; else o->pad42b++;
    keep = o->tile;
    keepf = o->facing;
    o->facing = 0x280;
    o->tile = o->pad3e;
    L_02084828(o);
    o->facing = keepf;
    o->tile = keep;
}

// rom: 0x0203f27c Obj_spawnShadow
void Obj_spawnShadow(Obj* o) {
    Obj* n = func_0204bd80(0x21);
    if (n != 0) {
        func_0205031c(o, n);
        // The prior NEAR note said the displacement was +0xf0; that was a hand-decode of the
        // imm4H field and is wrong.  Both offsets are correct and the whole 2-word residue is
        // ldrsh where the ROM has ldrh - a load-width defect, not an offset one.
        n->x = (s16)*(u16*)&o->at70[0];
        n->y = (s16)*(u16*)&o->at72[0];
        n->depth = 0;
        *(u16*)&n->at74[0] = 0x23a;
        n->type = o->type;
    }
    func_02045ac0(o);
}

// rom: 0x0203f2d8 Obj_st1_init
void Obj_st1_init(Obj* o) {
    s32 v;
    o->pal = 5;
    o->anchor = (void*)data_020d2ba8;
    o->timer = 0xf0;
    v = func_0208455c() & 0x1c;
    o->tile = (u8)v;
    o->row = (u8)(v >> 2);
    *(u16*)&o->at70[0] = (u16)o->x;
    *(u16*)&o->at72[0] = (u16)o->y;
    *(u16*)&o->at76[0] = (u16)((func_0208455c() & 0x70) + 0xf0);
    if (*(u16*)&o->at74[0] != 0) {
        o->state = 1;
        o->flags3c = (u8)(o->flags3c & 0x7f);
        Obj_SetTile(o, 12, (s32)o->flags3c, 1);
    } else {
        o->state = 2;
        o->attr = (o->attr & ~3u) | 1u;
        Obj_SetTile(o, (s32)o->row, (s32)o->attr, 2);
    }
    if (o->type == 1) {
        o->attr = (o->attr & ~0xf00000u) | 0xd00000u;
        ((AttrNib*)&o->attr)->dst = ((AttrNib*)&o->attr)->src;
        *(u16*)&o->at76[0] = (u16)((func_0208455c() & 0x40) + 0x78);
    }
}

// rom: 0x0203f3c4 Obj_st1_tick
void Obj_st1_tick(Obj* o) {
    if (o->type == 1) return;
    AT74(o) = (u16)(AT74(o) - 1);
    if (AT74(o) == 0) {
        o->state = 2;
        o->flags3c |= 0x80;
        func_020859e0(o, o->row);
        return;
    }
    if (AT74(o) == 90) o->attr = (o->attr & ~3u) | 1u;
    func_02085980(o);
}

// rom: 0x0203f428 Obj_st2
void Obj_st2(Obj* o) {
    s32 v = Obj_dirPick(o);
    s32 w;
    if (v & 0x80) {
        o->state = 3;
        o->timer = 0x10;
        o->tile = (u8)(v & 0x18);
        o->flags3c &= 0x7f;
        Obj_SetTile(o, 12, (s32)o->flags3c, (s32)o->tile);
        return;
    }
    func_02085980(o);
    L_02084828(o);
    o->timer--;
    if (o->timer != 0 && *(u16*)&o->pad2c[0] == 0) return;
    o->timer = 0xf0;
    o->flags3c |= 0x80;
    w = func_0208455c() & 0x1c;
    o->tile = (u8)w;
    o->row = (u8)(w >> 2);
    func_020859e0(o, (s32)o->row);
}

// rom: 0x0203f4d8 Obj_st3
void Obj_st3(Obj* o) {
    u32 row;
    s32 f;
    func_02085980(o);
    o->timer--;
    if (o->timer != 0) return;
    f = o->flags3c | 0x80;
    row = ((s32)o->tile >> 3) + 8;
    o->state = 4;
    o->facing = 0x180;
    o->attr10 = 0x1c000;
    o->flags3c = (u8)f;
    o->kind = 0x33;
    Obj_SetTile(o, (s32)(u8)row, 0x33, f);
    func_0207695c(o);
}

// rom: 0x0203f548 Obj_st4
void Obj_st4(Obj* o) {
    func_02085980(o);
    L_02084828(o);
    if (L_020856cc(o, 0x1800) != 0) return;
    o->state = 5;
    o->timer = 0x10;
    o->facing = 0x80;
    o->flags3c = (u8)(o->flags3c & 0x7f);
    o->kind = 0x32;
    func_020859e0(o, 12);
    func_0207695c(o);
}

// rom: 0x0203f5b4 Obj_st5
void Obj_st5(Obj* o) {
    func_02085980(o);
    o->timer--;
    if (o->timer != 0) return;
    o->state = 2;
    o->timer = 1;
    *(u16*)&o->at76[0] = (u16)((func_0208455c() & 0x70) + 0xf0);
    if (o->type != 1) return;
    *(u16*)&o->at76[0] = (u16)((func_0208455c() & 0x40) + 0x78);
}

// rom: 0x0203f614 Obj_dirPick
static u8 Obj_dirPick(Obj* o) {
    s32 k;
    Obj* e;
    s32 dx;
    u8 r;
    func_0208da4c();
    if (func_0208de54() != 0) k = (s32)g_0212c5bc & 3;
    else k = *func_02093b5c();
    e = *(Obj**)((u8*)g_objptr_0212ced8 + k * 0x94);
    if (e != 0) {
        if (g_objkind_0212ced6[e->type * 0x94] == 0) return 0;
        s32 x = o->x;
        s32 ex = e->x;
        dx = ex - x;
        if ((u16)(dx + 18) <= 36 && (u16)(e->y - o->y + 64) <= 128) {
            r = 0x80;
            if (o->y <= e->y) r = 0x90;
            return r;
        }
        if ((u16)(dx + 64) <= 128 && (u16)(e->y - o->y + 18) <= 36) {
            r = 0x98;
            if (x <= ex) r = 0x88;
            return r;
        }
    }
    AT76(o) = (u16)(AT76(o) - 1);
    if (AT76(o) != 0) return 0;
    return (u8)((o->tile & 0x18) | 0x80);
}

// rom: 0x0203f740 Tail_fn_02084a7c_0203f740
extern "C" void Tail_fn_02084a7c_0203f740(Obj* o)
{
    ((void (*)(Obj*, const void*))Thumb_02084a7c)(o, (const void*)data_020d2d44);
}

// rom: 0x0203f754 Calls_fn_0203f99c
extern "C" void Calls_fn_0203f99c(Obj* o)
{
    Calls_fn_020859e0(o);
    ((void (**)(Obj*))data_020d2ce8)[o->state](o);
    func_02085980(o);
    if ((o->anim & 0x80) && o->row == 4) {
        o->row = 0;
        func_020859e0(o, o->row);
    }
}

// rom: 0x0203f7ac Obj_st9
void Obj_st9(Obj* o) {
    if ((u8)((o->flags41 & 0x7f) - 4) <= 30 && o->flags41 != 0x95 && o->flags41 != 0x94) {
        o->facing = 0x40;
        if (AT7C(o) < 3) {
            if (++AT7C(o) == 3) o->kind = 0x35;
            O7D(o) = 30;
            func_0208da4c();
            if (func_0208de54() == 0) O7D(o) = (u8)(O7D(o) + 20);
            o->row = AT7C(o);
            func_020859e0(o, o->row);
            func_02085f80(0x5b);
        }
    }
    func_020849f4(o, (const void*)data_020d2d44);
}

// rom: 0x0203f850 Obj_st10
void Obj_st10(Obj* o) {
    o->state = 1;
    o->timer = 0x1e;
    o->pal = 5;
    o->attr = (o->attr & ~3u) | 1u;
    o->attr = (o->attr & ~0x30u) | 0x20u;
    o->blend = (u8)((o->blend & ~0x0c) | 4);
    o->anchor = (void*)data_020d2cd7;
    o->row = 0;
    func_020859e0(o, 0);
}

// rom: 0x0203f8b0 Obj_st11
void Obj_st11(Obj* o) {
    Obj* n;
    if (o->timer != 0) {
        o->timer--;
        return;
    }
    n = Ent_AllocRaw(o, 0x60, 0x50);
    if (n == 0) return;
    o->next = n;
    o->tile = (u8)func_0204fdf0_2(o, n);
    o->state = 2;
    o->timer = data_020d2ccf[func_0208455c() & 7];
    o->facing = 0x40;
    O7E(o) = 8;
}

// rom: 0x0203f924 Calls_fn_0203fa1c
extern "C" void Calls_fn_0203fa1c(Obj* o)
{
    if ((g_0212c5bc & 7) == 0) L_02086200(o, L_02084fd0(o, o->next));
    Obj_bobStep(o);
    func_020847a0(o);
    o->timer--;
    if (o->timer != 0) return;
    o->state = 1;
    o->timer = data_020d2cdf[func_0208455c() & 7];
}

// rom: 0x0203f99c Calls_fn_020859e0
extern "C" void Calls_fn_020859e0(Obj* o)
{
    if (O7D(o) == 0) return;
    O7D(o)--;
    if (O7D(o) != 0) return;
    AT7C(o)--;
    if (AT7C(o) != 0) {
        O7D(o) = 30;
        func_0208da4c();
        if (func_0208de54() == 0) O7D(o) += 20;
    }
    o->kind = 0x34;
    o->row = data_020d2ccc[AT7C(o)];
    func_020859e0(o, o->row);
}

// rom: 0x0203fa1c Obj_bobStep
void Obj_bobStep(Obj* o) {
    if (O7E(o) != 0) {
        O7E(o)--;
        return;
    }
    O7E(o) = 8;
    if (o->facing < 0x200) o->facing += 0x20;
}

// rom: 0x0203fa4c Calls_fn_0203fcd8
extern "C" void Calls_fn_0203fcd8(Obj* o)
{
    u32 a;
    if (o->pad0b == 0) {
        F_02084700();
        ((void (**)(Obj*))data_020d2dd4)[Ent_GetExitState(o)](o);
        Obj_depthDrift(o);
        func_02085980(o);
        L_0208ae30(o);
        a = o->attr;
        a = (a & ~0xc0000000) | 0x40000000;
        a = (a & ~0xc000) | 0x4000;
        o->attr = a;
    } else {
        Obj_st16(o);
    }
}

// rom: 0x0203fac0 Dispatch_14_0203fac0
extern "C" void Dispatch_14_0203fac0(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d2da0)[((unsigned char*)self)[20]](self); }

// rom: 0x0203fadc Obj_st13
void Obj_st13(Obj* o) {
    if (o->type == 0) {
        o->state = 3;
        o->timer = 0x1e;
        o->flags3c = (u8)(o->flags3c & 0x7f);
    } else {
        o->state = 1;
    }
    if ((*(u16*)((u8*)En_flags + o->linkObj->type * 0x94) & 0x4000) == 0) {
        Obj* n = func_0204bd80(0x23);
        if (n != 0) {
            n->type = o->type;
            n->pad0b = 1;
            n->prev = o->linkObj;
            *(u16*)((u8*)En_flags + n->prev->type * 0x94) |= 0x4000;
        }
    }
    func_020849f4(o, (const void*)data_020d2dd4);
}

// rom: 0x0203fb88 Obj_st14
void Obj_st14(Obj* o) {
    u32 t;
    o->state = 1;
    o->pad18[0] = (u8)func_0208455c();
    o->attr = (o->attr & ~3u) | 1u;
    o->anchor = (void*)data_020d2d98;
    t = func_0208455c() & 0x1f;
    o->tile = (u8)t;
    if (AT6C(o) != 0) AT6C(o) = 600;
    func_020859e0(o, 0);
}

// rom: 0x0203fbe8 Obj_st15
void Obj_st15(Obj* o) {
    Obj* n;
    if (o->next != 0) {
        n = Layout_FindNext(o);
        if (o->next == n) return;
        o->state = 2;
        o->next = n;
        o->tile = (u8)func_0204fdf0_2(o, n);
        return;
    }
    n = Ent_AllocRaw(o, 0x78, 0x50);
    o->next = n;
    if (n == 0) return;
    o->state = 2;
    o->tile = (u8)func_0204fdf0_2(o, n);
}

// rom: 0x0203fc5c Tiny_3C_0203fc5c
extern "C" void Tiny_3C_0203fc5c(Obj* o)
{
    if ((g_0212c5bc & 7) == 0) L_02086200(o, L_02084fd0(o, o->next));
    L_020847f8(o);
}

// rom: 0x0203fc98 Obj_tickFlip
void Obj_tickFlip(Obj* o) {
    Attr* a = (Attr*)&o->attr;
    a->f = a->f ^ 1;
    o->timer--;
    if (o->timer == 0) func_0204be88(o);
}

// rom: 0x0203fcd8 Obj_st16
void Obj_st16(Obj* o) {
    if (o->state == 0) {
        o->state = 1;
        o->flags3c = 0;
        o->blend = (u8)((o->blend & ~3u) | 3u);
        func_020859e0(o, 1);
    }
    func_0205031c(o->prev, o);
    o->depth = (s16)(o->depth - 4);
    func_02085980(o);
    if (*(u16*)&o->prev->at72[0] != 0) {
        if (o->prev->state != 2) {
            ((AttrHi*)&o->attr)->j = ((AttrHi*)&o->prev->attr)->j;
            ((AttrHi*)&o->attr)->h = ((AttrHi*)&o->prev->attr)->h;
        } else {
            ((AttrHi*)&o->attr)->j = 1;
            ((AttrHi*)&o->attr)->h = 1;
        }
        if (*(u16*)&o->prev->at72[0] >= 60) {
            ((Attr*)&o->attr)->f = 1;
            return;
        }
        ((Attr*)&o->attr)->f = ((Attr*)&o->attr)->f ^ 1;
        return;
    }
    *(u16*)((u8*)En_flags + o->prev->type * 0x94) &= 0xbfff;
    func_0204be88(o);
}

// rom: 0x0203fe0c Obj_depthDrift
void Obj_depthDrift(Obj* o) {
    s32 v = (s32)g_0212c5bc + o->pad18[0];
    s32 k = v & 15;
    if ((k & 3) == 0) o->depth = g_ofs_020d2d94[k >> 2];
}

// rom: 0x0203fe40 Calls_fn_020401f4
extern "C" void Calls_fn_020401f4(Obj* o)
{
    L_02084a7c(o, (const void*)data_020d2fcc);
    Obj_st22(o);
}

// rom: 0x0203fe60 Dispatch_14_0203fe60
extern "C" void Dispatch_14_0203fe60(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d2ffc)[((unsigned char*)self)[20]](self); }

// rom: 0x0203fe7c Calls_fn_02040254_0203fe7c
extern "C" void Calls_fn_02040254_0203fe7c(Obj* o)
{
    Obj* p = o->prev;
    if (p != 0 && p->copy3d == 0) p->copy3d = 0xf4;
    if (o->state <= 2) {
        o->state = 3;
        Obj_animStep(o, 12);
    }
    func_020849f4(o, (const void*)data_020d2fcc);
}

// rom: 0x0203fed4 Obj_st18
void Obj_st18(Obj* o) {
    Obj* n = func_0204bdf0(9);
    if (n == 0) return;
    func_0205031c(o, n);
    n->room = o;
    o->prev = n;
    o->attr = (o->attr & ~3u) | 1u;
    o->pal = 5;
    o->flags3c |= 0x80;
    o->anchor = (void*)data_020d2e0c;
    o->row = (u8)(func_0208455c() & 3);
    Tail_fn_020859e0_020402e0(o);
}

// rom: 0x0203ff48 Calls_fn_02040304
extern "C" void Calls_fn_02040304(Obj* o)
{
    o->timer--;
    if (o->timer == 0) Obj_st24(o);
}

// rom: 0x0203ff68 Calls_fn_02040254
extern "C" void Calls_fn_02040254(Obj* o)
{
    o->next = Ent_AllocRaw(o, 0x34, 0x34);
    if (o->next != 0) {
        Obj_st25(o);
        return;
    }
    o->timer--;
    if (o->timer != 0) {
        o->pad18[0]--;
        if (o->pad18[0] == 0) {
            o->pad18[0] = (u8)((func_0208455c() & 0x18) + 0x1e);
            o->tile = (u8)(func_0208455c() & 0x18);
            Obj_animStep(o, 4);
        }
        if (func_020847a0(o) == 0) o->pad18[0] = 1;
        func_02085980(o);
    } else {
        o->state = 3;
        Obj_animStep(o, 12);
    }
}

// rom: 0x0204001c Obj_st19
void Obj_st19(Obj* o) {
    func_02085980(o);
    if (o->next == 0) o->next = Ent_AllocRaw(o, 0x58, 0x58);
    if ((o->anim & 0x20) != 0 && o->next != 0) {
        Obj_st25(o);
        return;
    }
    if ((o->anim & 0x80) == 0) return;
    Obj_st24(o);
}

// rom: 0x0204007c Obj_st20
void Obj_st20(Obj* o) {
    o->timer--;
    if (o->timer == 0) {
        o->state = 5;
        o->timer = 120;
        o->pad18[0] = 30;
        o->facing = 0x100;
    }
}

// rom: 0x020400b4 Obj_st21
void Obj_st21(Obj* o) {
    if (o->pad18[0] != 0) o->pad18[0]--;
    if (o->pad18[0] == 0 && Obj_aligned(o)) {
        o->state = 6;
        o->facing = 0x280;
        o->tile = (u8)(((u32)o->row << 30) >> 27);
        Obj_animStep(o, 16);
        O44(o->prev) = 8;
        return;
    }
    O44(o->prev) = 4;
    o->tile = (u8)L_02084fd0(o, o->next);
    Obj_animStep(o, 8);
    func_020847a0(o);
    func_02085980(o);
    o->timer--;
    if (o->timer == 0) Tail_fn_020859e0_020402e0(o);
}

// rom: 0x0204017c Tiny_38_0204017c
extern "C" void Tiny_38_0204017c(Obj* o)
{
    Func_020852f8(o, 0x40, (u8)(o->tile ^ 0x10));
    func_02085980(o);
    if (o->anim & 0x20) o->state = 7;
}

// rom: 0x020401b4 Calls_fn_020402e0
extern "C" void Calls_fn_020402e0(Obj* o)
{
    func_02085980(o);
    if (o->anim & 0x20) {
        func_020847a0(o);
        Obj_st26(o);
        return;
    }
    if (o->anim & 0x80) Tail_fn_020859e0_020402e0(o);
}

// rom: 0x020401f4 Obj_st22
void Obj_st22(Obj* o) {
    if (o->prev == 0) return;
    func_0205031c(o, o->prev);
    o->prev->anchor = g_anchor_020d310c[((o->row & 3) << 2) + (o->anim & 3)];
    o->prev->flags3c = (u8)((o->prev->flags3c & 0x7f) | (o->flags3c & 0x80));
}

// rom: 0x02040254 Obj_animStep
static void Obj_animStep(Obj* o, u32 base) {
    u8 tile = o->tile;
    u8 row = o->row;
    u8 step = (u8)(((tile + 4) & 0x18) >> 3);
    if ((row & 0x1c) == base) {
        if ((tile & 7) != 4) {
            if (step == (row & 3)) return;
            o->row = base + step;
            func_020859e0(o, o->row);
        } else {
            if (((step - (row & 3)) & 3) < 2) return;
            o->row = base + step;
            func_020859e0(o, o->row);
        }
    } else {
        o->row = base + step;
        func_020859e0(o, o->row);
    }
}

// rom: 0x020402e0 Tail_fn_020859e0_020402e0
extern "C" void Tail_fn_020859e0_020402e0(Obj* o)
{
    o->state = 1;
    o->timer = 0x3c;
    ((void (*)(Obj*, s32))Thumb_020859e0)(o, o->row & 3);
}

// rom: 0x02040304 Obj_st24
void Obj_st24(Obj* o) {
    o->state = 2;
    o->timer = 0xf0;
    o->pad18[0] = 1;
    o->facing = 0x80;
    o->next = 0;
}

// rom: 0x02040334 Obj_st25
void Obj_st25(Obj* o) {
    o->state = 4;
    o->timer = 15;
    o->tile = (u8)func_0204fdf0_2(o, o->next);
    Obj_animStep(o, 0);
}

// rom: 0x02040368 Obj_aligned
static u8 Obj_aligned(Obj* o) {
    if ((L_02084ae8(o, 12, o->next) & 0x80) != 0) {
        switch (o->row & 3) {
        case 0: if (o->y - o->next->y < 0x38) return 1; break;
        case 1: if (o->next->x - o->x < 0x38) return 1; break;
        case 2: if (o->next->y - o->y < 0x38) return 1; break;
        case 3: if (o->x - o->next->x < 0x38) return 1; break;
        }
    }
    return 0;
}

// rom: 0x0204042c Obj_st26
void Obj_st26(Obj* o) {
    Obj* t;
    if ((o->pad20[8] & 3) != 0) return;
    t = func_02076858(15, 0x11, 0);
    if (t == 0) return;
    const s8* q = &g_ofs_020d2e64[((o->row & 3) << 1)];
    func_02050390(o, t, (s32)q[0] << 16, (s32)q[1] << 16);
}

// rom: 0x0204048c Tail_fn_02084a7c_0204048c
extern "C" void Tail_fn_02084a7c_0204048c(Obj* o)
{
    ((void (*)(Obj*, const void*))Thumb_02084a7c)(o, (const void*)data_020d2fe4);
}

// rom: 0x020404a0 Dispatch_14_020404a0
extern "C" void Dispatch_14_020404a0(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d2fb4)[((unsigned char*)self)[20]](self); }

// rom: 0x020404bc Calls_fn_02040254_020404bc
extern "C" void Calls_fn_02040254_020404bc(Obj* o)
{
    if (o->state <= 2) {
        o->state = 3;
        Obj_animStep(o, 12);
    }
    func_020849f4(o, (const void*)data_020d2fe4);
}

// rom: 0x020404f4 Obj_st28
void Obj_st28(Obj* o) {
    o->timer--;
    if (o->timer != 0) return;
    o->state = 5;
    o->timer = 0x80;
    o->pad18[0] = 0x10;
    o->facing = 0x100;
    o->row = (o->row & 3) + 8;
    func_020859e0(o, o->row);
}

// The 0..3 direction of the +0x64 partner, as the row's low two bits encode it.
static inline u8 Obj_faceDir(Obj* o) {
    return (u8)((((s32)L_02084fd0(o, o->next) + 4) & 0x18) >> 3);
}

// rom: 0x02040548 Obj_st29
void Obj_st29(Obj* o) {
    func_02085980(o);
    if (O45(o->next) == 0) o->timer = 1;
    if ((o->row & 3) != Obj_faceDir(o)) o->timer = 1;
    Obj_setAnchor(o);
    if ((u16)(o->x - AT7Ch(o) + 2) > 4 || (u16)(o->y - AT7Ew(o) + 2) > 4) {
        o->tile = (u8)F_02086080(o->x, o->y, AT7Ch(o), AT7Ew(o));
        func_020847a0(o);
    }
    if (o->pad18[0] != 0) o->pad18[0]--;
    if (o->pad18[0] == 0 && (o->anim & 1) && Tiny_3C_02040708(o)) Calls_fn_0204bdb8_02040744(o);
    if (o->prev != 0) Obj_st31(o);
    o->timer--;
    if (o->timer == 0) Tail_fn_020859e0_020402e0(o);
}

// rom: 0x02040674 Obj_setAnchor
void Obj_setAnchor(Obj* o) {
    switch (o->row & 3) {
    case 0: AT7Ch(o) = (u16)o->next->x; AT7Ew(o) = (u16)(o->next->y + 0x38); break;
    case 1: AT7Ch(o) = (u16)(o->next->x - 0x38); AT7Ew(o) = (u16)o->next->y; break;
    case 2: AT7Ch(o) = (u16)o->next->x; AT7Ew(o) = (u16)(o->next->y - 0x38); break;
    case 3: AT7Ch(o) = (u16)(o->next->x + 0x38); AT7Ew(o) = (u16)o->next->y; break;
    }
}

// rom: 0x02040708 Tiny_3C_02040708
extern "C" u8 Tiny_3C_02040708(Obj* o)
{
    s32 r = L_02084ac0(o, 12, o->next);
    if ((r & 0x80) && (o->row & 3) == ((r & 0x18) >> 3)) return 1;
    return 0;
}

// rom: 0x02040744 Calls_fn_0204bdb8_02040744
extern "C" void Calls_fn_0204bdb8_02040744(Obj* o)
{
    Obj* n = func_0204bdb8(8);
    if (n == 0) return;
    n->tile = (u8)(((u32)o->row << 30) >> 27);
    n->blend = (u8)((n->blend & ~3) | 3);
    n->room = o;
    o->anim = 0;
    o->prev = n;
}

// rom: 0x02040790 Obj_st31
void Obj_st31(Obj* o) {
    const s8* q = &g_ofs_020d2e3c[((o->row & 3) << 1)];
    func_02050390(o, o->prev, (s32)q[0] << 16, (s32)q[1] << 16);
}

// rom: 0x020407c8 Obj_st32
void Obj_st32(Obj* o) {
    Obj* t;
    F_02084700();
    t = Ent_IsBusy(o);
    if (t != 0) {
        if ((o->flags3c & 0x80) == 0 && o->timer == 1) func_02040d00(o);
        Ent_BeginExit(o, t);
        return;
    }
    ((void (*)(Obj*))g_state_020d31b8[Ent_GetExitState(o)])(o);
}

// rom: 0x02040834 Dispatch_14_02040834
extern "C" void Dispatch_14_02040834(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d31a8)[((unsigned char*)self)[20]](self); }

// rom: 0x02040850 Obj_st33
void Obj_st33(Obj* o) {
    if (O45(o) != 0 && O45(o) != 12) {
        o->state = 3;
        O42(o) = 0;
    }
    func_020849f4(o, (const void*)g_state_020d31b8);
}

// rom: 0x02040880 Calls_fn_02040d00_02040880
extern "C" void Calls_fn_02040d00_02040880(Obj* o)
{
    if (func_0204bd80(0x26) != 0) func_02040d00(o);
    func_02045ac0(o);
}

// rom: 0x020408ac Obj_st34
void Obj_st34(Obj* o) {
    o->state = 1;
    o->depth = -1;
    o->pal = 3;
    o->attr = (o->attr & ~0x30u) | 0x10u;
    o->anchor = (void*)data_020d31a0;
    AT7Ew(o) = 900;
    if (AT7Ch(o) == 0) {
        *(u16*)&o->at78[0] = (u16)((((u32)o->x << 26) >> 22) + 16);
        *(u16*)&o->at78[2] = (u16)((((u32)o->y << 26) >> 22) + 16);
        *(u16*)&o->at74[0] = (u16)(data_0213492c[(u8)o->pad52[0] * 2] + ((o->x & 0xfc0) >> 2));
        *(u16*)&o->at76[0] = (u16)(data_0213492e[(u8)o->pad52[0] * 2] + ((o->y & 0xfc0) >> 2));
        o->x = (s16)(o->pad0b * 0x10 + 8 + data_0213492c[(u8)o->pad52[0] * 2]);
        o->y = (s16)(o->timer * 0x10 + 8 + data_0213492e[(u8)o->pad52[0] * 2]);
        L_0208ae30(o);
    }
    *(u16*)&o->at70[0] = (u16)o->x;
    *(u16*)&o->at72[0] = (u16)o->y;
    func_020859e0(o, 0);
}

// rom: 0x020409b0 Obj_st35
void Obj_st35(Obj* o) {
    Obj* e;
    Obj* t;
    if (AT7Ch(o) != 0) {
        AT7Ch(o) = (u16)(AT7Ch(o) - 1);
        return;
    }
    func_0208da4c();
    // Two whole lookups, not one shared index: the ROM tail-merges the smulbb/ldr of each arm.
    if (func_0208de54() == 0) e = *(Obj**)((u8*)g_objptr_0212ced8 + *func_02093b5c() * 0x94);
    else e = *(Obj**)((u8*)g_objptr_0212ced8 + (g_0212c5bc & 3) * 0x94);
    if (e == 0) return;
    if ((u32)(e->x - (s32)AT74(o)) > AT78(o)) return;
    if ((u32)(e->y - (s32)AT76(o)) > AT7A(o)) return;
    if ((e->layer & o->layer) == 0) return;
    if (O45(e) == 0) return;
    if (g_kindflag_0212c584[e->type] & 0x1000) return;
    o->next = e;
    o->state = 2;
    o->attr = (o->attr & ~3u) | 1u;
    o->flags3c = (u8)(o->flags3c | 0x80);
    o->tile = (u8)func_0204fdf0_2(o, e);
    o->attr10 = 0x24000;
    t = func_02076858(15, 12, 0);
    if (t == 0) return;
    func_0205031c(o, t);
}

// rom: 0x02040ad8 Calls_fn_02040be0
extern "C" void Calls_fn_02040be0(Obj* o)
{
    AT7Ew(o) = (u16)(AT7Ew(o) - 1);
    if (AT7Ew(o) == 0) {
        Ent_CommitDir(o);
        func_02040d00(o);
        func_0204be88(o);
        return;
    }
    func_020847c8(o);
    func_02085980(o);
    if (L_020856cc(o, 0x1800) == 0) Obj_st36(o);
}

// rom: 0x02040b3c Calls_fn_02040d60
extern "C" void Calls_fn_02040d60(Obj* o)
{
    Obj* a;
    Obj* b;
    Obj* t;
    a = Func_0204bcc8();
    if (a == 0) return;
    b = func_0204bd00(a);
    if (b == 0) return;
    func_02040d60(o, a);
    a->x -= 4;
    a->room = b;
    a->tile = (u8)((o->pad3e - 2) & 0x1f);
    func_02040d60(o, b);
    b->x += 4;
    b->room = a;
    b->tile = (u8)((o->pad3e + 2) & 0x1f);
    t = func_02076858(15, 2, 0);
    if (t != 0) func_0205031c(o, t);
    func_0204be88(o);
}

// rom: 0x02040be0 Obj_st36
void Obj_st36(Obj* o) {
    func_0208da4c();
    if (func_0208de54() == 0) {
        o->next = *(Obj**)((u8*)g_objptr_0212ced8 + *func_02093b5c() * 0x94);
        o->tile = (u8)((data_020d319c[o->timer++ & 1] + L_02084fd0(o, o->next)) & 0x1f);
    } else {
        s32 best = -1;
        if (O45(o->next) == 0) {
            s32 i;
            for (i = 0; i < g_count_0212c7c8; i++) {
                if (O45(*(Obj**)(&En_table[i * 0x94] + 0x28)) != 0) best = i;
            }
            if (best != -1) o->next = *(Obj**)((u8*)g_objptr_0212ced8 + best * 0x94);
        }
    }
    o->tile = (u8)((data_020d319c[o->timer++ & 1] + L_02084fd0(o, o->next)) & 0x1f);
    o->attr10 = 0x1c000;
    func_02085f80(0x31);
}
