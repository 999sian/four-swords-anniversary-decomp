
#include "../region.h"
#include "s08_rupee_tag.h"
#include "s08_boss_reward.h"
extern "C" void En_dirtyByte(...);
extern "C" const unsigned char data_020d88c4[];   // [kind][2][8] spawn ids

extern "C" void En_slotA(...);
extern "C" const unsigned char data_021154f0[];   // 4 speeds, 4.12

extern "C" void data_02115398(...);
extern "C" void data_020d8860(...);
extern "C" void func_02021df4(...);
extern "C" void data_02115428(...);
extern "C" void data_0211540c(...);
extern "C" void En_table(...);
extern "C" void F_02076858(...);
extern "C" void data_02115404(...);
extern "C" void data_02115414(...);
extern "C" void data_0211541c(...);
extern "C" void g_frameCounter(...);
extern "C" void func_0204fd40(...);
extern "C" void data_020d8874(...);
extern "C" void Ent_RecalcBox(...);
extern "C" void func_02050390(...);
extern "C" unsigned short data_020d8884[];   // per-stage {x, y} start positions
extern "C" void data_020d8908(...);
extern "C" void data_02115504(...);
extern "C" void data_02115530(...);

extern "C" void Pad_BitMask(...);


extern "C" void Ent_Free(...);

extern "C" void a5_sound(...);


extern "C" void Obj_SetTile(...);
// Cluster 0x02057ccc..0x0205f848: the mid-image "mask" actor subsystem.
//
// The recurring object is the same per-slot actor record the neighbouring 0x0205b67c cluster
// uses (see src/regions/a16.cpp for the wider struct): byte +0x14 is the 1..N state index,
// +0x17 a down-counting sub-step timer, +0x18 a direction/step index, +0x1C a packed control
// word, +0x4C a pointer to an owning record whose +0x1C is merged in, and +0x52 a slot index
// into a global table of 4-byte words at 0x02134954.  A table of state thunks is dispatched
// with `blx r1`.  Actors are spawned through F_02076858 with class id 13 and the per-slot
// records are 0x94 bytes at 0x0212CEB0.

#define EXTERN_C_DECL extern "C"

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

struct MsAct;
struct Slot;                              // the 0x94-stride per-slot record

extern "C" {
void  Sfx_Play(int id);                       // 0x02076FE0  a5_sound
void* Spawn(s32 id, s32 a, s32 b);            // 0x02076858  F_02076858
void  Ms_OnHit(MsAct* a);                      // 0x0204BE88  Ent_Free
void  Ent_CommitDir(MsAct* a);                // 0x020768D8
s32   f20460e8(s32 a, s32 b);                 // 0x020460E8
void  f204fd40(MsAct* a);                     // 0x0204FD40
s32   f2083c84(MsAct* a);                     // 0x02083C84 (thumb)
void  f2085980(MsAct* a);                     // 0x02085980 (thumb)
void  f20859e0(MsAct* a, s32 b);              // 0x020859E0 (thumb)
void Ent_PlaySfx(s32 a);                    // 0x02085F80 (thumb); only the sound id is consumed
u32   Rand32(void);                           // 0x0208455C (thumb); takes no argument
void* GetGlobalContext();                     // 0x0208DA4C
s32   Game_IsBusy();                          // 0x0208DE54
Slot* f204bcc8(void);                         // 0x0204BCC8
void  f2045b74(MsAct* a, Slot* s);            // 0x02045B74
void  f204c178(s32 a, Slot* s);               // 0x0204C178
void* f2084670(void* a, u8 b);                // 0x02084670 (thumb)
void  f2021c28(s32 a, u16 b, u16 c);          // 0x02021C28
void  f2021df4(s32 a, u16 b, u16 c);          // 0x02021DF4
long long f200db54(s32 a, s32 b);           // 0x0200DB54; quotient in r0, remainder in r1
void  f205031c(MsAct* a, MsAct* b);           // 0x0205031C
void  f2057f30(MsAct* a);                     // 0x02057F30
void  f2058280(MsAct* a);                     // 0x02058280
void  f20583e4(MsAct* a);                     // 0x020583E4, 0x0205B5BC slice
void  f205a8e8(MsAct* a);                     // 0x0205A8E8
Slot* f20769d4(MsAct* a, u8 b); // 0x020769D4
}

extern u32   g_msTable[];                   // 0x02134954, 4-byte entries
extern void* g_msThunks[];                  // 0x02115530
struct SlotP { MsAct* p; u8 pad[0x90]; };   // the 0x94-stride records' +0x28 actor pointer
extern SlotP g_0212ced8[];                  // 0x0212CED8 (the global name g_slots is 0x02134954)
extern u8    g_0212c4dc;                    // 0x0212C4DC
extern u8 g_0212c7c8[];                     // 0x0212C7C8 context block / byte table
extern u16   g_0212c594;                    // 0x0212C594
extern u16   g_0212c5bc;                    // 0x0212C5BC
extern u16   g_0212c648[24];                // 0x0212C648
extern u8    g_021349c0[0x40];              // 0x021349C0
extern u32   g_020d87a0[1];                 // 0x020D87A0
extern u8    g_020d8850[];                    // 0x020D8850
extern u8    g_020d8858[];                    // 0x020D8858
extern u8    g_020d410c[0x40];              // 0x020D410C
extern u8    g_0212c81c[0x40];              // 0x0212C81C
extern const u8** g_020f26dc[];              // 0x020F26DC, each player-kind table has row pointers
struct Rec94 {                              // the 0x94-stride per-player records
    u8     f00[0x0C];
    u8     f0C;
    u8     f0D[0x28 - 0x0D];
    MsAct* p;                               // +0x28 the player's actor (0x0212CED8 for record 0)
    u8     f2C[0x38 - 0x2C];
    u8     f38;
    u8     f39[0x8B - 0x39];
    u8     f8B_0 : 2;
    u8     f8B_2 : 2;                       // +0x8B bits 2..3
    u8           : 4;
    u8     f8C[0x94 - 0x8C];
};
extern Rec94 g_0212ceb0[4];                 // 0x0212CEB0
extern u16   g_0211a4c4[64];               // 0x0211A4C4, 4 bytes per actor kind

struct Slot {                              // 0x94 bytes, indexed by the 0x0B field
    u8    f00[0x08];
    u8    f08;
    u8    f09;
    u8    f0A;
    u8    f0B;
    u8 f0C[0x10 - 0x0C];
    s32 f10;
    u8 f14[0x17 - 0x14];
    u8    f17;
    u8    f18[0x32 - 0x18];
    s16   f32;
    s16   f34;
    s16   f36;
    s16   f38;
    s16   f3A;
    s16   f3C;
    s16   f3E;
    u8    f40[0x94 - 0x40];
};

struct MsFlags {                            // the packed control word at +0x1C (see a15_entity.h)
    u32 f0 : 2;
    u32    : 2;
    u32 f1 : 2;
    u32 f2 : 2;
    u32    : 2;
    u32 f3b : 2;
    u32    : 2;
    u32 f3 : 2;
    u32 f4 : 4;
    u32    : 10;
    u32 f5 : 2;
};

struct MsAct {
    u8    f00[0x0A];
    u8    f0A;    // actor kind / class id
    u8    f0B;    // sub-kind, and the slot index (0..3)
    s32   f0C;
    s32   f10;
    u8    f14;    // state
    u8    f15;
    u8    f16;
    u8    f17;    // sub-step timer
    u8    f18;    // direction / step index
    u8    f19;
    u8    f1A;
    u8    f1B;    // animation id
    union {
        u32     f1C;  // packed control word
        MsFlags fl;
    };
    u8    f20;    // palette / effect id
    u8    f21;
    u8    f22;
    u8    f23;
    u8    f24[0x29 - 0x24];
    u8    f29;    // a one-shot flag
    u8    f2A;    // selected entry from the 0x0211A4C4 table
    u8    f2B;
    u8    f2C[0x32 - 0x2C];
    s16   f32;    // 12.4 fixed-point screen x
    s16   f34;
    s16   f36;    // 12.4 fixed-point screen y
    s16   f38;
    s16   f3A;    // cooldown
    u8    f3C[0x45 - 0x3C];
    u8    f45;    // a byte counter that saturates at 0xFF
    u8    f46[0x48 - 0x46];
    void* f48;
    MsAct* f4C;   // the owner whose +0x1C is merged in
    u16   f50;
    u8    f52;    // slot index into g_msTable
    u8    f53;
    MsAct* f54;   // a related record
    u8    f55[0x5E - 0x58];
    u8    f5E;
    u8    f5F[0x60 - 0x5F];
    union {
        s32 f60;
        s16 f60h;
    };
    s32   f64;
    u8    f68[0x70 - 0x68];
    u8    f70;    // a small triple copied into a spawned record
    u8    f71;
    u8    f72;
    u8    f73[0x7C - 0x73];
    u16   f7C;
    u16   f7E;
};

// forward declarations for asm bodies that call ahead
extern "C" void Ms_EnterB(MsAct* a);
extern "C" u8 data_020d410c[];
extern "C" const u8** data_020f26dc[];
extern "C" s8 data_021154f4[];
extern "C" u32 data_020d87a0[];
extern "C" u16 data_0211a4c4[];
extern "C" u8 data_0212c81c[];
extern "C" void func_0205784c(MsAct* a, MsAct* b);
extern "C" long long func_0200db54(s32 a, s32 b);
extern "C" MsAct* func_020769d4(MsAct* a, u8 b);
extern "C" s32 L_02083c84(MsAct* a);
extern "C" s32 L_02084670(void* a, u8 b);

// rom: 0x02057d58
extern "C" void Ms_Enter(MsAct* a)
{
    a->f14 = 2;
    if (a->f70 != 0x12) {
        if (a->f32 != 0 || a->f36 != 0) {
            a->fl.f0 = 1;
        }
    }
    if (L_02084670(data_020d87a0, a->f70)) {
        a->f18 = 1;
        a->f20 = 0xF4;
        a->fl.f4 = 1;
        a->fl.f2 = 2;
        a->f1B = 0x91;
    }
    f20859e0(a, 0);
}

// rom: 0x02057dec
extern "C" void Ms_SpawnHit(MsAct* a) {
    Slot* s = f204bcc8();
    if (s == 0) {
        return;
    }
    s->f08 = 3;
    s->f09 = a->f70;
    s->f0A = a->f71;
    s->f0B = a->f72;
    s->f17 = a->f17;
    f2045b74(a, s);
    f204c178(4, s);
    a->f29 = 0;
}

// rom: 0x02057e4c func_02057e4c
extern "C" void func_02057e4c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02115398)[((unsigned char*)self)[20]](self); }

// rom: 0x02057e68 func_02057e68
extern "C" void func_02057e68(MsAct* a)
{
    Ms_EnterB(a);
}

// rom: 0x02057e74
extern "C" void Ms_EnterB(MsAct* a)
{
    u16* tile = &data_0211a4c4[a->f0A * 2];
    a->f1C &= ~3u;
    a->fl.f3 = a->f4C->fl.f3;
    a->fl.f5 = a->f4C->fl.f5;
    a->f14++;
    a->f2A = *tile;
    ((void (*)(MsAct*, int))Obj_SetTile)(a, a->f2A);
    a->f17 = 0x24;
}

// rom: 0x02057ef4
extern "C" void Ms_TickC(MsAct* a) {
    a->f17 = a->f17 - 1;
    if (a->f17 != 0) {
        return;
    }
    a->f1C = (a->f1C & ~3u) | 1u;
    a->f17 = 0x20;
    a->f14 = a->f14 + 1;
}

// rom: 0x02057f30 func_02057f30
extern "C" void func_02057f30(MsAct* a)
{
    func_0205784c(a, a->f4C);
}

// rom: 0x02057f40
extern "C" void Ms_TickD(MsAct* a) {
    if (g_0212c5bc & 1) {
        a->f3A = a->f3A - 1;
    }
    a->f17 = a->f17 - 1;
    if (a->f17 != 0) {
        return;
    }
    MsAct* o = a->f4C;
    a->f17 = 0x3C;
    a->f32 = o->f32;
    a->f36 = o->f36 + 1;
    a->f3A = 0x3C - 0x4F;
    a->fl.f3 = 0;
    a->fl.f5 = 1;
    f2057f30(a);
    a->f14 = a->f14 + 1;
}

// rom: 0x02057fcc func_02057fcc
extern "C" void func_02057fcc(MsAct* a)
{
    if (--a->f17 != 0) return;
    Ms_OnHit(a);
}

// rom: 0x02057fec func_02057fec
extern "C" void func_02057fec(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d8860)[((unsigned char*)self)[20]](self); }

// rom: 0x02058008
extern "C" void Ms_EnterE(MsAct* a) {
    s32 st = a->f14 + 1;
    a->f14 = st;
    a->f60 = f20460e8(a->f0A, st);
    s32 dy = (a->f36 - g_0212c648[13]) >> 4;
    s32 dx = (a->f32 - g_0212c648[12]) >> 4;
    a->f7C = (u16)(dy * 64 | dx);
    if (a->f0B & 2) {
        a->f48 = g_020d8858;
    } else {
        a->f48 = g_020d8850;
    }
}

// rom: 0x02058078
extern "C" void Ms_TickE(MsAct* a) {
    s32 m = a->f60;
    if ((m & g_msTable[a->f52]) == m) {
        a->f14 = a->f14 + 1;
    }
}

// rom: 0x020580a4
extern "C" void Ms_TickF(MsAct* a) {
    switch (a->f0B) {
    case 0:
    case 1:
        f2021c28(0x107, a->f7C, a->f50);
        f205a8e8(a);
        break;
    }
    Sfx_Play(0x10);
    Ent_CommitDir(a);
    if (!(a->f0B & 1)) {
        Ms_OnHit(a);
    }
    a->f14 = a->f14 + 1;
    a->f7E = a->f17 * 0x3C;
}

// rom: 0x0205811c
extern "C" void Ms_TickG(MsAct* a)
{
    s32 m;
    if (a->f0B != 1) {
        return;
    }
    if (L_02083c84(a) == 0x108) {
        Ms_OnHit(a);
        return;
    }
    m = a->f60;
    if ((m & g_msTable[a->f52]) == m) {
        return;
    }
    if (a->f7E != 0) {
        a->f7E = a->f7E - 1;
        return;
    }
    a->f14 = 1;
    func_02021df4(a->f7C, a->f50, 1);
    Ent_CommitDir(a);
}

// rom: 0x0205819c func_0205819c
extern "C" void func_0205819c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02115428)[((unsigned char*)self)[10]](self); }

// rom: 0x020581b8 func_020581b8
extern "C" void func_020581b8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_0211540c)[((unsigned char*)self)[20]](self); }

// rom: 0x020581d4
extern "C" void Ms_EnterH(MsAct* a)
{
    a->f14 = a->f14 + 1;
    a->fl.f0 = 1;
    a->fl.f3 = 3;
    a->fl.f5 = 3;
    a->fl.f4 = g_0212ceb0[a->f0B].f8B_2 + 8;
    a->fl.f3b = 1;
    a->f32 = g_0212ced8[a->f0B].p->f32;
    a->f36 = g_0212ced8[a->f0B].p->f36 + 24;
    a->f60h = a->f36 + 32;
    f20859e0(a, 0);
}

// rom: 0x02058280 func_02058280
extern "C" void func_02058280(MsAct* a)
{
    MsAct* p;
    if (a->f16 != 0) return;
    if (a->f36 >= *(u16*)&a->f60 - 0x38) return;
    a->f16 = 1;
    p = (MsAct*)Spawn(13, 1, 0);
    if (p == 0) return;
    p->f32 = a->f32;
    p->f36 = a->f36 + 0x40;
    p->f54 = a;
}

// rom: 0x020582e0
extern "C" void Ms_EnterI(MsAct* a) {
    a->f32 = g_0212ced8[a->f0B].p->f32;
    a->f36 = g_0212ced8[a->f0B].p->f36 + 24;
    f2058280(a);
}

// rom: 0x0205831c func_0205831c
extern "C" void func_0205831c(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02115404)[((unsigned char*)self)[20]](self); }

// rom: 0x02058338
extern "C" void Ms_EnterJ(MsAct* a) {
    u8 st = a->f14 + 1;
    a->f14 = st;
    a->fl.f0 = 1;
    a->fl.f3 = 3;
    a->fl.f5 = 3;
    a->fl.f3b = 1;
    a->fl.f4 = a->f54->fl.f4;
    a->f60h = a->f36;
    f20859e0(a, 1);
}

// rom: 0x020583a4 func_020583a4
extern "C" void func_020583a4(MsAct* a)
{
    MsAct* p = a->f54;
    a->f32 = p->f32;
    a->f36 = p->f36 + 0x40;
    f2058280(a);
}

// rom: 0x020583c8 func_020583c8
extern "C" void func_020583c8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02115414)[((unsigned char*)self)[20]](self); }

// rom: 0x020583e4 func_020583e4
extern "C" void func_020583e4(MsAct* a)
{
    s16 d = a->f54->f36 - ((s16*)g_0212c648)[17];
    if (d < 0x10) {
        a->f36 = 0x10;
        if (a->f23 >= 7) return;
        f20859e0(a, (u8)(a->f23 + 5));
        return;
    }
    a->f36 = d - 0x28;
    if (a->f36 < 0x10) a->f36 = 0x10;
    if (a->f36 > 0x90) a->f36 = 0x90;
}

// rom: 0x02058460 func_02058460 (asm transcription, was in src/regions/w5_f4.cpp)
extern "C" u8* data_02171e1c;
extern "C" u8 data_0212c504;
// Sets up the tag that counts up a player's rupees: puts it over the player, picks the frame for that player
// (this console's own player has a special one in a wireless game), gives the frame the player's colour, and
// spawns its five digits.
extern "C" void func_02058460(RupeeTag* tag)
{
    u8* frames;
    u8* frame;
    tag->state++;
    tag->display.mode = 2;
    tag->display.f14 = 1;
    tag->display.f30 = 0;
    tag->playerActor = gPlayerActors[tag->player].p;
    tag->x = tag->playerActor->f32;
    RupeeTag_FollowPlayer(tag);

    frames = SPRITE_FRAME(gSpriteResource, SPRITE_RUPEE_TAG);
    GetGlobalContext();
    if (Game_IsBusy() && tag->playerActor->f0A == gLocalPlayer) {
        Obj_SetFrame((MsAct*)tag, RUPEE_TAG_FRAME_LOCAL);
        frame = SPRITE_FRAME(frames, RUPEE_TAG_FRAME_LOCAL);
        frame[FRAME_PALETTE_2] = frame[FRAME_PALETTE_3] = PLAYER_PALETTE(tag->player);
        frame = SPRITE_FRAME(frames, RUPEE_TAG_FRAME_LOCAL_EDGE);
        frame[FRAME_PALETTE_2] = frame[FRAME_PALETTE_3] = PLAYER_PALETTE(tag->player);
    } else {
        Obj_SetFrame((MsAct*)tag, (u8)(tag->playerActor->f0A + RUPEE_TAG_FRAME_PLAYER));
        SPRITE_FRAME(frames + RUPEE_TAG_FRAME_PLAYER * 4, tag->player)[FRAME_PALETTE_2] = PLAYER_PALETTE(tag->player);
        SPRITE_FRAME(frames + RUPEE_TAG_FRAME_PLAYER_EDGE * 4, tag->player)[FRAME_PALETTE_2] = PLAYER_PALETTE(tag->player);
    }

    tag->rupees = gPlayerRupees[tag->player];
    tag->shownRupees = 0;
    ((MsAct*)Spawn(ACTOR_RESULTS, RESULTS_DIGIT_1, 0))->f54 = (MsAct*)tag;
    ((MsAct*)Spawn(ACTOR_RESULTS, RESULTS_DIGIT_10, 0))->f54 = (MsAct*)tag;
    ((MsAct*)Spawn(ACTOR_RESULTS, RESULTS_DIGIT_100, 0))->f54 = (MsAct*)tag;
    ((MsAct*)Spawn(ACTOR_RESULTS, RESULTS_DIGIT_1000, 0))->f54 = (MsAct*)tag;
    ((MsAct*)Spawn(ACTOR_RESULTS, RESULTS_DIGIT_10000, 0))->f54 = (MsAct*)tag;
}

// rom: 0x02058684
extern "C" void Ms_TickN(MsAct* a) {
    f20583e4(a);
    s32 m = g_0212c4dc;
    if (m == 1) {
        if ((u32)a->f64 < (u32)a->f60) {
            a->f64 = a->f64 + 1;
        }
    } else if ((u32)m >= 2) {
        a->f64 = a->f60;
    }
    if (g_021349c0[0x27] == 0) {
        return;
    }
    Ms_OnHit(a);
}

// rom: 0x020586e8
extern "C" void Ms_TickO(MsAct* a) {
    u8 s = a->f14;
    u32 w = a->f1C;
    u32 m = w & 0xFFFF3FFFu;
    m = m & 0x3FFFFFFF;
    s = s + 1;
    a->f14 = s;
    a->f1C = m;
}


// rom: 0x02058708
extern "C" void Ms_Move(MsAct* a, s32 dx, s32 dy)
{
    a->f1C = a->f1C & ~3u | 2u;
    a->f32 = a->f54->f32 + dx - 1;
    a->f36 = a->f54->f36 + 4;
    if (a->f54->f23 >= 7) {
        a->f36 = a->f36 + 5;
    }
    f20859e0(a, ((u32)func_0200db54(a->f54->f64, dy) % 10 + 12) & 0xFF);
    if (g_021349c0[0x27] == 0) {
        return;
    }
    Ms_OnHit(a);
}

// rom: 0x020587b0 func_020587b0
extern "C" void func_020587b0(MsAct* a)
{
    if (a->f14 == 0) Ms_TickO(a);
    Ms_Move(a, 0xc, 1);
}

// rom: 0x020587dc func_020587dc
extern "C" void func_020587dc(MsAct* a)
{
    if (a->f14 == 0) Ms_TickO(a);
    Ms_Move(a, 6, 0xa);
}

// rom: 0x02058808 func_02058808
extern "C" void func_02058808(MsAct* a)
{
    if (a->f14 == 0) Ms_TickO(a);
    Ms_Move(a, 0, 0x64);
}

// rom: 0x02058834 func_02058834
extern "C" void func_02058834(MsAct* a)
{
    if (a->f14 == 0) Ms_TickO(a);
    Ms_Move(a, -6, 0x3e8);
}

// rom: 0x02058860 func_02058860
extern "C" void func_02058860(MsAct* a)
{
    if (a->f14 == 0) Ms_TickO(a);
    Ms_Move(a, -12, 0x2710);
}

// rom: 0x02058890 func_02058890
extern "C" void func_02058890(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_0211541c)[((unsigned char*)self)[20]](self); }

// rom: 0x020588ac
extern "C" void Ms_EnterP(MsAct* a)
{
    a->f14 = a->f14 + 1;
    a->f1B = 0x93;
    a->fl.f0 = 2;
    a->fl.f5 = 0;
    a->fl.f3 = 0;
    a->f5E = a->f5E & ~3u | 2u;
    a->f2B = 0x10;
    a->f0C = 0x40;
    a->f20 = 0x80;
    a->fl.f2 = 1;
    a->f32 = g_0212ced8[a->f0B].p->f32;
    a->f36 = -16;
    f20859e0(a, 0);
    Sfx_Play(0x215);
}

// rom: 0x02058948
extern "C" void Ms_SpawnDust(MsAct* a)
{
    MsAct* p;
    if (g_0212c594 & 7) {
        return;
    }
    p = (MsAct*)Spawn(13, 10, 0);
    if (p == 0) {
        return;
    }
    p->f32 = a->f32 + (Rand32() & 7) - 3;
    p->f36 = a->f36 + (Rand32() & 7) - 3;
}

// rom: 0x020589b0
extern "C" void Ms_TickQ(MsAct* a)
{
    f2085980(a);
    func_0204fd40(a);
    if (a->f36 > 0x34) {
        s32 base;
        a->f14 = a->f14 + 1;
        f20859e0(a, 1);
        base = 0x216;
        g_0212ceb0[a->f0B].f0C = 4;
        g_0212ceb0[a->f0B].f38 = 0xFF;
        Sfx_Play(base);
        Sfx_Play(base - 0x73);
    }
    Ms_SpawnDust(a);
    a->fl.f4 = (g_0212c594 & 2) == 0 ? 0 : 3;
}

// rom: 0x02058a64 func_02058a64
extern "C" void func_02058a64(MsAct* a)
{
    Ms_SpawnDust(a);
    a->fl.f4 = (g_0212c594 & 2) == 0 ? 0 : 3;
}

// rom: 0x02058aa0
extern "C" void Ms_TickR(MsAct* a)
{
    if (a->f14 == 0) {
        int highNibble = a->f0B >> 4;
        a->f14 = a->f14 + 1;
        u8 phase = highNibble & 3;
        u8 row = a->f0B & 3;
        a->f21 = phase + 0x16;
        a->f0B = row;
        a->f16 = phase;
        a->f32 = g_0212ced8[a->f0B].p->f32;
        a->f36 = g_0212ced8[a->f0B].p->f36 - ((s16*)g_0212c648)[17] + 0x14;
        a->f17 = (phase + 1) * 30;
    }
    if (a->f17 == 0) return;
    if (--a->f17 != 0) return;
    a->fl.f0 = 2;
    a5_sound(0x217);
}

// rom: 0x02058b60
extern "C" void Ms_TickS(MsAct* a)
{
    if (a->f14 == 0) {
        a->f14 = a->f14 + 1;
        a->f1B = 0x2A;
        a->f5E = a->f5E & ~3u | 3u;
        a->f2B = 0x10;
        a->f0C = 0x20;
        a->f20 = 0x3C;
        a->fl.f0 = 2;
        a->fl.f5 = 0;
        a->fl.f3 = 0;
        a->fl.f2 = 3;
        a->fl.f4 = 1;
        f20859e0(a, 7);
    }
    f2085980(a);
    func_0204fd40(a);
    if (a->f29 & 0x80) {
        Ms_OnHit(a);
    }
}

// rom: 0x02058c04
extern "C" void Ms_EnterT(MsAct* a) {
    a->f14 = 1;
    a->f32 = 0x98;
    if (g_msTable[0] != 0) {
        if (a->f36 > 0x68) {
            a->f36 = a->f36 - 1;
        }
    } else {
        a->f36 = g_0212ceb0[0].p->f36;
    }
}

// rom: 0x02058c54
extern "C" void Ms_TickT(MsAct* a)
{
    MsAct* p;
    switch (a->f14) {
    case 0: {
        s32 st = a->f14 + 1;
        a->f14 = st;
        a->f60 = f20460e8(a->f0A, st);
        return;
    }
    case 1:
        break;
    default:
        return;
    }
    if ((a->f60 & g_msTable[a->f52]) != a->f60) return;
    switch (a->f17) {
    case 0:
    default:
        Ent_CommitDir(a);
        p = func_020769d4(a, a->f0B);
        if (p != 0 && a->f0B != 5) {
            p->f0B |= 1;
            p->f17 = 8;
        }
        break;
    case 1:
        p = func_020769d4(a, a->f0B);
        if (p != 0) {
            p->f0B |= 0x80;
            p->f10 = 1;
            if (a->f0B != 5) {
                p->f0B |= 1;
                p->f17 = 8;
            }
        }
        break;
    }
    Sfx_Play(0x10);
    Ms_OnHit(a);
}

// rom: 0x02058d50 func_02058d50
extern "C" void func_02058d50(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d8874)[((unsigned char*)self)[20]](self); }

// rom: 0x02058d6c
extern "C" void Ms_TickU(MsAct* a)
{
    MsAct* p;
    if (a->f0B & 1) {
        a->f14 = 2;
        a->f17 = 30;
        a->f18 = 8;
        Sfx_Play(0x80010000);
        Sfx_Play(0x2E);
        u32 t = *(u32*)(g_0212c7c8 + 0x1C);
        if (t < 0xE10) {
            *(u8*)&a->f7C = 3;
        } else if (t < 0x2A30) {
            *(u8*)&a->f7C = 2;
        } else if (t < 0x4650) {
            *(u8*)&a->f7C = 1;
        }
        return;
    }
    a->f14 = 1;
    a->f1C = a->f1C & ~3u | 1u;
    if (a->f17 != 0xFF) {
        a->f17 = (u8)(func_0200db54(a->f17, g_0212c7c8[0]) >> 32);
    }
    f20859e0(a, 0);
    Ent_PlaySfx(5);
    if (a->f0A != 0x12) {
        return;
    }
    a->f1C = a->f1C & ~3u;
    p = (MsAct*)Spawn(0x20, 0, 0);
    if (p == 0) {
        return;
    }
    f205031c(a, p);
}

// rom: 0x02058e7c
extern "C" void Ms_TickV(MsAct* a)
{
    f2085980(a);
    if (a->f29 != 0x80) {
        return;
    }
    if (a->f17 < 4) {
        u8 idx = (u8)(Rand32() & 0x1F);
        u8 k = data_020d410c[a->f0A];
        u8 t = data_0212c81c[a->f17];
        const u8* row = data_020f26dc[k][t];
        u8 value = row[idx];
        if (value != 0xFF && a->f0B == 0) {
            MsAct* p = (MsAct*)Spawn(0, value, 1);
            if (p != 0) {
                f205031c(a, p);
            }
        }
    }
    Ms_OnHit(a);
}

// rom: 0x02058f18 func_02058f18 (was C in src/regions/w6_mixed.cpp, typed on that file's W6Ent):
//   entity tick: timer +0x17 counts down, else spawn 0x02076858(15, 1, 32), timer 10, and when
//   --count (+0x18) hits 0 go to state 3 / timer 2, play sound 16 and free +0x58; then place the
//   spawn through 0x02050390 with the data_021154f4 offset pair for the new count.
//   extern "C" void func_02058f18(W6Ent* e)
//   {
//       if (e->timer == 0) {
//           W6Ent* c = func_02076858(15, 1, 32);
//           if (c == 0)
//               return;
//           e->timer = 10;
//           if (--e->count == 0) {
//               e->f14 = 3;
//               e->timer = 2;
//               func_02076fe0(16);
//               Ent_Free(e->f58);
//           }
//           func_02050390(e, c, data_021154f4[e->count * 2] << 16, data_021154f4[e->count * 2 + 1] << 16);
//       } else {
//           e->timer--;
//       }
//   }
extern "C" void func_02058f18(MsAct* e)
{
    if (e->f17 == 0) {
        MsAct* c = (MsAct*)Spawn(15, 1, 32);
        if (c == 0)
            return;
        e->f17 = 10;
        if (--e->f18 == 0) {
            e->f14 = 3;
            e->f17 = 2;
            Sfx_Play(16);
            Ms_OnHit(*(MsAct**)((u8*)e + 0x58));
        }
        func_02050390(e, c, data_021154f4[e->f18 * 2] << 16, data_021154f4[e->f18 * 2 + 1] << 16);
    } else {
        e->f17--;
    }
}

// rom: 0x02058fc0 func_02058fc0 (asm transcription, was in src/regions/w5_f4.cpp)
// While the +0x17 timer runs, spawn a ring of 8 children from the per-kind id row; once it is
// out, spawn the stage's finishers at the start position and free the actor.
struct MsPos { u16 x, y; };
// BossDeath_DropRewards: the last state of a boss's death. For each frame left it throws a wave of 8 rupees in
// all directions, worth more the faster the stage was done. Then it leaves the boss's reward and four
// seven-heart items at the stage's reward position, flags the boss as defeated and frees itself.
extern "C" void func_02058fc0(MsAct* a)
{
    BossDeath* self = (BossDeath*)a;
    BossDeath* spawned;
    if (self->wavesLeft != 0) {
        const u8* items;
        u8 i, item;
        u8 wave = --self->wavesLeft;
        items = &gBossRupeeItems[self->rupeeTier * (2 * BOSS_RUPEES_PER_WAVE) + (wave & 1) * BOSS_RUPEES_PER_WAVE];
        item = Rand32() & (BOSS_RUPEES_PER_WAVE - 1);
        for (i = 0; i < BOSS_RUPEES_PER_WAVE; item = (item + 1) & (BOSS_RUPEES_PER_WAVE - 1), i++) {
            spawned = (BossDeath*)Spawn(ACTOR_PICKUP, items[item], 1);
            if (spawned != 0) {
                spawned->direction = ((self->wavesLeft * 16 + i * 2) & DIRECTION_MASK) | DIRECTION_FLAG_80;
                spawned->speed = BOSS_RUPEE_SPEED;
                spawned->velZ = gBossRupeeVelZ[Rand32() & 3] << 12;
                Ent_CopyPosition(self, spawned);
            }
        }
        return;
    }
    if (self->variant == BOSS_VARIANT_2C) {
        spawned = (BossDeath*)Spawn(ACTOR_BOSS_2C_EXTRA, 1, 0);
        if (spawned != 0)
            Ent_CopyPosition(self, spawned);
    }
    if (self->variant != BOSS_VARIANT_0F)
        spawned = (BossDeath*)Spawn(ACTOR_BOSS_REWARD, 0, 0);
    else
        spawned = (BossDeath*)Spawn(ACTOR_BOSS_REWARD_0F, 0, 0);
    if (spawned != 0) {
        spawned->x = gBossRewardPositions[gCurrentStage * 2];
        spawned->y = gBossRewardPositions[gCurrentStage * 2 + 1];
        spawned->colFlags = BOSS_REWARD_COL_FLAGS;
    }
    {
        u8 heart;
        for (heart = 0; heart < BOSS_HEART_ITEMS; heart++) {
            spawned = (BossDeath*)Spawn(ACTOR_PICKUP, ITEM_SEVEN_HEARTS, 1);
            if (spawned != 0) {
                spawned->x = ((BossRewardPos*)gBossRewardPositions)[gCurrentStage].x;
                spawned->y = ((BossRewardPos*)gBossRewardPositions)[gCurrentStage].y;
                spawned->colFlags = BOSS_REWARD_COL_FLAGS;
            }
        }
    }
    g_msTable[0] |= ROOM_FLAG_BOSS_DEFEATED;
    Ms_OnHit(a);
}

// rom: 0x020591a4 func_020591a4
extern "C" void func_020591a4(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020d8908)[((unsigned char*)self)[20]](self); }

// rom: 0x020591c0 func_020591c0 (bare `bx lr` epilogue word, was r5_epilogue_020591c0 in src/regions/r5_epilogue.cpp)
extern "C" void func_020591c0(void)
{ }

// rom: 0x020591c4 func_020591c4 (bare `bx lr` epilogue word, was r5_epilogue_020591c4 in src/regions/r5_epilogue.cpp)
extern "C" void func_020591c4(void)
{ }

// rom: 0x020591c8 func_020591c8 (bare `bx lr` epilogue word, was r5_epilogue_020591c8 in src/regions/r5_epilogue.cpp)
extern "C" void func_020591c8(void)
{ }

// rom: 0x020591cc func_020591cc
extern "C" void func_020591cc(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02115504)[((unsigned char*)self)[10]](self); }

// rom: 0x020591e8
extern "C" int Bits_AllClear(int bits, int start, int len) {
    int all = 1;
    int end = start + len;
    while (start < end) {
        if (!(bits & (1 << start))) {
            all = 0;
        }
        start = (start + 1) & 0xFF;
    }
    return all;
}

// rom: 0x02059224
extern "C" int Bits_AnySet(int bits, int start, int len) {
    int end = start + len;
    while (start < end) {
        if (bits & (1 << start)) {
            return 1;
        }
        start = (start + 1) & 0xFF;
    }
    return 0;
}

// rom: 0x02059258 func_02059258
extern "C" void func_02059258(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02115530)[((unsigned char*)self)[20]](self); }

// rom: 0x02059274
extern "C" void Ms_State2(MsAct* a) {
    a->f17 = 20;
    a->f18 = 3;
    a->f14 = a->f14 + 1;
}

// rom: 0x02059294
extern "C" void Ms_Tick2(MsAct* a) {
    if (a->f17) {
        a->f17 = a->f17 - 1;
        return;
    }
    if (Bits_AllClear(g_msTable[a->f52], 0, 3)) {
        a->f14 = a->f14 + 1;
    }
}

// rom: 0x020592e0
extern "C" void Ms_Check2(MsAct* a) {
    if (Bits_AnySet(g_msTable[a->f52], a->f18, 3)) {
        a->f17 = 20;
        a->f14 = a->f14 + 1;
    }
}

// rom: 0x02059320
extern "C" void Ms_Step2(MsAct* a) {
    a->f17 = a->f17 - 1;
    if (a->f17 == 0) {
        a->f14 = 0;
        Sfx_Play(0x40);
        return;
    }
    if (!Bits_AllClear(g_msTable[a->f52], a->f18, 3)) {
        return;
    }
    a->f14 = a->f14 + 1;
    a->f18 = a->f18 + 3;
    Sfx_Play(8);
}

// rom: 0x02059398
extern "C" void Ms_Step2B(MsAct* a) {
    a->f17 = a->f17 - 1;
    if (a->f17 == 0) {
        a->f14 = 0;
        Sfx_Play(0x40);
        return;
    }
    if (!Bits_AllClear(g_msTable[a->f52], 0x0C, 3)) {
        return;
    }
    g_msTable[a->f52] |= 0x8000;
    Sfx_Play(0x10);
    Ms_OnHit(a);
}
