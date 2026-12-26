// Region S05 band b3 - cluster 0x02041edc..0x0204370c.
// Tail of the a14_ent object cluster: the per-type validity probe, the attach pass over the
// global candidate lists, the 13-state move script, the spawn helpers and the stage loader.
// Object layout and shared globals come from a14_ent.h (that band's header); the fields this
// band needs past +0x70 are reached by raw byte casts because a14_ent.h's `Ent` spells
// +0x70/+0x72 as the u16 pair w/h, and several of the offsets below are half-words or
// pointers in the ROM.
#define EXTERN_C_DECL extern "C"

#include "../region.h"
#include "a14_ent.h"
#include "s05_b3_shots.h"
#include "s05_b3_whirlwind.h"

extern "C" const u8 data_020d34d2[];
extern "C" const u8 data_020d34ca[];

extern "C" const u8 data_020d35e0[];

extern "C" const u8 data_020d35fc[];

extern "C" u8 g_0212c7c8[];
extern "C" Ent* Func_0204bcc8(void);
extern "C" void F_02076858(...);
extern "C" const u8 data_020f270c[];

extern "C" void En_flags(...);
extern "C" const u8 data_020d34e2[];
extern "C" const u8 data_020f26c0[];
extern "C" void Ent_Free(...);
extern "C" void data_020d34da(...);
extern "C" void Ent_RecalcBox(Ent* a, Ent* b);
extern "C" void Thumb_02084a7c(Ent* e, const void* t);
extern "C" void data_020d35e4(...);
extern "C" const u8 data_020d360c[];
extern "C" const u32 data_02103800[];
extern "C" const u8 data_020f273c[];

extern "C" const u8 data_020d35f4[];    // the hit box Ent_stF installs at +0x48

extern "C" void func_02041edc(...);
extern "C" void Rand32(...);

extern "C" void SDK_020860dc(...);
extern "C" void func_02041f48(...);
extern "C" void _Z11Game_IsBusyv(...);
extern "C" u8 F_02086080(s32 x, s32 y, s16 dx, s16 dy);   // 0x02086080 thumb

extern "C" u32 Ent_InheritDir(Ent* a, Ent* b);
extern "C" void Pad_SpawnRow(Ent* e, u32 a, u32 b, u32 c);
extern "C" const u16 data_020d35ec[];   // facing by (rand & 3)

extern "C" void Func_020852f8(Ent* a, u32 b, u32 c);
extern "C" void Ent_PlaySfx(...);
extern "C" void Obj_SetTile(...);
extern "C" void L_020856cc(...);

// Historical evidence provenance for this unit's initial 13 NEAR rows, per the reporting contract.
//   tools/verify_matches.py drops every non-MATCH row (line ~271, filters on status == 'MATCH'),
//   so it cannot adjudicate a NEAR at all: the word counts and causes in the tsv notes are
//   differ-derived. Relabelling all 13 as MATCH in a scratch tsv outside docs/ returns
//   "VERIFIED 0/13" - but that line is emitted for three distinct states (compared-and-differs,
//   no-same-sized-function, no-source), so it only adjudicates the EXACT-SIZE rows. Measured
//   from the object: 8 of 13 are exact size and are genuinely adjudicated (Ent_isTarget,
//   Ent_tryAttach, Ent_st9, Ent_stD2, Ent_stF, func_02043428, func_02043520, LoadStage);
//   the other 5 are size-mismatched (Ent_Attach 440/436, Ent_st6 112/116, Ent_st8 244/248,
//   Ent_landTest 348/360, Ent_stE 240/244) and the check compared nothing for them.
//
//   python3 tools/placement.py src/regions/s05_b3.cpp   # 0 size mismatches in this tsv
//   tools/rowcount.py --check                            # no rows lost to duplicate-stripping
//   (cross-file grep of all 34 addresses: the single hit is a14_ent.names.tsv, a names cache,
//    not a claim file - it is where the name Ent_Attach came from)
//
// Initial pool-order leg of the claim (Main's reporting contract: a MATCH row proves nothing outside the
// pool, so pool order needs its own check).  18 of this unit's 21 MATCH rows are VACUOUS for pool
// order - 11 have no pool and 7 have a single slot, so order cannot differ.  The three that
// discriminate are 0x02042220 (2 slots), 0x020422a8 (2) and 0x02042398 (3).  The four symbols
// below carry no address in their declaration, so `tools/pool_check.py` cannot resolve them
// unaided; with these bases supplied every slot of all three rows matches the ROM:
//
//   python3 tools/pool_check.py src/regions/s05_b3.cpp 0x02042220 0x020422a8 0x02042398 \
//     --bases g_entTypeFn=0x020d351c --bases g_entStateFn=0x020d358c \
//     --bases g_entOfsT=0x020d7e58   --bases g_entModeTbl=0x020f26c0

// --- globals this band adds ------------------------------------------------------------------
// u16-tagged 0x94-byte descriptor table at 0x0212cee6, indexed by Ent::type.
struct EntTag { u16 f00; u8 pad[0x92]; };
EXTERN_C_DECL const EntTag g_0212cee6[0x14];
// u8[] at 0x0212ceb5, parallel to the descriptor table with the same 0x94-byte stride.
EXTERN_C_DECL const u8 g_0212ceb5[];
// void (*)(Ent*)[*] at 0x020d351c, indexed by Ent::type.
EXTERN_C_DECL void (*g_entTypeFn[])(Ent*);
// void (*)(Ent*)[*] at 0x020d358c, indexed by Ent::state.
EXTERN_C_DECL void (*g_entStateFn[])(Ent*);
// s16[] at 0x020d7e58: two offset tables 0x40 bytes apart, indexed by Ent::tileAlt.
EXTERN_C_DECL const s16 g_entOfsT[0x140];
// The four candidate entities the attach pass walks: Ent* at +0x28 of each 0x94-byte En_table record.
struct EntTab { u8 pad00[0x28]; Ent* p0; u8 pad1[0x90]; Ent* p1; u8 pad2[0x90];
                Ent* p2; u8 pad3[0x90]; Ent* p3; };
EXTERN_C_DECL EntTab En_table;
// The eight two-word list buckets at 0x0212c6b0; bucket 2 (+0x10) is the attach pass's sentinel.
EXTERN_C_DECL u8 g_0212c6b0[];
// u8 at 0x0212c7c8: the room mode, 2/3/4 select how many candidates the attach pass tries.
EXTERN_C_DECL u8 g_entMode;
#define g_entModeC ((const u8*)&g_entMode)
// u8[] at 0x020f26c0, indexed by (mode - 2) and by (prev->cell + type - 1).
EXTERN_C_DECL const u8 g_entModeTbl[0x20];
// u8[] at 0x020d35e0, indexed by (type - 1).
EXTERN_C_DECL const u8 g_entTypeTbl[0x20];
// u8[] at 0x020d35fc, indexed by (rand & 15).
EXTERN_C_DECL const u8 g_entRandTbl[0x10];
// u16[] at 0x020d35ec, indexed by (rand & 3).
EXTERN_C_DECL const u16 g_entFacingTbl[4];
// The hit box 0x020432dc installs at +0x48.
EXTERN_C_DECL const u8 g_box_020d35f4[];
// Opaque table at 0x020d360c is passed by address to 0x020849f4.
EXTERN_C_DECL const u8 g_020d360c[];
// u8[] at 0x020f270c and the 0xc-byte rows at 0x020f273c the stage loader indexes.
EXTERN_C_DECL const u8 g_020f270c[];
EXTERN_C_DECL const u8 g_020f273c[];
// The 0x68-byte stage record the loader fills, at 0x02134b48.
struct Stage { u8 pad00[0x58]; const u8* row; u16 f[5]; u8 g0; u8 g1; };
EXTERN_C_DECL Stage g_02134b48;   // g_stage
// u8 at 0x021348ec, cleared alongside the stage record.
EXTERN_C_DECL u8 g_021348ec;
// The pointer at Ent+0x4c names an object the landing test reads +0x44 and +0x46 of.  (a14_ent.h
// spells +0x4c as u8[4]; the ROM loads a pointer from it, so it is reached by raw cast here.)
struct EntSub { u8 pad00[0x44]; u8 f44; u8 pad45[1]; s8 f46; };
#define SUB(x) ((const EntSub*)(*(void**)((u8*)(x) + 0x4c)))
// The signed byte at Ent+0x71, named so mwcc keeps the sign-extending load.
struct Ent71 { u8 pad[0x71]; s8 d; };

// --- callees outside the block -------------------------------------------------------------
EXTERN_C_DECL s32  L_020860dc(Ent* e);   // 0x020860dc thumb
EXTERN_C_DECL s32  func_0204fdf0(Ent* a, Ent* b);
EXTERN_C_DECL void func_020852f8(Ent* a, u32 b, u32 c);
EXTERN_C_DECL Ent* func_02045bd4(Ent* a, u32 b, u32 c);
EXTERN_C_DECL void func_0204be88(Ent* e);
EXTERN_C_DECL void func_02076930(Ent* e);
EXTERN_C_DECL void func_02085980(Ent* e);
EXTERN_C_DECL void func_020859e0(Ent* e, u32 a);
EXTERN_C_DECL void func_02085f80(Ent* e, u32 a);
// 0x02085F80 is reached with a single argument at four of the five sites in this band, and
// the ROM leaves r1 stale there, so those call sites go through this one-argument alias.
#define FX80_1(x) ((void (*)(u32))func_02085f80)(x)
EXTERN_C_DECL u32  func_0208455c(void);
EXTERN_C_DECL long long func_0200db54(u32 a, u8 b);
EXTERN_C_DECL s32  func_02042c18(void);
EXTERN_C_DECL void func_0205031c(Ent* a, Ent* b);
EXTERN_C_DECL void func_02050390(Ent* a, Ent* b, u32 c, u32 d);
EXTERN_C_DECL Ent* func_0204bdb8(u32 a);
EXTERN_C_DECL Ent* func_0204bcc8(void);
EXTERN_C_DECL Ent* func_0204bd00(void);
EXTERN_C_DECL void func_0204c178(u32 a, Ent* b);
EXTERN_C_DECL void func_02045f8c(Ent* a, u32 b, u32 c, u32 d);
EXTERN_C_DECL u32  GetGlobalContext(void);
EXTERN_C_DECL u32  Game_IsBusy(void);
EXTERN_C_DECL Ent* func_02076858(u32 a, u32 b, u32 c);
EXTERN_C_DECL void func_020849f4(Ent* a, const void* b);
EXTERN_C_DECL u8   func_02086080(s32 a, s32 b, s16 c, s16 d);
EXTERN_C_DECL void func_0204fd40(Ent* a);
EXTERN_C_DECL void func_020856cc(Ent* a, u32 b);
EXTERN_C_DECL void func_0204361c(Ent* a);
EXTERN_C_DECL void func_02029a50(void* a, u32 b);

// Implemented below, declared here so the calls above resolve.
EXTERN_C_DECL s32  func_02042cc8(Ent* e);
EXTERN_C_DECL void func_02042d7c(Ent* e);
EXTERN_C_DECL void func_02042dc8(Ent* e);
EXTERN_C_DECL void func_02042f30(Ent* e);
EXTERN_C_DECL void func_02043428(Ent* e);
EXTERN_C_DECL void func_02043520(Ent* e);

// forward declarations for asm bodies that call ahead
extern "C" s32 Calls_fn_0204bcc8_02042c18(Ent* e);
s32 Ent_SpawnPartners(Ent* e);
void Ent_landTest(Ent* e);
void Ent_SpawnCrowd(Ent* e);
void Ent_animBits(Ent* e);

// rom: 0x02041edc Ent_isTarget
s32 Ent_isTarget(Ent* e) {
    if (L_020860dc(e)) {
        u32 index = (u32)e->type * sizeof(EntTag);
        if (*(u16*)((u8*)g_0212cee6 + index) & 0x100) return 0;
        if (g_0212ceb5[index] == 1) return 0;
        return e->state != 6;
    }
    return 0;
}

// rom: 0x02041f48 Ent_tryAttach
// The (s32) keeps the ROM's signed `bgt` on the zero-extended deltas.
s32 Ent_tryAttach(Ent* a, Ent* b, u16 c)
{
    Ent* p = b->prev;
    if (p != 0 && p->pad00[8] == 4 && p->pad00[9] == 2) return 0;
    if ((s32)(u16)(b->x - a->x + 6) <= 0xc && (s32)(u16)(b->y - a->y + 6) <= 0xc
        && !(b->state == 2 && b->sub <= 1) && L_020860dc(b)) {
        Ent* n = func_02045bd4(a, 2, 0);
        if (n != 0) {
            n->v38.h.depth = b->v38.h.depth;
            n->room = a->room;
            n->prev = a;
            n->next = b;
            b->prev = n;
            return 1;
        }
    }
    Func_020852f8(b, c, Ent_InheritDir(b, a));
    return 0;
}

// Pulls active players and player tools/items toward this whirlwind (Ent::facing is
// the suction speed in 8.8 px/frame): players and free bombs within 6 px are caught
// by a whirlwind-orbit helper (kind 4, subtype 2), while flying arrows, thrown objects,
// and subtype-2 tools are pulled toward the center at pullSpeed + 0.5 px/frame.
void Ent_Attach(Ent* whirlwind)
{
    switch (gPlayerCount) {
    case 4:
        if (Whirlwind_CanPullPlayer(gPlayers.p3))
            Whirlwind_PullOrCatch(whirlwind, gPlayers.p3, whirlwind->facing);
    case 3:
        if (Whirlwind_CanPullPlayer(gPlayers.p2))
            Whirlwind_PullOrCatch(whirlwind, gPlayers.p2, whirlwind->facing);
    case 2:
        if (Whirlwind_CanPullPlayer(gPlayers.p1))
            Whirlwind_PullOrCatch(whirlwind, gPlayers.p1, whirlwind->facing);
    }
    if (Whirlwind_CanPullPlayer(gPlayers.p0))
        Whirlwind_PullOrCatch(whirlwind, gPlayers.p0, whirlwind->facing);

    Ent* sentinel = ENT_LIST_SENTINEL(ENT_LIST_TOOLS);
    Ent* tool = ENT_LIST_HEAD(ENT_LIST_TOOLS);
    if (tool == 0 || sentinel == tool) return;
    do {
        switch (AS_TOOL(tool)->subKind) {
        case TOOL_BOW_ARROW:
        case TOOL_THROWN_OBJ:
            if (AS_TOOL(tool)->speed == 0) break;
        case TOOL_SUBTYPE_2:
            Actor_MoveByAngle(tool, whirlwind->facing + WHIRLWIND_TOOL_PULL_BONUS, Actor_AngleTo(tool, whirlwind));
            break;
        case TOOL_BOMB:
            if (AS_TOOL(tool)->isChildEffect != 0) break;
            if (AS_TOOL(tool)->state == BOMB_STATE_HELD && AS_TOOL(tool)->subState < BOMB_SUBSTATE_RELEASED) break;
            if (Whirlwind_PullOrCatch(whirlwind, tool, whirlwind->facing + WHIRLWIND_TOOL_PULL_BONUS))
                AS_TOOL(tool)->subState = BOMB_SUBSTATE_DROP_CARRY;
            break;
        }
        tool = AS_TOOL(tool)->nextNode;
    } while (sentinel != tool);
}

// rom: 0x020421f8 Ent_ClearCells
extern "C" void Ent_ClearCells(void* self)
{ *(unsigned char*)((char*)self + 120) = 0x88; *(unsigned char*)((char*)self + 121) = 0x88; *(unsigned char*)((char*)self + 122) = 0x88; *(unsigned char*)((char*)self + 123) = 0x88; *(unsigned char*)((char*)self + 124) = 0x88; *(unsigned char*)((char*)self + 125) = 0x88; *(unsigned char*)((char*)self + 126) = 0x88; *(unsigned char*)((char*)self + 127) = 0x88; }

// rom: 0x02042220 Ent_stB
void Ent_stB(Ent* e) {
    g_entTypeFn[e->type](e);
    Ent* rm = e->room;
    if (rm->pad00[0x70] == 0xff) {
        func_0204be88(e);
    } else {
        e->v38.h.depth = g_entDepth[(rm->anim & 0x70) >> 4];
        if (rm->flags41 == 0xff) e->copy3d = rm->copy3d;
    }
    if (e->room->flags45 != 0) return;
    func_02076930(e);
    func_0204be88(e);
}

// rom: 0x020422a8 Ent_stC
void Ent_stC(Ent* e) {
    g_entStateFn[e->state](e);
    s16 a = g_entOfsT[e->tileAlt];
    s16 b = g_entOfsT[e->tileAlt + 0x40];
    e->x = (s16)(e->room->x + (a * 0x2c >> 8));
    e->y = (s16)(e->room->y - (b * 0x24 >> 8) - 4);
}

// rom: 0x02042318 Ent_st1
void Ent_st1(Ent* e) {
    if (!Calls_fn_0204bcc8_02042c18(e)) return;
    e->state = 1;
    e->timer = 0x78;
    e->attr = (e->attr & ~3u) | 1u;
    e->flags2e = 8;
    e->blend = (e->blend & ~0xcu) | 0xcu;
    e->flags3c |= 0x80;
    *((u8*)e + 0x70) = e->tileAlt;
    e->anchor = (void*)data_020d34e2;
    *((u8*)e + 0x72) = 1;
    func_020859e0(e, 0);
}

// rom: 0x02042398 Ent_st2
void Ent_st2(Ent* e) {
    e->timer--;
    if (e->timer) return;
    *(s8*)((u8*)e + 0x71) = e->tileAlt > 0x80 ? 1 : -1;
    *((u8*)e + 0x73) =
        (u8)((u32)(func_0200db54(func_0208455c(), data_020f26c0[g_0212c7c8[0] - 2]) >> 32) << 1);
    u8 m = e->room->pad00[0x70];
    if (m & g_entSlots[e->follow]) e->state = 2; else e->state = 5;
}

// rom: 0x02042424 Ent_st3
void Ent_st3(Ent* e) {
    if (e->anim & 1) {
        if (Ent_SpawnPartners(e)) {
            e->state = 3;
            e->timer = 15;
            e->flags2e = 0;
        }
        return;
    }
    func_02085980(e);
}

// rom: 0x02042468 Ent_st4
void Ent_st4(Ent* e) {
    func_02085980(*(Ent**)((u8*)e + 0x78));
    func_02085980(*(Ent**)((u8*)e + 0x7c));
    func_02085980(e);
    if (--e->timer) return;
    e->state = 4;
    func_020859e0(e, 1);
    func_020859e0(*(Ent**)((u8*)e + 0x78), 4);
    func_020859e0(*(Ent**)((u8*)e + 0x7c), 5);
}

// rom: 0x020424cc Ent_st5
void Ent_st5(Ent* e) {
    func_02085980(*(Ent**)((u8*)e + 0x78));
    func_02085980(*(Ent**)((u8*)e + 0x7c));
    func_02085980(e);
    if (!(e->anim & 0x80)) return;
    e->state = 5;
    e->flags2e = 8;
    e->room->pad00[0x70] = 0;
    func_020859e0(e, 0);
    func_0204be88(*(Ent**)((u8*)e + 0x78));
    func_0204be88(*(Ent**)((u8*)e + 0x7c));
}

// rom: 0x02042530 Ent_st6
void Ent_st6(Ent* e)
{
    Ent* rm = e->room;
    if ((rm->pad00[0x70] & 3) != 3) return;
    // The (u16) keeps the ROM's ldrsb + and #0xff; a plain s8 add is narrowed to ldrb.
    e->tileAlt += (u16)((Ent71*)e)->d;
    if (e->tileAlt & 0x3f) return;
    e->state = 6;
    *(u8*)((u8*)e + 0x72) = (u8)(*(u8*)((u8*)e + 0x72) & 0xfe);
    rm->pad00[0x70] |= (u8)g_entSlots[e->follow + 2];
}

// The attr-bit mirror that recurs at 0x020425a4 / 0x020425e8 / 0x02042abc: `(v & 0xc0000000u) >> 16`
// and `((v >> 30) << 30) >> 16` both fold to `and #mask / orr lsr #16`.  The destination must be
// written as a left shift by the field's own position - `((v >> 30) & 3u) << 14` - which is what
// selects COGen 13d's rotate pair and reproduces the ROM's `lsr #30 / lsl #30 / orr lsr #16`.
// The mask on the destination half must be `~0xc000u`: spelled as a literal, mwcc materialises the
// constant and costs three extra words.

// rom: 0x020425a4 Ent_st7
void Ent_st7(Ent* e) {
    if (e->room->pad00[0x70] != 0) return;
    e->state = 7;
    u32 v = (e->attr & ~0xc0000000u) | 0x40000000u;
    e->attr = (v & ~0xc000u) | ((v >> 30) & 3u) << 14;
    *(u8*)((u8*)e + 0x71) = 2;
}

// rom: 0x020425e8 Ent_st8
void Ent_st8(Ent* e)
{
    Ent* rm = e->room;
    e->tileAlt += (u16)((Ent71*)e)->d;
    if (rm->pad00[0x70] == 0) return;
    if (e->tileAlt == 0xc0) {
        e->state = 8;
        *(u8*)((u8*)e + 0x71) = 0xff;
        *(u8*)((u8*)e + 0x72) |= 1;
        rm->pad00[0x70] ^= (u8)g_entSlots[e->follow];
        u32 v = (e->attr & ~0xc0000000u) | 0x80000000u;
        e->attr = (v & ~0xc000u) | ((v >> 30) & 3u) << 14;
    } else if (e->tileAlt == 0x40) {
        e->state = 8;
        ((Ent71*)e)->d = 1;
        *(u8*)((u8*)e + 0x72) |= 1;
        rm->pad00[0x70] ^= (u8)g_entSlots[e->follow];
        u32 v = (e->attr & ~0xc0000000u) | 0x80000000u;
        e->attr = (v & ~0xc000u) | ((v >> 30) & 3u) << 14;
    }
}

// rom: 0x020426e0 Ent_st9
void Ent_st9(Ent* e) {
    Ent* rm = e->room;
    if (rm->pad00[0x70] & 4) return;
    e->tileAlt += ((Ent71*)e)->d;
    if (((Ent71*)e)->d > 0) {
        if (e->tileAlt != 0x58) return;
        e->tileAlt = 0x60;
        e->state = 9;
        rm->pad00[0x70] |= g_entSlots[e->follow];
        FX80_1(0x9e);
    } else {
        if (e->tileAlt != 0xa8) return;
        e->tileAlt = 0xa0;
        e->state = 9;
        rm->pad00[0x70] |= g_entSlots[e->follow];
        FX80_1(0x9e);
    }
}

// rom: 0x02042798 Ent_stA
void Ent_stA(Ent* e) {
    u8 m = e->room->pad00[0x70];
    if (m & 3) return;
    if (m & g_entSlots[e->follow + 2]) e->state = 10; else e->state = 13;
}

// rom: 0x020427d4 Ent_stB11
void Ent_stB11(Ent* e) {
    if (e->anim & 1) {
        if (Ent_SpawnPartners(e)) {
            e->state = 11;
            *(u16*)((u8*)e + 0x76) = 300;
            *((u8*)e + 0x74) = 0;
        }
        return;
    }
    func_02085980(e);
}

// rom: 0x02042818 Ent_st12
void Ent_st12(Ent* e) {
    func_02085980(e);
    *(u16*)((u8*)e + 0x76) = *(u16*)((u8*)e + 0x76) - 1;
    if (*(u16*)((u8*)e + 0x76) > 0x5a) {
        Ent_landTest(e);
        if ((*(Ent**)((u8*)e + 0x78))->anim) (*(Ent**)((u8*)e + 0x78))->flags3c |= 0x80;
        else func_02085980(*(Ent**)((u8*)e + 0x78));
        if ((*(Ent**)((u8*)e + 0x7c))->anim) (*(Ent**)((u8*)e + 0x7c))->flags3c |= 0x80;
        else func_02085980(*(Ent**)((u8*)e + 0x7c));
        return;
    }
    if (*(u16*)((u8*)e + 0x76) > 0x1e) {
        (*(Ent**)((u8*)e + 0x78))->flags3c &= 0x7f;
        (*(Ent**)((u8*)e + 0x7c))->flags3c &= 0x7f;
        func_02085980(*(Ent**)((u8*)e + 0x78));
        func_02085980(*(Ent**)((u8*)e + 0x7c));
        return;
    }
    if (*(u16*)((u8*)e + 0x76) == 0x1e) {
        Ent_SpawnCrowd(e);
        (*(Ent**)((u8*)e + 0x78))->flags3c |= 0x80;
        (*(Ent**)((u8*)e + 0x7c))->flags3c |= 0x80;
        return;
    }
    if (*(u16*)((u8*)e + 0x76)) return;
    e->state = 12;
    (*(Ent**)((u8*)e + 0x78))->flags3c &= 0x7f;
    (*(Ent**)((u8*)e + 0x7c))->flags3c &= 0x7f;
    func_020859e0(e, 1);
    func_020859e0(*(Ent**)((u8*)e + 0x78), 4);
    func_020859e0(*(Ent**)((u8*)e + 0x7c), 5);
}

// rom: 0x0204294c Ent_st13
void Ent_st13(Ent* e) {
    func_02085980(*(Ent**)((u8*)e + 0x78));
    func_02085980(*(Ent**)((u8*)e + 0x7c));
    func_02085980(e);
    if (!(e->anim & 0x80)) return;
    e->state = 13;
    e->room->pad00[0x70] = 0;
    func_020859e0(e, 0);
    func_0204be88(*(Ent**)((u8*)e + 0x78));
    func_0204be88(*(Ent**)((u8*)e + 0x7c));
}

// rom: 0x020429a8 Ent_stIdle
void Ent_stIdle(Ent* e) {
    if (!(e->room->pad00[0x70] & 3)) return;
    e->state = 1;
    e->timer = 0x3c;
}

// rom: 0x020429c8 Ent_stD0
void Ent_stD0(Ent* e) {
    if (e->state == 0) {
        e->state = 1;
        e->attr = (e->attr & ~3u) | 1u;
        e->anchor = (void*)data_020d34d2;
        func_020859e0(e, 2);
        Ent_animBits(e);
    }
    func_02050390(e->prev, e, 0, 1);
    if (e->anim & 2) {
        if (*((u8*)e + 0x70) != 0) return;
        *((u8*)e + 0x70) = 1;
        FX80_1(0x9c);
        return;
    }
    *((u8*)e + 0x70) = 0;
}

// rom: 0x02042a5c Ent_stD1
void Ent_stD1(Ent* e) {
    if (e->state == 0) {
        e->state = 1;
        e->attr = (e->attr & ~3u) | 1u;
        e->anchor = (void*)data_020d34ca;
        func_020859e0(e, 3);
        Ent_animBits(e);
    }
    func_02050390(e->prev, e, 0, 1);
}

// rom: 0x02042abc Ent_stD2
void Ent_stD2(Ent* e) {
    if (e->state == 0) {
        e->state = 1;
        e->attr = (e->attr & ~3u) | 1u;
        e->flags2e = 8;
        e->blend = (e->blend & ~0xcu) | 0xcu;
        e->flags3c |= 0x80;
        e->anchor = (void*)data_020d34da;
        func_020859e0(e, 6);
    }
    u32 a0 = (e->attr & ~0xc0000000u) | 0x40000000u;
    e->attr = (a0 & ~0xc000u) | ((a0 >> 30) & 3u) << 14;
    func_02085980(e);
    Ent* rm = e->room;
    Ent* pv = e->prev;
    u32 a = *(u32*)((u8*)rm + 0x30);
    u32 dx = (s32)(*(u32*)((u8*)pv + 0x30) - a) >> 2;
    a += dx * e->follow;
    *(u32*)((u8*)e + 0x30) = a;
    a = *(u32*)((u8*)rm + 0x34);
    u32 dy = (s32)(*(u32*)((u8*)pv + 0x34) - a) >> 2;
    a += dy * e->follow;
    *(u32*)((u8*)e + 0x34) = a;
    if (!(*(u8*)((u8*)pv + 0x72) & 1)) return;
    if (pv->tileAlt == 0x60) {
        s16 x = e->x, y = e->y;
        if (e->follow == 2) { e->x = (s16)(x + 2); e->y = (s16)(y - 4); }
        else { e->x = (s16)(x + 4); e->y = (s16)(y - 6); }
    } else if (pv->tileAlt == 0xa0) {
        s16 x = e->x, y = e->y;
        if (e->follow == 2) { e->x = (s16)(x - 2); e->y = (s16)(y - 4); }
        else { e->x = (s16)(x - 4); e->y = (s16)(y - 6); }
    }
    u32 z = (e->attr & ~0xc0000000u) | 0x80000000u;
    e->attr = (z & ~0xc000u) | ((z >> 30) & 3u) << 14;
}

// rom: 0x02042c18 Calls_fn_0204bcc8_02042c18
extern "C" s32 Calls_fn_0204bcc8_02042c18(Ent* e)
{
    Ent* a = Func_0204bcc8();
    if (a != 0) {
        Ent* b = func_0204bd00();
        if (b != 0) {
            a->pad00[8] = 3;
            b->pad00[8] = 3;
            a->pad00[9] = 0x30;
            b->pad00[9] = 0x30;
            a->type = 3;
            b->type = 3;
            a->follow = 2;
            b->follow = 3;
            a->room = e->room;
            b->room = e->room;
            a->prev = e;
            b->prev = e;
            *((u8*)b + 0x70) = e->tileAlt;
            Ent_RecalcBox(e, a);
            Ent_RecalcBox(e, b);
            func_0204c178(4, a);
            func_0204c178(4, b);
            return 1;
        }
    }
    return 0;
}

// rom: 0x02042cc8 Ent_SpawnPartners
s32 Ent_SpawnPartners(Ent* e) {
    Ent* a = Func_0204bcc8();
    if (!a) goto done;
    Ent* b = func_0204bd00();
    if (!b) goto done;
    a->pad00[8] = 3;
    b->pad00[8] = 3;
    a->pad00[9] = 0x30;
    b->pad00[9] = 0x30;
    a->type = 1;
    b->type = 2;
    a->room = e->room;
    b->room = e->room;
    a->prev = e;
    b->prev = e;
    func_0205031c(e, a);
    func_0205031c(e, b);
    u32 k = 4;
    func_0204c178(k, a);
    func_0204c178(k, b);
    *(Ent**)((u8*)e + 0x78) = a;
    *(Ent**)((u8*)e + 0x7c) = b;
    FX80_1(0xa2);
    return 1;
done:
    return 0;
}

// rom: 0x02042d7c Ent_animBits
void Ent_animBits(Ent* e) {
    u8 v = g_entModeTbl[e->prev->pad00[0x73] + e->type - 1];
    e->attr = (e->attr & ~0xf00000u) | ((u32)(v & 0xf) << 20);
    e->attr = (e->attr & ~0xf0000u) | ((u32)(((e->attr << 8) >> 28) & 0xf) << 16);
}

// rom: 0x02042dc8 Ent_landTest
void Ent_landTest(Ent* e)
{
    u32 m = 0;
    Ent* a = *(Ent**)((u8*)e + 0x78);
    u8 f = a->flags41;
    if ((f & 0x80) && (u16)(f - 0x84) <= 0x9f) {
        m |= 0x10;
        if (((a->attr << 8) >> 28) - 7 == ((const u8*)SUB(a))[0xa]) m |= 1;
    }
    a = *(Ent**)((u8*)e + 0x7c);
    f = a->flags41;
    if ((f & 0x80) && (u16)(f - 0x84) <= 0x9f) {
        m |= 0x20;
        if (((a->attr << 8) >> 28) - 7 == ((const u8*)SUB(a))[0xa]) m |= 2;
    }
    if (m == 0) return;
    if ((m & 3) != 3) return;
    e->room->flags41 = 0xff;
    s8 d = SUB(*(Ent**)((u8*)e + 0x78))->f46;
    e->room->copy3d = d < 0 ? -0x10 - d : d + 0x10;
    e->prev->copy3d = e->room->copy3d;
    u8 w = SUB(*(Ent**)((u8*)e + 0x7c))->f44;
    u8 v = SUB(*(Ent**)((u8*)e + 0x78))->f44;
    if (v <= w) v = w;
    GetGlobalContext();
    if (!Game_IsBusy()) v >>= 1;
    Ent* rm = e->room;
    rm->flags45 = rm->flags45 > v ? rm->flags45 - v : 0;
    *((u8*)e + 0x3e) = 0;
    Pad_SpawnRow(e, e->flags74++, 0, 8);
    FX80_1(0x2d);
}

// Ent_SpawnCrowd: the boss's hand attack, one of three picked at random: three bolts side by side going
// down, three bolts fanning out downwards, or four sparks fanning out downwards. Shots there is no room
// for are left out. (Ent::tileAlt is a shot's direction, Ent::room the actor that shot it.)
// rom: 0x02042f30 Ent_SpawnCrowd
void Ent_SpawnCrowd(Ent* boss) {
    u32 attack = RandomU32() % 3;
    switch (attack) {
    case 0: {
        Ent* bolt = Ent_SpawnShot(SHOT_KIND_BOLT);
        if (bolt) {
            bolt->type = BOLT_VARIANT_2;
            bolt->follow = BOLT_LAUNCHED;
            bolt->tileAlt = SHOT_DIR_DOWN;
            bolt->room = boss;
            Ent_PlaceAt(boss, bolt);
        }
        bolt = Ent_SpawnShot(SHOT_KIND_BOLT);
        if (bolt) {
            bolt->type = BOLT_VARIANT_2;
            bolt->follow = BOLT_LAUNCHED;
            bolt->tileAlt = SHOT_DIR_DOWN;
            bolt->room = boss;
            Ent_PlaceAtOffset(boss, bolt, PIXELS(-12), 0);
        }
        bolt = Ent_SpawnShot(SHOT_KIND_BOLT);
        if (!bolt) return;
        bolt->type = BOLT_VARIANT_2;
        bolt->follow = BOLT_LAUNCHED;
        bolt->tileAlt = SHOT_DIR_DOWN;
        bolt->room = boss;
        Ent_PlaceAtOffset(boss, bolt, PIXELS(12), 0);
        return;
    }
    case 1: {
        Ent* bolt = Ent_SpawnShot(SHOT_KIND_BOLT);
        if (bolt) {
            bolt->type = BOLT_VARIANT_3;
            bolt->follow = BOLT_LAUNCHED;
            bolt->tileAlt = SHOT_DIR_DOWN;
            bolt->room = boss;
            Ent_PlaceAt(boss, bolt);
        }
        bolt = Ent_SpawnShot(SHOT_KIND_BOLT);
        if (bolt) {
            bolt->type = BOLT_VARIANT_3;
            bolt->follow = BOLT_LAUNCHED;
            bolt->tileAlt = SHOT_DIR_DOWN - 3;
            bolt->room = boss;
            Ent_PlaceAt(boss, bolt);
        }
        bolt = Ent_SpawnShot(SHOT_KIND_BOLT);
        if (!bolt) return;
        bolt->type = BOLT_VARIANT_3;
        bolt->follow = BOLT_LAUNCHED;
        bolt->tileAlt = SHOT_DIR_DOWN + 3;
        bolt->room = boss;
        Ent_PlaceAt(boss, bolt);
        return;
    }
    case 2: break;
    default: return;
    }
    Ent* spark = Ent_SpawnShot(SHOT_KIND_SPARK);
    if (spark) { spark->type = SPARK_VARIANT_SPARK; spark->tileAlt = SHOT_DIR_DOWN + 4; Ent_PlaceAt(boss, spark); }
    spark = Ent_SpawnShot(SHOT_KIND_SPARK);
    if (spark) { spark->type = SPARK_VARIANT_SPARK; spark->tileAlt = SHOT_DIR_DOWN + 2; Ent_PlaceAt(boss, spark); }
    spark = Ent_SpawnShot(SHOT_KIND_SPARK);
    if (spark) { spark->type = SPARK_VARIANT_SPARK; spark->tileAlt = SHOT_DIR_DOWN - 2; Ent_PlaceAt(boss, spark); }
    spark = Ent_SpawnShot(SHOT_KIND_SPARK);
    if (spark) { spark->type = SPARK_VARIANT_SPARK; spark->tileAlt = SHOT_DIR_DOWN - 4; Ent_PlaceAt(boss, spark); }
    PlaySfx(SFX_BOSS_SPARKS);
}

// rom: 0x02043148 Ent_canRetry
s32 Ent_canRetry(Ent* e) {
    return e->pad00[8] == 3 && e->pad00[9] == 0x30 && e->type == 0
        && e->state == 11 && *(u16*)((u8*)e + 0x76) > 0x5a;
}

// rom: 0x02043184 Ent_partnerRow
u32 Ent_partnerRow(Ent* e) {
    if (e->pad00[8] == 3 && e->pad00[9] == 0x30) {
        return (((*(Ent**)((u8*)e + 0x7c))->attr << 8) >> 28) - 7 & 0xff;
    }
    return 0xff;
}

// rom: 0x020431b8 Tail_fn_02084a7c_020431b8
extern "C" void Tail_fn_02084a7c_020431b8(Ent* e)
{
    Thumb_02084a7c(e, data_020d360c);
}

// rom: 0x020431cc Dispatch_14_020431cc
extern "C" void Dispatch_14_020431cc(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d35e4)[((unsigned char*)self)[20]](self); }

// rom: 0x020431e8 Ent_stE
void Ent_stE(Ent* e) {
    if ((u8)(e->flags41 - 0x84) <= 0x9e) {
        u8 v = *(u8*)((u8*)e + 0x3e);
        e->tileAlt = v;
        if (v & 0xf) e->attr = (e->attr & ~4u) | ((((u32)((s32)v >> 4)) ^ 1) & 1) << 2;
        e->facing = 0x480;
        u8 t = e->type ? data_020d35e0[e->type - 1] : data_020d35fc[func_0208455c() & 0xf];
        Ent* p = func_02076858(0, t, 1);
        if (p) {
            p->tileAlt = (u8)((e->tileAlt ^ 0x10) | 0x80);
            func_0205031c(e, p);
        }
    } else if (e->flags41 == 0x80) {
        u8 d = (u8)((func_0208455c() & 1) ? 2 : -2);
        u8 v = (u8)(e->tileAlt + d);
        e->tileAlt = v & 0x1f;
    }
    func_020849f4(e, data_020d360c);
}

// rom: 0x020432dc Ent_stF
void Ent_stF(Ent* e)
{
    e->state = 1;
    u32 a = (e->attr & ~3u) | 1;
    e->attr = a;
    e->flags2e = 4;
    e->v38.h.depth = -2;
    e->anchor = (void*)data_020d35f4;
    if (e->type) e->attr = (a & ~0x30u) | 0x10;
    if (e->tileAlt == 0xff) {
        u32 rx = func_0208455c();
        u32 ry = func_0208455c();
        e->tileAlt = F_02086080(e->x, e->y, (s16)((rx & 0x1f) + 0x1d8), (s16)((ry & 0x1f) + 0x1e8));
    }
    if (e->facing == 0) e->facing = data_020d35ec[func_0208455c() & 3];
    func_0204361c(e);
    u8 v = e->tileAlt;
    if (v & 0xf) e->attr = (e->attr & ~4u) | ((((u32)((s32)v >> 4)) ^ 1) & 1) << 2;
    func_020859e0(e, 0);
}

// rom: 0x020433dc Ent_stG
void Ent_stG(Ent* e) {
    func_02085980(e);
    func_02043428(e);
    if ((u16)(e->x - 0x168) < 0x120 && (u16)(e->y - 0x190) < 0xd0) return;
    func_0204be88(e);
}

// Script cursor block of the mover: +0x70 the u16 script pointer, +0x74 the current op, +0x75 the
// signed step, +0x76 the step count, +0x78 the timer, +0x7a its period.  The timer is decremented
// through a volatile view because the ROM re-loads it after every store.
#define S05_H(e, o) (*(u16*)((u8*)(e) + (o)))
#define S05_VH(e, o) (*(volatile u16*)((u8*)(e) + (o)))
#define S05_W(e, o) (*(u32*)((u8*)(e) + (o)))

// rom: 0x02043428 func_02043428
void func_02043428(Ent* e)
{
    switch (*(u8*)((u8*)e + 0x74)) {
    case 0:
        func_0204fd40(e);
        S05_VH(e, 0x78)--;
        if (S05_VH(e, 0x78) != 0) return;
        func_02043520(e);
        break;
    case 1:
        func_0204fd40(e);
        S05_VH(e, 0x78)--;
        if (S05_VH(e, 0x78) != 0) return;
        S05_VH(e, 0x78) = S05_H(e, 0x7a);
        e->tileAlt = (e->tileAlt + *(s8*)((u8*)e + 0x75)) & 0x1f;
        if (--*(u8*)((u8*)e + 0x76) != 0) return;
        func_02043520(e);
        break;
    case 2:
        func_0204fd40(e);
        L_020856cc(e, 0x2000);
        if (e->v38.h.depth < -2) return;
        e->v38.h.depth = -2;
        func_02043520(e);
        break;
    case 3:
        S05_VH(e, 0x78)--;
        if (S05_VH(e, 0x78) != 0) return;
        func_02043520(e);
        break;
    }
}

// rom: 0x02043520 func_02043520
void func_02043520(Ent* e)
{
    u16* p = *(u16**)((u8*)e + 0x70);
    if (*p == 0xffff)
        return;
    *(u8*)((u8*)e + 0x74) = *p;
    switch (*p++) {
    case 0:
        S05_H(e, 0x78) = *p++;
        if (*p != 0xffff) S05_W(e, 0xc) = *p;
        p++;
        if (*p != 0xffff) e->tileAlt = *p;
        p++;
        break;
    case 1:
        S05_H(e, 0x7a) = *p++;
        if (*p != 0xffff) S05_W(e, 0xc) = *p;
        p++;
        *(s8*)((u8*)e + 0x75) = *p++;
        *(u8*)((u8*)e + 0x76) = *p++;
        e->tileAlt = (e->tileAlt + *(s8*)((u8*)e + 0x75)) & 0x1f;
        S05_H(e, 0x78) = S05_H(e, 0x7a);
        break;
    case 2:
        S05_W(e, 0x10) = p[0] + (p[1] << 16);
        p += 2;
        if (*p != 0xffff) S05_W(e, 0xc) = *p;
        p++;
        if (*p != 0xffff) e->tileAlt = *p;
        p++;
        break;
    case 3:
        S05_H(e, 0x78) = *p++;
        break;
    }
    *(u16**)((u8*)e + 0x70) = p;
}

// rom: 0x0204361c Tail_fn_02043520
extern "C" void Tail_fn_02043520(Ent* e)
{
    *(u32*)((u8*)e + 0x70) = data_02103800[e->follow];
    func_02043520(e);
}

// rom: 0x0204363c LoadStage
void LoadStage(void) {
    func_02029a50(&g_02134b48, 0x68);
    const u8* m = g_0212c7c8;
    g_02134b48.pad00[0] = 0;
    g_021348ec = 0;
    if (m[1] == 2) {
        g_02134b48.row = (const u8*)(data_020f273c
            + ((const u8 (*)[8])data_020f270c)[m[3] + 3][func_0208455c() & 7] * 0xc);
    } else {
        g_02134b48.row = (const u8*)(data_020f273c
            + ((const u8 (*)[8])data_020f270c)[m[6] - 1][func_0208455c() & 7] * 0xc);
    }
    const u16* q = (const u16*)g_02134b48.row;
    g_02134b48.f[0] = q[0];
    g_02134b48.f[1] = q[1];
    g_02134b48.f[2] = q[2];
    g_02134b48.f[3] = q[3];
    g_02134b48.f[4] = q[4];
    g_02134b48.g0 = ((const u8*)q)[0xa];
    g_02134b48.g1 = ((const u8*)q)[0xb];
}

