#include "../region.h"
#include "ent_pool.h"

extern "C" void data_020d0a4a(...);
extern "C" unsigned char Scroll_FindNearest(void* self, int a, int b);
extern "C" unsigned short data_020d0ac2[];
extern "C" void Ent_RecalcBox(...);

extern "C" void (*data_020d0e8c[])(void*);

extern "C" void data_020d0a7c(...);

extern "C" void Ent_CB_CFDD4(...);

extern "C" unsigned int Func_0204d634(unsigned char a, unsigned char b);

extern "C" unsigned char data_020d0c84[];

extern "C" void* func_020769d4(void* self, unsigned char id);

// 16 rows of 4 child slot bytes, addressed per column (0x020D0D40..43), and the
// per-(actor count, random) rows of 0x020D0D80; const so the loads hoist above the stores.
extern "C" const unsigned char data_020d0d40[][4];
extern "C" const unsigned char data_020d0d41[][4];
extern "C" const unsigned char data_020d0d42[][4];
extern "C" const unsigned char data_020d0d43[][4];
extern "C" const unsigned char data_020d0d80[][4];

extern "C" void En_table(...);

extern "C" void func_02025d9c(...);

extern "C" void L_0208ab50(...);

extern "C" void GetGlobalContext(...);

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void WmManager_instance(...);

extern "C" void data_020f2648(...);

extern "C" void A6_Recompute(void* self);

extern "C" const unsigned short data_020d0a5a[];

extern "C" void Msg_AgeAll(...);

extern "C" void Msg_Select(...);

extern "C" void data_020d0a72(...);

extern "C" void data_020d0a52(...);

extern "C" const unsigned char data_020d0a42[];

extern "C" unsigned int Rand32(void);

extern "C" unsigned char* data_020f263c[];

extern "C" void Obj_Commit(void* self);

extern "C" void func_0204fd40(void* self);

extern "C" unsigned int L_020856cc(void* self, int mask);

extern "C" void func_0205747c(...);

extern "C" void Msg_StartBank(...);

extern "C" void MM06_SlotInitAll(...);

extern "C" void data_020d0a62(...);

extern "C" void func_020266f8(...);

extern "C" void a5_sound(int id);

extern "C" void func_02045ac0(...);

extern "C" void data_020d0dc0(...);

extern "C" void En_dirtyByte(...);

extern "C" void En_slotA(...);

extern "C" unsigned char En_fxTable[];

extern "C" void* func_0204bd80(int type);

extern "C" void Pad_Feedback_Move(...);

extern "C" void Ent_Free(...);

extern "C" const signed char data_020d0ab2[];
extern "C" unsigned char data_0212cece[];

extern "C" void Obj_SetTile(void* self, unsigned char tile);
// Cluster 0x02030A14..0x02032F90 - the mini-boss / hazard "actor" state machine.
// Early game code, the first block past the NitroSDK run (which ends 0x02020F68).
//
// Every function here is a method on one 0x94-byte object, `Actor`.  A table of those
// records lives at 0x0212CED8 and the parallel byte tables at 0x0212CEBC / 0x0212CEE8 /
// 0x0212CECE are indexed with the same `index * 0x94` stride, so those are byte views of
// the same record type.  `+0x0A` is a phase number 0..4, `+0x14` a state number, `+0x1C` a
// packed word of small counters, `+0x32/+0x36` a screen-space position, and `+0x48` an
// update callback installed from the tables at 0x020D0A72 / 0x020D0A52.
//
// +0x1C remains a raw word for overlapping slices. Local read views name decoded
// fields; writes retain explicit shift/mask helpers.
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
#define EXTERN_C_DECL extern "C"

struct Actor;
typedef void (*Handler)(Actor*);

// --- external callees (addresses from dsd/arm9/symbols.txt) -------------------------------
EXTERN_C_DECL Actor* F_0204bd80(int type);                               // 0x0204BD80
EXTERN_C_DECL void   F_02045c20(Actor* out, Actor* a, Actor* b);         // 0x02045C20
EXTERN_C_DECL void   F_0204be88(Actor* self);                            // 0x0204BE88
EXTERN_C_DECL void   F_0204fd40(Actor* self);                            // 0x0204FD40
EXTERN_C_DECL void   F_02045ac0(Actor* self);                           // 0x02045AC0
EXTERN_C_DECL void   F_0205747c(int a, int b);                           // 0x0205747C
EXTERN_C_DECL void   F_020547ec(void);                                   // 0x020547EC
EXTERN_C_DECL u32    F_0205076c(Actor* self, int a, int b);              // 0x0205076C
EXTERN_C_DECL void   F_0205031c(Actor* self, Actor* other);              // 0x0205031C
EXTERN_C_DECL u32    F_0204d634(Actor* self, u8 a, u8 b);                // 0x0204D634
EXTERN_C_DECL Actor* F_02076858(int n, int a, int b);                    // 0x02076858
EXTERN_C_DECL void   F_02076fe0(int id);                                 // 0x02076FE0
EXTERN_C_DECL u32    F_0208455c(void);                                   // 0x0208455C
EXTERN_C_DECL void   F_020852ec(Actor* self);                            // 0x020852EC
EXTERN_C_DECL void   F_02085980(Actor* self);                            // 0x02085980
EXTERN_C_DECL u8     F_0208598c(void);                                   // 0x0208598C
EXTERN_C_DECL void   F_020859e0(Actor* self, int a);                     // 0x020859E0
EXTERN_C_DECL u8     F_02085608(void);                                   // 0x02085608
EXTERN_C_DECL u32    F_020856cc(Actor* self, int a);                     // 0x020856CC
EXTERN_C_DECL u8     F_02086078(void* target, Actor* self);              // 0x02086078
EXTERN_C_DECL u8     F_02086080(s16 a, s16 b, s16 c, s16 d);             // 0x02086080
EXTERN_C_DECL void   F_0208da4c(u8* base);                                // 0x0208DA4C
EXTERN_C_DECL void*  F_0208de54(void);                                   // 0x0208DE54
EXTERN_C_DECL void*  F_02093b5c(void);                                   // 0x02093B5C
EXTERN_C_DECL Actor* F_02069d4(Actor* self, int id);                     // 0x02069D4
EXTERN_C_DECL void   F_02027fe8(int id);                                 // 0x02027FE8
EXTERN_C_DECL void   F_02027ec4(int id);                                 // 0x02027EC4
EXTERN_C_DECL void   F_02081160(Actor* self);                            // 0x02081160
EXTERN_C_DECL void   F_02081088(Actor* self, int a);                     // 0x02081088
EXTERN_C_DECL void   F_02084700(Actor* self);                            // 0x02084700
EXTERN_C_DECL void   F_02025d9c(s16 a, s16 b);                           // 0x02025D9C
EXTERN_C_DECL void   F_020266f8(Actor* self);                            // 0x020266F8
EXTERN_C_DECL void   F_02026720(void);                                   // 0x02026720
EXTERN_C_DECL void   F_0208ab50(Actor* self);                            // 0x0208AB50
EXTERN_C_DECL void   F_02033174(Actor* self);                            // 0x02033174 (outside this cluster)

// --- globals -----------------------------------------------------------------------------
EXTERN_C_DECL u8      g_0212c7c8[];   // 0x0212C7C8  [0] = live actor count, [6] = phase cap
EXTERN_C_DECL void*   g_0212c648;     // 0x0212C648  actor list head (self->prev chains it)
EXTERN_C_DECL u8*     g_020f2658[];   // 0x020F2658  per-phase countdown tables
EXTERN_C_DECL u8*     g_020f263c[];   // 0x020F263C  per-phase 4-entry byte tables
EXTERN_C_DECL u8      g_0212cebc[];   // 0x0212CEBC  byte view, stride 0x94
EXTERN_C_DECL u8      g_0212cee8[];   // 0x0212CEE8  byte view, stride 0x94
EXTERN_C_DECL u8      g_0212cece[];   // 0x0212CECE  flags byte, stride 0x94
EXTERN_C_DECL u8      g_0212ceb0[];   // 0x0212CEB0  0x94-stride byte table
EXTERN_C_DECL u8      g_0212c504[];   // 0x0212C504
EXTERN_C_DECL u16     data_0212c540[]; // 0x0212C540
EXTERN_C_DECL Handler g_020d0dc0[];   // 0x020D0DC0  state -> handler
EXTERN_C_DECL Handler g_020d0e8c[];   // 0x020D0E8C  state -> handler
EXTERN_C_DECL Handler g_020d0a7c[];  // 0x020D0A7C  state -> handler (code pointer table)
EXTERN_C_DECL u8      g_020d0ac2[];   // 0x020D0AC2
EXTERN_C_DECL u8      g_020d0c84[];   // 0x020D0C84
EXTERN_C_DECL s8      g_020d0ab2[];   // 0x020D0AB2
EXTERN_C_DECL u8      g_020d0d40[];   // 0x020D0D40  four 16-byte tables back to back
EXTERN_C_DECL u8      g_020d0d80[];   // 0x020D0D80
EXTERN_C_DECL u8      g_020d0a42[];   // 0x020D0A42
EXTERN_C_DECL u16     g_020d0a5a[];   // 0x020D0A5A
EXTERN_C_DECL u32     g_020d0a52;     // 0x020D0A52
EXTERN_C_DECL u32     g_020d0a72;     // 0x020D0A72
EXTERN_C_DECL u32     g_020d0a4a;     // 0x020D0A4A
EXTERN_C_DECL u32     g_020d0a62;     // 0x020D0A62

// --- packed word helpers (+0x1C) ---------------------------------------------------------
static inline u32 gf4(u32 v, int n) { return (v >> n) & 15u; }
static inline u32 gs4(u32 v, int n, u32 x) { return (v & ~(15u << n)) | ((x & 15u) << n); }
static inline u32 gf2(u32 v, int n) { return (v >> n) & 3u; }
static inline u32 gs2(u32 v, int n, u32 x) { return (v & ~(3u << n)) | ((x & 3u) << n); }

// --- the object --------------------------------------------------------------------------
union U32B { void* p; u32 w; u8 b; };
struct XY  { s16 x, y; };
struct LB  { u8 lo, hi; };
struct H16 { u16 lo, hi; };
struct B70 { u16 lo; u8 b72, b73; };
union U70  { u32 w; B70 s; };                // +0x70 a word, with f72/f73 as its top two bytes
struct P30 { u16 lo; s16 x; };
struct P34 { u16 lo; s16 y; };
union U30  { u32 w; P30 s; };                  // +0x30 a word, or +0x32 as an s16
union U34  { u32 w; P34 s; };                  // +0x34 a word, or +0x36 as an s16
union U38  { void* p; H16 s; };                // +0x38 a pointer, or +0x3A as a u16
union U74 { void* p; u32 w; LB b; XY xy; };
union U78 { void* p; u32 w; LB b; XY xy; };
union U7C { void* p; u32 w; u8 b; XY xy; };

struct Actor {
    u32    pad00[2];   // +0x00
    u8     f08;        // +0x08
    u8     f09;        // +0x09
    u8     phase;      // +0x0A  0..4
    u8     flag0b;     // +0x0B  0x80 / 0x40 selectors
    U32B   f0c;        // +0x0C  u32 = 0x100/0x200/0x300, u8 = a "kind 6" marker
    u32    f10;        // +0x10
    u8     f14;        // +0x14  state number
    u8     f15;        // +0x15
    u8     f16;        // +0x16
    u8     f17;        // +0x17  state timer
    u8     f18;        // +0x18  free counter
    u8     f19;        // +0x19
    u8     f1a;        // +0x1A
    u8     f1b;        // +0x1B
    u32    f1c;        // +0x1C  packed counters / flags
    u8     f20;        // +0x20
    u8     f21;        // +0x21
    u8     f22;        // +0x22
    u8     f23;        // +0x23  countdown to the next call
    u8     f24;        // +0x24  "reached the target" bits
    u8     f25;        // +0x25
    u8     f26;        // +0x26
    u8     f27;        // +0x27
    u8     f28;        // +0x28  1 = spawned by us (a pointer at the same offset in Actor_MarkKind6)
    u8     flag29;     // +0x29
    u8     f2a;        // +0x2A
    u8     dir;        // +0x2B  0..31
    u16    f2c;        // +0x2C
    u8     f2e;        // +0x2E
    U30    f30;        // +0x30  a word, with x at +0x32
    U34    f34;        // +0x34  a word, with y at +0x36
    U38    f38;        // +0x38  a pointer, or +0x3A as a u16
    u8     f3c;        // +0x3C
    u8     f3d;        // +0x3D  movement mode
    u8     f3e;        // +0x3E
    u8     f3f;        // +0x3F
    u8     f40;        // +0x40
    u8     f41;        // +0x41  0x80 | slot
    u8     f42;        // +0x42
    u8     f43;        // +0x43
    u8     f44;        // +0x44
    u8     f45;        // +0x45  phase timer
    u8     f46;        // +0x46
    u8     f47;        // +0x47
    void*  cb;         // +0x48  per-state update callback
    Actor* owner;      // +0x4C  the object that owns this one
    u16    f50;        // +0x50
    u8     f52;        // +0x52
    u8     f53;        // +0x53
    Actor* parent;     // +0x54
    void*  prev;       // +0x58  actor list link
    u8     pad5c[2];
    u8     f5e;        // +0x5E  packed selector
    u8     f5f;        // +0x5F
    u8     f60;        // +0x60
    u8     f61;        // +0x61
    u8     f62;        // +0x62
    u8     f63;        // +0x63
    U32B   f64;        // +0x64  one of four sub-object pointers
    u8     f68;        // +0x68
    u8     f69;        // +0x69
    u8     f6a;        // +0x6A
    u8     pad6b[5];
    U70    f70;        // +0x70  a word, whose top two bytes are f72 / f73
    U74    f74;        // +0x74  sub-object / a two-short pair; .b.hi is +0x75
    U78    f78;        // +0x78  sub-object / player id;       .b.hi is +0x79
    U7C    f7c;        // +0x7C  sub-object / 0x2A30 limit
    u8     pad80[0x14];
};

EXTERN_C_DECL Actor g_0212ced8[];      // 0x0212CED8  the 0x94-byte records

s32  Actor_ClampToRoom(Actor* self);
void Actor_ShiftChildren(Actor* self);
void Actor_EnterDeath2(Actor* self);     // 0x02032AC4
void Actor_EnterDeath(Actor* self);      // 0x0203224C
void Actor_Split(Actor* self);           // 0x02032328
void Actor_HitReact(Actor* self);        // 0x02031CB0
void Actor_SpawnChildren(Actor* self);   // 0x0203263C
void Actor_SpawnRandoms(Actor* self);    // 0x02032910
void Actor_SpawnExtras(Actor* self);     // 0x02032E5C
void Actor_UpdateCc(Actor* self);        // 0x020329C8
void Actor_UpdateC(Actor* self);         // 0x0203120C
void Actor_UpdateE(Actor* self);         // 0x02031498
void Actor_UpdateE2(Actor* self);        // 0x020315AC
void Actor_UpdateH(Actor* self);         // 0x02031A94
void Actor_UpdateI(Actor* self);         // 0x02032C2C
void Actor_LoadPhaseTimer(Actor* self);  // 0x02032B48
void Actor_PickPhase(Actor* self);       // 0x02032E04
void Actor_PickTarget(Actor* self);      // 0x0203298C
u8   Actor_FindFreeSlot(Actor* self);    // 0x02032D34
void Actor_MarkKind6(int i);             // 0x02030AE4
void Actor_HitRow(Actor* self);         // 0x02032B78

// rom: 0x02030a14 Actor_SpawnMinions
void Actor_SpawnMinions(Actor* out)
{
    s8 n = 0;
    Actor* a = (Actor*)func_0204bd80(3);
    if (a != 0) {
        n++;
        a->f3d = 0xf0;
    }
    Actor* b = (Actor*)func_0204bd80(3);
    if (b != 0) {
        b->f30.s.x -= 6;
        b->f3d = 0xf0;
        n++;
    }
    Pad_Feedback_Move(out, a, b);
    if (n == 2) {
        a->parent = b;
        b->parent = a;
    }
    Actor* p = *(Actor**)&out->f60;   // +0x60 holds the owner here
    if (p != 0)
        *(u16*)&p->f62 += n;
    Actor* fx = F_02076858(0xf, 2, 0);
    if (fx != 0) {
        fx->f30.s.x = out->f30.s.x - 4;
        fx->f34.s.y = out->f34.s.y;
        fx->f50 = out->f50;
    }
    Ent_Free(out);
}

struct A12SubOwner {
    u8 pad00[0x14];
    u8 state; // +0x14
};

struct A12SubEnt {
    u8           pad00[0x0C];
    u8           kind;      // +0x0C
    u8           pad0D[0x1B];
    A12SubOwner* owner;     // +0x28
    u8           pad2C[0x0C];
    u8           flag38;    // +0x38
    u8           pad39[0x27];
    A12SubEnt*   child60;   // +0x60
    A12SubEnt*   child64;   // +0x64
};

struct A12FxSlot {
    A12SubEnt* root; // +0x00
};

// rom: 0x02030ae4 Actor_MarkKind6
void Actor_MarkKind6(int i)
{
    u32 off = i * 0x94;
    ((u8*)(void*)En_dirtyByte)[off] = 6;
    ((u8*)(void*)En_slotA)[off] = 1;
    A12SubEnt* e = 0;
    u8 f = data_0212cece[off];
    if (f & 0x80) e = ((A12FxSlot*)(En_fxTable + off))->root->child64;
    else if (f & 0x20) e = ((A12FxSlot*)(En_fxTable + off))->root->child60;
    if (e != 0 && e->kind != 6 && e->owner->state != 6) {
        e->kind = 6;
        e->flag38 = 1;
    }
}

// Update of the boss and of the objects sharing its record: a player-coloured copy (flag0b bit 7), a
// split-off part of the second form (flag0b bit 6) or the boss itself. A push from a player facing
// right knocks the boss back to the right; any other hit makes it flinch. Then the current state's
// handler runs.
void Actor_Update(Actor* self)
{
    // Fields of Actor used here: phase the boss's form (1-3, then 4 and up for the last one), or the
    // number of a player; f0c speed, f10 upward speed, f14 state, f1c bits 0-1 visible, f2a facing,
    // f38 height, f3c bit 7 can be hit, f3d frames of invulnerability, f41 0x80 | hit code, f45 health,
    // f70.s.b72 state to return to after flinching, f74.b.lo pushes in a row, f74.b.hi frames left
    // for the next push to count, f7c frames left in which pushes shake something loose.
    enum { IS_PLAYER_COPY = 0x80, IS_SPLIT_PART = 0x40 };   // flag0b
    enum {
        STATE_FLINCH = 5,
        STATE_KNOCKED_BACK = 6,
        STATE_KNOCKBACK_END = 7,
        STATE_AT_WALL = 8
    };
    enum { HIT_PENDING = 0x80, HIT_CODE = 0x7f, HIT_PUSH = 16 };
    enum { PLAYER_STRIDE = 0x94, FACING_RIGHT = 2, DIR_RIGHT = 8 };
    enum { FORM_TILES = 10, TILE_KNOCKED_BACK = 4, TILE_FLINCH = 5 };   // each form has ten animations
    enum { COMBO_FRAMES = 30 };
    if (self->flag0b & IS_PLAYER_COPY) {
        Actor_HitReact(self);
        return;
    }
    if (self->flag0b & IS_SPLIT_PART) {
        ((Handler*)(void*)data_020d0a7c)[self->f14](self);
        // Only one of the parts has f17 set: it is the real boss, the others can't be pushed.
        if (self->f17 == 0)
            return;
        if (self->f38.p != 0)
            return;
        if (!(self->f41 & HIT_PENDING))
            return;
        if ((self->f41 & HIT_CODE) != HIT_PUSH)
            return;
        Actor* attacker = self->owner;
        ((u8*)(void*)En_dirtyByte)[attacker->phase * PLAYER_STRIDE] = 6;
        ((u8*)(void*)En_slotA)[attacker->phase * PLAYER_STRIDE] = 1;
        self->f3d = 0xfe;
        if (attacker->f2a != FACING_RIGHT)
            return;
        // The boss reappears in this part's place, already knocked back.
        self->parent->f30.w = self->f30.w;
        self->parent->f34.w = self->f34.w;
        self->parent->f38.p = 0;
        self->parent->f3c |= 0x80;
        self->parent->f1c = (self->parent->f1c & ~3u) | 1u;
        self->parent->f0c.w = 0x200;
        self->parent->f10 = 0x18000;
        self->parent->dir = DIR_RIGHT;
        Obj_SetTile(self->parent, FORM_TILES + TILE_KNOCKED_BACK);
        self->parent->f14 = STATE_KNOCKED_BACK;
        self->parent->f74.b.lo = 0;
        self->parent->f74.b.hi = COMBO_FRAMES;
        Actor_HitRow(self->parent);
        a5_sound(0xa6);
        a5_sound(0xa3);
        Ent_Free(self);
        return;
    }
    if (self->phase >= 4) {
        if (self->f45 == 0) {
            func_02045ac0(self);
            self->phase = 5;
            return;
        }
    } else {
        if (self->f7c.w != 0)
            self->f7c.w--;
        if (self->f14 != STATE_AT_WALL && self->f38.p == 0) {
            // The form is read once here; the ROM keeps it in a register for both tile picks.
            u8 form = self->phase;
            if (form != 0 && (self->f41 & HIT_PENDING)) {
                int code = self->f41 & HIT_CODE;
                if (code != 0) {
                    if (code == HIT_PUSH) {
                        Actor* attacker = self->owner;
                        ((u8*)(void*)En_dirtyByte)[attacker->phase * PLAYER_STRIDE] = 6;
                        ((u8*)(void*)En_slotA)[attacker->phase * PLAYER_STRIDE] = 1;
                        self->f3d = 0xfe;
                        if (attacker->f2a == FACING_RIGHT) {
                            self->f1c = (self->f1c & ~3u) | 1u;
                            self->f0c.w = 0x200;
                            self->f10 = 0x18000;
                            self->dir = DIR_RIGHT;
                            Obj_SetTile(self, (form - 1) * FORM_TILES + TILE_KNOCKED_BACK);
                            if (self->f74.b.hi != 0)
                                self->f74.b.lo++;
                            else
                                self->f74.b.lo = 0;
                            self->f74.b.hi = COMBO_FRAMES;
                            Actor_HitRow(self);
                            self->f14 = STATE_KNOCKED_BACK;
                            a5_sound(0xa6);
                        }
                        if (self->phase == 3 && self->f14 != 2 && self->f14 != STATE_KNOCKED_BACK
                            && self->f14 != STATE_KNOCKBACK_END)
                            a5_sound(0xa3);
                    } else {
                        self->f3d = 0xd8;
                        Obj_SetTile(self, (form - 1) * FORM_TILES + TILE_FLINCH);
                        self->f70.s.b72 = self->f14;
                        self->f14 = STATE_FLINCH;
                    }
                }
            }
        }
    }
    ((Handler*)(void*)data_020d0dc0)[self->f14](self);
}

// rom: 0x02030e90 Actor_Create
void Actor_Create(Actor* self)
{
    struct Control {
        u32 selector : 2;
        u32 : 4;
        u32 pair6 : 2;
        u32 : 6;
        u32 pair14 : 2;
        u32 count16 : 4;
        u32 : 10;
        u32 pair30 : 2;
    };
    Actor* o = F_02076858(0x65, 0, 0);
    if (o != 0)
        o->parent = self;
    self->f14 = 1;
    self->f1c = gs4(self->f1c, 16, ((Control*)&self->f1c)->count16 + 1);
    self->f1c = gs4(self->f1c, 20, ((Control*)&self->f1c)->count16);
    self->f1c = (self->f1c & ~3) | 1;
    Obj_SetTile(self, 6);
    self->f17 = g_0212c7c8[0] * 3;
    self->f18 = 0xb4;
    self->f7c.w = 0x2a30;
    self->f0c.w = 0x300;
    self->f2e = 8;
    self->f1c = gs2(self->f1c, 4, 3);
    self->f5e = (self->f5e & ~0xc) | 8;
    self->cb = (void*)data_020d0a62;
    self->f6a = 1;
    self->f3f = 0x48;
    self->prev = g_0212c648;
    g_0212c648 = self;
    func_020266f8();
}

// rom: 0x02030f8c Actor_UpdateA
void Actor_UpdateA(Actor* self)
{
    u8 timer = self->f18;
    if (timer != 0) {
        if (timer == 0x3c)
            g_0212c648 = self->prev;
        else if (timer == 0x1e)
            Msg_StartBank();
        MM06_SlotInitAll();
        self->f18--;
    }

    int mode = self->f41;
    if (!(mode & 0x80))
        return;
    mode &= 0x7f;
    if (mode > 12)
        goto mark_kind6;
    if (mode >= 12)
        goto mode_ok;
    if (mode > 8)
        return;
    if (mode < 4)
        return;
    if (mode != 4 && mode != 8)
        return;
    goto mode_ok;

mark_kind6:
    if (mode != 16)
        return;
    Actor_MarkKind6(self->owner->phase);

mode_ok:
    self->f3d = 0xe8;
    if (--self->f17 == 0) {
        self->f1c = gs4(self->f1c, 16, ((self->f1c << 8) >> 28) - 1);
        self->f1c = gs4(self->f1c, 20, (self->f1c << 12) >> 28);
        Actor_EnterDeath2(self);
    }
    Actor_SpawnExtras(self);
}

// rom: 0x02031084 Actor_UpdateB
void Actor_UpdateB(Actor* self)
{
    Obj_Commit(self);
    if (self->flag29 == 0) return;
    if (self->flag29 & 0x40) a5_sound(0xa8);
    func_0204fd40(self);
    s16 dx = self->f30.s.x - 0x1f8;
    s16 dy = self->f34.s.y - 0x1f8;
    if (dx <= 3 && dx >= -3) {
        self->f30.s.x = 0x1f8;
        self->f18 |= 1;
    }
    if (dy <= 3 && dy >= -3) {
        self->f34.s.y = 0x1f8;
        self->f18 |= 2;
    }
    if (self->f18 == 3) {
        if (self->f17 != 0) {
            self->f17--;
            self->dir = 0xff;
            self->f10 = 0;
            return;
        }
        if (L_020856cc(self, 0x2000) != 0) return;
        self->f14++;
        if (self->phase != 0) {
            F_02076858(0x61, 0, 0);
        } else {
            self->phase = 1;
            Actor_LoadPhaseTimer(self);
            a5_sound(0x19c);
        }
        Obj_SetTile(self, (self->phase - 1) * 10 + 8);
        Actor_UpdateCc(self);
        ((void (*)(int, int))func_0205747c)(0x10, 3);
        return;
    }
    self->dir = F_02086080(self->f30.s.x, self->f34.s.y, 0x1f8, 0x1f8);
    if (self->f10 == 0) return;
    L_020856cc(self, 0x1000);
}

// rom: 0x0203120c Actor_UpdateC
void Actor_UpdateC(Actor* self)
{
    Obj_Commit(self);
    if (self->flag29 == 0) return;
    self->f14 = 4;
    self->flag0b = Rand32() & 1;
    if (self->flag0b) self->dir = 0x10; else self->dir = 0;
    self->f17 = 1;
    self->f70.s.b73 = 1;
    u8* tab = data_020f263c[self->phase - 1];
    self->f18 = tab[Rand32() & 3];
    self->f0c.w = 0x100;
    self->f10 = 0x30000;
    Obj_SetTile(self, (self->phase - 1) * 10 + 1);
    if (self->phase == 2) {
        self->f78.b.hi = 0;
        self->f3c &= 0x7f;
        self->f1c &= ~3;
        Actor_SpawnRandoms(self);
        return;
    }
    if (self->phase == 3) {
        self->f78.b.lo = F_02085608();
        a5_sound(0xa1);
    }
    a5_sound(0x31);
}

// rom: 0x02031304 Actor_UpdateD
void Actor_UpdateD(Actor* self)
{
    Actor_PickPhase(self);
    if (self->phase == 2 && self->f78.b.hi != 0xf) return;
    Obj_Commit(self);
    if (self->flag29 == 0) {
        func_0204fd40(self);
        if (L_020856cc(self, 0x2000) == 0) {
            self->f28 = 1;
            self->f17--;
            self->f18--;
            if (self->f17 == 0) {
                if (self->flag0b != 0) self->dir = (self->dir - 8) & 0x1f;
                else self->dir = (self->dir + 8) & 0x1f;
            }
            Actor_UpdateCc(self);
            return;
        }
        if (self->f10 == 0) self->f28 = 1;
        return;
    }
    if (!(self->flag29 & 0x80)) return;
    if (self->phase == 2) self->f78.b.hi = 0;
    if (self->f18 != 0) {
        if (self->f17 == 0) {
            if (self->f70.s.b73 != 0) {
                self->f70.s.b73 = 0;
                self->f17 = 1;
            } else {
                self->f17 = 2;
            }
        }
        self->f10 = 0x30000;
        Obj_SetTile(self, (self->phase - 1) * 10 + 1);
        return;
    }
    self->f14 = 0xc;
    self->f17 = 0xff;
    self->f17 = Actor_FindFreeSlot(self);
    if (self->f17 == 0xff) {
        Actor_EnterDeath2(self);
        return;
    }
    self->f18 = data_020d0a42[Rand32() & 7];
    Actor_UpdateI(self);
}

// rom: 0x02031498 Actor_UpdateE
void Actor_UpdateE(Actor* self)
{
    Actor_PickPhase(self);
    if (self->phase == 2 && self->f78.b.hi != 0xf) return;
    Obj_Commit(self);
    if (self->f70.s.lo) self->f70.s.lo--;
    if (self->flag29 == 0) {
        func_0204fd40(self);
        if (L_020856cc(self, 0x2000) == 0) {
            self->f28 = 1;
            Actor_UpdateCc(self);
        } else if (self->f10 == 0) {
            self->f28 = 1;
        }
    } else if (self->flag29 & 0x80) {
        if (self->f70.s.lo) {
            if (self->phase == 2) self->f78.b.hi = 0;
            Actor_UpdateI(self);
        } else if (--self->f18) {
            self->f14 = 0xd;
            self->f70.s.lo = 0xb4;
            Obj_SetTile(self, (self->phase - 1) * 10);
        } else {
            Actor_EnterDeath2(self);
        }
    }
    Actor_ClampToRoom(self);
}

// rom: 0x020315ac Actor_UpdateE2
void Actor_UpdateE2(Actor* self)
{
    Actor_PickPhase(self);
    if (self->f70.s.lo != 0) {
        if (self->f23 != 0)
            Obj_SetTile(self, (self->phase - 1) * 10);
        else
            Obj_Commit(self);
        self->f70.s.lo--;
        return;
    }
    self->f14 = 0xc;
    u32 s = Actor_FindFreeSlot(self);
    self->f17 = s;
    if ((s & 0xff) == 0xff) {
        Actor_EnterDeath2(self);
        return;
    }
    if (self->phase == 2)
        self->f78.b.hi = 0;
    Actor_UpdateI(self);
}

// rom: 0x02031650 F_02031650
void F_02031650(Actor* self)
{
    Actor_PickPhase(self);
    Obj_Commit(self);
    if (self->flag29 & 0x80)
        self->f14 = self->f70.s.b72;
}

// rom: 0x02031678 Actor_UpdateF
void Actor_UpdateF(Actor* self)
{
    struct Ctl { u32 : 16; u32 c16 : 4; u32 c20 : 4; u32 : 8; };
    Obj_Commit(self);
    func_0204fd40(self);
    if (self->f30.s.x <= 0x184) self->f30.s.x = 0x184;
    if (self->f34.s.y >= 0x24b) self->f34.s.y = 0x24b;
    if (self->f34.s.y <= 0x1a3) self->f34.s.y = 0x1a3;
    if (self->f30.s.x > 0x2a8) {
        self->f3d = 0xe0;
        self->f3f = 0x48;
        self->f30.s.x = 0x2a8;
        Obj_SetTile(self, (self->phase - 1) * 10 + 6);
        self->f14 = 8;
        self->f10 = 0;
        self->f1c = gs4(self->f1c, 16, ((Ctl*)&self->f1c)->c20 + 1);
        self->f1c = gs4(self->f1c, 20, ((Ctl*)&self->f1c)->c16);
        self->f70.s.lo = 0x168;
        a5_sound(0xa9);
        return;
    }
    if (L_020856cc(self, 0x2000) != 0) return;
    Obj_SetTile(self, (self->phase - 1) * 10 + 9);
    self->f18 = 0x5a;
    self->f14 = 7;
    Actor_UpdateCc(self);
}

// rom: 0x020317b0 F_020317b0
void F_020317b0(Actor* self)
{
    Obj_Commit(self);
    if (self->f74.b.hi != 0)
        self->f74.b.hi--;
    if (self->f18-- == 0)
        Actor_EnterDeath2(self);
}

// The boss's state after it was knocked into the wall: for a while, weapons can hurt it. Once a form has no
// health left the next one starts, with its own graphics, palette and hit box; after the last one the boss
// disappears, to split into its copies. If the time runs out first, it goes back to fighting.
// rom: 0x020317ec Actor_UpdateG
void Actor_UpdateG(Actor* self)
{
    // Fields of Actor used here: phase the boss's form (1-3, then 4), or the number of a player; f14 state,
    // f1c bits 0-1 visible, 4-5 always set together with the graphics, 16-19 palette shown, 20-23 the form's
    // own palette; f38 height, f3c bit 7 can be hit, f3d frames of invulnerability, f41 0x80 | hit code,
    // f45 health, f70.s.lo frames left in this state, cb hit box.
    enum { HIT_PENDING = 0x80, HIT_CODE = 0x7f, HIT_PUSH = 16 };
    enum { LAST_FORM = 4, STATE_LAST_FORM = 15 };
    enum { PALETTE_SHOWN = 16, PALETTE_OWN = 20 };
    enum { GRAPHICS_FORM2 = 8, GRAPHICS_FORM3 = 9, GRAPHICS_LAST_FORM = 7 };
    enum { PALETTE_FORM1 = 0x13, PALETTE_FORM2 = 0x15, PALETTE_FORM3 = 0x16, PALETTE_LAST_FORM = 0x17 };
    L_020856cc(self, 0x2000);
    if (self->f41 & HIT_PENDING) {
        // Only hits 4, 8, 12, 16 and 24 hurt it.
        int code = self->f41 & HIT_CODE;
        if (code > 12)
            goto high;
        if (code >= 12)
            goto hurt;
        if (code > 8 || code < 4 || (code != 4 && code != 8))
            goto done;
        goto hurt;
    high:
        if (code > HIT_PUSH)
            goto higher;
        if (code == HIT_PUSH)
            goto push;
        goto done;
    higher:
        if (code == 24)
            goto hurt;
        goto done;
    push:
        Actor_MarkKind6(self->owner->phase);
    hurt:
        self->f45--;
        self->f3d = 0xd0;
        Actor_SpawnExtras(self);
        a5_sound(0x2d);
    done:
        self->f41 = 0;
        if (self->f45 == 0) {
            self->phase++;
            Sprite_ReleaseGraphics(self);
            // g_0212c7c8[6]: how many forms it has before the last one
            if (g_0212c7c8[6] + 1 == self->phase)
                self->phase = LAST_FORM;
            Actor_LoadPhaseTimer(self);
            if (self->phase < LAST_FORM) {
                if (self->phase == 2) {
                    Sprite_ReleasePalette(PALETTE_FORM1);
                    Sprite_LoadGraphics(self, GRAPHICS_FORM2);
                    self->f1c = gs4(self->f1c, PALETTE_OWN, ((s32 (*)(u8))Sprite_LoadPalette)(PALETTE_FORM2));
                    self->f1c = gs4(self->f1c, PALETTE_SHOWN, (self->f1c << 8) >> 28);
                    self->f1c = (self->f1c & ~0x30u) | 0x20u;
                    self->cb = (void*)data_020d0a72;
                } else {
                    Sprite_ReleasePalette(PALETTE_FORM2);
                    Sprite_LoadGraphics(self, GRAPHICS_FORM3);
                    self->f1c = gs4(self->f1c, PALETTE_OWN, ((s32 (*)(u8))Sprite_LoadPalette)(PALETTE_FORM3));
                    self->f1c = gs4(self->f1c, PALETTE_SHOWN, (self->f1c << 8) >> 28);
                    self->f1c &= ~0x30u;
                    self->cb = (void*)data_020d0a52;
                }
                Actor_EnterDeath2(self);
            } else {
                Sprite_ReleasePalette(PALETTE_FORM3);
                Sprite_LoadGraphics(self, GRAPHICS_LAST_FORM);
                self->f1c = gs4(self->f1c, PALETTE_OWN, ((s32 (*)(u8))Sprite_LoadPalette)(PALETTE_LAST_FORM));
                self->f1c = gs4(self->f1c, PALETTE_SHOWN, (self->f1c << 8) >> 28);
                self->f14 = STATE_LAST_FORM;
                self->f3c &= 0x7f;
                self->f1c &= ~3u;
                self->f38.p = 0;
            }
            return;
        }
    }
    self->f70.s.lo--;
    if (self->f70.s.lo == 0) {
        // Actor_UpdateF moved both palettes one up when the boss hit the wall: move them back.
        self->f1c = gs4(self->f1c, PALETTE_SHOWN, ((self->f1c << 8) >> 28) - 1);
        self->f1c = gs4(self->f1c, PALETTE_OWN, (self->f1c << 12) >> 28);
        Actor_EnterDeath2(self);
    }
}

// rom: 0x02031a58 Actor_EnterPhase9
void Actor_EnterPhase9(Actor* self)
{
    self->f1c = (self->f1c & ~3u) | 1u;
    self->f14 = 9;
    Obj_SetTile(self, 0x1e);
    Actor_SpawnChildren(self);
    Actor_ShiftChildren(self);
}

// rom: 0x02031a94 Actor_UpdateH
void Actor_UpdateH(Actor* self)
{
    self->f1c = (self->f1c & ~3u) | 1u;
    Obj_Commit(self);
    if (self->flag29 & 0x80) {
        self->f0c.w = 0x200;
        self->f14 = 0x10;
        self->f17 = 0x20;
        self->dir = F_02086080(self->f30.s.x, self->f34.s.y, 0x1f8, 0x1f8);
        self->cb = (void*)data_020d0a4a;
    }
    Actor_ShiftChildren(self);
}

// rom: 0x02031b04 Actor_UpdateI2
void Actor_UpdateI2(Actor* self)
{
    Obj_Commit(self);
    func_0204fd40(self);
    if (self->f17) {
        --self->f17;
    } else {
        self->f14 = 0xa;
        self->f17 = 0;
    }
    Actor_ShiftChildren(self);
}

// rom: 0x02031b40 Actor_UpdateJ
void Actor_UpdateJ(Actor* self)
{
    if (self->f17 != 0) {
        self->f17--;
        return;
    }
    self->f14 = 0xb;
    self->f17 = 0xf0;
    Obj_SetTile(self, 0x1f);
    Actor_PickTarget(self);
}

// rom: 0x02031b80 Actor_UpdateK
void Actor_UpdateK(Actor* self)
{
    Obj_Commit(self);
    if (self->f17 != 0) {
        self->f17--;
        A6_Recompute(self);
        if (self->f2c & data_020d0a5a[self->dir >> 3]) {
            u8 d = F_02086078(*(void**)(En_fxTable + self->f18 * 0x94), self);
            if (self->dir != d) {
                self->dir ^= 0x10;
            } else {
                s32 nd = (self->dir + 8) & 0x1f;
                self->dir = nd;
                if (self->f2c & data_020d0a5a[nd >> 3]) {
                    self->dir = (nd - 0x10) & 0x1f;
                }
            }
        }
    } else {
        self->f14 = 10;
        self->f17 = 0xf0;
        Obj_SetTile(self, 0x20);
    }
    Actor_ShiftChildren(self);
}

// rom: 0x02031c58 Actor_UpdateL
void Actor_UpdateL(Actor* self)
{
    if (self->f17-- == 0) {
        self->f14 = 10;
        self->f17 = 0xf0;
        Obj_SetTile(self, 0x20);
    }
    if (self->f23 != 0x20)
        Obj_SetTile(self, 0x20);
    Actor_ShiftChildren(self);
}

// rom: 0x02031cb0 Actor_HitReact
// Update of a player-coloured copy (flag0b bit 7) of the boss in self->parent. A hit from the player
// whose number is in flag0b's low nibble damages the boss; a hit from anyone else hurts that player
// and stuns the boss. The copy then picks its palette (only the local player's own copy shows its
// colour) and follows the boss's position.
void Actor_HitReact(Actor* self)
{
    // Fields of Actor used here: f14 state, f17 state timer (the copy's index on a copy), f3d frames of
    // invulnerability left, f41 0x80 | hit code, f44 attack damage, f45 health.
    struct Control {
        u32 selector : 2;
        u32 : 4;
        u32 pair6 : 2;
        u32 : 6;
        u32 pair14 : 2;
        u32 count16 : 4;
        u32 : 10;
        u32 pair30 : 2;
    };
    enum { PALETTE = 16, PALETTE_COPY = 20 };   // nibbles of f1c
    enum {
        COPY_ACTIVE = 2,
        BOSS_STATE_9 = 9,
        BOSS_STUNNED = 14,
        BOSS_STATE_16 = 16
    };
    enum {
        HIT_PENDING = 0x80,
        PLAYER_STRIDE = 0x94,
        HURT_FRAMES = 24,
        STUN_FRAMES = 120,
        SPARK_KIND = 0x60
    };
    u8 localPlayer;
    if (self->f14 == COPY_ACTIVE) {
        u8 hit = self->f41;
        if (hit & HIT_PENDING) {
            Actor* attacker = self->owner;
            self->f3d = 0xf0;
            int code = hit & 0x7f;
            // Both code trees are explicit gotos: a switch pivots at 8 and merges the
            // separate `< 0` / `== 0` tests the ROM keeps.
            if (attacker->phase == (self->flag0b & 0xf)) {
                // The matching player hit us: codes 4/8/12/16/24 count, 16 also marks the player.
                if (code > 12)
                    goto own_high;
                if (code >= 12)
                    goto own_hit;
                if (code > 4)
                    goto own_eight;
                if (code < 0)
                    goto done;
                if (code == 0)
                    goto done;
                if (code == 4)
                    goto own_hit;
                goto done;
            own_eight:
                if (code == 8)
                    goto own_hit;
                goto done;
            own_high:
                if (code > 16)
                    goto own_higher;
                if (code == 16)
                    goto own_mark;
                goto done;
            own_higher:
                if (code == 24)
                    goto own_hit;
                goto done;
            own_mark:
                ((u8*)(void*)En_dirtyByte)[attacker->phase * PLAYER_STRIDE] = 6;
                ((u8*)(void*)En_slotA)[attacker->phase * PLAYER_STRIDE] = 1;
            own_hit:
                self->parent->f3d = HURT_FRAMES;
                self->f3d = HURT_FRAMES;
                {
                    s32 health = self->parent->f45 - self->owner->f44;
                    self->parent->f45 = health > 0 ? health : 0;
                }
                self->f1c = gs4(self->f1c, PALETTE, (self->flag0b & 0xf) + 7);
                self->f1c = gs4(self->f1c, PALETTE_COPY, (self->f1c << 12) >> 28);
                a5_sound(0x2d);
                goto done;
            }
            // Another player hit us: codes 4/8/12/16 hurt that player and spawn a spark;
            // code 0 only stuns the boss.
            if (code > 8)
                goto other_high;
            if (code >= 8)
                goto other_hit;
            if (code > 4)
                goto done;
            if (code < 0)
                goto done;
            if (code == 0)
                goto other_stun;
            if (code == 4)
                goto other_hit;
            goto done;
        other_high:
            if (code > 12)
                goto other_higher;
            if (code == 12)
                goto other_hit;
            goto done;
        other_higher:
            if (code != 16)
                goto done;
        other_hit:
            if (self->parent->f14 == BOSS_STATE_16)
                goto done;
            {
                u32 playerOffset = attacker->phase * PLAYER_STRIDE;
                Actor* player = *(Actor**)(En_fxTable + playerOffset);
                if (player->f3d == 0) {
                    // 4 damage, less the two-bit value in bits 2-3 of the player's +0x3E; at least 1.
                    s32 damage = 4 - (((u32)((u8*)(void*)En_table + playerOffset)[0x3e] << 28) >> 30);
                    if (damage <= 1)
                        damage = 1;
                    ((void (*)(Actor*, s16))func_02025d9c)(player, -damage);
                }
            }
            self->owner->f3d = HURT_FRAMES;
            if (self->parent->f14 != BOSS_STUNNED) {
                Actor* spark = F_02076858(SPARK_KIND, 0, 0);
                if (spark != 0) {
                    spark->f1b = 0x81;
                    spark->f23 = 0x21;
                    spark->f30.s.x = self->parent->f30.s.x;
                    spark->f34.s.y = self->parent->f34.s.y + 1;
                    spark->f1c = gs4(spark->f1c, PALETTE, ((self->parent->f1c << 8) >> 28) + 1);
                    spark->f1c = gs4(spark->f1c, PALETTE_COPY, (spark->f1c << 12) >> 28);
                    spark->f1c = gs2(spark->f1c, 14, ((Control*)&self->parent->f1c)->pair14);
                    spark->f1c = gs2(spark->f1c, 30, ((Control*)&self->parent->f1c)->pair30);
                    spark->f1c = gs2(spark->f1c, 6, ((Control*)&self->parent->f1c)->pair6);
                    spark->f20 = self->parent->f20;
                    spark->f17 = STUN_FRAMES;
                }
            }
        other_stun:
            if (self->parent->f14 != BOSS_STUNNED) {
                if (self->parent->f14 == BOSS_STATE_16)
                    goto done;
                self->parent->f17 = STUN_FRAMES;
                self->parent->f14 = BOSS_STUNNED;
            }
            {
                Actor* player = *(Actor**)(En_fxTable + self->owner->phase * PLAYER_STRIDE);
                if (player->f3d == 0) {
                    player->f3d = HURT_FRAMES;
                    ((void (*)(Actor*))L_0208ab50)(self->owner);
                }
            }
        }
    done:
        if (self->f3d == 0) {
            localPlayer = g_0212c504[0];
            F_0208da4c(g_0212c504);
            // Without a wireless game, the player in control comes from the WmManager instance.
            if (F_0208de54() == 0)
                localPlayer = *(u8*)F_02093b5c();
            // Both nibble updates sit in each arm; a shared second update adds a copy.
            if (localPlayer == self->f70.s.b73) {
                self->f1c = gs4(self->f1c, PALETTE, (self->flag0b & 0xf) + 7);
                self->f1c = gs4(self->f1c, PALETTE_COPY, (self->f1c << 12) >> 28);
            } else {
                self->f1c = gs4(self->f1c, PALETTE, ((self->parent->f1c << 12) >> 28) + 1);
                self->f1c = gs4(self->f1c, PALETTE_COPY, (self->f1c << 12) >> 28);
            }
        }
        if (self->parent->f45 == 0)
            func_02045ac0(self);
    } else {
        Actor* boss = self->parent;
        if (boss->f14 == BOSS_STATE_9) {
            // Back to state 1, cycling through the four player colours each time f18 runs out;
            // f74.b.lo is the shrinking delay between steps.
            self->f14 = 1;
            self->f3c &= 0x7f;
            self->f1c = (self->f1c & ~3u) | 1u;
            self->f50 = boss->f50;
            self->f1c = gs4(self->f1c, PALETTE, (self->f17 & 0xf) + 7 + self->phase);
            if (((self->f1c << 12) >> 28) > 10)
                self->f1c = gs4(self->f1c, PALETTE, ((self->f1c << 12) >> 28) - 4);
            if (self->f18-- == 0) {
                if (self->f74.b.lo != 0)
                    self->f18 = --self->f74.b.lo;
                else
                    self->f18 = 1;
                self->phase = (self->phase + 1) & 3;
            }
        } else {
            self->f14 = COPY_ACTIVE;
            self->f3c |= 0x80;
            localPlayer = g_0212c504[0];
            F_0208da4c(g_0212c504);
            if (F_0208de54() == 0)
                localPlayer = *(u8*)F_02093b5c();
            if (localPlayer == self->f70.s.b73) {
                self->f1c = gs4(self->f1c, PALETTE, (self->flag0b & 0xf) + 7);
                self->f1c = gs4(self->f1c, PALETTE_COPY, (self->f1c << 12) >> 28);
            } else {
                self->f1c = gs4(self->f1c, PALETTE, ((self->parent->f1c << 12) >> 28) + 1);
                self->f1c = gs4(self->f1c, PALETTE_COPY, (self->f1c << 12) >> 28);
            }
            self->cb = ((void**)(void*)data_020f2648)[self->f17];
        }
    }
    {
        Actor* boss = self->parent;
        u32 y;
        self->f30.w = boss->f30.w;
        y = boss->f34.w;
        self->f34.w = y;
        if (boss->flag29 & (1 << (self->f17 & 0xf)))
            self->f34.w = y + 1;
        else
            self->f5e = (self->f5e & ~3) | 1;
    }
}

// rom: 0x0203224c Actor_EnterDeath
void Actor_EnterDeath(Actor* self)
{
    struct Control {
        u32 selector : 2;
        u32 : 4;
        u32 pair6 : 2;
        u32 : 6;
        u32 pair14 : 2;
        u32 count16 : 4;
        u32 : 10;
        u32 pair30 : 2;
    };
    Actor* p;
    self->f14++;
    self->f1c = (self->f1c & ~3) | 1;
    p = self->parent;
    self->f50 = p->f50;
    self->f1c = gs4(self->f1c, 16, ((Control*)&p->f1c)->count16);
    self->f1c = gs4(self->f1c, 20, ((Control*)&self->f1c)->count16);
    self->f1c = gs2(self->f1c, 6, ((Control*)&p->f1c)->pair6);
    self->f20 = p->f20;
    self->f30.w = p->f30.w;
    self->f34.w = p->f34.w;
    if (self->f17 == 0) {
        self->f3c = 0;
    } else {
        self->f2e = 8;
        self->f1c = gs2(self->f1c, 4, 3);
        self->f5e = (self->f5e & ~0xc) | 8;
    }
    self->cb = (void*)data_020d0a72;
    Actor_Split(self);
}

// rom: 0x02032328 Actor_Split
void Actor_Split(Actor* self)
{
    u32 idx = self->f70.s.b72 * 2;
    s8 dx = data_020d0ab2[idx];
    s8 dy = data_020d0ab2[idx + 1];
    self->f74.xy.x = self->parent->f30.s.x + dx;
    self->f74.xy.y = self->parent->f34.s.y + dy;
    self->f18 = 0;
    self->f0c.w = 0x300;
    self->f10 = 0x30000;
    Obj_SetTile(self, 0xb);
}

// rom: 0x02032388 Actor_Chase
// Update of a split-off part (flag0b bit 6) of the boss's second form. The four parts hop from point to point
// around the boss's position (Actor_Split picks the next point), and wait for each other after every hop. When
// the boss comes back they are freed, and it appears where the real one of them was.
void Actor_Chase(Actor* self)
{
    // Fields of Actor used here: f0c speed, f10 upward speed, f17 set on the part that is the real boss, f18 which
    // coordinates have reached the target, f28 which picture of the hop, flag29 the animation's flags, f70.s.b72
    // the point of the eight, f74.xy its position. On the boss: f14 state, f78.b.hi a bit per part that landed.
    struct Control {
        u32 : 6;
        u32 pair6 : 2;
        u32 : 6;
        u32 pair14 : 2;
        u32 count16 : 4;
        u32 : 10;
        u32 pair30 : 2;
    };
    enum { BOSS_STATE_2 = 2, BOSS_KNOCKED_BACK = 6 };
    enum { REACHED_X = 1, REACHED_Y = 2, REACHED_BOTH = 3, REACH = 3 };
    enum { PALETTE = 16, DIR_NONE = 0xff, PART_NUMBER = 0xf, HOP_POINTS = 8 };
    enum { ANIM_ENDED = 0x80, DUST_KIND = 0x60 };
    if (self->parent->f14 == BOSS_KNOCKED_BACK || self->parent->f14 == BOSS_STATE_2) {
        if (self->f17 != 0) {
            self->parent->f30.w = self->f30.w;
            self->parent->f34.w = self->f34.w;
        }
        Ent_Free(self);
        return;
    }
    Obj_Commit(self);
    if (self->flag29 == 0) {
        // In the air: move, and snap to the target once close to it
        s16 dx, dy;
        func_0204fd40(self);
        dx = self->f30.s.x - self->f74.xy.x;
        dy = self->f34.s.y - self->f74.xy.y;
        if (dx <= REACH && dx >= -REACH) {
            self->f30.s.x = self->f74.xy.x;
            self->f18 |= REACHED_X;
        }
        if (dy <= REACH && dy >= -REACH) {
            *(u16*)&self->f34.s.y = *(u16*)&self->f74.xy.y;
            self->f18 |= REACHED_Y;
        }
        if (self->f18 == REACHED_BOTH) {
            self->dir = DIR_NONE;
            // L_020856cc makes it fall; 0 once it is on the ground
            if (L_020856cc(self, 0x2000) == 0) {
                self->f28 = 1;
                if (self->f17 != 0) {
                    // Only the real one raises dust and makes a sound
                    Actor* dust = F_02076858(DUST_KIND, 0, 0);
                    if (dust != 0) {
                        dust->f1b = 0x81;
                        dust->f23 = 0xd;
                        dust->f30.s.x = self->f30.s.x;
                        dust->f34.s.y = self->f34.s.y;
                        dust->f1c = gs4(dust->f1c, PALETTE, ((Control*)&self->f1c)->count16 + 1);
                        dust->f1c = gs2(dust->f1c, 14, ((Control*)&self->f1c)->pair14);
                        dust->f1c = gs2(dust->f1c, 30, ((Control*)&self->f1c)->pair30);
                        dust->f1c = gs2(dust->f1c, 6, ((Control*)&self->f1c)->pair6);
                        dust->f20 = self->f20;
                        dust->f5e = dust->f5e & ~3;
                    }
                    a5_sound(0xa7);
                }
                self->parent->f78.b.hi |= (u8)(1 << (self->flag0b & PART_NUMBER));
            }
        } else {
            self->dir = F_02086080(self->f30.s.x, self->f34.s.y, self->f74.xy.x, self->f74.xy.y);
            if (self->f10 == 0) self->f28 = 2;
            else L_020856cc(self, 0x1000);
        }
    } else if (self->flag29 & ANIM_ENDED) {
        // The boss clears the bits once all four have landed: hop to the next point
        if (self->parent->f78.b.hi == 0) {
            self->f70.s.b72 = (self->f70.s.b72 + 1) & (HOP_POINTS - 1);
            Actor_Split(self);
        }
    }
    self->f18 = self->f18 | Actor_ClampToRoom(self);
}

// rom: 0x020325f8 Actor_ShiftChildren
void Actor_ShiftChildren(Actor* self) {
    ((Actor*)self->f64.w)->f21 = self->f21 + 15;
    ((Actor*)self->f74.w)->f21 = self->f21 + 28;
    ((Actor*)self->f78.w)->f21 = self->f21 + 41;
    ((Actor*)self->f7c.w)->f21 = self->f21 + 54;
}

// rom: 0x0203263c Actor_SpawnChildren
// Splits the last form of the boss into four player-coloured copies (updated by Actor_HitReact). The colours are
// dealt out at random, then each copy gets the player whose screen shows its colour: with two or more players
// that is never the player who has to hit it.
void Actor_SpawnChildren(Actor* self)
{
    // Fields of Actor used here: on the boss, f64/f74/f78/f7c the four copies; on a copy, phase the colour its
    // flicker starts at, f17 its index, f18 frames to the next colour, f74.b.lo the (shrinking) delay between
    // colours, flag0b 0x80 | number of the player who can hurt it, f70.s.b73 the player who sees its colour.
    struct Control {
        u32 : 6;
        u32 pair6 : 2;
    };
    enum { COPY_KIND = 0x2a, FLICKER_DELAY = 15, IS_PLAYER_COPY = 0x80, PLAYER_NUMBER = 0xf };
    // Every write re-reads the boss's pointer to the copy, as the ROM does.
#define COPY(field) ((Actor*)self->field.p)
#define SPAWN_COPY(field, index)                                                     \
    self->field.p = func_0204bd80(COPY_KIND);                                        \
    if (self->field.p != 0) {                                                        \
        COPY(field)->parent = self;                                                  \
        COPY(field)->phase = 1;                                                      \
        COPY(field)->f17 = index;                                                    \
        COPY(field)->f74.b.lo = FLICKER_DELAY;                                       \
        COPY(field)->f18 = COPY(field)->f74.b.lo;                                    \
        COPY(field)->f1c = gs2(COPY(field)->f1c, 6, ((Control*)&self->f1c)->pair6);  \
        COPY(field)->f20 = self->f20;                                                \
    }
    u8 random;
    u8 viewerRow;
    SPAWN_COPY(f64, 0)
    SPAWN_COPY(f74, 1)
    SPAWN_COPY(f78, 2)
    SPAWN_COPY(f7c, 3)

    // One of 16 orders of the four players (0x020D0D40, a column per copy)
    random = Rand32() & 0xf;
    COPY(f64)->flag0b = data_020d0d40[random][0] | IS_PLAYER_COPY;
    COPY(f74)->flag0b = data_020d0d41[random][0] | IS_PLAYER_COPY;
    COPY(f78)->flag0b = data_020d0d42[random][0] | IS_PLAYER_COPY;
    COPY(f7c)->flag0b = data_020d0d43[random][0] | IS_PLAYER_COPY;

    // Who sees which player's colour: four rows for each number of players, 0xff for a missing player's
    random = Rand32() & 3;
    viewerRow = random + (g_0212c7c8[0] - 1) * 4;
    COPY(f64)->f70.s.b73 = data_020d0d80[viewerRow][COPY(f64)->flag0b & PLAYER_NUMBER];
    COPY(f74)->f70.s.b73 = data_020d0d80[viewerRow][COPY(f74)->flag0b & PLAYER_NUMBER];
    COPY(f78)->f70.s.b73 = data_020d0d80[viewerRow][COPY(f78)->flag0b & PLAYER_NUMBER];
    COPY(f7c)->f70.s.b73 = data_020d0d80[viewerRow][COPY(f7c)->flag0b & PLAYER_NUMBER];
    a5_sound(0xa3);
#undef SPAWN_COPY
#undef COPY
}

// rom: 0x02032910 Actor_SpawnRandoms
void Actor_SpawnRandoms(Actor* self)
{
    u8 i;
    u32 sel = Rand32() & 3;
    u32 odd = Rand32() & 1;
    for (i = 0; i < 4; i++) {
        Actor* a = (Actor*)func_0204bd80(0x2a);
        if (a) {
            a->phase = 1;
            a->flag0b = i | 0x40;
            a->f70.s.b72 = odd + i * 2;
            a->parent = self;
            if (i == sel)
                a->f17 = 0xff;
            else
                a->f17 = 0;
        }
    }
    a5_sound(0xa1);
}

// rom: 0x0203298c Actor_PickTarget
void Actor_PickTarget(Actor* self)
{
    u8 i = Scroll_FindNearest(self, 0, 0);
    self->f18 = i;
    self->dir = F_02086078(*(void**)(En_fxTable + i * 0x94), self);
}

// rom: 0x020329c8 Actor_UpdateCc
void Actor_UpdateCc(Actor* self) {
    struct Control {
        u32 selector : 2;
        u32 : 4;
        u32 pair6 : 2;
        u32 : 6;
        u32 pair14 : 2;
        u32 count16 : 4;
        u32 : 10;
        u32 pair30 : 2;
    };
    if (self->phase == 2 && ((Control*)&self->f1c)->selector == 0) return;
    Actor* o = F_02076858(96, 0, 0);
    if (o) {
        o->f1b = 129;
        o->f23 = (self->phase - 1) * 10 + 3;
        o->f30.s.x = self->f30.s.x;
        o->f34.s.y = self->f34.s.y;
        o->f1c = gs4(o->f1c, 16, ((Control*)&self->f1c)->count16 + 1);
        o->f1c = gs2(o->f1c, 14, ((Control*)&self->f1c)->pair14);
        o->f1c = gs2(o->f1c, 30, ((Control*)&self->f1c)->pair30);
        o->f1c = gs2(o->f1c, 6, ((Control*)&self->f1c)->pair6);
        o->f20 = self->f20;
        o->f5e = o->f5e & ~3u;
    }
    F_02076fe0(167);
}

// rom: 0x02032ac4 Actor_EnterDeath2
void Actor_EnterDeath2(Actor* self)
{
    self->f1c = (self->f1c & ~3) | 1;
    self->f3f = 0x3d;
    self->f3c |= 0x80;
    self->f74.b.hi = 0;
    self->f0c.w = 0x300;
    self->f10 = 0x30000;
    self->f14 = 2;
    self->f17 = 0x20;
    self->f18 = 0;
    if (self->phase > 1) {
        Obj_SetTile(self, (self->phase - 1) * 10 + 2);
    } else {
        Obj_SetTile(self, 2);
    }
}

// rom: 0x02032b48 Actor_LoadPhaseTimer
void Actor_LoadPhaseTimer(Actor* self) {
    self->f45 = g_020f2658[g_0212c7c8[0] - 1][self->phase - 1];
}

// rom: 0x02032b78 Actor_HitRow
void Actor_HitRow(Actor* self)
{
    u8 i;
    if (!self->f7c.p) return;
    i = 0;
    if (self->f74.b.lo >= 5) self->f74.b.lo = 4;
    if ((data_020d0c84 + self->f74.b.lo * 6)[0] == 0xff) return;
    do {
        Actor* a = (Actor*)func_020769d4(self, (data_020d0c84 + self->f74.b.lo * 6)[i]);
        if (a) {
            a->f30.s.x -= 8;
            *(s16*)&a->f38.s.hi = -16;
            a->dir = ((Rand32() & 7) + 0x14) | 0x80;
            a->flag0b = 1;
        }
        i++;
    } while ((data_020d0c84 + self->f74.b.lo * 6)[i] != 0xff);
}

// rom: 0x02032c2c Actor_UpdateI
void Actor_UpdateI(Actor* self)
{
    self->f70.s.lo = data_020d0ac2[Rand32() & 7];
    self->dir = F_02086078(self, *(Actor**)(En_fxTable + self->f17 * 0x94)) & 0x18;
    self->f0c.w = 0x100;
    self->f10 = 0x20000;
    Obj_SetTile(self, (self->phase - 1) * 10 + 1);
}

// rom: 0x02032cac Actor_ClampToRoom
s32 Actor_ClampToRoom(Actor* self) {
    u32 r = 0;
    s16 x = self->f30.s.x;
    if (x < 0x198) { self->f30.s.x = 0x198; r = 1; }
    else if (x > 0x250) {
        if (!(self->flag0b & 0x40) && self->f38.p == 0) Actor_EnterDeath2(self);
        if (self->f30.s.x > 0x298) { self->f30.s.x = 0x298; r = 1; }
    }
    s16 y = self->f34.s.y;
    if (y < 0x1a8)      { self->f34.s.y = 0x1a8; r |= 2; }
    else if (y > 0x248) { self->f34.s.y = 0x248; r |= 2; }
    return r;
}

// rom: 0x02032d34 Actor_FindFreeSlot
struct EnRec94 { u8 pad[0x28]; Actor* obj; u8 pad2[0x94 - 0x2c]; };
u8 Actor_FindFreeSlot(Actor* self)
{
    u8 i;
    u8 best;
    u16 bestDist;
    bestDist = 0xffff;
    best = 0xff;
    for (i = 0; i < g_0212c7c8[0]; i++) {
        if (self->f17 != i) {
            Actor* e = ((EnRec94*)(void*)En_table)[i].obj;
            s16 x = e->f30.s.x;
            if (x < 0x250) {
                s16 dy = e->f34.s.y - self->f34.s.y;
                s16 dx = x - self->f30.s.x;
                dx = -dx;
                dy = -dy;
                if (best == 0xff) {
                    bestDist = dy + dx;
                    best = i;
                } else {
                    u16 d = dy + dx;
                    if (bestDist > d) {
                        bestDist = d;
                        best = i;
                    }
                }
            }
        }
    }
    return best;
}

// rom: 0x02032e04 Actor_PickPhase
void Actor_PickPhase(Actor* self) {
    if (self->phase != 3) return;
    u8 who = g_0212c504[0];
    F_0208da4c(g_0212c504);
    u8* p = (u8*)F_0208de54();
    if (!p) { p = (u8*)F_02093b5c(); who = p[0]; }
    if (who == self->f78.b.lo)
        self->f1c = (self->f1c & ~3u) | 1u;
    else
        self->f1c = self->f1c & ~3u;
}

// rom: 0x02032e5c Actor_SpawnExtras
void Actor_SpawnExtras(Actor* self)
{
    for (u8 i = 0; i < 4; i++) {
        Actor* a = F_02076858(0xf, 0xd, 0x20);
        if (a) {
            Ent_RecalcBox(self, a);
            a->f34.s.y -= 0x10;
            a->f0c.w = (Rand32() & 0x1f) << 8;
            a->dir = Rand32() & 0x1f;
            func_0204fd40(a);
        }
    }
}

// rom: 0x02032edc F_02032edc
void F_02032edc(Actor* self)
{
    if (data_0212c540[1] > 1)
        F_02084700(self);
    data_020d0e8c[self->f14](self);
}

// rom: 0x02032f18 Actor_EnterRoom
void Actor_EnterRoom(Actor* self)
{
    self->f18 = Rand32();
    self->f2e = 6;
    self->cb = (void*)Ent_CB_CFDD4;
    self->f7c.xy.x = self->f30.s.x;
    self->f7c.xy.y = self->f34.s.y;
    u32 r = Func_0204d634(self->f52, self->flag0b);
    self->f70.w = r;
    self->f74.w = r;
    F_02033174(self);
    Obj_SetTile(self, 0);
    self->f14 = 1;
    self->f1c = (self->f1c & ~3u) | 1u;
}
