// Cluster 0x02022110-0x02023cc0 — the pooled-object text / layout subsystem.
//
// The engine keeps every drawable in 0x80-byte slots handed out by 0x0204BCC8 and linked onto
// per-type intrusive lists by 0x0204C178.  This cluster is the *authoring* side of that pool: it
// decodes a packed descriptor word, resolves which glyph the descriptor points at, finds (or
// creates) the 24-byte pool record that owns that glyph, and pushes a freshly allocated child
// object into every record that claims it.  The last six functions service the request rings
// those writers fill, and the last two walk a deferred-upload chain.
//
// Descriptor word (the u32 at Desc+0), as read by the two big scanners:
//   bits 0..11   glyph slot inside the canvas block
//   bits 14..15  which canvas block 0x02056F30 hands back
//   bits 16..18  a 3-bit lane selector; >>1 picks one of four scan flavours
// The "class" helpers at 0x02083D00/0x02083E54/0x02083E68 map a character code to a glyph index
// in a font page; every scan flavour is a different pattern match for one special glyph.
//
// Every function is defined under its dsd/arm9/symbols.txt name with C linkage, in ROM order, so
// the object can replace the delinked one.  MapTileAt2 and the .L_02083D00/.L_02083E54/.L_02083E68
// class helpers are Thumb code reached through plain `bl`; tools/arm9_interworking.py turns those
// into the `blx` the ROM has.
#define EXTERN_C_DECL extern "C"

#include "regiona20.h"
#include "../region.h"
#include "ent_pool.h"

// Callees of the transcribed bodies, under their dsd symbol names.
extern "C" void func_0202203c(...);
extern "C" void func_020220c0(...);
extern "C" void Msg_Detach(...);
extern "C" void Ent_HitTestXY(...);
extern "C" void Func_0204bcc8(...);
extern "C" void F_02076858(...);
extern "C" void func_0204c178(...);
extern "C" void Ent_RecalcBox(...);
extern "C" void Func_02056f30(...);
extern "C" void func_02023d14(...);
extern "C" void func_0204d3ac(...);

// Every function of the cluster, with C linkage under its dsd symbol name.
EXTERN_C_DECL void Scan_GlyphLane(Desc* d);
EXTERN_C_DECL void Scan_ShiftJisLane(Desc* d);
EXTERN_C_DECL void Pool_Reset(void);
EXTERN_C_DECL s32  Update_Cell(Obj* o, Obj* p);
EXTERN_C_DECL s32  Request_Cell(Obj* o, Obj* p);
EXTERN_C_DECL void Layout_Expand(u16* dst, u8* tab);
EXTERN_C_DECL void Layout_EmitFrames(void);
EXTERN_C_DECL void Ring_Update(void);
EXTERN_C_DECL u32  Chain_Glyph(Chain* c);
EXTERN_C_DECL void Chain_Upload(Chain* c);

// Callees of the C bodies, under their dsd symbol names.
EXTERN_C_DECL void* _ZN11GameContext7getDataEj(void* self, int n);  // 0x0208DDCC GameContext::getData
EXTERN_C_DECL void  a5_2029c60(void* self, int a, int b);           // 0x02029C60
EXTERN_C_DECL void  MIi_CpuCopyFast(void* dst, const void* src, u32 n);  // 0x02015B5C

// ---------------------------------------------------------------------------------------------
// The two scanners (Scan_GlyphLane, Scan_ShiftJisLane) work on the real layout of the 0x80-byte
// pooled object and on the 24-byte pool record Entry; ScanObj/ScanEntry are the typed views.
struct ScanObj {
    u8  pad00[8];
    u8  type;       // +0x08
    u8  sub;        // +0x09
    u8  param;      // +0x0A  selects a 0x94-stride record of the table at g_0212ceb0
    u8  pad0B[12];
    u8  acc;        // +0x17  OR-ed with a per-lane byte
    u8  pad18[19];
    u8  f2B;        // +0x2B
    u8  pad2C[4];
    s16 w30;        // +0x30
    s16 x32;        // +0x32  x, 8.8 fixed point
    s16 w34;        // +0x34
    s16 y36;        // +0x36  y, 8.8 fixed point
    u8  pad38[0x18];
    u16 sel50;      // +0x50  selects the font page used by the class helpers
    u8  pad52[6];
    ScanObj* w58;   // +0x58  the cell object this object was spawned for
    u8  pad5C[4];
    u32 w60;        // +0x60  the resolved glyph index
};
struct ScanEntry {
    u8  kind;       // +0x00  1..8
    u8  lane;       // +0x01
    u8  max;        // +0x02  how many children the record may own
    u8  count;      // +0x03
    u16 page;       // +0x04
    u16 key;        // +0x06  the glyph slot this record was created for
    ScanObj* kids[4];  // +0x08 +0x0C +0x10 +0x14
};
struct Rec94 {
    /* 0x00 */ u8  pad0[6];
    /* 0x06 */ u8  f6;           // +0x06
    /* 0x07 */ u8  pad7[5];
    /* 0x0C */ u8  fc;           // +0x0C
    /* 0x0D */ u8  padd[0x29];
    /* 0x36 */ u16 f36;          // +0x36
    /* 0x38 */ u8  f38;          // +0x38
    /* 0x39 */ u8  f39;          // +0x39
    /* 0x3A */ u8  pad3a[0x5A];
};
extern "C" Rec94 g_rec94[];               // 0x0212CEB0
extern "C" int L_02083d00(int chr, int page);   // 0x02083D00 (Thumb): glyph class
extern "C" int L_02083e68(int chr, int page);   // 0x02083E68 (Thumb): glyph class in a font page
extern "C" int func_02083CA8(int pos, int sel); // 0x02083CA8 (Thumb): MapTileAt2
// rom: 0x02022110 Scan_GlyphLane
// Walk back/forward from the descriptor's glyph slot looking for the marker glyph that delimits
// a run (up to three glyphs long), then claim the run for one of pool records 1..4.
// Descriptor word: bits 0..11 glyph slot, bits 14..15 canvas page, bits 16..18 lane; lane >> 1
// picks the scan direction.
void Scan_GlyphLane(Desc* d)
{
    ScanObj* o = (ScanObj*)d->obj;
    u32 w = d->w0;
    u16 kind = 0;
    u16 page = w & 0xc000;
    u16 lane = (w >> 16) & 7;
    u16 slot = w & 0xfff;
    Canvas* cv = ((Canvas* (*)(int))Func_02056f30)(page);
    u16* p = &cv->a[slot];
    u8 n;
    u8* q;
    u16 i;
    int t;

    switch (lane >> 1) {
    case 0:
        if (L_02083e68(*p, o->sel50) != 0x141) {
            p--;
            if (L_02083e68(*p, o->sel50) != 0x141) {
                p--;
                if (L_02083e68(*p, o->sel50) != 0x141) p--;
            }
        }
        n = 1;
        p -= 64;
        if (L_02083e68(*p, o->sel50) == 0x145) {
            n++;
            p -= 64;
            if (L_02083e68(*p, o->sel50) == 0x145) { n++; p -= 64; }
        }
        slot = ((u32)p - (u32)cv->a) >> 1;
        t = func_02083CA8(slot, page);
        if (t != 0x13b && t != 0x13a) return;
        q = (u8*)cv->b + (slot - 0x40);
        for (i = 0; i <= n; i++, q++) if (*q != 0) return;
        kind = 1;
        break;
    case 1:
        if (L_02083e68(*p, o->sel50) != 0x141) {
            p += 64;
            if (L_02083e68(*p, o->sel50) != 0x141) {
                p += 64;
                if (L_02083e68(*p, o->sel50) != 0x141) p += 64;
            }
        }
        n = 1;
        p -= 64;
        if (L_02083e68(*p, o->sel50) == 0x145) {
            n++;
            p -= 64;
            if (L_02083e68(*p, o->sel50) == 0x145) { n++; p -= 64; }
        }
        slot = ((u32)p - (u32)cv->a) >> 1;
        t = func_02083CA8(slot, page);
        if (t != 0x13e && t != 0x13a) return;
        q = (u8*)cv->b + (slot + (n + 1));
        for (i = 0; i <= n; i++, q += 64) if (*q != 0) return;
        kind = 2;
        break;
    case 2:
        if (L_02083e68(*p, o->sel50) != 0x140) {
            p++;
            if (L_02083e68(*p, o->sel50) != 0x140) {
                p++;
                if (L_02083e68(*p, o->sel50) != 0x140) p++;
            }
        }
        n = 1;
        p--;
        if (L_02083e68(*p, o->sel50) == 0x143) {
            n++;
            p--;
            if (L_02083e68(*p, o->sel50) == 0x143) { n++; p--; }
        }
        slot = ((u32)p - (u32)cv->a) >> 1;
        t = func_02083CA8(slot, page);
        if (t != 0x13c && t != 0x13a) return;
        q = (u8*)cv->b + (slot + ((n + 1) << 6));
        for (i = 0; i <= n; i++, q++) if (*q != 0) return;
        kind = 3;
        break;
    case 3:
        if (L_02083e68(*p, o->sel50) != 0x140) {
            p -= 64;
            if (L_02083e68(*p, o->sel50) != 0x140) {
                p -= 64;
                if (L_02083e68(*p, o->sel50) != 0x140) p -= 64;
            }
        }
        n = 1;
        p--;
        if (L_02083e68(*p, o->sel50) == 0x143) {
            n++;
            p--;
            if (L_02083e68(*p, o->sel50) == 0x143) { n++; p--; }
        }
        slot = ((u32)p - (u32)cv->a) >> 1;
        t = func_02083CA8(slot, page);
        if (t != 0x13d && t != 0x13a) return;
        q = (u8*)cv->b + (slot - 1);
        for (i = 0; i <= n; i++, q += 64) if (*q != 0) return;
        kind = 4;
        break;
    }

    int found = 0;
    u8 cnt = g_021348f0;
    ScanEntry* e = (ScanEntry*)g_pool34e70;
    for (i = 0; i < cnt; i++, e++) {
        if (kind == e->kind && slot == e->key) { found = 1; break; }
    }
    if (found) {
        int zero = 0;
        if (e->kids[1] == 0) e->kids[1] = o;
        else if (e->kids[2] == 0) e->kids[2] = o;
        else if (e->kids[3] == 0) e->kids[3] = o;
        e->count++;
        if (e->max != e->count) return;
        if (!((int (*)(ScanEntry*))func_0202203c)(e)) return;
        if (!((int (*)(ScanEntry*))func_020220c0)(e)) return;
        ScanObj* c = ((ScanObj* (*)(void))Func_0204bcc8)();
        if (!c) return;
        c->type = 6;
        c->sub = 7;
        c->param = n;
        c->f2B = lane << 2;
        c->x32 = ((slot & 0x3f) << 4) + 8;
        c->y36 = ((slot & 0xfc0) >> 2) + 8;
        c->sel50 = page;
        c->w60 = func_02083CA8(slot, page);
        ((void (*)(int, ScanObj*))func_0204c178)(6, c);
        for (i = 0; i < 4; i++) {
            ScanObj* k = e->kids[i];
            if (k != 0 && k->type == 1) {
                Rec94* rec = &((Rec94*)g_0212ceb0)[k->param];
                rec->f6 = 0xa1;
                rec->fc = 5;
                rec->f36 |= 1;
                k->w30 = zero;
                k->w34 = zero;
                k->f2B = lane << 2;
            }
        }
    } else if (cnt < 8) {
        ScanEntry* pool = (ScanEntry*)g_pool34e70;
        g_021348f0++;
        pool[cnt].kind = kind;
        pool[cnt].lane = lane;
        pool[cnt].max = n;
        pool[cnt].count = 0;
        pool[cnt].page = page;
        pool[cnt].key = slot;
        pool[cnt].kids[0] = o;
        pool[cnt].kids[1] = 0;
        pool[cnt].kids[2] = 0;
        pool[cnt].kids[3] = 0;
    }
}

// ---------------------------------------------------------------------------------------------
// rom: 0x020227b4 Scan_ShiftJisLane
// The twin of Scan_GlyphLane for the 0x4000/0x8000 font pages: instead of a single marker glyph
// this one classifies the glyph under the cursor (0x27/0x28/0x29 = a 1/2/3-cell wide Shift-JIS
// class), steps back to the head of the run, then joins the same pool (kinds 5..8).
extern "C" u32 g_020cf9b8[];   // per-record byte OR-ed into ScanObj::acc
void Scan_ShiftJisLane(Desc* d)
{
    u16 lane;
    int size;
    int kind;
    s32 slot;
    s32 page;
    ScanObj* o;
    ScanEntry* e;
    int found;
    u8 cnt;
    u16 i;
    u32 w = d->w0;

    kind = 0;
    lane = (w >> 16) & 6;
    o = (ScanObj*)d->obj;
    slot = (u16)(w & 0xfff);
    page = (u16)(w & 0xc000);
    switch (L_02083d00(slot, page)) {
    case 0x27:
        size = 1;
        switch (lane >> 1) {
        case 0:
            slot = (u16)(slot - 0x40);
            if (func_02083CA8(slot, page) != 0xea) slot = (u16)(slot - 1);
            kind = 5;
            break;
        case 1:
            if (func_02083CA8(slot, page) != 0xea) slot = (u16)(slot - 0x40);
            kind = 6;
            break;
        case 2:
            if (func_02083CA8(slot, page) != 0xea) slot = (u16)(slot - 1);
            kind = 7;
            break;
        case 3:
            slot = (u16)(slot - 1);
            if (func_02083CA8(slot, page) != 0xea) slot = (u16)(slot - 0x40);
            kind = 8;
            break;
        }
        break;
    case 0x28:
        size = 2;
        switch (lane >> 1) {
        case 0:
            slot = (u16)(slot - 0x80);
            if (func_02083CA8(slot, page) != 0xee) {
                slot = (u16)(slot - 1);
                if (func_02083CA8(slot, page) != 0xee) slot = (u16)(slot - 1);
            }
            kind = 5;
            break;
        case 1:
            if (func_02083CA8(slot, page) != 0xee) {
                slot = (u16)(slot - 0x40);
                if (func_02083CA8(slot, page) != 0xee) slot = (u16)(slot - 0x40);
            }
            kind = 6;
            break;
        case 2:
            if (func_02083CA8(slot, page) != 0xee) {
                slot = (u16)(slot - 1);
                if (func_02083CA8(slot, page) != 0xee) slot = (u16)(slot - 1);
            }
            kind = 7;
            break;
        case 3:
            slot = (u16)(slot - 2);
            if (func_02083CA8(slot, page) != 0xee) {
                slot = (u16)(slot - 0x40);
                if (func_02083CA8(slot, page) != 0xee) slot = (u16)(slot - 0x40);
                if (func_02083CA8(slot, page) != 0xee) slot = (u16)(slot - 0x40);
            }
            kind = 8;
            break;
        }
        break;
    case 0x29:
        size = 3;
        switch (lane >> 1) {
        case 0:
            slot = (u16)(slot - 0xc0);
            if (func_02083CA8(slot, page) != 0xf7) {
                slot = (u16)(slot - 1);
                if (func_02083CA8(slot, page) != 0xf7) {
                    slot = (u16)(slot - 1);
                    if (func_02083CA8(slot, page) != 0xf7) slot = (u16)(slot - 1);
                }
            }
            kind = 5;
            break;
        case 1:
            if (func_02083CA8(slot, page) != 0xf7) {
                slot = (u16)(slot - 0x40);
                if (func_02083CA8(slot, page) != 0xf7) {
                    slot = (u16)(slot - 0x40);
                    if (func_02083CA8(slot, page) != 0xf7) slot = (u16)(slot - 0x40);
                }
            }
            kind = 6;
            break;
        case 2:
            if (func_02083CA8(slot, page) != 0xf7) {
                slot = (u16)(slot - 1);
                if (func_02083CA8(slot, page) != 0xf7) {
                    slot = (u16)(slot - 1);
                    if (func_02083CA8(slot, page) != 0xf7) slot = (u16)(slot - 1);
                }
            }
            kind = 7;
            break;
        case 3:
            slot = (u16)(slot - 3);
            if (func_02083CA8(slot, page) != 0xf7) {
                slot = (u16)(slot - 0x40);
                if (func_02083CA8(slot, page) != 0xf7) {
                    slot = (u16)(slot - 0x40);
                    if (func_02083CA8(slot, page) != 0xf7) slot = (u16)(slot - 0x40);
                }
            }
            kind = 8;
            break;
        }
        break;
    }

    found = 0;
    cnt = g_021348f0;
    e = (ScanEntry*)g_pool34e70;
    for (i = 0; i < cnt; i++, e++) {
        if (kind == e->kind && slot == e->key) { found = 1; break; }
    }
    if (found) {
        if (e->kids[1] == 0) e->kids[1] = o;
        else if (e->kids[2] == 0) e->kids[2] = o;
        else if (e->kids[3] == 0) e->kids[3] = o;
        e->count++;
        if (e->max != e->count) return;
        if (!((int (*)(ScanEntry*))func_0202203c)(e)) return;
        if (!((int (*)(ScanEntry*))func_020220c0)(e)) return;
        ScanObj* c = ((ScanObj* (*)(void))Func_0204bcc8)();
        if (!c) return;
        c->type = 6;
        c->sub = 0x33;
        c->param = size - 1;
        c->f2B = lane << 2;
        c->x32 = ((slot & 0x3f) << 4) + 8;
        c->y36 = ((slot & 0xfc0) >> 2) + 8;
        c->sel50 = page;
        ((void (*)(int, ScanObj*))func_0204c178)(6, c);
        for (i = 0; i < 4; i++) {
            ScanObj* k = e->kids[i];
            if (k != 0 && k->type == 1) {
                k->w58 = c;
                Rec94* rec = &((Rec94*)g_0212ceb0)[k->param];
                rec->fc = 0xc;
                rec->f38 = size - 1;
                rec->f39 = 0;
                rec->f36 |= 1;
                c->acc |= (u8)g_020cf9b8[k->param];
            }
        }
    } else if (cnt < 8) {
        ScanEntry* pool = (ScanEntry*)g_pool34e70;
        g_021348f0++;
        pool[cnt].kind = kind;
        pool[cnt].lane = lane;
        pool[cnt].max = size;
        pool[cnt].count = 0;
        pool[cnt].page = page;
        pool[cnt].key = slot;
        pool[cnt].kids[0] = o;
        pool[cnt].kids[1] = 0;
        pool[cnt].kids[2] = 0;
        pool[cnt].kids[3] = 0;
    }
}

// ---------------------------------------------------------------------------------------------
// rom: 0x02022dfc Pool_Reset
extern "C" u8 data_021348e4;  // used count of the 16-slot request ring
extern "C" u8 g_021348f0;     // used count of the 8-slot pool
void Pool_Reset(void)
{
    data_021348e4 = 0;
    g_021348f0 = 0;
}

// ---------------------------------------------------------------------------------------------
// rom: 0x02022e1c Update_Cell
// The per-character dispatcher.  Glyph_Class names the kind of glyph under the cursor; each kind
// resolves differently - a plain cell, a run of cells, a "start a new frame" marker - and the
// return value says how many 8.8 units the cursor advanced (0 = nothing, 1 = a cell, 2 = the
// engine rebuilt the layout and the caller must re-run its own pass).
// The real layout of the 0x80-byte pooled object (the Obj in regiona20.h is padded wrongly).
struct Cel {
    /* 0x00 */ u8  pad00[5];
    /* 0x05 */ u8  kind5;   // +0x05  "1" marks a real child object
    /* 0x06 */ u8  pad06[2];
    /* 0x08 */ u8  type;    // +0x08
    /* 0x09 */ u8  sub;     // +0x09
    /* 0x0A */ u8  param;   // +0x0A
    /* 0x0B */ u8  flags;   // +0x0B
    /* 0x0C */ u8  pad0C[0x1d];
    /* 0x29 */ u8  f29;     // +0x29
    /* 0x2A */ u8  f2A;     // +0x2A
    /* 0x2B */ u8  f2B;     // +0x2B
    /* 0x2C */ u8  pad2C[4];
    /* 0x30 */ s16 w30;     // +0x30
    /* 0x32 */ s16 x32;     // +0x32
    /* 0x34 */ union {
        s16 w34;
        struct {
            u8 f34;         // +0x34
            u8 f35;         // +0x35
        };
    };
    /* 0x36 */ s16 y36;     // +0x36
    /* 0x38 */ u8  pad38[0x18];
    /* 0x50 */ u16 sel50;   // +0x50
    /* 0x52 */ u8  pad52[0x2c];
    /* 0x7E */ u16 w7e;     // +0x7E
};

// Scroll / layout state view at 0x0212C648
struct LayoutView {
    /* 0x00 */ u8  pad00[0x12];
    /* 0x12 */ u16 layer;        // +0x12
    /* 0x14 */ u8  pad14[4];
    /* 0x18 */ u16 scrollX;      // +0x18 (u16[12])
    /* 0x1A */ u16 scrollY;      // +0x1A (u16[13])
    /* 0x1C */ u8  pad1c[0x0C];
    /* 0x28 */ u16 w;            // +0x28
    /* 0x2A */ u16 h;            // +0x2A
};
extern "C" LayoutView data_0212c648;

// Canvas cell index of a pixel position: 64 cells per row, 16 pixels per cell.
#define UC_CELL(y, x) ((u16)(((x) >> 4) | (((y) >> 4) << 6)))
#define UC_ENTCELL(e) ((u16)(((e)->y36 >> 4) * 64 + ((e)->x32 >> 4)))
// The canvas block handed back by Func_02056f30: owner, 0x1000 u16 cells, 0x2000 busy bytes.
struct UcCanvas { void* owner; u16 cell[0x1000]; u8 busy[0x2000]; };
struct UcRecFlags { u8 lo : 2; u8 kind : 2; u8 : 3; u8 hidden : 1; };
// One 0x94-byte entity record (En_table).
struct UcRec {
    /* 0x00 */ u8         pad00[5];
    /* 0x05 */ u8         kind5;
    /* 0x06 */ u8         f6;
    /* 0x07 */ u8         pad07[5];
    /* 0x0C */ u8         fc;
    /* 0x0D */ u8         pad0d[0x1a - 0x0d];
    /* 0x1A */ u8         f1a;
    /* 0x1B */ u8         pad1b[0x28 - 0x1b];
    /* 0x28 */ Cel*       ent;
    /* 0x2C */ u8         pad2c[0x35 - 0x2c];
    /* 0x35 */ u8         f35;
    /* 0x36 */ u16        f36;
    /* 0x38 */ u8         f38;
    /* 0x39 */ u8         pad39[0x8b - 0x39];
    /* 0x8B */ UcRecFlags f8b;
    /* 0x8C */ u8         pad8c[0x94 - 0x8c];
};
extern "C" UcRec En_table[];
extern "C" const s16 data_020cd6c4[];   // per-direction (dx, dy) pairs
extern "C" const u16 data_020cd6b0[];
extern "C" const s16 g_dirS8[];
extern "C" u16 data_0212c510;
extern "C" u8 data_0212c7c8[];
extern "C" u16 MapTileAt2(u16 cell, u16 page);
extern "C" int L_02083e54(int tile);
s32 Update_Cell(Obj* obj, Obj* parent)
{
    Cel* o = (Cel*)obj;
    UcRec* p = (UcRec*)parent;
    UcCanvas* cv = ((UcCanvas* (*)(u16))Func_02056f30)(o->sel50);
    const s16* off = &data_020cd6c4[o->f2A & 6];
    u16 cell = UC_CELL(o->y36 + off[1] - ((LayoutView*)g_0212c648)->scrollY,
                       o->x32 + off[0] - ((LayoutView*)g_0212c648)->scrollX);
    u16 tile = MapTileAt2(cell, o->sel50);

    switch (L_02083e54(tile)) {
    case 0x4002: {
        s32 c;
        u8 b;
        s32 cls;
        if (p->f35 & 0x80)
            break;
        if (o->f29 == 0)
            break;
        c = cell + g_dirS8[o->f2A >> 1];
        b = cv->busy[c];
        cls = L_02083e54(MapTileAt2(c, o->sel50));
        if ((b == 0 || b >= 0x20) && cls != 0x58) {
            cv->cell[cell] = (o->f2A >> 1) + 0x4003;
            p->f6 = 0xa0;
            p->fc = 5;
            p->f36 |= 1;
            o->w30 = 0;
            o->w34 = 0;
            o->f2B = o->f2A << 2;
        }
        return 2;
    }
    case 0x3b: {
        Cel* e;
        if (p->f35 & 0x80)
            break;
        if (o->f29 == 0)
            break;
        if (((s32 (*)(Cel*))Msg_Detach)(o) == 0)
            break;
        if ((o->sel50 >> 14) != 2)
            func_02021c28(0x2f, cell, 0x4000);
        else
            func_02021c28(0x58, cell, 0x8000);
        e = ((Cel* (*)(s32, s32, s32))F_02076858)(0xf, 2, 0);
        if (e == 0)
            break;
        ((void (*)(Cel*, Cel*))Ent_RecalcBox)(o, e);
        e->x32 += off[0];
        e->y36 += off[1];
        break;
    }
    case 0x3a:
        if (p->f35 & 0x80)
            break;
        if (o->f29 == 0)
            break;
        Lane_Dispatch((Obj*)o, (u8)(p->f35 << 2), tile, cell);
        return 2;
    case 0x5c:
        if (p->f35 & 0x80)
            break;
        if (((s32 (*)(Cel*))Msg_Detach)(o) == 0)
            break;
        Lane_Finish((Obj*)o, (Obj*)p, (Canvas*)cv);
        return 1;
    case 0x2a: {
        Cel* t;
        u16 t2;
        if (!(data_0212c510 & 1))
            break;
        if (o->f2A != 0)
            break;
        t = p->ent;
        t2 = MapTileAt2(UC_CELL(t->y36 - ((LayoutView*)g_0212c648)->scrollY,
                                t->x32 - ((LayoutView*)g_0212c648)->scrollX),
                        t->sel50);
        if (L_02083e54(t2) == 0x43 && t2 != En_table[o->param].f8b.kind + 0x176)
            break;
        En_table[o->param].f1a = 1;
        func_0207bd00((Obj*)o, cell, o->sel50);
        return 1;
    }
    case 0x4009: {
        volatile s16 d = g_dirS8[o->f2A >> 1];
        u8 hit2;
        u16 c2;
        s32 i;
        s32 n;
        s32 cls;
        u8 hit;
        if (!(p->f35 & 0x80) && o->f29 != 0) {
            s32 k;
            s32 m;
            u8 blocked;
            c2 = cell + d;
            cls = L_02083e54(MapTileAt2(c2, o->sel50));
            if (cls == 0x48 || cls == 0x49 || cls == 0x58)
                break;
            m = data_0212c7c8[0];
            blocked = cv->busy[c2];
            for (k = 0; k < m; k++) {
                Cel* e = En_table[k].ent;
                if (e != 0 && c2 == UC_ENTCELL(e)) {
                    blocked = 1;
                    break;
                }
            }
            if (blocked != 0)
                break;
            cv->cell[cell] = (o->f2A >> 1) + 0x400a;
            p->f6 = 0xa0;
            p->fc = 5;
            p->f36 |= 1;
            o->w30 = 0;
            o->w34 = 0;
            o->f2B = o->f2A << 2;
            return 2;
        }
        if (p->kind5 != 1)
            break;
        if (o->f29 == 0)
            break;
        {
            s16 step = d;
            c2 = cell - step;
            d = c2 - step;
        }
        cls = L_02083e54(MapTileAt2(c2, o->sel50));
        if (cls == 0x48 || cls == 0x49 || cls == 0x58)
            break;
        n = data_0212c7c8[0];
        hit = cv->busy[c2];
        hit2 = cv->busy[(u16)d];
        for (i = 0; i < n; i++) {
            UcRec* r = &En_table[i];
            Cel* e = r->ent;
            if (e == 0 || r == p)
                continue;
            if (r->f8b.hidden)
                continue;
            if (c2 == UC_ENTCELL(e)) {
                hit = 1;
                break;
            }
        }
        if (hit != 0 || hit2 != 0)
            break;
        cv->cell[cell] = data_020cd6b0[o->f2A >> 1];
        p->fc = 0x10;
        p->f38 = 0x20;
        p->f36 |= 1;
        o->w30 = 0;
        o->w34 = 0;
        return 2;
    }
    }
    return 0;
}

// ---------------------------------------------------------------------------------------------
// rom: 0x020233f0 Request_Cell
// Queue a cell for the deferred uploader.  A class of 0x27/0x28/0x29 marks a request that must be
// re-issued every frame; 0x3d is a one-shot.
extern "C" s16 data_020cd704[];
extern "C" u8 data_021348e4;
extern "C" Req data_02134bb0[16];
s32 Request_Cell(Obj* obj, Obj* parent)
{
    Cel* o = (Cel*)obj;
    Cel* p = (Cel*)parent;
    s16* off;
    u16 pos;
    u8 n;
    ((void (*)(u16))Func_02056f30)(o->sel50);
    off = &data_020cd704[o->f2A & 6];
    pos = ((o->y36 + off[1] - ((u16*)g_0212c648)[13]) >> 4) * 64 | ((o->x32 + off[0] - ((u16*)g_0212c648)[12]) >> 4);
    switch (L_02083e54(func_02083CA8(pos, o->sel50))) {
    case 0x3d:
        if (p->f35 & 0x80) break;
        if (o->f29 == 0) break;
        n = data_021348e4;
        if (n < 16) {
            u32* e = &((u32*)data_02134bb0)[n * 2];
            e[0] = (pos & 0xfff) | (((p->f35 & 6) << 16) | 0x1000000 | (o->sel50 & 0xc000));
            e[1] = (u32)o;
            data_021348e4 = n + 1;
        }
        return 1;
    case 0x27:
    case 0x28:
    case 0x29:
        if (p->kind5 != 1) break;
        n = data_021348e4;
        if (n >= 16) break;
        {
            u32* e = &((u32*)data_02134bb0)[n * 2];
            e[0] = (pos & 0xfff) | (((o->f2A & 6) << 16) | 0x2000000 | (o->sel50 & 0xc000));
            e[1] = (u32)o;
        }
        data_021348e4 = n + 1;
        break;
    }
    return 0;
}

// ---------------------------------------------------------------------------------------------
// rom: 0x0202357c Lane_Dispatch
// A 0x131..0x135 class selects which of the four column offsets this cell sits in.
void Lane_Dispatch(Obj* o, u32 arg, u32 cls, u32 page)
{
    switch (cls) {
    case 0x131:
        Lane_Emit(o, page, arg, page);
        return;
    case 0x132:
        if (!arg)
            Lane_Emit(o, page, arg, page);
        return;
    case 0x135:
        if (arg == 8)
            Lane_Emit(o, page, arg, page);
        return;
    case 0x133:
        if (arg == 0x10)
            Lane_Emit(o, page, arg, page);
        return;
    case 0x134:
        if (arg == 0x18)
            Lane_Emit(o, page, arg, page);
        return;
    }
}

// ---------------------------------------------------------------------------------------------
// rom: 0x02023608 Lane_Emit
// Materialise one cell object for `page` at column `arg`, unless the slot is already taken by one
// of the four lanes or the canvas says the glyph is already present.
extern "C" s16 g_rowscale_020cf91c[];
extern "C" u16 data_0213493c[4];         // last glyph requested per lane
void Lane_Emit(Obj* obj, u32 upage, u32 uarg, u32 tail)
{
    Cel* o = (Cel*)obj;
    s32 page = upage;
    s32 arg = uarg;
    u32 pos;
    u8 c;
    u32 i;
    Cel* q;
    pos = page + g_rowscale_020cf91c[arg >> 3];
    if (((int (*)(u16, u16))Ent_HitTestXY)((u16)pos, o->sel50)) return;
    c = ((u8*)((Canvas* (*)(u16))Func_02056f30)(o->sel50)->b)[pos];
    if (c != 0 && (u8)(c - 0x20) >= 0x10) return;
    for (i = 0; i < 4; i++) {
        if (page == data_0213493c[i]) return;
    }
    q = ((Cel* (*)(void))Func_0204bcc8)();
    if (q == 0) return;
    q->type = 6;
    q->sub = 7;
    q->param = 0;
    q->f2B = arg;
    q->x32 = ((page & 0x3f) << 4) + 8;
    q->y36 = ((page & 0xfc0) >> 2) + 8;
    q->sel50 = o->sel50;
    func_0204c178(6, q);
    g_rec94[o->param].f6 = 0xa0;
    g_rec94[o->param].fc = 5;
    g_rec94[o->param].f36 |= 1;
    o->w30 = 0;
    o->w34 = 0;
    o->f2B = arg;
    func_02023d14((u16)pos, o->sel50);
    data_0213493c[o->param] = page;
}

// ---------------------------------------------------------------------------------------------
// rom: 0x0202375c Lane_Finish
// Close off the run: allocate the cell that carries the closing glyph and zero the cursor.
extern "C" s16 data_020cd6e4[];
void Lane_Finish(Obj* obj, Obj* parent, Canvas* cv)
{
    Cel* o = (Cel*)obj;
    Cel* p = (Cel*)parent;
    Cel* q = ((Cel* (*)(void))Func_0204bcc8)();
    if (q == 0) return;
    q->type = 6;
    q->sub = 8;
    q->flags = (p->f35 >> 1) | 0x80;
    q->x32 = o->x32 + data_020cd6e4[(q->flags & 3) * 2];
    q->y36 = o->y36 + data_020cd6e4[(q->flags & 3) * 2 + 1];
    q->w7e = 2;
    cv->a[((q->y36 - ((u16*)g_0212c648)[13]) >> 4) * 64 | ((q->x32 - ((u16*)g_0212c648)[12]) >> 4)] = 0;
    func_0204c178(6, q);
}

// ---------------------------------------------------------------------------------------------
// rom: 0x0202382c Layout_Expand
// Blow a 4-entry index list up into the 0x8000-byte layout table: for each of 64 blocks, place
// each of the 16 indexed 8-byte records both at the block head and one 0x100 bytes further on.
struct LayoutTab {
    /* 0x0000 */ u32 hdr;
    /* 0x0004 */ u16 indices[0x3800];
    /* 0x7004 */ u16 tiles[4];
};
void Layout_Expand(u16* dst, u8* tabRaw)
{
    const LayoutTab* tab = (const LayoutTab*)tabRaw;
    const u16* idx = tab->indices;
    u16 i;
    u16 j;
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 16; j++) {
            {
                const u16* s0 = tab->tiles + idx[0] * 4;
                dst[0] = s0[0];
                dst[1] = s0[1];
                dst[128] = s0[2];
                dst[129] = s0[3];
            }
            {
                const u16* s1 = tab->tiles + idx[1] * 4;
                dst[2] = s1[0];
                dst[3] = s1[1];
                dst[130] = s1[2];
                dst[131] = s1[3];
            }
            {
                const u16* s2 = tab->tiles + idx[2] * 4;
                dst[4] = s2[0];
                dst[5] = s2[1];
                dst[132] = s2[2];
                dst[133] = s2[3];
            }
            {
                const u16* s3 = tab->tiles + idx[3] * 4;
                dst[6] = s3[0];
                dst[7] = s3[1];
                dst[134] = s3[2];
                dst[135] = s3[3];
            }
            idx += 4;
            dst += 8;
        }
        dst += 128;
    }
}

// ---------------------------------------------------------------------------------------------
// rom: 0x02023940 Layout_EmitFrames
// Walk the frame-layout table one glyph slot at a time and spawn a cell for every frame marker
// the slot holds - first out of the 0x8000 table, then out of the 0x4000 one.
// data_0212c648 is the same block regiona20.h declares as g_0212c648 (u8[]); this is a struct
// view of the fields read here.  The tables are const so the row loads schedule above the stores.
extern "C" const u16 data_020cd744[];   // {tile, kind, sub, arg} rows, 0xffff-terminated
extern "C" const u16 data_020cd798[];
extern "C" const u8 data_020d7c60[];
extern "C" u16 MapTileAt2(u16 cell, u16 layer);
// Spawn the entities that belong to the room's map: every cell whose tile is in g_upperTileObjects (upper layer)
// or, failing that, in g_lowerTileObjects (lower layer) gets that table row's entity at the centre of the cell.
void Layout_EmitFrames(void)
{
    // the order of the declarations matters for matching
    const TileObject* def;
    u16 cell = 0;
    int found;
    u16 x;
    u16 width = data_0212c648.w >> 4;
    u16 height = data_0212c648.h >> 4;
    u16 y;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++, cell++) {
            def = (const TileObject*)g_upperTileObjects;
            found = 0;
            do {
                if (def->tile == MapTileAt2(cell, MAP_LAYER_UPPER)) {
                    Cel* ent = ((Cel* (*)(void))EntPool_AllocPrimary)();
                    if (ent != 0) {
                        ent->type = def->kind;
                        ent->sub = def->type;
                        ent->param = def->params;
                        ent->flags = def->params >> 8;
                        ent->x32 = ((cell & MAP_CELL_X) << 4) + 8;
                        ent->y36 = ((cell & MAP_CELL_Y) >> 2) + 8;
                        ent->sel50 = data_0212c648.layer | MAP_LAYER_UPPER;
                        ((void (*)(u32, Cel*))EntList_LinkTail)(g_entKindList[ent->type], ent);
                    }
                    found = 1;
                    break;
                }
                def++;
            } while (def->tile != TILE_OBJECT_END);
            if (!found) {
                def = (const TileObject*)g_lowerTileObjects;
                do {
                    if (def->tile == MapTileAt2(cell, MAP_LAYER_LOWER)) {
                        Cel* ent = ((Cel* (*)(void))EntPool_AllocPrimary)();
                        if (ent != 0) {
                            ent->type = def->kind;
                            ent->sub = def->type;
                            ent->param = def->params;
                            ent->flags = def->params >> 8;
                            ent->x32 = ((cell & MAP_CELL_X) << 4) + 8;
                            ent->y36 = ((cell & MAP_CELL_Y) >> 2) + 8;
                            ent->sel50 = data_0212c648.layer | MAP_LAYER_LOWER;
                            ((void (*)(u32, Cel*))EntList_LinkTail)(g_entKindList[ent->type], ent);
                        }
                        break;
                    }
                    def++;
                } while (def->tile != TILE_OBJECT_END);
            }
        }
        cell += (u16)(MAP_CELLS_PER_ROW - width);
    }
}

// ---------------------------------------------------------------------------------------------
// rom: 0x02023b50 Ring_Update
// Decrement every pending entry's timer; an entry that hits zero uploads its chain, re-arms
// itself from the next glyph of the chain, and moves on.
struct PendItem { Chain* upload; u32 glyph; };   // glyph == back-step count on the terminator
struct PendSlot { PendItem* item; u16 pad; u16 timer; };
extern "C" PendSlot data_02134a68[8];
void Ring_Update(void)
{
    PendSlot* e = data_02134a68;
    u16 i = 9;
    int done = 0;
    while (--i) {
        if (e->item == 0) break;
        e->timer--;
        if (e->timer == 0) {
            if (!done) {
                if (!g_0212c5ac) Chain_Upload(e->item->upload);
                e->timer = Chain_Glyph((Chain*)&e->item->glyph);
                e->item++;
                if (e->item->upload == 0) e->item -= e->item->glyph;
                done = 1;
            } else {
                e->timer++;
            }
        }
        e++;
    }
    func_0204d3ac();
}

// ---------------------------------------------------------------------------------------------
// rom: 0x02023c1c Chain_Glyph
extern "C" u32 Rand32(void);
extern "C" u16* data_020cd6b8[];
u32 Chain_Glyph(Chain* c)
{
    if (!(c->w0 & 0x80000000)) return (u16)c->w0;
    return data_020cd6b8[c->w0 & 0xff][Rand32() & 7];
}

// ---------------------------------------------------------------------------------------------
// rom: 0x02023c60 Chain_Upload
void Chain_Upload(Chain* c)
{
    for (;;) {
        void* q = _ZN11GameContext7getDataEj(GetGlobalContext(), c->w4);
        u32 n = ((const u8*)c)[2] + 1;
        u16 v = *(const u16*)c;
        if ((c->w0 >> 28) & 1)
            a5_2029c60(q, (u32)v >> 5, n);
        else
            MIi_CpuCopyFast(q, (void*)(0x06008000u + v), n << 5);
        if (c->w0 >> 31) {
            c++;
            continue;
        }
        break;
    }
}
