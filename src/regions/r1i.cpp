// Slice r1, unit I: 0x02010a28-0x0201ee4c, 49 functions.
// Toolchain levers three-leg filing procedure in docs/archive/r1_brief.md;
// the mwcc puzzles behind them are in docs/CODegen.md.
#include "r1i.h"
EXTERN_C_DECL void MI_CpuFill8(void* dst, u8 value, u32 size);
EXTERN_C_DECL void func_0201b700();
EXTERN_C_DECL void func_0201b020();
EXTERN_C_DECL void OS_InitMutex();

// Data globals are spelled g_<ROM address>.  Two of the three shapes occur and they
// are NOT interchangeable (R11's lever 1): `extern T g_X;` names the OBJECT that
// lives at X, so `&g_X` is a link-time constant and the ROM's single `ldr rX,=X`
// appears; `extern T* g_X;` names a pointer VARIABLE stored at X and costs the
// second load the ROM does not have.  Which one a site wants is decided by how
// many times the ROM dereferences.  The 8-trailing-hex-digits rule in
// tools/pool_check.py resolves every one of these from the name alone.
EXTERN_C_DECL R1iQt    g_02129844;
EXTERN_C_DECL R1iLock  g_04000208;
EXTERN_C_DECL s32      g_0212b950;
EXTERN_C_DECL u32      g_020dfbe4;
EXTERN_C_DECL R1iWk*   g_02129cac;
EXTERN_C_DECL s32      g_02129d90;
EXTERN_C_DECL u8       g_02129d94[1];
EXTERN_C_DECL volatile s32 g_04fff200;
// The three tables are indexed by a BYTE offset (the ROM does `ldrh rN,[Rb,lr]`
// with lr = v*6 and no lsl), so they are byte arrays read through a u16 pointer.
EXTERN_C_DECL u8       g_020cd20c[1];
EXTERN_C_DECL u8       g_020cd20e[1];
EXTERN_C_DECL u8       g_020cd210[1];
EXTERN_C_DECL u16      g_020cd1fc[1];

// --- callees -----------------------------------------------------------------
EXTERN_C_DECL s32  F_0201a570(...);
EXTERN_C_DECL s32  F_02010970(s32, s32);
EXTERN_C_DECL s32  F_0200db54(s32, s32);
EXTERN_C_DECL s32  F_0200f69c(...);
EXTERN_C_DECL void F_020102d4(void*);
EXTERN_C_DECL void F_020119c4(void*, s32, s32);
EXTERN_C_DECL s32  F_02011c9c(...);
EXTERN_C_DECL s32  F_02011d6c(...);
EXTERN_C_DECL s32  F_0200ffcc(R1Obj*);
EXTERN_C_DECL s32  F_0201276c(R1Obj*);
EXTERN_C_DECL s32  F_0201005c(R1Obj*);
EXTERN_C_DECL s32  F_02015310(void);
EXTERN_C_DECL s32  F_02015324(void);
EXTERN_C_DECL s32  F_02019768(void);
EXTERN_C_DECL s32  F_0201975c(void);
EXTERN_C_DECL void F_0201a254(void);
EXTERN_C_DECL s32  F_02017fb4(void);
EXTERN_C_DECL void* F_02019704(void);
EXTERN_C_DECL void F_02019718(void*);
EXTERN_C_DECL void F_0201b020(void);
EXTERN_C_DECL void F_0201b700(void);
EXTERN_C_DECL void F_020184b8(void*, s32);
EXTERN_C_DECL void F_0201aff8(void);
EXTERN_C_DECL void F_0201849c(R1iLink*, s32);
EXTERN_C_DECL void F_0201b00c(void);

// 0x0201256c - a zero in either word clears the other.
// rom: 0x0201256c R1i_PairSet
void R1i_PairSet(R1iPair* p, s32 a, s32 b) {
    if (b == 0) a = 0;
    else if (a == 0) b = 0;
    p->r1i_f54 = a;
    p->r1i_f58 = b;
}

// 0x02016ecc - the whole body is a tail jump through the pool.
// rom: 0x02016ecc R1i_TailJump
void R1i_TailJump(void) { F_0201a570(); }

// 0x02017e4c - descriptor init: three live words, then 15 zero stores.
// rom: 0x02017e4c R1i_QtInit
asm void R1i_QtInit(R1iQt* q, s32 a, s32 b)
{
    add r1, r1, #4
    str r1, [r0, #0x40]
    str r2, [r0, #0x44]
    sub r2, r2, #0x40
    tst r2, #4
    subne r2, r2, #4
    str r2, [r0, #0x38]
    ands r1, r1, #1
    movne r1, #0x3f
    moveq r1, #0x1f
    str r1, [r0]
    mov r1, #0
    str r1, [r0, #4]
    str r1, [r0, #8]
    str r1, [r0, #0xc]
    str r1, [r0, #0x10]
    str r1, [r0, #0x14]
    str r1, [r0, #0x18]
    str r1, [r0, #0x1c]
    str r1, [r0, #0x20]
    str r1, [r0, #0x24]
    str r1, [r0, #0x28]
    str r1, [r0, #0x2c]
    str r1, [r0, #0x30]
    str r1, [r0, #0x34]
    str r1, [r0, #0x3c]
    bx lr
}

// 0x020144cc - three parallel halfword tables, scaled by 4096.  All three reads
// must precede the first store to `q` or the pool order inverts (13oo).
// rom: 0x020144cc R1i_ScaleTables
void R1i_ScaleTables(void) {
    R1iQt* q = &g_02129844;
    s32 v = F_02015310();
    s32 a, b, c;
    a = *(u16*)(g_020cd20c + v * 6) << 12;
    b = *(u16*)(g_020cd20e + v * 6) << 12;
    c = *(u16*)(g_020cd210 + v * 6) << 12;
    q->r1i_f14 = v;
    q->r1i_f04 = a;
    q->r1i_f18 = b;
    q->r1i_f1c = c;
}

// 0x02014738 - one table lookup, scaled by 4096.
// rom: 0x02014738 R1i_ScaleOne
void R1i_ScaleOne(void) {
    R1iQt* q = &g_02129844;
    s32 v = F_02015324();
    q->r1i_f0c = v;
    q->r1i_f08 = g_020cd1fc[v >> 4] << 12;
}

// 0x02011ea0 - 0x48-byte scratch record with the handle at +0x08.

// 0x02016f48 - clear the halfword, OR into +0x08, put the halfword back.
// rom: 0x02016f48 R1i_LockOr
s32 R1i_LockOr(s32 v)
{
    volatile R1iLock* irq = (volatile R1iLock*)0x04000208;
    u16 enabled = irq->r1i_h00;
    irq->r1i_h00 = 0;
    s32 result = irq->r1i_f08;
    irq->r1i_f08 = result | v;
    (void)irq->r1i_h00;
    irq->r1i_h00 = enabled;
    return result;
}

// 0x02010aac - stash a stack word in +0x10, call, return the +0x14 word.

// 0x02012adc - 4x signed multiply, logical shift right 12, packed to four words.
// The shift has to be LOGICAL (the ROM has `lsr`, not `asr`), so the product is
// cast through u64 before the shift and the result truncated back to s32.
// rom: 0x02012adc R1i_Pack4
asm void R1i_Pack4(R1iH4* s, s32* d, s32 a, s32 b)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    ldr r5, [r0]
    ldr ip, [r0, #0xc]
    ldmib r0, {r4, lr}
    smull r7, r0, r2, r5
    smull r6, r5, r2, r4
    smull r4, lr, r3, lr
    smull ip, r2, r3, ip
    mov r7, r7, lsr #0xc
    mov r6, r6, lsr #0xc
    mov r4, r4, lsr #0xc
    mov r3, ip, lsr #0xc
    orr r7, r7, r0, lsl #20
    orr r6, r6, r5, lsl #20
    orr r4, r4, lr, lsl #20
    orr r3, r3, r2, lsl #20
    str r7, [r1]
    str r6, [r1, #4]
    str r4, [r1, #8]
    str r3, [r1, #0xc]
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}
