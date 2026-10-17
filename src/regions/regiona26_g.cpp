// Band G of the screen-mode driver: 0x020300b4-0x020309c0.
//
// regiona26.h holds only the shared typedefs for this cluster; everything this band needs beyond
// those is declared locally below, under an a26g_/G7 prefix, so that no two bands of the cluster
// can collide on a name.  This band is the tail of the screen-mode driver: the small per-frame
// step handlers for one 0x7c-byte actor record.  Every one of them is a state/timer poke followed
// by a call into the 0x020845xx object helpers, so they all share the layout below.
#define EXTERN_C_DECL extern "C"

#include "regiona26.h"
#include "../region.h"

extern "C" u8 data_020d0798[];

extern "C" u8 data_020d07c4[];

extern "C" void func_0200db54(...);

extern "C" int Thumb_02084a7c(int, int);
extern "C" s8 data_020d07a0[];
extern "C" u32 data_020d0828[];
extern "C" u32 data_020d0840[];
extern "C" u8 data_020d0894[];
extern "C" u32 data_020d089c[];
extern "C" u8 data_020d08cc[];
extern "C" u32 data_020d08e4[];
extern "C" u32 data_020d08fc[];



// --- the record every function in this band is handed in r0 ---------------------------------
struct G7Obj {
    u8  pad00[0x0c];
    u32 w0c;      // +0x0c
    u32 w10;      // +0x10
    u8  state;    // +0x14
    u8  pad15[2];
    u8  timer;    // +0x17
    u8  pad18[4];
    u32 w1c;      // +0x1c  the +0x1C control word (COGen §2)
    u8  pad20[9];
    u8  f29;      // +0x29
    u8  f2a;      // +0x2a
    u8  f2b;      // +0x2b
    u8  pad2c[2];
    u8  f2e;      // +0x2e
    u8  pad2f[3];
    s16 f32;      // +0x32
    u8  pad34[8];
    u8  f3c;      // +0x3c
    u8  pad3d;
    u8  f3e;      // +0x3e
    u8  f3f;      // +0x3f
    u8  pad40;
    u8  f41;      // +0x41
    u8  f42;      // +0x42
    u8  pad43[2];
    u8  f45;      // +0x45
    u8  pad46[2];
    void* ptr48;  // +0x48  display-list block
    u8  pad4c[12];
    u32 w58;      // +0x58
    u8  pad5c[0x20];
    u8  f7c;      // +0x7c
};

// The 0x94-stride live-entity record at 0x0212CEB0.  Only the three fields the walker below reads
// are named; the rest of the stride is padding.
struct G7Rec {
    u8  pad00[0x26];
    u8  f26;      // +0x26
    u8  pad27;
    u32 ent;      // +0x28
    u8  pad2c[0x0a];
    u16 f36;      // +0x36
    u8  pad38[0x5c];
};

extern "C" G7Rec En_table[];
extern "C" u8 data_0212c7c8[];
extern "C" u16 data_0212c584[];

// --- callees --------------------------------------------------------------------------------
EXTERN_C_DECL u32  Ent_InheritDir(G7Obj* self, u32 v);       // 0x204fdf0
EXTERN_C_DECL u32  Layout_FindNext(void);                   // 0x2045eb4

// --- thumb callees ---
extern "C" void Obj_SetTile(G7Obj* self, u8 tile);
extern "C" void Obj_Commit(G7Obj* self);
extern "C" s32 Rand32(void);
extern "C" int L_020847c8(G7Obj* self);
extern "C" int L_020847a0(G7Obj* self);
extern "C" u32 L_02084ac8(G7Obj* self, u32 n);
extern "C" u32 L_02084f18(void);
extern "C" int L_020856cc(G7Obj* self, u32 n);
extern "C" int func_02086044(G7Obj* self, u32 n);
extern "C" void Ent_PlaySfx(u32 id);
extern "C" void L_02086200(G7Obj* self, u32 dir);
extern "C" void A6_Recompute(G7Obj* self);
extern "C" void F_02084700(G7Obj* self);
extern "C" void L_020849f4(G7Obj* self, void* table);

// --- data -----------------------------------------------------------------------------------

extern u8  a26g_tab_c7c8[];  // 0x0212C7C8  live-entity count byte
extern u8  a26g_rec_ceb0[];  // 0x0212CEB0  0x94-stride record array
extern u16 a26g_tab_c584[];  // 0x0212C584  per-record halfword flags

// rom: 0x020300b4 Tile_NudgeRow
extern "C" void func_020300b4(G7Obj* self, u32 arg)
{
    u8 v = self->f2a;
    if ((v & 0xe) == arg) {
        u8 b = self->f2b;
        if ((b & 0xf) != 0 && (v & 1) != (b >> 4)) {
            self->f2a = arg + (b >> 4);
            Obj_SetTile(self, self->f2a);
        }
    } else {
        self->f2a = arg + (v & 1);
        Obj_SetTile(self, self->f2a);
    }
}

// rom: 0x02030108 Ent_FindLive
extern "C" u32 func_02030108(void)
{
    s8 idx = (u32)Rand32() % data_0212c7c8[0];
    s8 step = (Rand32() & 1) ? 1 : -1;
    s8 i;
    for (i = 0; i < data_0212c7c8[0]; i++) {
        G7Rec* rec = &En_table[idx];
        if (!(data_0212c584[idx] & 0x1000) && rec->f26 == 0 && !(rec->f36 & 0xc80) && rec->ent != 0 && ((u8*)rec->ent)[0x45] != 0)
            return rec->ent;
        idx += step;
        if (idx == data_0212c7c8[0]) idx = 0;
        if (idx == -1) idx = data_0212c7c8[0];
    }
    return En_table[0].ent;
}
// rom: 0x020301f0 Tail_fn_02084a7c_020301f0
extern "C" int func_020301f0(G7Obj* self)
{
    return Thumb_02084a7c((int)self, (int)data_020d0828);
}

// rom: 0x02030204 Dispatch_14_02030204
extern "C" void func_02030204(G7Obj* self)
{
    ((void (**)(G7Obj*))data_020d0840)[self->state](self);
}

// rom: 0x02030220 Ent_StepPick
extern "C" void func_02030220(G7Obj* self)
{
    switch (self->f41 & 0x7f) {
    case 0:
        if (self->state == 3) self->timer = 1;
        break;
    case 1:
    case 2:
    case 3:
    case 0x16:
    case 0x18:
    case 0x19:
    case 0x1a:
        if (self->state < 6) {
            self->state = 6;
            self->w10 = 0x18000;
            self->w0c = 0xc0;
            self->f2b = self->f3e;
            self->f42 = 0;
            self->f3f = 0x2f;
            Obj_SetTile(self, 9);
        }
        break;
    }
    L_020849f4(self, data_020d0828);
}

// rom: 0x020302f8 Ent_ResetSmall
extern "C" void func_020302f8(G7Obj* self)
{
    s32 d;
    self->timer = self->state = 1;
    self->w1c = (self->w1c & ~3) | 1;
    self->f2e = 5;
    self->ptr48 = data_020d07c4;
    d = Rand32() & 0x18;
    self->f2b = d;
    self->f2a = d >> 3;
    Obj_SetTile(self, self->f2a);
}

// rom: 0x02030354 Ent_StepThrow
extern "C" void func_02030354(G7Obj* self)
{
    if (L_02084ac8(self, 0xc) & 0x80) {
        self->state = 2;
        self->timer = 0x1e;
        self->w58 = L_02084f18();
        self->f2b = Ent_InheritDir(self, self->w58);
        Obj_SetTile(self, 8);
    } else {
        if (--self->timer == 0) {
            self->timer = data_020d0798[Rand32() & 3];
            if (Rand32() & 0x1f) {
                self->f2b = Rand32() & 0x18;
            } else {
                self->f2b = (Ent_InheritDir(self, Layout_FindNext()) + 4) & 0x18;
            }
            if ((self->f2b >> 3) != self->f2a) {
                self->f2a = self->f2b >> 3;
                Obj_SetTile(self, self->f2a);
            }
        }
        if (L_020847a0(self) == 0) self->timer = 1;
    }
    Obj_Commit(self);
}

// rom: 0x02030444 Ent_StepWait
extern "C" void func_02030444(G7Obj* self)
{
    Obj_Commit(self);
    if (--self->timer != 0) return;
    self->state = 3;
    self->timer = 0x78;
    self->w0c = 0x1c0;
    Obj_SetTile(self, 8);
}

// rom: 0x0203048c Ent_StepSlide
extern "C" void func_0203048c(G7Obj* self)
{
    u8 t;
    if (L_020847c8(self) == 0) self->timer = 1;
    Obj_Commit(self);
    t = --self->timer;
    if (t != 0) {
        if ((t & 7) == 0) L_02086200(self, Ent_InheritDir(self, self->w58));
    } else {
        self->state = 4;
        self->timer = 0x10;
        Obj_SetTile(self, self->f2a + 4);
    }
}
// rom: 0x0203050c Tiny_38
extern "C" void func_0203050c(G7Obj* self)
{
    if (--self->timer != 0) return;
    self->state = 1;
    self->timer = 1;
    self->w0c = 0x80;
    Obj_SetTile(self, self->f2a);
}

// rom: 0x02030544 Tiny_24_02030544
extern "C" void func_02030544(G7Obj* self)
{
    if (L_020856cc(self, 0x1800) == 0) {
        self->state = 1;
        self->timer = 1;
    }
}

// rom: 0x02030568 Ent_StepFly
extern "C" void func_02030568(G7Obj* self)
{
    L_020847c8(self);
    switch (func_02086044(self, 0x1800)) {
    case 0:
        self->state = 7;
        self->timer = 0x96;
    case 1:
        Ent_PlaySfx(0x31);
        break;
    }
}

// rom: 0x020305b0 Ent_StepDrift
extern "C" void func_020305b0(G7Obj* self)
{
    u8 t = --self->timer;
    if (t != 0) {
        if (t < 0x3c && (t & 1)) self->f32 += data_020d07a0[(t >> 1) & 3];
    } else {
        self->state = 5;
        self->w10 = 0x10000;
        self->w0c = 0x80;
        self->f3f = 0x2e;
        Obj_SetTile(self, self->f2a);
        Ent_PlaySfx(0x31);
    }
}

// rom: 0x02030630 Tail_fn_02084700_02030630
extern "C" u16 data_0212c540[];
extern "C" void func_02030630(G7Obj* self)
{
    if (data_0212c540[1] > 1) F_02084700(self);
    ((void (**)(G7Obj*))data_020d089c)[self->state](self);
}

// rom: 0x0203066c Ent_EnterSmall
extern "C" void func_0203066c(G7Obj* self)
{
    self->state = 1;
    self->w1c = (self->w1c & ~3) | 1;
    self->f2e = 5;
    self->ptr48 = data_020d0894;
    Obj_SetTile(self, 0);
}

// rom: 0x020306a8 Ent_StepFlip
extern "C" void func_020306a8(G7Obj* self)
{
    u32 r = L_02084ac8(self, 0xa);
    if (r & 0x80) {
        self->state = 2;
        self->w0c = 0x40;
        self->f2b = r & 0x18;
        Obj_SetTile(self, 1);
        return;
    }
    if (self->f41 >= 1 && self->f41 <= 3) {
        self->state = 2;
        self->w0c = 0x40;
        self->f2b ^= 0x10;
        Obj_SetTile(self, 1);
    }
}

// rom: 0x02030728 Tiny_48_02030728
extern "C" void func_02030728(G7Obj* self)
{
    Obj_Commit(self);
    if (L_020847a0(self) != 0) {
        if ((s32)self->w0c < 0x110) self->w0c += 8;
        return;
    }
    self->state = 3;
    Obj_SetTile(self, 2);
}

// rom: 0x02030770 Ent_StepCommit
extern "C" void func_02030770(G7Obj* self)
{
    Obj_Commit(self);
    if (self->f29 & 0x80) self->state = 1;
}

// rom: 0x02030790 Tail_fn_02084a7c_02030790
extern "C" int func_02030790(G7Obj* self)
{
    return Thumb_02084a7c((int)self, (int)data_020d08e4);
}

// rom: 0x020307a4 Dispatch_14_020307a4
extern "C" void func_020307a4(G7Obj* self)
{
    ((void (**)(G7Obj*))data_020d08fc)[self->state](self);
}

// rom: 0x020307c0 Ent_ReDispatch
extern "C" void func_020307c0(G7Obj* self)
{
    if (self->f45 != 0 && self->f7c != self->f45) {
        self->state = 6;
        return;
    }
    L_020849f4(self, data_020d08e4);
}

// rom: 0x020307f0 Ent_EnterReplay
extern "C" void func_020307f0(G7Obj* self)
{
    self->w1c = (self->w1c & ~3) | 1;
    self->f2e = 2;
    self->ptr48 = data_020d08cc;
    Obj_SetTile(self, 0);
    self->state++;
    self->timer = (Rand32() + 0x1e) & 0x3c;
    self->f7c = self->f45;
}

// rom: 0x0203084c Tiny_58
extern "C" void func_0203084c(G7Obj* self)
{
    s32 d;
    Obj_Commit(self);
    if (--self->timer != 0) return;
    {
        u8 st = self->state;
        self->timer = 0x48;
        self->state = st + 1;
    }
    d = Rand32() & 0x18;
    self->f2b = d;
    Obj_SetTile(self, (d >> 3) + 1);
}

// rom: 0x020308a4 Tiny_8C
extern "C" void func_020308a4(G7Obj* self)
{
    if (--self->timer != 0) {
        if (self->f29 == 0) A6_Recompute(self);
        Obj_Commit(self);
        return;
    }
    if (Rand32() & 7) {
        self->state--;
        self->timer = (Rand32() + 0x1e) & 0x3c;
        Obj_SetTile(self, 0);
        return;
    }
    self->state++;
    Obj_SetTile(self, 5);
}

// rom: 0x02030930 Ent_StepExpire
extern "C" void func_02030930(G7Obj* self)
{
    Obj_Commit(self);
    if (self->f29 == 0) return;
    if (self->f29 == 1) {
        self->f3c &= 0x7f;
        return;
    }
    self->state++;
    self->timer = 0x78;
    self->w1c &= ~3;
}

// rom: 0x02030980 Ent_StepHold
extern "C" void func_02030980(G7Obj* self)
{
    if (--self->timer != 0) return;
    self->state++;
    self->w1c = (self->w1c & ~3) | 1;
    Obj_SetTile(self, 6);
}
