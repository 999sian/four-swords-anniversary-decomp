// 0x020Bxxxx block, recovered when src/regions/regiona20.cpp was overwritten with a different
// range's content. No tsv claims these yet; they are separated so regiona20.cpp keeps compiling
// and keeps backing its 13 verified rows.
//
// Self-contained preamble: this file was carved out of regiona20.cpp and lost its includes,
// so the typedefs and externs it relies on are declared here rather than inherited.

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;

#define EXTERN_C_DECL extern "C"

EXTERN_C_DECL void func_0201ac18(u8 a, s32 b);           // 0x0201AC18
EXTERN_C_DECL void func_0201ac48(u8 a, s32 b);           // 0x0201AC48
EXTERN_C_DECL void func_0201ac60(u8 a, u32 b, s32 c);    // 0x0201AC60
EXTERN_C_DECL void func_0201accc(u32 a, u32 b, u32 c, u32 d);  // 0x0201ACCC
EXTERN_C_DECL void func_0201ad50(int a);  // 0x0201AD50
EXTERN_C_DECL void func_020b52f8(void* a);            // 0x020B52F8
EXTERN_C_DECL void func_020be854(s16* a, int b);      // 0x020BE854
EXTERN_C_DECL u32 func_020bf418(u32 a);                 // 0x020BF418
EXTERN_C_DECL u32* g_020ded44;
EXTERN_C_DECL u32* g_02183d60;
EXTERN_C_DECL u32* g_02183d6c;
EXTERN_C_DECL u32* g_0218430c;
EXTERN_C_DECL u32* g_0218431c;
EXTERN_C_DECL u32* g_02184320;
EXTERN_C_DECL u32* g_02184324;

// Cluster 0x02022
// rom: 0x020b10d0 Cls_0212640c_vf02
void Cls_0212640c_vf02(void) {}

// +0x0c/+0x0e are the source extents, +0x10/+0x12 the running destination box.
struct PaneBox { u8 pad0[0xc]; s16 h, w, y, x; };

// rom: 0x020b57c8 ntmv_m2d_Pane_vf02
void ntmv_m2d_Pane_vf02(PaneBox* p, s16* off)
{
    s16 a = p->h;
    s16 b = p->w;
    p->y = a;
    p->x = b;
    // NEAR: right size (44 B) and right instruction order, but the two result registers are
    // exchanged against the ROM - see the note in docs/decomp/regiona20.tsv.
    s16 nx = b + off[1];
    s16 ny = a + off[0];
    p->y = ny;
    p->x = nx;
}

// =========================================================================================
// The ROM's index multiply produces a BYTE offset directly - the stores are `str [r0,r2]` with
// no scale on r2 - so these four are byte-indexed reaches into one 0x24-byte record array.
#define REC(base, i) ((base) + (i) * 0x24)

// 0x020be000 - 0x020bffd8: NNS sound / mixer accessors and small integer helpers.
// =========================================================================================

// rom: 0x020be4b8 func_020be4b8
void func_020be4b8(void) {}

// rom: 0x020be4e8 resetPosition
void resetPosition(s16* p)
{
    p[0x10] = 0;
    func_020be854(p, 0);
    p[0xe] = p[0x10];
    p[0xf] = p[0x10] + p[7];
    p[0x12] = p[0x10];
}

// rom: 0x020bec7c func_020bec7c
void func_020bec7c(void) {}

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
// the ROM does.  (Measured: `w_d` in the probe, not a spelling guess.)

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
void func_020bf9bc(void* p, s32 prio)
{
    u8* volatile* h = (u8* volatile*)p;
    if (*h)
        func_0201ac48((*h)[0x3c], prio);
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

// --- batch 2: the m2d box helpers and the plain pointer helpers ---------------------------

// rom: 0x020b07bc func_020b07bc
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
s32 func_020b11dc(s32 idx)
{
    u8* src = (u8*)g_020ded44;
    s8 t[5];
    t[0] = src[0];
    t[1] = src[1];
    t[2] = src[2];
    t[3] = src[3];
    t[4] = src[4];
    return t[idx];
}

// rom: 0x020b5998 m2d_rgn5998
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

// rom: 0x020bea60 func_020bea60
struct BeaE { s16 a, b, c, d; };
struct BeaS { BeaE e[9]; u8 f48, f49, f4a; s16 f4c, f4e; };
void func_020bea60(BeaS* p)
{
    p->f48 = 0;
    p->f49 = 0;
    p->f4a = 0;
    p->f4c = 0;
    p->f4e = 0;
    for (s32 i = 0; i < 9; i++) {
        p->e[i].c = 0;
        p->e[i].d = 0;
        p->e[i].a = 0;
        p->e[i].b = 0;
    }
}

// rom: 0x020bef68 func_020bef68
s32 func_020bef68(s32 a, s32 b, s32 lo, s32 hi)
{
    s32 d = hi - lo;
    if (d < 0) {
        s32 t = lo;
        lo = hi;
        hi = t;
        d = t - lo;
    }
    if (b < lo)
        b += d;
    else if (b >= hi)
        b -= d;
    return b;
}

// rom: 0x020bf45c func_020bf45c
void func_020bf45c(u32 bit)
{
    if (bit == 0)
        return;
    func_0201ad50(0);
    g_02183d60[2] &= ~bit;
}

// rom: 0x020bf4e4 NNS_Snd_unknown_020bf4e4
asm u32 NNS_Snd_unknown_020bf4e4(s32 i)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    mov r0, #1
    mov r0, r0, lsl r4
    bl func_020bf418
    cmp r0, #0
    moveq r0, #0
    ldmeqfd sp!, {r4, pc}
    mov r0, #0x14
    mul r0, r4, r0
    ldr r2, =0x2183d6c
    mov r1, #0
    str r4, [r2, r0]
    add r0, r2, r0
    str r1, [r0, #8]
    ldmia sp!, {r4, pc}
}

// rom: 0x020bf66c NNS_Snd_unknown_020bf66c
void NNS_Snd_unknown_020bf66c(u8* p)
{
    if (*(u32*)(p + 8) == 0)
        return;
    func_0201accc(1 << *(u32*)p, 0, 0, 0);
    *(u32*)(p + 8) = 0;
}

// ---------------------------------------------------------------------------------------------
// Restored from git after the file was overwritten with a different range's content.
// These back MATCH/NEAR rows in docs/decomp/regiona20.tsv that had lost their source.

// rom: 0x20bf9dc func_020bf9dc
void func_020bf9dc(void* p, u32 tracks, s32 pan)
{
    u8* volatile* h = (u8* volatile*)p;
    if (*h)
        func_0201ac60((*h)[0x3c], tracks, pan);
}

// rom: 0x20bf9fc func_020bf9fc
void func_020bf9fc(void* p, s32 tempo)
{
    u8* volatile* h = (u8* volatile*)p;
    if (*h)
        func_0201ac18((*h)[0x3c], tempo);
}