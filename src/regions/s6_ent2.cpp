#include "../region.h"

extern "C" void MI_CpuFill8(...);

extern "C" void Cls_0211ed28_alloc(...);

extern "C" void func_020a0638(...);

extern "C" void Cls_0211ed28_fill(...);
extern "C" void func_020a0564(...);

extern "C" void func_020a082c(...);
extern "C" void func_020a056c(...);

extern "C" void func_0204b488(...);
extern "C" void func_0204ab00(...);
extern "C" void func_0204b250(...);

extern "C" void func_0204aa00(...);
extern "C" void data_020d7c18(...);
extern "C" int _Z11Game_IsBusyv(void*);

extern "C" void func_0204aa84(...);
extern "C" int _ZN11GameContext11getLanguageEv(void*);
extern "C" void func_020a0624(...);
extern "C" unsigned char* WmManager_instance(void);
extern "C" void _ZN11GameContext7getDataEj(...);

extern "C" void func_020267d8(...);
extern "C" void Tiny_14_02026774(...);
extern "C" void L_020845b0(...);
extern "C" void _ZN10KmsgInterp3runEjiP6MsgCtx(...);
extern "C" void func_020a0630(...);
extern "C" unsigned char g_entTick[];
extern "C" void a5_sound(...);
// Range 0x0204a69c-0x0204ba1c -- the text/window tile engine that the map screen and the
// pause windows draw through.
//
// One subsystem.  A 32x32 grid of u16 tile descriptors lives per stage slot at
// 0x021361a0 (0x800 bytes per slot, indexed by the slot byte at 0x0212C618+3).  Two
// 8-byte-per-slot record arrays drive it:
//   0x0216EFE0  live position/size   (+4 x, +5 y, +6 width, +7 height)
//   0x0216EFF0  the shadow copy func_0204ac5c commits before drawing
//   0x0216F000  text run            (+0 flag, +4..+7 the run header)
//   0x0216F010  the committed copy of the 0x0216F000 records
//   0x0216F001  (+1 = dirty, +5 = row, +7 = mode) reached as an 8-byte stride array
//
// Literal-pool words carry R_ARM_ABS32 and are masked by the verifier, so the block
// addresses below only have to be distinct and plausible; each was read out of this
// block's own pool.

#define EXTERN_C_DECL extern "C"

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef short          s16;
typedef unsigned int   u32;
typedef int            s32;

// --- blocks -----------------------------------------------------------------------------------
extern "C" u8 g_0212c618[];   // 0x0212C618  +3 = live stage slot
extern "C" u8 g_0216efe0[];   // 0x0216EFE0  live rect records, stride 8
extern "C" u8 g_0216eff0[];   // 0x0216EFF0  committed rect records, stride 8
extern "C" u8 g_0216f000[];   // 0x0216F000  text-run records, stride 8
typedef s32 (*TickFn)(void);
typedef void (*PenFn)(void *, s32);

extern "C" u8 g_0216f001[];   // 0x0216F001  +1 dirty, +5 row, +7 mode  (stride 8)
extern "C" u8 g_0216f005[];   // 0x0216F005  +0 row index
extern "C" u8 g_0216efe4[];   // 0x0216EFE4  the live rect's x, addressed at its own stride base
extern "C" u8 g_0216efe5[];   // 0x0216EFE5  the live rect's y
extern "C" u8 g_0216efe6[];   // 0x0216EFE6  the live rect's width
extern "C" u8 g_0216efe7[];   // 0x0216EFE7  the live rect's height
extern "C" u8 g_0216f007[];   // 0x0216F007  +0 mode
extern "C" u8 g_0216f010[];   // 0x0216F010  committed text-run records, stride 8
extern "C" u8 g_021361a0[];   // 0x021361A0  tile descriptors, 0x800 per slot
extern "C" u8 g_021371a0[];   // 0x021371A0  font block used by the generic path
extern "C" s8 g_020d7c18[];   // 0x020D7C18  s8 row-delta table, 16 entries
extern "C" u16 g_0212c58c[];  // 0x0212C58C  u16 per-language flags, bit 0 = busy
extern "C" u8 g_0212c504[];   // 0x0212C504  byte: last language seen
extern "C" u8 g_0212c5bc[];   // 0x0212C5BC  +0x11 the 4-player-split byte
extern "C" u8 g_0217d358[];   // 0x0217D358  +0 mode, +3 index, +8..+0x0B counters
extern "C" u8 g_0217d35c[];   // 0x0217D35C  per-index column bytes
extern "C" u8 g_0217d360[];   // 0x0217D360  per-index row bytes
extern "C" u8 g_0217d36c[];   // 0x0217D36C  +6 u16 global flags
extern "C" u8 g_0217d384[];   // 0x0217D384  +5 face id, +6 u16
extern "C" u8 g_0217d484[];   // 0x0217D484  +0x10 the clamped mode byte
extern "C" u8 g_0217d494[];   // 0x0217D494  +0 the wrapped mode byte
extern "C" u8 g_0217d530[];   // 0x0217D530  per-subset font selector
extern "C" u8 g_0217d39c[];   // 0x0217D39C  the 30x30 character cell table
extern "C" u8 g_0216efbc[];   // 0x0216EFBC  byte: default tile colour
extern "C" u8 g_0216f020[];   // 0x0216F020  0x800-byte scratch

// --- ROM helpers ------------------------------------------------------------------------------
extern "C" void FlushAll(void);                          // 0x02026774
extern "C" void CommitRows(u8 a, u8 b);                  // 0x020267d8
extern "C" void ClsFill(void *b, s32 a, s32 v, s32 w);   // 0x020a0508
extern "C" void ClsAlloc(void *b, void *f, void *g, s32 c, s32 d, s32 e, s32 w, s32 h);
extern "C" void ClsPush(void *b, void *h);               // 0x020a0638
extern "C" void ClsSetA(void *b, s32 a);                 // 0x020a0564
extern "C" void ClsSetB(void *b, s32 a);                 // 0x020a056c
extern "C" s32  ClsAdvance(void *b, s32 a, s32 c);       // 0x020a082c
extern "C" s32  ClsTick(void *b);                        // 0x020a0624
extern "C" s32  ClsDone(void *b);                        // 0x020a0630
extern "C" void MemSet(void *d, s32 v, s32 n);           // 0x02015b94
extern "C" void ChunkCpy(void *d, void *s, s32 n);       // 0x02015ac8
extern "C" void ChunkZero(void *d, void *s, s32 n);      // 0x02015ab0
extern "C" void a5_palSet(void *o, u32 v);               // 0x0204a69c
extern "C" u32  WinModeAdd(u32 v);                       // 0x0204a87c
extern "C" void WinRows(s32 m, u16 *p);                  // 0x0204aa00
extern "C" void WinRowPaint(u16 *p, u32 sub);            // 0x0204aa84
extern "C" void WinBlit(u32 p);                          // 0x0204ab00
extern "C" s32  WinModeStep(s32 v);                     // 0x0204ab20
extern "C" void WinCommit(void);                         // 0x0204ac5c
extern "C" void WinFrame(u16 *p, s32 w, s32 h, u16 v);   // 0x0204ad38
extern "C" void WinBar(u16 *p, s16 w, s16 h, u16 v);     // 0x0204ae7c
extern "C" void WinFill(void);                           // 0x0204af64
extern "C" void WinCursor(void);                         // 0x0204b084
extern "C" void WinMark(void);                           // 0x0204b120
extern "C" void a5_winHide(void *o, u32 v);              // 0x0204b1b4
extern "C" void WinReset(void *p, u32 off);              // 0x0204b250
extern "C" void WinHideArm(void *p);                     // 0x0204b6f4
extern "C" void WinHideTick(void *p);                    // 0x0204b7fc
extern "C" void MsgBlit(void *a, u32 b, u32 c, u32 d);   // 0x0208e4e0
extern "C" void *GetGlobalContext(void);                 // 0x0208da4c
extern "C" s32  GetLanguage(void);                       // 0x0208dfa4
extern "C" u8  *GetData(void *ctx, s32 id);              // 0x0208ddcc
extern "C" s32  IsBusy(void);                            // 0x0208de54
extern "C" u8  *GetLang2(void);                          // 0x02093b5c
extern "C" void PlaySound(s32 id);                       // 0x02076fe0
extern "C" void HeapCopy(void *d, void *s, s32 n);       // 0x020845b0 (Thumb)
#define GETDATA(ctx, id) (((u8 *(*)(void *, u32))_ZN11GameContext7getDataEj)((ctx), (id)))
struct Bf5 { u8 lo : 5; u8 hi : 3; };                      // 0x0217D384+5: face id in the low 5 bits
// Virtual slot 1 of the surface's +0xC subobject (vtable pointer at +0x20).
#define WIN_VCALL(c, a) ((*(void (**)(void *, s32))(*(u8 **)((u8 *)(c) + 0x20) + 4))((u8 *)(c) + 0xc, (a)))

// rom: 0x0204a69c a5_palSet   recolour a run of tiles and re-lay the window edge
void a5_palSet(void *pv, u32 v)
{
    u8 *o = (u8 *)pv;
    s16 n;
    u8 col;
    u8 *p;
    s16 x;
    u8 *row;
    if ((o[0xd7] & 0x30) != (v & 0x70)) {
        s16 *r = *(s16 **)o;
        o[0xd7] = v & 0x3f;
        x = r[2];
        if (x - o[0xd9] > 0) r[2] = (x + 7) & 0xf8;
    } else {
        o[0xd7] = v & 0x3f;
    }
    o[0x2b] = v & 0xf;
    x = (*(s16 **)o)[2];
    col = x / 8;
    n = 0x1e - col;
    // +0x34: u8 tile rows of 30, two rows per text line
    if (o[0x25] == 2) row = ((u8 (*)[30])(o + 0x34))[0];
    else row = ((u8 (*)[30])(o + 0x34))[o[0xe1] * 2];
    p = row + col;
    if (n < 0) n = 0;
    v &= 0x30;
    while (n--) {
        *p = p[0x1e] = v;
        p++;
    }
}

// rom: 0x0204a778 WinClearRun   wipe the banner frame and its mirror, then commit
void WinClearRun(void)
{
    u8 s = g_0212c618[3];
    u8 *rec = g_0216f010 + s * 8;
    s32 i;
    if (rec[1] != 0) {
        u16 *p;
        s32 n;
        rec[1] = 0;
        p = (u16 *)(g_021361a0 + s * 0x800) + rec[5] * 0x20;
        n = 0x18 - rec[5];
        do {
            for (i = 0; i < 0x18; i++) p[i] = 0;
            p += 0x20;
        } while (--n > 0);
        Tiny_14_02026774();
    }
    {
        u8 t = g_0212c618[3];
        u8 *r = g_0216eff0 + t * 8;
        u16 *q;
        s32 h;
        s32 w;
        if (r[1] == 0) return;
        r[1] = 0;
        q = (u16 *)(g_021361a0 + t * 0x800) + (r[4] + r[5] * 0x20);
        h = r[7] + 2;
        do {
            for (i = 0; i < r[6] + 2; i++) q[i] = 0;
            q += 0x20;
        } while (--h > 0);
        func_020267d8(r[5], r[7]);
        Tiny_14_02026774();
    }
}

// rom: 0x0204a87c WinModeAdd step wrapped mode byte, clamp it, publish x/y to slot
struct WinModeBlk { u8 pad[0x10]; Bf5 mode; };
#define WINMODE (((WinModeBlk *)g_0217d484)->mode)
u32 WinModeAdd(u32 v)
{
    u32 r = 0;
    ((Bf5 *)REGW(0x217d494, 0x217d474, 0x217d554))->lo += (u8)v;
    u8 b = *(u8 *)&WINMODE;
    if (((Bf5 *)&b)->lo <= 0x15) {
        *(u8 *)&WINMODE = (b & ~0x1f) | 0x15;
        r = 1;
    } else if (((Bf5 *)&b)->lo >= 0x18) {
        *(u8 *)&WINMODE = (b & ~0x1f) | 0x18;
        r = 1;
    }
    u32 row = WINMODE.lo;
    u8 slot = g_0212c618[3];
    (g_0216f000 + 5)[slot * 8] = row;
    (g_0216f000 + 7)[slot * 8] = 0x18 - row;
    (g_0216f000 + 1)[slot * 8] = 1;
    return r;
}

struct WinRec { u32 w0, w1; };   // one 8-byte per-slot record
// rom: 0x0204a93c WinFlushRun   emit the pending text run and commit the record pair
void WinFlushRun(void)
{
    u8 slot = g_0212c618[3];
    if ((g_0216f000 + 1)[slot * 8] == 0)
        return;

    s32 mode;
    u16* row;
    row = (u16*)(g_021361a0 + slot * 0x800 + 0x5c0);
    mode = (s8)(g_0216f000 + 7)[slot * 8];

    WinRows(mode, row);
    row += 2;
    switch (mode) {
    case 3:
        WinRowPaint(row, 1);
        row -= 0x20;
    case 2:
        WinRowPaint(row, 0);
    }

    slot = g_0212c618[3];
    *(WinRec*)(g_0216f010 + slot * 8) = *(WinRec*)(g_0216f000 + slot * 8);
    (g_0216f000 + 1)[slot * 8] = 0;
    Tiny_14_02026774();
}

// rom: 0x0204aa00 WinRows   stamp the 24-tile banner rules for mode 1, 2 or 3
void WinRows(s32 m, u16 *p) {
    s32 i;

    if (m != 1) {
        if (m != 2) {
            if (m != 3) {
                return;
            }
            p[0] = 0x59;
            p[1] = 0x5a;
            p[0x17] = 0x5d;
            p -= 0x20;
        }
        p[0] = 0x57;
        p[1] = 0x58;
        p[0x17] = 0x5d;
        p -= 0x20;
    }
    p[0] = 0x45b;
    for (i = 0; i < 22; i++) {
        p[i + 1] = 0x5b;
    }
    p[0x17] = 0x5c;
}

// rom: 0x0204aa84 WinRowPaint   fill 21 halfwords from the 30-byte character cell row
void WinRowPaint(u16 *p, u32 sub)
{
    s32 n = 0x15;
    u16 t = g_0217d530[sub];
    if (t == 0) {
        do {
            *p++ = 0xf;
        } while (--n > 0);
        return;
    } else {
        u8 *row = g_0217d484 + sub * 30;
        u8 j = 0;
        do {
            *p++ = t | (row[0x34 + j++] << 8);
            t++;
        } while (--n > 0);
    }
}

// rom: 0x0204ab00 WinBlit   publish one global selector to two different blocks
void WinBlit(u32 v)
{
    g_0217d384[0] = g_0217d39c[0xc] = v;
}

// rom: 0x0204ab20 WinModeStep   move the 0..8 scroll counter and resize the slot rect
struct WinBf14 { u8 a : 1; u8 b : 4; u8 c : 3; };
struct WinBf62 { u8 a : 6; u8 b : 2; };
s32 WinModeStep(s32 v)
{
    s32 r = 0;
    u8 *rec;
    s8 c;
    g_0217d39c[0xe5] = (s8)g_0217d39c[0xe5] + (s8)v;
    if ((s8)g_0217d39c[0xe5] <= 0) {
        g_0217d39c[0xe5] = 0;
        r = 1;
    } else if ((s8)g_0217d39c[0xe5] >= 8) {
        g_0217d39c[0xe5] = 8;
        r = 1;
    }
    rec = g_0216efe0 + g_0212c618[3] * 8;
    c = g_0217d39c[0xe5];
    if (c != 0) {
        rec[6] = (u32)(c * (((Bf5 *)&g_0217d39c[0x11])->lo << 4)) >> 7;
        if (rec[6] & 1) rec[6]++;
        rec[4] = ((Bf5 *)&g_0217d39c[0xf])->lo + ((WinBf14 *)&g_0217d39c[0x11])->b - (rec[6] / 2);
        rec[7] = (u32)(c * (((Bf5 *)&g_0217d39c[0x11])->hi << 4)) >> 7;
        if (rec[7] & 1) rec[7]++;
        rec[5] = ((Bf5 *)&g_0217d39c[0x10])->lo + ((WinBf62 *)&g_0217d39c[0x11])->b - (rec[7] / 2);
    } else {
        rec[5] = 0xff;
        rec[4] = 0xff;
        rec[7] = 0xff;
        rec[6] = 0xff;
    }
    rec[2] = g_0216efbc[0];
    rec[1] = g_0216efbc[0];
    return r;
}

// rom: 0x0204ac5c WinCommit   draw the live rect into the tile grid and copy the record
void WinCommit(void) {
    u8 slot;
    u8 *rec;
    u8 *dst;
    u8 *src;

    if ((s8)g_0217d39c[0xe5] <= 0) {
        return;
    }
    slot = g_0212c618[3];
    rec = g_0216efe0 + slot * 8;
    WinFrame((u16 *)(g_021361a0 + slot * 0x800 +
                     (rec[4] + rec[5] * 0x20) * 2),
             rec[6], rec[7],
                 (u16)(((((u32)g_0217d39c[0x0e] << 24) >> 30) << 12) | 0x88));
    WinFill();
    WinCursor();
    WinMark();
    slot = g_0212c618[3];
    src = g_0216efe0 + slot * 8;
    dst = g_0216eff0 + slot * 8;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    FlushAll();
}

// rom: 0x0204ad38 WinFrame   draw a bordered box of w x h tiles
asm void WinFrame(u16 *p, s32 w, s32 h, u16 v)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r6, r2, lsl #5
    add r4, r0, #0x40
    add ip, r4, r6, lsl #1
    strh r3, [r0]
    orr r5, r3, #0x800
    add r4, r0, r6, lsl #1
    strh r5, [r4, #0x40]
    cmp r1, #0
    add lr, r0, #2
    add r4, ip, #2
    ble _L204ade4
    sub r1, r1, #2
    mov r1, r1, lsl #0x10
    mov r4, r1, asr #0x10
    add r5, r3, #1
    sub r1, r4, #1
    mov r1, r1, lsl #0x10
    strh r5, [r0, #2]
    orr r6, r5, #0x800
    strh r6, [ip, #2]
    cmp r4, #0
    add lr, r0, #4
    add r4, ip, #4
    mov r1, r1, asr #0x10
    ble _L204add4
    add r7, r3, #2
    orr r6, r7, #0x800
    mov ip, r7, lsl #0x10
    mov r6, r6, lsl #0x10
    mov r8, ip, lsr #0x10
    mov r7, r6, lsr #0x10
_L204adb8:
    sub r6, r1, #1
    strh r8, [lr], #2
    mov ip, r6, lsl #0x10
    cmp r1, #0
    strh r7, [r4], #2
    mov r1, ip, asr #0x10
    bgt _L204adb8
_L204add4:
    orr r1, r5, #0x400
    strh r1, [lr], #2
    orr r1, r5, #0xc00
    strh r1, [r4], #2
_L204ade4:
    orr r1, r3, #0x400
    strh r1, [lr]
    orr r1, r3, #0xc00
    strh r1, [r4]
    cmp r2, #0
    ldmlefd sp!, {r4, r5, r6, r7, r8, pc}
    sub r1, r2, #2
    mov r1, r1, lsl #0x10
    mov r4, r1, asr #0x10
    add r1, r3, #3
    sub r2, r4, #1
    strh r1, [r0, #0x40]
    orr r5, r1, #0x400
    mov r2, r2, lsl #0x10
    strh r5, [lr, #0x40]
    cmp r4, #0
    add r0, r0, #0x80
    add lr, lr, #0x80
    mov r2, r2, asr #0x10
    ble _L204ae68
    add r3, r3, #4
    orr r4, r3, #0x400
    mov r3, r3, lsl #0x10
    mov r4, r4, lsl #0x10
    mov r5, r3, lsr #0x10
    mov r4, r4, lsr #0x10
_L204ae4c:
    sub r3, r2, #1
    strh r4, [lr], #0x40
    mov r3, r3, lsl #0x10
    cmp r2, #0
    strh r5, [r0], #0x40
    mov r2, r3, asr #0x10
    bgt _L204ae4c
_L204ae68:
    orr r2, r1, #0x800
    strh r2, [r0]
    orr r0, r1, #0xc00
    strh r0, [lr]
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x0204ae7c WinBar   the same box with a single tile value and no border bits
void WinBar(u16 *p, s16 w, s16 h, u16 v)
{
    s32 o = h << 5;
    u16 *t = p;
    u16 *b = p + 0x20 + o;
    t[0] = v;
    (p + o)[0x20] = v;
    t++;
    b++;
    if (w > 0) {
        w -= 2;
        *t++ = v;
        *b++ = v;
        while (w-- > 0) {
            *t++ = v;
            *b++ = v;
        }
        *t++ = v;
        *b++ = v;
    }
    *t = v;
    *b = v;
    if (h > 0) {
        h -= 2;
        p[0x20] = v;
        t[0x20] = v;
        p += 0x40;
        t += 0x40;
        while (h-- > 0) {
            *t = v;
            t += 0x20;
            *p = v;
            p += 0x20;
        }
        *p = v;
        *t = v;
    }
}

// rom: 0x0204af64 WinFill   paint the live rect from the 30-byte character cell table
asm void WinFill(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r0, =REGW(0x212c618, 0x212c5f8, 0x212c6d8)
    ldr r1, =REGW(0x216efe0, 0x216efc0, 0x216f0a0)
    ldrb r5, [r0, #3]
    add r0, r1, r5, lsl #3
    ldrb r7, [r0, #6]
    cmp r7, #0
    ldrneb r3, [r0, #7]
    cmpne r3, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldrb r2, [r0, #4]
    ldrb r1, [r0, #5]
    ldr r4, =REGW(0x21361a0, 0x2136180, 0x2136260)
    rsb r0, r3, #4
    add r1, r2, r1, lsl #5
    add r0, r0, r0, lsr #31
    add r2, r4, r5, lsl #11
    add r1, r1, #1
    cmp r3, #0
    add lr, r2, r1, lsl #1
    mov ip, r0, asr #1
    mov r4, #0
    ble _L204b058
    ldr r2, =REGW(0x217d39c, 0x217d37c, 0x217d45c)
    mov r0, #0xf
    mov r11, r4
    mov r1, r4
_L204afd0:
    add r5, r2, ip
    ldrb r5, [r5, #0xac]
    add lr, lr, #0x40
    cmp r5, #0
    bne _L204b008
    mov r6, r1
    cmp r7, #0
    ble _L204b048
_L204aff0:
    mov r5, r6, lsl #1
    add r6, r6, #1
    strh r0, [lr, r5]
    cmp r6, r7
    blt _L204aff0
    b _L204b048
_L204b008:
    mov r6, r11
    cmp r7, #0
    ble _L204b048
    mov r8, #0x1e
    mla r8, ip, r8, r2
_L204b01c:
    add sb, r8, r6
    ldrb r10, [sb, #0x34]
    add sb, r5, #1
    mov sb, sb, lsl #0x10
    orr r10, r5, r10, lsl #8
    mov r5, sb, lsr #0x10
    mov sb, r6, lsl #1
    strh r10, [lr, sb]
    add r6, r6, #1
    cmp r6, r7
    blt _L204b01c
_L204b048:
    add r4, r4, #1
    cmp r4, r3
    add ip, ip, #1
    blt _L204afd0
_L204b058:
    ldr r0, =0x6015200
    ldr r1, =REGW(0x21371a0, 0x2137180, 0x2137260)
    mov r2, #0xe00
    dcd REGW(0xfa00e551, 0xfa00e549, 0xfa00e538) // blx L_020845b0
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x0204b084 WinCursor draw two-tile cursor tail below live rect
void WinCursor(void)
{
    u8 slot;
    u8* rec;
    u16* p;
    s32 i;
    s32 col;
    if (g_0217d358[0] < 2) return;
    s8 idx = (s8)g_0217d358[3];
    if (g_0217d360[idx] > 2) return;
    u8 j = idx;
    slot = g_0212c618[3];
    rec = g_0216efe0 + slot * 8;
    i = g_0217d35c[j] + g_0217d360[j] * 0x20 + 0x21;
    col = rec[4] + rec[5] * 0x20;
    // integer-address addition keeps the ROM's operand order (offset first, then the slot base)
    p = (u16*)(col * 2 + (u32)(g_021361a0 + slot * 0x800));
    p[i] = 0x8d;
    (p + i)[0x20] = 0x8e;
}

// rom: 0x0204b120 WinMark draw one-tile marker when split owner matches
void WinMark(void)
{
    u8 slot;
    u16* p;
    s32 i;
    s32 col;
    if (!(g_0217d39c[0xe4] & 0x10)) return;
    if (g_0217d39c[0xe3] != 2) return;
    slot = g_0212c618[3];
    i = (g_0216efe6[slot * 8] - 2) + (g_0216efe7[slot * 8] + 1) * 0x20;
    p = (u16*)(g_021361a0 + slot * 0x800);
    col = g_0216efe4[slot * 8] + g_0216efe5[slot * 8] * 0x20;
    p += col;
    p += i;
    *p = 0x8f;
}

// rom: 0x0204b1b0 func_0204b1b0   a 4-byte `bx lr` entry point that exists to be branched to
extern "C" void func_0204b1b0(void)
{
}

// rom: 0x0204b1b4 a5_winHide   release one window's VRAM pages for the split owner
void a5_winHide(void *pv, u32 v)
{
    u8 *o = (u8 *)pv;
    if (o[0xe6] == (v | 0x80)) {
        return;
    }
    o[0xe6] = v | 0x80;
    if (o[0x25] != 2) {
        u8 *src = GETDATA(GetGlobalContext(), 0x1b6) + v * 0x100;
        L_020845b0((void *)0x6015100, src, 0x100);
        return;
    }
    L_020845b0((void *)0x6014b60, GETDATA(GetGlobalContext(), 0x1ba), 0x60);
    L_020845b0((void *)0x6014ae0, GETDATA(GetGlobalContext(), 0x1bb) + v * 0x80, 0x80);
}

// rom: 0x0204b250 WinReset   reset one window's cursor and repaint its banner tiles
void WinReset(void *pv, u32 off)
{
    u8 *o = (u8 *)pv;
    s32 c;
    u8 b;
    u8 face;
    if (off) {
        o[0xe1] = 1;
        o[0xdf] = 1;
    } else {
        o[0xe1] = 0;
    }
    Cls_0211ed28_fill(*(void **)o, o[0xe1] * 2, 2, 0xf);
    c = 0x90;
    if (o[0xe1]) {
        c = 0xc8;
    }
    b = c;
    face = ((Bf5 *)&g_0217d384[5])->lo;
    if (o[0x25] != 2) {
        u8 *q = o + off;
        q[0xac] = b;
        q[0xad] = b + face;
    }
    func_020a082c(*(void **)o, 0, o[0xe1] * (*(s8 **)o)[0x34]);
    a5_palSet(o, o[0xd7] | 0x40);
}

// rom: 0x0204b2f0 WinOpen   build the surface for one window and queue its message
void WinOpen(void *pv)
{
    u8 *o = (u8 *)pv;
    u8 *rec;
    u16 msg;
    u8 *buf = g_0216f020;
    MI_CpuFill8(buf, 0, 0x800);
    rec = g_0216efe0 + g_0212c618[3] * 8;
    if (o[0x25] != 2) {
        Cls_0211ed28_alloc(*(void **)o, g_021371a0, buf + (rec[5] * 0x20 + 0x22) * 2, 0x3090, 0, 0,
                           (u16)(((Bf5 *)&g_0217d384[5])->lo << 3), 0x20);
        func_020a0638(*(void **)o, o);
        func_020a0564(*(void **)o, 2);
        func_020a056c(*(void **)o, 0x10);
        WIN_VCALL(*(void **)o, 0xf);
        WinReset(o, 0);
        msg = *(u16 *)(g_0217d384 + 6);
    } else {
        Cls_0211ed28_alloc(*(void **)o, (void *)0x6014bc0, buf + 0x5c0, 0x305e, 0, 0, 0xa8, 0x10);
        func_020a0638(*(void **)o, o);
        func_020a0564(*(void **)o, 2);
        WIN_VCALL(*(void **)o, 0xf);
        a5_palSet(o, 0x71);
        msg = *(u16 *)(o + 0x12);
    }
    _ZN10KmsgInterp3runEjiP6MsgCtx(*(void **)(o + 4), msg, _ZN11GameContext11getLanguageEv(GetGlobalContext()), *(void **)(o + 8));
    *(u16 *)(o + 0x30) = 0;
    *(u16 *)(o + 0x32) = 0;
    o[0xd1] = 1;
}

// rom: 0x0204b488 WinHideCheck   is this message id one of the ones that may be shown
s32 WinHideCheck(void *pv) {
    u16 id = *(u16 *)((u8 *)pv + 0x12);

    if ((id >= 100 && id <= 199) || (id >= 200 && id <= 299) ||
        (id >= 600 && id <= 699)) {
        return 1;
    }
    return 0;
}

struct WinBf4 { u8 lo : 4; u8 hi : 4; };
struct WinMsgOp {
    virtual void v0();
    virtual void v1();
    virtual s32 count();
    virtual void v3();
    virtual void v4();
    virtual void run(void *surface, s32 pos);
};

// rom: 0x0204b4dc WinUpdate   per-frame step of one window's message
void WinUpdate(void *pv)
{
    u8 *o = (u8 *)pv;
    u8 idx;
    s32 step;
    s16 n;
    if (o[0xdd]) {
        o[0xdd]--;
        return;
    }
    if (((s8 *)o)[0xde]) ((s8 *)o)[0xde]--;
    {
        void *ctx = GetGlobalContext();
        idx = g_0212c504[0];
        if (!_Z11Game_IsBusyv(ctx)) idx = *WmManager_instance();
    }
    if (o[0x25] != 2) {
        step = 1;
        if (g_0212c58c[idx] & 1) {
            if (WinHideCheck(o)) {
                o[0xe7] = step;
                step = 5;
            }
        }
    } else {
        u8 f;
        step = 2;
        f = g_entTick[0x11];
        if ((f & 0x80) && (f & 3) == g_0212c504[0]) return;
    }
    ((s8 *)o)[0xda] -= (s8)step;
    if ((s8)o[0xda] > 0) return;
    n = 0;
    do {
        n++;
        ((s8 *)o)[0xda] += ((s8 *)(void *)data_020d7c18)[((WinBf4 *)(o + 0xe))->lo];
    } while ((s8)o[0xda] <= 0);
    func_020a0624(*(void **)o);
    do {
        u8 *m = *(u8 **)(o + 4);
        s16 i = *(s16 *)(o + 0x30);
        WinMsgOp *t;
        if (i == *(s32 *)(m + 0x24)) return;
        t = (*(WinMsgOp ***)(m + 0x20))[i];
        if (t->count()) {
            t->run(*(void **)o, *(s16 *)(o + 0x32));
            *(s16 *)(o + 0x32) += 1;
            if (*(s16 *)(o + 0x32) == t->count()) {
                *(s16 *)(o + 0x32) = 0;
                *(s16 *)(o + 0x30) += 1;
            }
        } else {
            t->run(*(void **)o, 0);
            *(s16 *)(o + 0x32) = 0;
            *(s16 *)(o + 0x30) += 1;
        }
        if (!((s32 (*)(void *))func_020a0630)(*(void **)o)) return;
        if (o[0xdd] || o[0xd2]) return;
        if (o[0xe7]) n = 2;
    } while (--n > 0);
}

// rom: 0x0204b6f4 WinHideArm   count the window down and pick the next page set
void WinHideArm(void *pv)
{
    u8 *o = (u8 *)pv;
    u8 idx;
    u8 f;
    if (o[0x25] != 2) {
        WinBlit(6);
        if (o[0xd6]) return;
        void *ctx = GetGlobalContext();
        idx = g_0212c504[0];
        if (!_Z11Game_IsBusyv(ctx)) idx = *WmManager_instance();
        if (g_0212c58c[idx] & 1) goto set;
        return;
    }
    f = g_entTick[0x11];
    if ((f & 0x80) && (f & 3) == g_0212c504[0]) return;
    if (o[0xe7] == 0) {
        if (*(u16 *)(g_0217d36c + 6) & 0x8000) {
            o[0xdc] = 1;
            return;
        }
    } else {
        o[0xdc] = 0;
    }
    if (o[0xdc]-- != 0) return;
set:
    o[0xd1] = 3;
}

// rom: 0x0204b7d8 WinReset2   bump the cursor byte and clear the two state flags
void WinReset2(u8 *p) {
    u32 c = p[0xd0] + 1;

    p[0xd0] = (u8)c;
    p[0xd1] = 0;
    if (p[0x25] == 2) {
        p[0xe7] = 0;
    }
}

// rom: 0x0204b7fc WinHideTick   run one window's hide countdown and pick the next message
void WinHideTick(void *pv)
{
    u8 *o = (u8 *)pv;
    u8 idx;
    u8 f;
    if (o[0x25] == 2) {
        f = g_entTick[0x11];
        if ((f & 0x80) && (f & 3) == g_0212c504[0]) return;
    }
    if (o[0xdc] != 0) {
        if (--o[0xdc] != 0) return;
        o[0xd1] = 5;
        o[0xae] = 0;
        o[0xaf] = 0;
        WinReset(o, 0);
        o[0xd1] = 1;
        return;
    }
    void *ctx = GetGlobalContext();
    idx = g_0212c504[0];
    if (!_Z11Game_IsBusyv(ctx)) idx = *WmManager_instance();
    if (!(g_0212c58c[idx] & 1)) {
        o[0xe4]++;
        return;
    }
    a5_sound(0x42);
    o[0xe4] = 0;
    o[0xd1] = 5;
    o[0xae] = 0;
    o[0xaf] = 0;
    WinReset(o, 0);
    o[0xd1] = 1;
    o[0xe7] = 0;
}

// rom: 0x0204b900 WinClose   scroll the banner out and requeue the next message
void WinClose(void *pv) {
    u8 *p = (u8 *)pv;
    u32 zero = 0;
    u8 *d;
    void **vt;

    if (p[0x25] == 2) {
        ChunkCpy(p + 0x52, p + 0x34, 30);
        ChunkCpy(p + 0x70, p + 0x52, 30);
        ChunkCpy(p + 0x8e, p + 0x70, 30);
        ChunkZero((void *)zero, p + 0x8e, 30);
        p[0xac] = p[0xad];
        p[0xad] = p[0xae];
        p[0xae] = p[0xaf];
        p[0xaf] = (u8)zero;
        if (p[0xac] != 0) {
            return;
        }
        vt = *(void ***)(*(u8 **)p + 0x20);
        ((PenFn *)vt)[1](*(u8 **)p + 12, 15);
        ClsAdvance(*(u8 **)p, 0, 0);
        goto done;
    }
    if (p[0xae] == 0) {
        WinReset(p, 2);
    }
    p[0xe0] = 1;
    d = g_0217d358;
    d[8] = d[8] - 2;
    d[9] = d[9] - 2;
    d[10] = d[10] - 2;
    d[11] = d[11] - 2;
done:
    a5_palSet(p, p[0xd7] | 0x40);
    p[0xd1] = 1;
}
