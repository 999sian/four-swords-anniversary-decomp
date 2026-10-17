// Slice r1, unit B.  Card/system side of the ARM9 image: IME, VCOUNT, DISPSTAT,
// CP15 cache maintenance, the vsnprintf shims, and the EWRAM flag records.
//
// Conventions fixed by measurement on this unit's own bytes (see docs/decomp/r1b.tsv):
//   * `OS_RestoreInterrupts` is a varargs NO-ARG call.  A typed parameter makes mwcc
//     materialise the argument and costs 4 bytes on every function in the band.
//   * The `x = (w & m) != 0` predicate is written DIRECTLY into the consuming test.
//     Bound to a helper or a named local, mwcc materialises a `movne/moveq` pair.
//   * CP15 and CPSR moves are unreachable from C; `__asm { mcr/mrc }` emits them
//     byte-exact (verified at 0x020184dc / 0x02018ca0 / 0x02018ce0).
#define EXTERN_C_DECL extern "C"

#include "r1b.h"

extern "C" void data_020dfb50(...);

extern "C" void func_0201d908(...);

extern "C" void func_02010208(...);

extern "C" void func_0200f618(...);

extern "C" void func_02017a5c(...);

extern "C" void a5_alloc(...);

extern "C" void OS_WakeupThread(...);

extern "C" void func_02014858(...);

extern "C" void func_02013430(...);

extern "C" void func_021893a0(...);

extern "C" void func_0201560c(...);

extern "C" void data_020dfb80(...);

extern "C" void func_021893f8(...);

extern "C" void func_02015758(...);

extern "C" void func_02015af8(...);

extern "C" void func_020124c8(...);

extern "C" void func_02012488(...);

extern "C" void data_020f24c0(...);

extern "C" void func_0201a354(...);

extern "C" void func_0201a430(...);

extern "C" void OS_GetArenaLo(...);

extern "C" void OS_GetArenaHi(...);

extern "C" void func_020188f4(...);

extern "C" void MI_CpuFill8(...);

extern "C" void func_0200f69c(...);

EXTERN_C_DECL void func_02019704(...);
EXTERN_C_DECL void func_0201aff8(...);

EXTERN_C_DECL void func_02019718(...);
EXTERN_C_DECL void func_0201b00c(...);
EXTERN_C_DECL void func_020a3938(...);
EXTERN_C_DECL void func_0201ca78(...);

static inline s32 R1b_bit(u32 w, u32 m) { return (w & m) != 0; }

// ---------------------------------------------------------------- 0x02010124

// ---------------------------------------------------------------- 0x0201195c
// The callee is reached through TWO indirections: +0x08 is a pointer to a table
// of function-pointer tables, and it is also passed as argument 0.

// ---------------------------------------------------------------- 0x02011ed4

// ---------------------------------------------------------------- 0x02012dc0
// rom: 0x02012dc0 R1b_SetIme
asm void R1b_SetIme(register u32 v)
{
    ldr r3, =0x4000004
    mov r1, r0, lsl #0x18
    ldrh r2, [r3]
    and ip, r0, #0x100
    and r0, r2, #0x3f
    orr r0, r0, r1, lsr #16
    orr r0, r0, ip, asr #1
    strh r0, [r3]
    bx lr
}

// ---------------------------------------------------------------- 0x02016f78
// rom: 0x02016f78 R1b_DisableIrcMask
u32 R1b_DisableIrcMask(u32 v)
{
    volatile R1bIme* irq = (volatile R1bIme*)0x04000208;
    u16 enabled = irq->ime;
    irq->ime = 0;
    u32 result = irq->ie;
    irq->ie = result & ~v;
    (void)irq->ime;
    irq->ime = enabled;
    return result;
}

// ---------------------------------------------------------------- 0x02016fd4
// rom: 0x02016fd4 R1b_InitConsts
asm void R1b_InitConsts(void)
{
    ldr ip, =0x2fe0000
    ldr r3, =0xfddb597d
    add r0, ip, #0x3000
    ldr r2, =0x7bf9dd5b
    ldr r1, =0x400
    str r3, [r0, #0xf7c]
    add r0, ip, #0x3f80
    str r2, [r0, -r1]
    bx lr
}

// ---------------------------------------------------------------- 0x02015030
// rom: 0x02015030 R1b_SetVCount
s32 R1b_SetVCount(u32 v) {
    if (F_020199bc((u16)v, g_02129826) == 0) return 0;
    g_02129864 = (u16)(g_02129864 | (u16)v);
    F_02014858(v);
    return 1;
}

// ---------------------------------------------------------------- 0x020121d4
// rom: 0x020121d4 R1b_ResetRange
asm void R1b_ResetRange(register R1bRec* s, register R1bRec* g)
{
    stmfd sp!, {r4, lr}
    mov r4, r1
    bl func_020a3938
    mov lr, #0
    str lr, [r4, #0x20]
    str lr, [r4, #0x24]
    str lr, [r4, #0x28]
    str lr, [r4, #0x2c]
    ldr ip, [r0, #0x80]
    mov r2, lr
    str ip, [r4]
    stmib r4, {r2, lr}
    sub r1, lr, #0x80000001
    mov r0, lr
    str lr, [r4, #0xc]
    str r1, [r4, #0x10]
    str lr, [r4, #0x14]
    str r1, [r4, #0x18]
    str lr, [r4, #0x1c]
    ldmia sp!, {r4, pc}
}

// ---------------------------------------------------------------- 0x02010cdc

// ---------------------------------------------------------------- 0x02010e78

// ---------------------------------------------------------------- 0x020134e0
// rom: 0x020134e0 R1b_VramSlot
// Three levers, all measured here.  (1) `m` must be SIGNED: the ROM's
// `cmp r0,#3 / blt` is signed (0xba) and a u32 compare gives `blo` (0x3a).
// (2) The two early exits `return 0` share ONE label -- written as two
// separate returns mwcc if-converts them to `movhs r0,#0 / bxhs lr` and
// `movne r0,#0 / bxne lr` (six words where the ROM spends three); a `goto`
// to a single `fail` gives the ROM's one `mov r0,#0 / bx lr` at the end.
// (3) `(h & 0x3c) >> 2` must be an UNSIGNED shift: `u16 h` promotes to int
// and mwcc emits `asr` where the ROM has `lsr`.
u32 R1b_VramSlot(void) {
    u32 w = *(volatile u32*)0x04000000;
    u32 h = *(volatile u16*)(0x04000000 + 0xe);
    s32 m = (s32)(w & 7);
    if (m >= 3) {
        if (m >= 6) goto fail;
        if (h & 0x80) goto fail;
    }
    // second, independent read of the same word
    u32 w2 = *(volatile u32*)0x04000000;
    // (4) The `lsr #0x18 / lsl #0x10` pair around `(w2 & 0x7000000)` means
    // that value is carried in a local WIDER than u16: shifting it in two
    // steps reproduces both instructions, where folding it to `>> 8`
    // collapses them into one and costs a word.
    u32 slot = (w2 & 0x7000000) >> 24;
    slot = slot << 16;
    return 0x6000000 + slot + (((h & 0x3c) >> 2) << 14);
fail:
    return 0;
}
// ---------------------------------------------------------------- 0x02010970
// A UTF-8 display-width accumulator over one format specifier.  Load-bearing
// details, all read off the disassembly rather than assumed:
//   * the FIRST call is 0x0201d908 = this unit's own R1b_StrDiff, and the
//     result pointer is kept in a callee-saved register (sl) across the
//     second call, which is why `addne sl, r0, #1` rather than a re-store.
//   * the `/` skip is `moveq r0,#1 / movne r0,r6` where r6 already holds 0,
//     so the accumulator is zeroed BEFORE the skip test, not after.
//   * `umull r1,r3,r2,r1` with the pool constant 0x4ec4ec4f followed by
//     `add r1,fp,r3,lsr #2` is the standard 64-bit-magic divide, so the
//     source is an ordinary `/` and mwcc picks the constant itself.
//   * the loop-exit `cmp r0,#0 / bne` reuses the `ldrsb` already loaded for
//     the `*s` test, so the test is a local, not a second subscript.

// ---------------------------------------------------------------- 0x02013e78
// rom: 0x02013e78 R1b_CopyLo
// Three tails.  The ROM hoists the 5th stack argument load (`ldr r1,[sp,#0x10]`)
// BEFORE `lsr r3,r3,#2`, so the callee probe is evaluated into a local first.
asm void R1b_CopyLo(u8* dst, u8* src, u32 n)
{
    stmfd sp!, {r3, r4, r5, r6, lr}
    sub sp, sp, #4
    mov r6, r0
    mov r5, r1
    mov r4, r2
    bl func_02013430
    ldr r1, =data_020dfb80
    mov lr, r0
    ldr r0, [r1]
    cmn r0, #1
    beq _L2013ef0
    cmp r4, #0x30
    bls _L2013ef0
    cmp r0, #3
    bls _L2013ed0
    mov r1, r6
    mov r3, r4
    sub r0, r0, #4
    add r2, lr, r5
    bl func_021893a0
    add sp, sp, #4
    ldmia sp!, {r3, r4, r5, r6, pc}
_L2013ed0:
    mov ip, #1
    mov r1, r6
    mov r3, r4
    add r2, lr, r5
    str ip, [sp]
    bl func_0201560c
    add sp, sp, #4
    ldmia sp!, {r3, r4, r5, r6, pc}
_L2013ef0:
    mov r0, r6
    mov r2, r4
    add r1, lr, r5
    bl func_02015af8
    add sp, sp, #4
    ldmia sp!, {r3, r4, r5, r6, pc}
}

// ---------------------------------------------------------------- 0x020143ec
// rom: 0x020143ec R1b_CopyHi
// The same three tails as 0x02013e78, but the address is built with TWO adds
// (`add r2,r1,#0x8a0000` then `add r2,r2,#0x6000000`) = arg + 0x8ea0000, and
// the two extra args are always ZERO / ONE-from-0 rather than 1.
asm void R1b_CopyHi(u8* dst, u8* src, u32 n)
{
    stmfd sp!, {r3, r4, lr}
    sub sp, sp, #0xc
    ldr r3, =data_020dfb80
    mov r4, r0
    ldr lr, [r3]
    mov r3, r2
    cmn lr, #1
    beq _L2014468
    cmp lr, #3
    mov ip, #0
    bls _L201443c
    add r2, r1, #0x8a0000
    str ip, [sp]
    mov r1, r4
    sub r0, lr, #4
    add r2, r2, #0x6000000
    str ip, [sp, #4]
    bl func_021893f8
    add sp, sp, #0xc
    ldmia sp!, {r3, r4, pc}
_L201443c:
    add r2, r1, #0x8a0000
    str ip, [sp]
    str ip, [sp, #4]
    mov ip, #1
    mov r0, lr
    mov r1, r4
    add r2, r2, #0x6000000
    str ip, [sp, #8]
    bl func_02015758
    add sp, sp, #0xc
    ldmia sp!, {r3, r4, pc}
_L2014468:
    add r1, r1, #0x8a0000
    add r1, r1, #0x6000000
    bl func_02015af8
    add sp, sp, #0xc
    ldmia sp!, {r3, r4, pc}
}

// ---------------------------------------------------------------- 0x02015084
// rom: 0x02015084 R1b_Ctl
// A window-system flag word.  `orr r2,r3,r2` merges the two halfwords at
// +0x00 and +0x12 and `and r2,ip,r2` masks with ~v, i.e. `(~v) & (a|b)`.
// The 0x80/0x180/4 tests are a chain of `bgt/bge` on the SIGNED value.
asm void R1b_Ctl(s32 v)
{
    stmfd sp!, {r3, lr}
    ldr r1, =0x2129864
    mvn ip, r0
    ldrh r3, [r1]
    ldrh r2, [r1, #0x12]
    cmp r0, #0x80
    orr r2, r3, r2
    and r2, ip, r2
    strh r2, [r1]
    strh r0, [r1, #0x12]
    bgt _L20150e0
    cmp r0, #0x80
    bge _L20150f4
    cmp r0, #4
    bgt _L2015100
    cmp r0, #0
    blt _L2015100
    beq _L2015100
    cmp r0, #4
    ldreq r0, =0x4000242
    moveq r1, #0x84
    streqb r1, [r0]
    b _L2015100
_L20150e0:
    cmp r0, #0x180
    bne _L2015100
    ldr r0, =0x4000249
    mov r1, #0x81
    strb r1, [r0]
_L20150f4:
    ldr r0, =0x4000248
    mov r1, #0x81
    strb r1, [r0]
_L2015100:
    ldr r0, =0x2129864
    ldrh r0, [r0]
    bl func_02014858
    ldmia sp!, {r3, pc}
}
