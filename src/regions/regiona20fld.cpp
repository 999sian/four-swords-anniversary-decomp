// R6 slice: cluster 0x020b0000-0x020c0000.  See regiona20fld.h for the argument and the
// layout notes, and for why this file is not called regiona20.cpp.
#include "regiona20fld.h"

// The ROM's index multiply produces a BYTE offset directly - the stores are `str [r0,r2]` with
// no scale on r2 - so these are byte-indexed reaches into one 0x24-byte record array.
#define REC(base, i) ((base) + (i) * 0x24)

// =========================================================================================
// 0x020b0000 - 0x020be000: the Field object subsystem.
// =========================================================================================

// +0x0c/+0x0e are the source extents, +0x10/+0x12 the running destination box.
struct PaneBox { u8 pad0[0xc]; s16 h, w, y, x; };

// rom: 0x020b57c8 ntmv_m2d_Pane_vf02
// NEAR: exact size (44 B) and exact instruction order, but the two result registers are
// exchanged against the ROM.  `off` is deliberately NOT const: with `const s16*` mwcc proves
// the two intermediate stores dead and drops them (36 B); non-const keeps them and gives the
// ROM's size.  What remains is a pure register tie - see docs/decomp/regiona20fld.tsv.
void ntmv_m2d_Pane_vf02(PaneBox* p, s16* off)
{
    s16 a = p->h;
    s16 b = p->w;
    p->y = a;
    p->x = b;
    s16 nx = b + off[1];
    s16 ny = a + off[0];
    p->y = ny;
    p->x = nx;
}

// rom: 0x020b07bc func_020b07bc
// NEAR: exact size (68 B); the loop-body schedule differs.  See the tsv.
s32 func_020b07bc(u8* p)
{
    s32 n = *(s32*)(p + 0xc8);
    s32 i = 0;
    s32 cnt = 0;
    if ((u32)n <= 0)
        return 0;
    for (;;) {
        if (*(s32*)(*(u32*)(p + i * 4 + 0xb4) + 0x1c) <= 8)
            break;
        n = *(s32*)(p + 0xc8);
        i++;
        cnt++;
        if ((u32)i >= (u32)n)
            break;
    }
    return cnt;
}

// rom: 0x020b11dc func_020b11dc
// NEAR: exact size (72 B); the five byte loads keep a different register assignment.
s32 func_020b11dc(s32 idx)
{
    u8* src = g_020ded44;
    s8 t[5];
    t[0] = src[0];
    t[1] = src[1];
    t[2] = src[2];
    t[3] = src[3];
    t[4] = src[4];
    return t[idx];
}

// rom: 0x020b5998 m2d_rgn5998
// NEAR: exact size (68 B); one load/store pair is transposed.  See the tsv.
void m2d_rgn5998(s16* a, s16* b, s16* c, s16* d, s16* e)
{
    s16 cx = c[0];
    s16 dx = d[0];
    s16 ey = e[1];
    s16 cy = c[1];
    s16 dy = d[1];
    a[0] = cx + dx - ey;
    a[1] = cy;
    b[0] = ey;
    b[1] = dy - e[3];
}

// rom: 0x020b5a34 m2d_rgn5a34
// NEAR: exact size (60 B); register assignment differs on the two adds.
void m2d_rgn5a34(s16* a, s16* b, s16* c, s16* d, s16* e)
{
    s16 cy = c[1];
    s16 ey = e[2];
    s16 cx = c[0];
    s16 dy = d[1];
    a[0] = cx;
    a[1] = cy + ey;
    b[0] = e[0];
    b[1] = dy - e[2];
}

// =========================================================================================
// 0x020be000 - 0x020bffd8: NNS sound / mixer accessors and small integer helpers.
// =========================================================================================

// rom: 0x020be4b8 func_020be4b8
void func_020be4b8(void) {}

// rom: 0x020be434 func_020be434
void func_020be434(s16* out)
{
    s16 t[4];
    func_020b52f8(t);
    out[0] = t[0];
    out[1] = t[1];
    out[2] = t[2];
    out[3] = t[3];
}

// rom: 0x020be4e8 resetPosition
void resetPosition(s16* p)
{
    p[0x10] = 0;
    func_020be854(p, 0);
    p[0xe] = p[0x10];
    p[0xf] = p[0x10] + p[7];
    p[0x12] = p[0x10];
}

// rom: 0x020bea60 func_020bea60
// NEAR: exact size (68 B), exact instruction stream, but the zero value and the loop base
// pointer land in r1/r3 where the ROM has r3/r1 - a pure register tie.
void func_020bea60(u8* p)
{
    s16 z = 0;
    p[0x48] = 0;
    p[0x49] = 0;
    p[0x4a] = 0;
    *(s16*)(p + 0x4c) = z;
    *(s16*)(p + 0x4e) = z;
    for (s32 i = 0; i < 9; i++) {
        s16* q = (s16*)(p + i * 8);
        q[2] = z;
        q[3] = z;
        q[0] = z;
        q[1] = z;
    }
}

// rom: 0x020bec7c func_020bec7c
void func_020bec7c(void) {}

// rom: 0x020bef68 func_020bef68
s32 func_020bef68(s32 a, s32 b, s32 lo, s32 hi)
{
    s32 d = hi - lo;
    if (d < 0) {
        s32 t = lo;
        lo = hi;          // `lo` now holds the old high
        hi = t;
        d = t - lo;
    }
    if (b < hi)
        b += d;
    else if (b >= lo)
        b -= d;
    return b;
}

// rom: 0x020bef98 func_020bef98
s32 func_020bef98(s32 a, s32 b, s32 c, s32 d)
{
    if (b < c)
        b = c;
    else if (b > d)
        b = d;
    return b;
}

// rom: 0x020bf48c func_020bf48c
void func_020bf48c(u32 mask)
{
    g_02183d60[0] &= ~mask;
}

// rom: 0x020bf4a8 func_020bf4a8
void func_020bf4a8(u32 bit)
{
    g_02183d60[1] &= ~(1u << bit);
}

// rom: 0x020bf45c func_020bf45c
void func_020bf45c(u32 bit)
{
    if (bit == 0)
        return;
    func_0201ad50(bit, 0);
    g_02183d60[2] &= ~bit;
}

// rom: 0x020bf4e4 NNS_Snd_unknown_020bf4e4
// NEAR: exact size (68 B); the index multiply and the record stores keep a different order.
u32 NNS_Snd_unknown_020bf4e4(s32 i)
{
    if (func_020bf418(1u << i))
        return 0;
    u32* q = (u32*)REC(g_02183d6c, i);
    q[0] = i;
    q[2] = 0;
    return 0;
}

// rom: 0x020bf66c NNS_Snd_unknown_020bf66c
void NNS_Snd_unknown_020bf66c(u8* p)
{
    if (*(u32*)(p + 8) == 0)
        return;
    func_0201accc(1 << *(u32*)p, 0, 0, 0);
    *(u32*)(p + 8) = 0;
}

// rom: 0x020bf7c8 NNS_Snd_unknown_020bf7c8
void NNS_Snd_unknown_020bf7c8(s32 i, u8 v)
{
    REC(g_02184324, i)[0] = v;
}

// rom: 0x020bf7e0 NNS_Snd_unknown_020bf7e0
void NNS_Snd_unknown_020bf7e0(s32 i, u32 v)
{
    // The ROM truncates to 16 bits (lsl #16 / lsr #16) but stores a full word.
    *(u32*)REC(g_0218431c, i) = (u16)v;
}

// rom: 0x020bf800 func_020bf800
void func_020bf800(s32 i, u32 v)
{
    *(u32*)REC(g_02184320, i) = v;
}

// rom: 0x020bf960 func_020bf960
void func_020bf960(void* p)
{
    volatile u32* h = (volatile u32*)p;
    if (*h) {
        *(u32*)*h = 0;
        *(u32*)p = 0;
    }
}

// rom: 0x020bf97c NNS_Snd_unknown_020bf97c
u16 NNS_Snd_unknown_020bf97c(s32 i)
{
    return *(u16*)REC(g_0218430c, i);
}

// --- the null-checked accessor family -----------------------------------------------------
// The ROM loads the handle with `ldr r2,[r0]`, tests it, and then *re-loads it* with a
// conditional `ldrne` before the body.  mwcc only emits that second load when the handle read
// is volatile; with a plain load it CSEs the two reads into one and the function is a word
// short.  So the handle is reached through a `volatile u32*` - that, and nothing else, is what
// the ROM does.  Measured in a standalone probe (variants a/b/c/e/f all CSE to one load; the
// volatile form reproduces the ldrne exactly).

// rom: 0x020bf994 NNS_Snd_unknown_020bf994
void NNS_Snd_unknown_020bf994(void* p, u8 v)
{
    volatile u32* h = (volatile u32*)p;
    if (*h)
        *((u8*)*h + 0x41) = v;
}

// rom: 0x020bf9a8 func_020bf9a8
void func_020bf9a8(void* p, u8 v)
{
    volatile u32* h = (volatile u32*)p;
    if (*h)
        *((u8*)*h + 0x40) = v;
}

// rom: 0x020bf9bc func_020bf9bc
// NEAR: exact size (32 B) and exact instruction stream; the tested handle lands in r1 where
// the ROM has r2.  A register tie, not a spelling - see docs/CODegen.md section 13b.
void func_020bf9bc(void* p)
{
    volatile u32* h = (volatile u32*)p;
    if (*h)
        func_0201ac48(*((u8*)*h + 0x3c));
}

// rom: 0x020bf9dc NNS_Snd_unknown_020bf9dc
void NNS_Snd_unknown_020bf9dc(void* p)
{
    volatile u32* h = (volatile u32*)p;
    if (*h)
        func_0201ac60(*((u8*)*h + 0x3c));
}

// rom: 0x020bf9fc NNS_Snd_unknown_020bf9fc
void NNS_Snd_unknown_020bf9fc(void* p)
{
    volatile u32* h = (volatile u32*)p;
    if (*h)
        func_0201ac18(*((u8*)*h + 0x3c));
}

// rom: 0x020bfa1c func_020bfa1c
void func_020bfa1c(void* p, u16 v)
{
    volatile u32* h = (volatile u32*)p;
    if (*h) {
        *(u16*)(*h + 0x34) = 1;
        *(u16*)(*h + 0x38) = v;
    }
}

// rom: 0x020bfa3c func_020bfa3c
void func_020bfa3c(void* p, u16 a, u16 b)
{
    volatile u32* h = (volatile u32*)p;
    if (!*h)
        return;
    *(u16*)(*h + 0x34) = 2;
    *(u16*)(*h + 0x38) = a;
    *(u16*)(*h + 0x3a) = b;
}

// --- tranche 3 ---------------------------------------------------------------------------

// rom: 0x020b5ae4 m2d_rgn5ae4
// NEAR: exact size (76 B); the second half re-reads its two fields in a different order.
void m2d_rgn5ae4(s16* a, s16* b, s16* c, s16* d, s16* e)
{
    s16 cy = c[1];
    s16 dy = d[1];
    s16 ey = e[3];
    s16 cx = c[0];
    s16 ex = e[0];
    s16 sum = cy + dy;
    a[0] = cx + ex;
    a[1] = sum - ey;
    b[0] = d[0] - e[0];
    b[1] = e[3];
}

// rom: 0x020b92d0 func_020b92d0
s32 func_020b92d0(u32* p, s32 n)
{
    s32 nn = n;
    s32 stride = 1 << 2;
    u32* base = (u32*)*p;
    s32 r = func_020c2c34(base, stride);
    if (r == 0)
        return 0;
    if (nn <= 0)
        return 0;
    s32 i = 0;
    do {
        s32 v = i;
        u32* q = (u32*)r + i;
        i++;
        if (v != 0)
            *q = v;
    } while (i < nn);
    return 0;
}

// rom: 0x020ba004 - not transcribed; see the tsv.

// rom: 0x020bba38 func_020bba38
void func_020bba38(u32* o, s16* a, s16* b)
{
    s16 t0[4];
    t0[0] = b[0];
    t0[1] = b[1];
    t0[2] = a[0];
    t0[3] = a[1];
    func_020b82cc(t0, t0 + 2);
    o[8] = *((u32*)((u8*)o + 0x20));
}

// rom: 0x020bdfc0 unloadPage
void unloadPage(u8* p)
{
    if (*(u32*)(p + 0x4039c) == 0)
        return;
    u32 tmp;
    func_020bc7b8(&tmp, p);
    *(u32*)(p + 0x4039c) = 0;
    func_020be4c4(p + 0x40370, (u32)0, (u32)(p + 0x40000));
}

// rom: 0x020be2f8 resetDragHistory
// The literal pool holds 0x00040616 / 0x0004061C - small *offsets*, not addresses - so this
// writes a second table through a large base displacement.
void resetDragHistory(u8* p)
{
    for (s32 i = 0; i < 3; i++)
        *(s16*)(p + 0x40616 + i * 2) = 0;
    *(s16*)(p + 0x4061c) = 0;
}

// rom: 0x020be750 func_020be750
void func_020be750(u8* p)
{
    if (*(u32*)(p + 4) == 0)
        return;
    u32 tmp[9];
    func_020b7080(tmp);
    func_020be70c(p, tmp);
    func_020b5214(*(u32*)(p + 4), tmp);
}

// rom: 0x020bfe48 func_020bfe48
void func_020bfe48(u8* p)
{
    p[0x2e] = 0;
    p[0x2d] = 0;
    p[0x2f] = 0;
    *(u16*)(p + 0x34) = 0;
    *(u16*)(p + 0x3e) = 0;
    p[0x40] = 0x7f;
    p[0x41] = 0x7f;
    func_020c1e14(p + 0x1c);
    func_020c1e2c(p + 0x1c, 0x7f00, 1);
}

// rom: 0x020bf6a8 NNS_Snd_unknown_020bf6a8
void NNS_Snd_unknown_020bf6a8(u8* p)
{
    if (*(u32*)(p + 8) == 0)
        return;
    func_0201ad70(1 << *(u32*)p, 0, 0);
}

// rom: 0x020bfdc8 func_020bfdc8
// The ROM tests the POINTER first (`movs r5,r0` sets the flags, then `ldrbne`), so the null
// check and the value check share one if-converted chain - two separate `if`s do not produce it.
void func_020bfdc8(u8* p, u8 v)
{
    if (p && v != p[0x2e]) {
        func_0201abf8(p[0x3c]);
        p[0x2e] = v;
    }
}

// rom: 0x20bf6a8 func_020bf6a8
void func_020bf6a8(u32* p, s32 b)
{
    if (p[2] == 0)
        return;
    func_0201ad70(1 << p[0], b, 0);
}