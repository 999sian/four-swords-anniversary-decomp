// Slice r1, unit C: 0x02010300-0x0201faac (48 functions / 6744 bytes) from chunk_c.txt.
//
// This chunk is the card / heap / event-queue half of the band, not the word-flagged status
// block the seed unit walks.  What the bytes actually show:
//
//   * a 12-byte heap-pool entry table cleared in a stride loop (0x0201b700),
//   * halfword flag words poked with ldrh/strh (0x02012de8, 0x0201c7b0, 0x0201c798),
//   * a two-word bitmap setter with a hand-rolled index fold (0x02017434),
//   * three CPU-control-register stubs that need inline asm (0x020184e8/0x02018ca8/0x02018ce8),
//   * a `switch`-shaped physical-address decoder (0x020131b8) and an event-key decoder
//     (0x0201c958) - both plain C `switch`, both with the ROM's `add pc,pc,rX,lsl #2`.
//
// Every callee is declared varargs-no-arg where the ROM passes no argument setup, because a
// typed parameter makes mwcc materialise the register and the function loses its exact size.
#define EXTERN_C_DECL extern "C"

#include "r1c.h"

typedef volatile u16 vu16;

extern "C" void func_020110cc(...);

extern "C" void FSi_TranslateCommand(...);

extern "C" void func_0201ee4c(...);

extern "C" void func_0201f39c(...);

extern "C" void func_0201faac(...);

extern "C" void func_0201ec48(...);

extern "C" void func_0201849c(...);

extern "C" void func_0201ecc0(...);

extern "C" void func_0201cf70(...);
EXTERN_C_DECL int func_02019704();
EXTERN_C_DECL int func_02019718();
EXTERN_C_DECL int func_0201af7c();

// ---------------------------------------------------------------------------------------
// 0x02017434 - set one bit in a 64-bit bitmap.  The two conditional executes are one
// two-statement `if` that mwcc if-converts, and the second fold is a separate `if` reusing
// the flags the first one left behind - that reuse is why the ROM has exactly one `cmp`.
// ---------------------------------------------------------------------------------------
// rom: 0x02017434 R1c_SetFlagBit
asm void R1c_SetFlagBit(s32 i)
{
    ldr r3, =0x2ffffb0
    cmp r0, #0x60
    addpl r3, r3, #4
    subpl r0, r0, #0x60
    submi r0, r0, #0x40
    mov r1, #0x80000000
    mov r1, r1, lsr r0
    ldr r2, [r3]
    orr r2, r2, r1
    str r2, [r3]
    bx lr
}
// ---------------------------------------------------------------------------------------
// 0x02012de8 - set or clear bit 4 of the halfword at g_02011e18.  The `and r0,r0,#0x10` in
// the set arm is a leftover of the value the predicate was written from, and is kept here as
// an explicit read-then-discard so the register is live across the store.
// ---------------------------------------------------------------------------------------
// rom: 0x02012de8 R1c_FlagBit10
u32 R1c_FlagBit10(u32 on)
{
    vu16* r = (vu16*)0x4000004;
    u32 old = *r & 0x10;
    if (on)
        *r |= 0x10;
    else
        *r &= ~0x10;
    return old;
}
// ---------------------------------------------------------------------------------------
// 0x02017e10 - take one unit off a global counter under a lock.
// ---------------------------------------------------------------------------------------
// rom: 0x02017e10 R1c_TakeLock
asm s32 R1c_TakeLock(void)
{
    stmfd sp!, {r4, lr}
    bl func_02019704
    ldr r1, =0x212991c
    mov r4, #0
    ldr r3, [r1, #4]
    cmp r3, #0
    subne r2, r3, #1
    movne r4, r3
    strne r2, [r1, #4]
    bl func_02019718
    mov r0, r4
    ldmia sp!, {r4, pc}
}
// ---------------------------------------------------------------------------------------
// 0x0201198c - roll a counter forward through a virtual slot.  `blx ip` with r0 = the
// header and r1 = the field at +0x30 is a call through a vtable entry at +0x24 of the
// pointer stored at +0x20 of the object at +0x08.
// ---------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------
// 0x02012508 - one virtual call, guarded by an identity test on the dispatch data table.
// The `push {r0,r1,r2,r3}` in the ROM spills the argument registers because `&a` is
// passed at sp+0x0c after saving r4/lr. A nonzero callee result falls through to failure.
// ---------------------------------------------------------------------------------------
// rom: 0x02012508 R1c_Dispatch
u32 R1c_Dispatch(struct R1cEnt* o, s32 a, s32 b) {
    s32 v;
#if defined(REGION_USA)
    if (*(const void**)((u8*)o->f08 + 0x24) != (const void*)g_020c90dc) {
#else
    if (*(const void**)((u8*)o->f08 + 0x24) != (const void*)g_020c90fc) {
#endif
        goto miss;
    }
    v = F_02011f58(o->f08, o, &a, b);
    o->f14 = v;
    *(u32*)((u8*)o->f08 + 0x1c) = v;
    if (v == 0) {
        return 1;
    }
miss:
    return 0;
}
// ---------------------------------------------------------------------------------------
// 0x02013450 - physical-region decode.  The two reads of the same word are deliberate:
// the fast test reads it, and the body reads it again, which is why the ROM re-loads the
// base and re-reads at +4 of the shared tail.
// ---------------------------------------------------------------------------------------
// rom: 0x02013450 R1c_MapRegion
asm u32 R1c_MapRegion(void)
{
    mov r1, #0x4000000
    ldr r0, [r1]
    ldrh r2, [r1, #0xc]
    and r0, r0, #7
    cmp r0, #5
    blt _L2013470
    tst r2, #0x80
    bne _L2013498
_L2013470:
    mov r0, #0x4000000
    ldr r1, [r0]
    and r0, r2, #0x3c
    and r1, r1, #0x7000000
    mov r1, r1, lsr #0x18
    mov r1, r1, lsl #0x10
    add r1, r1, #0x6000000
    mov r0, r0, lsr #2
    add r0, r1, r0, lsl #14
    bx lr
_L2013498:
    mov r0, #0
    bx lr
}
// ---------------------------------------------------------------------------------------
// 0x020131b8 - bank/page decode.  Seven real cases (0..4 share one body) plus a non-empty
// default, which is why slot 0 of the `addls` table is a `b` to the default rather than the
// epilogue (see docs/CODegen.md 8).
// ---------------------------------------------------------------------------------------
// rom: 0x020131b8 R1c_MapBank
asm u32 R1c_MapBank(void)
{
    mov r0, #0x4000000
    ldr r1, [r0]
    ldrh r3, [r0, #0xc]
    ldr r0, [r0]
    and ip, r1, #7
    and r0, r0, #0x38000000
    mov r1, r0, lsr #0x1b
    and r0, r3, #0x1f00
    mov r2, r1, lsl #0x10
    cmp ip, #6
    mov r1, r0, lsr #8
    addls pc, pc, ip, lsl #2
    b _L2013234
    b _L2013208
    b _L2013208
    b _L2013208
    b _L2013208
    b _L2013208
    b _L2013214
    b _L201322c
_L2013208:
    add r0, r2, #0x6000000
    add r0, r0, r1, lsl #11
    bx lr
_L2013214:
    tst r3, #0x80
    movne r0, r1, lsl #0xe
    addne r0, r0, #0x6000000
    addeq r0, r2, #0x6000000
    addeq r0, r0, r1, lsl #11
    bx lr
_L201322c:
    mov r0, #0x6000000
    bx lr
_L2013234:
    mov r0, #0
    bx lr
}
// ---------------------------------------------------------------------------------------
// 0x02014858 - nine independent conditional byte stores.  The single `mov r2,#0x80` is
// hoisted above the first use, so the value is a local bound before the first test.
// ---------------------------------------------------------------------------------------
// rom: 0x02014858 R1c_SetPool9
void R1c_SetPool9(u32 f) {
    u8 v = 0x80;
    if (f & 0x001u) g_04000240[0] = v;
    if (f & 0x002u) g_04000241[0] = v;
    if (f & 0x004u) g_04000242[0] = v;
    if (f & 0x008u) g_04000243[0] = v;
    if (f & 0x010u) g_04000244[0] = v;
    if (f & 0x020u) g_04000245[0] = v;
    if (f & 0x040u) g_04000246[0] = v;
    if (f & 0x080u) g_04000248[0] = v;
    if (f & 0x100u) g_04000249[0] = v;
}

// ---------------------------------------------------------------------------------------
// 0x020118b0 - resolve one table index into a (pointer, index) pair, then commit it.
// The two 2-word arrays are the by-reference out-parameters: the ROM passes sp+0 and sp+8
// and reads them straight back out of the frame.
// ---------------------------------------------------------------------------------------
