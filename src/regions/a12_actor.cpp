#include "../region.h"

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

// rom: 0x02030b70 Actor_Update
void Actor_Update(Actor* self)
{
    if (self->flag0b & 0x80) {
        Actor_HitReact(self);
        return;
    }
    if (self->flag0b & 0x40) {
        ((Handler*)(void*)data_020d0a7c)[self->f14](self);
        if (self->f17 == 0)
            return;
        if (self->f38.p != 0)
            return;
        if (!(self->f41 & 0x80))
            return;
        if ((self->f41 & 0x7f) != 16)
            return;
        Actor* o = self->owner;
        ((u8*)(void*)En_dirtyByte)[o->phase * 0x94] = 6;
        ((u8*)(void*)En_slotA)[o->phase * 0x94] = 1;
        self->f3d = 0xfe;
        if (o->f2a != 2)
            return;
        self->parent->f30.w = self->f30.w;
        self->parent->f34.w = self->f34.w;
        self->parent->f38.p = 0;
        self->parent->f3c |= 0x80;
        self->parent->f1c = (self->parent->f1c & ~3u) | 1u;
        self->parent->f0c.w = 0x200;
        self->parent->f10 = 0x18000;
        self->parent->dir = 8;
        Obj_SetTile(self->parent, 14);
        self->parent->f14 = 6;
        self->parent->f74.b.lo = 0;
        self->parent->f74.b.hi = 30;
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
        if (self->f14 != 8 && self->f38.p == 0) {
            // phase is read once here; the ROM keeps it in a register for both tile picks.
            u8 phase = self->phase;
            if (phase != 0 && (self->f41 & 0x80)) {
                int code = self->f41 & 0x7f;
                if (code != 0) {
                    if (code == 16) {
                        Actor* o = self->owner;
                        ((u8*)(void*)En_dirtyByte)[o->phase * 0x94] = 6;
                        ((u8*)(void*)En_slotA)[o->phase * 0x94] = 1;
                        self->f3d = 0xfe;
                        if (o->f2a == 2) {
                            self->f1c = (self->f1c & ~3u) | 1u;
                            self->f0c.w = 0x200;
                            self->f10 = 0x18000;
                            self->dir = 8;
                            Obj_SetTile(self, (phase - 1) * 10 + 4);
                            if (self->f74.b.hi != 0)
                                self->f74.b.lo++;
                            else
                                self->f74.b.lo = 0;
                            self->f74.b.hi = 30;
                            Actor_HitRow(self);
                            self->f14 = 6;
                            a5_sound(0xa6);
                        }
                        if (self->phase == 3 && self->f14 != 2 && self->f14 != 6 && self->f14 != 7)
                            a5_sound(0xa3);
                    } else {
                        self->f3d = 0xd8;
                        Obj_SetTile(self, (phase - 1) * 10 + 5);
                        self->f70.s.b72 = self->f14;
                        self->f14 = 5;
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

// rom: 0x020317ec Actor_UpdateG
void Actor_UpdateG(Actor* self)
{
    L_020856cc(self, 0x2000);
    if (self->f41 & 0x80) {
        // Codes 4/8/12/16/24 decrement the phase timer; 16 first marks the owner (Actor_MarkKind6).
        int code = self->f41 & 0x7f;
        if (code > 12)
            goto high;
        if (code >= 12)
            goto accepted;
        if (code > 8 || code < 4 || (code != 4 && code != 8))
            goto done;
        goto accepted;
    high:
        if (code > 16)
            goto higher;
        if (code == 16)
            goto mark;
        goto done;
    higher:
        if (code == 24)
            goto accepted;
        goto done;
    mark:
        Actor_MarkKind6(self->owner->phase);
    accepted:
        self->f45--;
        self->f3d = 0xd0;
        Actor_SpawnExtras(self);
        a5_sound(0x2d);
    done:
        self->f41 = 0;
        if (self->f45 == 0) {
            self->phase++;
            F_02081160(self);
            if (g_0212c7c8[6] + 1 == self->phase)
                self->phase = 4;
            Actor_LoadPhaseTimer(self);
            if (self->phase < 4) {
                if (self->phase == 2) {
                    Msg_AgeAll(0x13);
                    F_02081088(self, 8);
                    self->f1c = gs4(self->f1c, 20, ((s32 (*)(u8))Msg_Select)(0x15));
                    self->f1c = gs4(self->f1c, 16, (self->f1c << 8) >> 28);
                    self->f1c = (self->f1c & ~0x30u) | 0x20u;
                    self->cb = (void*)data_020d0a72;
                } else {
                    Msg_AgeAll(0x15);
                    F_02081088(self, 9);
                    self->f1c = gs4(self->f1c, 20, ((s32 (*)(u8))Msg_Select)(0x16));
                    self->f1c = gs4(self->f1c, 16, (self->f1c << 8) >> 28);
                    self->f1c &= ~0x30u;
                    self->cb = (void*)data_020d0a52;
                }
                Actor_EnterDeath2(self);
            } else {
                Msg_AgeAll(0x16);
                F_02081088(self, 7);
                self->f1c = gs4(self->f1c, 20, ((s32 (*)(u8))Msg_Select)(0x17));
                self->f1c = gs4(self->f1c, 16, (self->f1c << 8) >> 28);
                // f14/f3c are stored before the single merged +0x1C store, as in the ROM.
                self->f14 = 15;
                self->f3c &= 0x7f;
                self->f1c &= ~3u;
                self->f38.p = 0;
            }
            return;
        }
    }
    self->f70.s.lo--;
    if (self->f70.s.lo == 0) {
        self->f1c = gs4(self->f1c, 16, ((self->f1c << 8) >> 28) - 1);
        self->f1c = gs4(self->f1c, 20, (self->f1c << 12) >> 28);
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
void Actor_HitReact(Actor* self)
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
    u8 who;
    if (self->f14 == 2) {
        u8 hit = self->f41;
        if (hit & 0x80) {
            Actor* o = self->owner;
            self->f3d = 0xf0;
            int code = hit & 0x7f;
            // Both code trees are explicit gotos: a switch pivots at 8 and merges the
            // separate `< 0` / `== 0` tests the ROM keeps.
            if (o->phase == (self->flag0b & 0xf)) {
                // Our own owner hit us: codes 4/8/12/16/24 count, 16 also marks the owner.
                if (code > 12)
                    goto t1_high;
                if (code >= 12)
                    goto t1_hit;
                if (code > 4)
                    goto t1_eight;
                if (code < 0)
                    goto done;
                if (code == 0)
                    goto done;
                if (code == 4)
                    goto t1_hit;
                goto done;
            t1_eight:
                if (code == 8)
                    goto t1_hit;
                goto done;
            t1_high:
                if (code > 16)
                    goto t1_higher;
                if (code == 16)
                    goto t1_mark;
                goto done;
            t1_higher:
                if (code == 24)
                    goto t1_hit;
                goto done;
            t1_mark:
                ((u8*)(void*)En_dirtyByte)[o->phase * 0x94] = 6;
                ((u8*)(void*)En_slotA)[o->phase * 0x94] = 1;
            t1_hit:
                self->parent->f3d = 0x18;
                self->f3d = 0x18;
                {
                    s32 v = self->parent->f45 - self->owner->f44;
                    self->parent->f45 = v > 0 ? v : 0;
                }
                self->f1c = gs4(self->f1c, 16, (self->flag0b & 0xf) + 7);
                self->f1c = gs4(self->f1c, 20, (self->f1c << 12) >> 28);
                a5_sound(0x2d);
                goto done;
            }
            // Another owner hit us: codes 4/8/12/16 knock its fx back and spawn a spark;
            // code 0 only stuns the parent.
            if (code > 8)
                goto t2_high;
            if (code >= 8)
                goto t2_hit;
            if (code > 4)
                goto done;
            if (code < 0)
                goto done;
            if (code == 0)
                goto t2_stun;
            if (code == 4)
                goto t2_hit;
            goto done;
        t2_high:
            if (code > 12)
                goto t2_higher;
            if (code == 12)
                goto t2_hit;
            goto done;
        t2_higher:
            if (code != 16)
                goto done;
        t2_hit:
            if (self->parent->f14 == 0x10)
                goto done;
            {
                u32 off = o->phase * 0x94;
                Actor* fx = *(Actor**)(En_fxTable + off);
                if (fx->f3d == 0) {
                    s32 n = 4 - (((u32)((u8*)(void*)En_table + off)[0x3e] << 28) >> 30);
                    if (n <= 1)
                        n = 1;
                    ((void (*)(Actor*, s16))func_02025d9c)(fx, -n);
                }
            }
            self->owner->f3d = 0x18;
            if (self->parent->f14 != 0xe) {
                Actor* s = F_02076858(0x60, 0, 0);
                if (s != 0) {
                    s->f1b = 0x81;
                    s->f23 = 0x21;
                    s->f30.s.x = self->parent->f30.s.x;
                    s->f34.s.y = self->parent->f34.s.y + 1;
                    s->f1c = gs4(s->f1c, 16, ((self->parent->f1c << 8) >> 28) + 1);
                    s->f1c = gs4(s->f1c, 20, (s->f1c << 12) >> 28);
                    s->f1c = gs2(s->f1c, 14, ((Control*)&self->parent->f1c)->pair14);
                    s->f1c = gs2(s->f1c, 30, ((Control*)&self->parent->f1c)->pair30);
                    s->f1c = gs2(s->f1c, 6, ((Control*)&self->parent->f1c)->pair6);
                    s->f20 = self->parent->f20;
                    s->f17 = 0x78;
                }
            }
        t2_stun:
            if (self->parent->f14 != 0xe) {
                if (self->parent->f14 == 0x10)
                    goto done;
                self->parent->f17 = 0x78;
                self->parent->f14 = 0xe;
            }
            {
                Actor* fx = *(Actor**)(En_fxTable + self->owner->phase * 0x94);
                if (fx->f3d == 0) {
                    fx->f3d = 0x18;
                    ((void (*)(Actor*))L_0208ab50)(self->owner);
                }
            }
        }
    done:
        if (self->f3d == 0) {
            who = g_0212c504[0];
            F_0208da4c(g_0212c504);
            if (F_0208de54() == 0)
                who = *(u8*)F_02093b5c();
            // Both nibble updates sit in each arm; a shared second update adds a copy.
            if (who == self->f70.s.b73) {
                self->f1c = gs4(self->f1c, 16, (self->flag0b & 0xf) + 7);
                self->f1c = gs4(self->f1c, 20, (self->f1c << 12) >> 28);
            } else {
                self->f1c = gs4(self->f1c, 16, ((self->parent->f1c << 12) >> 28) + 1);
                self->f1c = gs4(self->f1c, 20, (self->f1c << 12) >> 28);
            }
        }
        if (self->parent->f45 == 0)
            func_02045ac0(self);
    } else {
        Actor* pp = self->parent;
        if (pp->f14 == 9) {
            // Parent is in state 9: re-arm as state 1 and step the phase when f18 runs out.
            self->f14 = 1;
            self->f3c &= 0x7f;
            self->f1c = (self->f1c & ~3u) | 1u;
            self->f50 = pp->f50;
            self->f1c = gs4(self->f1c, 16, (self->f17 & 0xf) + 7 + self->phase);
            if (((self->f1c << 12) >> 28) > 10)
                self->f1c = gs4(self->f1c, 16, ((self->f1c << 12) >> 28) - 4);
            if (self->f18-- == 0) {
                if (self->f74.b.lo != 0)
                    self->f18 = --self->f74.b.lo;
                else
                    self->f18 = 1;
                self->phase = (self->phase + 1) & 3;
            }
        } else {
            self->f14 = 2;
            self->f3c |= 0x80;
            who = g_0212c504[0];
            F_0208da4c(g_0212c504);
            if (F_0208de54() == 0)
                who = *(u8*)F_02093b5c();
            if (who == self->f70.s.b73) {
                self->f1c = gs4(self->f1c, 16, (self->flag0b & 0xf) + 7);
                self->f1c = gs4(self->f1c, 20, (self->f1c << 12) >> 28);
            } else {
                self->f1c = gs4(self->f1c, 16, ((self->parent->f1c << 12) >> 28) + 1);
                self->f1c = gs4(self->f1c, 20, (self->f1c << 12) >> 28);
            }
            self->cb = ((void**)(void*)data_020f2648)[self->f17];
        }
    }
    {
        Actor* p = self->parent;
        u32 y;
        self->f30.w = p->f30.w;
        y = p->f34.w;
        self->f34.w = y;
        if (p->flag29 & (1 << (self->f17 & 0xf)))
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
void Actor_Chase(Actor* self)
{
    struct Control {
        u32 : 6;
        u32 pair6 : 2;
        u32 : 6;
        u32 pair14 : 2;
        u32 count16 : 4;
        u32 : 10;
        u32 pair30 : 2;
    };
    if (self->parent->f14 == 6 || self->parent->f14 == 2) {
        if (self->f17 != 0) {
            self->parent->f30.w = self->f30.w;
            self->parent->f34.w = self->f34.w;
        }
        Ent_Free(self);
        return;
    }
    Obj_Commit(self);
    if (self->flag29 == 0) {
        s16 dx, dy;
        func_0204fd40(self);
        dx = self->f30.s.x - self->f74.xy.x;
        dy = self->f34.s.y - self->f74.xy.y;
        if (dx <= 3 && dx >= -3) {
            self->f30.s.x = self->f74.xy.x;
            self->f18 |= 1;
        }
        if (dy <= 3 && dy >= -3) {
            *(u16*)&self->f34.s.y = *(u16*)&self->f74.xy.y;
            self->f18 |= 2;
        }
        if (self->f18 == 3) {
            self->dir = 0xff;
            if (L_020856cc(self, 0x2000) == 0) {
                self->f28 = 1;
                if (self->f17 != 0) {
                    Actor* o = F_02076858(0x60, 0, 0);
                    if (o != 0) {
                        o->f1b = 0x81;
                        o->f23 = 0xd;
                        o->f30.s.x = self->f30.s.x;
                        o->f34.s.y = self->f34.s.y;
                        o->f1c = gs4(o->f1c, 16, ((Control*)&self->f1c)->count16 + 1);
                        o->f1c = gs2(o->f1c, 14, ((Control*)&self->f1c)->pair14);
                        o->f1c = gs2(o->f1c, 30, ((Control*)&self->f1c)->pair30);
                        o->f1c = gs2(o->f1c, 6, ((Control*)&self->f1c)->pair6);
                        o->f20 = self->f20;
                        o->f5e = o->f5e & ~3;
                    }
                    a5_sound(0xa7);
                }
                self->parent->f78.b.hi |= (u8)(1 << (self->flag0b & 0xf));
            }
        } else {
            self->dir = F_02086080(self->f30.s.x, self->f34.s.y, self->f74.xy.x, self->f74.xy.y);
            if (self->f10 == 0) self->f28 = 2;
            else L_020856cc(self, 0x1000);
        }
    } else if (self->flag29 & 0x80) {
        if (self->parent->f78.b.hi == 0) {
            self->f70.s.b72 = (self->f70.s.b72 + 1) & 7;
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
void Actor_SpawnChildren(Actor* self)
{
    struct Control {
        u32 : 6;
        u32 pair6 : 2;
    };
    // The four children live at +0x64/+0x74/+0x78/+0x7C; every field write re-reads the
    // parent's pointer, as the ROM does.
#define KID(f) ((Actor*)self->f.p)
#define SPAWN_KID(f, t)                                                              \
    self->f.p = func_0204bd80(0x2a);                                                 \
    if (self->f.p != 0) {                                                            \
        KID(f)->parent = self;                                                       \
        KID(f)->phase = 1;                                                           \
        KID(f)->f17 = t;                                                             \
        KID(f)->f74.b.lo = 0xf;                                                      \
        KID(f)->f18 = KID(f)->f74.b.lo;                                              \
        KID(f)->f1c = gs2(KID(f)->f1c, 6, ((Control*)&self->f1c)->pair6);            \
        KID(f)->f20 = self->f20;                                                     \
    }
    u8 r;
    u8 k;
    SPAWN_KID(f64, 0)
    SPAWN_KID(f74, 1)
    SPAWN_KID(f78, 2)
    SPAWN_KID(f7c, 3)
    r = Rand32() & 0xf;
    KID(f64)->flag0b = data_020d0d40[r][0] | 0x80;
    KID(f74)->flag0b = data_020d0d41[r][0] | 0x80;
    KID(f78)->flag0b = data_020d0d42[r][0] | 0x80;
    KID(f7c)->flag0b = data_020d0d43[r][0] | 0x80;
    r = Rand32() & 3;
    k = r + (g_0212c7c8[0] - 1) * 4;
    KID(f64)->f70.s.b73 = data_020d0d80[k][KID(f64)->flag0b & 0xf];
    KID(f74)->f70.s.b73 = data_020d0d80[k][KID(f74)->flag0b & 0xf];
    KID(f78)->f70.s.b73 = data_020d0d80[k][KID(f78)->flag0b & 0xf];
    KID(f7c)->f70.s.b73 = data_020d0d80[k][KID(f7c)->flag0b & 0xf];
    a5_sound(0xa3);
#undef SPAWN_KID
#undef KID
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
