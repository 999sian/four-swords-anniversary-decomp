// Class family behind the vtable in the data pool at 0x0211c6e0 -- Cls_0211c6e0 and its base
// subobject Cls_0211c6f0 (vtable 0x0211c6f0) -- plus the font/tile blitter Cls_0211ed28 whose
// vtable is 0x0211ed28.  ARM9 block 0x0209e0c4..0x020a0dac, owner of this file.
// Layout recovery notes: docs/decomp/a5_class_0211c6e0.md.
#pragma once

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned int   u32;
typedef signed int     s32;
typedef long long      s64;

// The only 12-byte value this block moves: x/y 16.16 fixed, z a 12.4 weight (0x1000 == 1.0).
// mwcc's signed /4096 idiom at 0x0209eef4 and the `t >= 0x1000` selects at 0x0209fb40 fix the
// interpretation of all three words.
struct Vec3 {
    s32 x, y, z;
};

// The lerp record.  Cls_0211c6e0::sub[2], the tail of each Item, and Cls_0211ed28's own record
// all have this exact 0x30-byte shape, and the call is always fn(&out, &a, &b, t).
struct Sub {
    u32 pad;                                                       // +0x00
    Vec3 a;                                                        // +0x04
    Vec3 b;                                                        // +0x10
    Vec3 out;                                                      // +0x1c
    s32  t;                                                        // +0x28  12.4 weight
    void (*fn)(Vec3* out, const Vec3* a, const Vec3* b, s32 t);    // +0x2c
};

struct ItemEntityInfo { u8 pad00[8]; u16 kind; u8 pad0a[0x94 - 0x0a]; };
struct ItemTickFlags { u8 pad00[0x11]; u8 flag11; u8 pad12[2]; u8 flag14; };
struct ItemStageFlags { u8 pad00[0x6d]; u8 flags; };

// One BG layer descriptor, 0x38 bytes.
struct Item {
    s32 state;    // +0x00  palette/pattern id, 0 == unused
    s32 frame;    // +0x04
    Sub tail;     // +0x08
};

// 0x14-byte per-entry record; the 16 of them start at Cls_0211c6e0+0x178 (0x0209eb7c).
struct Ent {
    s32 row;     // +0x00  index into the 0xc0-byte row table, -1 terminates
    s32 offset;  // +0x04  16.16 scroll offset
    s32 accum;   // +0x08
    s32 period;  // +0x0c
    s32 timer;   // +0x10
};

// Cls_0211c6e0, 0x2b8 bytes.  vptr at +0x00 holds the vtable address point 0x0211c6e8; the
// Cls_0211c6f0 base subobject starts at +0x08 and holds 0x0211c6f8 (Cls_0211c6f0__vptr_user1
// stores there and zeroes +0x30/+0x34 of the same subobject).
struct Cls_0211c6e0 {
    void* vptr;         // +0x000
    u8    flag04;       // +0x004
    s32   m08;          // +0x008  layer id, -1 == none
    Sub   sub[2];       // +0x00c  0x30 each
    s32   m6c;          // +0x06c  per-frame weight step
    s32   m70[4];       // +0x070  pattern slots, 0xff == empty
    Item  item[4];      // +0x080  0x38 each
    s32   m160[4];      // +0x160  frame counters
    s32   m170;         // +0x170  mode: 0 none, 1 set, 2 scrolling, 3 cycling
    s32   m174;         // +0x174
    Ent   ent[16];      // +0x178  0x14 each
    void reset();                               // 0x0209e0c4
    void setup(s32 layer);                      // 0x0209e26c
    void config(s32 layer);                     // 0x0209e31c
    bool sizeValid(s32 n);                       // 0x0209ed74
    void itemInit1(s32 i);                      // 0x0209e794
    void itemInit2(s32 i);                      // 0x0209e8cc
    void itemInit3(s32 i);                      // 0x0209ea04
    bool takeFrame(s32 i);                      // 0x0209eb3c
    void buildEnts();                           // 0x0209eb7c
    void rowPos(s32 i, Vec3* out);              // 0x0209ece8
    void setMode(s32 mode);                     // 0x0209ed8c
    void updateSubs(s32 layer);                 // 0x0209ede0
    void drawSub0(s32 layer);                   // 0x0209eef4
    void drawSub1(s32 layer);                   // 0x0209f174
    void updateItems(s32 layer);                // 0x0209f2e8
    void drawItems(s32 layer);                  // 0x0209f5c0
    void runEnts(s32 layer);                    // 0x0209f834
};

// The tile surface Cls_0211ed28 blits through, embedded at its +0x0c.  func_0209fcc4 reads the
// format byte at +0x0c of the base it is handed, i.e. this+0x18, and derives the row pitch.
struct Gfx {
    s32 base;     // +0x00  pixel data
    s32 rows;     // +0x04
    s32 lines;    // +0x08
    s32 pad;      // +0x0c  low byte: pixel format (4 selects the 16-step spread)
    s32 stride;   // +0x10
};

// Cls_0211ed28: the font/tile blitter.  Only the members its own methods touch are named; the
// object's total size is not pinned here (the class runs on past this block into Cls_0211ed88).
struct Cls_0211ed28 {
    void* vptr;     // +0x000
    s16   x04;      // +0x004  pen x, 16.16
    s16   x06;      // +0x006  pen y, 16.16
    s32   m08;      // +0x008
    Gfx   gfx;      // +0x00c
    void* m20;      // +0x020
    void* m24;      // +0x024
    void* m28;      // +0x028
    s32   m2c;      // +0x02c
    s32   m30;      // +0x030
    s32   m34;      // +0x034
    s8    x35;      // +0x035
    u8    x36;      // +0x036
    void* host;     // +0x038  the UI element every method writes its state through
    u8*   H() const { return (u8*)host; }   // host byte fields
    // methods in this block
    void fillSrc();                                 // 0x0209ffb8
    void blit4();                                   // 0x020a004c
    void fill(s32 x, s32 y, s32 w, s32 h);          // 0x020a0508
    void blit(s32* a, s32 b, s32 c, s32* d, s32 e, s32 f, s32 g);   // 0x020a0378
    void blitRect(s32* outX, Vec3* v, s32 x0, s32 y0, s32 x1, s32 y1);   // 0x0209fe2c
    void alloc(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);   // 0x020a0574
    void vf00(Vec3* v, s32 flags);                  // 0x020a0640
    void vf01();                                    // 0x020a0788
    void vf04();                                    // 0x020a0844
    void vf06();                                    // 0x020a089c
    void vf07(s32 v);                               // 0x020a08f0
    void vf08(s32 idx);                             // 0x020a0b64
    void vf09(s32 idx);                             // 0x020a0c90
};

// --- ROM globals this block indexes ----------------------------------------------------------
extern "C" {
extern u32  a5_0212dd90[];        // 0x0212dd90  BG attribute table, 0x400 bytes per layer
extern u8   a5_0212c504;        // 0x0212c504
extern u8   a5_0212c5cd;        // 0x0212c5cd
extern u8   a5_0212c5d0;        // 0x0212c5d0
extern u8*  a5_0212c53c;        // 0x0212c53c
extern u8   a5_0212c618;        // 0x0212c618
extern u8   a5_0212c7c8[];      // 0x0212c7c8  display globals
extern u32  a5_0212c856;        // 0x0212c856 (byte)
extern u8   a5_0212ceb0[];        // 0x0212ceb0  per-item rows, 0x94 bytes each
extern u16* a5_020ddd8c;        // 0x020ddd8c  0x20 bytes per language
extern s32  a5_020ddecc[];        // 0x020ddecc  row table, 0xc0 per language
extern s32  a5_020de1dc[];      // 0x020de1dc  0x40 bytes per language
extern s32  a5_020ddc94[];        // 0x020ddc94
extern s8   a5_020ddc84[];      // 0x020ddc84
extern s8   a5_020ddcd8[];      // 0x020ddcd8
extern s8   a5_020ddcd9[];      // 0x020ddcd9
extern u8   a5_020ddca4[];      // 0x020ddca4
extern s32  a5_020ddc8c[];      // 0x020ddc8c
extern s32  a5_020de04c[];        // 0x020de04c  three 0x64-byte window descriptors
extern u32  a5_020ddcb8[];        // 0x020ddcb8
extern u32  a5_020ddcbc[];        // 0x020ddcbc
extern void* a5_020de464;       // 0x020de464
extern u32  a5_0217d354[];      // 0x0217d354
extern u32  a5_020de480[];        // 0x020de480
extern s16* a5_020de570;        // 0x020de570  8 window rects
extern s16* a5_020de58c;        // 0x020de58c  16 window rects
extern s32* a5_0211c700;        // 0x0211c700
extern u32  a5_0211ed0c[];        // 0x0211ed0c
extern u8*  a5_02158fa0;        // 0x02158fa0
extern u32  a5_0217d350[];        // 0x0217d350
extern u32  a5_0217d358[];        // 0x0217d358
void a5_2012b90_lit(s32 d, s32 s, s32 n);   // 0x020845b0  chunk copy
s32  a5_getData2(s32 ctx, s32 id);          // 0x0208ddcc tail (getData on a cached ctx)
}

// --- ROM code outside this block ------------------------------------------------------------
extern "C" {
s32  a5_cc4(s32 g);                 // 0x0209fcc4  (u8)((u8*)g)[12] * 8
s32  a5_ed4c(const void* self, s32 i);   // 0x0209ed4c
s32  a5_ed6c(s32 i);                // 0x0209ed6c  i + 7
s32  a5_cursorPeek(const Vec3* v, s32 a);        // 0x0208fa14
s32  a5_panelGet(s32 mode);                    // 0x0209cf88
void a5_memcpy_(void* d, const void* s, s32 n);   // 0x02012b90
void a5_wordfill(void* d, s32 v, s32 n);          // 0x02015b10
s32  a5_alloc(s32 a, s32 b);                      // 0x0200d948
void a5_palSet(void* o, s32 v);                   // 0x0204a69c
void a5_winHide(void* o, s32 v);                  // 0x0204b1b4
void a5_sound(s32 id);                            // 0x02076fe0
s32  a5_getGlobal(void);                          // 0x0208da4c
s32  a5_getData(s32 ctx, s32 id);                 // 0x0208ddcc
s32  a5_isBusy(void);                             // 0x0208de54
s32  a5_getLang(void);                            // 0x0208dfa4
s32  a5_getFont(void);                            // 0x0208dfc0
void a5_20909c8(void);                            // 0x020909c8
void a5_2029c60(s32 a, s32 b, s32 c);             // 0x02029c60
s32  a5_20c5f1c(s32 a, s32 b, s32 c, s32 d, s32 e);   // 0x020c5f1c
s32  a5_20c6008(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f,
                s32 g, s32 h);                        // 0x020c6008
s32  a5_20c5e00(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);         // 0x020c5e00
s32  a5_2012b90_2(const Vec3* a, const Vec3* b, Vec3* out);          // 0x02012b90 (lerp)
}
// a5_expand's row splice: copies the 4-bit nibbles sx..end-1 of each of the 8 source 32-bit
// rows into the destination rows from nibble dx on, skipping transparent (0) nibbles.
static inline void a5_spliceRows(const u8* src, u8* dst, u32 sx, u32 dx, u32 end)
{
    const u8 (*s)[4] = (const u8 (*)[4])src;
    u8 (*d)[4] = (u8 (*)[4])dst;
    u32 row, i, j;
    for (row = 0; row < 8; row++) {
        for (i = sx, j = dx; i < end; i++, j++) {
            s32 c = s[row][i >> 1];
            u8* p = &d[row][j >> 1];
            u8 o = *p;
            if (i & 1) c >>= 4;
            u32 nib = c & 15;
            if (nib) {
                if (j & 1) o = (o & 15) | (nib << 4);
                else o = (o & 0xf0) | nib;
                *p = o;
            }
        }
    }
}
// One row of a5_spliceRows: nibbles i..end-1 of src into dst from nibble j on.
static inline void a5_spliceRow(const u8* s, u8* d, u32 i, u32 j, u32 end)
{
    for (; i < end; i++, j++) {
        s32 c = s[i >> 1];
        u8* p = &d[j >> 1];
        u8 o = *p;
        if (i & 1) c >>= 4;
        u32 nib = c & 15;
        if (nib) {
            if (j & 1) o = (o & 15) | (nib << 4);
            else o = (o & 0xf0) | nib;
            *p = o;
        }
    }
}
// a5_expand is defined under dsd's carved C symbol _Z9a5_expandiii (0x020a0918); route the
// file's C++ prototype and calls to it so the link resolves.
extern "C" void _Z9a5_expandiii(u32 skip, s32 skipY, const u8* src, u8* dst, s32 pitch);
#define a5_expand _Z9a5_expandiii
static inline s32 ItemWobbleIndex(const Item* item)
{
    s32 quarter = item->frame / 4;
    enum WobPeriod { WobNegative = -1, WobFive = 5 };
    WobPeriod period = WobFive;
    s32 quotient = quarter / 5;
    quotient = (s32)((s64)quotient * period);
    return quarter - quotient;
}
