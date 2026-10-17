 #include "../region.h"

extern "C" void data_020db588(...);

extern "C" void data_020db580(...);

extern "C" void data_020db4f0(...);
extern "C" void func_02076a20(...);

extern "C" void data_020db4f8(...);
extern "C" void data_02116458(...);
extern "C" void func_0204fd40(...);

extern "C" const short g_dirS8[];
extern "C" unsigned char En_fxTable[];
extern "C" void Obj_Commit(...);

extern "C" const unsigned short data_020db0dc[];
extern "C" unsigned int func_02086044(...);
extern "C" void L_0208ab14(...);
extern "C" unsigned short g_entTick;
extern "C" unsigned char data_0212cecb[];

extern "C" unsigned int MapTileAt2(...);
extern "C" void Obj_SetTile(...);
extern "C" void Ent_Free(...);
extern "C" void Ent_PlaySfx(...);
// Slice 11, part 1 -- 0x0206ffbc-0x02070718: the "Chime" per-player record entry/scan cluster.
//
// A 0x94-byte record (src/regions/s11_rec.h has the fully annotated version of the same
// object; this file keeps a local copy because the two halves of the slice were written
// before the header existed).  The functions here are the enter/tick pair a record of this
// kind runs, plus the two pair-transfer helpers:
//
//   Chime_ScanCells  walks 8 neighbour cells from +0x7C looking for the tile id the record's
//                    table row names, and parks the hit at +0x7E (0xFFFF if none).
//   Chime_EnterP     sets the step counter, samples a per-player row into +0x7C/+0x7D.
//   Chime_TickP      counts the step down, re-samples the animation row, and fires the
//                    out-of-range callback.
//   Chime_EnterQ     the second enter flavour: sets the 2-bit state group at +0x1C and a
//                    tile triple at +0x32/+0x36/+0x3A.
//   Chime_PairPull   refreshes the partner record, then copies its facing across.
//   Chime_PairPush   refreshes and post-fixes this record, then flips a 3-bit group at +0x1C.
//
// Every table address below was read out of this cluster's own literal pools.

#define EXTERN_C_DECL extern "C"

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef short          s16;
typedef unsigned int   u32;
typedef int            s32;

extern "C" u8 data_020db4e0[];
extern "C" u16 data_020db4da[];
extern "C" u8* const data_020db510[];

extern "C" {
u32  fn_02083ca8(u16 cell, u16 page);   // 0x02083CA8  Thumb: tile id at a cell/page
void fn_0204be88(void* rec);            // 0x0204BE88  step-out callback
void fn_02076858(u32 kind, u32 a, u32 b, u32 c); // 0x02076858 allocate a record of `kind`
void fn_0208ab14(void* rec);            // 0x0208AB14  Thumb: refresh one player record
void fn_02085980(void* rec);            // 0x02085980  Thumb: per-frame fixup
void fn_020859e0(void* rec);            // 0x020859E0  Thumb: post-enter fixup, 1-arg form
void fn_020859e0a(void* rec, u32 arg);     // 0x020859E0  same callee, 2-arg call sites
}

extern u8   g_021348d8[];  // 0x021348D8  byte: which player's row is live
extern s16  g_020cf91c[];  // 0x020CF91C  s16[4]: cell step per (id & 3)
extern u16  g_020db0dc[];  // 0x020DB0DC  u16[]: target tile id per cell-step index
extern u16  g_020db4da[];  // 0x020DB4DA  u16[]: byte value per player row
extern u8   g_020db4e0[];  // 0x020DB4E0  u8[]:  row index -> player row
extern u8*  g_020db510[];  // 0x020DB510  s8 row tables, indexed by (id - 1)
extern u8   g_0212ced8_base[]; // 0x0212CED8  the four player records, stride 0x94
extern u8   g_0212cecb_base[]; // 0x0212CECB  per-player flag bytes, stride 0x94
extern u16  g_0212c5bc;    // 0x0212C5BC  u16 mode mask

// +0x7C: the cell the scan starts from, read as a u16 there and as two separate bytes
// (+0x7C cell, +0x7D animation row) by the enter/tick paths.
union F7C {
    struct { u8 cell; u8 row; } b;
    u16 w;
};

// +0x1C: the flag word.  Some paths write it as 2-bit groups and some as a raw mask, so
// both views are declared; mwcc's read/modify/write of a 2-bit field is the ROM's bic/orr.
union FL {
    u32 raw;
    struct {
        u32 b00:2;  u32 b02:1;  u32 b03:11;
        u32 b14:2;  u32 b16:2;  u32 b18:2;  u32 b20:2;  u32 b22:2;
        u32 b24:2;  u32 b26:2;  u32 b28:2;  u32 b30:2;
    } b;
};

struct Rec {
    u8  pad00[10];
    u8  id;          // +0x0A  player slot 0..3
    u8  f0B;         // +0x0B  non-zero = the second half of a pair
    u8  pad0C[8];
    u8  f14;         // +0x14  step counter
    u8  f15;         // +0x15
    u8  f16;         // +0x16
    u8  f17;         // +0x17  countdown to the next re-sample
    u8  f18;         // +0x18  samples taken
    u8  f19;         // +0x19
    u8  f1A;         // +0x1A  0x80 = paired
    u8  f1B;         // +0x1B  palette slot
    FL  f1C;
    u8  f20;         // +0x20
    u8  f21;         // +0x21
    u8  pad22[1];
    u8  f23;         // +0x23
    u8  f24;         // +0x24
    u8  pad25[2];
    u8  f27;         // +0x27
    u8  pad28[1];
    u8  f29;         // +0x29
    u8  f2A;         // +0x2A  facing 0..7
    u8  f2B;         // +0x2B  palette slot
    u8  pad2C[2];
    u8  f2E;         // +0x2E
    u8     pad2F[3]; // +0x2F
    u16 f32;         // +0x32  tile triple, 4-byte stride
    u8  pad34[2];
    u16 f36;         // +0x36
    u8  pad38[2];
    u16 f3A;         // +0x3A
    u8  pad3C[20];
    u16 f50;         // +0x50  gfx page id
    u8  pad52[42];
    F7C f7C;
    u16 f7E;         // +0x7E  the cell the scan landed on
};

struct Ctl1c {
    u32 lo : 2; u32 r2 : 4; u32 b6 : 2; u32 r8 : 8;
    u32 pal0 : 4; u32 r20 : 10; u32 hi : 2;
};
struct Byte5E { u8 lo : 2; u8 rest : 6; };
#define CTL(e) ((Ctl1c*)((e) + 0x1c))
// forward declarations for asm bodies that call ahead
extern "C" void func_020702c8(unsigned char* e);

// rom: 0x0206ffbc Chime_ScanCells
void Chime_ScanCells(Rec* p)
{
    s16 step;
    u16 target;
    u16 cell;
    u16 i;
    p->f7E = 0xffff;
    step = g_dirS8[p->id & 3];
    target = data_020db0dc[((p->id + 2) & 3) + (p->id & 0xc)];
    cell = p->f7C.w + step;
    for (i = 0; i < 8; i++, cell += step) {
        if (target == ((u32 (*)(u16, u16))MapTileAt2)(cell, p->f50)) {
            p->f7E = cell;
            return;
        }
    }
}
// rom: 0x0207005c func_0207005c
extern "C" void func_0207005c(Rec* p)
{
    typedef void (*Handler)(Rec*);
    if (p->id == 0)
        ((Handler*)data_020db4f0)[p->f14](p);
    else
        ((Handler*)data_020db4f8)[p->f14](p);
}

// rom: 0x02070098 Chime_EnterP
asm void Chime_EnterP(Rec* p)
{
 mov r2, #0x3c
 mov r3, #1
 strb r2, [r0, #0x17]
 ldr r1, =REGW(0x21348d8, 0x21348b8, 0x2134998)
 strb r3, [r0, #0x14]
 ldrb r3, [r1]
 ldr r2, =data_020db4e0
 ldr r1, =data_020db4da
 ldrb r3, [r2, r3]
 mov r2, r3, lsl #1
 ldrh r1, [r1, r2]
 strb r3, [r0, #0x7d]
 strb r1, [r0, #0x7c]
 bx lr
}

// rom: 0x020700dc Chime_TickP
void Chime_TickP(Rec* p) {
    u8 row;
    if (--p->f17) {
        return;
    }
    p->f17 = 0x10;
    row = (u8)(p->f7C.b.row + 1);
    fn_02076858(0x50, row, p->f18, 0x10);
    p->f18 = (u8)(p->f18 + 1);
    if (p->f7C.b.cell > p->f18) {
        return;
    }
    fn_0204be88(p);
}

// rom: 0x02070140 Chime_EnterQ
void Chime_EnterQ(Rec* p)
{
    p->f14 = 1;
    p->f1C.b.b00 = 2;
    p->f32 = data_020db510[p->id - 1][p->f0B];
    p->f36 = 0x28;
    *(s16*)&p->f3A = -0x40;
    ((void (*)(Rec*, int))Obj_SetTile)(p, p->f0B);
}

// rom: 0x02070194 func_02070194
extern "C" void func_02070194(u8* p)
{
    if (func_02086044(p, 0x1600) == 0)
        p[0x14] = 2;
}

// rom: 0x020701b4 func_020701b4
extern "C" void func_020701b4(void)
{ }

// rom: 0x020701b8 func_020701b8
extern "C" void func_020701b8(void* self)
{ typedef void (*StateHandler)(void*); ((StateHandler*)data_02116458)[((unsigned char*)self)[20]](self); }

// rom: 0x020701d4 func_020701d4
extern "C" void func_020701d4(u8* e)
{
    u8* src = *(u8**)(En_fxTable + e[0x0a] * 0x94);
    ((Byte5E*)(e + 0x5e))->lo = 3;
    CTL(e)->hi = CTL(src)->hi;
    e[0x14]++;
    e[0x2a] = src[0x2a] >> 1;
    e[0x2b] = ((e[0x2a] + 1) & 3) << 3;
    e[0x18] = 6;
    *(s16*)(e + 0x64) = 0;
    *(s16*)(e + 0x6a) = 0;
    *(s32*)(e + 0x0c) = 0x140;
    e[0x20] = 0x3c;
    CTL(e)->b6 = 3;
    CTL(e)->pal0 = 6;
    e[0x1b] = 0x2a;
    Obj_SetTile(e, 7);
    if (e[0x0b] != 0) {
        e[0x17] = 0x46;
        return;
    }
    CTL(e)->lo = 1;
    e[0x17] = 0x28;
    func_020702c8(e);
}

// rom: 0x020702c8 func_020702c8
extern "C" u8 data_0212ceb4[];
extern "C" u8 data_0212ced1[];
extern "C" void func_020702c8(unsigned char* e)
{
    int off = e[0x0a] * 0x94;
    u8* src = *(u8**)(En_fxTable + off);
    const s8* tbl;
    u8 v;
    if (data_0212ceb4[off] == 0) {
        Ent_Free(e);
        return;
    }
    *(s16*)(e + 0x3a) = *(s16*)(src + 0x3a);
    if (e[0x0b] != 0) {
        u8* cnt = data_0212ced1;
        if (cnt[off] >= 0x14) {
            CTL(e)->lo = 1;
            tbl = (const s8*)data_020db588;
            v = cnt[off];
        } else {
            if (cnt[off] != 0) {
                CTL(e)->lo = 0;
                return;
            }
            Ent_Free(e);
            return;
        }
    } else {
        v = data_0212cecb[off];
        if (v & 1) {
            tbl = (const s8*)data_020db580;
        } else {
            Ent_Free(e);
            return;
        }
    }
    if (v == 0)
        goto free_;
    Obj_Commit(e);
    if (e[0x17] != 0) {
        e[0x17]--;
        if (e[0x0b] != 0)
            *(s16*)(e + 0x64) = (0x46 - e[0x17]) * 10 / 70;
        else if ((e[0x17] & 3) == 0)
            (*(u16*)(e + 0x64))++;
    } else {
        u8* o;
        if (e[0x0b] != 0)
            *(s16*)(e + 0x64) = 10;
        if (*(u16*)(e + 0x6a) != 0) {
            if ((g_entTick & 0x1f) == 0) {
                o = ((u8* (*)(u8*, int, int))func_02076a20)(e, 7, 0);
                if (o != 0)
                    *(u16*)(o + 0x50) = *(u16*)(e + 0x50);
            }
        } else {
            Ent_PlaySfx(0x1b);
            o = ((u8* (*)(u8*, int, int))func_02076a20)(e, 0x12, 0);
            if (o != 0)
                *(u16*)(o + 0x50) = *(u16*)(e + 0x50);
            (*(u16*)(e + 0x6a))++;
        }
    }
    ((FL*)(e + 0x1c))->b.b14 = ((FL*)(src + 0x1c))->b.b14;
    {
        *(s16*)(e + 0x32) = *(s16*)(src + 0x32) + tbl[e[0x2a] * 2];
        *(s16*)(e + 0x36) = *(s16*)(src + 0x36) + tbl[e[0x2a] * 2 + 1];
        *(u16*)(e + 0x50) = *(u16*)(src + 0x50);
        switch (e[0x2a]) {
        case 0:
            *(s16*)(e + 0x36) = *(s16*)(e + 0x36) - *(s16*)(e + 0x64);
            break;
        case 1:
            *(s16*)(e + 0x32) = *(s16*)(e + 0x32) + *(s16*)(e + 0x64);
            break;
        case 2:
            *(s16*)(e + 0x36) = *(s16*)(e + 0x36) + *(s16*)(e + 0x64);
            break;
        case 3:
            *(s16*)(e + 0x32) = *(s16*)(e + 0x32) - *(s16*)(e + 0x64);
            break;
        }
    }
    if (e[0x18]-- == 0) {
        e[0x18] = 6;
        e[0x2b] ^= 0x10;
    }
    func_0204fd40(e);
    if (e[0x0b] == 0 && (data_0212cecb[e[0x0a] * 0x94] & 0x40))
        e[0x14]++;
    return;
free_:
    Ent_Free(e);
}

// rom: 0x02070598 Chime_PairPull
void Chime_PairPull(Rec* p)
{
    u8* e = (u8*)p;
    u8* src = *(u8**)(En_fxTable + p->id * 0x94);
    CTL(e)->lo = 1;
    p->f14++;
    L_0208ab14(p, src);
    p->f2A = src[0x2a];
    p->f1B = 0x7f;
    p->f20 = 0;
    CTL(e)->b6 = 3;
    CTL(e)->pal0 = 1;
    if (data_0212cecb[p->id * 0x94] & 0x10)
        Obj_SetTile(p, (u8)((p->f2A >> 1) + 4));
    else
        Obj_SetTile(p, (u8)(p->f2A >> 1));
}

// rom: 0x02070658 Chime_PairPush
void Chime_PairPush(Rec* p)
{
    u8* e = (u8*)p;
    L_0208ab14(p, *(u8**)(En_fxTable + p->id * 0x94));
    Obj_Commit(p);
    if (data_0212cecb[p->id * 0x94] != 0) {
        if (g_entTick & 3)
            return;
        CTL(e)->pal0 ^= 7;
        return;
    }
    if (p->f29 & 0x80) {
        p->f14++;
        Obj_SetTile(p, (u8)((p->f2A >> 1) + 8));
        return;
    }
    Ent_Free(p);
}
