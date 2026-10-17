// Slice 11, chunk 6 -- the carved unit 0x02075E44-0x02076CD4: the tail of the 0x94-byte record's
// per-frame handler run, i.e. the states 0x0A-0x11 of the "chime" record, and the entity-spawn
// helpers that go with them (0x02076804-0x02076B50: F_02076858, Func_02076898, Ent_CommitDir,
// f2076904, ...).
//
// Every function sits in ROM order under its dsd symbol name (the descriptive name follows in its
// `// rom:` line), so the object links in place of its delinked twin.  ARM->Thumb call sites are
// the ROM's `blx` words (`dcd 0xFA......`): mwldarm does not turn `bl` into `blx` for Thumb
// targets defined by the dsd gap objects, so every function that calls Thumb code is an asm
// transcription.  Every handler is dispatched by the table at 0x020DC054 on the byte at +0x14.
//
// Every table address below was read out of this chunk's own literal pools:
//   0x02134954  u32 flag word, +0/+3/+4 are separate bytes      (0x02075E78, 0x02075EF0, 0x020760FC)
//   0x0212C574  u16[3] the frame the entity is placed in         (0x0207623C, 0x0207635C, 0x0207649C)
//   0x0212C7C8  u8 number of live slots, +0x0212C584 u16[] per-slot tile flags
//   0x0212CEB0  slot container: Rec* at +0x28, +0xBC, +0x150, +0x1E4 (stride 0x94)
//   0x0212CED8  Rec* parent per slot, 0x0212CEDC Rec* live record per slot (same stride)
//   0x021166F0  the state-handler table 0x02076B5C dispatches through
//
// Rec (src/regions/s11_rec.h) models a handful of these offsets as padding because no other
// path in the slice touches them; the ROM here accesses them wider or signed.  The typed
// accessors below alias the same bytes so every such widening is visible in one place.

#define EXTERN_C_DECL extern "C"

#include "s11_rec.h"
#include "../region.h"

// --- byte-offset views ----------------------------------------------------------------
static inline u16& F32(Rec* p) { return *(u16*)((u8*)p + 0x32); }  // tile x
static inline s16& F36(Rec* p) { return *(s16*)((u8*)p + 0x36); }  // tile y
static inline u16& F3A(Rec* p) { return *(u16*)((u8*)p + 0x3a); }  // tile z

extern "C" {

// --- callees and data used by the C bodies --------------------------------------------
void  func_0204fd40(Rec* rec);                         // 0x0204FD40
void  func_02021ec4(void* data, u32 flag);             // 0x02021EC4
void  Pad_SetBlend(u32 a, u32 b);                      // 0x0204625C
void  func_02050390(Rec* self, Rec* other, u32 a, u32 b); // 0x02050390
Rec*  F_02076858(u32 kind, u32 a, u32 b);              // 0x02076858  (third real arg; r3 is stale)
extern u8  data_020d70ec[];                            // 0x020D70EC
extern u32 data_02134914;
extern u32 data_02134954;                              // 0x02134954  chime flag word (LCF alias)                              // 0x02134914  (symbol-less .bss; LCF alias)
extern u8  data_0212c7c8;                              // 0x0212C7C8  live slot count (LCF alias)
extern u8  En_table[];                                 // 0x0212CEB0  slot container

// The slot container at 0x0212CEB0 holds one Rec* per 0x94-byte slot starting at +0x28.
#define SLOT(n) (*(Rec**)(En_table + 0x28 + 0x94 * (n)))

// --- referenced only from the asm bodies ----------------------------------------------
void func_02049f0c(u32 a);
extern const s8 data_020dc044[];
void func_02049eb8(void);
extern s16 g_win[3];                                   // window rectangle (x, y, 0)
extern void (*data_021166f0[])(Rec*);                  // Chime state handlers
void func_02082ee0(...);
u8* Func_0204bcc8(void);
u8* func_0204bd48(void);
void Ent_Free(Rec* p);
void Cls_020463f0(...);
void Win_Apply(...);
void func_020827a8(...);
void data_020dc054(...);
void func_0204c178(...);
extern void (*data_02116588[])(Rec*);
void L_0208ae78(Rec* rec);
extern u8 En_fxTable[];                                // 0x0212CED8 parent Rec* per slot, live Rec* at +4
extern u8 g_0212c504[];                                // 0x0212C504 local player slot
void L_0208ab14(Rec* p, Rec* parent, u32 a, u32 b);   // 0x0208AB14 (Thumb)
void func_02076cd4(Rec* p);
void Ent_RecalcBox(...);
void a5_sound(u32 id);
void Obj_Commit(Rec* p);                               // 0x02085980 (Thumb)
void Obj_SetTile(Rec* p, u32 tile);                    // 0x020859E0 (Thumb)
extern u8 g_0212c5ac[];                                // 0x0212C5AC
void Func_02085cf8(Rec* p);                            // 0x02085CF8 (Thumb)
void SDK_02085d34(Rec* p);                             // 0x02085D34 (Thumb)
void Func_020857c8(Rec* p);                            // 0x020857C8 (Thumb)
static inline u16& H16(Rec* p, u32 off) { return *(u16*)((u8*)p + off); }
static inline u8& B8(Rec* p, u32 off) { return *((u8*)p + off); }

// rom: 0x02075e44 func_02075e44 (Chime_ClampC)
void func_02075e44(Rec* p) {
    func_0204fd40(p);
    if (F36(p) > 0x118) return;
    F36(p) = 0x118;
    p->f14 = 10;
    p->f17 = 100;
}

// rom: 0x02075e78 Chime_Gate4
// The two byte constants are named locals assigned after the early returns, with propagation off
// they get their own registers (live across the flag RMW) like the ROM.
#pragma opt_propagation off
void func_02075e78(Rec* p)
{
    u8 step;
    u8 delay;

    if ((data_02134954 & 4) == 0)
        return;
    if (p->f17 != 0) {
        --p->f17;
        return;
    }
    step = 0xb;
    delay = 0x78;
    p->f1C.b.b14 = 1;
    p->f1C.b.b00 = 1;
    p->f14 = step;
    p->f17 = delay;
    data_02134954 = 8;
    a5_sound(0x20a);
    Pad_SetBlend(2, 4);
}
#pragma opt_propagation reset

// rom: 0x02075ef0 Chime_SpawnTail
struct C6Snd { u8 b0; u8 b1; u8 b2; u8 lo3 : 5; u8 hi3 : 3; u8 lo4 : 5; u8 hi4 : 3; };
extern C6Snd g_0217D384;
extern u16 g_kindflag_0212c584[];
void func_02075ef0(Rec* p)
{
    Rec* e;
    Obj_Commit(p);
    if (p->f17 != 0) {
        if (--p->f17 != 0) return;
        p->f15 = 0;
        func_02049f0c(0x1f4);
        g_0217D384.lo3 = 1;
        g_0217D384.lo4 = 7;
        e = F_02076858(0x68, 0, 0);
        if (e == 0) return;
        func_02050390(p, e, 0, -0x240000);
        return;
    }
    if (p->f15 == 0) {
        if ((g_0217D384.b0 & 0x7f) != 6) return;
        func_02049eb8();
        p->f15 = 1;
        return;
    }
    for (u8 i = 0; i < data_0212c7c8; i++) {
        if (g_kindflag_0212c584[i] & 0x1000) return;
    }
    e = F_02076858(0x69, 1, 0);
    if (e == 0) { p->f17 = 1; return; }
    func_02050390(p, e, 0, 0x300000);
    p->aux = e;
    Ent_Free(p->owner);
    a5_sound(0xb0);
    p->f14 = 0xc;
}

// rom: 0x02076044 Chime_AfterSpawn
void func_02076044(Rec* p)
{
    Obj_Commit(p);
    if (((u8*)p->aux)[0x45] != 0) return;
    p->f14 = 0xd;
    p->f17 = 8;
    a5_sound(0x21f);
    g_0212c5ac[7] = 0x16;
    Cls_020463f0(0x100);
}

// rom: 0x02076094 func_02076094 (Chime_Tail13)
void func_02076094(Rec* p) {
    u32 t = p->f17 - 1;
    p->f17 = (u8)t;
    if ((t & 0xff) == 5) {
        func_02021ec4(data_020d70ec, 1);
        data_02134914 = 0;
        return;
    }
    if (t & 0xff) return;
    p->f14 = 14;
    p->f17 = 124;
    Pad_SetBlend(2, 4);
}

// rom: 0x020760fc Chime_Settle
void func_020760fc(Rec* p)
{
    Obj_Commit(p);
    u32 t = p->f17 - 1;
    p->f17 = (u8)t;
    if (t & 0xff) return;
    p->f14 = 0xf;
    p->f17 = 0x5a;
    p->f0C = 0x400;
    p->f28.v.f2B = 0x10;
    *(u32*)REGW(0x02134954, 0x02134934, 0x02134a14) = 1;
}

// rom: 0x02076150 Chime_ClampY
void func_02076150(Rec* p)
{
    Obj_Commit(p);
    if (p->f17) { p->f17--; return; }
    func_0204fd40(p);
    if (F36(p) < 0x1f6) return;
    F36(p) = 0x1f8;
    p->f14 = 0x10;
    Obj_SetTile(p, 1);
    a5_sound(0x226);
}

// rom: 0x020761b4 Chime_ClampZ
void func_020761b4(Rec* p)
{
    Obj_Commit(p);
    p->f14 = 0x11;
    p->f17 = 0x78;
    Obj_SetTile(p, 2);
}

// rom: 0x20761e0 func_020761e0
void func_020761e0(Rec* p)
{
    Obj_Commit(p);
    u32 t = p->f17 - 1;
    p->f17 = (u8)t;
    if (t & 0xff) return;
    Pad_SetBlend(1, 8);
    func_02082ee0(9);
    func_020827a8(10);
}

// rom: 0x2076220 func_02076220
void func_02076220(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_020dc054)[((unsigned char*)self)[20]](self); }

// rom: 0x0207623c Chime_SpawnFrame0
void func_0207623c(Rec* p)
{
    struct W { u32 : 8; u32 b8 : 2; u32 : 22; };
    Rec* c = F_02076858(0x69, 2, 0);
    if (!c) return;
    c->owner = p;
    Ent_RecalcBox(p, c);
    p->f14 = 1;
    p->f17 = 8;
    p->f1C.b.b00 = 1;
    B8(p, 0x45) = 0xff;
    Obj_SetTile(p, 0);
    Func_02085cf8(p);
    ((W*)&p->f1C)->b8 |= 2;
    H16(p, 0x7c) = 0x100;
    H16(p, 0x7e) = 0x100;
    g_win[0] = 0x100;
    g_win[1] = 0x100;
    g_win[2] = 0;
    Win_Apply(g_win, p);
}

// rom: 0x020762f4 Chime_SpawnFrame1
void func_020762f4(Rec* p)
{
    Obj_Commit(p);
    u32 t = p->f17 - 1;
    p->f17 = (u8)t;
    if (t & 0xff) return;
    p->f14 = 2;
    p->f17 = 0xf0;
    *(u16*)((u8*)p + 0x78) = 0x78;
    Rec* c = F_02076858(0x69, 3, 0);
    if (!c) return;
    c->f17 = p->f17;
    c->owner = p;
    Ent_RecalcBox(p, c);
}

// rom: 0x0207635c Chime_SlideFrame
void func_0207635c(Rec* p)
{
    if (p->f17 != 0) {
        if (--p->f17 == 0) {
            a5_sound(0xb1);
            a5_sound(0x81);
        }
        if (p->f17 & 1)
            F36(p) += data_020dc044[(p->f17 >> 1) & 1];
        if ((p->f17 & 0xf) == 0)
            H16(p, 0x7e)--;
        g_win[0] = H16(p, 0x7c);
        g_win[1] = H16(p, 0x7e);
        g_win[2] = 0;
        Win_Apply(g_win, p);
        return;
    }
    H16(p, 0x78)--;
    if (H16(p, 0x78) != 0) {
        if (H16(p, 0x78) < 0x1e)
            p->f1C.raw = (p->f1C.raw & ~3u) | ((p->f1C.b.b00 ^ 1) & 3);
        *(s32*)((u8*)p + 0x34) -= 0x1999;
        H16(p, 0x7e)--;
        H16(p, 0x7c) += 8;
        g_win[0] = H16(p, 0x7c);
        g_win[1] = H16(p, 0x7e);
        g_win[2] = 0;
        Win_Apply(g_win, p);
    } else {
        SDK_02085d34(p);
        Ent_Free(p);
    }
}

// rom: 0x0207649c Chime_TrackParent
void func_0207649c(Rec* p)
{
    if (p->f14 == 0) {
        p->f14 = 1;
        p->f1C.b.b00 = 1;
        Obj_SetTile(p, 1);
        Func_02085cf8(p);
    }
    if (B8(p->owner, 0x45)) {
        func_02050390(p->owner, p, 0, 1);
        g_win[0] = H16(p->owner, 0x7c);
        g_win[1] = 0x100;
        g_win[2] = 0;
        Win_Apply(g_win, p);
        return;
    }
    SDK_02085d34(p);
    Ent_Free(p);
}

// rom: 0x02076538 Chime_Pulse
void func_02076538(Rec* p)
{
    if (p->f14 == 0) {
        p->f14 = 1;
        p->f1C.b.b00 = 1;
        p->f1C.b.b14 = 2;
        p->f1C.b.b30 = 2;
        p->f5E = (p->f5E & ~3) | 1;
        Obj_SetTile(p, 2);
    }
    Obj_Commit(p);
    u32 t = p->f17 - 1;
    p->f17 = t;
    t &= 0xff;
    if (t == 0) { Ent_Free(p); return; }
    if (t < 0xf) p->f1C.b.b00 ^= 1;
}

// rom: 0x020765e0 Chime_Idle
void func_020765e0(Rec* p)
{
    if (p->f14 == 0) {
        p->f14 = 1;
        p->f1C.b.b00 = 1;
        Obj_SetTile(p, 3);
    }
    Obj_Commit(p);
}

// rom: 0x02076620 func_02076620 (Chime_LayOut)
void func_02076620(void) {
    switch (data_0212c7c8) {
    case 1:
        F32(SLOT(0)) = 0x1f8; F36(SLOT(0)) = 0x1c8; F3A(SLOT(0)) = 0;
        SLOT(0)->f28.v.f2A = 0;
        break;
    case 2:
        F32(SLOT(0)) = 0x1e6; F36(SLOT(0)) = 0x1c8; F3A(SLOT(0)) = 0;
        SLOT(0)->f28.v.f2A = 0;
        F32(SLOT(1)) = 0x20a; F36(SLOT(1)) = 0x1c8; F3A(SLOT(1)) = 0;
        SLOT(1)->f28.v.f2A = 0;
        break;
    case 3:
        F32(SLOT(0)) = 0x1d4; F36(SLOT(0)) = 0x1c8; F3A(SLOT(0)) = 0;
        SLOT(0)->f28.v.f2A = 0;
        F32(SLOT(1)) = 0x1f8; F36(SLOT(1)) = 0x1c8; F3A(SLOT(1)) = 0;
        SLOT(1)->f28.v.f2A = 0;
        F32(SLOT(2)) = 0x21c; F36(SLOT(2)) = 0x1c8; F3A(SLOT(2)) = 0;
        SLOT(2)->f28.v.f2A = 0;
        break;
    case 4:
        F32(SLOT(0)) = 0x1c2; F36(SLOT(0)) = 0x1c8; F3A(SLOT(0)) = 0;
        SLOT(0)->f28.v.f2A = 0;
        F32(SLOT(1)) = 0x1e6; F36(SLOT(1)) = 0x1c8; F3A(SLOT(1)) = 0;
        SLOT(1)->f28.v.f2A = 0;
        F32(SLOT(2)) = 0x20a; F36(SLOT(2)) = 0x1c8; F3A(SLOT(2)) = 0;
        SLOT(2)->f28.v.f2A = 0;
        F32(SLOT(3)) = 0x22e; F36(SLOT(3)) = 0x1c8; F3A(SLOT(3)) = 0;
        SLOT(3)->f28.v.f2A = 0;
        break;
    }
}

// rom: 0x2076804 f2076804
// 5-byte spawn script entries {kind, a, b, x, y}, terminated by kind 0.
struct SpawnEnt { u8 k, a, b, x, y; };
u32 f2076804(SpawnEnt* e)
{
    if (e->k) {
        u8 k;
        do {
            Rec* r = F_02076858(e->k, e->a, e->b);
            if (r == 0) return 0;
            u8 x = e->x, y = e->y;
            k = (++e)->k;
            r->f32 = x;
            r->f36 = y;
        } while (k);
    }
    return 1;
}

// rom: 0x2076858 F_02076858
Rec* F_02076858(u32 kind, u32 a, u32 b)
{
    u8* r = Func_0204bcc8();
    if (r) {
        r[8] = 6;
        r[9] = kind;
        r[10] = a;
        r[11] = b;
        func_0204c178(6, r);
    }
    return (Rec*)r;
}

// rom: 0x2076898 Func_02076898
Rec* Func_02076898(u32 kind, u32 a, u32 b)
{
    u8* r = func_0204bd48();
    if (r) {
        r[8] = 6;
        r[9] = kind;
        r[10] = a;
        r[11] = b;
        func_0204c178(6, r);
    }
    return (Rec*)r;
}

// rom: 0x20768d8 Ent_CommitDir
void Ent_CommitDir(Rec* p)
{
    Rec* c = F_02076858(0xf, 2, 0);
    if (c)
        Ent_RecalcBox(p, c);
}

// rom: 0x2076904 f2076904
void f2076904(Rec* p)
{
    Rec* c = F_02076858(0xf, 0x11, 0);
    if (c)
        Ent_RecalcBox(p, c);
}

// rom: 0x2076930 func_02076930
void func_02076930(Rec* p)
{
    Rec* c = F_02076858(0xf, 6, 0);
    if (c)
        Ent_RecalcBox(p, c);
}

// rom: 0x207695c func_0207695c
void func_0207695c(Rec* p)
{
    Rec* c = F_02076858(0xf, 0xb, 0);
    if (c)
        Ent_RecalcBox(p, c);
}

// rom: 0x02076988 func_02076988 (Chime_PairAt)
void func_02076988(Rec* p, s32 x, s32 y) {
    Rec* c = F_02076858(15, 24, 32);
    if (c == 0) return;
    func_02050390(p, c, ((s16)x) << 16, ((s16)y) << 16);
}

// rom: 0x20769d4 func_020769d4
Rec* func_020769d4(Rec* p, u8 id)
{
    Rec* c = F_02076858(0, 0, 0);
    if (c) {
        *(u32*)((u8*)c + 0x30) = *(u32*)((u8*)p + 0x30);
        *(u32*)((u8*)c + 0x34) = *(u32*)((u8*)p + 0x34);
        c->id = id;
        c->f50 = p->f50;
        L_0208ae78(c);
    }
    return c;
}

// rom: 0x2076a20 func_02076a20
Rec* func_02076a20(Rec* p, u32 a, u32 b)
{
    Rec* c = F_02076858(0xf, a, b);
    if (c) {
        Ent_RecalcBox(p, c);
        c->owner = p;
    }
    return c;
}

// rom: 0x02076a50 Chime_CloneFlags
Rec* func_02076a50(Rec* s, u32 a, u32 b, u8 tag)
{
    struct CF {
        u32 : 6;
        u32 b6 : 2;
        u32 : 6;
        u32 b14 : 2;
        u32 b16 : 4;
        u32 b20 : 4;
        u32 : 6;
        u32 b30 : 2;
    };
    Rec* c = F_02076858(0x60, a, b);
    if (!c)
        return 0;
    Ent_RecalcBox(s, c);
    c->f17 = tag;
    c->f1B = s->f1B;
    ((CF*)&c->f1C)->b20 = ((CF*)&s->f1C)->b16;
    ((CF*)&c->f1C)->b16 = ((CF*)&c->f1C)->b20;
    ((CF*)&c->f1C)->b14 = ((CF*)&s->f1C)->b14;
    ((CF*)&c->f1C)->b30 = ((CF*)&s->f1C)->b30;
    ((CF*)&c->f1C)->b6 = ((CF*)&s->f1C)->b6;
    c->f20 = s->f20;
    c->f5E = c->f5E & ~3u;
    return c;
}

// rom: 0x2076b24 func_02076b24
void func_02076b24(Rec* p)
{
    data_02116588[((u8*)p)[9]](p);
    p->f41 &= 0x7f;
}

// rom: 0x2076b50 func_02076b50
void func_02076b50(Rec* p)
{
    Ent_Free(p);
}

// rom: 0x02076b5c Chime_Run
void func_02076b5c(Rec* p)
{
    if (p->f14 != 0) {
        if (*(u8*)REGW(0x0212c4b8, 0x0212c498, 0x0212c578) == 0) {
            if (B8(p, 0x65)) B8(p, 0x65)--;
            data_021166f0[p->f14](p);
            if (p->f3D) {
                if ((s8)p->f3D > 0) p->f3D--;
                else p->f3D++;
            }
        }
    } else {
        data_021166f0[p->f14](p);
    }
    Func_020857c8(p);
}

// rom: 0x02076bf0 Chime_LinkToSlot
struct C6F1C { u32 b00:2; u32 b02:4; u32 b06:2; u32 b08:8; u32 n16:4; u32 n20:4; u32 b24:8; };
void func_02076bf0(Rec* p)
{
    Rec* parent = *(Rec**)(En_fxTable + p->id * 0x94);
    *(Rec**)(En_fxTable + 4 + p->id * 0x94) = p;
    p->f14++;
    p->f1C.b.b00 = 1;
    if (g_0212c504[0] == p->id) p->f1C.raw |= 0x1000000;
    ((C6F1C*)&p->f1C)->n16 = 3;
    p->f1B = 0x10;
    p->f40 = 1;
    B8(p, 0x44) = 0;
    B8(p, 0x46) = 0xc;
    p->f3F = 0x12;
    L_0208ab14(p, parent, 0x12, 0xc);
    p->f20 = parent->f20;
    ((C6F1C*)&p->f1C)->b06 = ((C6F1C*)&parent->f1C)->b06;
    p->f28.v.f2A = parent->f28.v.f2A & 0xe;
    func_02076cd4(p);
}

}
