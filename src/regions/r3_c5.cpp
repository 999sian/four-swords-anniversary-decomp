// Region r3_c5 - chunk of band 0x02080000-0x02090000 owned by R3.R3C5.
//
// The record layout and the external vocabulary are in r3_c5.h.  The ARM
// function comes first because mwcc honours `#pragma arm on` only before the
// first emitted function in the unit - a trailing `#pragma arm on` after a
// `#pragma thumb on` section is silently ignored (measured: the same source
// emits Thumb in that position and ARM when the pragma comes first).

#define EXTERN_C_DECL extern "C"

#include "r3_c5.h"

extern "C" void _ZN11DataManager12loadSequenceEPiS0_(...);

extern "C" void _ZN11DataManager8startSeqEii(...);

extern "C" void NNS_Snd_unknown_020bf8fc(...);

extern "C" void getPlayerNo(...);

extern "C" void _ZN9SoundData15loadStreamFilesEt(...);

extern "C" void func_0208ccc8(...);

extern "C" void OS_YieldThread(...);

extern "C" void _Z9getStreami(...);

extern "C" void _ZN8SndVoice5closeEv(...);

extern "C" void _ZN8FadeBase5resetEv(...);

extern "C" void _ZN8SndVoice4openEiiiiiiiii(...);

extern "C" void En_fxTable(...);

extern "C" void SDK_020841b0(...);

extern "C" void Ent_Free(...);

extern "C" void A6_Recompute(...);

extern "C" void data_020dd038(...);

extern "C" void SDK_02083ccc(...);

extern "C" void F_02076858(...);

extern "C" void func_0204fd40(...);

extern "C" void Ent_HitTestXY(...);

extern "C" void L_02083d28(...);

extern "C" void L_020856cc(...);

extern "C" void L_02083d18(...);

extern "C" void func_02076a20(...);

extern "C" void Func_0204bcc8(...);

extern "C" void func_0204c178(...);

extern "C" void L_02085f98(...);

extern "C" void L_0208ae78(...);

extern "C" void MapTileAt2(...);

extern "C" void L_02083e54(...);

extern "C" void En_table(...);

extern "C" void L_02086168(...);

extern "C" void data_02117e64(...);
extern "C" void func_0204ff68(...);

extern "C" void MIi_CpuCopyFast(...);
extern "C" void func_02015af8(...);
extern "C" void func_02080b60(...);

#pragma arm on

// ---------------------------------------------------------------------------



// rom: 0x208d260 C5_0208d260
extern "C" asm void C5_0208d260(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x20
    ldr r1, =0x1ea
    mov r10, r0
    cmp r10, r1
    ldr r4, =0x2176238
    bhs _L208d34c
    ldr r0, [r4, #0x18]
    sub r5, r10, #0x190
    cmp r0, #0
    mov r6, #0
    beq _L208d2c8
    ldrh r2, [r4, #4]
    cmp r2, r1
    bhs _L208d2c8
    mov r3, r5, lsr #0x1f
    mov r1, r5, asr #2
    rsb r2, r3, r5, lsl #29
    add r1, r5, r1, lsr #29
    add r2, r3, r2, ror #29
    mov r3, #1
    mov r2, r3, lsl r2
    ldrb r1, [r0, r1, asr #3]
    and r0, r2, #0xff
    tst r1, r0
    movne r6, r3
_L208d2c8:
    ldr r0, =0x2176244
    ldr r2, =0x2176240
    mov r1, r5
    bl _ZN11DataManager12loadSequenceEPiS0_
    mov r7, #0
    ldr r0, =0x2176239
    mov r1, r7
    mov r2, r5
    bl _ZN11DataManager8startSeqEii
    movs r5, r0
    addeq sp, sp, #0x20
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r1, [r0]
    ldr r1, [r1, #8]
    blx r1
    cmp r0, #0
    addeq sp, sp, #0x20
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    str r10, [r5, #4]
    cmp r6, #0
    beq _L208d334
    mov r0, r7
    mov r1, #1
    bl NNS_Snd_unknown_020bf8fc
    ldrb r0, [r4]
    orr r0, r0, #1
    strb r0, [r4]
_L208d334:
    mov r0, r5
    bl getPlayerNo
    cmp r0, #0
    add sp, sp, #0x20
    streqh r10, [r4, #4]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L208d34c:
    sub r0, r1, #0x3d4
    add r0, r10, r0
    mov r0, r0, lsl #0x10
    mov r5, r0, lsr #0x10
    mov r0, r5
    bl _ZN9SoundData15loadStreamFilesEt
    mov r0, r10
    bl func_0208ccc8
    cmp r0, #0
    bne _L208d388
_L208d374:
    bl OS_YieldThread
    mov r0, r10
    bl func_0208ccc8
    cmp r0, #0
    beq _L208d374
_L208d388:
    ldr r0, [r4, #0x1c]
    mov sb, r5, lsl #1
    mov r7, #0x30
    mla r0, sb, r7, r0
    ldrb r0, [r0, #0x12]
    cmp r0, #0
    bne _L208d444
    mov r0, #0
    bl _Z9getStreami
    mov r5, r0
    bl _ZN8SndVoice5closeEv
    mov r0, r5
    bl _ZN8FadeBase5resetEv
    mov r0, sb, lsl #0x10
    mov r6, r0, lsr #0x10
    mul r3, r6, r7
    ldr r2, [r4, #0x1c]
    mov r1, #0x40
    ldr r0, [r2, r3]
    add r8, r2, r3
    str r0, [sp]
    ldr r2, [r8, #4]
    ldr r7, =0x21762b8
    str r2, [sp, #4]
    ldr r2, [r8, #8]
    mov r0, r5
    str r2, [sp, #8]
    ldrh r2, [r8, #0x10]
    mov r3, #1
    str r2, [sp, #0xc]
    ldr r2, [r8, #0xc]
    str r2, [sp, #0x10]
    str r1, [sp, #0x14]
    ldrb r1, [r8, #0x13]
    ldr r2, [r7, r6, lsl #3]
    bl _ZN8SndVoice4openEiiiiiiiii
    cmp r0, #0
    addeq sp, sp, #0x20
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    str r10, [r5, #4]
    strh r10, [r4, #4]
    add r1, r7, r6, lsl #3
    ldr r0, [r1, #4]
    add sp, sp, #0x20
    bic r0, r0, #0xff
    str r0, [r1, #4]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L208d444:
    ldr r5, =0x21762b8
    mov r7, #0
    add r11, sp, #0x18
_L208d450:
    mov r0, r7
    bl _Z9getStreami
    mov r6, r0
    bl _ZN8SndVoice5closeEv
    mov r0, r6
    bl _ZN8FadeBase5resetEv
    add r0, r7, sb
    mov r0, r0, lsl #0x10
    mov r8, r0, lsr #0x10
    mov r0, #0x30
    mul r0, r8, r0
    ldr r2, [r4, #0x1c]
    add r1, r2, r0
    ldr r0, [r2, r0]
    rsb r2, r7, r7, lsl #7
    str r0, [sp]
    ldr r3, [r1, #4]
    mov r0, r6
    str r3, [sp, #4]
    ldr ip, [r1, #8]
    mov r3, #1
    str ip, [sp, #8]
    ldrh ip, [r1, #0x10]
    str ip, [sp, #0xc]
    ldr ip, [r1, #0xc]
    str ip, [sp, #0x10]
    str r2, [sp, #0x14]
    ldrb r1, [r1, #0x13]
    ldr r2, [r5, r8, lsl #3]
    bl _ZN8SndVoice4openEiiiiiiiii
    str r0, [r11, r7, lsl #2]
    add r0, r7, #1
    mov r0, r0, lsl #0x10
    mov r7, r0, lsr #0x10
    str r10, [r6, #4]
    add r2, r5, r8, lsl #3
    ldr r1, [r2, #4]
    cmp r7, #2
    bic r1, r1, #0xff
    str r1, [r2, #4]
    blo _L208d450
    ldr r1, [sp, #0x18]
    ldr r0, =0x2176238
    cmp r1, #0
    ldrne r1, [sp, #0x1c]
    cmpne r1, #0
    strneh r10, [r0, #4]
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

#pragma thumb on

// ---------------------------------------------------------------------------
// 0x0208999C  - state reset, 16 bytes.
//
//   push {lr} ; movs r2,#1 ; strb r2,[r0,#0x14] ; eors r2,r2 ;
//   strb r2,[r0,#0x15] ; strb r2,[r0,#0x16] ; pop {pc}
//
// dsd's size for this entry is 0xE, which stops one word short of the `pop`;
// 0x10 is the real boundary - the next entry starts at 0x020899AC, so the two
// cannot share the word at 0x020899A8.
// ---------------------------------------------------------------------------
extern "C" void C5_0208999c(C5Obj* o)
{
    o->f14 = 1;
    o->f15 = 0;
    o->f16 = 0;
}

// ---------------------------------------------------------------------------
// 0x02087978  - refresh the 15-entry priority ring at +0x40, 46 bytes.
//
// The key is (a->f22 >> 1) with the top two bits of o->f50 spliced in at bit
// 30/31, which the ROM spells as the `lsrs #14 / lsls #30` pair.  The walk
// keeps a down-counter and a moving cursor (`adds r1,#4`) rather than an
// index, so the source does too: an indexed `p[i]` makes mwcc emit an extra
// `lsls` per iteration and a different prologue.
// ---------------------------------------------------------------------------
extern "C" void C5_02087978(C5Obj* o, C5Obj* a)
{
    u32 key = ((u32)a->f22 >> 1) | ((u32)o->f40.b.h50 >> 14) << 30;
    u32* p = &a->f40.w[0];
    u32 carry = key;
    u32 n = 15;
    for (;;) {
        u32 v = *p;
        if (v == key)
            break;
        *p = key;
        carry = v;
        p++;
        if (--n == 0)
            break;
    }
    *p = carry;
}

// ---------------------------------------------------------------------------
// 0x02085764  - 16 bytes.  Returns the negation of the callee's byte.
// ---------------------------------------------------------------------------
extern "C" u8 C5_02085764(C5Obj* o)
{
    return !C5_020857a0(o);
}

// ---------------------------------------------------------------------------
// 0x02085774  - 18 bytes.  `push {r2,r3}` in the ROM versus `push {r4,lr}` here;
// see the NEAR row in docs/decomp/r3_c5.tsv.
// ---------------------------------------------------------------------------
extern "C" u8 C5_02085774(C5Obj* o)
{
    u8 r = C5_02085a9c(o);
    if (r)
        r = C5_020857a0(o);
    return r;
}

