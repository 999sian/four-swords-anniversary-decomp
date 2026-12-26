#include "native_recovered_network.h"
/* Static instruction transcription of the remaining ARM7i inventory. */
/* ARM7I_FUNCTION selects one complete function, including its original literal pools. */

#if ARM7I_FUNCTION == 0x02f888c4
#pragma thumb off
extern void ARM7I_02F8F4C4(void);
extern void ARM7I_02F8F6C8(void);
extern void ARM7i_02F8D854(void);
extern void ARM7i_02F8F17C(void);
extern void ARM7i_Apply_02F88674(void);
extern void ARM7i_ClearRates_02F8878C(void);
extern void ARM7i_FreeBlock_02F899C0(void);
extern void ARM7i_MatchAddress_02F882EC(void);
extern void ARM7i_PostEvent2B_02F89AA0(void);
extern void ARM7i_PostEvent2C_02F89BD0(void);
extern void ARM7i_PostEvent2D_02F89A0C(void);
extern void ARM7i_PushRing_02F88554(void);
extern void ARM7i_QuarterAdjust_02F899F8(void);
extern void ARM7i_RingAverageLevel_02F885D0(void);
extern void ARM7i_SetRateD_02F8887C(void);
extern void ARM7i_TakeFlagged_02F88724(void);
extern void func_037c4e1c(void);
extern void func_037c5540(void);
extern void func_037c55cc(void);
extern void func_037c6408(void);
extern void func_037c66d8(void);
extern void func_037c67bc(void);
extern void func_037c6ec0(void);
extern void func_037c6ed4(void);
extern void func_037c7448(void);
extern void func_037c7460(void);
extern void func_037c75d4(void);
extern void func_037c7668(void);
extern void func_037dd5cc(void);
extern void func_037dd618(void);
/* rom: 0x02f888c4; 4348 bytes; arm. */
asm void ARM7I_02F888C4(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x44
    mov r4, #1
    mov r5, #0
_L02f888d4:
    ldr r0, [pc, #0xf8c]
    add r1, sp, #0x40
    add r0, r0, #0x28
    mov r2, #1
    bl func_037c55cc
    ldr sb, [sp, #0x40]
    cmp sb, #0
    bne _L02f888fc
    bl func_037c4e1c
    b _L02f899ac
_L02f888fc:
    ldrh r0, [sb, #0xc]
    and r1, r0, #0xff
    and r0, r0, #0xff00
    mov r0, r0, lsl #0x10
    movs r0, r0, lsr #0x10
    beq _L02f8891c
    cmp r0, #0x100
    bne _L02f89994
_L02f8891c:
    tst r1, #0x80
    beq _L02f89994
    ldr r0, [pc, #0xf40]
    ldr r0, [r0, #0x54c]
    cmp r0, #0
    ldrne r0, [pc, #0xf34]
    ldrne r8, [r0, #0x550]
    ldrneh r3, [r8]
    cmpne r3, #1
    beq _L02f888d4
    ldrh r2, [sb, #0xc]
    ldr r1, [pc, #0xf20]
    cmp r2, r1
    bgt _L02f88994
    bge _L02f88fd4
    cmp r2, #0x8d
    bgt _L02f88988
    subs r0, r2, #0x84
    bmi _L02f89988
    add r0, pc, r0, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    /* 10 halfword switch offsets from 0x02f88978, with original alignment. */
    dcd 0x00640048
    dcd 0x044c02e8
    dcd 0x10100464
    dcd 0x047c1010
    dcd 0x04c804a0
_L02f88988:
    cmp r2, #0x180
    beq _L02f88f24
    b _L02f89988
_L02f88994:
    add r0, r1, #3
    cmp r2, r0
    bgt _L02f889b0
    bge _L02f89660
    cmp r2, #0x184
    beq _L02f892c0
    b _L02f89988
_L02f889b0:
    add r0, r1, #4
    cmp r2, r0
    beq _L02f898a8
    b _L02f89988
    bl func_037dd618
    mov r1, #0x80
    strh r1, [r0]
    strh r5, [r0, #2]
    mov r1, #0x13
_L02f889d4:
    strh r1, [r0, #4]
_L02f889d8:
    b _L02f89984
    cmp r3, #7
    beq _L02f889ec
    cmp r3, #9
    bne _L02f88b60
_L02f889ec:
    add r0, sb, #0x10
    add r1, sp, #0x38
    mov r2, #6
    bl func_037c7668
    mov r7, #0
    mov r6, r7
    add r10, r8, #0x100
    b _L02f88ae0
_L02f88a0c:
    bl func_037c6ec0
    str r0, [sp, #0x10]
    ldrh r0, [r10, #0x82]
    add r1, r6, #1
    tst r0, r4, lsl r1
    beq _L02f88ad4
    mov r0, #6
    mul r2, r6, r0
    add r0, r8, r2
    ldrb r11, [sp, #0x38]
    ldrb r3, [r0, #0x128]
    cmp r11, r3
    ldreqb r11, [sp, #0x39]
    ldreqb r3, [r0, #0x129]
    cmpeq r11, r3
    ldreqb r11, [sp, #0x3a]
    ldreqb r3, [r0, #0x12a]
    cmpeq r11, r3
    ldreqb r11, [sp, #0x3b]
    ldreqb r3, [r0, #0x12b]
    cmpeq r11, r3
    ldreqb r11, [sp, #0x3c]
    ldreqb r3, [r0, #0x12c]
    cmpeq r11, r3
    ldreqb r0, [r0, #0x12d]
    ldreqb r3, [sp, #0x3d]
    cmpeq r3, r0
    bne _L02f88ad4
    mov r0, r1, lsl #0x10
    add r3, r8, #0x100
    mov r7, r0, lsr #0x10
    mvn r0, r4, lsl r7
    ldrh r6, [r3, #0x82]
    mov r0, r0, lsl #0x10
    and r6, r6, r0, lsr #16
    strh r6, [r3, #0x82]
    ldrh r6, [r8, #0x86]
    mov r1, #0
    and r0, r6, r0, lsr #16
    strh r0, [r8, #0x86]
    add r3, r8, r7, lsl #3
    str r1, [r3, #0x738]
    add r0, r8, #0x128
    add r0, r0, r2
    mov r2, #6
    str r1, [r3, #0x73c]
    bl func_037c75d4
    ldr r0, [sp, #0x10]
    bl func_037c6ed4
    b _L02f88ae8
_L02f88ad4:
    ldr r0, [sp, #0x10]
    bl func_037c6ed4
    add r6, r6, #1
_L02f88ae0:
    cmp r6, #0xf
    blt _L02f88a0c
_L02f88ae8:
    cmp r7, #0
    beq _L02f89988
    bl func_037dd618
    mov r6, r0
    mov r0, #8
    strh r0, [r6]
    strh r5, [r6, #2]
    mov r0, #9
    strh r0, [r6, #8]
    ldrh r1, [sb, #0x16]
    add r0, sb, #0x10
    strh r1, [r6, #0x12]
    strh r7, [r6, #0x10]
    add r1, r6, #0xa
    mov r2, #6
    bl func_037c7668
    ldrh r1, [r8, #0x30]
    mov r0, r6
    strh r1, [r6, #0x2c]
    ldrh r1, [r8, #0x32]
    strh r1, [r6, #0x2e]
    bl func_037dd5cc
    ldr r0, [r8, #0xc]
    cmp r0, #1
    bne _L02f89988
    mov r0, r4, lsl r7
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
_L02f88b58:
    bl ARM7I_02F8F4C4
    b _L02f89988
_L02f88b60:
    mov r7, r5
    bl func_037c6ec0
    add r1, r8, #0x100
    ldrh r1, [r1, #0x82]
    mov r6, r0
    cmp r1, #0
    bne _L02f88b84
_L02f88b7c:
    bl func_037c6ed4
    b _L02f89988
_L02f88b84:
    ldr r0, [r8, #0xc]
    cmp r0, #1
    bne _L02f88bac
    str r5, [r8, #0xc]
    mov r7, #1
    bl ARM7i_02F8D854
    mov r0, r5
    mov r1, r5
    bl ARM7i_02F8F17C
    bl ARM7i_Apply_02F88674
_L02f88bac:
    add r0, r8, #0x100
    strh r5, [r0, #0x82]
    strh r5, [r8, #0x86]
    str r5, [r8, #0x14]
    str r5, [r8, #0x10]
    str r5, [r8, #0x1c]
    str r5, [r8, #0x198]
    strh r5, [r0, #0x96]
    add r0, r8, #0x19c
    mov r1, r5
    mov r2, #0x50
    bl func_037c75d4
    bl ARM7i_ClearRates_02F8878C
    strh r5, [r8, #0xc2]
    mov r1, #3
    mov r0, r6
    strh r1, [r8]
    bl func_037c6ed4
    bl func_037dd618
    mov r6, r0
    mov r0, #0xc
    strh r0, [r6]
    strh r5, [r6, #2]
    mov r0, #9
    strh r0, [r6, #8]
    ldrh r1, [sb, #0x16]
    add r0, r8, #0x100
    strh r1, [r6, #0xc]
    ldrh r1, [r0, #0x88]
    add r0, r8, #0x8a
    strh r1, [r6, #0xa]
    add r0, r0, #0x100
    add r1, r6, #0x10
    mov r2, #6
    bl func_037c7668
    ldrh r1, [r8, #0x30]
    mov r0, r6
    strh r1, [r6, #0x16]
    ldrh r1, [r8, #0x32]
    strh r1, [r6, #0x18]
    bl func_037dd5cc
    cmp r7, #0
    beq _L02f89988
    mov r0, #1
    b _L02f88b58
    ldrh r6, [sb, #0x16]
    cmp r6, #0
    beq _L02f89988
    cmp r6, #0x10
    bhs _L02f89988
    ldrh r0, [r8, #0xf6]
    cmp r0, #0
    bne _L02f88ce8
    bl ARM7i_TakeFlagged_02F88724
    movs r6, r0
    moveq r0, #0
    beq _L02f88cb8
    mov r0, #0x22
    str r0, [r6]
    add r0, sb, #0x10
    add r1, r6, #4
    mov r2, #6
    bl func_037c7668
    mov r1, r6
    ldr r0, [pc, #0xbc0]
    mov r2, #0
    bl func_037c5540
_L02f88cb8:
    cmp r0, #0
    bne _L02f89988
    bl func_037dd618
    mov r1, #0x80
    strh r1, [r0]
    mov r1, #8
    strh r1, [r0, #2]
    mov r1, #0x16
    strh r1, [r0, #4]
    mov r1, #0x22
    strh r1, [r0, #6]
    b _L02f889d8
_L02f88ce8:
    bl func_037c6ec0
    add r1, r8, #0x100
    mov r7, r0
    mov r0, r4, lsl r6
    ldrh r3, [r1, #0x82]
    mov r0, r0, lsl #0x10
    orr r0, r3, r0, lsr #16
    strh r0, [r1, #0x82]
    mvn r2, r4, lsl r6
    ldrh r1, [r8, #0x86]
    mov r0, r2, lsl #0x10
    and r0, r1, r0, lsr #16
    strh r0, [r8, #0x86]
    bl func_037c6408
    orr r2, r0, r4
    add r0, r8, r6, lsl #3
    str r2, [r0, #0x738]
    orr r1, r1, r5
    str r1, [r0, #0x73c]
    add r3, r8, #0x128
    sub r2, r6, #1
    mov r1, #6
    mla r1, r2, r1, r3
    add r0, sb, #0x10
    mov r2, #6
    bl func_037c7668
    mov r0, r7
    bl func_037c6ed4
    add r1, r8, #0x1f8
    mov r0, r4
    add r1, r1, r6, lsl #4
    mov r2, #0x10
    bl func_037c7448
    bl func_037dd618
    mov r7, r0
    mov r0, #8
    strh r0, [r7]
    strh r5, [r7, #2]
    mov r0, #7
    strh r0, [r7, #8]
    mov r2, #6
    add r0, sb, #0x10
    add r1, r7, #0xa
    bl func_037c7668
    strh r6, [r7, #0x10]
    add r0, sb, #0x22
    add r1, r7, #0x14
    mov r2, #0x18
    bl func_037c7460
    ldrh r1, [r8, #0x30]
    mov r0, r7
    strh r1, [r7, #0x2c]
    ldrh r1, [r8, #0x32]
    strh r1, [r7, #0x2e]
    b _L02f889d8
    bl func_037dd618
    mov r1, #0x80
    strh r1, [r0]
    strh r5, [r0, #2]
    mov r1, #0x12
    b _L02f889d4
    bl func_037dd618
    mov r1, #0x80
    strh r1, [r0]
    strh r5, [r0, #2]
    mov r1, #0x11
    b _L02f889d4
    ldrh r0, [r8, #0xc2]
    cmp r0, #0
    beq _L02f89988
    bl func_037dd618
    mov r1, #0xc
    strh r1, [r0]
    strh r5, [r0, #2]
    mov r1, #8
    b _L02f88e38
    ldrh r0, [r8, #0xc2]
    cmp r0, #0
    beq _L02f89988
    bl func_037dd618
    mov r1, #8
    strh r1, [r0]
    strh r5, [r0, #2]
    mov r1, #2
_L02f88e38:
    strh r1, [r0, #8]
    b _L02f889d8
    ldrb r0, [sb, #0x1f]
    bl ARM7i_QuarterAdjust_02F899F8
    ldr r2, [pc, #0xa28]
    ldrh r1, [r2]
    eor r0, r0, r1, lsl #1
    eor r0, r0, r0, lsr #16
    strh r0, [r2]
    ldrh r0, [r8]
    cmp r0, #8
    beq _L02f88e70
    cmp r0, #0xa
    bne _L02f89988
_L02f88e70:
    ldrh r1, [r8, #0xba]
    ldrh r0, [sb, #0x44]
    cmp r1, r0
    beq _L02f88eb8
    bl ARM7i_TakeFlagged_02F88724
    movs r1, r0
    moveq r0, #0
    beq _L02f88eac
    mov r0, #0x25
    stmia r1, {r0, r4}
    ldr r2, [pc, #0x9dc]
    ldr r0, [pc, #0x9d0]
    str r2, [r1, #8]
    mov r2, #0
    bl func_037c5540
_L02f88eac:
    cmp r0, #0
    bne _L02f89988
    b _L02f89960
_L02f88eb8:
    ldr r0, [pc, #0x9ac]
    ldr r0, [r0, #0x550]
    ldrh r0, [r0, #0xc2]
    cmp r0, #0
    beq _L02f89988
    bl func_037dd618
    mov r6, r0
    mov r0, #0x80
    strh r0, [r6]
    strh r5, [r6, #2]
    mov r0, #0x10
    strh r0, [r6, #4]
    ldrh r0, [sb, #0x44]
    strh r0, [r6, #6]
    ldrh r0, [r8]
    strh r0, [r6, #8]
    ldrh r0, [sb, #0x16]
    strh r0, [r6, #0xa]
    cmp r0, #0x80
    bhi _L02f88f1c
    add r0, r0, #1
    bic r2, r0, #1
    add r0, sb, #0x3c
    add r1, r6, #0xc
    bl func_037c7460
_L02f88f1c:
    mov r0, r6
    b _L02f889d8
_L02f88f24:
    ldr r0, [r8, #0x10]
    cmp r0, #0
    beq _L02f89988
    ldrb r0, [sb, #0x1f]
    bl ARM7i_QuarterAdjust_02F899F8
    bl ARM7i_PushRing_02F88554
    bl ARM7i_RingAverageLevel_02F885D0
    strh r0, [r8, #0xbc]
    add r0, sb, #0x2e
    bl ARM7i_MatchAddress_02F882EC
    cmp r0, #1
    beq _L02f89988
    ldrh r1, [sb, #0x16]
    ldr r0, [pc, #0x920]
    cmp r1, r0
    bhi _L02f89988
    ldrh r1, [r8, #0xae]
    add r0, sb, #0x10
    eor r1, r1, #1
    strh r1, [r8, #0xae]
    ldrh r2, [r8, #0xae]
    ldrh r1, [sb, #0x16]
    add r2, r8, r2, lsl #2
    ldr r6, [r2, #0xb0]
    add r1, r1, #0x2d
    bic r2, r1, #1
    mov r1, r6
    bl func_037c7668
    add r0, sb, #0x28
    add r1, r6, #0x18
    mov r2, #6
    bl func_037c7668
    mov r2, #6
    add r0, sb, #0x2e
    add r1, r6, #0x1e
    bl func_037c7668
    bl func_037dd618
    mov r1, #0x11
    strh r1, [r0]
    strh r5, [r0, #2]
    mov r1, #0xf
    strh r1, [r0, #4]
    str r6, [r0, #8]
    b _L02f889d8
_L02f88fd4:
    ldrb r0, [sb, #0x1f]
    bl ARM7i_QuarterAdjust_02F899F8
    ldrh r1, [r8, #0xbe]
    cmp r1, r0
    strhih r0, [r8, #0xbe]
    ldr r0, [r8, #0xc]
    cmp r0, #0
    beq _L02f89988
    ldrh r0, [r8, #0x60]
    cmp r0, #1
    streqh r5, [r8, #0x60]
    ldrh r0, [r8, #0x8e]
    str r0, [sp, #0x14]
    ldrh r0, [r8, #0x70]
    eor r0, r0, #1
    strh r0, [r8, #0x70]
    ldrh r1, [r8, #0x70]
    ldrh r0, [sb, #0x16]
    add r1, r8, r1, lsl #2
    ldr r6, [r1, #0x74]
    add r2, r0, #0x30
    ldrh r0, [r8, #0x72]
    mov r1, r6
    cmp r0, r2
    movlo r2, r0
    add r0, sb, #0x10
    bl func_037c7668
    bl func_037c6ec0
    str r0, [sp, #0x18]
    ldrh r0, [r8, #0x84]
    mov r11, #0
    cmp r0, #1
    bne _L02f89064
    mov r11, #1
    ldr r0, [pc, #0x820]
    bl func_037c67bc
_L02f89064:
    mov r7, #1
    strh r7, [r8, #0x84]
    ldrh r0, [r6, #0xa]
    ldr lr, [pc, #0x810]
    strh r0, [r8, #0x82]
    ldrh r10, [sb, #0x18]
    mov r0, #0
    tst r10, #0x2000
    moveq r7, #0
    strh r7, [r8, #0x90]
    str r0, [sp]
    ldrh r2, [r6, #0xa]
    ldrh r1, [r6, #0xc]
    str r0, [sp, #8]
    sub r1, r2, r1
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    add r1, r1, #0x80
    mov r1, r1, lsl #4
    mov ip, r1, asr #0x1f
    umull r3, r2, r1, lr
    mla r2, ip, lr, r2
    mov r1, r3, lsr #6
    orr r1, r1, r2, lsl #26
    mov r3, r2, lsr #6
    mov r1, r1, lsr #0xa
    ldr r0, [pc, #0x7b0]
    mov r2, r3, lsr #0xa
    orr r1, r1, r3, lsl #22
    ldr r3, [pc, #0x7ac]
    bl func_037c66d8
    and r0, r10, #0x6000
    cmp r0, #0x6000
    moveq r0, #1
    streq r0, [sp, #8]
    and r0, r10, #0x400
    cmp r0, #0x400
    moveq r0, #1
    movne r0, #0
    strh r0, [r8, #0x8e]
    ldr r0, [sp, #8]
    mov r10, #0xc
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    strh r0, [r8, #0x8c]
    cmp r7, #0
    beq _L02f89160
    ldrh r0, [r6, #0x2c]
    sub r1, r0, #0x66
    mov r0, r1, asr #1
    add r0, r1, r0, lsr #30
    mov r0, r0, asr #2
    subs r1, r0, #0x20
    bmi _L02f89160
    ldrh r0, [r8, #0x32]
    cmp r1, #0x200
    movgt r1, #0x200
    cmp r1, r0
    beq _L02f89160
    mov r0, r1, lsl #0x10
    mov r0, r0, lsr #0x10
    bl ARM7i_SetRateD_02F8887C
_L02f89160:
    ldr r0, [sp, #0x18]
    bl func_037c6ed4
    cmp r11, #0
    beq _L02f891ac
    ldr r0, [sp, #0x14]
    cmp r0, #1
    bne _L02f89188
    mov r0, r11
    mov r1, #0
    bl ARM7i_02F8F17C
_L02f89188:
    bl func_037dd618
    mov r1, #0xe
    strh r1, [r0]
    mov r1, #9
    strh r1, [r0, #2]
    mov r1, #0xd
    strh r1, [r0, #4]
    str r5, [r0, #8]
    bl func_037dd5cc
_L02f891ac:
    cmp r7, #0
    bne _L02f891d8
    ldrh r0, [r6, #6]
    cmp r0, #2
    blo _L02f89988
    ldrh r0, [r6, #0x30]
    tst r0, #0x8000
    movne r0, #1
    moveq r0, #0
    strh r0, [r8, #0x5e]
    b _L02f89988
_L02f891d8:
    add r0, sb, #0x28
    add r1, r6, #0x18
    mov r2, #6
    bl func_037c7668
    mov r2, #6
    add r0, sb, #0x2e
    add r1, r6, #0x1e
    bl func_037c7668
    ldrh r0, [r6, #6]
    cmp r0, #2
    blo _L02f89270
    sub r0, r0, #2
    strh r0, [r6, #6]
    ldrh r0, [r6, #0x30]
    tst r0, #0x8000
    movne r0, #1
    moveq r0, #0
    strh r0, [r8, #0x5e]
    bl func_037dd618
    mov r1, #0xe
    strh r1, [r0]
    strh r5, [r0, #2]
    strh r10, [r0, #4]
    str r6, [r0, #8]
    bl func_037dd5cc
    ldrh r7, [r6, #6]
    cmp r7, #0
    beq _L02f89294
    ldrb r0, [sb, #0x1f]
    bl ARM7i_QuarterAdjust_02F899F8
    str r7, [sp]
    str r6, [sp, #4]
    mov r3, r0
    mov r0, r5
    ldrh r1, [r6, #0x30]
    add r2, r6, #0x32
    bl ARM7I_02F8F6C8
    b _L02f89294
_L02f89270:
    strh r5, [r6, #6]
    strh r5, [r8, #0x5e]
    bl func_037dd618
    mov r1, #0xe
    strh r1, [r0]
    strh r1, [r0, #2]
    strh r10, [r0, #4]
    str r6, [r0, #8]
    bl func_037dd5cc
_L02f89294:
    ldr r0, [r8, #0x7bc]
    ldr r1, [r8, #0x7b8]
    cmp r0, r5
    cmpeq r1, r5
    beq _L02f89988
    bl func_037c6408
    orr r1, r1, r5
    orr r0, r0, #1
    str r0, [r8, #0x738]
    str r1, [r8, #0x73c]
    b _L02f89988
_L02f892c0:
    mov r0, #0
    str r0, [sp, #0x28]
    ldr r0, [r8, #0xc]
    cmp r0, #0
    beq _L02f89988
    ldrh r0, [sb, #0x12]
    cmp r0, #0
    bne _L02f892f8
    ldrh r1, [r8, #0x66]
    cmp r1, #1
    bne _L02f89300
    ldrh r0, [sb, #0x10]
    cmp r0, #0
    beq _L02f89300
_L02f892f8:
    bl ARM7i_PostEvent2D_02F89A0C
    b _L02f89988
_L02f89300:
    cmp r1, #0
    strneh r5, [r8, #0x66]
    ldrh r2, [sb, #0x16]
    ldrh r1, [sb, #0x14]
    ldrh r0, [r8, #0x70]
    mul r1, r2, r1
    add r0, r8, r0, lsl #2
    ldr r6, [r0, #0x74]
    add r2, r1, #0xa
    ldrh r0, [r8, #0x72]
    mov r1, r6
    cmp r0, r2
    movlo r2, r0
    add r0, sb, #0x10
    bl func_037c7668
    ldr r0, [pc, #0x528]
    ldrh r1, [r6]
    ldr r0, [r0, #0x550]
    cmp r1, #0
    ldrh r10, [r0, #0xbe]
    str r0, [sp, #0xc]
    bne _L02f893a0
    ldrh r0, [sb, #0x14]
    cmp r0, #1
    blo _L02f893a0
    mov r7, #0
    add r11, sb, #0x1a
    b _L02f8938c
_L02f89370:
    ldrh r1, [sb, #0x16]
    mla r0, r1, r7, r11
    ldrb r0, [r0, #3]
    bl ARM7i_QuarterAdjust_02F899F8
    cmp r0, r10
    movlo r10, r0
    add r7, r7, #1
_L02f8938c:
    ldrh r0, [sb, #0x14]
    cmp r7, r0
    blt _L02f89370
    ldr r0, [sp, #0xc]
    strh r10, [r0, #0xbe]
_L02f893a0:
    bl func_037c6408
    orr r0, r0, #1
    str r0, [sp, #0x20]
    mov r0, #0
    str r0, [sp, #0x2c]
    ldrh r0, [r6]
    orr r1, r1, #0
    str r0, [sp, #0x1c]
    ldr r0, [pc, #0x4c8]
    str r1, [sp, #0x24]
    rsb r0, r0, #0x18000
    add r11, r6, #0xa
    str r0, [sp, #0x30]
    b _L02f89560
_L02f893d8:
    ldrh r7, [r11, #4]
    ldrh r10, [r11]
    cmp r7, #1
    blo _L02f89544
    cmp r7, #0xf
    bhi _L02f89544
    cmp r10, #2
    blo _L02f89470
    ldr r0, [sp, #0x30]
    cmp r10, r0
    beq _L02f89470
    sub r0, r10, #2
    mov r0, r0, lsl #0x10
    movs r10, r0, lsr #0x10
    strh r10, [r11]
    ldrh r1, [r8, #0x86]
    mov r0, r4, lsl r7
    mov r0, r0, lsl #0x10
    orr r0, r1, r0, lsr #16
    strh r0, [r8, #0x86]
    ldr r0, [sp, #0x20]
    add r1, r8, r7, lsl #3
    str r0, [r1, #0x738]
    ldr r0, [sp, #0x24]
    str r0, [r1, #0x73c]
    beq _L02f89544
    ldrh r0, [r11, #2]
    mov r0, r0, asr #8
    and r0, r0, #0xff
    bl ARM7i_QuarterAdjust_02F899F8
    str r10, [sp]
    str r6, [sp, #4]
    mov r3, r0
    mov r0, r7
    ldrh r1, [r11, #8]
    add r2, r11, #0xa
    bl ARM7I_02F8F6C8
    b _L02f89544
_L02f89470:
    cmp r10, #0
    bne _L02f89544
    add r1, r8, r7, lsl #3
    ldr r0, [r1, #0x738]
    ldr r3, [r1, #0x73c]
    mov r1, r4, lsl r7
    str r1, [sp, #0x34]
    ldr r1, [sp, #0x1c]
    ldr r2, [r8, #0x7b8]
    orr r1, r1, r4, lsl r7
    str r1, [sp, #0x1c]
    ldr r1, [r8, #0x7bc]
    cmp r1, #0
    cmpeq r2, #0
    beq _L02f89544
    cmp r3, #0
    cmpeq r0, #0
    beq _L02f89544
    ldr r10, [sp, #0x20]
    subs r0, r10, r0
    ldr r10, [sp, #0x24]
    sbc r3, r10, r3
    cmp r3, r1
    cmpeq r0, r2
    bls _L02f89544
    bl ARM7i_TakeFlagged_02F88724
    movs r1, r0
    add r0, r8, r7, lsl #3
    str r5, [r0, #0x738]
    str r5, [r0, #0x73c]
    moveq r0, r5
    beq _L02f89514
    mov r0, #0x25
    str r0, [r1]
    ldr r0, [sp, #0x34]
    mov r2, r5
    str r0, [r1, #4]
    ldr r0, [pc, #0x384]
    str r0, [r1, #8]
    ldr r0, [pc, #0x360]
    bl func_037c5540
_L02f89514:
    cmp r0, #0
    bne _L02f89544
    bl func_037dd618
    mov r1, #0x80
    strh r1, [r0]
    mov r1, #8
    strh r1, [r0, #2]
    mov r1, #0x16
    strh r1, [r0, #4]
    mov r1, #0x25
    strh r1, [r0, #6]
    bl func_037dd5cc
_L02f89544:
    ldr r0, [sp, #0x2c]
    add r0, r0, #1
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    str r0, [sp, #0x2c]
    ldrh r0, [r6, #6]
    add r11, r11, r0
_L02f89560:
    ldrh r1, [r6, #4]
    ldr r0, [sp, #0x2c]
    cmp r0, r1
    blo _L02f893d8
    ldr r0, [sp, #0x1c]
    mov r10, #0
    mov r0, r0, lsl #0x10
    mov r1, r0, lsr #0x10
    mov r0, r10
    mov r7, #0xe
    bl ARM7i_02F8F17C
    ldrh r0, [r6]
    cmp r0, #0
    movne r0, #1
    strne r0, [sp, #0x28]
    bl func_037dd618
    strh r7, [r0]
    strh r10, [r0, #2]
    mov r1, #0xb
    strh r1, [r0, #4]
    str r6, [r0, #8]
    bl func_037dd5cc
    ldrh r0, [r8, #0x70]
    eor r0, r0, #1
    strh r0, [r8, #0x70]
    bl func_037c6ec0
    ldr r1, [sp, #0x28]
    cmp r1, #0
    ldreqsh r1, [r8, #0x62]
    subeq r1, r1, #1
    streqh r1, [r8, #0x62]
    ldrsh r1, [r8, #0x64]
    cmp r1, #0
    subgt r1, r1, #1
    strgth r1, [r8, #0x64]
    ldrsh r1, [r8, #0x62]
    cmp r1, #0
    ldrgtsh r1, [r8, #0x64]
    cmpgt r1, #0
    movgt r6, #1
    movle r6, #0
    bl func_037c6ed4
    cmp r6, #0
    beq _L02f89988
    ldr r0, [sp, #0x28]
    cmp r0, #1
    ldreqh r6, [sb, #0x10]
    ldrh r0, [r8, #0x44]
    ldrne r6, [pc, #0x26c]
    cmp r0, #0
    beq _L02f89654
    ldr r7, [pc, #0x264]
    mov r0, r7
    bl func_037c67bc
    str r6, [sp]
    mov r0, r7
    ldr r1, [r8, #0x48]
    ldr r2, [r8, #0x4c]
    ldr r3, [pc, #0x24c]
_L02f8964c:
    bl func_037c66d8
    b _L02f89988
_L02f89654:
    mov r0, r6
    bl ARM7i_PostEvent2B_02F89AA0
    b _L02f89988
_L02f89660:
    ldr r0, [r8, #0xc]
    mov r11, #0
    cmp r0, #0
    beq _L02f89988
    ldrh r0, [sb, #0xe]
    cmp r0, #0
    bne _L02f896c0
    ldr r1, [pc, #0x21c]
    mov r7, #1
    ldrh r0, [r1]
    ldrh r3, [r1, #2]
    ldrh r2, [r1]
    cmp r0, r2
    ldrhih r3, [r1, #2]
    mov r0, r2, asr #4
    orr r0, r0, r3, lsl #12
    ldrh r1, [r8, #0x82]
    mov r0, r0, lsl #0x10
    rsb r0, r1, r0, lsr #16
    mov r0, r0, lsl #0x10
    mov r0, r0, asr #0x10
    cmp r0, #0
    ble _L02f89988
    b _L02f896c4
_L02f896c0:
    mov r7, r11
_L02f896c4:
    bl func_037c6ec0
    ldrh r1, [r8, #0x84]
    mov r6, r0
    cmp r1, #0
    bne _L02f896dc
    b _L02f88b7c
_L02f896dc:
    ldr r0, [pc, #0x1a0]
    strh r5, [r8, #0x84]
    ldrh r10, [r8, #0x90]
    bl func_037c67bc
    mov r0, r6
    bl func_037c6ed4
    ldrh r3, [r8, #0x8c]
    mov r2, #1
    cmp r3, #0
    beq _L02f89724
    cmp r7, #0
    bne _L02f89720
    ldrh r1, [sb, #0x3e]
    add r0, r8, #0x100
    ldrh r0, [r0, #0x88]
    tst r1, r2, lsl r0
    bne _L02f89724
_L02f89720:
    mov r2, #0
_L02f89724:
    cmp r3, #0
    strneh r5, [r8, #0x8c]
    ldrh r0, [r8, #0x8e]
    cmp r0, #0
    beq _L02f8975c
    mov r0, #0
    cmp r2, #0
    strh r0, [r8, #0x8e]
    movne r0, #1
    mov r0, r0, lsl #0x10
    mov r1, r0, lsr #0x10
    mov r0, r7
    bl ARM7i_02F8F17C
    mov r11, r0
_L02f8975c:
    cmp r10, #0
    beq _L02f89988
    bl func_037dd618
    mov r6, r0
    mov r0, #0xe
    strh r0, [r6]
    cmp r7, #0
    movne r0, #9
    strneh r0, [r6, #2]
    bne _L02f897a0
    add r0, r8, #0x100
    ldrh r1, [sb, #0x3e]
    ldrh r0, [r0, #0x88]
    tst r1, r4, lsl r0
    movne r0, #0xf
    strneh r0, [r6, #2]
    streqh r5, [r6, #2]
_L02f897a0:
    mov r0, #0xd
    strh r0, [r6, #4]
    cmp r7, #0
    str r5, [r6, #8]
    bne _L02f897fc
    ldrh r1, [sb, #0x1c]
    add r0, sb, #0x28
    strh r1, [r6, #0xc]
    ldrh r2, [sb, #0x1e]
    add r1, r6, #0x10
    strh r2, [r6, #0xe]
    mov r2, #6
    bl func_037c7668
    mov r2, #6
    add r0, sb, #0x2e
    add r1, r6, #0x16
    bl func_037c7668
    ldrh r0, [sb, #0x3a]
    strh r0, [r6, #0x1c]
    ldrh r0, [sb, #0x3c]
    strh r0, [r6, #0x1e]
    ldrh r0, [sb, #0x3e]
    strh r0, [r6, #0x20]
_L02f897fc:
    mov r0, r6
    bl func_037dd5cc
    cmp r10, #0
    beq _L02f89988
    cmp r11, #1
    beq _L02f89820
    ldrh r0, [r8, #0x5e]
    cmp r0, #0
    bne _L02f89858
_L02f89820:
    ldrh r0, [r8, #0x46]
    cmp r0, #0
    beq _L02f89850
    ldr r6, [pc, #0x64]
    mov r0, r6
    bl func_037c67bc
    str r5, [sp]
    ldr r1, [r8, #0x50]
    ldr r2, [r8, #0x54]
    ldr r3, [pc, #0x58]
    mov r0, r6
    b _L02f8964c
_L02f89850:
    bl ARM7i_PostEvent2C_02F89BD0
    b _L02f89988
_L02f89858:
    strh r5, [r8, #0x5e]
    strh r4, [r8, #0x60]
    strh r5, [r8, #0x88]
    b _L02f89988
    dcd 0x02fcd79c /* literal loaded at 0x02f888d4, 0x02f89994 */
    dcd 0x02fce79c /* literal loaded at 0x02f88924, 0x02f88930, 0x02f88eb8, 0x02f8933c */
    dcd 0x00000182 /* literal loaded at 0x02f88948 */
    dcd 0x02fcd824 /* literal loaded at 0x02f88cac, 0x02f88e9c, 0x02f8950c, 0x02f8994c */
    dcd 0x02ffff98 /* literal loaded at 0x02f88e48 */
    dcd 0x00008002 /* literal loaded at 0x02f88e98 */
    dcd 0x000005e4 /* literal loaded at 0x02f88f58 */
    dcd 0x037e53e4 /* literal loaded at 0x02f8905c, 0x02f890cc, 0x02f896dc, 0x02f898c8 */
    dcd 0x000082ea /* literal loaded at 0x02f89070 */
    dcd 0x02f89b20 /* literal loaded at 0x02f890d8 */
    dcd 0x00008001 /* literal loaded at 0x02f893c0, 0x02f89504 */
    dcd 0x0000ffff /* literal loaded at 0x02f89620 */
    dcd 0x037e5410 /* literal loaded at 0x02f8962c, 0x02f8982c */
    dcd 0x02f89a8c /* literal loaded at 0x02f89648 */
    dcd 0x048080f8 /* literal loaded at 0x02f8967c */
    dcd 0x02f89bc4 /* literal loaded at 0x02f89844 */
_L02f898a8:
    add r0, r8, #0x700
    ldrh r0, [r0, #0xcc]
    cmp r0, #1
    ldreqh r0, [sb, #0x10]
    cmpeq r0, #0x20
    bne _L02f89908
    bl func_037c6ec0
    mov r6, r0
    ldr r0, [pc, #-0x4c]
    bl func_037c67bc
    mov r0, r6
    strh r5, [r8, #0x84]
    bl func_037c6ed4
    mov r0, r4
    mov r1, r5
    bl ARM7i_02F8F17C
    bl func_037dd618
    mov r1, #0x80
    strh r1, [r0]
    strh r5, [r0, #2]
    mov r1, #0x17
    strh r1, [r0, #4]
    strh r4, [r0, #6]
    b _L02f889d8
_L02f89908:
    bl ARM7i_TakeFlagged_02F88724
    movs r1, r0
    moveq r0, #0
    beq _L02f89958
    mov r0, #0x25
    str r0, [r1]
    ldr r0, [pc, #0x90]
    str r0, [r1, #8]
    ldrh r0, [r8]
    cmp r0, #9
    cmpne r0, #7
    ldreq r0, [pc, #0x80]
    streq r0, [r1, #4]
    beq _L02f8994c
    cmp r0, #0xa
    cmpne r0, #8
    streq r4, [r1, #4]
_L02f8994c:
    ldr r0, [pc, #-0xe0]
    mov r2, #0
    bl func_037c5540
_L02f89958:
    cmp r0, #0
    bne _L02f89988
_L02f89960:
    bl func_037dd618
    mov r1, #0x80
    strh r1, [r0]
    mov r1, #8
    strh r1, [r0, #2]
    mov r1, #0x16
    strh r1, [r0, #4]
    mov r1, #0x25
    strh r1, [r0, #6]
_L02f89984:
    bl func_037dd5cc
_L02f89988:
    mov r0, sb
    bl ARM7i_FreeBlock_02F899C0
    b _L02f888d4
_L02f89994:
    ldr r0, [pc, #-0x134]
    mov r1, sb
    add r0, r0, #0x58
    mov r2, #1
    bl func_037c5540
    b _L02f888d4
_L02f899ac:
    add sp, sp, #0x44
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x00008003 /* literal loaded at 0x02f89920 */
    dcd 0x00007ffe /* literal loaded at 0x02f89934 */
}
#endif

#if ARM7I_FUNCTION == 0x02f8b654
#pragma thumb off
extern void ARM7i_02F8B638(void);
extern void ARM7i_02F8BB30(void);
extern void ARM7i_BuildRequest_02F88410(void);
extern void ARM7i_Level_02F8860C(void);
extern void ARM7i_QuarterAdjust_02F8B624(void);
extern void ARM7i_Request1_02F89D74(void);
extern void ARM7i_Request20D_02F8A4A0(void);
extern void ARM7i_Request20E_02F8A514(void);
extern void ARM7i_Request2_02F89DCC(void);
extern void ARM7i_Request303_02F8A82C(void);
extern void ARM7i_Request308_02F8A8A0(void);
extern void func_037c3bc8(void);
extern void func_037c7448(void);
extern void func_037c75d4(void);
extern void func_037c7668(void);
extern void func_037dd5cc(void);
extern void func_037dd618(void);
/* rom: 0x02f8b654; 1244 bytes; arm. */
asm void ARM7I_02F8B654(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0xc8
    sub sp, sp, #0x400
    ldr r1, [pc, #0x4b4]
    mov sb, r0
    ldr r7, [r1, #0x550]
    ldrh r1, [r7]
    cmp r1, #2
    cmpne r1, #3
    cmpne r1, #5
    beq _L02f8b694
    bl func_037dd618
    mov r1, #0x26
    strh r1, [r0]
    mov r1, #3
    b _L02f8b788
_L02f8b694:
    ldr r0, [sb, #4]
    add r1, sp, #0x18
    str r0, [r7, #0x184]
    ldrh r10, [sb, #2]
    add r0, r7, #0x100
    strh r10, [r0, #0x90]
    ldrh r3, [sb, #0xa]
    add r0, sb, #0xc
    str r3, [sp, #0x10]
    mov r2, #6
    bl func_037c7668
    ldrh r5, [sb, #0x12]
    ldrh r11, [sb, #0x36]
    cmp r5, #2
    beq _L02f8b6dc
    cmp r5, #3
    beq _L02f8b6e8
    b _L02f8b6f4
_L02f8b6dc:
    mov r6, #1
    mov r5, #0
    b _L02f8b6f8
_L02f8b6e8:
    mov r6, #1
    mov r5, r6
    b _L02f8b6f8
_L02f8b6f4:
    mov r6, #0
_L02f8b6f8:
    add r1, sp, #0x4e
    add r0, sb, #0x16
    mov r2, #0x20
    ldrh r4, [sb, #0x14]
    bl func_037c7668
    ldrh r1, [sp, #0x18]
    ldr r0, [pc, #0x408]
    ldrh r8, [sb, #8]
    cmp r1, r0
    beq _L02f8b730
    tst r1, #1
    subne r0, r0, #1
    andne r0, r1, r0
    strneh r0, [sp, #0x18]
_L02f8b730:
    add r1, r7, #0x100
    ldrh r1, [r1, #0xf4]
    mov r0, r10, lsl #0x11
    ands r10, r1, r0, lsr #16
    beq _L02f8b778
    ldr r0, [r7, #0xc8]
    tst r0, #1
    beq _L02f8b758
    cmp r5, #1
    bne _L02f8b778
_L02f8b758:
    ldr r0, [sb, #4]
    cmp r0, #0
    beq _L02f8b778
    tst r0, #3
    bne _L02f8b778
    ldrh r0, [sb, #8]
    cmp r0, #0x40
    bhs _L02f8b798
_L02f8b778:
    bl func_037dd618
    mov r1, #0x26
    strh r1, [r0]
    mov r1, #6
_L02f8b788:
    strh r1, [r0, #2]
    mov r1, #4
    strh r1, [r0, #8]
    b _L02f8bb08
_L02f8b798:
    mov r0, #2
    strh r0, [r7, #0xe6]
    add r0, sp, #0x70
    bl ARM7i_Request308_02F8A8A0
    ldrh r1, [r0, #4]
    cmp r1, #0
    beq _L02f8b7c4
    mov r0, #0x308
_L02f8b7b8:
    mov r2, #1
_L02f8b7bc:
    bl ARM7i_02F8BB30
    b _L02f8bb0c
_L02f8b7c4:
    ldrh r0, [r0, #6]
    cmp r0, #0x10
    bne _L02f8b838
    mov r0, #0x26
    add r1, sp, #0x70
    bl ARM7i_BuildRequest_02F88410
    cmp r0, #0
    beq _L02f8bb0c
    add r0, sp, #0x70
    bl ARM7i_Request303_02F8A82C
    ldrh r1, [r0, #4]
    cmp r1, #0
    beq _L02f8b800
    ldr r0, [pc, #0x324]
    b _L02f8b7b8
_L02f8b800:
    mov r0, #3
    strh r0, [r7]
    mov r1, #1
    add r0, sp, #0x70
    mov r2, #0
    mov r3, r1
    bl ARM7i_Request1_02F89D74
    ldrh r1, [r0, #4]
    mov r0, #1
    cmp r1, #0
    beq _L02f8b834
    mov r2, r0
    b _L02f8b7bc
_L02f8b834:
    strh r0, [r7, #0xc6]
_L02f8b838:
    add r0, r7, #0x100
    ldrh r0, [r0, #0xee]
    cmp r5, #0
    bne _L02f8b878
    cmp r0, #1
    bne _L02f8b8ac
    add r0, sp, #0x70
    mov r1, #0
    bl ARM7i_Request20E_02F8A514
    ldrh r1, [r0, #4]
    cmp r1, #0
    beq _L02f8b86c
    b _L02f8b898
_L02f8b86c:
    add r1, r7, #0x100
    mov r0, #0
    b _L02f8b8a8
_L02f8b878:
    cmp r0, #0
    bne _L02f8b8ac
    add r0, sp, #0x70
    mov r1, #1
    bl ARM7i_Request20E_02F8A514
    ldrh r1, [r0, #4]
    cmp r1, #0
    beq _L02f8b8a0
_L02f8b898:
    ldr r0, [pc, #0x288]
    b _L02f8b7b8
_L02f8b8a0:
    add r1, r7, #0x100
    mov r0, #1
_L02f8b8a8:
    strh r0, [r1, #0xee]
_L02f8b8ac:
    cmp r6, #1
    bne _L02f8b900
    add r6, sp, #0x2e
    mov r1, #0xff
    mov r0, r6
    mov r2, #0x20
    bl func_037c75d4
    cmp r11, #0x20
    bhi _L02f8b8e0
    mov r0, r6
    mov r2, r11
    mov r1, #0
    bl func_037c75d4
_L02f8b8e0:
    add r1, sp, #0x2e
    add r0, sp, #0x70
    bl ARM7i_Request20D_02F8A4A0
    ldrh r1, [r0, #4]
    cmp r1, #0
    beq _L02f8b900
    ldr r0, [pc, #0x22c]
    b _L02f8b7b8
_L02f8b900:
    mov sb, #0
    mov r0, #5
    add r6, sp, #0x1e
    strh r0, [r7]
    mov r0, r6
    mov r1, sb
    mov r2, #0x10
    bl func_037c75d4
    mov r1, #1
_L02f8b924:
    mov r0, #1
    tst r10, r0, lsl r1
    addne r0, sb, #1
    movne r0, r0, lsl #0x10
    strneb r1, [r6, sb]
    movne sb, r0, lsr #0x10
    add r0, r1, #1
    mov r0, r0, lsl #0x10
    mov r1, r0, lsr #0x10
    cmp r1, #0xf
    blo _L02f8b924
    sub r0, r8, #0x40
    mov r1, #0x42
    bl func_037c3bc8
    add r1, sp, #0x4e
    stmia sp, {r1, r5}
    mov r1, r0
    add r3, sp, #0x1e
    str r3, [sp, #8]
    ldr r3, [sp, #0x10]
    sub r1, r8, r1, lsl #1
    str r3, [sp, #0xc]
    add r0, sp, #0x70
    add r1, r1, #0x5e
    add r2, sp, #0x18
    mov r3, r4
    bl ARM7i_Request2_02F89DCC
    mov r5, r0
    ldrh r1, [r5, #4]
    cmp r1, #0
    beq _L02f8b9a8
    mov r0, #2
    b _L02f8b7b8
_L02f8b9a8:
    bl func_037dd618
    ldrh r1, [r5, #8]
    mov r6, r0
    cmp r1, #0
    bne _L02f8b9e4
    mov r0, #0x26
    strh r0, [r6]
    mov r0, #0
    strh r0, [r6, #2]
    mov r0, #4
    strh r0, [r6, #8]
    mov r0, #0
    strh r0, [r6, #0xe]
    mov r0, r10, asr #1
    b _L02f8bb00
_L02f8b9e4:
    ldr sb, [r7, #0x184]
    mov r7, #0
    mov r2, r8
    mov r0, r7
    mov r1, sb
    add r8, r5, #0xa
    bl func_037c7448
    b _L02f8bad0
_L02f8ba04:
    ldrh r1, [r8]
    mov r0, r8
    mov r1, r1, lsl #0x11
    mov r11, r1, lsr #0x10
    mov r1, sb
    mov r2, r11
    bl func_037c7668
    cmp r4, #0
    beq _L02f8ba8c
    ldrh r2, [sb, #0xa]
    cmp r2, #0
    moveq r0, #0
    beq _L02f8ba70
    cmp r2, #0x20
    movhi r0, #0
    bhi _L02f8ba70
    mov r1, #0
    b _L02f8ba64
_L02f8ba4c:
    add r0, sb, r1
    ldrb r0, [r0, #0xc]
    cmp r0, #0
    movne r0, #1
    bne _L02f8ba70
    add r1, r1, #1
_L02f8ba64:
    cmp r1, r2
    blt _L02f8ba4c
    mov r0, #0
_L02f8ba70:
    cmp r0, #0
    bne _L02f8ba8c
    add r0, sp, #0x4e
    add r1, sb, #0xc
    mov r2, #0x20
    strh r4, [sb, #0xa]
    bl func_037c7668
_L02f8ba8c:
    add r0, r6, r7, lsl #2
    str sb, [r0, #0x10]
    ldrh r0, [r8, #2]
    and r0, r0, #0xff
    bl ARM7i_QuarterAdjust_02F8B624
    str r0, [sp, #0x14]
    bl ARM7i_Level_02F8860C
    add r1, r6, r7, lsl #1
    strh r0, [r1, #0x50]
    ldr r0, [sp, #0x14]
    bl ARM7i_02F8B638
    add sb, sb, r11
    tst sb, #2
    addne r0, sb, #2
    add r8, r8, r11
    bicne sb, r0, #3
    add r7, r7, #1
_L02f8bad0:
    ldrh r0, [r5, #8]
    cmp r7, r0
    blt _L02f8ba04
    mov r0, #0x26
    strh r0, [r6]
    mov r0, #0
    strh r0, [r6, #2]
    mov r0, #5
    strh r0, [r6, #8]
    ldrh r1, [r5, #8]
    mov r0, r10, asr #1
    strh r1, [r6, #0xe]
_L02f8bb00:
    strh r0, [r6, #0xa]
    mov r0, r6
_L02f8bb08:
    bl func_037dd5cc
_L02f8bb0c:
    add sp, sp, #0xc8
    add sp, sp, #0x400
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fce79c /* literal loaded at 0x02f8b660 */
    dcd 0x0000ffff /* literal loaded at 0x02f8b710 */
    dcd 0x00000303 /* literal loaded at 0x02f8b7f8 */
    dcd 0x0000020e /* literal loaded at 0x02f8b898 */
    dcd 0x0000020d /* literal loaded at 0x02f8b8f8 */
}
#endif

#if ARM7I_FUNCTION == 0x02f8bc70
#pragma thumb off
extern void ARM7i_02F8C190(void);
extern void ARM7i_BuildRequest_02F88410(void);
extern void ARM7i_FillRing_02F88598(void);
extern void ARM7i_Level_02F8860C(void);
extern void ARM7i_Request1_02F89D74(void);
extern void ARM7i_Request20B_02F8A448(void);
extern void ARM7i_Request216_02F8A680(void);
extern void ARM7i_Request303_02F8A82C(void);
extern void ARM7i_Request3_02F89E80(void);
extern void ARM7i_Request4_02F89EF8(void);
extern void ARM7i_Request6_02F89FEC(void);
extern void ARM7i_SetRateA_02F887C0(void);
extern void ARM7i_SetRateB_02F88808(void);
extern void _s32_div_f(void);
extern void func_037c6408(void);
extern void func_037c6ec0(void);
extern void func_037c6ed4(void);
extern void func_037c7448(void);
extern void func_037c7668(void);
extern void func_037dd5cc(void);
extern void func_037dd618(void);
/* rom: 0x02f8bc70; 1312 bytes; arm. */
asm void ARM7I_02F8BC70(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x250
    ldr r1, [pc, #0x4fc]
    mov sb, r0
    ldr r10, [r1, #0x550]
    ldr r8, [r1, #0x54c]
    ldrh r1, [r10]
    mov r11, #3
    cmp r1, #2
    mov r7, #0xc
    mov r6, #6
    mov r5, #1
    mov r4, #0
    bne _L02f8bcb4
    ldr r0, [r10, #0xc8]
    tst r0, #1
    beq _L02f8bcc4
_L02f8bcb4:
    bl func_037dd618
    strh r7, [r0]
    strh r11, [r0, #2]
_L02f8bcc0:
    b _L02f8bf8c
_L02f8bcc4:
    ldr r0, [sb, #4]
    add r1, r8, #0x10
    mov r2, #0xc0
    bl func_037c7668
    ldrh r0, [r8, #0x4c]
    cmp r0, #0x10
    blo _L02f8bd00
    ldrb r0, [r8, #0x5b]
    tst r0, #1
    bne _L02f8bd00
    bl func_037dd618
    strh r7, [r0]
    mov r1, #0xb
    strh r1, [r0, #2]
    b _L02f8bcc0
_L02f8bd00:
    ldrh r1, [r8, #0x46]
    add r0, r10, #0x100
    ldrh r0, [r0, #0xf4]
    mov r1, r5, lsl r1
    tst r1, r0
    beq _L02f8bd24
    rsb r0, r5, #0x2000
    tst r0, r1, asr #1
    bne _L02f8bd34
_L02f8bd24:
    bl func_037dd618
    strh r7, [r0]
    strh r6, [r0, #2]
    b _L02f8bcc0
_L02f8bd34:
    bl func_037dd618
    strh r7, [r0]
    strh r4, [r0, #2]
    strh r6, [r0, #8]
    bl func_037dd5cc
    add r1, r10, #0x100
    ldrh r0, [r1, #0xec]
    cmp r0, #1
    ldrh r0, [r8, #0x3e]
    bne _L02f8bd70
    tst r0, #1
    strneh r5, [r1, #0xec]
    moveq r0, #2
    streqh r0, [r1, #0xec]
    b _L02f8bd80
_L02f8bd70:
    tst r0, #2
    movne r0, #2
    strneh r0, [r1, #0xec]
    streqh r5, [r1, #0xec]
_L02f8bd80:
    ldrh r0, [r8, #0x3c]
    add r1, sp, #0x50
    tst r0, #0x20
    add r0, r10, #0x100
    strneh r5, [r0, #0xee]
    streqh r4, [r0, #0xee]
    ldrh r0, [r8, #0x4c]
    cmp r0, #0
    streqh r11, [r10, #0xe6]
    movne r0, #2
    strneh r0, [r10, #0xe6]
    mov r0, #0xc
    bl ARM7i_BuildRequest_02F88410
    cmp r0, #0
    beq _L02f8c170
    add r0, sp, #0x50
    mov r1, r4
    bl ARM7i_Request216_02F8A680
    ldrh r1, [r0, #4]
    cmp r1, #0
    beq _L02f8bde4
    ldr r0, [pc, #0x3a4]
_L02f8bdd8:
    mov r2, r4
_L02f8bddc:
    bl ARM7i_02F8C190
    b _L02f8c170
_L02f8bde4:
    ldrh r0, [r8, #0x4c]
    cmp r0, #0x10
    bhs _L02f8be40
    ldrh r1, [r8, #0x42]
    cmp r1, #0
    moveq r0, #1
    beq _L02f8be0c
    ldr r0, [pc, #0x37c]
    bl _s32_div_f
    add r0, r0, #1
_L02f8be0c:
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    cmp r0, #0xff
    movhi r0, #0xff
    mov r1, r0, lsl #0x10
    add r0, sp, #0x50
    mov r1, r1, lsr #0x10
    bl ARM7i_Request20B_02F8A448
    ldrh r1, [r0, #4]
    cmp r1, #0
    beq _L02f8be40
    ldr r0, [pc, #0x348]
    b _L02f8be58
_L02f8be40:
    add r0, sp, #0x50
    bl ARM7i_Request303_02F8A82C
    ldrh r1, [r0, #4]
    cmp r1, #0
    beq _L02f8be60
    ldr r0, [pc, #0x330]
_L02f8be58:
    mov r2, #0
    b _L02f8bddc
_L02f8be60:
    strh r11, [r10]
    ldr r0, [sb, #0x20]
    mov r2, r4
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    mov r0, r0, lsl #0x10
    mov r11, r0, lsr #0x10
    add r0, sp, #0x50
    mov r1, r11
    mov r3, r5
    bl ARM7i_Request1_02F89D74
    ldrh r1, [r0, #4]
    cmp r1, #0
    beq _L02f8bea4
    mov r0, r5
    b _L02f8bdd8
_L02f8bea4:
    strh r11, [r10, #0xc6]
    add r1, sp, #0xc
    add r0, r8, #0x10
    mov r2, #0x40
    bl func_037c7668
    ldrh r0, [r10, #0xe6]
    cmp r0, #2
    bne _L02f8befc
    mov r0, #0x20
    strh r0, [sp, #0x16]
    ldr r0, [r8, #0x54]
    add r1, sp, #0x20
    strh r0, [sp, #0x18]
    ldr r2, [r8, #0x54]
    add r0, sb, #8
    mov r2, r2, lsr #0x10
    strh r2, [sp, #0x1a]
    ldrh r3, [r8, #0x58]
    mov r2, #0x18
    strh r3, [sp, #0x1c]
    strh r4, [sp, #0x1e]
    bl func_037c7668
_L02f8befc:
    add r2, sp, #0xc
    add r0, sp, #0x50
    mov r1, #0x7d0
    bl ARM7i_Request3_02F89E80
    ldrh r1, [r0, #4]
    cmp r1, #0
    ldreqh r2, [r0, #6]
    cmpeq r2, #0
    beq _L02f8bf2c
    ldrh r2, [r0, #6]
    mov r0, #3
    b _L02f8bddc
_L02f8bf2c:
    add r1, r10, #0x8a
    mov r2, r6
    add r0, r0, #8
    add r1, r1, #0x100
    bl func_037c7668
    add r11, sp, #6
    add r0, r10, #0x8a
    add r0, r0, #0x100
    mov r1, r11
    mov r2, r6
    bl func_037c7668
    ldrh r2, [sb, #0x26]
    mov r1, r11
    mov r3, #0x7d0
    add r0, sp, #0x50
    bl ARM7i_Request4_02F89EF8
    ldrh r1, [r0, #4]
    cmp r1, #0xc
    ldreqh r2, [r0, #6]
    cmpeq r2, #0x13
    bne _L02f8bf98
_L02f8bf80:
    bl func_037dd618
    strh r7, [r0]
    strh r7, [r0, #2]
_L02f8bf8c:
    strh r6, [r0, #8]
    bl func_037dd5cc
    b _L02f8c170
_L02f8bf98:
    cmp r1, #0
    ldreqh r2, [r0, #6]
    cmpeq r2, #0
    beq _L02f8bfb4
    ldrh r2, [r0, #6]
    mov r0, #4
    b _L02f8bddc
_L02f8bfb4:
    add sb, sp, #0
    add r0, r10, #0x8a
    mov r1, sb
    mov r2, r6
    add r0, r0, #0x100
    bl func_037c7668
    add r0, sp, #0x50
    mov r1, sb
    mov r2, #1
    mov r3, #0x7d0
    bl ARM7i_Request6_02F89FEC
    mov sb, r0
    bl func_037c6ec0
    ldrh r2, [sb, #4]
    mov r11, r0
    cmp r2, #0xc
    ldreqh r1, [sb, #6]
    cmpeq r1, #0x13
    bne _L02f8c008
    bl func_037c6ed4
    b _L02f8bf80
_L02f8c008:
    cmp r2, #0
    ldreqh r0, [sb, #6]
    cmpeq r0, #0
    beq _L02f8c030
    mov r0, r11
    bl func_037c6ed4
    ldrh r1, [sb, #4]
    ldrh r2, [sb, #6]
    mov r0, #6
    b _L02f8bddc
_L02f8c030:
    ldrh r1, [sb, #8]
    add r0, r10, #0x100
    strh r1, [r0, #0x88]
    ldrh r0, [r8, #0x58]
    add r1, r10, #0x1f8
    strh r0, [r10, #0xba]
    mov r0, #1
    mov r2, #0x10
    bl func_037c7448
    ldrh r0, [r8, #0x12]
    and r0, r0, #0xff
    tst r0, #2
    mov r0, r0, asr #2
    addeq r0, r0, #0x19
    and r6, r0, #0xff
    mov r0, r6
    bl ARM7i_Level_02F8860C
    strh r0, [r10, #0xbc]
    mov r0, r6
    bl ARM7i_FillRing_02F88598
    bl func_037c6ec0
    add r1, r10, #0x100
    strh r5, [r1, #0x82]
    strh r5, [r10, #0x86]
    ldr r1, [r10, #0x7bc]
    ldr r2, [r10, #0x7b8]
    cmp r1, r4
    mov r6, r0
    cmpeq r2, r4
    beq _L02f8c0bc
    bl func_037c6408
    orr r0, r0, r5
    str r0, [r10, #0x738]
    orr r0, r1, r4
    str r0, [r10, #0x73c]
_L02f8c0bc:
    mov r0, #8
    strh r0, [r10]
    ldrb r0, [r8, #0x5b]
    tst r0, #4
    movne r1, #0x2a
    ldrh r0, [r8, #0x5c]
    moveq r1, #0
    add r0, r0, r1
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    bl ARM7i_SetRateA_02F887C0
    ldrb r0, [r8, #0x5b]
    tst r0, #4
    movne r1, #6
    ldrh r0, [r8, #0x5e]
    moveq r1, #0
    add r0, r0, r1
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    bl ARM7i_SetRateB_02F88808
    mov r0, r6
    bl func_037c6ed4
    strh r5, [r10, #0xc2]
    bl func_037dd618
    mov r5, r0
    strh r7, [r5]
    strh r4, [r5, #2]
    mov r0, #7
    strh r0, [r5, #8]
    add r0, r10, #0x100
    ldrh r2, [r0, #0x88]
    add r1, r10, #0x8a
    strh r2, [r5, #0xa]
    add r0, r1, #0x100
    add r1, r5, #0x10
    mov r2, #6
    bl func_037c7668
    ldrh r1, [r10, #0x30]
    mov r0, r5
    strh r1, [r5, #0x16]
    ldrh r1, [r10, #0x32]
    strh r1, [r5, #0x18]
    bl func_037dd5cc
    mov r0, r11
    bl func_037c6ed4
_L02f8c170:
    add sp, sp, #0x250
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fce79c /* literal loaded at 0x02f8bc78 */
    dcd 0x00000216 /* literal loaded at 0x02f8bdd4 */
    dcd 0x00002710 /* literal loaded at 0x02f8be00 */
    dcd 0x0000020b /* literal loaded at 0x02f8be38 */
    dcd 0x00000303 /* literal loaded at 0x02f8be54 */
}
#endif

#if ARM7I_FUNCTION == 0x02f8c21c
#pragma thumb off
extern void ARM7I_02F8F4C4(void);
extern void ARM7i_02F8C7A8(void);
extern void ARM7i_02F8C86C(void);
extern void ARM7i_02F8C8B0(void);
extern void ARM7i_02F8D854(void);
extern void ARM7i_02F8F17C(void);
extern void ARM7i_Apply_02F88674(void);
extern void ARM7i_ClearRates_02F8878C(void);
extern void ARM7i_Request0_02F89D28(void);
extern void ARM7i_Request302_02F8A814(void);
extern void ARM7i_Request5_02F89F78(void);
extern void func_037c6ec0(void);
extern void func_037c6ed4(void);
extern void func_037c75d4(void);
extern void func_037c7668(void);
extern void func_037dd5cc(void);
extern void func_037dd618(void);
/* rom: 0x02f8c21c; 1420 bytes; arm. */
asm void ARM7I_02F8C21C(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x224
    ldr r3, [pc, #0x574]
    ldr r4, [r0, #4]
    movs r10, r1
    mov r1, r4, lsl #0x10
    ldrne r0, [r0, #8]
    mov r5, #0
    moveq r0, #0
    mov r0, r0, lsl #0x10
    ldr r8, [r3, #0x550]
    mov sb, r1, lsr #0x10
    ldrh r1, [r8]
    mov r0, r0, lsr #0x10
    add r4, sp, #0x1e
    str r2, [sp]
    str r0, [sp, #8]
    cmp r1, #9
    mov r6, r5
    beq _L02f8c274
    cmp r1, #7
    bne _L02f8c284
_L02f8c274:
    ldr r0, [r8, #0xc]
    cmp r0, #1
    moveq r6, #1
    b _L02f8c384
_L02f8c284:
    cmp r1, #0xa
    beq _L02f8c294
    cmp r1, #8
    bne _L02f8c350
_L02f8c294:
    bl func_037c6ec0
    add r1, r8, #0x100
    ldrh r1, [r1, #0x82]
    mov r7, r0
    cmp r1, #0
    bne _L02f8c2ec
    bl func_037c6ed4
    cmp r10, #0
    bne _L02f8c2e4
    bl func_037dd618
    mov r1, #0xd
    strh r1, [r0]
    mov r1, #3
    strh r1, [r0, #2]
    mov r1, #0
    strh r1, [r0, #4]
    strh r1, [r0, #6]
    strh sb, [r0, #8]
    strh r1, [r0, #0xa]
    bl func_037dd5cc
_L02f8c2e4:
    mov r0, #0
    b _L02f8c794
_L02f8c2ec:
    ldr r0, [r8, #0xc]
    cmp r0, #1
    bne _L02f8c328
    mov r0, #0
    mov r1, r0
    bl ARM7i_02F8F17C
    mov r0, #0
    str r0, [r8, #0xc]
    mov r6, #1
    bl ARM7i_02F8D854
    bl ARM7i_Apply_02F88674
    ldrh r0, [r8]
    cmp r0, #0xa
    moveq r0, #8
    streqh r0, [r8]
_L02f8c328:
    add r2, r8, #0x100
    mov r1, #0
    strh r1, [r2, #0x82]
    strh r1, [r8, #0x86]
    str r1, [r8, #0x14]
    str r1, [r8, #0x10]
    mov r0, r7
    str r1, [r8, #0x1c]
    bl func_037c6ed4
    b _L02f8c384
_L02f8c350:
    cmp r10, #0
    bne _L02f8c380
    bl func_037dd618
    mov r1, #0xd
    strh r1, [r0]
    mov r1, #3
    strh r1, [r0, #2]
    strh r5, [r0, #4]
    strh r5, [r0, #6]
    strh sb, [r0, #8]
    strh r5, [r0, #0xa]
    bl func_037dd5cc
_L02f8c380:
    b _L02f8c2e4
_L02f8c384:
    ldrh r0, [r8]
    cmp r0, #0xa
    beq _L02f8c398
    cmp r0, #8
    bne _L02f8c5a0
_L02f8c398:
    add r0, r8, #0x8a
    mov r1, r4
    add r0, r0, #0x100
    mov r2, #6
    bl func_037c7668
    mov r5, #0
    b _L02f8c434
_L02f8c3b4:
    add r0, sp, #0x24
    mov r1, r4
    mov r2, #3
    bl ARM7i_Request5_02F89F78
    ldrh r1, [r0, #4]
    cmp r1, #7
    bgt _L02f8c3f0
    bge _L02f8c3f8
    cmp r1, #1
    bgt _L02f8c400
    cmp r1, #0
    blt _L02f8c400
    cmpne r1, #1
    beq _L02f8c43c
    b _L02f8c400
_L02f8c3f0:
    cmp r1, #0xc
    bne _L02f8c400
_L02f8c3f8:
    add r5, r5, #1
    b _L02f8c434
_L02f8c400:
    cmp r10, #0
    mov r2, sb
    mov r0, #5
    mov r3, #0
    beq _L02f8c41c
    bl ARM7i_02F8C8B0
    b _L02f8c420
_L02f8c41c:
    bl ARM7i_02F8C86C
_L02f8c420:
    cmp r6, #0
    beq _L02f8c430
    mov r0, #1
    bl ARM7I_02F8F4C4
_L02f8c430:
    b _L02f8c2e4
_L02f8c434:
    cmp r5, #2
    blt _L02f8c3b4
_L02f8c43c:
    mov r0, #0
    strh r0, [r8, #0xc2]
    mov r0, #3
    mov r5, #1
    strh r0, [r8]
    add r0, sp, #0x24
    mov r1, r5
    bl ARM7i_Request0_02F89D28
    ldrh r1, [r0, #4]
    cmp r1, #0
    beq _L02f8c49c
    cmp r10, #0
    mov r0, #0
    mov r2, sb
    mov r3, r5
    beq _L02f8c484
    bl ARM7i_02F8C8B0
    b _L02f8c488
_L02f8c484:
    bl ARM7i_02F8C86C
_L02f8c488:
    cmp r6, #0
    beq _L02f8c498
    mov r0, #1
    bl ARM7I_02F8F4C4
_L02f8c498:
    b _L02f8c2e4
_L02f8c49c:
    add r0, sp, #0x24
    bl ARM7i_Request302_02F8A814
    ldrh r1, [r0, #4]
    cmp r1, #0
    beq _L02f8c4e4
    ldr r0, [pc, #0x2ec]
    cmp r10, #0
    mov r2, sb
    mov r3, r5
    beq _L02f8c4cc
    bl ARM7i_02F8C8B0
    b _L02f8c4d0
_L02f8c4cc:
    bl ARM7i_02F8C86C
_L02f8c4d0:
    cmp r6, #0
    beq _L02f8c4e0
    mov r0, #1
    bl ARM7I_02F8F4C4
_L02f8c4e0:
    b _L02f8c2e4
_L02f8c4e4:
    mov r0, #2
    strh r0, [r8]
    mov r0, #0
    mov r1, r0
    str r0, [r8, #0x198]
    add r4, r8, #0x100
    mov r3, r1
    add r0, r8, #0x19c
    mov r2, #0x50
    strh r3, [r4, #0x96]
    bl func_037c75d4
    bl ARM7i_ClearRates_02F8878C
    cmp r10, #1
    bne _L02f8c57c
    bl func_037dd618
    mov r4, r0
    mov r0, #0xc
    strh r0, [r4]
    mov r0, #0
    strh r0, [r4, #2]
    mov r0, #9
    strh r0, [r4, #8]
    ldr r0, [sp, #8]
    mov r2, #6
    strh r0, [r4, #0xc]
    add r0, r8, #0x100
    ldrh r1, [r0, #0x88]
    add r0, sp, #0x1e
    strh r1, [r4, #0xa]
    add r1, r4, #0x10
    bl func_037c7668
    ldrh r1, [r8, #0x30]
    mov r0, r4
    strh r1, [r4, #0x16]
    ldrh r1, [r8, #0x32]
    strh r1, [r4, #0x18]
    bl func_037dd5cc
    b _L02f8c58c
_L02f8c57c:
    mov r0, #0
    add r2, sp, #0x1e
    mov r1, r0
    bl ARM7i_02F8C7A8
_L02f8c58c:
    cmp r6, #0
    beq _L02f8c784
    mov r0, #1
    bl ARM7I_02F8F4C4
    b _L02f8c784
_L02f8c5a0:
    mov r7, #1
    b _L02f8c77c
_L02f8c5a8:
    mov r0, #1
    mov r11, r0, lsl r7
    add r0, r8, #0x100
    ldrh r0, [r0, #0x82]
    and r0, r0, sb
    tst r11, r0
    beq _L02f8c778
    mov r0, r7, lsl #0x10
    mov r0, r0, lsr #0x10
    str r0, [sp, #4]
    add r0, r8, #0x128
    sub r1, r7, #1
    mov r2, #6
    str r0, [sp, #0xc]
    mul r0, r1, r2
    ldr r1, [sp, #0xc]
    str r0, [sp, #0x10]
    add r0, r1, r0
    add r1, sp, #0x18
    bl func_037c7668
    mov r4, #0
    b _L02f8c660
_L02f8c600:
    add r0, sp, #0x24
    add r1, sp, #0x18
    mov r2, #3
    bl ARM7i_Request5_02F89F78
    ldrh r1, [r0, #4]
    cmp r1, #0
    beq _L02f8c668
    cmp r1, #7
    cmpne r1, #0xc
    addeq r4, r4, #1
    beq _L02f8c660
    cmp r10, #0
    mov r2, sb
    mov r0, #5
    mov r3, r5
    beq _L02f8c648
    bl ARM7i_02F8C8B0
    b _L02f8c64c
_L02f8c648:
    bl ARM7i_02F8C86C
_L02f8c64c:
    cmp r6, #0
    beq _L02f8c65c
    mov r0, #1
    bl ARM7I_02F8F4C4
_L02f8c65c:
    b _L02f8c2e4
_L02f8c660:
    cmp r4, #2
    blt _L02f8c600
_L02f8c668:
    bl func_037c6ec0
    add r1, r8, #0x100
    ldrh r2, [r1, #0x82]
    str r0, [sp, #0x14]
    tst r2, r11
    beq _L02f8c774
    ldr r3, [sp, #0xc]
    ldr r0, [sp, #0x10]
    mov r4, #1
    add r0, r3, r0
    ldr r3, [sp, #4]
    mov r3, r4, lsl r3
    mov r3, r3, lsl #0x10
    orr r5, r5, r3, lsr #16
    mvn r3, r11
    mov r3, r3, lsl #0x10
    and r2, r2, r3, lsr #16
    strh r2, [r1, #0x82]
    ldr r1, [sp, #4]
    ldrh r4, [r8, #0x86]
    add r2, r8, r1, lsl #3
    and r1, r4, r3, lsr #16
    strh r1, [r8, #0x86]
    mov r1, #0
    str r1, [r2, #0x738]
    mov r4, #6
    str r1, [r2, #0x73c]
    mov r2, r4
    bl func_037c75d4
    ldr r0, [sp, #0x14]
    bl func_037c6ed4
    cmp r10, #1
    bne _L02f8c748
    bl func_037dd618
    mov r2, r4
    mov r4, r0
    mov r0, #8
    strh r0, [r4]
    mov r0, #0
    strh r0, [r4, #2]
    mov r0, #9
    strh r0, [r4, #8]
    ldr r0, [sp, #8]
    add r1, r4, #0xa
    strh r0, [r4, #0x12]
    ldr r0, [sp, #4]
    strh r0, [r4, #0x10]
    add r0, sp, #0x18
    bl func_037c7668
    ldrh r1, [r8, #0x30]
    mov r0, r4
    strh r1, [r4, #0x2c]
    ldrh r1, [r8, #0x32]
    strh r1, [r4, #0x2e]
    bl func_037dd5cc
    b _L02f8c75c
_L02f8c748:
    mov r1, r7, lsl #0x10
    mov r0, #1
    mov r1, r1, lsr #0x10
    add r2, sp, #0x18
    bl ARM7i_02F8C7A8
_L02f8c75c:
    cmp r6, #0
    beq _L02f8c778
    mov r0, r11, lsl #0x10
    mov r0, r0, lsr #0x10
    bl ARM7I_02F8F4C4
    b _L02f8c778
_L02f8c774:
    bl func_037c6ed4
_L02f8c778:
    add r7, r7, #1
_L02f8c77c:
    cmp r7, #0x10
    blt _L02f8c5a8
_L02f8c784:
    ldr r0, [sp]
    cmp r0, #0
    strneh r5, [r0]
    mov r0, #1
_L02f8c794:
    add sp, sp, #0x224
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fce79c /* literal loaded at 0x02f8c224 */
    dcd 0x00000302 /* literal loaded at 0x02f8c4b0 */
}
#endif

#if ARM7I_FUNCTION == 0x02f8d2bc
#pragma thumb off
extern void ARM7i_FillInfo_02F8834C(void);
extern void ARM7i_Request245_02F8A730(void);
extern void func_037dd5cc(void);
extern void func_037dd618(void);
/* rom: 0x02f8d2bc; 248 bytes; arm. */
asm void ARM7I_02F8D2BC(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x280
    ldr r1, [pc, #0xe0]
    ldr r2, [r0, #4]
    ldr r5, [r1, #0x550]
    add r4, sp, #0
    str r2, [r5, #0xe8]
    ldr r1, [r0, #8]
    strh r1, [r5, #0xec]
    ldr r1, [r0, #0xc]
    str r1, [r5, #0xf0]
    ldr r1, [r0, #0x10]
    strh r1, [r5, #0xf4]
    ldr r0, [r0, #0x14]
    and r0, r0, #0xff
    tst r0, #1
    movne r1, #1
    moveq r1, #0
    strh r1, [r5, #0xf6]
    tst r0, #2
    movne r1, #1
    moveq r1, #0
    strh r1, [r5, #0xfa]
    tst r0, #4
    movne r1, #1
    moveq r1, #0
    strh r1, [r5, #0xfc]
    tst r0, #8
    movne r0, #1
    moveq r0, #0
    strh r0, [r5, #0xfe]
    mov r0, r4
    add r1, r5, #0xe8
    bl ARM7i_FillInfo_02F8834C
    ldrh r1, [r5, #0xec]
    add r0, sp, #0x80
    add r1, r1, #0x10
    mov r1, r1, lsl #0x10
    mov r2, r4
    mov r1, r1, lsr #0x10
    bl ARM7i_Request245_02F8A730
    mov r4, r0
    bl func_037dd618
    mov r1, #0x18
    strh r1, [r0]
    ldrh r1, [r4, #4]
    cmp r1, #0
    moveq r1, #0
    movne r1, #1
    strh r1, [r0, #2]
    ldrh r1, [r4, #4]
    cmp r1, #0
    ldrne r1, [pc, #0x1c]
    strneh r1, [r0, #4]
    ldrneh r1, [r4, #4]
    strneh r1, [r0, #6]
    bl func_037dd5cc
    add sp, sp, #0x280
    ldmia sp!, {r3, r4, r5, lr}
    bx lr
    dcd 0x02fce79c /* literal loaded at 0x02f8d2c4 */
    dcd 0x00000245 /* literal loaded at 0x02f8d38c */
}
#endif

#if ARM7I_FUNCTION == 0x02f8e0ac
#pragma thumb off
extern void ARM7i_Request101_02F8A250(void);
extern void func_037c5794(void);
extern void func_037c57e8(void);
extern void func_037c7460(void);
/* rom: 0x02f8e0ac; 1216 bytes; arm. */
asm void ARM7I_02F8E0AC(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x25c
    ldr r0, [pc, #0x4a8]
    ldr sb, [r0, #0x550]
    add r1, sb, #0x100
    ldrh r0, [r1, #0x82]
    cmp r0, #0
    beq _L02f8e558
    mov r0, #0
    strh r0, [sp, #0x58]
    ldrh r10, [sb, #0x38]
    ldrh r3, [sb, #0x80]
    str r0, [sp, #0x10]
    add r0, r10, #0x1f
    bic r2, r0, #0x1f
    add r0, sp, #0x58
    cmp r3, r2
    ldr r8, [sb, #0x7c]
    str r0, [sp, #0x30]
    movlt r7, #1
    blt _L02f8e524
    ldrh r0, [r1, #0x88]
    cmp r0, #0x10
    movhs r7, #1
    bhs _L02f8e524
    ldrh r0, [sb]
    cmp r0, #9
    moveq r0, #1
    streq r0, [sp, #0x10]
    beq _L02f8e130
    cmp r0, #0xa
    movne r7, #1
    bne _L02f8e524
_L02f8e130:
    ldr r0, [sp, #0x30]
    mov r6, #0
    cmp r10, #0
    strh r6, [r0]
    movlt r7, #1
    blt _L02f8e524
    mov r0, #1
    str r0, [sp, #0x14]
    ldr r0, [sp, #0x10]
    cmp r0, #0
    beq _L02f8e170
    add r0, sb, #0x700
    ldrh r0, [r0, #0xc6]
    cmp r0, #0
    strne r6, [sp, #0x14]
    b _L02f8e174
_L02f8e170:
    str r6, [sp, #0x14]
_L02f8e174:
    add r0, sb, #0x31c
    mov r1, #0
    add r0, r0, #0x400
    str r1, [sp, #0xc]
    mov r7, #1
    bl func_037c5794
    ldr r0, [sb, #0x734]
    cmp r0, #1
    bne _L02f8e1a8
    add r0, sb, #0x31c
    add r0, r0, #0x400
    bl func_037c57e8
    b _L02f8e524
_L02f8e1a8:
    add r0, sb, #0x2f8
    ldr r11, [sp, #0xc]
    str r7, [sb, #0x734]
    str r0, [sp, #0x18]
    b _L02f8e504
_L02f8e1bc:
    add r0, sb, #0x30c
    mov r1, r11, lsl #2
    add r0, r0, #0x400
    ldrh r5, [r0, r1]
    add r0, r0, r11, lsl #2
    str r0, [sp, #0x1c]
    add r0, sb, #0x2fc
    add r0, r0, #0x400
    add r0, r0, r11, lsl #2
    str r0, [sp, #0x20]
    ldr r0, [sp, #0x1c]
    str r0, [sp, #0x24]
    ldr r0, [pc, #0x374]
    str r0, [sp, #0x28]
    str r0, [sp, #0x34]
    str r0, [sp, #0x38]
    add r0, sb, #0x100
    str r0, [sp, #0x3c]
    ldr r0, [sp, #0x28]
    sub r0, r0, #0x8000
    str r0, [sp, #0x40]
    ldr r0, [sp, #0x28]
    str r0, [sp, #0x44]
    add r0, sb, #0x700
    str r0, [sp, #0x48]
    ldr r0, [sp, #0x28]
    str r0, [sp, #0x4c]
    str r0, [sp, #0x50]
    str r0, [sp, #0x54]
    b _L02f8e4ec
_L02f8e234:
    ldr r0, [sp, #0x18]
    ldr r2, [sp, #0xc]
    add r4, r0, r5, lsl #5
    ldrh r0, [r4, #2]
    mov r1, #1
    str r0, [sp, #8]
    tst r2, r1, lsl r0
    bne _L02f8e4a8
    ldr r0, [sp, #0x14]
    cmp r0, #0
    ldr r0, [sp, #8]
    orr r0, r2, r1, lsl r0
    str r0, [sp, #0xc]
    ldrh r0, [r4, #6]
    and r1, r0, r1
    str r1, [sp, #0x2c]
    beq _L02f8e280
    bics r1, r1, #1
    bne _L02f8e4a8
_L02f8e280:
    ldr r1, [sp, #8]
    mov r2, #2
    tst r1, #8
    movne r1, #1
    strne r1, [sp, #4]
    moveq r1, #0
    streq r1, [sp, #4]
    ldr r1, [sp, #0x10]
    mov r3, #0
    cmp r1, #0
    orrne r1, r0, #1
    ldrne r0, [sp, #0x38]
    cmpne r1, r0
    movne r0, #1
    strne r0, [sp]
    moveq r0, #0
    streq r0, [sp]
    ldrh r0, [r4, #0xe]
    and r1, r0, #1
    cmp r1, #1
    addeq r0, r0, #1
    streqh r0, [r4, #0xe]
    ldr r0, [sp, #4]
    ldrh r1, [r4, #0xe]
    cmp r0, #0
    moveq r2, #0
    cmp r7, #0
    moveq r3, #2
    ldr r0, [sp]
    add r1, r1, r3
    cmp r0, #0
    movne r0, #2
    moveq r0, #0
    add r1, r1, r2
    add r0, r0, r1
    cmp r0, r10
    bgt _L02f8e4a8
    cmp r7, #0
    moveq r0, #0
    streq r8, [sp, #0x30]
    streqh r0, [r8], #2
    ldr r0, [sp, #0x30]
    ldrh r2, [r4, #2]
    ldrh r1, [r4, #0xe]
    mov r2, r2, lsl #8
    mov r1, r1, lsr #1
    ldrh r0, [r0]
    and r2, r2, #0xf00
    and r1, r1, #0xff
    orr r1, r2, r1
    mov r1, r1, lsl #0x10
    orr r1, r0, r1, lsr #16
    ldr r0, [sp, #0x30]
    addeq r6, r6, #2
    strh r1, [r0]
    ldr r0, [r4, #0x14]
    ldrh r2, [r4, #0xe]
    mov r1, r8
    subeq r10, r10, #2
    bl func_037c7460
    ldrh r1, [r4, #0xe]
    ldr r0, [sp, #4]
    add r6, r6, r1
    cmp r0, #1
    bic r0, r1, #1
    add r8, r8, r0
    sub r10, r10, r1
    bne _L02f8e3e4
    ldrh r0, [r4, #0x10]
    tst r0, #1
    moveq r2, r0, asr #1
    beq _L02f8e3d0
    ldr r0, [sp, #0x3c]
    ldrh r1, [r4, #2]
    ldrh r0, [r0, #0x88]
    mov r1, r1, lsl #0x1d
    add r0, sb, r0, lsl #4
    add r0, r0, r1, lsr #28
    add r0, r0, #0x100
    ldrh r2, [r0, #0xf8]
    add r1, r2, #1
    strh r1, [r0, #0xf8]
    mov r0, r2, lsl #1
    strh r0, [r4, #0x10]
_L02f8e3d0:
    ldr r0, [sp, #0x40]
    add r6, r6, #2
    and r0, r2, r0
    strh r0, [r8], #2
    sub r10, r10, #2
_L02f8e3e4:
    ldr r0, [sp]
    cmp r0, #1
    bne _L02f8e414
    ldr r0, [sp, #0x30]
    add r6, r6, #2
    ldrh r0, [r0]
    sub r10, r10, #2
    orr r1, r0, #0x1000
    ldr r0, [sp, #0x30]
    strh r1, [r0]
    ldrh r0, [r4, #6]
    strh r0, [r8], #2
_L02f8e414:
    ldr r0, [sp, #0x1c]
    cmp r7, #1
    ldrh r0, [r0, #2]
    moveq r7, #0
    cmp r0, r5
    ldreq r1, [sp, #0x28]
    ldreq r0, [sp, #0x1c]
    streqh r1, [r0, #2]
    ldrh r1, [r4]
    ldr r0, [sp, #0x24]
    strh r1, [r0]
    ldr r0, [sp, #0x34]
    strh r0, [r4]
    ldr r0, [sp, #0x20]
    ldrh r1, [r0, #2]
    ldr r0, [sp, #0x44]
    cmp r1, r0
    ldreq r0, [sp, #0x20]
    movne r1, r1, lsl #5
    streqh r5, [r0]
    ldrne r0, [sp, #0x18]
    strneh r5, [r0, r1]
    ldr r0, [sp, #8]
    mov r1, #1
    mvn r1, r1, lsl r0
    ldr r0, [sp, #0xc]
    and r0, r0, r1
    str r0, [sp, #0xc]
    ldr r0, [sp, #0x20]
    strh r5, [r0, #2]
    ldr r0, [sp, #0x2c]
    ldr r5, [sp, #0x28]
    strh r0, [r4, #0xa]
    ldr r0, [sp, #0x48]
    ldrh r0, [r0, #0xc8]
    cmp r0, #1
    beq _L02f8e514
_L02f8e4a8:
    ldr r0, [sp, #0x4c]
    str r5, [sp, #0x28]
    cmp r5, r0
    ldrne r0, [sp, #0x18]
    addne r0, r0, r5, lsl #5
    strne r0, [sp, #0x24]
    ldreq r0, [sp, #0x1c]
    streq r0, [sp, #0x24]
    ldr r0, [sp, #0x50]
    cmp r5, r0
    ldrne r0, [sp, #0x18]
    movne r1, r5, lsl #5
    ldrneh r0, [r0, r1]
    ldreq r0, [sp, #0x1c]
    ldreqh r0, [r0]
    mov r0, r0, lsl #0x10
    mov r5, r0, lsr #0x10
_L02f8e4ec:
    ldr r0, [sp, #0x54]
    cmp r5, r0
    beq _L02f8e500
    cmp r10, #2
    bgt _L02f8e234
_L02f8e500:
    add r11, r11, #1
_L02f8e504:
    cmp r11, #4
    bhs _L02f8e514
    cmp r10, #2
    bgt _L02f8e1bc
_L02f8e514:
    add r0, sb, #0x31c
    add r0, r0, #0x400
    bl func_037c57e8
    mov r7, #0
_L02f8e524:
    cmp r7, #1
    beq _L02f8e558
    ldr r0, [sb, #0x1c]
    mov r1, r6, lsl #0x10
    cmp r0, #1
    ldreqh r0, [sp, #0x58]
    mov r1, r1, lsr #0x10
    orreq r0, r0, #0x8000
    streqh r0, [sp, #0x58]
    ldrh r2, [sp, #0x58]
    ldr r3, [sb, #0x7c]
    add r0, sp, #0x5c
    bl ARM7i_Request101_02F8A250
_L02f8e558:
    add sp, sp, #0x25c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fce79c /* literal loaded at 0x02f8e0b4 */
    dcd 0x0000ffff /* literal loaded at 0x02f8e1ec */
}
#endif

#if ARM7I_FUNCTION == 0x02f8e56c
#pragma thumb off
extern void ARM7I_02F8F8DC(void);
extern void ARM7i_Request102_02F8A2B4(void);
extern void func_037c5794(void);
extern void func_037c57e8(void);
extern void func_037c6ec0(void);
extern void func_037c6ed4(void);
extern void func_037c7460(void);
extern void func_037cd904(void);
extern void func_037dd5cc(void);
extern void func_037dd618(void);
/* rom: 0x02f8e56c; 2508 bytes; arm. */
asm void ARM7I_02F8E56C(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x2cc
    ldr r7, [pc, #0x9ac]
    str r0, [sp, #0x18]
    ldr r8, [r7, #0x550]
    bl func_037c6ec0
    add r1, r8, #0x100
    ldrh r1, [r1, #0x82]
    ldrh r5, [r8, #0x86]
    str r1, [sp, #0x74]
    bl func_037c6ed4
    mov r1, #0
    strh r1, [sp, #0xc8]
    ldrh r0, [r8, #0x88]
    cmp r0, #1
    ldreq r0, [pc, #0x97c]
    streq r0, [sp, #0x18]
    streqh r1, [r8, #0x88]
    ldrh r0, [r8, #0x9e]
    cmp r0, #0
    bne _L02f8ee74
    ldr sb, [r7, #0x550]
    ldrh r0, [r8, #0x3a]
    ldrh r10, [sb, #0x38]
    str r0, [sp, #0x24]
    add r0, r10, #0x1f
    bic r1, r0, #0x1f
    ldrh r2, [sb, #0x80]
    add r0, sp, #0xc8
    cmp r2, r1
    ldr r11, [sb, #0x7c]
    str r0, [sp, #0x70]
    movlt r7, #1
    blt _L02f8ea9c
    add r0, sb, #0x100
    ldrh r0, [r0, #0x88]
    cmp r0, #0x10
    movhs r7, #1
    bhs _L02f8ea9c
    ldrh r0, [sb]
    cmp r0, #9
    moveq r0, #1
    streq r0, [sp, #0x44]
    beq _L02f8e634
    cmp r0, #0xa
    moveq r0, #0
    streq r0, [sp, #0x44]
    beq _L02f8e634
    mov r7, #1
    b _L02f8ea9c
_L02f8e634:
    ldr r0, [sp, #0x70]
    mov r6, #0
    cmp r10, #0
    mov r4, r6
    str r6, [sp, #0x48]
    strh r6, [r0]
    movlt r7, #1
    blt _L02f8ea9c
    ldr r0, [sp, #0x44]
    str r5, [sp, #0x50]
    cmp r0, #0
    mov r0, #1
    str r0, [sp, #0x4c]
    beq _L02f8e688
    add r0, sb, #0x700
    ldrh r0, [r0, #0xc6]
    cmp r0, #0
    ldrne r0, [sp, #0x74]
    strne r6, [sp, #0x4c]
    strne r0, [sp, #0x50]
    b _L02f8e68c
_L02f8e688:
    str r6, [sp, #0x4c]
_L02f8e68c:
    ldr r0, [sp, #0x18]
    mov r7, #1
    and r5, r5, r0
    mov r0, #0
    str r0, [sp, #0x40]
    add r0, sb, #0x31c
    add r0, r0, #0x400
    bl func_037c5794
    ldr r0, [sb, #0x734]
    cmp r0, #1
    bne _L02f8e6c8
    add r0, sb, #0x31c
    add r0, r0, #0x400
    bl func_037c57e8
    b _L02f8ea9c
_L02f8e6c8:
    mvn r0, r5
    str r0, [sp, #0x2c]
    add r0, sb, #0x2f8
    str r0, [sp, #0x54]
    ldr r0, [sp, #0x40]
    str r7, [sb, #0x734]
    b _L02f8ea70
_L02f8e6e4:
    ldr r0, [sp, #0x58]
    mov r2, r0, lsl #2
    add r0, sb, #0x30c
    add r1, r0, #0x400
    ldr r0, [sp, #0x58]
    ldrh r5, [r1, r2]
    add r0, r1, r0, lsl #2
    str r0, [sp, #0x5c]
    add r0, sb, #0x2fc
    add r1, r0, #0x400
    ldr r0, [sp, #0x58]
    add r0, r1, r0, lsl #2
    str r0, [sp, #0x60]
    ldr r0, [sp, #0x5c]
    str r0, [sp, #0x64]
    ldr r0, [pc, #0x804]
    str r0, [sp, #0x68]
    str r0, [sp, #0x78]
    str r0, [sp, #0x8c]
    add r0, sb, #0x100
    str r0, [sp, #0x90]
    ldr r0, [sp, #0x68]
    sub r0, r0, #0x8000
    str r0, [sp, #0x94]
    ldr r0, [sp, #0x68]
    str r0, [sp, #0x98]
    add r0, sb, #0x700
    str r0, [sp, #0x9c]
    ldr r0, [sp, #0x68]
    str r0, [sp, #0xa0]
    str r0, [sp, #0xa4]
    str r0, [sp, #0xa8]
    b _L02f8ea54
_L02f8e768:
    ldr r0, [sp, #0x54]
    ldr r2, [sp, #0x40]
    add r4, r0, r5, lsl #5
    ldrh r0, [r4, #2]
    mov r1, #1
    str r0, [sp, #0x28]
    tst r2, r1, lsl r0
    bne _L02f8ea10
    ldr r0, [sp, #0x4c]
    cmp r0, #0
    ldr r0, [sp, #0x28]
    orr r0, r2, r1, lsl r0
    str r0, [sp, #0x40]
    ldrh r0, [r4, #6]
    ldr r1, [sp, #0x50]
    and r1, r0, r1
    str r1, [sp, #0x6c]
    beq _L02f8e7c0
    mov r2, r1
    ldr r1, [sp, #0x2c]
    tst r2, r1
    bne _L02f8ea10
_L02f8e7c0:
    ldr r1, [sp, #0x28]
    mov r2, #2
    tst r1, #8
    movne r1, #1
    strne r1, [sp, #0x20]
    moveq r1, #0
    streq r1, [sp, #0x20]
    ldr r1, [sp, #0x44]
    mov r3, #0
    cmp r1, #0
    orrne r1, r0, #1
    ldrne r0, [sp, #0x8c]
    cmpne r1, r0
    movne r0, #1
    strne r0, [sp, #0x1c]
    moveq r0, #0
    streq r0, [sp, #0x1c]
    ldrh r0, [r4, #0xe]
    and r1, r0, #1
    cmp r1, #1
    addeq r0, r0, #1
    streqh r0, [r4, #0xe]
    ldr r0, [sp, #0x20]
    ldrh r1, [r4, #0xe]
    cmp r0, #0
    moveq r2, #0
    cmp r7, #0
    moveq r3, #2
    ldr r0, [sp, #0x1c]
    add r1, r1, r3
    cmp r0, #0
    movne r0, #2
    moveq r0, #0
    add r1, r1, r2
    add r0, r0, r1
    cmp r0, r10
    bgt _L02f8ea10
    cmp r7, #0
    moveq r0, #0
    streq r11, [sp, #0x70]
    streqh r0, [r11], #2
    ldreq r0, [sp, #0x48]
    ldrh r2, [r4, #2]
    addeq r0, r0, #2
    streq r0, [sp, #0x48]
    ldr r0, [sp, #0x70]
    ldrh r1, [r4, #0xe]
    mov r2, r2, lsl #8
    mov r1, r1, lsr #1
    ldrh r0, [r0]
    and r2, r2, #0xf00
    and r1, r1, #0xff
    orr r1, r2, r1
    mov r1, r1, lsl #0x10
    orr r1, r0, r1, lsr #16
    ldr r0, [sp, #0x70]
    subeq r10, r10, #2
    strh r1, [r0]
    ldr r0, [r4, #0x14]
    ldrh r2, [r4, #0xe]
    mov r1, r11
    bl func_037c7460
    ldr r0, [sp, #0x20]
    ldrh r1, [r4, #0xe]
    cmp r0, #1
    bic r0, r1, #1
    add r11, r11, r0
    ldr r0, [sp, #0x48]
    sub r10, r10, r1
    add r0, r0, r1
    str r0, [sp, #0x48]
    bne _L02f8e93c
    ldrh r0, [r4, #0x10]
    tst r0, #1
    moveq r2, r0, asr #1
    beq _L02f8e920
    ldr r0, [sp, #0x90]
    ldrh r1, [r4, #2]
    ldrh r0, [r0, #0x88]
    mov r1, r1, lsl #0x1d
    add r0, sb, r0, lsl #4
    add r0, r0, r1, lsr #28
    add r0, r0, #0x100
    ldrh r2, [r0, #0xf8]
    add r1, r2, #1
    strh r1, [r0, #0xf8]
    mov r0, r2, lsl #1
    strh r0, [r4, #0x10]
_L02f8e920:
    ldr r0, [sp, #0x94]
    sub r10, r10, #2
    and r0, r2, r0
    strh r0, [r11], #2
    ldr r0, [sp, #0x48]
    add r0, r0, #2
    str r0, [sp, #0x48]
_L02f8e93c:
    ldr r0, [sp, #0x1c]
    cmp r0, #1
    bne _L02f8e974
    ldr r0, [sp, #0x70]
    sub r10, r10, #2
    ldrh r1, [r0]
    ldr r0, [sp, #0x48]
    orr r1, r1, #0x1000
    add r0, r0, #2
    str r0, [sp, #0x48]
    ldr r0, [sp, #0x70]
    strh r1, [r0]
    ldrh r0, [r4, #6]
    strh r0, [r11], #2
_L02f8e974:
    ldr r0, [sp, #0x5c]
    cmp r7, #1
    ldrh r0, [r0, #2]
    moveq r7, #0
    cmp r0, r5
    ldreq r1, [sp, #0x68]
    ldreq r0, [sp, #0x5c]
    streqh r1, [r0, #2]
    ldrh r1, [r4]
    ldr r0, [sp, #0x64]
    strh r1, [r0]
    ldr r0, [sp, #0x78]
    strh r0, [r4]
    ldr r0, [sp, #0x60]
    ldrh r1, [r0, #2]
    ldr r0, [sp, #0x98]
    cmp r1, r0
    ldreq r0, [sp, #0x60]
    movne r1, r1, lsl #5
    streqh r5, [r0]
    ldrne r0, [sp, #0x54]
    strneh r5, [r0, r1]
    ldr r0, [sp, #0x28]
    mov r1, #1
    mvn r1, r1, lsl r0
    ldr r0, [sp, #0x40]
    and r0, r0, r1
    str r0, [sp, #0x40]
    ldr r0, [sp, #0x60]
    strh r5, [r0, #2]
    ldr r0, [sp, #0x6c]
    ldr r5, [sp, #0x68]
    strh r0, [r4, #0xa]
    ldrh r0, [r4, #4]
    orr r6, r6, r0
    ldr r0, [sp, #0x9c]
    ldrh r0, [r0, #0xc8]
    cmp r0, #1
    beq _L02f8ea88
_L02f8ea10:
    ldr r0, [sp, #0xa0]
    str r5, [sp, #0x68]
    cmp r5, r0
    ldrne r0, [sp, #0x54]
    addne r0, r0, r5, lsl #5
    strne r0, [sp, #0x64]
    ldreq r0, [sp, #0x5c]
    streq r0, [sp, #0x64]
    ldr r0, [sp, #0xa4]
    cmp r5, r0
    ldrne r0, [sp, #0x54]
    movne r1, r5, lsl #5
    ldrneh r0, [r0, r1]
    ldreq r0, [sp, #0x5c]
    ldreqh r0, [r0]
    mov r0, r0, lsl #0x10
    mov r5, r0, lsr #0x10
_L02f8ea54:
    ldr r0, [sp, #0xa8]
    cmp r5, r0
    beq _L02f8ea68
    cmp r10, #2
    bgt _L02f8e768
_L02f8ea68:
    ldr r0, [sp, #0x58]
    add r0, r0, #1
_L02f8ea70:
    str r0, [sp, #0x58]
    ldr r0, [sp, #0x58]
    cmp r0, #4
    bhs _L02f8ea88
    cmp r10, #2
    bgt _L02f8e6e4
_L02f8ea88:
    add r0, sb, #0x31c
    add r0, r0, #0x400
    ldr r4, [sp, #0x48]
    bl func_037c57e8
    mov r7, #0
_L02f8ea9c:
    cmp r7, #1
    moveq r0, #0
    streqh r0, [r8, #0x62]
    ldr r5, [pc, #0x478]
    streqh r0, [r8, #0x64]
    beq _L02f8ef1c
    add r0, r8, #0x700
    ldrh r0, [r0, #0xc6]
    cmp r0, #1
    ldr r0, [sp, #0x24]
    ldrne r6, [sp, #0x18]
    add r7, r0, #2
    ldr r0, [sp, #0x74]
    and r6, r6, r0
    mov r0, r6
    bl func_037cd904
    ldr r1, [sp, #0x24]
    add r1, r1, #0xc
    mul r0, r1, r0
    add r0, r0, #0x29
    ldrh r1, [r8, #0x72]
    bic r0, r0, #0x1f
    cmp r1, r0
    bge _L02f8ee34
    ldr sb, [r5, #0x550]
    ldrh r0, [sb]
    add r7, sb, #0x2f8
    cmp r0, #9
    moveq r4, #1
    beq _L02f8eb20
    cmp r0, #0xa
    bne _L02f8ee24
    mov r4, #0
_L02f8eb20:
    add r0, sb, #0x31c
    add r0, r0, #0x400
    bl func_037c5794
    ldr r0, [sb, #0x734]
    cmp r0, #0
    bne _L02f8eb44
    add r0, sb, #0x31c
    add r0, r0, #0x400
    b _L02f8ee20
_L02f8eb44:
    cmp r4, #0
    moveq r0, #1
    streq r0, [sp, #0x3c]
    beq _L02f8eb68
    bl func_037c6ec0
    add r1, sb, #0x100
    ldrh r1, [r1, #0x82]
    str r1, [sp, #0x3c]
    bl func_037c6ed4
_L02f8eb68:
    mov r0, r6, lsl #0x10
    mvn r0, r0, lsr #16
    str r0, [sp, #0x30]
    mov r10, #0
_L02f8eb78:
    ldr r0, [pc, #0x3ac]
    add r11, sb, #0x600
    str r0, [sp, #0x38]
    add r0, sb, #0x2fc
    add r1, r0, #0x400
    mov r0, r10, lsl #2
    ldrh r5, [r1, r0]
    ldr r0, [sp, #0x38]
    add r6, r1, r10, lsl #2
    str r0, [sp, #0x34]
    ldr r0, [sp, #0x38]
    str r0, [sp, #0x7c]
    str r0, [sp, #0x80]
    ldr r0, [sp, #0x3c]
    mov r0, r0, lsl #0x10
    str r0, [sp, #0xac]
    ldr r0, [sp, #0x38]
    str r0, [sp, #0x84]
    str r0, [sp, #0x88]
    str r0, [sp, #0xb0]
    str r0, [sp, #0xb4]
    add r0, sb, #0x100
    str r0, [sp, #0xb8]
    ldr r0, [sp, #0x38]
    str r0, [sp, #0xbc]
    str r0, [sp, #0xc0]
    str r0, [sp, #0xc4]
    b _L02f8edb0
_L02f8ebe8:
    add r4, r7, r5, lsl #5
    ldrh r1, [r4, #0xa]
    ldr r0, [sp, #0x30]
    ldrh r2, [r4, #8]
    and r0, r1, r0
    mov r0, r0, lsl #0x10
    orr r0, r2, r0, lsr #16
    strh r0, [r4, #8]
    ldrh r0, [r4, #8]
    ldrh r1, [r4, #6]
    mvn r0, r0
    mov r0, r0, lsl #0x10
    and r0, r1, r0, lsr #16
    strh r0, [r4, #6]
    ldrh r1, [r4, #6]
    ldr r0, [sp, #0xac]
    and r0, r1, r0, lsr #16
    strh r0, [r4, #6]
    mov r0, #0
    strh r0, [r4, #0xa]
    ldrh r0, [r4, #6]
    cmp r0, #0
    beq _L02f8ecc4
    ldrh r0, [r4, #2]
    tst r0, #8
    bne _L02f8ec5c
    ldrh r0, [r4, #0x12]
    cmp r0, #0
    beq _L02f8ecc4
_L02f8ec5c:
    ldrh r0, [r4, #0x12]
    cmp r0, #0
    subne r0, r0, #1
    strneh r0, [r4, #0x12]
    ldrh r1, [r4]
    ldr r0, [sp, #0xb0]
    cmp r1, r0
    ldreq r0, [sp, #0x7c]
    streqh r0, [r6, #2]
    ldr r1, [sp, #0x38]
    ldr r0, [sp, #0xb4]
    cmp r1, r0
    ldrh r0, [r4]
    strh r0, [r6]
    ldr r0, [sp, #0x80]
    strh r0, [r4]
    moveq r0, r5, lsl #0x10
    moveq r0, r0, lsr #0x10
    streq r0, [sp, #0x34]
    ldrne r0, [sp, #0x38]
    movne r0, r0, lsl #5
    strneh r5, [r7, r0]
    mov r0, r5, lsl #0x10
    mov r0, r0, lsr #0x10
    str r0, [sp, #0x38]
    b _L02f8edac
_L02f8ecc4:
    bl func_037dd618
    mov r1, #0x81
    strh r1, [r0]
    ldrh r1, [r4, #6]
    ldr r3, [sp, #0xb8]
    cmp r1, #0
    moveq r1, #0
    movne r1, #0xf
    strh r1, [r0, #2]
    mov r1, #0x14
    strh r1, [r0, #8]
    ldrh r1, [r4, #2]
    strh r1, [r0, #0xa]
    ldrh r1, [r4, #4]
    strh r1, [r0, #0xc]
    ldrh r1, [r4, #6]
    strh r1, [r0, #0xe]
    ldrh r1, [r4, #8]
    strh r1, [r0, #0x10]
    ldrh r1, [r4, #0xe]
    strh r1, [r0, #0x18]
    ldr r1, [r4, #0x14]
    str r1, [r0, #0x14]
    ldr r1, [r4, #0x18]
    str r1, [r0, #0x1c]
    ldr r1, [r4, #0x1c]
    str r1, [r0, #0x20]
    ldrh r1, [r4, #0x10]
    strh r1, [r0, #0x1a]
    ldrh r3, [r3, #0x88]
    ldrh r1, [sb, #0x30]
    cmp r3, #0
    ldrh r2, [sb, #0x32]
    moveq r3, r1
    movne r3, r2
    strh r3, [r0, #0x24]
    ldr r3, [sp, #0xb8]
    ldrh r3, [r3, #0x88]
    cmp r3, #0
    movne r2, r1
    strh r2, [r0, #0x26]
    bl func_037dd5cc
    ldrh r1, [r4]
    ldr r0, [sp, #0xbc]
    cmp r1, r0
    ldreq r0, [sp, #0x84]
    streqh r0, [r6, #2]
    ldrh r0, [r4]
    strh r0, [r6]
    ldr r0, [sp, #0x88]
    strh r0, [r4]
    ldrh r1, [r11, #0xfa]
    ldr r0, [sp, #0xc0]
    cmp r1, r0
    streqh r5, [r11, #0xf8]
    movne r0, r1, lsl #5
    strneh r5, [r7, r0]
    strh r5, [r11, #0xfa]
_L02f8edac:
    ldrh r5, [r6]
_L02f8edb0:
    ldr r0, [sp, #0xc4]
    cmp r5, r0
    bne _L02f8ebe8
    ldr r3, [pc, #0x168]
    ldr r0, [sp, #0x38]
    mov r1, #0
    cmp r0, r3
    beq _L02f8ee08
    add r0, sb, r10, lsl #2
    add r2, r0, #0x700
    ldr r0, [sp, #0x38]
    ldrh r4, [r2, #0xc]
    mov r0, r0, lsl #5
    strh r4, [r7, r0]
    ldrh r0, [r2, #0xe]
    cmp r0, r3
    ldreq r0, [sp, #0x38]
    streqh r0, [r2, #0xe]
    add r0, sb, r10, lsl #2
    add r2, r0, #0x700
    ldr r0, [sp, #0x34]
    strh r0, [r2, #0xc]
_L02f8ee08:
    add r10, r10, #1
    cmp r10, #4
    blt _L02f8eb78
    add r0, sb, #0x31c
    str r1, [sb, #0x734]
    add r0, r0, #0x400
_L02f8ee20:
    bl func_037c57e8
_L02f8ee24:
    mov r0, #0
    strh r0, [r8, #0x62]
    strh r0, [r8, #0x64]
    b _L02f8ef1c
_L02f8ee34:
    ldrsh r0, [r8, #0x62]
    cmp r0, #1
    ldrnesh r0, [r8, #0x64]
    cmpne r0, #1
    movne r5, #0
    bne _L02f8eeb8
    ldrh r3, [r8, #0x40]
    mov r0, r4
    mov r1, r7
    mov r2, r6
    bl ARM7I_02F8F8DC
    ldrh r1, [sp, #0xc8]
    mov r5, r0
    orr r0, r1, #0x8000
    strh r0, [sp, #0xc8]
    b _L02f8eeb8
_L02f8ee74:
    mov r5, #0
    strh r5, [r8, #0x9e]
    ldr r7, [pc, #0xac]
    ldrh r1, [sp, #0xc8]
    sub r0, r7, #0xd7
    and r0, r1, r0
    strh r0, [sp, #0xc8]
    ldr r6, [sp, #0x74]
    mov r4, r5
    bl func_037c6ec0
    ldrsh r1, [r8, #0x62]
    add r1, r1, #1
    strh r1, [r8, #0x62]
    ldrsh r1, [r8, #0x64]
    add r1, r1, #1
    strh r1, [r8, #0x64]
    bl func_037c6ed4
_L02f8eeb8:
    mov r0, r6, lsl #0x10
    mov r0, r0, lsr #0x10
    str r0, [sp]
    ldr r0, [pc, #0x68]
    str r5, [sp, #4]
    ldrh r1, [r0]
    mov r0, r4, lsl #0x10
    str r1, [sp, #8]
    mov r0, r0, lsr #0x10
    str r0, [sp, #0xc]
    ldrh r0, [sp, #0xc8]
    mov r3, r7, lsl #0x10
    str r0, [sp, #0x10]
    ldr r2, [r8, #0x7c]
    mov r1, #0
    str r2, [sp, #0x14]
    add r0, sp, #0xcc
    mov r2, r1
    mov r3, r3, lsr #0x10
    bl ARM7i_Request102_02F8A2B4
    strh r6, [r8, #0x68]
    ldrh r0, [sp, #0xc8]
    strh r0, [r8, #0x6a]
    strh r7, [r8, #0x6c]
    strh r4, [r8, #0x6e]
_L02f8ef1c:
    add sp, sp, #0x2cc
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fce79c /* literal loaded at 0x02f8e574, 0x02f8eaa8 */
    dcd 0x0000ffff /* literal loaded at 0x02f8e5a8, 0x02f8e720, 0x02f8eb78, 0x02f8edbc */
    dcd 0x000080d6 /* literal loaded at 0x02f8ee7c */
    dcd 0x048080f8 /* literal loaded at 0x02f8eec4 */
}
#endif

#if ARM7I_FUNCTION == 0x02f8f4c4
#pragma thumb off
extern void func_037c5794(void);
extern void func_037c57e8(void);
extern void func_037dd5cc(void);
extern void func_037dd618(void);
/* rom: 0x02f8f4c4; 516 bytes; arm. */
asm void ARM7I_02F8F4C4(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x18
    ldr r1, [pc, #0x1ec]
    mvn r2, r0
    ldr sb, [r1, #0x550]
    add r0, sb, #0x100
    ldrh r1, [r0, #0x82]
    add r0, sb, #0x31c
    and r1, r2, r1
    add r0, r0, #0x400
    add r5, sb, #0x2f8
    str r1, [sp, #8]
    bl func_037c5794
    add r0, sb, #0x30c
    add r11, r0, #0x400
    mov r0, #0
    str r0, [sp, #0xc]
_L02f8f508:
    ldr r0, [sp, #8]
    mov r6, #0
    mov r0, r0, lsl #0x10
    str r0, [sp, #0x10]
    add r0, sb, #0x100
    str r0, [sp, #0x14]
    add r4, sb, #0x600
_L02f8f524:
    mov r0, r6, lsl #2
    ldrh r10, [r11, r0]
    ldr r0, [pc, #0x190]
    add r7, r11, r6, lsl #2
    str r7, [sp, #4]
    str r0, [sp]
    b _L02f8f67c
_L02f8f540:
    add r8, r5, r10, lsl #5
    ldrh r1, [r8, #6]
    ldr r0, [sp, #0x10]
    and r0, r1, r0, lsr #16
    strh r0, [r8, #6]
    ldrh r1, [r8, #0xa]
    ldr r0, [sp, #0x10]
    and r0, r1, r0, lsr #16
    strh r0, [r8, #0xa]
    ldrh r0, [r8, #6]
    cmp r0, #0
    bne _L02f8f650
    bl func_037dd618
    mov r1, #0x81
    strh r1, [r0]
    mov r1, #0
    strh r1, [r0, #2]
    mov r1, #0x14
    strh r1, [r0, #8]
    ldrh r1, [r8, #2]
    ldr r3, [sp, #0x14]
    strh r1, [r0, #0xa]
    ldrh r1, [r8, #4]
    strh r1, [r0, #0xc]
    ldrh r1, [r8, #6]
    strh r1, [r0, #0xe]
    ldrh r1, [r8, #8]
    strh r1, [r0, #0x10]
    ldrh r1, [r8, #0xe]
    strh r1, [r0, #0x18]
    ldr r1, [r8, #0x14]
    str r1, [r0, #0x14]
    ldr r1, [r8, #0x18]
    str r1, [r0, #0x1c]
    ldr r1, [r8, #0x1c]
    str r1, [r0, #0x20]
    ldrh r1, [r8, #0x10]
    strh r1, [r0, #0x1a]
    ldrh r3, [r3, #0x88]
    ldrh r1, [sb, #0x30]
    cmp r3, #0
    ldrh r2, [sb, #0x32]
    moveq r3, r1
    movne r3, r2
    strh r3, [r0, #0x24]
    ldr r3, [sp, #0x14]
    ldrh r3, [r3, #0x88]
    cmp r3, #0
    movne r2, r1
    strh r2, [r0, #0x26]
    bl func_037dd5cc
    ldrh r1, [r8]
    ldr r0, [pc, #0xac]
    cmp r1, r0
    ldreq r0, [sp]
    streqh r0, [r7, #2]
    ldrh r1, [r8]
    ldr r0, [sp, #4]
    strh r1, [r0]
    ldr r0, [pc, #0x90]
    strh r0, [r8]
    ldrh r1, [r4, #0xfa]
    cmp r1, r0
    streqh r10, [r4, #0xf8]
    movne r0, r1, lsl #5
    strneh r10, [r5, r0]
    strh r10, [r4, #0xfa]
    ldr r10, [sp]
_L02f8f650:
    ldr r0, [pc, #0x6c]
    str r10, [sp]
    cmp r10, r0
    addne r0, r5, r10, lsl #5
    strne r0, [sp, #4]
    ldr r0, [pc, #0x58]
    streq r7, [sp, #4]
    cmp r10, r0
    movne r0, r10, lsl #5
    ldrneh r10, [r5, r0]
    ldreqh r10, [r7]
_L02f8f67c:
    ldr r0, [pc, #0x40]
    cmp r10, r0
    bne _L02f8f540
    add r6, r6, #1
    cmp r6, #4
    blt _L02f8f524
    ldr r0, [sp, #0xc]
    add r0, r0, #1
    str r0, [sp, #0xc]
    cmp r0, #2
    blt _L02f8f508
    add r0, sb, #0x31c
    add r0, r0, #0x400
    bl func_037c57e8
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fce79c /* literal loaded at 0x02f8f4cc */
    dcd 0x0000ffff /* literal loaded at 0x02f8f52c, 0x02f8f610, 0x02f8f62c, 0x02f8f650, 0x02f8f664, 0x02f8f67c */
}
#endif

#if ARM7I_FUNCTION == 0x02f8f6c8
#pragma thumb off
extern void func_037dd5cc(void);
extern void func_037dd618(void);
/* rom: 0x02f8f6c8; 532 bytes; arm. */
asm void ARM7I_02F8F6C8(void)
{
    stmfd sp!, {r0, r1, r2, r3}
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x10
    ldr r4, [pc, #0x1f8]
    ldrh r6, [sp, #0x48]
    ldr r1, [sp, #0x4c]
    ldr r5, [r4, #0x550]
    str r1, [sp, #0x4c]
    mov r10, r0
    str r2, [sp]
    str r3, [sp, #4]
    cmp r6, #0
    beq _L02f8f8c4
    cmp r6, #0x204
    bhi _L02f8f8c4
    add r4, r5, #0x100
    ldrh r0, [r4, #0x88]
    cmp r10, r0
    beq _L02f8f8c4
    cmp r10, #0x10
    bhs _L02f8f8c4
    tst r6, #1
    bne _L02f8f8c4
    add r0, r5, #0x1f8
    add sb, r0, r10, lsl #4
    mov r0, #1
    str r0, [sp, #0xc]
    b _L02f8f8bc
_L02f8f738:
    ldr r0, [sp, #0xc]
    mov r11, #2
    cmp r0, #1
    addeq r1, sp, #0x3c
    ldrne r1, [sp]
    moveq r0, #0
    streq r0, [sp, #0xc]
    movne r0, r1
    addne r0, r0, #2
    ldrh r1, [r1]
    strne r0, [sp]
    mov r0, r1, lsl #0x18
    subne r6, r6, #2
    movs r7, r0, lsr #0x17
    moveq r7, #0x200
    tst r1, #0x1000
    movne r2, #1
    moveq r2, #0
    tst r1, #0x800
    movne r3, #1
    moveq r3, #0
    cmp r2, #0
    moveq r11, #0
    mov r0, #2
    cmp r3, #0
    moveq r0, #0
    add r0, r7, r0
    add r0, r0, r11
    ldr r8, [pc, #0x128]
    subs r6, r6, r0
    bmi _L02f8f8c4
    and r1, r1, #0xf00
    cmp r3, #1
    mov r1, r1, lsl #8
    ldr r3, [sp]
    mov r11, r1, lsr #0x10
    ldr r1, [sp]
    add r0, r3, r0
    str r1, [sp, #8]
    add r1, r1, r7
    str r0, [sp]
    bne _L02f8f81c
    mov r0, r11, lsl #0x1d
    mov r0, r0, lsr #0x1c
    ldrh r3, [sb, r0]
    ldrh r8, [r1], #2
    tst r3, #1
    movne r3, r8, lsl #1
    strneh r3, [sb, r0]
    bne _L02f8f81c
    mov r8, r8, lsl #1
    sub r3, r3, r8
    mov r3, r3, lsl #0x10
    mov r3, r3, lsr #0x10
    cmp r3, #0x100
    blo _L02f8f8bc
    strh r8, [sb, r0]
_L02f8f81c:
    cmp r2, #1
    bne _L02f8f838
    ldrh r2, [r1]
    ldrh r1, [r4, #0x88]
    mov r0, #1
    tst r2, r0, lsl r1
    beq _L02f8f8bc
_L02f8f838:
    cmp r7, #0
    ble _L02f8f8bc
    bl func_037dd618
    mov r1, #0x82
    strh r1, [r0]
    mov r1, #0
    strh r1, [r0, #2]
    mov r1, #0x15
    strh r1, [r0, #4]
    ldr r1, [sp, #0x4c]
    strh r11, [r0, #6]
    str r1, [r0, #8]
    ldr r1, [sp, #8]
    str r1, [r0, #0xc]
    strh r7, [r0, #0x10]
    strh r10, [r0, #0x12]
    ldr r1, [sp, #4]
    strh r1, [r0, #0x3e]
    ldrh r1, [r4, #0x88]
    strh r1, [r0, #0x20]
    strh r8, [r0, #0x1a]
    ldrh r1, [r4, #0x88]
    ldrh r2, [r5, #0x30]
    cmp r1, #0
    ldrh r3, [r5, #0x32]
    moveq r1, r2
    movne r1, r3
    strh r1, [r0, #0x40]
    ldrh r1, [r4, #0x88]
    cmp r1, #0
    movne r3, r2
    strh r3, [r0, #0x42]
    bl func_037dd5cc
_L02f8f8bc:
    cmp r6, #0
    bgt _L02f8f738
_L02f8f8c4:
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
    dcd 0x02fce79c /* literal loaded at 0x02f8f6d4 */
    dcd 0x0000ffff /* literal loaded at 0x02f8f7a8 */
}
#endif

#if ARM7I_FUNCTION == 0x02f8f8dc
#pragma thumb off
extern void func_037cd904(void);
/* rom: 0x02f8f8dc; 168 bytes; arm. */
asm void ARM7I_02F8F8DC(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r6, r1
    mov r5, r0
    tst r6, #0x8000
    ldrne r0, [pc, #0x84]
    mov r4, r3
    andne r6, r6, r0
    addeq r0, r6, #0x1c
    moveq r0, r0, lsl #2
    addeq r6, r0, #0x66
    mov r0, r2
    bl func_037cd904
    mul r2, r6, r0
    ldr r1, [pc, #0x64]
    add r0, r5, #0x22
    mov r3, r0, lsl #2
    ldrh r1, [r1]
    sub r0, r4, #2
    add r3, r3, #0x60
    add r2, r2, #0x388
    add r4, r3, r2
    subs r3, r0, r1
    bpl _L02f8f944
_L02f8f938:
    add r0, r3, #7
    adds r3, r0, #0x100
    bmi _L02f8f938
_L02f8f944:
    ldr r2, [pc, #0x34]
    rsb r1, r3, r3, lsl #7
    mov r0, r1, lsr #0x1f
    smull r1, r3, r2, r1
    add r3, r0, r3, asr #3
    mov r0, #0xa
    mul r0, r3, r0
    cmp r0, r4
    movlo r3, #0
    mov r0, r3, lsl #0x10
    mov r0, r0, lsr #0x10
    ldmia sp!, {r4, r5, r6, lr}
    bx lr
    dcd 0x00007fff /* literal loaded at 0x02f8f8ec */
    dcd 0x04000006 /* literal loaded at 0x02f8f910 */
    dcd 0x66666667 /* literal loaded at 0x02f8f944 */
}
#endif

#if ARM7I_FUNCTION == 0x02f90d0c
#pragma thumb off
extern void ARM7i_02F90940(void);
extern void ARM7i_02F909A4(void);
extern void ARM7i_02F90A38(void);
extern void ARM7i_02F90A8C(void);
extern void ARM7i_02F90BFC(void);
extern void ARM7i_02F93038(void);
extern void ARM7i_02F945D0(void);
extern void ARM7i_02FA1F6C(void);
extern void ARM7i_02FAB130(void);
extern void ARM7i_02FAD154(void);
extern void ARM7i_02FAD168(void);
extern void ARM7i_02FAD17C(void);
extern void ARM7i_0304179C(void);
extern void ARM7i_GetWord08_03041784(void);
extern void ARM7i_GetWord10_0304177C(void);
extern void ARM7i_Take_02F90B98(void);
extern void ARM7i_Transfer08To10(void);
extern void ARM7i_Transfer10To08(void);
extern void func_037c4e1c(void);
extern void func_037c5540(void);
extern void func_037c55cc(void);
extern void func_037c5794(void);
extern void func_037c57e8(void);
extern void func_037c6408(void);
extern void func_037c6ec0(void);
extern void func_037c6ed4(void);
extern void func_037c7548(void);
extern void func_037c75d4(void);
extern void func_037c7668(void);
extern void func_037c7798(void);
/* rom: 0x02f90d0c; 2116 bytes; arm. */
asm void ARM7I_02F90D0C(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x44
    ldr r0, [pc, #0x80c]
    mov r10, #0
    add r1, r0, #0xda0
    add r1, r1, #0x3000
    add r2, r0, #0x7c
    str r1, [sp, #0x10]
    add r1, r2, #0x3c00
    str r1, [sp, #0x18]
    add r1, r0, #0x1f4
    str r1, [sp, #0x1c]
    add r1, r0, #0x118
    add r1, r1, #0x3800
    str r1, [sp, #0x14]
    ldr r1, [pc, #0x7dc]
    add r11, r0, #0xd4
    add r1, r1, #0xd00
    str r1, [sp, #0x20]
    add r1, r0, #0x3000
    add r5, r0, #0x298
    add r6, r0, #0x2b0
    add r4, r0, #0x2000
    add r0, r0, #0x2300
    str r1, [sp, #0x24]
    str r0, [sp, #0x28]
_L02f90d74:
    ldr r0, [pc, #0x7b4]
    add r1, sp, #0x30
    mov r2, #1
    bl func_037c55cc
    ldr r0, [sp, #0x30]
    cmp r0, #0
    bne _L02f90d98
    bl func_037c4e1c
    b _L02f9151c
_L02f90d98:
    bl func_037c6ec0
    ldr r8, [sp, #0x30]
    str r0, [sp, #0xc]
    ldr r0, [r8]
    cmp r0, #4
    bhi _L02f914fc
    add r0, pc, r0, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    /* 5 halfword switch offsets from 0x02f90dc0, with original alignment. */
    dcd 0x02840008
    dcd 0x02c80314
    dcd 0x04b204b4
    ldr r0, [pc, #0x764]
    ldmib r8, {r7, sb}
    ldr r8, [r0, #0x2d0]
    ldr r0, [pc, #0x75c]
    bl func_037c5794
    cmp sb, #1
    bne _L02f90f7c
    ldr r1, [r4, #0x2d4]
    mov r0, r7
    str r7, [r1, #0x28]
    ldr r3, [r7, #0x1e0]
    ldr r2, [r4, #0x2d4]
    ldr r1, [pc, #0x73c]
    str r3, [r2, #0x38]
    ldr r3, [r7, #0x244]
    ldr r2, [r4, #0x2d4]
    str r3, [r2, #0x2c]
    bl ARM7i_02FAD168
    ldr r1, [pc, #0x728]
    mov r0, r7
    bl ARM7i_02FAD154
    ldr r1, [pc, #0x720]
    mov r0, r7
    bl ARM7i_02FAD17C
    mov r0, #1
    bl ARM7i_02F90A8C
    cmp r0, #1
    bne _L02f90e98
    ldr r0, [r4, #0x2d4]
    ldr r0, [r0, #0x28]
    bl ARM7i_02FAB130
    movs r7, r0
    ldreq r1, [r4, #0x2d4]
    moveq r0, #3
    streqh r0, [r1, #0x24]
    mov r0, #1
    bl ARM7i_02F90A38
    add r0, r5, #0x2000
    bl func_037c5794
    bl ARM7i_02F90940
    cmp r0, #0
    beq _L02f90e8c
    mov r1, #1
    cmp r7, #0
    strh r1, [r0]
    moveq r1, r10
    movne r1, #9
    strh r1, [r0, #2]
    bl ARM7i_02F909A4
_L02f90e8c:
    add r0, r5, #0x2000
    bl func_037c57e8
    b _L02f9103c
_L02f90e98:
    mov r0, #0x13
    bl ARM7i_02F90A8C
    cmp r0, #1
    bne _L02f90ef4
    mov r0, #0x17
    bl ARM7i_Take_02F90B98
    mov r7, r0
    bl ARM7i_02F90BFC
    mov r1, #0x13
    str r1, [r7, #4]
    ldr r1, [r4, #0x2d4]
    mov r8, r0
    ldr r0, [pc, #0x678]
    mov r2, #6
    add r1, r1, #0x40
    bl func_037c7798
    cmp r0, #0
    movne r0, #7
    strne r0, [r7, #8]
    streq r10, [r7, #8]
    cmp r8, #0
    bne _L02f9103c
    b _L02f9102c
_L02f90ef4:
    ldr r1, [r4, #0x2d4]
    ldr r0, [pc, #0x648]
    mov r2, #6
    add r1, r1, #0x40
    bl func_037c7798
    cmp r0, #0
    bne _L02f9103c
    ldr r2, [r8, #0xc]
    mov r1, #2
    mov r0, #0x16
    strh r1, [r2, #0x24]
    bl ARM7i_Take_02F90B98
    mov r7, r0
    bl ARM7i_02F90BFC
    cmp r0, #0
    bne _L02f90f44
    mov r1, r7
    add r0, r11, #0x2400
    mov r2, #1
    bl func_037c5540
_L02f90f44:
    mov r0, #3
    bl ARM7i_02F90A8C
    cmp r0, #1
    bne _L02f9103c
    add r0, r5, #0x2000
    bl func_037c5794
    bl ARM7i_02F90940
    cmp r0, #0
    beq _L02f90f78
    mov r1, #3
    strh r1, [r0]
    strh r10, [r0, #2]
    bl ARM7i_02F909A4
_L02f90f78:
    b _L02f90e8c
_L02f90f7c:
    mov r0, #1
    bl ARM7i_02F90A8C
    cmp r0, #1
    bne _L02f90fb8
    mov r0, #0x17
    bl ARM7i_Take_02F90B98
    mov r7, r0
    bl ARM7i_02F90BFC
    cmp r0, #0
    mov r0, #1
    str r0, [r7, #4]
    mov r0, #0xa
    str r0, [r7, #8]
    bne _L02f9103c
    b _L02f9102c
_L02f90fb8:
    mov r0, #3
    bl ARM7i_02F90A8C
    cmp r0, #1
    bne _L02f90ff4
    mov r0, #0x17
    bl ARM7i_Take_02F90B98
    mov r7, r0
    bl ARM7i_02F90BFC
    cmp r0, #0
    mov r0, #3
    str r0, [r7, #4]
    mov r0, #0xa
    str r0, [r7, #8]
    bne _L02f9103c
    b _L02f9102c
_L02f90ff4:
    mov r0, #0x13
    bl ARM7i_02F90A8C
    cmp r0, #1
    bne _L02f9103c
    mov r0, #0x17
    bl ARM7i_Take_02F90B98
    mov r7, r0
    bl ARM7i_02F90BFC
    cmp r0, #0
    mov r0, #0x13
    str r0, [r7, #4]
    mov r0, #0xa
    str r0, [r7, #8]
    bne _L02f9103c
_L02f9102c:
    mov r1, r7
    add r0, r11, #0x2400
    mov r2, #1
    bl func_037c5540
_L02f9103c:
    add r0, r6, #0x2000
    b _L02f91308
    ldr r0, [r8, #4]
    bl ARM7i_GetWord10_0304177C
    ldr r0, [r8, #4]
    bl ARM7i_GetWord08_03041784
    ldr r0, [sp, #0x20]
    ldrsb r0, [r0, #0xa0]
    cmp r0, #0
    ldrgt r0, [sp, #0x10]
    ldrgtsb r0, [r0]
    subgt r1, r0, #1
    ldrgt r0, [sp, #0x10]
    strgtb r1, [r0]
_L02f91074:
    ldr r0, [r4, #0x2d4]
    ldr r1, [r8, #4]
    ldr r0, [r0, #0x28]
    bl ARM7i_0304179C
    b _L02f914fc
    ldr r0, [r8, #4]
    bl ARM7i_GetWord10_0304177C
    mov r7, r0
    ldr r0, [r8, #4]
    bl ARM7i_GetWord08_03041784
    ldrb r1, [r7, #1]
    sub sb, r0, #2
    mov r1, r1, lsl #8
    ldrb r0, [r7]
    and r1, r1, #0xff00
    orr r0, r1, r0
    bl ARM7i_02F945D0
    movs r2, r0
    beq _L02f910d0
    add r0, r7, #2
    mov r1, sb
    mov lr, pc
    bx r2
_L02f910d0:
    b _L02f91074
    ldr r0, [r8, #4]
    str r0, [sp, #8]
    bl ARM7i_GetWord10_0304177C
    str r0, [sp]
    ldr r0, [sp, #8]
    bl ARM7i_GetWord08_03041784
    str r0, [sp, #4]
    ldr r0, [sp]
    bl ARM7i_02F93038
    mov r0, r0, lsl #0x10
    mov sb, r0, lsr #0x10
    ldr r0, [pc, #0x424]
    str r10, [sp, #0x2c]
    ldr r0, [r0, #0xc78]
    add r1, r0, #1
    ldr r0, [pc, #0x414]
    str r1, [r0, #0xc78]
    ldr r0, [pc, #0x414]
    ldr r0, [r0, #0x2d4]
    ldrh r0, [r0, #0x24]
    cmp r0, #1
    beq _L02f91270
    ldr r1, [sp, #4]
    ldr r0, [pc, #0x414]
    cmp r1, r0
    bhi _L02f91270
    cmp sb, #1
    bne _L02f911a8
    mov r0, #0x1c
    strh r0, [sp, #0x34]
    ldr r0, [sp, #8]
    mov r1, #2
    strh r10, [sp, #0x36]
    strh sb, [sp, #0x38]
    ldr r7, [r4, #0x2e8]
    bl ARM7i_Transfer10To08
    ldr r0, [sp, #8]
    bl ARM7i_GetWord10_0304177C
    ldrsb r1, [r0]
    ldr r0, [sp, #8]
    strh r1, [sp, #0x3a]
    mov r1, #2
    bl ARM7i_Transfer08To10
    ldr r0, [sp, #4]
    str r0, [sp, #0x3c]
    ldr r0, [sp, #8]
    bl ARM7i_GetWord10_0304177C
    str r0, [sp, #0x40]
    cmp r7, #0
    beq _L02f911a8
    add r0, sp, #0x34
    mov lr, pc
    bx r7
_L02f911a8:
    ldr r0, [sp, #0x14]
    mov r1, #0x120
    mla r0, sb, r1, r0
    add r1, sp, #0x2c
    mov r2, r10
    bl func_037c55cc
    cmp r0, #0
    bne _L02f911e0
    cmp sb, #1
    ldrne r0, [sp, #0x18]
    ldrne r0, [r0]
    addne r1, r0, #1
    ldrne r0, [sp, #0x18]
    strne r1, [r0]
_L02f911e0:
    ldr r1, [sp, #0x2c]
    cmp r1, #0
    beq _L02f91270
    ldr r2, [sp, #4]
    ldr r0, [sp]
    add r2, r2, #3
    bic r2, r2, #3
    bl func_037c7548
    add r0, r5, #0x2000
    bl func_037c5794
    bl ARM7i_02F90940
    movs r7, r0
    beq _L02f91268
    mov r0, #0xa
    strh r0, [r7]
    mov r0, #0xb
    strh r0, [r7, #2]
    ldr r0, [sp, #8]
    mov r1, #2
    strh sb, [r7, #4]
    bl ARM7i_Transfer10To08
    ldr r0, [sp, #8]
    bl ARM7i_GetWord10_0304177C
    ldrsb r1, [r0]
    ldr r0, [sp, #8]
    strh r1, [r7, #6]
    mov r1, #2
    bl ARM7i_Transfer08To10
    ldr r0, [sp, #4]
    str r0, [r7, #8]
    ldr r1, [sp, #0x2c]
    mov r0, r7
    str r1, [r7, #0xc]
    bl ARM7i_02F909A4
_L02f91268:
    add r0, r5, #0x2000
    bl func_037c57e8
_L02f91270:
    b _L02f91074
    ldr r1, [r8, #4]
    ldr r0, [r1]
    cmp r0, #7
    bne _L02f91310
    add r0, r6, #0x2000
    ldr r8, [r1, #4]
    bl func_037c5794
    mov r0, #8
    bl ARM7i_02F90A8C
    cmp r0, #0
    add r0, r6, #0x2000
    bne _L02f912a8
    b _L02f91308
_L02f912a8:
    bl func_037c57e8
    add r0, r5, #0x2000
    bl func_037c5794
    bl ARM7i_02F90940
    movs r7, r0
    beq _L02f91304
    ldrb sb, [r8, #0x15]
    ldrb r3, [r8, #0x16]
    ldrb r2, [r8, #0x17]
    add r3, sb, r3
    add r2, r2, r3
    mov r0, r8
    mov r1, r7
    add r2, r2, #0x18
    bl func_037c7668
    mov r0, #8
    strh r0, [r7]
    strh r10, [r7, #2]
    ldr r2, [r4, #0x2d4]
    mov r1, #4
    mov r0, r7
    strh r1, [r2, #0x24]
    bl ARM7i_02F909A4
_L02f91304:
    add r0, r5, #0x2000
_L02f91308:
    bl func_037c57e8
    b _L02f914fc
_L02f91310:
    cmp r0, #0
    bne _L02f914fc
    ldr r0, [r1, #4]
    mov r7, r10
    cmp r0, #4
    bhi _L02f91364
    add r0, pc, r0, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    /* 5 halfword switch offsets from 0x02f91338, with original alignment. */
    dcd 0x00180008
    dcd 0x00200010
    dcd 0x00260028
    mov r7, #3
    b _L02f91364
    mov r7, #0xb
    b _L02f91364
    mov r7, #5
    b _L02f91364
    mov r7, #2
    b _L02f91364
    mov r7, #0xc
_L02f91364:
    add r0, r6, #0x2000
    bl func_037c5794
    mov r0, #9
    bl ARM7i_02F90A8C
    cmp r0, #0
    bne _L02f91390
    mov r0, #8
    bl ARM7i_02F90A8C
    cmp r0, #0
    bne _L02f91390
    b _L02f9103c
_L02f91390:
    add r0, r6, #0x2000
    bl func_037c57e8
    mov r0, #9
    bl ARM7i_02F90A8C
    cmp r0, #1
    cmpeq r7, #3
    bne _L02f91424
    add r0, r5, #0x2000
    bl func_037c5794
    bl ARM7i_02F90940
    movs r8, r0
    beq _L02f9141c
    mov r0, #9
    strh r0, [r8]
    strh r10, [r8, #2]
    strh r7, [r8, #4]
    ldr r2, [r4, #0x2d4]
    mov r1, #3
    strh r1, [r2, #0x24]
    ldr r1, [sp, #0x24]
    strb r10, [r1, #0xda0]
    bl ARM7i_02F90A38
    mov r0, #8
    bl ARM7i_02F90A8C
    cmp r0, #1
    bne _L02f91400
    mov r0, #8
    bl ARM7i_02F90A38
_L02f91400:
    ldr r1, [r4, #0x2d4]
    ldr r0, [r1, #0xa0]
    cmp r0, #1
    streq r10, [r1, #0xa0]
    mov r0, r8
    str r10, [r4, #0x2f0]
    bl ARM7i_02F909A4
_L02f9141c:
    add r0, r5, #0x2000
    bl func_037c57e8
_L02f91424:
    mov r0, #8
    bl ARM7i_02F90A8C
    cmp r0, #1
    bne _L02f914fc
    cmp r7, #3
    bne _L02f914e0
    ldr r1, [r4, #0x2d4]
    ldr r0, [r1, #0xa0]
    cmp r0, #0
    bne _L02f91468
    mov r0, #3
    strh r0, [r1, #0x24]
    ldr r0, [sp, #0x24]
    str r10, [r4, #0x2f0]
    strb r10, [r0, #0xda0]
    mov r0, #8
    bl ARM7i_02F90A38
_L02f91468:
    add r0, r5, #0x2000
    bl func_037c5794
    bl ARM7i_02F90940
    movs r7, r0
    beq _L02f914dc
    mov r0, #8
    strh r0, [r7]
    mov r0, #1
    strh r0, [r7, #2]
    add r0, r7, #6
    mov r1, r10
    mov r2, #6
    strh r10, [r7, #4]
    bl func_037c75d4
    ldr r0, [sp, #0x28]
    ldrh r0, [r0, #0x78]
    strh r0, [r7, #0x10]
    strh r10, [r7, #0xc]
    strb r10, [r7, #0x15]
    strb r10, [r7, #0x16]
    strb r10, [r7, #0x17]
    ldrh r0, [r7, #0x10]
    cmp r0, #0xc
    bne _L02f914d4
    bl func_037c6408
    str r0, [r4, #0x370]
    str r1, [r4, #0x374]
_L02f914d4:
    mov r0, r7
    bl ARM7i_02F909A4
_L02f914dc:
    b _L02f91304
_L02f914e0:
    ldr r0, [sp, #0x28]
    strh r7, [r0, #0x78]
    ldr r0, [r4, #0x2d4]
    ldr r0, [r0, #0xa0]
    cmp r0, #0
    bne _L02f914fc
    bl ARM7i_02FA1F6C
_L02f914fc:
    ldr r0, [sp, #0x1c]
    ldr r1, [sp, #0x30]
    add r0, r0, #0x3400
    mov r2, #1
    bl func_037c5540
    ldr r0, [sp, #0xc]
    bl func_037c6ed4
    b _L02f90d74
_L02f9151c:
    add sp, sp, #0x44
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fced30 /* literal loaded at 0x02f90d14 */
    dcd 0x02fd1d30 /* literal loaded at 0x02f90d48, 0x02f91100, 0x02f91110 */
    dcd 0x02fd0f28 /* literal loaded at 0x02f90d74 */
    dcd 0x02fd0d30 /* literal loaded at 0x02f90dc8, 0x02f91118 */
    dcd 0x02fd0fe0 /* literal loaded at 0x02f90dd4 */
    dcd 0x02f9443c /* literal loaded at 0x02f90df8 */
    dcd 0x02f944a8 /* literal loaded at 0x02f90e10 */
    dcd 0x02f943d0 /* literal loaded at 0x02f90e1c */
    dcd 0x02fffcf4 /* literal loaded at 0x02f90ec8, 0x02f90ef8 */
    dcd 0x000005f2 /* literal loaded at 0x02f91130 */
}
#endif

#if ARM7I_FUNCTION == 0x02f91550
#pragma thumb off
extern void ARM7i_02F90940(void);
extern void ARM7i_02F909A4(void);
extern void ARM7i_02F909E4(void);
extern void ARM7i_02F90A38(void);
extern void ARM7i_02F917CC(void);
extern void ARM7i_02F91834(void);
extern void ARM7i_02FAAD3C(void);
extern void ARM7i_02FAD168(void);
extern void ARM7i_TailCall_02F90620(void);
extern void func_037c5088(void);
extern void func_037c5134(void);
extern void func_037c513c(void);
extern void func_037c5518(void);
extern void func_037c5794(void);
extern void func_037c57e8(void);
extern void func_037c886c(void);
extern void func_037d82d0(void);
extern void func_037d8e94(void);
/* rom: 0x02f91550; 636 bytes; arm. */
asm void ARM7I_02F91550(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, lr}
    sub sp, sp, #0x34
    ldr r1, [pc, #0x24c]
    ldr r7, [pc, #0x24c]
    ldr sb, [r1, #4]
    mov r8, r0
    mov r4, #1
    mov r5, #0
    mov r6, #3
    bl ARM7i_TailCall_02F90620
    cmp r0, #0
    bne _L02f915b4
    add r0, r7, #0x298
    add r0, r0, #0x2000
    bl func_037c5794
    bl ARM7i_02F90940
    cmp r0, #0
    beq _L02f915a4
    strh r6, [r0]
    strh r6, [r0, #2]
    bl ARM7i_02F909A4
_L02f915a4:
    add r0, r7, #0x298
    add r0, r0, #0x2000
    bl func_037c57e8
    b _L02f917a0
_L02f915b4:
    ldr r10, [r8, #4]
    add r0, r7, #0x2000
    str r10, [r0, #0x2d0]
    ldr r2, [r8, #8]
    add r1, r7, #0x3b4
    str r2, [r0, #0x2d4]
    str r2, [r10, #0xc]
    ldr r3, [r8, #0xc]
    add r2, r7, #0x3d4
    str r3, [r10, #4]
    ldr r8, [r8, #0x10]
    ldr r3, [r0, #0x2d4]
    str r8, [r0, #0x2cc]
    ldr r10, [pc, #0x1c4]
    add r0, r1, #0x2000
    add r1, r2, #0x2000
    mov r2, #0x10
    str r10, [r3, #0x30]
    bl func_037c5518
    mov r0, r6
    bl ARM7i_02F909E4
    cmp r8, #0
    beq _L02f91668
    ldr r8, [pc, #0x1a0]
    ldr r0, [r8]
    cmp r0, #1
    bne _L02f91634
    mov r0, r5
    bl ARM7i_02F917CC
    mov r0, r4
    bl func_037c513c
    str r5, [r8]
_L02f91634:
    mov r0, #0
    bl func_037c886c
    mov r0, #5
    bl func_037c513c
    mov r0, #0x30
    bl ARM7i_02F91834
    and r0, r0, #0x10
    movs r0, r0, asr #4
    bne _L02f91668
    mov r0, r4
    bl ARM7i_02F917CC
    mov r0, r4
    bl func_037c513c
_L02f91668:
    mov r0, sb
    bl func_037c5134
    mov r10, r0
    ldr r1, [r7, #0xc]
    mov r0, sb
    bl func_037c5088
    ldr r1, [r7]
    ldr r0, [r7, #4]
    str r1, [sp, #0x20]
    ldr r1, [r7, #8]
    str r0, [sp, #0x24]
    ldr r0, [r7, #0xc]
    sub r8, sp, #0x10
    add ip, sp, #0x20
    str r1, [sp, #0x30]
    str r1, [sp, #0x2c]
    str r0, [sp, #0x28]
    ldmia ip!, {r0, r1, r2, r3}
    str r6, [sp, #4]
    mov lr, r8
    stmia lr!, {r0, r1, r2, r3}
    ldr ip, [ip]
    str ip, [lr]
    ldmia r8, {r0, r1, r2, r3}
    bl func_037d82d0
    cmp r0, #1
    bne _L02f91750
    add r0, r7, #0x2000
    ldr r1, [r0, #0x2c8]
    mov r0, r6
    bl func_037d8e94
    cmp r0, #1
    bne _L02f91750
    ldr r1, [pc, #0xc8]
    ldr r0, [r7, #8]
    ldr r3, [r1]
    ldr r2, [pc, #0xc0]
    ldr r1, [pc, #0xc0]
    str r0, [sp, #0x10]
    str r2, [sp, #8]
    str r1, [sp, #0xc]
    ldr r1, [r3, #0x1e4]
    add r0, sp, #8
    str r1, [sp, #0x14]
    ldr r1, [r3, #0x1e8]
    str r1, [sp, #0x18]
    ldr r1, [r3, #0x1ec]
    str r1, [sp, #0x1c]
    bl ARM7i_02FAAD3C
    ldr r1, [pc, #0x94]
    mov r0, #0
    bl ARM7i_02FAD168
    mov r0, sb
    mov r1, r10
    bl func_037c5088
    add r0, r7, #0x3000
    str r4, [r0, #0x914]
    b _L02f917a0
_L02f91750:
    add r0, r7, #0x298
    add r0, r0, #0x2000
    bl func_037c5794
    mov r0, r6
    bl ARM7i_02F90A38
    bl ARM7i_02F90940
    cmp r0, #0
    beq _L02f91780
    strh r6, [r0]
    mov r1, #0xa
    strh r1, [r0, #2]
    bl ARM7i_02F909A4
_L02f91780:
    add r0, r7, #0x298
    add r0, r0, #0x2000
    bl func_037c57e8
    add r0, r7, #0x2000
    ldr r1, [r0, #0x2d0]
    str r5, [r1, #4]
    str r5, [r0, #0x2d0]
    str r5, [r0, #0x2d4]
_L02f917a0:
    add sp, sp, #0x34
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, lr}
    bx lr
    dcd 0x037fc5ac /* literal loaded at 0x02f91558 */
    dcd 0x02fced30 /* literal loaded at 0x02f9155c */
    dcd 0x210000b1 /* literal loaded at 0x02f915e8 */
    dcd 0x02fcbad4 /* literal loaded at 0x02f91610 */
    dcd 0x02fffdfc /* literal loaded at 0x02f916ec */
    dcd 0x02f94368 /* literal loaded at 0x02f916f8 */
    dcd 0x02f941a8 /* literal loaded at 0x02f916fc */
    dcd 0x02f9443c /* literal loaded at 0x02f9172c */
}
#endif

#if ARM7I_FUNCTION == 0x02f92214
#pragma thumb off
extern void ARM7I_02FACF6C(void);
extern void ARM7i_02F90940(void);
extern void ARM7i_02F909A4(void);
extern void ARM7i_02F90A38(void);
extern void ARM7i_02F92144(void);
extern void ARM7i_02F92190(void);
extern void ARM7i_02F95330(void);
extern void ARM7i_02FA1E0C(void);
extern void ARM7i_02FAC8E0(void);
extern void ARM7i_02FAC970(void);
extern void ARM7i_02FAC9B8(void);
extern void ARM7i_02FACA18(void);
extern void ARM7i_02FACA70(void);
extern void ARM7i_02FACCB0(void);
extern void ARM7i_02FACD4C(void);
extern void ARM7i_02FACE7C(void);
extern void ARM7i_02FACF24(void);
extern void ARM7i_02FAD070(void);
extern void ARM7i_02FAD8F0(void);
extern void _ll_udiv(void);
extern void func_037c3dac(void);
extern void func_037c513c(void);
extern void func_037c5794(void);
extern void func_037c57e8(void);
extern void func_037c6408(void);
extern void func_037c75d4(void);
extern void func_037c7668(void);
extern void func_037c7798(void);
/* rom: 0x02f92214; 1880 bytes; arm. */
asm void ARM7I_02F92214(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0xc8
    ldr r1, [pc, #0x720]
    mov sb, #0
    ldr r11, [r1, #0x2d4]
    ldr r6, [pc, #0x718]
    ldrh r1, [r11, #0x24]
    ldr r8, [r11, #0x28]
    mov r4, r0
    str sb, [sp, #0x50]
    cmp r1, #3
    mov r5, sb
    beq _L02f92290
    add r0, r6, #0x298
    add r0, r0, #0x2000
    bl func_037c5794
    bl ARM7i_02F90940
    mov r4, r0
    mov r0, #8
    bl ARM7i_02F90A38
    cmp r4, #0
    beq _L02f9228c
    mov r0, #8
    strh r0, [r4]
    mov r0, #3
    strh r0, [r4, #2]
    add r1, r6, #0x2000
    mov r0, r4
    str sb, [r1, #0x2f0]
    bl ARM7i_02F909A4
_L02f9228c:
    b _L02f9292c
_L02f92290:
    add r0, r6, #0x2000
    ldr r1, [r0, #0x370]
    ldr r0, [r0, #0x374]
    cmp r0, sb
    cmpeq r1, sb
    beq _L02f9233c
    bl func_037c6408
    add r2, r6, #0x2000
    ldr r3, [r2, #0x370]
    ldr r2, [r2, #0x374]
    subs r3, r0, r3
    sbc r0, r1, r2
    mov r1, r0, lsl #6
    ldr r2, [pc, #0x680]
    orr r1, r1, r3, lsr #26
    mov r0, r3, lsl #6
    mov r3, sb
    bl _ll_udiv
    cmp r1, sb
    cmpeq r0, #0x3c
    bhi _L02f9233c
    mov r0, #0x64
    bl func_037c513c
    add r0, r6, #0x298
    add r0, r0, #0x2000
    bl func_037c5794
    bl ARM7i_02F90940
    mov r4, r0
    mov r0, #8
    bl ARM7i_02F90A38
    cmp r4, #0
    beq _L02f92338
    mov r0, #8
    strh r0, [r4]
    mov r0, #1
    strh r0, [r4, #2]
    mov r0, #0xc
    strh r0, [r4, #0x10]
    add r1, r6, #0x2000
    mov r0, r4
    str sb, [r1, #0x2f0]
    bl ARM7i_02F909A4
_L02f92338:
    b _L02f9292c
_L02f9233c:
    add r0, r6, #0x2000
    str r5, [r0, #0x370]
    str r5, [r0, #0x374]
    ldr r7, [r4, #4]
    add r0, r6, #0x2300
    strh r5, [r0, #0x78]
    mov r0, r8
    mov r1, #0x7f
    bl ARM7i_02FAD070
    mov r0, r8
    mov r1, r5
    bl ARM7i_02FACD4C
    cmp r0, #0
    bne _L02f928c8
    add r10, sp, #0x66
    mov r1, r5
    mov r0, r10
    mov r2, #0x20
    bl func_037c75d4
    mov r0, r8
    mov r1, r5
    mov r2, r5
    mov r3, r5
    str r10, [sp]
    bl ARM7i_02FACE7C
    cmp r0, #0
    bne _L02f928c8
    mov r1, #6
    add r0, sp, #0x60
    bl func_037c3dac
    add r0, r6, #0x3000
    strb r5, [r0, #0xda0]
    mov r0, #1
    orr r10, r0, #4
    ldrb r0, [r4, #2]
    cmp r0, #1
    beq _L02f923fc
    add r1, sp, #0x60
    mov r2, #6
    add r0, r7, #4
    bl func_037c7798
    cmp r0, #0
    addeq r0, r6, #0x2000
    ldreq r1, [r0, #0x2d4]
    moveq r0, #1
    orreq r10, r10, #8
    streq r0, [r1, #0xa0]
    beq _L02f92408
_L02f923fc:
    add r0, r6, #0x2000
    ldr r0, [r0, #0x2d4]
    str r5, [r0, #0xa0]
_L02f92408:
    mov r0, #0xc8
    str r0, [sp]
    str r0, [sp, #4]
    str r0, [sp, #8]
    ldr r1, [pc, #0x530]
    mov r0, #0
    str r0, [sp, #0x54]
    str r0, [sp, #0xc]
    mov r0, r8
    mov r2, r1
    mov r3, r1
    str r10, [sp, #0x10]
    bl ARM7i_02FAC8E0
    cmp r0, #0
    bne _L02f928c8
    add r0, r6, #0x2000
    ldr r0, [r0, #0x2d4]
    ldr r0, [r0, #0xa0]
    cmp r0, #1
    beq _L02f9246c
    ldrh r0, [r7, #0x36]
    bl ARM7i_02F95330
    strh r0, [sp, #0x86]
    mov r0, #1
    str r0, [sp, #0x54]
_L02f9246c:
    ldr r3, [sp, #0x54]
    add r1, sp, #0x86
    str r1, [sp]
    mov r0, r8
    mov r1, r5
    mov r2, #2
    bl ARM7i_02FACCB0
    cmp r0, #0
    bne _L02f928c8
    mov r1, #2
    mov r2, #0x3e8
    mov r0, r8
    sub r1, r1, #3
    mov r3, r2
    bl ARM7i_02FACA18
    cmp r0, #0
    bne _L02f928c8
    ldr r1, [pc, #0x49c]
    mov r0, r8
    str r1, [sp]
    mov r1, #1
    mov r2, #4
    mov r3, #0xa
    bl ARM7i_02FAC9B8
    cmp r0, #0
    bne _L02f928c8
    add r0, r6, #0x2000
    ldr r0, [r0, #0x2d4]
    ldr r0, [r0, #0xa4]
    cmp r0, #0
    beq _L02f92510
    cmp r0, #1
    beq _L02f92508
    cmp r0, #2
    moveq r1, #1
    streq r1, [sp, #0x4c]
    moveq r1, #2
    streq r1, [sp, #0x48]
    b _L02f9251c
_L02f92508:
    mov r1, #1
    b _L02f92514
_L02f92510:
    mov r1, #2
_L02f92514:
    str r1, [sp, #0x4c]
    str r5, [sp, #0x48]
_L02f9251c:
    ldrh r1, [r7, #0x30]
    bics r1, r1, #0x27
    cmpeq r0, #2
    moveq r0, #1
    streq r0, [sp, #0x4c]
    moveq r0, #0
    streq r0, [sp, #0x48]
    ldr r1, [sp, #0x4c]
    mov r0, r8
    bl ARM7i_02FAC970
    cmp r0, #0
    bne _L02f928c8
    ldr r0, [sp, #0x48]
    ldr r2, [pc, #0x400]
    str r0, [sp]
    mov r0, #1
    str r0, [sp, #4]
    mov r0, #5
    str r0, [sp, #8]
    mov r1, #0
    str r1, [sp, #0xc]
    str r2, [sp, #0x10]
    mov r0, #0xd0
    str r0, [sp, #0x14]
    mov r0, #0x14
    str r0, [sp, #0x18]
    str r0, [sp, #0x1c]
    ldr r3, [pc, #0x3cc]
    ldr r2, [pc, #0x3cc]
    str r3, [sp, #0x20]
    str r2, [sp, #0x24]
    str r2, [sp, #0x28]
    str r2, [sp, #0x2c]
    sub r0, r0, #0x15
    str r0, [sp, #0x30]
    str r1, [sp, #0x34]
    mov r0, #0x2000
    str r0, [sp, #0x38]
    ldr r2, [pc, #0x3a8]
    str r1, [sp, #0x3c]
    str r2, [sp, #0x40]
    mov r0, r8
    mov r2, #2
    mov r3, r1
    bl ARM7I_02FACF6C
    cmp r0, #0
    bne _L02f928c8
    ldrb r0, [r4, #2]
    cmp r0, #0
    beq _L02f925fc
    cmp r0, #1
    beq _L02f92604
    cmp r0, #2
    bne _L02f92608
    mov r0, #1
    str r0, [sp, #0x50]
_L02f925fc:
    mov sb, #1
    b _L02f92608
_L02f92604:
    mov sb, #2
_L02f92608:
    ldr r1, [sp, #0x50]
    mov r0, r8
    bl ARM7i_02FAD8F0
    cmp r0, #0
    bne _L02f928c8
    mov r0, r8
    mov r1, #2
    bl ARM7i_02FACF24
    cmp r0, #0
    bne _L02f928c8
    ldr r3, [pc, #0x330]
    add r2, sp, #0x5c
    mov r1, #4
_L02f9263c:
    ldrb r0, [r3], #1
    subs r1, r1, #1
    strb r0, [r2], #1
    bne _L02f9263c
    add r2, sp, #0x5c
    mov r0, r7
    mov r1, #0xdd
    bl ARM7i_02F92190
    mov r10, r0
    mov r0, r7
    mov r1, #0x30
    bl ARM7i_02F92144
    add r1, r6, #0x2000
    ldr r2, [r1, #0x2f0]
    cmp r2, #1
    bne _L02f92854
    ldr ip, [r1, #0x314]
    cmp ip, #1
    bne _L02f92690
    cmp r10, #0
    bne _L02f926a0
_L02f92690:
    cmp ip, #2
    bne _L02f927fc
    cmp r0, #0
    beq _L02f927fc
_L02f926a0:
    add r1, r6, #0x2000
    ldr r1, [r1, #0x31c]
    mov r2, r10
    cmp ip, #1
    movne r2, r0
    cmp r2, #0
    str r1, [sp, #0x58]
    mov r3, #0
    beq _L02f92734
    mov r8, #0xa
    cmp ip, #1
    movne r8, #6
    add r2, r2, #2
    add r1, r8, #1
    ldrb r1, [r2, r1]
    add sb, r2, r8
    ldrb r2, [r2, r8]
    mov r1, r1, lsl #0x18
    orr lr, r2, r1, lsr #16
    mov r8, #0
    b _L02f92724
_L02f926f4:
    ldr r1, [sp, #0x58]
    cmp r1, #8
    moveq r1, #2
    streq r1, [sp, #0x44]
    movne r1, #4
    strne r1, [sp, #0x44]
    add r1, sb, r8, lsl #2
    ldrb r2, [r1, #5]
    ldr r1, [sp, #0x44]
    add r8, r8, #1
    cmp r1, r2
    moveq r3, #1
_L02f92724:
    cmp r8, lr
    bge _L02f92734
    cmp r3, #0
    beq _L02f926f4
_L02f92734:
    cmp r3, #1
    bne _L02f927fc
    cmp ip, #1
    movne r10, r0
    cmp r10, #0
    mov r0, #1
    beq _L02f927c0
    cmp ip, #1
    beq _L02f92764
    cmp ip, #2
    beq _L02f92790
    b _L02f927c0
_L02f92764:
    ldrb r1, [r10, #0xd]
    ldrb r2, [r10, #0xc]
    mov r1, r1, lsl #0x18
    orr r1, r2, r1, lsr #16
    cmp r1, #0
    ble _L02f927c0
    ldrb r1, [r10, #0xb]
    cmp r1, #2
    moveq r0, #8
    beq _L02f927c0
    b _L02f927b8
_L02f92790:
    ldrb r1, [r10, #9]
    ldrb r2, [r10, #8]
    mov r1, r1, lsl #0x18
    orr r1, r2, r1, lsr #16
    cmp r1, #0
    ble _L02f927c0
    ldrb r1, [r10, #7]
    cmp r1, #2
    moveq r0, #8
    beq _L02f927c0
_L02f927b8:
    cmp r1, #4
    moveq r0, #0x10
_L02f927c0:
    cmp r0, #1
    addne r1, r6, #0x2000
    strne r0, [r1, #0x320]
    add r1, r6, #0x2f4
    add r0, r7, #0xc
    add r1, r1, #0x2000
    mov r2, #0x20
    bl func_037c7668
    add r0, r6, #0x2f4
    mov r1, r7
    add r0, r0, #0x2000
    bl ARM7i_02FA1E0C
    cmp r0, #0
    bne _L02f928c8
    b _L02f9288c
_L02f927fc:
    mov r0, #0x64
    bl func_037c513c
    add r0, r6, #0x298
    add r0, r0, #0x2000
    bl func_037c5794
    bl ARM7i_02F90940
    mov r4, r0
    mov r0, #8
    bl ARM7i_02F90A38
    cmp r4, #0
    beq _L02f92850
    mov r0, #8
    strh r0, [r4]
    mov r0, #1
    strh r0, [r4, #2]
    mov r0, #9
    strh r0, [r4, #0x10]
    add r1, r6, #0x2000
    mov r0, r4
    str r5, [r1, #0x2f0]
    bl ARM7i_02F909A4
_L02f92850:
    b _L02f9292c
_L02f92854:
    str r5, [r1, #0x2f0]
    ldrh r0, [r7, #0x36]
    bl ARM7i_02F95330
    str r0, [sp]
    add r0, r7, #4
    str r0, [sp, #4]
    ldrh r2, [r7, #0xa]
    mov r0, r8
    mov r1, sb
    and r2, r2, #0xff
    add r3, r7, #0xc
    bl ARM7i_02FACA70
    cmp r0, #0
    bne _L02f928c8
_L02f9288c:
    add r0, r6, #0x2000
    ldr r1, [r0, #0x2d4]
    mov r0, #4
    ldr r1, [r1, #0xa0]
    cmp r1, #1
    bne _L02f92938
    ldrb r1, [r4, #2]
    cmp r1, #0
    beq _L02f928c0
    cmp r1, #1
    moveq r0, #5
    streqh r0, [r11, #0x24]
    b _L02f92938
_L02f928c0:
    strh r0, [r11, #0x24]
    b _L02f92938
_L02f928c8:
    mov r0, #8
    bl ARM7i_02F90A38
    add r0, r6, #0x298
    add r0, r0, #0x2000
    bl func_037c5794
    bl ARM7i_02F90940
    movs r4, r0
    beq _L02f9292c
    mov r0, #8
    strh r0, [r4]
    mov r0, #9
    strh r0, [r4, #2]
    strh r5, [r4, #4]
    mov r1, r5
    add r0, r4, #6
    mov r2, #6
    bl func_037c75d4
    strh r5, [r4, #0xc]
    strb r5, [r4, #0x15]
    strb r5, [r4, #0x16]
    strb r5, [r4, #0x17]
    add r1, r6, #0x2000
    mov r0, r4
    str r5, [r1, #0x2f0]
    bl ARM7i_02F909A4
_L02f9292c:
    add r0, r6, #0x298
    add r0, r0, #0x2000
    bl func_037c57e8
_L02f92938:
    add sp, sp, #0xc8
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fd0d30 /* literal loaded at 0x02f9221c */
    dcd 0x02fced30 /* literal loaded at 0x02f92228 */
    dcd 0x01ff6210 /* literal loaded at 0x02f922c4 */
    dcd 0x0000ffff /* literal loaded at 0x02f92418 */
    dcd 0x0000fff7 /* literal loaded at 0x02f924b0 */
    dcd 0x000080d0 /* literal loaded at 0x02f92550 */
    dcd 0x0098967f /* literal loaded at 0x02f92588 */
    dcd 0x00014500 /* literal loaded at 0x02f9258c */
    dcd 0x005b8d80 /* literal loaded at 0x02f925b4 */
    dcd 0x02fca7fc /* literal loaded at 0x02f92630 */
}
#endif

#if ARM7I_FUNCTION == 0x02f93550
#pragma thumb off
extern void ARM7i_02F90A38(void);
extern void ARM7i_02F95330(void);
extern void ARM7i_02FAC8E0(void);
extern void ARM7i_02FACA70(void);
extern void ARM7i_02FACCB0(void);
extern void ARM7i_02FACD4C(void);
extern void ARM7i_02FAD228(void);
extern void func_037c3dac(void);
extern void func_037c7798(void);
/* rom: 0x02f93550; 636 bytes; arm. */
asm void ARM7I_02F93550(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x68
    ldr r1, [pc, #0x260]
    mov r10, r0
    ldr r0, [r1, #0x2d4]
    mov r4, #0
    ldr r7, [r0, #0x28]
    ldr r2, [r10, #0x18]
    mov r0, #0xd
    str r2, [r1, #0x2d8]
    str r0, [sp, #0x20]
    ldr r2, [r10, #4]
    add sb, sp, #0x20
    mov r0, r7
    mov r1, sb
    ldr r6, [pc, #0x230]
    str r2, [sp, #0x24]
    mov r5, #1
    mov r11, r4
    mov r8, r4
    bl ARM7i_02FAD228
    cmp r0, #0
    bne _L02f93774
    mov r0, #0xa
    str r0, [sp, #0x20]
    ldr r2, [r10, #8]
    mov r0, r7
    mov r1, sb
    str r2, [sp, #0x24]
    bl ARM7i_02FAD228
    cmp r0, #0
    bne _L02f93774
    mov r0, #3
    str r0, [sp, #0x20]
    ldr r2, [r10, #0xc]
    mov r0, r7
    mov r1, sb
    str r2, [sp, #0x24]
    bl ARM7i_02FAD228
    cmp r0, #0
    bne _L02f93774
    mov r0, #8
    str r0, [sp, #0x20]
    ldr r2, [r10, #0x10]
    mov r0, r7
    mov r1, sb
    str r2, [sp, #0x24]
    bl ARM7i_02FAD228
    cmp r0, #0
    bne _L02f93774
    mov r0, #5
    str r0, [sp, #0x20]
    ldr r2, [r10, #0x14]
    mov r0, r7
    mov r1, sb
    str r2, [sp, #0x24]
    bl ARM7i_02FAD228
    cmp r0, #0
    bne _L02f93774
    mov r0, r7
    mov r1, r8
    bl ARM7i_02FACD4C
    cmp r0, #0
    bne _L02f93774
    add r0, sp, #0x18
    mov r1, #6
    bl func_037c3dac
    ldrb r0, [r10, #2]
    orr sb, r5, #4
    cmp r0, #1
    beq _L02f93694
    add r1, sp, #0x18
    mov r2, #6
    add r0, r10, #0x20
    bl func_037c7798
    cmp r0, #0
    addeq r0, r6, #0x2000
    ldreq r0, [r0, #0x2d4]
    orreq sb, sb, #8
    streq r5, [r0, #0xa0]
    beq _L02f936a0
_L02f93694:
    add r0, r6, #0x2000
    ldr r0, [r0, #0x2d4]
    str r4, [r0, #0xa0]
_L02f936a0:
    mov r0, #0xc8
    str r0, [sp]
    str r0, [sp, #4]
    ldr r1, [pc, #0x114]
    str r0, [sp, #8]
    mov r4, #0
    str r4, [sp, #0xc]
    mov r0, r7
    mov r2, r1
    mov r3, r1
    str sb, [sp, #0x10]
    bl ARM7i_02FAC8E0
    cmp r0, #0
    bne _L02f93774
    add r0, r6, #0x2000
    ldr r0, [r0, #0x2d4]
    ldr r0, [r0, #0xa0]
    cmp r0, #1
    beq _L02f936fc
    ldrh r0, [r10, #0x52]
    bl ARM7i_02F95330
    strh r0, [sp, #0x28]
    mov r4, #1
_L02f936fc:
    mov r5, #2
    add sb, sp, #0x28
    mov r0, r7
    mov r2, r5
    mov r3, r4
    mov r1, #0
    str sb, [sp]
    bl ARM7i_02FACCB0
    cmp r0, #0
    bne _L02f93774
    ldrb r0, [r10, #2]
    cmp r0, #0
    beq _L02f9373c
    cmp r0, #1
    moveq r8, r5
    b _L02f93740
_L02f9373c:
    mov r8, #1
_L02f93740:
    ldrh r0, [r10, #0x52]
    bl ARM7i_02F95330
    str r0, [sp]
    add r0, r10, #0x20
    str r0, [sp, #4]
    ldrh r2, [r10, #0x26]
    mov r0, r7
    mov r1, r8
    and r2, r2, #0xff
    add r3, r10, #0x28
    bl ARM7i_02FACA70
    cmp r0, #0
    beq _L02f937b4
_L02f93774:
    add r0, r6, #0x2000
    ldr r2, [r0, #0x2d8]
    cmp r2, #0
    beq _L02f937ac
    mov r1, #0x18
    mov r0, #9
    strh r1, [sp, #0x14]
    strh r0, [sp, #0x16]
    beq _L02f937a4
    add r0, sp, #0x14
    mov lr, pc
    bx r2
_L02f937a4:
    add r0, r6, #0x2000
    str r11, [r0, #0x2d8]
_L02f937ac:
    mov r0, #0x18
    bl ARM7i_02F90A38
_L02f937b4:
    add sp, sp, #0x68
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fd0d30 /* literal loaded at 0x02f93558 */
    dcd 0x02fced30 /* literal loaded at 0x02f9358c */
    dcd 0x0000ffff /* literal loaded at 0x02f936ac */
}
#endif

#if ARM7I_FUNCTION == 0x02f93b38
#pragma thumb off
extern void ARM7I_02FACF6C(void);
extern void ARM7i_02F90940(void);
extern void ARM7i_02F909A4(void);
extern void ARM7i_02F90A38(void);
extern void ARM7i_02F90A8C(void);
extern void func_037c5794(void);
extern void func_037c57e8(void);
/* rom: 0x02f93b38; 448 bytes; arm. */
asm void ARM7I_02F93B38(void)
{
    stmfd sp!, {r3, r4, r5, r6, lr}
    sub sp, sp, #0x44
    ldr r1, [pc, #0x1a0]
    mov r2, r0
    ldr r0, [r1, #0x2d4]
    ldr r5, [pc, #0x198]
    ldrh r1, [r0, #0x24]
    ldr r0, [r0, #0x28]
    cmp r1, #3
    addne r1, r5, #0x2000
    ldrne r1, [r1, #0x2d4]
    mov r4, #0x11
    ldrneh r1, [r1, #0x24]
    cmpne r1, #4
    cmpne r1, #5
    beq _L02f93b9c
    add r0, r5, #0x298
    add r0, r0, #0x2000
    bl func_037c5794
    bl ARM7i_02F90940
    strh r4, [r0]
    mov r1, #3
    strh r1, [r0, #2]
    bl ARM7i_02F909A4
    b _L02f93c70
_L02f93b9c:
    ldrb r6, [r2, #4]
    ldr lr, [r2, #8]
    ldrb r1, [r2, #6]
    ldr ip, [pc, #0x140]
    str r1, [sp]
    ldrb r3, [r2, #7]
    ldrb r1, [ip, r6]
    str r3, [sp, #4]
    ldrb ip, [r2, #0x34]
    ldr r3, [pc, #0x12c]
    str ip, [sp, #8]
    str r6, [sp, #0xc]
    ldrh ip, [r2, #0x24]
    ldrb r3, [r3, r1]
    str ip, [sp, #0x10]
    ldrh ip, [r2, #0x26]
    str ip, [sp, #0x14]
    str lr, [sp, #0x18]
    str lr, [sp, #0x1c]
    ldr ip, [r2, #0xc]
    str ip, [sp, #0x20]
    ldr ip, [r2, #0x18]
    str ip, [sp, #0x24]
    ldr ip, [r2, #0x1c]
    str ip, [sp, #0x28]
    ldr ip, [r2, #0x20]
    str ip, [sp, #0x2c]
    ldr ip, [r2, #0x10]
    str ip, [sp, #0x30]
    ldr ip, [r2, #0x14]
    str ip, [sp, #0x34]
    ldr ip, [r2, #0x28]
    str ip, [sp, #0x38]
    ldr ip, [r2, #0x2c]
    str ip, [sp, #0x3c]
    ldr ip, [r2, #0x30]
    str ip, [sp, #0x40]
    ldrb r2, [r2, #5]
    bl ARM7I_02FACF6C
    cmp r0, #0
    beq _L02f93c78
    add r0, r5, #0x298
    add r0, r0, #0x2000
    bl func_037c5794
    mov r0, r4
    bl ARM7i_02F90A38
    bl ARM7i_02F90940
    cmp r0, #0
    beq _L02f93c70
    strh r4, [r0]
    mov r1, #9
    strh r1, [r0, #2]
    bl ARM7i_02F909A4
_L02f93c70:
    add r0, r5, #0x298
    b _L02f93cd4
_L02f93c78:
    add r0, r5, #0x2b0
    add r0, r0, #0x2000
    bl func_037c5794
    mov r0, r4
    bl ARM7i_02F90A8C
    cmp r0, #1
    bne _L02f93cd0
    add r0, r5, #0x298
    add r0, r0, #0x2000
    bl func_037c5794
    mov r0, r4
    bl ARM7i_02F90A38
    bl ARM7i_02F90940
    cmp r0, #0
    beq _L02f93cc4
    strh r4, [r0]
    mov r1, #0
    strh r1, [r0, #2]
    bl ARM7i_02F909A4
_L02f93cc4:
    add r0, r5, #0x298
    add r0, r0, #0x2000
    bl func_037c57e8
_L02f93cd0:
    add r0, r5, #0x2b0
_L02f93cd4:
    add r0, r0, #0x2000
    bl func_037c57e8
    add sp, sp, #0x44
    ldmia sp!, {r3, r4, r5, r6, lr}
    bx lr
    dcd 0x02fd0d30 /* literal loaded at 0x02f93b40 */
    dcd 0x02fced30 /* literal loaded at 0x02f93b4c */
    dcd 0x02fca814 /* literal loaded at 0x02f93ba8 */
    dcd 0x02fca810 /* literal loaded at 0x02f93bc0 */
}
#endif

#if ARM7I_FUNCTION == 0x02f93cf8
#pragma thumb off
extern void ARM7i_02F90940(void);
extern void ARM7i_02F909A4(void);
extern void ARM7i_02F90A38(void);
extern void ARM7i_02FAAD3C(void);
extern void ARM7i_02FAAE5C(void);
extern void ARM7i_02FAB1A0(void);
extern void ARM7i_02FACE2C(void);
extern void ARM7i_02FAD168(void);
extern void func_037c5794(void);
extern void func_037c57e8(void);
extern void func_037d82c4(void);
extern void func_037d82d0(void);
extern void func_037d8e94(void);
extern void func_037d8f8c(void);
/* rom: 0x02f93cf8; 380 bytes; arm. */
asm void ARM7I_02F93CF8(void)
{
    stmfd sp!, {r3, r4, r5, r6, lr}
    sub sp, sp, #0x34
    ldr r0, [pc, #0x154]
    ldr r4, [pc, #0x154]
    ldr r0, [r0, #0x2d4]
    ldr r5, [r0, #0x28]
    mov r0, r5
    bl ARM7i_02FACE2C
    cmp r0, #0
    movne r6, #9
    bne _L02f93e14
    bl ARM7i_02FAAE5C
    mov r0, r5
    bl ARM7i_02FAB1A0
    cmp r0, #0
    movne r6, #9
    bne _L02f93e14
    bl func_037d8f8c
    cmp r0, #1
    movne r6, #0xa
    bne _L02f93e14
    bl func_037d82c4
    ldr r0, [r4, #8]
    ldr r2, [r4]
    ldr r1, [r4, #4]
    mov r6, #3
    sub lr, sp, #0x10
    add ip, sp, #0x20
    str r2, [sp, #0x20]
    str r1, [sp, #0x24]
    str r0, [sp, #0x30]
    str r0, [sp, #0x2c]
    str r0, [sp, #0x28]
    ldmia ip!, {r0, r1, r2, r3}
    str r6, [sp, #4]
    mov r5, lr
    stmia r5!, {r0, r1, r2, r3}
    ldr r0, [ip]
    str r0, [r5]
    ldmia lr, {r0, r1, r2, r3}
    bl func_037d82d0
    cmp r0, #1
    movne r6, #0xa
    bne _L02f93e14
    add r0, r4, #0x2000
    ldr r1, [r0, #0x2c8]
    mov r0, r6
    bl func_037d8e94
    cmp r0, #1
    movne r6, #0xa
    bne _L02f93e14
    ldr r1, [pc, #0x98]
    ldr r0, [r4, #8]
    ldr r3, [r1]
    ldr r2, [pc, #0x90]
    ldr r1, [pc, #0x90]
    str r0, [sp, #0x10]
    str r2, [sp, #8]
    str r1, [sp, #0xc]
    ldr r1, [r3, #0x1e4]
    add r0, sp, #8
    str r1, [sp, #0x14]
    ldr r1, [r3, #0x1e8]
    str r1, [sp, #0x18]
    ldr r1, [r3, #0x1ec]
    str r1, [sp, #0x1c]
    bl ARM7i_02FAAD3C
    ldr r1, [pc, #0x64]
    mov r0, #0
    bl ARM7i_02FAD168
    b _L02f93e50
_L02f93e14:
    add r0, r4, #0x298
    add r0, r0, #0x2000
    bl func_037c5794
    mov r5, #1
    mov r0, r5
    bl ARM7i_02F90A38
    bl ARM7i_02F90940
    cmp r0, #0
    beq _L02f93e44
    strh r5, [r0]
    strh r6, [r0, #2]
    bl ARM7i_02F909A4
_L02f93e44:
    add r0, r4, #0x298
    add r0, r0, #0x2000
    bl func_037c57e8
_L02f93e50:
    add sp, sp, #0x34
    ldmia sp!, {r3, r4, r5, r6, lr}
    bx lr
    dcd 0x02fd0d30 /* literal loaded at 0x02f93d00 */
    dcd 0x02fced30 /* literal loaded at 0x02f93d04 */
    dcd 0x02fffdfc /* literal loaded at 0x02f93dc4 */
    dcd 0x02f94368 /* literal loaded at 0x02f93dd0 */
    dcd 0x02f941a8 /* literal loaded at 0x02f93dd4 */
    dcd 0x02f9443c /* literal loaded at 0x02f93e04 */
}
#endif

#if ARM7I_FUNCTION == 0x02f93e74
#pragma thumb off
extern void ARM7i_02F90940(void);
extern void ARM7i_02F909A4(void);
extern void ARM7i_02F909E4(void);
extern void ARM7i_02F90A38(void);
extern void ARM7i_02F94100(void);
extern void ARM7i_02F9416C(void);
extern void ARM7i_02FAAD3C(void);
extern void ARM7i_02FAD168(void);
extern void ARM7i_TailCall_02F90620(void);
extern void func_037c513c(void);
extern void func_037c5794(void);
extern void func_037c57e8(void);
extern void func_037c886c(void);
extern void func_037d82d0(void);
extern void func_037d8e94(void);
/* rom: 0x02f93e74; 652 bytes; arm. */
asm void ARM7I_02F93E74(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x34
    ldr r7, [pc, #0x264]
    mov r8, r0
    mov r6, #0x13
    mov r5, #0
    bl ARM7i_TailCall_02F90620
    cmp r0, #0
    bne _L02f93ed0
    add r0, r7, #0x298
    add r0, r0, #0x2000
    bl func_037c5794
    bl ARM7i_02F90940
    cmp r0, #0
    beq _L02f93ec0
    strh r6, [r0]
    mov r1, #3
    strh r1, [r0, #2]
    bl ARM7i_02F909A4
_L02f93ec0:
    add r0, r7, #0x298
    add r0, r0, #0x2000
    bl func_037c57e8
    b _L02f940dc
_L02f93ed0:
    ldr r2, [r8, #4]
    add r0, r7, #0x2000
    str r2, [r0, #0x2d0]
    ldr r1, [r8, #8]
    str r1, [r0, #0x2d4]
    str r1, [r2, #0xc]
    ldr r1, [r8, #0xc]
    str r1, [r2, #4]
    ldr r4, [r8, #0x14]
    ldr r2, [pc, #0x1f0]
    cmp r4, #0
    streq r5, [r0, #0x2cc]
    ldrne r1, [r8, #0x10]
    strne r1, [r0, #0x2cc]
    add r0, r7, #0x2000
    ldr r1, [r0, #0x2d4]
    mov r0, r6
    str r2, [r1, #0x30]
    bl ARM7i_02F909E4
    mov r8, #0x30
    mov r0, r8
    mov r1, r5
    mov r2, #2
    bl ARM7i_02F94100
    mov r0, r5
    bl func_037c886c
    mov r0, #5
    bl func_037c513c
    cmp r4, #1
    mov r0, r8
    bne _L02f93f8c
    bl ARM7i_02F9416C
    and r0, r0, #0x10
    mov r0, r0, asr #4
    cmp r0, #1
    bne _L02f93f70
    mov r0, r8
    mov r1, r5
    mov r2, #0x10
    bl ARM7i_02F94100
_L02f93f70:
    mov r0, #1
    bl func_037c513c
    mov r1, #0x10
    mov r2, r1
    mov r0, #0x30
    bl ARM7i_02F94100
    b _L02f93fd0
_L02f93f8c:
    bl ARM7i_02F9416C
    and r0, r0, #0x10
    movs r0, r0, asr #4
    bne _L02f93fd0
    add r0, r7, #0x298
    add r0, r0, #0x2000
    bl func_037c5794
    mov r0, r6
    bl ARM7i_02F90A38
    bl ARM7i_02F90940
    cmp r0, #0
    beq _L02f93fcc
    strh r6, [r0]
    mov r1, #7
    strh r1, [r0, #2]
    bl ARM7i_02F909A4
_L02f93fcc:
    b _L02f940bc
_L02f93fd0:
    ldr r0, [r7, #8]
    ldr r2, [r7]
    ldr r1, [r7, #4]
    mov r4, #3
    sub lr, sp, #0x10
    add ip, sp, #0x20
    str r2, [sp, #0x20]
    str r1, [sp, #0x24]
    str r0, [sp, #0x30]
    str r0, [sp, #0x2c]
    str r0, [sp, #0x28]
    ldmia ip!, {r0, r1, r2, r3}
    str r4, [sp, #4]
    mov r8, lr
    stmia r8!, {r0, r1, r2, r3}
    ldr r0, [ip]
    str r0, [r8]
    ldmia lr, {r0, r1, r2, r3}
    bl func_037d82d0
    cmp r0, #1
    bne _L02f9408c
    add r0, r7, #0x2000
    ldr r1, [r0, #0x2c8]
    mov r0, r4
    bl func_037d8e94
    cmp r0, #1
    bne _L02f9408c
    ldr r1, [pc, #0xac]
    ldr r0, [r7, #8]
    ldr r3, [r1]
    ldr r2, [pc, #0xa4]
    ldr r1, [pc, #0xa4]
    str r0, [sp, #0x10]
    str r2, [sp, #8]
    str r1, [sp, #0xc]
    ldr r1, [r3, #0x1e4]
    add r0, sp, #8
    str r1, [sp, #0x14]
    ldr r1, [r3, #0x1e8]
    str r1, [sp, #0x18]
    ldr r1, [r3, #0x1ec]
    str r1, [sp, #0x1c]
    bl ARM7i_02FAAD3C
    ldr r1, [pc, #0x78]
    mov r0, #0
    bl ARM7i_02FAD168
    b _L02f940dc
_L02f9408c:
    add r0, r7, #0x298
    add r0, r0, #0x2000
    bl func_037c5794
    mov r0, r6
    bl ARM7i_02F90A38
    bl ARM7i_02F90940
    cmp r0, #0
    beq _L02f940bc
    strh r6, [r0]
    mov r1, #0xa
    strh r1, [r0, #2]
    bl ARM7i_02F909A4
_L02f940bc:
    add r0, r7, #0x298
    add r0, r0, #0x2000
    bl func_037c57e8
    add r0, r7, #0x2000
    ldr r1, [r0, #0x2d0]
    str r5, [r1, #4]
    str r5, [r0, #0x2d0]
    str r5, [r0, #0x2d4]
_L02f940dc:
    add sp, sp, #0x34
    ldmia sp!, {r3, r4, r5, r6, r7, r8, lr}
    bx lr
    dcd 0x02fced30 /* literal loaded at 0x02f93e7c */
    dcd 0x210000b1 /* literal loaded at 0x02f93ef4 */
    dcd 0x02fffdfc /* literal loaded at 0x02f9403c */
    dcd 0x02f94368 /* literal loaded at 0x02f94048 */
    dcd 0x02f941a8 /* literal loaded at 0x02f9404c */
    dcd 0x02f9443c /* literal loaded at 0x02f9407c */
}
#endif

#if ARM7I_FUNCTION == 0x02f954fc
#pragma thumb off
extern void func_037c7668(void);
/* rom: 0x02f954fc; 112 bytes; arm. */
asm void ARM7I_02F954FC(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    add ip, r1, #0xc
    mov r3, r0
    mov lr, ip
    add r5, r1, r2
    mov r4, #0
    b _L02f95534
_L02f95518:
    add r2, r2, #2
    mov r0, r2, lsl #0x10
    add r0, r4, r0, lsr #16
    mov r0, r0, lsl #0x10
    add lr, lr, r2
    mov ip, lr
    mov r4, r0, lsr #0x10
_L02f95534:
    ldrb r2, [ip, #1]
    cmp r2, #0
    beq _L02f95550
    add r0, ip, r2
    add r0, r0, #2
    cmp r0, r5
    bls _L02f95518
_L02f95550:
    add r0, r1, #0xc
    mov r1, r3
    mov r2, r4
    bl func_037c7668
    mov r0, r4
    ldmia sp!, {r3, r4, r5, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02f9729c
#pragma thumb off
extern void ARM7i_ReadByte_02F97C0C(void);
/* rom: 0x02f9729c; 208 bytes; arm. */
asm void ARM7I_02F9729C(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    ldr r2, [pc, #0xc0]
    mov sb, r0
    ldr r0, [r2]
    mov r8, r1
    cmp sb, #0x20
    add r2, r0, #0x344
    movhi r0, #0
    bhi _L02f97360
    ldrh r1, [r2, #0x1e]
    cmp r1, #0
    moveq r0, #1
    beq _L02f97360
    add r0, r0, #0x400
    ldrh r0, [r0, #4]
    cmp r0, #0x13
    bne _L02f972f4
    cmp sb, r1
    movlo r0, #0
    blo _L02f97360
    mov sb, r1
    b _L02f97300
_L02f972f4:
    cmp sb, r1
    movne r0, #0
    bne _L02f97360
_L02f97300:
    add r5, r2, #0x20
    add r6, r2, #0x40
    mov r7, #0
    b _L02f97354
_L02f97310:
    mov r0, r6
    bl ARM7i_ReadByte_02F97C0C
    mov r4, r0
    mov r0, r8
    add r6, r6, #1
    bl ARM7i_ReadByte_02F97C0C
    mov r10, r0
    mov r0, r5
    add r8, r8, #1
    bl ARM7i_ReadByte_02F97C0C
    orr r1, r10, r4
    orr r0, r0, r4
    cmp r1, r0
    add r5, r5, #1
    movne r0, #0
    bne _L02f97360
    add r7, r7, #1
_L02f97354:
    cmp r7, sb
    blo _L02f97310
    mov r0, #1
_L02f97360:
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    bx lr
    dcd 0x0380fff4 /* literal loaded at 0x02f972a0 */
}
#endif

#if ARM7I_FUNCTION == 0x02f983ec
#pragma thumb off
extern void ARM7i_ReadRf_02F974BC(void);
extern void ARM7i_WriteRf_02F974E0(void);
/* rom: 0x02f983ec; 728 bytes; arm. */
asm void ARM7I_02F983EC(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r0, [pc, #0x2c0]
    mov r11, #0
    ldr r0, [r0]
    ldr r10, [pc, #0x2b8]
    add r0, r0, #0x500
    ldrh r0, [r0, #0xfc]
    mov r5, #0xff
    cmp r0, #5
    ldrne r10, [pc, #0x2a8]
    mov r7, r11
    mov r6, #0
    mvn r4, #0
    b _L02f98440
_L02f98424:
    mov r0, r6
    mov r1, r5
    bl ARM7i_WriteRf_02F974E0
    cmp r0, r4
    moveq r7, #1
    beq _L02f98694
    add r6, r6, #1
_L02f98440:
    cmp r6, #0x69
    blo _L02f98424
    mov r5, #0
    mov r4, r5
    b _L02f98490
_L02f98454:
    mov r0, r4, lsl #1
    ldrh r0, [r10, r0]
    cmp r5, r0
    addeq r4, r4, #1
    beq _L02f9848c
    mov r0, r5
    bl ARM7i_ReadRf_02F974BC
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    cmp r0, #0xff
    beq _L02f9848c
    cmp r7, #0x20
    add r7, r7, #1
    bhi _L02f98694
_L02f9848c:
    add r5, r5, #1
_L02f98490:
    cmp r5, #0x69
    blo _L02f98454
    mov r5, #0
    mov r4, r5
_L02f984a0:
    mov r0, r5
    mov r1, r4
    bl ARM7i_WriteRf_02F974E0
    add r5, r5, #1
    cmp r5, #0x69
    blo _L02f984a0
    mov r5, r4
    b _L02f984f8
_L02f984c0:
    mov r0, r5, lsl #1
    ldrh r0, [r10, r0]
    cmp r4, r0
    addeq r5, r5, #1
    beq _L02f984f4
    mov r0, r4
    bl ARM7i_ReadRf_02F974BC
    mov r0, r0, lsl #0x10
    movs r0, r0, lsr #0x10
    beq _L02f984f4
    cmp r7, #0x20
    add r7, r7, #1
    bhi _L02f98694
_L02f984f4:
    add r4, r4, #1
_L02f984f8:
    cmp r4, #0x69
    blo _L02f984c0
    mov r4, #0x55
    mov r5, #0
_L02f98508:
    mov r0, r5
    mov r1, r4
    bl ARM7i_WriteRf_02F974E0
    mvn r0, r4
    add r5, r5, #1
    mov r0, r0, lsl #0x10
    cmp r5, #0x69
    mov r4, r0, lsr #0x10
    blo _L02f98508
    mov r4, #0
    mov r6, r4
    mov r5, #0x55
    b _L02f98580
_L02f9853c:
    mov r0, r6, lsl #1
    ldrh r0, [r10, r0]
    cmp r4, r0
    addeq r6, r6, #1
    beq _L02f98574
    mov r0, r4
    bl ARM7i_ReadRf_02F974BC
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    cmp r0, r5
    beq _L02f98574
    cmp r7, #0x20
    add r7, r7, #1
    bhi _L02f98694
_L02f98574:
    mvn r0, r5
    and r5, r0, #0xff
    add r4, r4, #1
_L02f98580:
    cmp r4, #0x69
    blo _L02f9853c
    mov r5, #0xff
    mov r4, #0
_L02f98590:
    mov r0, r4
    mov r1, r5
    bl ARM7i_WriteRf_02F974E0
    sub r0, r5, #1
    add r4, r4, #1
    mov r0, r0, lsl #0x10
    cmp r4, #0x69
    mov r5, r0, lsr #0x10
    blo _L02f98590
    mov r4, #0
    mov r6, r4
    mov r5, #0xff
    b _L02f9860c
_L02f985c4:
    mov r0, r6, lsl #1
    ldrh r0, [r10, r0]
    cmp r4, r0
    addeq r6, r6, #1
    beq _L02f985fc
    mov r0, r4
    bl ARM7i_ReadRf_02F974BC
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    cmp r0, r5
    beq _L02f985fc
    cmp r7, #0x20
    add r7, r7, #1
    bhi _L02f98694
_L02f985fc:
    sub r0, r5, #1
    mov r0, r0, lsl #0x10
    add r4, r4, #1
    mov r5, r0, lsr #0x10
_L02f9860c:
    cmp r4, #0x69
    blo _L02f985c4
    mov r8, #0
    mov sb, r8
    mov r4, #1
    b _L02f9868c
_L02f98624:
    mov r0, sb, lsl #1
    ldrh r0, [r10, r0]
    cmp r8, r0
    addeq sb, sb, #1
    beq _L02f98688
    mov r6, r4
    mov r5, r11
    b _L02f98680
_L02f98644:
    mov r0, r8
    mov r1, r6
    bl ARM7i_WriteRf_02F974E0
    mov r0, r8
    bl ARM7i_ReadRf_02F974BC
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    cmp r0, r6
    beq _L02f98674
    cmp r7, #0x20
    add r7, r7, #1
    bhi _L02f98694
_L02f98674:
    mov r0, r6, lsl #1
    and r6, r0, #0xff
    add r5, r5, #1
_L02f98680:
    cmp r5, #9
    blo _L02f98644
_L02f98688:
    add r8, r8, #1
_L02f9868c:
    cmp r8, #0x69
    blo _L02f98624
_L02f98694:
    cmp r7, #0
    ldrne r0, [pc, #0x18]
    ldrne r0, [r0]
    addne r0, r0, #0x300
    ldrneh r1, [r0, #0x3e]
    orrne r1, r1, #8
    strneh r1, [r0, #0x3e]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x0380fff4 /* literal loaded at 0x02f983f0, 0x02f98698 */
    dcd 0x02fcab2a /* literal loaded at 0x02f983fc */
    dcd 0x02fcab5c /* literal loaded at 0x02f98410 */
}
#endif

#if ARM7I_FUNCTION == 0x02f98ad8
#pragma thumb off
extern void ARM7i_02F98C34(void);
extern void ARM7i_02F98F64(void);
extern void ARM7i_Remove_02F98DF8(void);
extern void func_037c4364(void);
extern void func_037c43d4(void);
/* rom: 0x02f98ad8; 228 bytes; arm. */
asm void ARM7I_02F98AD8(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    ldr r4, [pc, #0xd4]
    mov r7, r0
    mov r0, #0x1000000
    mov r6, r1
    bl func_037c43d4
    ldr r1, [r4]
    mov r5, r0
    cmp r6, #0x40
    mov r0, #1
    add r1, r1, #0x500
    bhs _L02f98b60
    ldrh r2, [r1, #0x34]
    mov r0, r0, lsl r7
    mov r0, r0, lsl #0x10
    orr r2, r2, r0, lsr #16
    strh r2, [r1, #0x34]
    ldr r1, [r4]
    add r1, r1, #0x500
    ldrh r2, [r1, #0x36]
    orr r0, r2, r0, lsr #16
    strh r0, [r1, #0x36]
    ldr r0, [r4]
    add r0, r0, #0x300
    ldrh r0, [r0, #0x50]
    cmp r0, #1
    bne _L02f98b94
    mov r0, r7
    bl ARM7i_02F98F64
    cmp r0, #0
    beq _L02f98b94
    mov r0, r7
    bl ARM7i_Remove_02F98DF8
    b _L02f98b94
_L02f98b60:
    ldrh r2, [r1, #0x36]
    mvn r0, r0, lsl r7
    mov r0, r0, lsl #0x10
    and r0, r2, r0, lsr #16
    strh r0, [r1, #0x36]
    ldr r0, [r4]
    add r0, r0, #0x500
    ldrh r0, [r0, #0x32]
    mov r0, r0, asr r7
    tst r0, #1
    beq _L02f98b94
    mov r0, r7
    bl ARM7i_02F98C34
_L02f98b94:
    ldr r2, [r4]
    mov r0, #0x1c
    mul r1, r7, r0
    ldr r2, [r2, #0x31c]
    mov r0, r5
    strh r6, [r2, r1]
    bl func_037c4364
    ldmia sp!, {r3, r4, r5, r6, r7, lr}
    bx lr
    dcd 0x0380fff4 /* literal loaded at 0x02f98adc */
}
#endif

#if ARM7I_FUNCTION == 0x02f9c46c
#pragma thumb off
extern void ARM7I_02F9CD40(void);
extern void ARM7i_02F9879C(void);
extern void ARM7i_02F98984(void);
extern void ARM7i_02F989E0(void);
extern void ARM7i_02F98F38(void);
extern void ARM7i_CopyThreeHalfwords(void);
extern void ARM7i_Get_02F98E78(void);
extern void func_037c0b18(void);
/* rom: 0x02f9c46c; 408 bytes; arm. */
asm void ARM7I_02F9C46C(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    ldr r5, [pc, #0x184]
    mov sb, r0
    ldr r4, [r5]
    ldrh r1, [sb, #0x16]
    ldr r0, [pc, #0x178]
    add r6, r4, #0x344
    cmp r1, r0
    add r7, r4, #0x31c
    mov r10, #0
    movhi r0, #5
    bhi _L02f9c5f4
    ldrh r0, [r7, #0x12]
    cmp r0, #1
    bne _L02f9c4d0
    add r0, sb, #0x28
    bl ARM7i_02F9879C
    mov r8, r0
    cmp r8, #0xff
    beq _L02f9c4c8
    bl ARM7i_Get_02F98E78
    cmp r0, #0x40
    beq _L02f9c4d4
_L02f9c4c8:
    mov r0, #0xa
    b _L02f9c5f4
_L02f9c4d0:
    ldrh r8, [r6, #0x88]
_L02f9c4d4:
    strh r8, [sb, #0x12]
    ldr r1, [r5]
    ldrh r0, [sb, #0x1e]
    ldr r1, [r1, #0x3ec]
    tst r0, #0xff
    strh r1, [sb, #0x14]
    strneh r0, [sb, #0x20]
    strneh r10, [sb, #0x1e]
    bne _L02f9c504
    mov r0, r8
    bl ARM7i_02F98F38
    strh r0, [sb, #0x20]
_L02f9c504:
    ldrh r1, [sb, #0x16]
    cmp r1, #0
    ldreqh r1, [r6, #0x8a]
    moveq r0, #0x1c
    orreq r1, r1, #0x40
    biceq r1, r1, #0x4000
    streqh r1, [sb, #0x24]
    streqh r0, [sb, #0x22]
    beq _L02f9c548
    ldrh r0, [r6, #0x8a]
    strh r0, [sb, #0x24]
    ldrh r0, [r7, #0x18]
    cmp r0, #0
    addeq r0, r1, #0x1c
    streqh r0, [sb, #0x22]
    addne r0, r1, #0x24
    strneh r0, [sb, #0x22]
_L02f9c548:
    ldrh r0, [r7, #0x12]
    cmp r0, #1
    beq _L02f9c564
    cmp r0, #2
    cmpne r0, #3
    beq _L02f9c5b8
    b _L02f9c5f0
_L02f9c564:
    add r0, sb, #0x34
    add r1, sb, #0x2e
    bl ARM7i_CopyThreeHalfwords
    add r0, sb, #0x2e
    add r1, r6, #0x64
    bl ARM7i_CopyThreeHalfwords
    cmp r8, #0
    bne _L02f9c5b4
    mov r1, sb
    add r0, r4, #0x200
    bl ARM7i_02F98984
    ldr r0, [r5]
    add r0, r0, #0x500
    ldrh r1, [r0, #0x36]
    ldrh r2, [r0, #0x32]
    mvn r0, r1
    tst r2, r0
    bne _L02f9c5f0
    mov r0, #2
    b _L02f9c5ec
_L02f9c5b4:
    b _L02f9c5d0
_L02f9c5b8:
    add r0, sb, #0x34
    add r1, sb, #0x28
    bl ARM7i_CopyThreeHalfwords
    add r0, sb, #0x28
    add r1, r6, #0x64
    bl ARM7i_CopyThreeHalfwords
_L02f9c5d0:
    add r0, sb, #0x10
    bl ARM7i_02F989E0
    mov r2, sb
    add r0, r4, #0x200
    add r1, r4, #0x194
    bl func_037c0b18
    mov r0, #0
_L02f9c5ec:
    bl ARM7I_02F9CD40
_L02f9c5f0:
    mov r0, #0x81
_L02f9c5f4:
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    bx lr
    dcd 0x0380fff4 /* literal loaded at 0x02f9c470 */
    dcd 0x000005e4 /* literal loaded at 0x02f9c480 */
}
#endif

#if ARM7I_FUNCTION == 0x02f9cd40
#pragma thumb off
extern void ARM7i_02F98A6C(void);
extern void ARM7i_02F98E98(void);
extern void ARM7i_02F98F84(void);
extern void ARM7i_02F9CD08(void);
extern void ARM7i_02F9CF68(void);
extern void ARM7i_02F9D0C4(void);
extern void ARM7i_Get_02F98E78(void);
extern void ARM7i_Set354_02F96BCC(void);
extern void func_037c0c10(void);
extern void func_037c4364(void);
extern void func_037c43d4(void);
/* rom: 0x02f9cd40; 552 bytes; arm. */
asm void ARM7I_02F9CD40(void)
{
    stmfd sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r1, [pc, #0x210]
    mov r10, r0
    ldr r2, [r1]
    mov r0, #0xc
    add r1, r2, #0x194
    mla r6, r10, r0, r1
    add r0, r2, #0x2c
    add r4, r0, #0x400
    mov r0, #0x14
    ldrh r1, [r6, #8]
    mla r5, r10, r0, r4
    cmp r1, #0
    add r11, r2, #0x344
    beq _L02f9cf54
    mov r0, #0x1000000
    bl func_037c43d4
    ldrh r1, [r5]
    str r0, [sp]
    cmp r1, #0
    beq _L02f9cd98
    b _L02f9cf50
_L02f9cd98:
    ldr r7, [r6]
    mvn r0, #0
    str r0, [sp, #8]
_L02f9cda4:
    ldr r0, [sp, #8]
    cmp r7, r0
    bne _L02f9cdb4
    b _L02f9cf4c
_L02f9cdb4:
    mov r0, r7
    str r7, [sp, #4]
    bl func_037c0c10
    mov r1, r7
    add r8, r1, #0x10
    mov r7, r0
    ldrh sb, [r8, #2]
    mov r0, r8
    bl ARM7i_02F9D0C4
    cmp r0, #0
    beq _L02f9ce18
    ldrh r1, [r4, #0xae]
    mov r0, r8
    add r1, r1, #1
    strh r1, [r4, #0xae]
    mov r1, #2
    strh r1, [r8, #8]
    ldrh r2, [r5, #4]
    mov r1, #0
    add r2, r2, #1
    strh r2, [r5, #4]
    ldr r2, [r5, #0x10]
    mov lr, pc
    bx r2
    b _L02f9cda4
_L02f9ce18:
    cmp r10, #0
    beq _L02f9ce38
    cmp r10, #1
    bne _L02f9ce78
    mov r0, sb
    bl ARM7i_Get_02F98E78
    cmp r0, #0x40
    bne _L02f9ce78
_L02f9ce38:
    mov r0, sb
    bl ARM7i_02F98E98
    cmp r0, #0
    beq _L02f9cda4
    mov r0, sb
    bl ARM7i_Get_02F98E78
    cmp r0, #0x40
    beq _L02f9ce78
    mov r2, #2
    mov r0, r6
    sub r1, r8, #0x10
    strh r2, [r8, #8]
    bl ARM7i_02F9CD08
    mov r0, r8
    bl ARM7i_02F98A6C
    b _L02f9cda4
_L02f9ce78:
    mov r0, #1
    strh r0, [r5]
    ldrh r0, [r5, #2]
    add r0, r0, #1
    strh r0, [r5, #2]
    str r8, [r5, #0xc]
    ldrh r0, [r11, #0x10]
    ldr r4, [r5, #8]
    cmp r0, #0
    bne _L02f9cea8
    mov r0, #2
    bl ARM7i_Set354_02F96BCC
_L02f9cea8:
    ldr r1, [sp, #4]
    mov r0, r4
    bl ARM7i_02F9CF68
    ldrh r0, [r11, #0xc]
    cmp r0, #1
    bne _L02f9cef8
    cmp sb, #0
    bne _L02f9ced4
    ldrh r0, [r6, #8]
    cmp r0, #1
    bhi _L02f9ceec
_L02f9ced4:
    cmp sb, #0
    beq _L02f9cef8
    mov r0, sb
    bl ARM7i_02F98F84
    cmp r0, #1
    bls _L02f9cef8
_L02f9ceec:
    ldrh r0, [r4, #0xc]
    orr r0, r0, #0x2000
    strh r0, [r4, #0xc]
_L02f9cef8:
    ldr r1, [pc, #0x60]
    ldr r0, [pc, #0x60]
    ldrh r5, [r8, #0x14]
    and r2, r4, r1
    and r1, r5, #0xc
    cmp r1, #4
    mov r1, r2, lsr #1
    add r3, r0, r10, lsl #2
    moveq r0, r1, lsl #0x10
    moveq r0, r0, lsr #0x10
    orreq r0, r0, #0xa000
    streqh r0, [r3]
    beq _L02f9cf4c
    and r0, r5, #0xfc
    cmp r0, #0x50
    mov r0, r1, lsl #0x10
    mov r0, r0, lsr #0x10
    orreq r0, r0, #0x9000
    streqh r0, [r3]
    orrne r0, r0, #0x8000
    strneh r0, [r3]
_L02f9cf4c:
    ldr r0, [sp]
_L02f9cf50:
    bl func_037c4364
_L02f9cf54:
    ldmia sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x0380fff4 /* literal loaded at 0x02f9cd44 */
    dcd 0x00003fff /* literal loaded at 0x02f9cef8 */
    dcd 0x048080a0 /* literal loaded at 0x02f9cefc */
}
#endif

#if ARM7I_FUNCTION == 0x02f9e9a8
#pragma thumb off
extern void ARM7i_02F97BE0(void);
extern void ARM7i_02F97F2C(void);
extern void ARM7i_02F9E438(void);
extern void ARM7i_02F9ED5C(void);
extern void ARM7i_02F9EE10(void);
extern void ARM7i_02F9EE80(void);
extern void ARM7i_ReadByte_02F97C0C(void);
extern void func_037c0a00(void);
/* rom: 0x02f9e9a8; 520 bytes; arm. */
asm void ARM7I_02F9E9A8(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    ldr r8, [pc, #0x1f4]
    mov r5, r0
    ldr r0, [r8]
    mov r6, #0
    add r4, r0, #0x344
    bl ARM7i_02F9E438
    cmp r0, #0
    moveq r0, r6
    beq _L02f9eba0
    ldr r0, [r8]
    ldrh r1, [r4, #0xa0]
    add r0, r0, #0x188
    add r1, r1, #0x78
    bl func_037c0a00
    movs r7, r0
    bne _L02f9e9fc
    mov r0, #2
    bl ARM7i_02F97F2C
    mov r0, r7
    b _L02f9eba0
_L02f9e9fc:
    ldr r0, [pc, #0x1a8]
    mov r1, r5
    strh r0, [r7, #0xc]
    add r0, r7, #0x10
    bl ARM7i_02F9ED5C
    ldrh r1, [r4, #0x6e]
    add r0, r7, #0x48
    strh r1, [r7, #0x44]
    ldrh r1, [r4, #0x7c]
    strh r1, [r7, #0x46]
    bl ARM7i_02F9EE10
    mov r4, r0
    add r0, r7, #0x48
    add r0, r0, r4
    bl ARM7i_02F9EE80
    add sb, r4, r0
    add r0, r7, #0x48
    add r4, r0, sb
    mov r0, r4
    mov r1, #3
    bl ARM7i_02F97BE0
    add r0, r4, #1
    mov r1, #1
    bl ARM7i_02F97BE0
    ldr r1, [r8]
    add r0, r4, #2
    add r1, r1, #0x300
    ldrh r1, [r1, #0xbe]
    and r1, r1, #0xff
    bl ARM7i_02F97BE0
    ldr r1, [r8]
    add sb, sb, #3
    add r0, r7, #0x48
    add r5, r0, sb
    add r4, r1, #0x344
    add r10, r1, #0x31c
    mov r0, r5
    mov r1, #0xdd
    bl ARM7i_02F97BE0
    ldr r1, [r8]
    add r0, r5, #1
    add r1, r1, #0x300
    ldrh r1, [r1, #0xe4]
    add r1, r1, #8
    and r1, r1, #0xff
    bl ARM7i_02F97BE0
    add r0, r5, #2
    mov r1, r6
    bl ARM7i_02F97BE0
    add r0, r5, #3
    mov r1, #9
    bl ARM7i_02F97BE0
    add r0, r5, #4
    mov r1, #0xbf
    bl ARM7i_02F97BE0
    add r0, r5, #5
    mov r1, r6
    bl ARM7i_02F97BE0
    ldrh r1, [r10, #0x20]
    add r0, r5, #6
    and r1, r1, #0xff
    bl ARM7i_02F97BE0
    ldrh r1, [r10, #0x20]
    add r0, r5, #7
    mov r1, r1, asr #8
    and r1, r1, #0xff
    bl ARM7i_02F97BE0
    ldrh r8, [r8, #-4]
    add r0, r5, #8
    and r1, r8, #0xff
    bl ARM7i_02F97BE0
    mov r1, r8, lsr #8
    add r0, r5, #9
    and r1, r1, #0xff
    bl ARM7i_02F97BE0
    ldrh r0, [r4, #0xa0]
    add r10, r6, #0xa
    cmp r0, #0
    beq _L02f9eb7c
    ldrh r0, [r4, #0xa2]
    ldr r6, [r4, #0x9c]
    tst r0, #1
    addne r6, r6, #1
    mov r8, #0
    b _L02f9eb70
_L02f9eb50:
    mov r0, r6
    bl ARM7i_ReadByte_02F97C0C
    mov r1, r0
    add r0, r5, r10
    bl ARM7i_02F97BE0
    add r10, r10, #1
    add r6, r6, #1
    add r8, r8, #1
_L02f9eb70:
    ldrh r0, [r4, #0xa0]
    cmp r8, r0
    blo _L02f9eb50
_L02f9eb7c:
    add r0, sb, r10
    add r0, r0, #0xc
    strh r0, [r7, #0x16]
    ldrh r1, [r7, #0x16]
    mov r0, #0x50
    add r1, r1, #0x1c
    strh r1, [r7, #0x22]
    strh r0, [r7, #0x24]
    add r0, r7, #0x10
_L02f9eba0:
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    bx lr
    dcd 0x0380fff4 /* literal loaded at 0x02f9e9ac */
    dcd 0x0000ffff /* literal loaded at 0x02f9e9fc */
}
#endif

#if ARM7I_FUNCTION == 0x02f9f640
#pragma thumb off
extern void ARM7i_02F96830(void);
extern void ARM7i_02F97A9C(void);
extern void ARM7i_02F98844(void);
extern void ARM7i_02F98BBC(void);
extern void ARM7i_02F98CC4(void);
extern void ARM7i_02F98D24(void);
extern void ARM7i_02F9DEEC(void);
extern void ARM7i_02F9FFE8(void);
extern void ARM7i_02FA0A28(void);
extern void ARM7i_02FA1904(void);
extern void ARM7i_CopyThreeHalfwords(void);
extern void ARM7i_ReadByte_02F97C0C(void);
extern void ARM7i_SendProbe_02F9ADC4(void);
extern void ARM7i_Set354_02F96BCC(void);
extern void ARM7i_Set3B2_02F96608(void);
extern void ARM7i_Set3B8_02F96660(void);
extern void ARM7i_SetBeaconPeriod_02F9607C(void);
extern void _ll_udiv(void);
extern void func_037c072c(void);
extern void func_037c6ec0(void);
extern void func_037c6ed4(void);
extern void func_037c7460(void);
extern void func_037c74b4(void);
/* rom: 0x02f9f640; 1596 bytes; arm. */
asm void ARM7I_02F9F640(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x4c
    ldr r1, [pc, #0x60c]
    mov r10, r0
    ldr r3, [r1]
    add r0, r10, #0x1e
    ldr r2, [r3, #0x574]
    add r1, r3, #4
    add r2, r2, #1
    str r2, [r3, #0x574]
    add r7, r3, #0x344
    add r4, r1, #0x400
    add r8, r3, #0x31c
    add sb, r3, #0x17c
    mov r6, #0
    bl ARM7i_02F98844
    mov r11, r0
    mov r0, r11, lsl #0x10
    mov r0, r0, lsr #0x10
    strh r0, [r10, #2]
    cmp r11, #0xff
    beq _L02f9fc50
    ldrh r1, [r10, #0x12]
    bl ARM7i_02F98BBC
    ldrh r5, [r10, #6]
    cmp r5, #0xc
    bls _L02f9fc50
    add r1, sp, #0x20
    mov r0, r6
    mov r2, #0x2c
    bl func_037c74b4
    add r2, r10, #0x38
    sub r1, r5, #0xc
    mov r0, #2
    str r2, [sp, #0x20]
    strh r1, [sp, #0x28]
    strh r0, [sp, #0x2a]
    ldrh r0, [r7, #0x1e]
    cmp r0, #0
    ldreqh r0, [sp, #0x2a]
    orreq r0, r0, #1
    streqh r0, [sp, #0x2a]
    mov r0, #0x38
    strh r0, [sp, #0x2c]
    ldrh r1, [r10, #8]
    add r0, sp, #0x20
    strh r1, [sp, #0x24]
    ldrh r1, [r10, #0x36]
    strh r1, [sp, #0x26]
    bl ARM7i_02FA0A28
    ldr r5, [sp, #0x40]
    cmp r5, #0
    beq _L02f9f744
    ldrh r0, [r10, #0x16]
    tst r0, #0x8000
    beq _L02f9f744
    add r0, r5, #6
    bl ARM7i_ReadByte_02F97C0C
    str r0, [sp]
    add r0, r5, #7
    bl ARM7i_ReadByte_02F97C0C
    ldr r1, [sp]
    ldr r2, [pc, #0x520]
    add r0, r1, r0, lsl #8
    strh r0, [r2]
_L02f9f744:
    ldrh r1, [r4]
    cmp r1, #0x13
    ldreq r0, [r4, #0x18]
    ldreqh r0, [r0, #0x38]
    cmpeq r0, #1
    bne _L02f9f77c
    ldrh r0, [sp, #0x2a]
    and r0, r0, #9
    cmp r0, #9
    bne _L02f9fc38
    add r1, sp, #0x20
    mov r0, r10
    bl ARM7i_02F9FFE8
    b _L02f9fc38
_L02f9f77c:
    ldrh r0, [sp, #0x2a]
    tst r0, #8
    beq _L02f9fc38
    cmp r1, #0x21
    bne _L02f9f904
    bl ARM7i_02F97A9C
    ldrh r0, [sp, #0x2a]
    and r0, r0, #0x30
    cmp r0, #0x30
    movne r0, #0xc
    strneh r0, [r4, #4]
    movne r0, #0xa
    strneh r0, [r4, #6]
    bne _L02f9f8e0
    ldrh r0, [r10, #0x34]
    cmp r0, #0x3e8
    movhi r0, #0xc
    strhih r0, [r4, #4]
    movhi r0, #1
    strhih r0, [r4, #6]
    bhi _L02f9f8e0
    mov r1, #0
    strh r1, [r4, #4]
    ldrh r0, [sp, #0x2c]
    tst r0, #2
    beq _L02f9f7f8
    ldrh r0, [sp, #0x2a]
    tst r0, #2
    bne _L02f9f7f8
    ldrh r0, [sp, #0x32]
    bl ARM7i_02F96830
_L02f9f7f8:
    ldrh r1, [sp, #0x36]
    mov r0, r11
    bl ARM7i_02F98CC4
    ldrh r0, [r7, #0xc]
    cmp r0, #2
    bne _L02f9f888
    ldr r5, [sp, #0x48]
    cmp r5, #0
    beq _L02f9f874
    add r0, r5, #6
    bl ARM7i_ReadByte_02F97C0C
    str r0, [sp, #4]
    add r0, r5, #7
    bl ARM7i_ReadByte_02F97C0C
    ldr r1, [sp, #4]
    add r0, r1, r0, lsl #8
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    mov r1, #1
    bl ARM7i_SetBeaconPeriod_02F9607C
    ldr r0, [sp, #0x48]
    add r0, r0, #8
    bl ARM7i_ReadByte_02F97C0C
    mov r5, r0
    ldr r0, [sp, #0x48]
    add r0, r0, #9
    bl ARM7i_ReadByte_02F97C0C
    add r1, r5, r0, lsl #8
    ldr r0, [pc, #0x3f4]
    strh r1, [r0]
    b _L02f9f888
_L02f9f874:
    ldr r0, [pc, #0x3ec]
    mov r1, #1
    bl ARM7i_SetBeaconPeriod_02F9607C
    ldr r0, [pc, #0x3dc]
    strh r6, [r0]
_L02f9f888:
    ldr r0, [sp, #0x44]
    add r0, r0, #3
    bl ARM7i_ReadByte_02F97C0C
    bl ARM7i_Set3B8_02F96660
    ldr r0, [sp, #0x44]
    add r0, r0, #2
    bl ARM7i_ReadByte_02F97C0C
    strh r0, [r7, #0x76]
    ldrh r0, [r10, #0x34]
    bl ARM7i_Set3B2_02F96608
    mov r0, #1
    strh r0, [r7, #0x12]
    strh r0, [r7, #0x1a]
    ldrh r0, [r7, #0xc]
    cmp r0, #2
    ldreq r0, [pc, #0x3a0]
    moveq r1, #3
    streqh r1, [r0]
    ldr r1, [pc, #0x398]
    ldrh r0, [r1]
    orr r0, r0, #1
    strh r0, [r1]
_L02f9f8e0:
    ldr r0, [r4, #0x1c]
    add r1, r10, #0x1e
    add r0, r0, #8
    bl ARM7i_CopyThreeHalfwords
    mov r2, #0x25
    mov r0, #2
    mov r1, #1
    strh r2, [r4]
    bl func_037c072c
_L02f9f904:
    ldrh r0, [r7, #0xc]
    cmp r0, #2
    beq _L02f9f91c
    cmp r0, #3
    beq _L02f9f9dc
    b _L02f9fc20
_L02f9f91c:
    ldr r4, [sp, #0x48]
    cmp r4, #0
    beq _L02f9f9dc
    add r0, r4, #6
    bl ARM7i_ReadByte_02F97C0C
    mov r5, r0
    add r0, r4, #7
    bl ARM7i_ReadByte_02F97C0C
    add r0, r5, r0, lsl #8
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    mov r1, r6
    bl ARM7i_SetBeaconPeriod_02F9607C
    ldr r0, [sp, #0x48]
    add r0, r0, #8
    bl ARM7i_ReadByte_02F97C0C
    mov r4, r0
    ldr r0, [sp, #0x48]
    add r0, r0, #9
    bl ARM7i_ReadByte_02F97C0C
    add r1, r4, r0, lsl #8
    ldr r0, [pc, #0x2ec]
    strh r1, [r0]
    ldr r0, [sp, #0x48]
    add r0, r0, #1
    bl ARM7i_ReadByte_02F97C0C
    sub r0, r0, #8
    strh r0, [r7, #0xa0]
    ldrh r0, [r7, #0xa0]
    cmp r0, #0x80
    strhih r6, [r7, #0xa0]
    ldrh r2, [r7, #0xa0]
    cmp r2, #0
    beq _L02f9f9dc
    ldr r0, [sp, #0x48]
    ldr r1, [r7, #0x9c]
    tst r0, #1
    beq _L02f9f9cc
    add r0, r0, #9
    add r2, r2, #2
    bl func_037c7460
    mov r0, #1
    strh r0, [r7, #0xa2]
    b _L02f9f9dc
_L02f9f9cc:
    add r0, r0, #0xa
    add r2, r2, #1
    bl func_037c7460
    strh r6, [r7, #0xa2]
_L02f9f9dc:
    mov r0, r11
    strh r6, [r7, #0x80]
    bl ARM7i_02F98D24
    add r0, r10, #0x2c
    add r11, sp, #0x18
    ldmia r0, {r2, r3}
    stmia r11, {r2, r3}
    ldrh r0, [r7, #0x6e]
    ldr r1, [sp, #0x1c]
    mov r5, r0, lsl #0xa
    ldr r0, [sp, #0x18]
    mov r2, r5
    mov r3, #0
    bl _ll_udiv
    adds r3, r0, #1
    adc r2, r1, r6
    umull r1, r0, r3, r5
    mla r0, r2, r5, r0
    str r0, [sp, #0x1c]
    ldrh r0, [r11, #6]
    ldr r4, [pc, #0x240]
    str r1, [sp, #0x18]
    strh r0, [r4]
    ldrh r0, [r11, #4]
    strh r0, [r4, #-2]
    ldrh r0, [r11, #2]
    strh r0, [r4, #-4]
    ldrh r0, [r11]
    orr r0, r0, #1
    strh r0, [r4, #-6]
    ldrh r0, [r7, #0xc]
    cmp r0, #2
    bne _L02f9fb2c
    ldrh r0, [r7, #0x1a]
    cmp r0, #0
    beq _L02f9fb2c
    ldr r0, [sp, #0x18]
    ldr r1, [sp, #0x1c]
    subs r2, r0, r5
    mov r0, #0
    sbc r0, r1, r0
    str r2, [sp, #0x18]
    str r0, [sp, #0x1c]
    bl func_037c6ec0
    ldrh r3, [r4, #2]
    ldrh r2, [r4, #4]
    ldrh r1, [r4, #6]
    ldrh r11, [r4, #8]
    ldrh r5, [r4, #2]
    strh r3, [sp, #0x10]
    ldrh r3, [r4, #4]
    strh r2, [sp, #0x12]
    ldrh r2, [r4, #6]
    strh r1, [sp, #0x14]
    ldrh r1, [r4, #8]
    strh r5, [sp, #8]
    strh r11, [sp, #0x16]
    strh r3, [sp, #0xa]
    strh r2, [sp, #0xc]
    strh r1, [sp, #0xe]
    bl func_037c6ed4
    ldrh r1, [sp, #0x10]
    ldrh r0, [sp, #8]
    cmp r1, r0
    bhs _L02f9faf0
    ldr r1, [sp, #0x10]
    ldr r0, [sp, #0x18]
    ldr r2, [sp, #0x14]
    b _L02f9fafc
_L02f9faf0:
    ldr r1, [sp, #8]
    ldr r0, [sp, #0x18]
    ldr r2, [sp, #0xc]
_L02f9fafc:
    subs r0, r1, r0
    ldr r1, [sp, #0x1c]
    sbc r1, r2, r1
    ldrh r2, [r8, #0x20]
    mov r0, r0, lsr #0xa
    orr r0, r0, r1, lsl #22
    cmp r0, r2
    ldrlo r1, [pc, #0x158]
    sublo r0, r2, r0
    strloh r0, [r1]
    ldrhs r0, [pc, #0x14c]
    strhsh r6, [r0]
_L02f9fb2c:
    ldrh r0, [r7, #8]
    cmp r0, #0x40
    bne _L02f9fc20
    ldr r1, [sp, #0x44]
    cmp r1, #0
    beq _L02f9fc20
    ldrh r0, [r7, #0xe]
    cmp r0, #1
    bne _L02f9fc20
    add r0, r1, #2
    bl ARM7i_ReadByte_02F97C0C
    ldrh r1, [r7, #0x76]
    cmp r1, r0
    strneh r0, [r7, #0x76]
    strh r6, [r7, #0x8e]
    cmp r0, #0
    bne _L02f9fb8c
    ldr r0, [sp, #0x44]
    add r0, r0, #4
    bl ARM7i_ReadByte_02F97C0C
    tst r0, #1
    ldrneh r0, [r7, #0x8e]
    orrne r0, r0, #1
    strneh r0, [r7, #0x8e]
_L02f9fb8c:
    ldr r0, [sp, #0x44]
    add r0, r0, #4
    bl ARM7i_ReadByte_02F97C0C
    ldr r1, [sp, #0x44]
    and r5, r0, #0xfe
    add r0, r1, #1
    mov r4, r5, lsl #3
    bl ARM7i_ReadByte_02F97C0C
    ldrh r1, [r7, #0x6a]
    add r0, r5, r0
    cmp r1, r5, lsl #3
    sub r0, r0, #3
    blo _L02f9fbfc
    cmp r1, r0, lsl #3
    bhi _L02f9fbfc
    ldr r0, [sp, #0x44]
    sub r4, r1, r4
    add r0, r0, #5
    add r0, r0, r4, lsr #3
    bl ARM7i_ReadByte_02F97C0C
    and r2, r4, #7
    mov r1, #1
    tst r0, r1, lsl r2
    beq _L02f9fbfc
    ldrh r0, [r7, #0x8e]
    orr r0, r0, #2
    strh r0, [r7, #0x8e]
    bl ARM7i_02F9DEEC
_L02f9fbfc:
    ldrh r0, [sb, #0x20]
    cmp r0, #0
    ldreqh r0, [sb, #0x2c]
    cmpeq r0, #0
    ldreqh r0, [r7, #0x8e]
    cmpeq r0, #0
    bne _L02f9fc20
    mov r0, #1
    bl ARM7i_Set354_02F96BCC
_L02f9fc20:
    ldrh r0, [r8, #0x1e]
    mov r0, r0, lsl #0x19
    movs r0, r0, lsr #0x1f
    beq _L02f9fc38
    mov r0, r10
    bl ARM7i_SendProbe_02F9ADC4
_L02f9fc38:
    ldr r2, [sp, #0x3c]
    cmp r2, #0
    beq _L02f9fc50
    ldrh r0, [sp, #0x32]
    mov r1, r10
    bl ARM7i_02FA1904
_L02f9fc50:
    add sp, sp, #0x4c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x0380fff4 /* literal loaded at 0x02f9f648 */
    dcd 0x0480810c /* literal loaded at 0x02f9f738 */
    dcd 0x0380fff0 /* literal loaded at 0x02f9f868, 0x02f9f880, 0x02f9f970 */
    dcd 0x0000ffff /* literal loaded at 0x02f9f874 */
    dcd 0x04808048 /* literal loaded at 0x02f9f8c4 */
    dcd 0x04808038 /* literal loaded at 0x02f9f8d0 */
    dcd 0x048080f6 /* literal loaded at 0x02f9fa2c */
    dcd 0x04808134 /* literal loaded at 0x02f9fb18, 0x02f9fb24 */
}
#endif

#if ARM7I_FUNCTION == 0x02fa0d38
#pragma thumb off
extern void ARM7I_02F98AD8(void);
extern void ARM7I_02F9CD40(void);
extern void ARM7I_02F9F640(void);
extern void ARM7i_02F96F04(void);
extern void ARM7i_02F97A9C(void);
extern void ARM7i_02F9879C(void);
extern void ARM7i_02F98844(void);
extern void ARM7i_02F98BBC(void);
extern void ARM7i_02F98BDC(void);
extern void ARM7i_02F98C78(void);
extern void ARM7i_02F98CA4(void);
extern void ARM7i_02F98CC4(void);
extern void ARM7i_02F98CE4(void);
extern void ARM7i_02F98D24(void);
extern void ARM7i_02F98F18(void);
extern void ARM7i_02F98F64(void);
extern void ARM7i_02F9AC80(void);
extern void ARM7i_02F9DE60(void);
extern void ARM7i_02F9E7B8(void);
extern void ARM7i_02F9EC70(void);
extern void ARM7i_02F9ED04(void);
extern void ARM7i_02F9EDA8(void);
extern void ARM7i_02F9FC7C(void);
extern void ARM7i_02F9FD5C(void);
extern void ARM7i_02F9FF34(void);
extern void ARM7i_02F9FFE8(void);
extern void ARM7i_02FA03BC(void);
extern void ARM7i_02FA0A28(void);
extern void ARM7i_Beacon_02FA0978(void);
extern void ARM7i_CopyThreeHalfwords(void);
extern void ARM7i_EqualThreeHalfwords(void);
extern void ARM7i_Get_02F98E78(void);
extern void func_037c072c(void);
extern void func_037c0a98(void);
extern void func_037c133c(void);
extern void func_037c74b4(void);
/* rom: 0x02fa0d38; 1608 bytes; arm. */
asm void ARM7I_02FA0D38(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x30
    ldr r0, [pc, #0x62c]
    mov r11, #0
    ldr r4, [r0]
    add r10, r4, #0x17c
    ldr r6, [r10, #0x60]
    add r0, r4, #0x300
    ldrh r5, [r0, #0x50]
    cmn r6, #1
    beq _L02fa1368
    ldrh r0, [r6, #0x28]
    tst r0, #1
    ldrne r0, [r4, #0x56c]
    addne r0, r0, #1
    strne r0, [r4, #0x56c]
    ldreq r0, [r4, #0x568]
    addeq r0, r0, #1
    streq r0, [r4, #0x568]
    ldrh r0, [r6, #0x18]
    ldr r2, [r4, #0x564]
    and r1, r0, #0xf0
    mov r0, r1, asr #3
    add r0, r1, r0, lsr #28
    mov r0, r0, asr #4
    sub r0, r0, #1
    add r0, r2, r0
    str r0, [r4, #0x564]
    ldrh r1, [r6, #0x24]
    add r0, r6, #0x2e
    mov r2, r1, lsl #0x1c
    mov r1, r1, lsl #0x18
    mov r8, r2, lsr #0x1e
    mov sb, r1, lsr #0x1c
    bl ARM7i_02F98844
    mov r7, r0
    strh r7, [r6, #0x12]
    cmp r7, #0xff
    bne _L02fa0e20
    cmp r5, #1
    strh r11, [r6, #0x12]
    cmpeq r8, #0
    bne _L02fa1344
    cmp sb, #0
    beq _L02fa0e14
    cmp sb, #4
    beq _L02fa0e08
    cmp sb, #0xb
    bne _L02fa1344
_L02fa0dfc:
    add r0, r6, #0x10
    bl ARM7i_02FA03BC
    b _L02fa1344
_L02fa0e08:
    add r0, r6, #0x10
    bl ARM7i_02F9FF34
    b _L02fa1344
_L02fa0e14:
    add r0, r6, #0x10
    bl ARM7i_02F9FD5C
    b _L02fa1344
_L02fa0e20:
    bl ARM7i_02F98D24
    ldrh r1, [r6, #0x22]
    mov r0, r7, lsl #0x10
    mov r0, r0, lsr #0x10
    and r1, r1, #0xff
    bl ARM7i_02F98BBC
    cmp r8, #0
    bne _L02fa0e70
    ldrh r0, [r6, #0x3a]
    str r0, [sp]
    mov r0, r7
    bl ARM7i_02F98F18
    ldr r1, [sp]
    cmp r1, r0
    ldreq r0, [r4, #0x57c]
    addeq r0, r0, #1
    streq r0, [r4, #0x57c]
    beq _L02fa1344
    mov r0, r7
    bl ARM7i_02F98CE4
_L02fa0e70:
    cmp r5, #1
    beq _L02fa0e88
    cmp r5, #2
    cmpne r5, #3
    beq _L02fa10fc
    b _L02fa1344
_L02fa0e88:
    ldrh r1, [r6, #0x24]
    mov r0, r7, lsl #0x10
    mov r1, r1, lsl #0x13
    mov r0, r0, lsr #0x10
    mov r1, r1, lsr #0x1f
    bl ARM7i_02F98BDC
    cmp r8, #0
    bne _L02fa109c
    cmp sb, #0xc
    bhi _L02fa1344
    add r0, pc, sb, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    /* 13 halfword switch offsets from 0x02fa0ec0, with original alignment. */
    dcd 0x04840024
    dcd 0x04840028
    dcd 0x01b801b4
    dcd 0x04840484
    dcd 0x04840018
    dcd 0x01d401c8
    dcd 0x01d601d8
_L02fa0ed8:
    add r0, r6, #0x10
    bl ARM7I_02F9F640
    b _L02fa1344
    b _L02fa0e14
    ldr r0, [pc, #0x484]
    ldrh r5, [r6, #0x16]
    ldr r7, [r0]
    cmp r5, #0xa
    bls _L02fa1344
    add r0, r7, #0x300
    ldrh r0, [r0, #0x50]
    cmp r0, #1
    bne _L02fa1344
    mov r4, #0x30
    mov r1, r4
    add r0, r6, #0x2e
    bl ARM7i_02F9EDA8
    cmp r0, #0
    bne _L02fa1344
    ldrh r8, [r6, #0x12]
    mov r0, r8
    bl ARM7i_Get_02F98E78
    cmp r0, #0x30
    bhs _L02fa0f6c
    add r0, r6, #0x2e
    mov r1, #0xc0
    bl ARM7i_02F9EDA8
    cmp r0, #0
    bne _L02fa1344
    add r0, r6, #0x2e
    mov r1, #6
    mov r2, #1
    bl ARM7i_02F9EC70
    cmp r0, #0
    beq _L02fa1344
_L02fa0f64:
    bl ARM7i_02F9DE60
    b _L02fa1344
_L02fa0f6c:
    mov r0, r8
    bl ARM7i_Get_02F98E78
    cmp r0, #0x40
    mov r0, r8
    bne _L02fa0f98
    mov r1, r4
    bl ARM7I_02F98AD8
    add r0, r6, #0x2e
    mov r1, #1
    bl ARM7i_02F9AC80
    b _L02fa0fa4
_L02fa0f98:
    bl ARM7i_02F98F64
    cmp r0, #0
    bne _L02fa1344
_L02fa0fa4:
    add r4, sp, #4
    mov r0, #0
    mov r1, r4
    mov r2, #0x2c
    bl func_037c74b4
    add r2, r6, #0x46
    sub r1, r5, #0xa
    mov r0, #0x800
    strh r0, [sp, #0x10]
    str r2, [sp, #4]
    strh r1, [sp, #0xc]
    mov r0, r4
    bl ARM7i_02FA0A28
    ldrh r1, [r6, #0x3c]
    ldr r0, [pc, #0x394]
    tst r1, r0
    bne _L02fa1020
    add r0, r7, #0x300
    ldrh r2, [r0, #0x34]
    cmp r2, #0
    bne _L02fa1008
    mov r0, r1, lsl #0x1b
    mov r0, r0, lsr #0x1f
    cmp r0, #1
    beq _L02fa1020
_L02fa1008:
    cmp r2, #0
    beq _L02fa1028
    ldrh r0, [r6, #0x3c]
    mov r0, r0, lsl #0x1b
    movs r0, r0, lsr #0x1f
    bne _L02fa1028
_L02fa1020:
    mov r1, #0xa
    b _L02fa105c
_L02fa1028:
    mov r0, r8
    bl ARM7i_02F98CA4
    ldrh r0, [sp, #0xe]
    tst r0, #1
    moveq r1, #1
    beq _L02fa105c
    tst r0, #4
    moveq r1, #0x12
    beq _L02fa105c
    ldrh r1, [sp, #0x1a]
    mov r0, r8
    bl ARM7i_02F98CC4
    mov r1, #0
_L02fa105c:
    ldr r2, [sp, #0x20]
    mov r0, r8
    bl ARM7i_02F9E7B8
    cmp r0, #0
    beq _L02fa1344
    b _L02fa0f64
    b _L02fa0e08
_L02fa1078:
    add r0, r6, #0x10
    mov r1, #0
    bl ARM7i_02F9FFE8
    b _L02fa1344
_L02fa1088:
    add r0, r6, #0x10
    bl ARM7i_02F9FC7C
    b _L02fa1344
    b _L02fa0dfc
    b _L02fa133c
_L02fa109c:
    cmp r8, #1
    cmpeq sb, #0xa
    bne _L02fa1344
    ldr r0, [pc, #0x2c4]
    ldrh r4, [r6, #0x12]
    ldr r1, [r0]
    mov r0, r4
    add r5, r1, #0x17c
    bl ARM7i_Get_02F98E78
    cmp r0, #0x40
    bne _L02fa1344
    mov r0, r4
    bl ARM7i_02F98C78
    ldrh r0, [r5, #0x2c]
    cmp r0, #0
    beq _L02fa10e4
    mov r0, #1
    bl ARM7I_02F9CD40
_L02fa10e4:
    ldrh r0, [r5, #0x20]
    cmp r0, #0
    beq _L02fa1344
    mov r0, #0
    bl ARM7I_02F9CD40
    b _L02fa1344
_L02fa10fc:
    cmp r8, #0
    bne _L02fa1344
    cmp sb, #0xc
    bhi _L02fa1344
    add r0, pc, sb, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    /* 13 halfword switch offsets from 0x02fa111c, with original alignment. */
    dcd 0x001c0228
    dcd 0x01180228
    dcd 0x02140228
    dcd 0x02280228
    dcd 0x02280018
    dcd 0x021c0218
    dcd 0x021e0220
    b _L02fa0ed8
    ldr r0, [pc, #0x234]
    ldr r0, [r0]
    add r5, r0, #0x344
    ldrh r1, [r5, #0xc]
    add r0, r0, #4
    cmp r1, #2
    add r4, r0, #0x400
    beq _L02fa1160
    cmp r1, #3
    bne _L02fa1344
_L02fa1160:
    ldrh r0, [r4]
    cmp r0, #0x51
    bne _L02fa1344
    ldr r0, [r4, #0x18]
    add r1, r6, #0x2e
    add r0, r0, #0x10
    bl ARM7i_EqualThreeHalfwords
    cmp r0, #0
    beq _L02fa1344
    bl ARM7i_02F97A9C
    ldrh r0, [r6, #0x3e]
    cmp r0, #0
    bne _L02fa11d8
    ldrh r1, [r6, #0x40]
    ldr r0, [pc, #0x1dc]
    and r0, r1, r0
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    bl ARM7i_02F96F04
    ldrh r0, [r5, #0x6a]
    bl ARM7i_02F9ED04
    add r0, r5, #0x82
    add r1, r6, #0x2e
    bl ARM7i_CopyThreeHalfwords
    add r0, r6, #0x2e
    bl ARM7i_02F9879C
    strh r0, [r5, #0x88]
    ldrh r0, [r5, #0x88]
    mov r1, #0x40
    bl ARM7I_02F98AD8
_L02fa11d8:
    ldrh r0, [r6, #0x3e]
    cmp r0, #0
    ldr r0, [r4, #0x1c]
    movne r1, #0xc
    strneh r1, [r0, #4]
    ldrneh r1, [r6, #0x3e]
    ldrne r0, [r4, #0x1c]
    strneh r1, [r0, #6]
    bne _L02fa1210
    strh r11, [r0, #4]
    ldr r1, [r4, #0x1c]
    mov r0, #0x40
    strh r11, [r1, #6]
    bl func_037c133c
_L02fa1210:
    ldrh r1, [r5, #0x6a]
    ldr r0, [r4, #0x1c]
    mov r2, #0x53
    strh r1, [r0, #8]
    mov r0, #2
    mov r1, #3
_L02fa1228:
    strh r2, [r4]
    bl func_037c072c
    b _L02fa1344
    ldr r0, [pc, #0x138]
    ldr r0, [r0]
    add r5, r0, #0x344
    ldrh r1, [r5, #0xc]
    add r0, r0, #4
    cmp r1, #2
    add r4, r0, #0x400
    beq _L02fa125c
    cmp r1, #3
    bne _L02fa1344
_L02fa125c:
    ldrh r0, [r4]
    cmp r0, #0x61
    bne _L02fa1344
    ldr r0, [r4, #0x18]
    add r1, r6, #0x2e
    add r0, r0, #0x10
    bl ARM7i_EqualThreeHalfwords
    cmp r0, #0
    beq _L02fa1344
    bl ARM7i_02F97A9C
    ldrh r0, [r6, #0x3e]
    cmp r0, #0
    bne _L02fa12dc
    ldrh r1, [r6, #0x40]
    ldr r0, [pc, #0xe0]
    and r0, r1, r0
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    bl ARM7i_02F96F04
    ldrh r0, [r5, #0x6a]
    bl ARM7i_02F9ED04
    add r0, r5, #0x82
    add r1, r6, #0x2e
    bl ARM7i_CopyThreeHalfwords
    add r0, r6, #0x2e
    bl ARM7i_02F9879C
    strh r0, [r5, #0x88]
    ldrh r0, [r5, #0x88]
    mov r1, #0x40
    bl ARM7I_02F98AD8
    mov r0, #0x40
    bl func_037c133c
_L02fa12dc:
    ldrh r0, [r6, #0x3e]
    cmp r0, #0
    ldr r0, [r4, #0x1c]
    movne r1, #0xc
    strneh r1, [r0, #4]
    ldrneh r1, [r6, #0x3e]
    ldrne r0, [r4, #0x1c]
    strneh r1, [r0, #6]
    bne _L02fa1314
    strh r11, [r0, #4]
    ldr r1, [r4, #0x1c]
    mov r0, #0x40
    strh r11, [r1, #6]
    bl func_037c133c
_L02fa1314:
    ldrh r1, [r5, #0x6a]
    ldr r0, [r4, #0x1c]
    mov r2, #0x63
    strh r1, [r0, #8]
    mov r0, #2
    mov r1, #4
    b _L02fa1228
    b _L02fa1078
    b _L02fa1088
    b _L02fa0dfc
_L02fa133c:
    add r0, r6, #0x10
    bl ARM7i_Beacon_02FA0978
_L02fa1344:
    mov r1, r6
    add r0, r10, #0x60
    bl func_037c0a98
    ldrh r0, [r10, #0x68]
    cmp r0, #0
    beq _L02fa1368
    mov r0, #1
    mov r1, #7
    bl func_037c072c
_L02fa1368:
    add sp, sp, #0x30
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x0380fff4 /* literal loaded at 0x02fa0d40, 0x02fa0ee8, 0x02fa10a8, 0x02fa1138, 0x02fa1234 */
    dcd 0x0000ffc2 /* literal loaded at 0x02fa0fdc */
    dcd 0x00000fff /* literal loaded at 0x02fa1198, 0x02fa1294 */
}
#endif

#if ARM7I_FUNCTION == 0x02fa1380
#pragma thumb off
extern void ARM7i_02F97F2C(void);
extern void ARM7i_CopyThreeHalfwords(void);
extern void ARM7i_EqualThreeHalfwords(void);
extern void func_037c072c(void);
extern void func_037c0a00(void);
extern void func_037c0a98(void);
extern void func_037c0b18(void);
extern void func_037c3bc8(void);
extern void func_037c7358(void);
extern void func_037c7460(void);
/* rom: 0x02fa1380; 1304 bytes; arm. */
asm void ARM7I_02FA1380(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x24
    ldr r7, [pc, #0x4f8]
    ldr r1, [r7]
    add r0, r1, #0x17c
    ldr r8, [r0, #0x6c]
    str r0, [sp, #0xc]
    mvn r0, #0
    str r0, [sp, #0x10]
    cmp r8, r0
    beq _L02fa187c
    add r0, r1, #0x300
    ldrh r0, [r0, #0x4c]
    cmp r0, #0x40
    bne _L02fa1850
    ldrh r1, [r8, #0x20]
    ldr r0, [pc, #0x4c4]
    cmp r1, r0
    bhi _L02fa1850
    ldrh r4, [r8, #0x24]
    add r0, sp, #0x14
    tst r4, #0x100
    beq _L02fa13f4
    add r1, r8, #0x34
    bl ARM7i_CopyThreeHalfwords
    tst r4, #0x200
    bne _L02fa1850
    add r0, sp, #0x1a
    b _L02fa1410
_L02fa13f4:
    add r1, r8, #0x28
    bl ARM7i_CopyThreeHalfwords
    tst r4, #0x200
    add r0, sp, #0x1a
    beq _L02fa1410
    add r1, r8, #0x34
    b _L02fa1414
_L02fa1410:
    add r1, r8, #0x2e
_L02fa1414:
    bl ARM7i_CopyThreeHalfwords
    ldrh r0, [r8, #0x3a]
    tst r4, #0x400
    strh r0, [sp, #0x20]
    beq _L02fa163c
    ldrh r0, [r8, #0x3a]
    mov r0, r0, lsl #0x1c
    movs r0, r0, lsr #0x1c
    bne _L02fa163c
    ldr r0, [r7]
    mvn r10, #0
    add r0, r0, #0xe8
    add r5, r0, #0x400
    mov r4, #0
    b _L02fa1558
_L02fa1450:
    mov r0, #0x18
    mul r6, r4, r0
    ldrh r0, [r5, r6]
    add sb, r5, r6
    cmp r0, #0
    beq _L02fa1550
    add r1, sp, #0x14
    add r0, sb, #4
    bl ARM7i_EqualThreeHalfwords
    cmp r0, #0
    beq _L02fa1554
    add r1, sp, #0x1a
    add r0, sb, #0xa
    bl ARM7i_EqualThreeHalfwords
    cmp r0, #0
    beq _L02fa1554
    ldrh r0, [sp, #0x20]
    ldrh r1, [sb, #0x10]
    mov r0, r0, lsl #0x10
    mov r2, r0, lsr #0x14
    mov r0, r1, lsl #0x10
    cmp r2, r0, lsr #20
    bne _L02fa1554
    ldrh r0, [r8, #0x18]
    mov r1, r1, lsl #0x1c
    and r2, r0, #0xf0
    mov r0, r2, asr #3
    add r0, r2, r0, lsr #28
    mov r4, r0, asr #4
    subs r0, r4, r1, lsr #28
    beq _L02fa1850
    tst r0, #0x80000000
    bne _L02fa1850
    mov r0, sb
    ldr r5, [r0, #0x14]
    ldrh r0, [r8, #0x20]
    ldrh r3, [r5, #0x20]
    sub r0, r0, r3
    subs r6, r0, #0x18
    beq _L02fa1850
    tst r6, #0x80000000
    bne _L02fa1850
    add r0, r8, #0x3c
    add r1, r5, #0x3c
    mov r2, r6
    add r0, r0, r3
    add r1, r1, r3
    bl func_037c7460
    ldrh r1, [r5, #0x20]
    mov r0, r6, lsl #0x10
    add r0, r1, r0, lsr #16
    strh r0, [r5, #0x20]
    ldrh r1, [sb, #0x10]
    mov r0, r4, lsl #0x10
    mov r0, r0, lsr #0x10
    bic r1, r1, #0xf
    and r0, r0, #0xf
    orr r0, r1, r0
    strh r0, [sb, #0x10]
    ldr r1, [r7]
    ldr r0, [r1, #0x564]
    add r0, r0, r4
    str r0, [r1, #0x564]
    b _L02fa1850
_L02fa1550:
    mov r10, r4
_L02fa1554:
    add r4, r4, #1
_L02fa1558:
    cmp r4, #3
    blo _L02fa1450
    ldr r0, [sp, #0x10]
    cmp r10, r0
    beq _L02fa1850
    ldr r0, [r7]
    ldr r1, [pc, #0x318]
    add r0, r0, #0x188
    bl func_037c0a00
    movs r4, r0
    beq _L02fa1630
    mov r0, #0x18
    mul r6, r10, r0
    add sb, r5, r6
    add r0, sp, #0x14
    add r1, sb, #4
    mov r2, #0x10
    bl func_037c7460
    mov r0, #5
    strh r0, [r5, r6]
    mov r0, sb
    str r4, [r0, #0x14]
    ldrh r2, [r8, #0x20]
    add r0, r8, #0x18
    add r1, r4, #0x18
    add r2, r2, #0xc
    bl func_037c7460
    ldr r0, [r7]
    ldr r0, [r0, #0x30c]
    bl func_037c7358
    ldrh r1, [r4, #0x18]
    ldrh r0, [sb, #0x10]
    and r1, r1, #0xf0
    bic r3, r0, #0xf
    mov r0, r1, asr #3
    add r0, r1, r0, lsr #28
    mov r1, r0, asr #4
    mov r2, r1, lsl #0x10
    mov r2, r2, lsr #0x10
    and r2, r2, #0xf
    orr r2, r3, r2
    strh r2, [sb, #0x10]
    ldr r3, [r7]
    ldr r2, [r3, #0x564]
    add r0, r2, r0, asr #4
    str r0, [r3, #0x564]
    ldrh r0, [r8, #0x20]
    sub r0, r0, #0x18
    strh r0, [r4, #0x20]
    ldrh r0, [r4, #0x20]
    bl func_037c3bc8
    mov r1, sb
    strh r0, [r1, #2]
    b _L02fa1850
_L02fa1630:
    mov r0, #4
    bl ARM7i_02F97F2C
    b _L02fa1850
_L02fa163c:
    ldr r6, [r7]
    ldrh r1, [r8, #0x20]
    add r0, r6, #0xe8
    sub r1, r1, #0x18
    strh r1, [r8, #0x20]
    add r4, r0, #0x400
    mov r10, #0
    b _L02fa16fc
_L02fa165c:
    mov r0, #0x18
    mul r0, r10, r0
    str r0, [sp]
    add r5, r4, r0
    ldrh r0, [r4, r0]
    cmp r0, #0
    beq _L02fa16f8
    add r0, r5, #4
    add r1, sp, #0x14
    bl ARM7i_EqualThreeHalfwords
    cmp r0, #0
    beq _L02fa16f8
    add r0, r5, #0xa
    add r1, sp, #0x1a
    bl ARM7i_EqualThreeHalfwords
    cmp r0, #0
    beq _L02fa16f8
    ldrh r0, [r5, #0x10]
    ldrh r2, [sp, #0x20]
    mov r0, r0, lsl #0x10
    mov r1, r2, lsl #0x10
    mov r1, r1, lsr #0x14
    cmp r1, r0, lsr #20
    bne _L02fa16f8
    ldr r0, [sp]
    add r1, r4, r0
    ldrh r0, [r1, #0x10]
    sub r11, r0, r2
    tst r11, #0x80000000
    bne _L02fa1850
    ldrh r0, [r1, #2]
    ldrh r1, [r8, #0x20]
    mul r0, r11, r0
    str r0, [sp, #8]
    subs sb, r1, r0
    beq _L02fa1850
    tst sb, #0x80000000
    beq _L02fa1704
    b _L02fa1850
_L02fa16f8:
    add r10, r10, #1
_L02fa16fc:
    cmp r10, #3
    blo _L02fa165c
_L02fa1704:
    cmp r10, #3
    beq _L02fa1850
    mov r0, #0x18
    mul r5, r10, r0
    add r0, r4, r5
    ldr r0, [r0, #0x14]
    ldr r2, [pc, #0x170]
    add r10, r0, #0x10
    ldrh r1, [r10, #0x10]
    add r0, r1, sb
    str r0, [sp, #4]
    cmp r0, r2
    bls _L02fa1750
    add r0, r6, #0x188
    sub r1, r10, #0x10
    bl func_037c0a98
    mov r0, #0
    strh r0, [r4, r5]
    b _L02fa1850
_L02fa1750:
    ldr r0, [sp, #8]
    add r2, r8, #0x3c
    add r0, r2, r0
    add r2, r10, #0x2c
    add r1, r2, r1
    add r2, sb, #1
    bl func_037c7460
    ldr r0, [sp, #4]
    add r1, r4, r5
    strh r0, [r10, #0x10]
    ldrh r2, [r8, #0x18]
    ldrh r0, [r1, #0x10]
    and r3, r2, #0xf0
    mov r2, r3, asr #3
    add r2, r3, r2, lsr #28
    rsb r3, r11, r2, asr #4
    mov r3, r3, lsl #0x10
    mov r4, r0, lsl #0x1c
    mov r3, r3, lsr #0x10
    add r3, r3, r4, lsr #28
    mov r3, r3, lsl #0x10
    mov r3, r3, lsr #0x10
    bic r4, r0, #0xf
    and r0, r3, #0xf
    orr r0, r4, r0
    strh r0, [r1, #0x10]
    ldr r3, [r7]
    ldr r0, [r3, #0x564]
    add r0, r0, r2, asr #4
    str r0, [r3, #0x564]
    ldrh r0, [r8, #0x18]
    tst r0, #0x100
    bne _L02fa1850
    mov r0, #0
    strh r0, [r1]
    ldrh r0, [r10, #8]
    bic r0, r0, #0xf0
    add r0, r0, #0x10
    strh r0, [r10, #8]
    ldrh r0, [r10, #0x10]
    add r0, r0, #0x18
    strh r0, [r10, #0x10]
    ldrh r0, [r10, #8]
    ands r0, r0, #0xf
    beq _L02fa182c
    cmp r0, #8
    add r0, r6, #0x188
    bne _L02fa1848
    add r1, r6, #0x1c4
    sub r2, r10, #0x10
    bl func_037c0b18
    mov r0, #2
    mov r1, #6
_L02fa1824:
    bl func_037c072c
    b _L02fa1850
_L02fa182c:
    add r0, r6, #0x188
    add r1, r6, #0x1dc
    sub r2, r10, #0x10
    bl func_037c0b18
    mov r0, #1
    mov r1, #7
    b _L02fa1824
_L02fa1848:
    sub r1, r10, #0x10
    bl func_037c0a98
_L02fa1850:
    ldr r0, [sp, #0xc]
    mov r1, r8
    add r0, r0, #0x6c
    bl func_037c0a98
    ldr r0, [sp, #0xc]
    ldrh r0, [r0, #0x74]
    cmp r0, #0
    beq _L02fa187c
    mov r0, #2
    mov r1, #9
    bl func_037c072c
_L02fa187c:
    add sp, sp, #0x24
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x0380fff4 /* literal loaded at 0x02fa1388 */
    dcd 0x000005fc /* literal loaded at 0x02fa13c0 */
    dcd 0x00000622 /* literal loaded at 0x02fa1570 */
    dcd 0x000005e4 /* literal loaded at 0x02fa171c */
}
#endif

#if ARM7I_FUNCTION == 0x02fa3574
#pragma thumb off
extern void ARM7i_02FA2250(void);
/* rom: 0x02fa3574; 144 bytes; arm. */
asm void ARM7I_02FA3574(void)
{
    stmfd sp!, {r4, lr}
    ldr r4, [pc, #0x80]
    ldr r2, [r4, #0x10]
    cmp r2, #0
    ldrne lr, [r4, #0xc]
    cmpne lr, #0
    beq _L02fa35f8
    mov ip, #0
    b _L02fa35a8
_L02fa3598:
    ldr r1, [r2, ip, lsl #4]
    cmp r0, r1
    beq _L02fa35b0
    add ip, ip, #1
_L02fa35a8:
    cmp ip, lr
    blt _L02fa3598
_L02fa35b0:
    cmp ip, lr
    beq _L02fa35f8
    sub r0, lr, #1
    cmp ip, r0
    beq _L02fa35e4
    ldr r3, [r4, #0x10]
    sub r0, lr, ip
    sub r2, r0, #1
    add r1, ip, #1
    add r0, r3, ip, lsl #4
    add r1, r3, r1, lsl #4
    mov r2, r2, lsl #4
    bl ARM7i_02FA2250
_L02fa35e4:
    ldr r1, [r4, #0xc]
    mov r0, #1
    sub r1, r1, #1
    str r1, [r4, #0xc]
    str r0, [r4, #0x2c]
_L02fa35f8:
    ldmia sp!, {r4, lr}
    bx lr
    dcd 0x02fd40cc /* literal loaded at 0x02fa3578 */
}
#endif

#if ARM7I_FUNCTION == 0x02fa37e0
#pragma thumb off
extern char *ARM7I_02FA9B88(void *, char *, int *);
extern void ARM7i_02FA2074(void);
extern void ARM7i_AddKey_02FA34C0(void);
extern void ARM7i_Alloc_02FA2150(void);
extern void ARM7i_Free_02FA21E0(void);
extern void _ll_udiv(void);
extern void func_037c55cc(void);
extern void func_037c66d8(void);
extern void func_037c67bc(void);
extern void func_037c70d4(void);
extern void func_037c7668(void);
/* rom: 0x02fa37e0; 912 bytes; arm. */
asm void ARM7I_02FA37E0(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x14
    ldr r5, [pc, #0x368]
    mov r1, #0
    ldr r0, [r5, #4]
    mov r2, r1
    ldr r11, [r0]
    mov r3, r1
    ldr r4, [pc, #0x354]
    mov r0, #5
    bl ARM7i_AddKey_02FA34C0
    b _L02fa3b28
_L02fa3810:
    ldr r6, [r11, #0xf8]
    cmp r2, #0
    beq _L02fa3910
    ldr r1, [r4]
    add r0, r1, #0x2000
    ldr r0, [r0, #0x28c]
    cmp r0, #0
    bne _L02fa3910
    ldr r0, [r5]
    cmp r0, r2
    beq _L02fa3910
    add r0, r1, #0x260
    add r0, r0, #0x2000
    bl func_037c67bc
    ldr r0, [r4]
    add r0, r0, #0x2000
    ldr r0, [r0, #0x28c]
    cmp r0, #0
    bne _L02fa3910
    add r0, sp, #8
    bl ARM7i_02FA2074
    ldr r8, [r5, #0x14]
    ldr r0, [sp, #8]
    ldr r2, [r8]
    ldr r1, [r8, #4]
    sub r7, r2, r0
    ldr r0, [sp, #0xc]
    ldr lr, [pc, #0x2dc]
    subs ip, r1, r0
    addmi r0, ip, #0x240
    submi r7, r7, #1
    addmi ip, r0, #0xf4000
    cmp r7, #0
    addlt r0, ip, #0x240
    addlt ip, r0, #0xf4000
    mov r3, #0
    mov r0, r3
    umull r10, sb, ip, lr
    mla sb, ip, r0, sb
    mov r1, ip, asr #0x1f
    mla sb, r1, lr, sb
    mov r0, r10, lsr #6
    mov r2, #0x3e8
    mov r1, sb, lsr #6
    orr r0, r0, sb, lsl #26
    movlt r7, #0
    str r8, [r5]
    bl _ll_udiv
    str r8, [sp]
    ldr lr, [pc, #0x288]
    mov r8, r7, asr #0x1f
    umull r10, sb, r7, lr
    mla sb, r8, lr, sb
    ldr r2, [r4]
    mov ip, r0
    add r0, r2, #0x260
    mov r2, r10, lsr #6
    orr r2, r2, sb, lsl #26
    adds r7, ip, r2
    adc r2, r1, sb, lsr #6
    ldr r3, [pc, #0x260]
    add r0, r0, #0x2000
    mov r1, r7
    bl func_037c66d8
_L02fa3910:
    ldr r0, [r4]
    mov r7, #1
    add r0, r0, #0x234
    add r1, sp, #0x10
    mov r2, r7
    add r0, r0, #0x1000
    bl func_037c55cc
    cmp r0, #0
    beq _L02fa3b28
    ldr r1, [sp, #0x10]
    add r0, r1, #1
    cmp r0, #0x10
    bhi _L02fa3b24
    add r0, pc, r0, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    /* 17 halfword switch offsets from 0x02fa3954, with original alignment. */
    dcd 0x01d00020
    dcd 0x0084002c
    dcd 0x01d400e0
    dcd 0x01d00028
    dcd 0x01d401d4
    dcd 0x01d0018c
    dcd 0x00840084
    dcd 0x00840084
    dcd 0x00820084
_L02fa3974:
    str r7, [r5, #0x28]
    b _L02fa3b28
    b _L02fa3974
    cmp r6, #0
    beq _L02fa3b28
    mov r6, #0
    str r6, [r5, #0x2c]
    b _L02fa39c8
_L02fa3994:
    ldr r1, [r5, #0x10]
    ldr r0, [r1, r6, lsl #4]
    cmp r0, #1
    bne _L02fa39c4
    add r3, r1, r6, lsl #4
    ldmib r3, {r1, r2}
    ldr r3, [r3, #0xc]
    mov lr, pc
    bx r3
    ldr r0, [r5, #0x2c]
    cmp r0, #0
    bne _L02fa3b28
_L02fa39c4:
    add r6, r6, #1
_L02fa39c8:
    ldr r0, [r5, #0xc]
    cmp r6, r0
    blt _L02fa3994
    b _L02fa3b28
    ldr r0, [r4]
    mov r6, #0
    add r0, r0, #0x2000
    str r1, [r0, #0x9c]
    str r6, [r5, #0x2c]
    b _L02fa3a24
_L02fa39f0:
    ldr r1, [r5, #0x10]
    ldr r0, [r1, r6, lsl #4]
    cmp r0, #2
    bne _L02fa3a20
    add r3, r1, r6, lsl #4
    ldmib r3, {r1, r2}
    ldr r3, [r3, #0xc]
    mov lr, pc
    bx r3
    ldr r0, [r5, #0x2c]
    cmp r0, #0
    bne _L02fa3b28
_L02fa3a20:
    add r6, r6, #1
_L02fa3a24:
    ldr r0, [r5, #0xc]
    cmp r6, r0
    blt _L02fa39f0
    b _L02fa3b28
    mov r7, #0x18
    mov r0, r7
    bl ARM7i_Alloc_02FA2150
    movs r6, r0
    beq _L02fa3ac4
    ldr r0, [r5]
    cmp r0, #0
    beq _L02fa3abc
    mov r1, r6
    mov r2, r7
    bl func_037c7668
    mov r7, #0
    ldr r10, [r5]
    ldr r0, [r5, #0x14]
    mov sb, r7
    b _L02fa3aa0
_L02fa3a74:
    ldr r8, [r0, #0x14]
    cmp r0, r10
    bne _L02fa3a98
    cmp sb, #0
    streq r8, [r5, #0x14]
    strne r8, [sb, #0x14]
    bl ARM7i_Free_02FA21E0
    add r7, r7, #1
    b _L02fa3a9c
_L02fa3a98:
    mov sb, r0
_L02fa3a9c:
    mov r0, r8
_L02fa3aa0:
    cmp r0, #0
    bne _L02fa3a74
    ldr r0, [r6, #8]
    ldr r1, [r6, #0xc]
    ldr r2, [r6, #0x10]
    mov lr, pc
    bx r2
_L02fa3abc:
    mov r0, r6
    bl ARM7i_Free_02FA21E0
_L02fa3ac4:
    mov r0, #0
    str r0, [r5]
    ldr r0, [r4]
    add r1, r0, #0x2000
    mov r0, #0
    str r0, [r1, #0x28c]
    b _L02fa3b28
    ldr r1, [r4]
    ldr r0, [pc, #0x80]
    add r1, r1, #0xa0
    mov r3, #0
    add r2, sp, #4
    add r1, r1, #0x2000
    str r3, [sp, #4]
    bl ARM7I_02FA9B88
    cmp r0, #0
    bne _L02fa3b1c
    ldr r1, [sp, #4]
    cmp r1, #1
    beq _L02fa3b1c
    cmp r1, #2
    bne _L02fa3b28
_L02fa3b1c:
    bl ARM7i_Free_02FA21E0
    b _L02fa3b28
_L02fa3b24:
    bl func_037c70d4
_L02fa3b28:
    ldr r0, [r5, #0x28]
    cmp r0, #0
    bne _L02fa3b4c
    ldr r2, [r5, #0x14]
    cmp r2, #0
    bne _L02fa3810
    ldr r0, [r5, #0xc]
    cmp r0, #0
    bgt _L02fa3810
_L02fa3b4c:
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fd40cc /* literal loaded at 0x02fa37e8 */
    dcd 0x02fcbba0 /* literal loaded at 0x02fa3800 */
    dcd 0x000082ea /* literal loaded at 0x02fa387c */
    dcd 0x01ff6210 /* literal loaded at 0x02fa38d4 */
    dcd 0x02fa3c08 /* literal loaded at 0x02fa3900 */
    dcd 0x02fd40d0 /* literal loaded at 0x02fa3ae4 */
}
#endif

#if ARM7I_FUNCTION == 0x02fa3c7c
#pragma thumb off
extern void func_037c494c(void);
/* rom: 0x02fa3c7c; 144 bytes; arm. */
asm void ARM7I_02FA3C7C(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov r10, r0
    cmp r1, #0
    ldr r7, [sp, #0x28]
    mov sb, r2
    mov r8, r3
    mov r5, r10
    add r6, r10, r1
    moveq r0, #0
    beq _L02fa3cfc
    mov r4, #0
    b _L02fa3ce8
_L02fa3cac:
    ldr r2, [pc, #0x50]
    cmp r7, #0
    ldreq r2, [pc, #0x4c]
    sub r11, r6, r5
    ldrb r3, [sb, r4]
    mov r0, r5
    mov r1, r11
    bl func_037c494c
    cmp r0, #0
    blt _L02fa3cdc
    cmp r0, r11
    blt _L02fa3ce0
_L02fa3cdc:
    b _L02fa3cf0
_L02fa3ce0:
    add r5, r5, r0
    add r4, r4, #1
_L02fa3ce8:
    cmp r4, r8
    blo _L02fa3cac
_L02fa3cf0:
    mov r0, #0
    strb r0, [r6, #-1]
    sub r0, r5, r10
_L02fa3cfc:
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fcbbfc /* literal loaded at 0x02fa3cac */
    dcd 0x02fcbc04 /* literal loaded at 0x02fa3cb4 */
}
#endif


#if ARM7I_FUNCTION == 0x02fa44d0
#pragma thumb off
extern void ARM7i_02FA4370(void);
extern void ARM7i_02FA4420(void);
extern void func_037c7798(void);
/* rom: 0x02fa44d0; 1128 bytes; arm. */
asm void ARM7I_02FA44D0(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov r8, r1
    mov r7, r0
    mov r4, r2
    cmp r8, #1
    mov r11, #2
    mov r6, #1
    mov r5, #0
    blo _L02fa470c
    ldrb r1, [r7]
    cmp r1, #0x30
    bne _L02fa470c
    mov r0, #0x10
    str r11, [r4]
    str r0, [r4, #4]
    str r0, [r4, #8]
    cmp r8, #0
    str r6, [r4, #0xc]
    str r5, [r4, #0x10]
    str r5, [r4, #0x18]
    str r5, [r4, #0x14]
    str r5, [r4, #0x1c]
    subeq r0, r5, #1
    beq _L02fa4918
    cmp r8, #4
    sublo r0, r5, #1
    blo _L02fa4918
    cmp r1, #0x30
    ldreqb r1, [r7, #1]
    subeq r0, r8, #2
    cmpeq r1, r0
    ldreqb r1, [r7, #3]
    ldreqb r0, [r7, #2]
    orreq r0, r0, r1, lsl #8
    moveq r0, r0, lsl #0x10
    moveq r0, r0, lsr #0x10
    cmpeq r0, #1
    mvnne r0, #0
    bne _L02fa4918
    sub sb, r8, #4
    cmp sb, #4
    add r10, r7, #4
    blt _L02fa4594
    mov r0, r10
    bl ARM7i_02FA4420
    str r0, [r4, #8]
    add r10, r10, #4
    sub sb, sb, #4
    b _L02fa45a0
_L02fa4594:
    cmp sb, #0
    subgt r0, r5, #1
    bgt _L02fa4918
_L02fa45a0:
    cmp sb, #2
    blt _L02fa4604
    ldrb r1, [r10, #1]
    ldrb r0, [r10], #2
    mov r8, #0
    orr r0, r0, r1, lsl #8
    mov r0, r0, lsl #0x10
    str r8, [r4, #4]
    movs r7, r0, lsr #0x10
    sub sb, sb, #2
    beq _L02fa45d4
    cmp sb, r7, lsl #2
    bge _L02fa45f8
_L02fa45d4:
    b _L02fa4644
_L02fa45d8:
    mov r0, r10
    bl ARM7i_02FA4420
    ldr r1, [r4, #4]
    add r10, r10, #4
    orr r0, r1, r0
    str r0, [r4, #4]
    sub sb, sb, #4
    add r8, r8, #1
_L02fa45f8:
    cmp r8, r7
    blt _L02fa45d8
    b _L02fa4610
_L02fa4604:
    cmp sb, #1
    mvneq r0, #0
    beq _L02fa4918
_L02fa4610:
    cmp sb, #2
    blt _L02fa46a8
    ldrb r1, [r10, #1]
    ldrb r0, [r10], #2
    mov r8, #0
    orr r0, r0, r1, lsl #8
    mov r0, r0, lsl #0x10
    str r8, [r4, #0xc]
    movs r7, r0, lsr #0x10
    sub sb, sb, #2
    beq _L02fa4644
    cmp sb, r7, lsl #2
    bge _L02fa469c
_L02fa4644:
    mvn r0, #0
    b _L02fa4918
_L02fa464c:
    ldr r1, [pc, #0x2cc]
    mov r0, r10
    mov r2, #4
    bl func_037c7798
    cmp r0, #0
    moveq r1, r6
    beq _L02fa4684
    ldr r1, [pc, #0x2b4]
    mov r0, r10
    mov r2, #4
    bl func_037c7798
    mov r1, r11
    cmp r0, #0
    movne r1, r5
_L02fa4684:
    ldr r0, [r4, #0xc]
    add r10, r10, #4
    orr r0, r0, r1
    str r0, [r4, #0xc]
    sub sb, sb, #4
    add r8, r8, #1
_L02fa469c:
    cmp r8, r7
    blt _L02fa464c
    b _L02fa46b4
_L02fa46a8:
    cmp sb, #1
    mvneq r0, #0
    beq _L02fa4918
_L02fa46b4:
    cmp sb, #2
    ldrgeb r1, [r10, #1]
    ldrgeb r0, [r10], #2
    subge sb, sb, #2
    orrge r0, r0, r1, lsl #8
    movge r0, r0, lsl #0x10
    movge r0, r0, lsr #0x10
    strge r0, [r4, #0x10]
    cmp sb, #2
    blt _L02fa4708
    ldrb r2, [r10, #1]
    ldrb r0, [r10]
    sub r1, sb, #2
    orr r0, r0, r2, lsl #8
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    str r0, [r4, #0x14]
    cmp r1, r0, lsl #4
    add r0, r10, #2
    strlt r5, [r4, #0x14]
    strge r0, [r4, #0x18]
_L02fa4708:
    b _L02fa4914
_L02fa470c:
    mov r0, #8
    str r6, [r4]
    str r0, [r4, #4]
    str r0, [r4, #8]
    cmp r8, #0
    str r6, [r4, #0xc]
    str r5, [r4, #0x10]
    str r5, [r4, #0x18]
    str r5, [r4, #0x14]
    str r5, [r4, #0x1c]
    subeq r0, r5, #1
    beq _L02fa4918
    cmp r8, #8
    sublo r0, r5, #1
    blo _L02fa4918
    ldrb r0, [r7]
    cmp r0, #0xdd
    ldreqb r1, [r7, #1]
    subeq r0, r8, #2
    cmpeq r1, r0
    bne _L02fa4790
    ldr r1, [pc, #0x1c0]
    mov r2, #4
    add r0, r7, #2
    bl func_037c7798
    cmp r0, #0
    ldreqb r1, [r7, #7]
    ldreqb r0, [r7, #6]
    orreq r0, r0, r1, lsl #8
    moveq r0, r0, lsl #0x10
    moveq r0, r0, lsr #0x10
    cmpeq r0, #1
    beq _L02fa4794
_L02fa4790:
    b _L02fa4644
_L02fa4794:
    sub sb, r8, #8
    cmp sb, #4
    add r10, r7, #8
    blt _L02fa47bc
    mov r0, r10
    bl ARM7i_02FA4370
    str r0, [r4, #8]
    add r10, r10, #4
    sub sb, sb, #4
    b _L02fa47cc
_L02fa47bc:
    cmp sb, #0
    movgt r0, #4
    subgt r0, r0, #5
    bgt _L02fa4918
_L02fa47cc:
    cmp sb, #2
    blt _L02fa4830
    ldrb r1, [r10, #1]
    ldrb r0, [r10], #2
    mov r8, #0
    orr r0, r0, r1, lsl #8
    mov r0, r0, lsl #0x10
    str r8, [r4, #4]
    movs r7, r0, lsr #0x10
    sub sb, sb, #2
    beq _L02fa4800
    cmp sb, r7, lsl #2
    bge _L02fa4824
_L02fa4800:
    b _L02fa4644
_L02fa4804:
    mov r0, r10
    bl ARM7i_02FA4370
    ldr r1, [r4, #4]
    add r10, r10, #4
    orr r0, r1, r0
    str r0, [r4, #4]
    sub sb, sb, #4
    add r8, r8, #1
_L02fa4824:
    cmp r8, r7
    blt _L02fa4804
    b _L02fa483c
_L02fa4830:
    cmp sb, #1
    mvneq r0, #0
    beq _L02fa4918
_L02fa483c:
    cmp sb, #2
    blt _L02fa48ec
    ldrb r1, [r10, #1]
    ldrb r0, [r10], #2
    mov r8, #0
    orr r0, r0, r1, lsl #8
    mov r0, r0, lsl #0x10
    str r8, [r4, #0xc]
    movs r7, r0, lsr #0x10
    sub sb, sb, #2
    beq _L02fa4870
    cmp sb, r7, lsl #2
    bge _L02fa48e0
_L02fa4870:
    b _L02fa4644
_L02fa4874:
    ldr r1, [pc, #0xb0]
    mov r0, r10
    mov r2, #4
    bl func_037c7798
    cmp r0, #0
    moveq r1, r6
    beq _L02fa48c8
    ldr r1, [pc, #0x98]
    mov r0, r10
    mov r2, #4
    bl func_037c7798
    cmp r0, #0
    moveq r1, r11
    beq _L02fa48c8
    ldr r1, [pc, #0x80]
    mov r0, r10
    mov r2, #4
    bl func_037c7798
    mov r1, #0x10
    cmp r0, #0
    movne r1, r5
_L02fa48c8:
    ldr r0, [r4, #0xc]
    add r10, r10, #4
    orr r0, r0, r1
    str r0, [r4, #0xc]
    sub sb, sb, #4
    add r8, r8, #1
_L02fa48e0:
    cmp r8, r7
    blt _L02fa4874
    b _L02fa48f8
_L02fa48ec:
    cmp sb, #1
    mvneq r0, #0
    beq _L02fa4918
_L02fa48f8:
    cmp sb, #2
    ldrgeb r1, [r10, #1]
    ldrgeb r0, [r10]
    orrge r0, r0, r1, lsl #8
    movge r0, r0, lsl #0x10
    movge r0, r0, lsr #0x10
    strge r0, [r4, #0x10]
_L02fa4914:
    mov r0, #0
_L02fa4918:
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fcafbc /* literal loaded at 0x02fa464c */
    dcd 0x02fcafb8 /* literal loaded at 0x02fa4668 */
    dcd 0x02fcafe0 /* literal loaded at 0x02fa4760 */
    dcd 0x02fcafd8 /* literal loaded at 0x02fa4874 */
    dcd 0x02fcafd4 /* literal loaded at 0x02fa4890 */
    dcd 0x02fcafdc /* literal loaded at 0x02fa48ac */
}
#endif

#if ARM7I_FUNCTION == 0x02fa4ab0
#pragma thumb off
extern void ARM7i_02FA4994(void);
extern void ARM7i_Copy_02FA2230(void);
extern void ARM7i_IncrementBigEndianBytes(void);
/* rom: 0x02fa4ab0; 348 bytes; arm. */
asm void ARM7I_02FA4AB0(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #0x20
    mov sb, r0
    ldr r0, [sb, #0x164]
    mov r7, r2
    ldr r2, [sb, #0x128]
    cmp r0, #0x10
    ldr r0, [r2]
    mov r8, r1
    mov r5, #2
    ldr r2, [r2, #0x24]
    add r1, sp, #0x10
    movne r5, #1
    mov lr, pc
    bx r2
    cmp r0, #0
    blt _L02fa4bfc
    add r1, sp, #0x1c
    str r1, [sp]
    add r0, sp, #0x18
    str r0, [sp, #4]
    ldr r2, [sb, #0x128]
    mov r1, #3
    ldr r0, [r2]
    ldr r4, [r2, #0x34]
    mov r2, #0
    mov r3, #0x5f
    mov lr, pc
    bx r4
    movs r6, r0
    beq _L02fa4bfc
    ldr r0, [sb, #0x160]
    mov r1, #2
    cmp r0, #2
    ldr r0, [sp, #0x18]
    movne r1, #0xfe
    strb r1, [r0]
    ldr r0, [sb, #0xa4]
    orr r4, r5, #0x800
    cmp r0, #0
    orrne r4, r4, #0x100
    cmp r8, #0
    orrne r4, r4, #0x400
    cmp r7, #0
    orrne r4, r4, #8
    mov r0, r4, lsl #0x10
    mov r2, r0, lsr #0x10
    ldr r1, [sp, #0x18]
    mov r0, r2, asr #8
    strb r0, [r1, #1]
    ldr r0, [sp, #0x18]
    mov r7, #0
    strb r2, [r0, #2]
    ldr r0, [sp, #0x18]
    mov r8, #8
    strb r7, [r0, #3]
    ldr r0, [sp, #0x18]
    mov r2, r8
    strb r7, [r0, #4]
    ldr r0, [sp, #0x18]
    add r1, sb, #0xfc
    add r0, r0, #5
    bl ARM7i_Copy_02FA2230
    mov r1, r8
    add r0, sb, #0xfc
    bl ARM7i_IncrementBigEndianBytes
    ldr r0, [sp, #0x18]
    tst r4, #0x100
    strb r7, [r0, #0x5d]
    ldr r0, [sp, #0x18]
    add r3, sp, #0x10
    strb r7, [r0, #0x5e]
    ldrne r0, [sp, #0x18]
    mov r2, r5
    addne r7, r0, #0x4d
    ldr r0, [pc, #0x24]
    stmia sp, {r0, r6}
    ldr r1, [sp, #0x1c]
    mov r0, sb
    str r1, [sp, #8]
    add r1, sb, #0x24
    str r7, [sp, #0xc]
    bl ARM7i_02FA4994
_L02fa4bfc:
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    bx lr
    dcd 0x0000888e /* literal loaded at 0x02fa4bdc */
}
#endif

#if ARM7I_FUNCTION == 0x02fa4f48
#pragma thumb off
extern void ARM7i_Copy_02FA2230(void);
/* rom: 0x02fa4f48; 276 bytes; arm. */
asm void ARM7I_02FA4F48(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x34
    mov r8, r0
    ldr r0, [r8, #0x168]
    mov r5, r1
    mov r4, r2
    cmp r0, #8
    add r1, r5, #0x10
    bne _L02fa4fa4
    add r7, sp, #0x14
    mov r2, #0x10
    mov r0, r7
    bl ARM7i_Copy_02FA2230
    mov r6, #8
    add r0, sp, #0x24
    mov r2, r6
    add r1, r5, #0x28
    bl ARM7i_Copy_02FA2230
    add r0, sp, #0x2c
    mov r2, r6
    add r1, r5, #0x20
    bl ARM7i_Copy_02FA2230
    mov r1, r7
_L02fa4fa4:
    ldr r0, [r8, #0x164]
    cmp r0, #1
    bne _L02fa5000
    ldr r2, [r8, #0x128]
    mov r6, #1
    str r6, [sp]
    ldr r0, [r5, #8]
    str r4, [sp, #4]
    str r0, [sp, #8]
    str r1, [sp, #0xc]
    ldr r0, [r5, #0x30]
    ldr r1, [r5]
    str r0, [sp, #0x10]
    ldr r0, [r2]
    ldr r4, [r2, #0x18]
    ldr r3, [r5, #0xc]
    ldr r2, [pc, #0x6c]
    mov lr, pc
    bx r4
    cmp r0, #0
    bge _L02fa5048
    sub r0, r6, #2
    b _L02fa504c
_L02fa5000:
    ldr ip, [r8, #0x128]
    ldr r2, [r5, #4]
    ldr r0, [r5, #8]
    stmia sp, {r2, r4}
    str r0, [sp, #8]
    str r1, [sp, #0xc]
    ldr r0, [r5, #0x30]
    ldr r1, [r5]
    str r0, [sp, #0x10]
    ldr r0, [ip]
    ldr r3, [r5, #0xc]
    ldr r4, [ip, #0x18]
    ldr r2, [pc, #0x20]
    mov lr, pc
    bx r4
    cmp r0, #0
    mvnlt r0, #0
    blt _L02fa504c
_L02fa5048:
    mov r0, #0
_L02fa504c:
    add sp, sp, #0x34
    ldmia sp!, {r3, r4, r5, r6, r7, r8, lr}
    bx lr
    dcd 0x02fcbc14 /* literal loaded at 0x02fa4fe4, 0x02fa5030 */
}
#endif

#if ARM7I_FUNCTION == 0x02fa50d8
#pragma thumb off
extern void ARM7I_02FA3E98(const unsigned char* key, unsigned int keyLength, unsigned int discard, unsigned char* data, unsigned int size);
extern void ARM7I_02FA4F48(void);
extern void ARM7I_02FA9E84(void);
extern void ARM7i_02FA20E8(void);
extern void ARM7i_02FA4938(void);
extern void ARM7i_02FA4994(void);
extern void ARM7i_02FA4DE0(void);
extern void ARM7i_02FA505C(void);
extern void ARM7i_02FA5074(void);
extern void ARM7i_Alloc_02FA2150(void);
extern void ARM7i_CallHandler08_02FA50B8(void);
extern void ARM7i_CallHandler30_02FA4E50(void);
extern void ARM7i_CipherParams_02FA4E70(void);
extern void ARM7i_Copy_02FA2230(void);
extern void ARM7i_Fill_02FA2288(void);
extern void ARM7i_Free_02FA21E0(void);
extern void ARM7i_KeyUnwrap_02FAA82C(void);
extern void func_037c3dac(void);
extern void func_037c7798(void);
/* rom: 0x02fa50d8; 3956 bytes; arm. */
asm void ARM7I_02FA50D8(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x1ac
    mov r4, r3
    mov r8, #0
    mov r10, r0
    cmp r4, #0x63
    mov r5, r2
    mvn r7, #0
    movlo r0, r8
    blo _L02fa602c
    mov r0, r4
    bl ARM7i_Alloc_02FA2150
    movs r6, r0
    moveq r0, r7
    beq _L02fa602c
    mov r1, r5
    mov r2, r4
    bl ARM7i_Copy_02FA2230
    ldrh r2, [r6, #2]
    ldrb r0, [r6, #1]
    mov r1, r2, lsl #0x18
    cmp r0, #3
    mov r0, r2, asr #8
    orr r0, r0, r1, lsr #16
    mov r0, r0, lsl #0x10
    mov r1, r0, lsr #0x10
    add r11, r1, #4
    movne r7, r8
    bne _L02fa6020
    sub r0, r4, #4
    cmp r1, r0
    bhi _L02fa5160
    cmp r1, #0x5f
    bhs _L02fa5168
_L02fa5160:
    mov r7, #0
    b _L02fa6020
_L02fa5168:
    ldrb r0, [r6, #4]
    cmp r0, #0xfe
    cmpne r0, #2
    movne r7, r8
    bne _L02fa6020
    ldrb r1, [r6, #5]
    ldrb r0, [r6, #6]
    orr r0, r0, r1, lsl #8
    mov r0, r0, lsl #0x10
    mov r4, r0, lsr #0x10
    and r5, r4, #7
    cmp r5, #1
    beq _L02fa51a4
    cmp r5, #2
    bne _L02fa6020
_L02fa51a4:
    ldr r0, [r10, #0x164]
    cmp r0, #0x10
    bne _L02fa51cc
    cmp r5, #2
    beq _L02fa51cc
    ldr r0, [r10, #0x168]
    cmp r0, #0x10
    beq _L02fa6020
    tst r4, #8
    bne _L02fa6020
_L02fa51cc:
    cmp r8, #0
    bne _L02fa51f8
    ldr r0, [r10, #0xf8]
    cmp r0, #0
    beq _L02fa51f8
    add r0, r6, #9
    add r1, r10, #0xf0
    mov r2, #8
    bl func_037c7798
    cmp r0, #0
    ble _L02fa6020
_L02fa51f8:
    tst r4, #0x2080
    beq _L02fa6020
    tst r4, #0x800
    bne _L02fa6020
    tst r4, #0x100
    beq _L02fa532c
    cmp r8, #0
    bne _L02fa532c
    add r1, r6, #0x51
    add r0, sp, #0x150
    mov r2, #0x10
    mov sb, r8
    bl ARM7i_Copy_02FA2230
    ldr r0, [r10, #0xa8]
    cmp r0, #0
    beq _L02fa5298
    add r0, r6, #0x51
    mov r1, sb
    mov r2, #0x10
    bl ARM7i_Fill_02FA2288
    add r0, r6, #0x51
    str r0, [sp]
    add r0, r10, #0x64
    mov r1, r5
    mov r2, r6
    mov r3, r11
    bl ARM7i_02FA4938
    add r0, sp, #0x150
    add r1, r6, #0x51
    mov r2, #0x10
    bl func_037c7798
    cmp r0, #0
    bne _L02fa5298
    str sb, [r10, #0xa8]
    mov sb, #1
    str sb, [r10, #0xa4]
    add r0, r10, #0x24
    add r1, r10, #0x64
    mov r2, #0x40
    bl ARM7i_Copy_02FA2230
_L02fa5298:
    cmp sb, #0
    bne _L02fa52fc
    ldr r0, [r10, #0xa4]
    cmp r0, #0
    beq _L02fa52fc
    add r0, r6, #0x51
    mov r1, #0
    mov r2, #0x10
    bl ARM7i_Fill_02FA2288
    add r0, r6, #0x51
    str r0, [sp]
    add r0, r10, #0x24
    mov r1, r5
    mov r2, r6
    mov r3, r11
    bl ARM7i_02FA4938
    add r0, sp, #0x150
    add r1, r6, #0x51
    mov r2, #0x10
    bl func_037c7798
    cmp r0, #0
    movne r0, #0x10
    subne r0, r0, #0x11
    bne _L02fa5324
    mov sb, #1
_L02fa52fc:
    cmp sb, #0
    mvneq r0, #0
    beq _L02fa5324
    add r0, r10, #0xf0
    add r1, r6, #9
    mov r2, #8
    bl ARM7i_Copy_02FA2230
    mov r0, #1
    str r0, [r10, #0xf8]
    mov r0, #0
_L02fa5324:
    cmp r0, #0
    bne _L02fa6020
_L02fa532c:
    ldrb r1, [r6, #0x61]
    ldrb r0, [r6, #0x62]
    sub r2, r11, #0x63
    orr r0, r0, r1, lsl #8
    mov r0, r0, lsl #0x10
    cmp r2, r0, lsr #16
    mov sb, r0, lsr #0x10
    blo _L02fa6020
    ldr r0, [r10, #0x160]
    cmp r0, #2
    bne _L02fa546c
    tst r4, #0x1000
    beq _L02fa546c
    ldr r0, [r10, #0xa4]
    cmp r0, #0
    mvneq r0, #0
    beq _L02fa5450
    cmp r5, #1
    bne _L02fa53b8
    add r11, sp, #0x130
    add r1, r6, #0x31
    mov r0, r11
    mov r2, #0x10
    bl ARM7i_Copy_02FA2230
    mov r2, #0x10
    add r0, sp, #0x140
    add r1, r10, #0x34
    bl ARM7i_Copy_02FA2230
    mov r0, r11
    mov r1, #0x20
    mov r2, #0x100
    add r3, r6, #0x63
    str sb, [sp]
    bl ARM7I_02FA3E98
    b _L02fa544c
_L02fa53b8:
    cmp r5, #2
    bne _L02fa544c
    mov r1, sb, lsr #0x1f
    rsb r0, r1, sb, lsl #29
    adds r0, r1, r0, ror #29
    mvnne r0, #0
    bne _L02fa5450
    sub r0, sb, #8
    mov r0, r0, lsl #0x10
    mov sb, r0, lsr #0x10
    mov r0, sb
    bl ARM7i_Alloc_02FA2150
    movs r11, r0
    mvneq r0, #0
    beq _L02fa5450
    add r0, r10, #0x34
    mov r1, sb, asr #2
    add r1, sb, r1, lsr #29
    mov r1, r1, asr #3
    add r2, r6, #0x63
    mov r3, r11
    bl ARM7i_KeyUnwrap_02FAA82C
    cmp r0, #0
    beq _L02fa5428
    mov r0, r11
    bl ARM7i_Free_02FA21E0
    mvn r0, #0
    b _L02fa5450
_L02fa5428:
    add r0, r6, #0x63
    mov r1, r11
    mov r2, sb
    bl ARM7i_Copy_02FA2230
    mov r0, r11
    bl ARM7i_Free_02FA21E0
    mov r0, sb, asr #8
    strb r0, [r6, #0x61]
    strb sb, [r6, #0x62]
_L02fa544c:
    mov r0, #0
_L02fa5450:
    cmp r0, #0
    bne _L02fa6020
    ldrb r1, [r6, #0x61]
    ldrb r0, [r6, #0x62]
    orr r0, r0, r1, lsl #8
    mov r0, r0, lsl #0x10
    mov sb, r0, lsr #0x10
_L02fa546c:
    tst r4, #8
    beq _L02fa5c4c
    tst r4, #0x30
    bne _L02fa6020
    tst r4, #0x100
    beq _L02fa5934
    ldr r2, [r10, #0x128]
    mov r1, #5
    ldmia r2, {r0, r2}
    mov lr, pc
    bx r2
    ldrb r1, [r6, #0x61]
    ldrb r0, [r6, #0x62]
    ldrb r3, [r6, #5]
    ldrb r2, [r6, #6]
    orr r0, r0, r1, lsl #8
    mov r1, r0, lsl #0x10
    orr r2, r2, r3, lsl #8
    mov r3, r2, lsl #0x10
    add r2, sp, #0xd8
    add r0, r6, #0x63
    mov r1, r1, lsr #0x10
    mov r4, r3, lsr #0x10
    bl ARM7I_02FA4C0C
    ldr r0, [sp, #0xec]
    cmp r0, #0
    beq _L02fa54e0
    tst r4, #0x1000
    beq _L02fa601c
_L02fa54e0:
    ldr r0, [r10, #0x17c]
    ldr r7, [r10, #0x134]
    cmp r0, #0
    ldreq r0, [r10, #0x180]
    cmpeq r0, #0
    bne _L02fa550c
    ldr r1, [r10, #0x128]
    ldr r0, [r1]
    ldr r1, [r1, #0x2c]
    mov lr, pc
    bx r1
_L02fa550c:
    ldr r0, [sp, #0xd8]
    cmp r0, #0
    ldreq r0, [sp, #0xe0]
    cmpeq r0, #0
    bne _L02fa5568
    ldr r0, [r10, #0x17c]
    cmp r0, #0
    ldreq r0, [r10, #0x180]
    cmpeq r0, #0
    beq _L02fa5568
    ldr r0, [sp, #0xdc]
    ldr r1, [pc, #0xaf8]
_L02fa553c:
    str r0, [sp]
    ldr r2, [sp, #0xe0]
    mov r0, r10
    str r2, [sp, #4]
    ldr r3, [sp, #0xe4]
    add r2, r10, #0x148
    str r3, [sp, #8]
    ldr r3, [sp, #0xd8]
    bl ARM7i_02FA5074
    mvn r0, #0
    b _L02fa561c
_L02fa5568:
    ldr r0, [sp, #0xd8]
    cmp r0, #0
    ldrne r1, [r10, #0x17c]
    cmpne r1, #0
    beq _L02fa5598
    ldr r2, [sp, #0xdc]
    ldr r3, [r10, #0x184]
    cmp r2, r3
    bne _L02fa55c8
    bl func_037c7798
    cmp r0, #0
    bne _L02fa55c8
_L02fa5598:
    ldr r0, [sp, #0xe0]
    cmp r0, #0
    ldrne r1, [r10, #0x180]
    cmpne r1, #0
    beq _L02fa55d4
    ldr r2, [sp, #0xe4]
    ldr r3, [r10, #0x188]
    cmp r2, r3
    bne _L02fa55c8
    bl func_037c7798
    cmp r0, #0
    beq _L02fa55d4
_L02fa55c8:
    ldr r0, [sp, #0xdc]
    ldr r1, [pc, #0xa68]
    b _L02fa553c
_L02fa55d4:
    ldr r0, [r10, #0x160]
    cmp r0, #1
    bne _L02fa5618
    ldr r0, [sp, #0xe0]
    cmp r0, #0
    beq _L02fa5618
    ldr r0, [r10, #0x180]
    cmp r0, #0
    bne _L02fa5618
    cmp r7, #0
    beq _L02fa5618
    ldr r0, [r7, #0x5c]
    tst r0, #2
    beq _L02fa5618
    ldr r0, [sp, #0xdc]
    ldr r1, [pc, #0xa28]
    b _L02fa553c
_L02fa5618:
    mov r0, #0
_L02fa561c:
    cmp r0, #0
    blt _L02fa601c
    add r0, r10, #0xcc
    add r1, r6, #0x11
    mov r2, #0x20
    bl func_037c7798
    cmp r0, #0
    bne _L02fa601c
    ldrb r2, [r6, #7]
    ldrb r0, [r6, #8]
    ldr r1, [r10, #0x164]
    orr r0, r0, r2, lsl #8
    mov r0, r0, lsl #0x10
    cmp r1, #8
    mov r0, r0, lsr #0x10
    beq _L02fa5670
    cmp r1, #0x10
    bne _L02fa5678
    cmp r0, #0x10
    beq _L02fa5678
    b _L02fa601c
_L02fa5670:
    cmp r0, #0x20
    bne _L02fa601c
_L02fa5678:
    add r1, sp, #0x30
    str r1, [sp]
    add r0, sp, #0x2c
    str r0, [sp, #4]
    ldr r1, [r10, #0x128]
    mov r7, #0x5f
    ldr r0, [r1]
    ldr sb, [r1, #0x34]
    mov r3, r7
    mov r1, #3
    mov r2, #0
    mov lr, pc
    bx sb
    movs sb, r0
    subeq r0, r7, #0x60
    beq _L02fa5794
    ldr r0, [r10, #0x160]
    ldr r1, [sp, #0x2c]
    cmp r0, #2
    mov r2, #2
    movne r2, #0xfe
    strb r2, [r1]
    orr r0, r5, #0x108
    ldr r1, [sp, #0x2c]
    and r2, r4, #0x200
    mov r0, r0, lsl #0x10
    orr r2, r2, r0, lsr #16
    mov r0, r2, asr #8
    strb r0, [r1, #1]
    ldr r0, [sp, #0x2c]
    strb r2, [r0, #2]
    ldr r0, [r10, #0x160]
    cmp r0, #2
    ldreq r0, [sp, #0x2c]
    streqb r8, [r0, #3]
    ldreq r0, [sp, #0x2c]
    streqb r8, [r0, #4]
    beq _L02fa5724
    ldr r0, [sp, #0x2c]
    add r1, r6, #7
    add r0, r0, #3
    mov r2, #2
    bl ARM7i_Copy_02FA2230
_L02fa5724:
    ldr r0, [sp, #0x2c]
    add r1, r6, #9
    add r0, r0, #5
    mov r2, #8
    bl ARM7i_Copy_02FA2230
    ldr r0, [sp, #0x2c]
    movs r1, #0
    strb r1, [r0, #0x5d]
    ldr r0, [sp, #0x2c]
    strb r1, [r0, #0x5e]
    beq _L02fa5760
    ldr r0, [sp, #0x2c]
    mov r2, r1
    add r0, r0, #0x5f
    bl ARM7i_Copy_02FA2230
_L02fa5760:
    ldr r0, [pc, #0x8dc]
    mov r2, r5
    stmia sp, {r0, sb}
    ldr r1, [sp, #0x30]
    mov r0, r10
    str r1, [sp, #8]
    ldr r1, [sp, #0x2c]
    add r3, r10, #0x148
    add r5, r1, #0x4d
    add r1, r10, #0x24
    str r5, [sp, #0xc]
    bl ARM7i_02FA4994
    mov r0, #0
_L02fa5794:
    cmp r0, #0
    bne _L02fa601c
    mov r0, #1
    str r0, [r10, #0xec]
    tst r4, #0x40
    beq _L02fa5830
    add r0, sp, #0x34
    mov r1, #8
    bl func_037c3dac
    ldr r0, [r10, #0x164]
    cmp r0, #1
    beq _L02fa5830
    cmp r0, #8
    beq _L02fa57e0
    cmp r0, #0x10
    bne _L02fa5830
    mov r1, #3
    mov r2, #0x10
    b _L02fa57e8
_L02fa57e0:
    mov r1, #2
    mov r2, #0x20
_L02fa57e8:
    mov r3, #6
    ldr r0, [r10, #0x160]
    add r5, sp, #0x34
    cmp r0, #2
    addne r5, r6, #0x41
    mov r0, #1
    stmia sp, {r0, r5}
    str r3, [sp, #8]
    add r0, r10, #0x44
    str r0, [sp, #0xc]
    str r2, [sp, #0x10]
    ldr r3, [r10, #0x128]
    add r2, r10, #0x148
    ldr r0, [r3]
    ldr r5, [r3, #0x18]
    mov r3, #0
    mov lr, pc
    bx r5
_L02fa5830:
    tst r4, #0x200
    beq _L02fa5858
    ldr r1, [r10, #0x128]
    mov r2, #1
    ldr r0, [r1]
    ldr r5, [r1, #0x48]
    mov r3, r2
    add r1, r10, #0x148
    mov lr, pc
    bx r5
_L02fa5858:
    ldr r2, [r10, #0x128]
    mov r1, #6
    ldmia r2, {r0, r2}
    mov lr, pc
    bx r2
    ldr r7, [sp, #0xec]
    cmp r7, #0
    beq _L02fa601c
    ldr r5, [sp, #0xf0]
    mov r8, #0
    add r0, sp, #0xfc
    mov r1, r8
    mov r2, #0x34
    bl ARM7i_Fill_02FA2288
    cmp r5, #2
    blo _L02fa601c
    sub r0, r5, #2
    cmp r0, #0x20
    bhi _L02fa601c
    ldrb r0, [r7]
    and r0, r0, #3
    str r0, [sp, #0x108]
    ldrb r0, [r7]
    tst r0, #4
    movne r8, #1
    mov r0, r10
    mov r1, r8
    bl ARM7i_02FA505C
    sub r5, r5, #2
    str r0, [sp, #0x100]
    add r0, sp, #0x10c
    mov r2, r5
    add r1, r7, #2
    bl ARM7i_Copy_02FA2230
    str r5, [sp, #0x12c]
    add r7, sp, #0xfc
    str r7, [sp]
    ldr r0, [r10, #0x168]
    mov r1, r5
    mov r2, r5
    add r3, sp, #0x104
    bl ARM7i_CipherParams_02FA4E70
    cmp r0, #0
    bne _L02fa601c
    mov r0, r10
    mov r1, r7
    add r2, r6, #0x41
    bl ARM7I_02FA4F48
    cmp r0, #0
    bne _L02fa601c
    mov r0, r10
    add r1, r10, #0x148
    and r2, r4, #0x200
    bl ARM7i_02FA4DE0
    b _L02fa601c
_L02fa5934:
    ldr r1, [r10, #0x128]
    ldr r0, [r1]
    ldr r1, [r1, #0x20]
    mov lr, pc
    bx r1
    cmp r0, #0
    beq _L02fa601c
    ldr r2, [r10, #0x128]
    mov r1, #5
    ldmia r2, {r0, r2}
    mov lr, pc
    bx r2
    add r4, sp, #0xb4
    mov r1, #0
    mov r0, r4
    mov r2, #0x24
    bl ARM7i_Fill_02FA2288
    ldr r0, [r10, #0x160]
    cmp r0, #2
    bne _L02fa59a4
    ldrb r1, [r6, #0x61]
    ldrb r0, [r6, #0x62]
    mov r2, r4
    orr r0, r0, r1, lsl #8
    mov r1, r0, lsl #0x10
    add r0, r6, #0x63
    mov r1, r1, lsr #0x10
    bl ARM7I_02FA4C0C
_L02fa59a4:
    ldr r0, [r10, #0xec]
    cmp r0, #0
    beq _L02fa59c8
    add r0, r10, #0xac
    mov r1, #0x20
    bl ARM7i_02FA20E8
    cmp r0, #0
    bne _L02fa601c
    str r8, [r10, #0xec]
_L02fa59c8:
    mov r2, #6
    add r0, r10, #0x138
    add r1, r10, #0x148
    ldr r7, [r10, #0x20]
    ldr r4, [pc, #0x668]
    add sb, r10, #0x64
    bl func_037c7798
    cmp r0, #0
    add r0, sp, #0x160
    mov r2, #6
    bge _L02fa5a14
    add r1, r10, #0x138
    bl ARM7i_Copy_02FA2230
    add r0, sp, #0x100
    mov r2, #6
    add r0, r0, #0x66
    add r1, r10, #0x148
    bl ARM7i_Copy_02FA2230
    b _L02fa5a30
_L02fa5a14:
    add r1, r10, #0x148
    bl ARM7i_Copy_02FA2230
    add r0, sp, #0x100
    mov r2, #6
    add r0, r0, #0x66
    add r1, r10, #0x138
    bl ARM7i_Copy_02FA2230
_L02fa5a30:
    mov r2, #0x20
    add r0, r10, #0xac
    add r1, r6, #0x11
    bl func_037c7798
    cmp r0, #0
    add r0, sp, #0x16c
    mov r2, #0x20
    bge _L02fa5a6c
    add r1, r10, #0xac
    bl ARM7i_Copy_02FA2230
    mov r2, #0x20
    add r0, sp, #0x18c
    add r1, r6, #0x11
    bl ARM7i_Copy_02FA2230
    b _L02fa5a84
_L02fa5a6c:
    add r1, r6, #0x11
    bl ARM7i_Copy_02FA2230
    mov r2, #0x20
    add r0, sp, #0x18c
    add r1, r10, #0xac
    bl ARM7i_Copy_02FA2230
_L02fa5a84:
    mov r0, #0x4c
    stmia sp, {r0, sb}
    mov r11, #0x40
    add r3, sp, #0x160
    mov r0, r10
    mov r1, r7
    mov r2, r4
    str r11, [sp, #8]
    bl ARM7I_02FA9E84
    add r4, sp, #0x1c
    mov r0, r4
    mov r2, #8
    add r1, sb, #0x30
    bl ARM7i_Copy_02FA2230
    add r0, sb, #0x30
    add r1, sb, #0x38
    mov r2, #8
    bl ARM7i_Copy_02FA2230
    mov r1, r4
    mov r2, #8
    add r0, sb, #0x38
    bl ARM7i_Copy_02FA2230
    ldr r7, [r10, #0x174]
    mov r0, #1
    ldr r4, [r10, #0x178]
    str r0, [r10, #0xa8]
    cmp r7, #0
    subeq r0, r0, #2
    beq _L02fa5c30
    add r1, sp, #0x28
    str r1, [sp]
    add r0, sp, #0x24
    str r0, [sp, #4]
    ldr r2, [r10, #0x128]
    add r0, r4, #0x5f
    mov r1, r0, lsl #0x10
    ldr r0, [r2]
    ldr r11, [r2, #0x34]
    mov r3, r1, lsr #0x10
    mov r2, r8
    mov r1, #3
    mov lr, pc
    bx r11
    movs r11, r0
    subeq r0, r8, #1
    beq _L02fa5c30
    ldr r0, [r10, #0x160]
    ldr r1, [sp, #0x24]
    cmp r0, #2
    mov r2, #2
    movne r2, #0xfe
    orr r0, r5, #0x108
    strb r2, [r1]
    mov r0, r0, lsl #0x10
    mov r2, r0, lsr #0x10
    ldr r1, [sp, #0x24]
    mov r0, r2, asr #8
    strb r0, [r1, #1]
    ldr r0, [sp, #0x24]
    strb r2, [r0, #2]
    ldr r0, [r10, #0x160]
    cmp r0, #2
    ldreq r0, [sp, #0x24]
    streqb r8, [r0, #3]
    ldreq r0, [sp, #0x24]
    streqb r8, [r0, #4]
    beq _L02fa5ba4
    ldr r0, [sp, #0x24]
    add r1, r6, #7
    add r0, r0, #3
    mov r2, #2
    bl ARM7i_Copy_02FA2230
_L02fa5ba4:
    ldr r0, [sp, #0x24]
    add r1, r6, #9
    add r0, r0, #5
    mov r2, #8
    bl ARM7i_Copy_02FA2230
    mov r0, r4, lsl #0x10
    mov r3, r0, lsr #0x10
    mov r2, r4
    ldr r0, [sp, #0x24]
    mov r4, r3, asr #8
    strb r4, [r0, #0x5d]
    ldr r0, [sp, #0x24]
    mov r1, r7
    strb r3, [r0, #0x5e]
    ldr r0, [sp, #0x24]
    add r0, r0, #0x5f
    bl ARM7i_Copy_02FA2230
    ldr r0, [sp, #0x24]
    add r1, r10, #0xac
    add r0, r0, #0xd
    mov r2, #0x20
    bl ARM7i_Copy_02FA2230
    ldr r0, [pc, #0x440]
    mov r1, sb
    stmia sp, {r0, r11}
    ldr r3, [sp, #0x28]
    mov r2, r5
    str r3, [sp, #8]
    ldr r4, [sp, #0x24]
    mov r0, r10
    add r4, r4, #0x4d
    add r3, r10, #0x148
    str r4, [sp, #0xc]
    bl ARM7i_02FA4994
    mov r0, #0
_L02fa5c30:
    cmp r0, #0
    bne _L02fa601c
    add r0, r10, #0xcc
    add r1, r6, #0x11
    mov r2, #0x20
    bl ARM7i_Copy_02FA2230
    b _L02fa601c
_L02fa5c4c:
    tst r4, #0x2000
    bne _L02fa601c
    tst r4, #0x100
    beq _L02fa601c
    mov r11, #0
    add r0, sp, #0x3c
    mov r1, r11
    mov r2, #0x34
    bl ARM7i_Fill_02FA2288
    mov r0, r10
    bl ARM7i_CallHandler08_02FA50B8
    cmp r0, #7
    ldrb r2, [r6, #5]
    ldrb r0, [r6, #6]
    ldr r1, [r10, #0x160]
    orr r0, r0, r2, lsl #8
    moveq r11, #1
    mov r0, r0, lsl #0x10
    ldrb r3, [r6, #0x61]
    ldrb r2, [r6, #0x62]
    cmp r1, #2
    orr r1, r2, r3, lsl #8
    mov r1, r1, lsl #0x10
    mov r7, r0, lsr #0x10
    mov r4, r1, lsr #0x10
    bne _L02fa5d70
    add r2, sp, #0x70
    mov r1, r4
    add r0, r6, #0x63
    bl ARM7I_02FA4C0C
    ldr r0, [sp, #0x84]
    cmp r0, #0
    beq _L02fa5cdc
    tst r7, #0x1000
    mvneq r4, #0
    beq _L02fa5ea8
_L02fa5cdc:
    ldr r0, [sp, #0x84]
    cmp r0, #0
    mvneq r4, #0
    beq _L02fa5ea8
    ldr r0, [sp, #0x88]
    add r3, sp, #0x44
    sub r2, r0, #2
    str r2, [sp, #0x6c]
    add r0, sp, #0x3c
    str r0, [sp]
    ldr r0, [r10, #0x168]
    ldr r1, [sp, #0x6c]
    bl ARM7i_CipherParams_02FA4E70
    cmp r0, #0
    mvnne r4, #0
    bne _L02fa5ea8
    ldr r1, [sp, #0x84]
    ldrb r0, [r1]
    and r0, r0, #3
    str r0, [sp, #0x48]
    ldrb r0, [r1]
    tst r0, #4
    movne r1, #1
    moveq r1, #0
    mov r0, r10
    bl ARM7i_02FA505C
    ldr r1, [sp, #0x88]
    str r0, [sp, #0x40]
    sub r2, r1, #2
    cmp r2, #0x20
    mvnhi r4, #0
    bhi _L02fa5ea8
    ldr r1, [sp, #0x84]
    add r0, sp, #0x4c
    add r1, r1, #2
    bl ARM7i_Copy_02FA2230
    b _L02fa5ea4
_L02fa5d70:
    ldrb r1, [r6, #7]
    ldrb r0, [r6, #8]
    cmp r4, sb
    orr r0, r0, r1, lsl #8
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    mov sb, r4
    str r0, [sp, #0x6c]
    mvnhi r4, #0
    bhi _L02fa5ea8
    cmp r5, #2
    bne _L02fa5db0
    cmp r4, #8
    mvnlo r4, #0
    blo _L02fa5ea8
    sub sb, r4, #8
_L02fa5db0:
    add r0, sp, #0x3c
    str r0, [sp]
    ldr r0, [r10, #0x168]
    ldr r1, [sp, #0x6c]
    add r3, sp, #0x44
    mov r2, sb
    bl ARM7i_CipherParams_02FA4E70
    cmp r0, #0
    mvnne r4, #0
    bne _L02fa5ea8
    and r0, r7, #0x30
    mov r0, r0, asr #4
    str r0, [sp, #0x48]
    cmp r5, #1
    bne _L02fa5e4c
    add sb, sp, #0x94
    mov r0, sb
    mov r2, #0x10
    add r1, r6, #0x31
    bl ARM7i_Copy_02FA2230
    add r0, sp, #0xa4
    add r1, r10, #0x34
    mov r2, #0x10
    bl ARM7i_Copy_02FA2230
    cmp r4, #0x20
    movhi r0, #0x10
    subhi r4, r0, #0x11
    bhi _L02fa5ea8
    add r0, sp, #0x4c
    mov r2, r4
    add r1, r6, #0x63
    bl ARM7i_Copy_02FA2230
    mov r0, sb
    add r3, sp, #0x4c
    mov r1, #0x20
    mov r2, #0x100
    str r4, [sp]
    bl ARM7I_02FA3E98
    b _L02fa5e8c
_L02fa5e4c:
    cmp r5, #2
    bne _L02fa5e8c
    tst r4, #7
    mvnne r4, #0
    bne _L02fa5ea8
    cmp sb, #0x20
    mvnhi r4, #0
    bhi _L02fa5ea8
    add r3, sp, #0x4c
    add r0, r10, #0x34
    mov r1, sb, lsr #3
    add r2, r6, #0x63
    bl ARM7i_KeyUnwrap_02FAA82C
    cmp r0, #0
    mvnne r4, #0
    bne _L02fa5ea8
_L02fa5e8c:
    tst r7, #0x40
    movne r1, #1
    moveq r1, #0
    mov r0, r10
    bl ARM7i_02FA505C
    str r0, [sp, #0x40]
_L02fa5ea4:
    mov r4, #0
_L02fa5ea8:
    ldr r2, [r10, #0x128]
    mov r1, #6
    ldmia r2, {r0, r2}
    mov lr, pc
    bx r2
    cmp r4, #0
    bne _L02fa601c
    add r1, sp, #0x3c
    mov r0, r10
    add r2, r6, #0x41
    bl ARM7I_02FA4F48
    cmp r0, #0
    bne _L02fa601c
    add r1, sp, #0x18
    str r1, [sp]
    add r0, sp, #0x14
    str r0, [sp, #4]
    ldr r1, [r10, #0x128]
    mov sb, #0x5f
    ldr r0, [r1]
    ldr r4, [r1, #0x34]
    mov r3, sb
    mov r1, #3
    mov r2, #0
    mov lr, pc
    bx r4
    movs r4, r0
    subeq r8, sb, #0x60
    beq _L02fa5fe0
    ldr r0, [r10, #0x160]
    ldr r1, [sp, #0x14]
    cmp r0, #2
    mov r2, #2
    movne r2, #0xfe
    strb r2, [r1]
    orr r0, r5, #0x300
    ldr r1, [sp, #0x14]
    and r2, r7, #0x30
    mov r0, r0, lsl #0x10
    orr r2, r2, r0, lsr #16
    mov r0, r2, asr #8
    strb r0, [r1, #1]
    ldr r0, [sp, #0x14]
    strb r2, [r0, #2]
    ldr r0, [r10, #0x160]
    cmp r0, #2
    ldreq r0, [sp, #0x14]
    streqb r8, [r0, #3]
    ldreq r0, [sp, #0x14]
    streqb r8, [r0, #4]
    beq _L02fa5f88
    ldr r0, [sp, #0x14]
    add r1, r6, #7
    add r0, r0, #3
    mov r2, #2
    bl ARM7i_Copy_02FA2230
_L02fa5f88:
    ldr r0, [sp, #0x14]
    add r1, r6, #9
    add r0, r0, #5
    mov r2, #8
    bl ARM7i_Copy_02FA2230
    ldr r0, [sp, #0x14]
    mov r8, #0
    strb r8, [r0, #0x5d]
    ldr r0, [sp, #0x14]
    mov r2, r5
    strb r8, [r0, #0x5e]
    ldr r0, [pc, #0x88]
    add r3, r10, #0x148
    stmia sp, {r0, r4}
    ldr r1, [sp, #0x18]
    mov r0, r10
    str r1, [sp, #8]
    ldr r1, [sp, #0x14]
    add r4, r1, #0x4d
    add r1, r10, #0x24
    str r4, [sp, #0xc]
    bl ARM7i_02FA4994
_L02fa5fe0:
    cmp r8, #0
    bne _L02fa601c
    cmp r11, #0
    mov r0, r10
    beq _L02fa6010
    bl ARM7i_CallHandler30_02FA4E50
    ldr r2, [r10, #0x128]
    mov r1, #7
    ldmia r2, {r0, r2}
    mov lr, pc
    bx r2
    b _L02fa601c
_L02fa6010:
    add r1, r10, #0x148
    and r2, r7, #0x200
    bl ARM7i_02FA4DE0
_L02fa601c:
    mov r7, #1
_L02fa6020:
    mov r0, r6
    bl ARM7i_Free_02FA21E0
    mov r0, r7
_L02fa602c:
    add sp, sp, #0x1ac
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fcbc1c /* literal loaded at 0x02fa5538 */
    dcd 0x02fcbc60 /* literal loaded at 0x02fa55cc */
    dcd 0x02fcbc9c /* literal loaded at 0x02fa5610 */
    dcd 0x0000888e /* literal loaded at 0x02fa5760, 0x02fa5bfc, 0x02fa5fb4 */
    dcd 0x02fcbd08 /* literal loaded at 0x02fa59d8 */
}
#endif

#if ARM7I_FUNCTION == 0x02fa6230
#pragma thumb off
extern void ARM7i_Alloc_02FA2150(void);
extern void ARM7i_Copy_02FA2230(void);
/* rom: 0x02fa6230; 820 bytes; arm. */
asm void ARM7I_02FA6230(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    movs r7, r0
    mov r6, r1
    mov r5, r2
    mov r11, #1
    mov r8, #0
    mvneq r0, #0
    beq _L02fa651c
    ldr r1, [r7, #0x160]
    ldr r0, [r5]
    cmp r1, #2
    bne _L02fa639c
    ldr r1, [r7, #0x10c]
    ldr r10, [r7, #0x16c]
    cmp r1, #0
    movne r1, #0x12
    moveq r1, r8
    add r1, r1, #0x16
    cmp r0, r1
    ldr r2, [r7, #0x168]
    ldr sb, [r7, #0x164]
    mvnlo r0, #0
    blo _L02fa64d4
    mov r0, #0x30
    strb r0, [r6]
    strb r8, [r6, #3]
    strb r11, [r6, #2]
    cmp r2, #0x10
    bne _L02fa62b8
    ldr r1, [pc, #0x278]
_L02fa62a8:
    add r0, r6, #4
    mov r2, #4
    bl ARM7i_Copy_02FA2230
    b _L02fa62f0
_L02fa62b8:
    cmp r2, #8
    bne _L02fa62c8
    ldr r1, [pc, #0x260]
    b _L02fa62a8
_L02fa62c8:
    cmp r2, #4
    bne _L02fa62d8
    ldr r1, [pc, #0x254]
    b _L02fa62a8
_L02fa62d8:
    cmp r2, #2
    bne _L02fa62e8
    ldr r1, [pc, #0x248]
    b _L02fa62a8
_L02fa62e8:
    sub r0, r11, #2
    b _L02fa64d4
_L02fa62f0:
    strb r11, [r6, #8]
    add r0, r6, #8
    strb r8, [r0, #1]
    cmp sb, #0x10
    add r4, r0, #2
    bne _L02fa631c
    ldr r1, [pc, #0x214]
_L02fa630c:
    mov r0, r4
    mov r2, #4
    bl ARM7i_Copy_02FA2230
    b _L02fa6340
_L02fa631c:
    cmp sb, #8
    bne _L02fa632c
    ldr r1, [pc, #0x1fc]
    b _L02fa630c
_L02fa632c:
    cmp sb, #1
    bne _L02fa633c
    ldr r1, [pc, #0x1f8]
    b _L02fa630c
_L02fa633c:
    b _L02fa637c
_L02fa6340:
    strb r11, [r4, #4]
    add r0, r4, #4
    strb r8, [r0, #1]
    cmp r10, #1
    add r4, r0, #2
    bne _L02fa636c
    ldr r1, [pc, #0x1d8]
_L02fa635c:
    mov r0, r4
    mov r2, #4
    bl ARM7i_Copy_02FA2230
    b _L02fa6384
_L02fa636c:
    cmp r10, #2
    bne _L02fa637c
    ldr r1, [pc, #0x1c0]
    b _L02fa635c
_L02fa637c:
    sub r0, r8, #1
    b _L02fa64d4
_L02fa6384:
    mov r0, r8, asr #8
    strb r0, [r4, #5]
    add r0, r4, #6
    sub r0, r0, r6
    strb r8, [r4, #4]
    b _L02fa64cc
_L02fa639c:
    ldr r10, [r7, #0x16c]
    cmp r0, #0x18
    ldr sb, [r7, #0x168]
    ldr r4, [r7, #0x164]
    mvnlo r0, #0
    blo _L02fa64d4
    ldr r1, [pc, #0x184]
    mov r3, #0xdd
    mov r2, #4
    add r0, r6, #2
    strb r3, [r6]
    bl ARM7i_Copy_02FA2230
    strb r8, [r6, #7]
    strb r11, [r6, #6]
    cmp sb, #0x10
    bne _L02fa63f0
    ldr r1, [pc, #0x160]
_L02fa63e0:
    mov r2, #4
    add r0, r6, #8
    bl ARM7i_Copy_02FA2230
    b _L02fa6424
_L02fa63f0:
    cmp sb, #8
    bne _L02fa6400
    ldr r1, [pc, #0x148]
    b _L02fa63e0
_L02fa6400:
    cmp sb, #4
    bne _L02fa6410
    ldr r1, [pc, #0x13c]
    b _L02fa63e0
_L02fa6410:
    cmp sb, #2
    bne _L02fa6420
    ldr r1, [pc, #0x130]
    b _L02fa63e0
_L02fa6420:
    b _L02fa62e8
_L02fa6424:
    strb r11, [r6, #0xc]
    add r0, r6, #0xc
    strb r8, [r0, #1]
    cmp r4, #0x10
    add sb, r0, #2
    bne _L02fa6450
    ldr r1, [pc, #0x100]
_L02fa6440:
    mov r0, sb
    mov r2, #4
    bl ARM7i_Copy_02FA2230
    b _L02fa6474
_L02fa6450:
    cmp r4, #8
    bne _L02fa6460
    ldr r1, [pc, #0xe8]
    b _L02fa6440
_L02fa6460:
    cmp r4, #1
    bne _L02fa6470
    ldr r1, [pc, #0xe4]
    b _L02fa6440
_L02fa6470:
    b _L02fa637c
_L02fa6474:
    strb r11, [sb, #4]
    add r0, sb, #4
    strb r8, [r0, #1]
    cmp r10, #1
    add sb, r0, #2
    bne _L02fa64a0
    ldr r1, [pc, #0xc4]
_L02fa6490:
    mov r0, sb
    mov r2, #4
    bl ARM7i_Copy_02FA2230
    b _L02fa64c4
_L02fa64a0:
    cmp r10, #2
    bne _L02fa64b0
    ldr r1, [pc, #0xac]
    b _L02fa6490
_L02fa64b0:
    cmp r10, #0x10
    bne _L02fa64c0
    ldr r1, [pc, #0xa0]
    b _L02fa6490
_L02fa64c0:
    b _L02fa637c
_L02fa64c4:
    add r0, sb, #4
    sub r0, r0, r6
_L02fa64cc:
    sub r1, r0, #2
    strb r1, [r6, #1]
_L02fa64d4:
    cmp r0, #0
    mvnlt r0, #0
    blt _L02fa651c
    str r0, [r5]
    ldr r1, [r7, #0x174]
    cmp r1, #0
    bne _L02fa6518
    bl ARM7i_Alloc_02FA2150
    str r0, [r7, #0x174]
    cmp r0, #0
    mvneq r0, #0
    beq _L02fa651c
    ldr r2, [r5]
    mov r1, r6
    bl ARM7i_Copy_02FA2230
    ldr r0, [r5]
    str r0, [r7, #0x178]
_L02fa6518:
    mov r0, #0
_L02fa651c:
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fcafa8 /* literal loaded at 0x02fa62a4, 0x02fa6308 */
    dcd 0x02fcafac /* literal loaded at 0x02fa62c0, 0x02fa6324 */
    dcd 0x02fcafa4 /* literal loaded at 0x02fa62d0 */
    dcd 0x02fcafb0 /* literal loaded at 0x02fa62e0 */
    dcd 0x02fcafb4 /* literal loaded at 0x02fa6334 */
    dcd 0x02fcafbc /* literal loaded at 0x02fa6358 */
    dcd 0x02fcafb8 /* literal loaded at 0x02fa6374 */
    dcd 0x02fcafe0 /* literal loaded at 0x02fa63b4 */
    dcd 0x02fcafc4 /* literal loaded at 0x02fa63dc, 0x02fa643c */
    dcd 0x02fcafc8 /* literal loaded at 0x02fa63f8, 0x02fa6458 */
    dcd 0x02fcafc0 /* literal loaded at 0x02fa6408 */
    dcd 0x02fcafcc /* literal loaded at 0x02fa6418 */
    dcd 0x02fcafd0 /* literal loaded at 0x02fa6468 */
    dcd 0x02fcafd8 /* literal loaded at 0x02fa648c */
    dcd 0x02fcafd4 /* literal loaded at 0x02fa64a8 */
    dcd 0x02fcafdc /* literal loaded at 0x02fa64b8 */
}
#endif


#if ARM7I_FUNCTION == 0x02fa7048
#pragma thumb off
extern void ARM7I_02FA7684(void);
extern void ARM7I_02FA7F40(void);
extern void ARM7I_02FA9100(void);
extern void ARM7i_02FA3604(void);
extern void ARM7i_02FA370C(void);
extern void ARM7i_Fill_02FA2288(void);
extern void ARM7i_SetState_02FA6FB4(void);
extern void func_037c7ca0(void);
/* rom: 0x02fa7048; 692 bytes; arm. */
asm void ARM7I_02FA7048(void)
{
    stmfd sp!, {r4, r5, r6, r7, lr}
    sub sp, sp, #0x6c
    mov r6, r0
    ldr r0, [r6, #0xb8]
    mov r7, #1
    cmp r0, #0
    mov r4, #0
    bne _L02fa72e8
    ldr r0, [r6, #0x90]
    mov r2, r4
    ldr r1, [r0]
    b _L02fa708c
_L02fa7078:
    ldr r0, [r1, #0xd4]
    cmp r0, #0
    addeq r2, r2, #1
    beq _L02fa7094
    ldr r1, [r1]
_L02fa708c:
    cmp r1, #0
    bne _L02fa7078
_L02fa7094:
    cmp r2, #0
    ldreq r0, [r6, #0x11c]
    cmpeq r0, #0
    bne _L02fa70b4
    mov r0, r6
    mov r1, #1
    bl ARM7i_SetState_02FA6FB4
    b _L02fa72e8
_L02fa70b4:
    ldr r5, [r6, #0x11c]
    ldr r0, [r6, #0x90]
    str r4, [r6, #0x11c]
    ldr r0, [r0, #0x10]
    cmp r0, #0
    ldrne r0, [r6, #0xe4]
    cmpne r0, #0
    beq _L02fa70ec
    ldr r0, [r0]
    ldr r1, [pc, #0x214]
    bl func_037c7ca0
    cmp r0, #0
    ldreq r0, [r6, #0x90]
    streq r4, [r0, #0x10]
_L02fa70ec:
    ldr r0, [r6, #0x90]
    ldr r0, [r0, #0x10]
    cmp r0, #0
    bne _L02fa7140
    mov r0, r6
    bl ARM7I_02FA7F40
    cmp r0, #0
    beq _L02fa72e8
    ldr r1, [r6, #0xbc]
    add r5, sp, #4
    cmp r1, #0
    streq r0, [r6, #0xbc]
    mov r0, r5
    mov r1, r4
    mov r2, #0x68
    bl ARM7i_Fill_02FA2288
    mov r0, r6
    mov r1, r4
    mov r2, r5
    bl ARM7I_02FA9100
    b _L02fa72e8
_L02fa7140:
    ldr r0, [r6, #0xf8]
    cmp r0, #0
    cmpne r0, #1
    bne _L02fa715c
    mov r0, r6
    mov r1, #2
    bl ARM7i_SetState_02FA6FB4
_L02fa715c:
    ldr r1, [r6, #0x90]
    ldr r0, [r6, #0xd8]
    ldr r2, [r1]
    cmp r0, #1
    beq _L02fa71b8
    b _L02fa7184
_L02fa7174:
    cmp r2, r0
    ldreq r2, [r2]
    beq _L02fa71b8
    ldr r2, [r2]
_L02fa7184:
    cmp r2, #0
    bne _L02fa7174
    b _L02fa71b8
_L02fa7190:
    ldr r0, [r2, #0xd4]
    cmp r0, #0
    bne _L02fa71b4
    ldr r0, [r2, #0x64]
    cmp r0, #0
    bne _L02fa71c0
    ldr r0, [r1, #0x10]
    cmp r0, #2
    beq _L02fa71c0
_L02fa71b4:
    ldr r2, [r2]
_L02fa71b8:
    cmp r2, #0
    bne _L02fa7190
_L02fa71c0:
    cmp r5, #2
    beq _L02fa7228
    ldr r0, [r1, #0x10]
    cmp r0, #2
    bne _L02fa7228
    cmp r2, #0
    bne _L02fa7208
    ldr r5, [pc, #0x114]
    mov r1, r6
    mov r0, r5
    mov r2, r4
    str r7, [r6, #0xd8]
    bl ARM7i_02FA370C
    mov r0, r4
    mov r1, r4
    mov r2, r5
    mov r3, r6
    b _L02fa72e0
_L02fa7208:
    ldr r0, [r2]
    mov r1, #0
    cmp r0, #0
    strne r2, [r6, #0xd8]
    mov r0, r6
    streq r7, [r6, #0xd8]
    bl ARM7I_02FA7684
    b _L02fa72e8
_L02fa7228:
    ldr r1, [r6, #0x120]
    cmp r2, #0
    strne r2, [r6, #0xd8]
    streq r7, [r6, #0xd8]
    cmp r1, #0
    ldreq r0, [r6, #0x90]
    ldreq r0, [r0, #0x10]
    cmpeq r0, #1
    bne _L02fa7268
    add r3, r1, #1
    mov r0, r6
    mov r1, #3
    mov r2, #0
    str r3, [r6, #0x120]
    bl ARM7I_02FA9100
    b _L02fa72e8
_L02fa7268:
    ldr r0, [r6, #0x128]
    cmp r0, #0
    mvnne r0, #0
    bne _L02fa72b4
    cmp r2, #0
    ldrne r5, [r2, #0x14]
    ldr r0, [r6, #0xe4]
    moveq r5, #0
    cmp r2, #0
    ldrne r1, [r2, #0x10]
    ldr r3, [r0, #0x2c]
    moveq r1, #0
    cmp r3, #0
    mvneq r0, #0
    beq _L02fa72b4
    ldr r0, [r6, #0xd4]
    mov r2, r5
    mov lr, pc
    bx r3
_L02fa72b4:
    cmp r0, #0
    beq _L02fa72e8
    ldr r5, [pc, #0x34]
    mov r1, r6
    mov r0, r5
    mov r2, r4
    bl ARM7i_02FA370C
    mov r1, r4
    mov r2, r5
    mov r3, r6
    mov r0, #0xa
_L02fa72e0:
    str r4, [sp]
    bl ARM7i_02FA3604
_L02fa72e8:
    add sp, sp, #0x6c
    ldmia sp!, {r4, r5, r6, r7, lr}
    bx lr
    dcd 0x02fcbd34 /* literal loaded at 0x02fa70d8 */
    dcd 0x02fa7048 /* literal loaded at 0x02fa71dc, 0x02fa72bc */
}
#endif

#if ARM7I_FUNCTION == 0x02fa7684
#pragma thumb off
extern void ARM7i_02FA370C(void);
extern void ARM7i_02FA6768(void);
extern void ARM7i_02FA67F4(void);
extern void ARM7i_02FA6CD0(void);
extern void ARM7i_02FA6E68(void);
extern void ARM7i_CallOp28_02FA7BD4(void);
extern void ARM7i_CallOp50_02FA7C00(void);
extern void ARM7i_CallOp88_02FA7BA8(void);
extern void ARM7i_Configure_02FA6D8C(void);
extern void ARM7i_Copy_02FA2230(void);
extern void ARM7i_Fill_02FA2288(void);
extern void ARM7i_MapState_02FA72FC(void);
extern void ARM7i_RemoveAddress_02FA69E0(void);
extern void ARM7i_SetBlob174_02FA6564(void);
extern void ARM7i_SetState_02FA6FB4(void);
extern void ARM7i_SetWord134IfPresent_02FA6158(void);
/* rom: 0x02fa7684; 1316 bytes; arm. */
asm void ARM7I_02FA7684(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0xdc
    mov r5, #0
    mov sb, r0
    movs r8, r1
    mov r7, r2
    mov r11, r5
    mov r10, r5
    str r5, [sb, #0x12c]
    str r5, [sb, #0xb4]
    str r5, [sb, #0xb0]
    mov r4, #1
    beq _L02fa76ec
    mov r6, #6
    mov r1, r5
    mov r2, r6
    add r0, sb, #0x9c
    bl ARM7i_Fill_02FA2288
    mov r1, r8
    mov r2, r6
    add r0, sb, #0xa2
    bl ARM7i_Copy_02FA2230
    ldrh r0, [r8, #0x88]
    tst r0, #2
    movne r10, r4
    b _L02fa7700
_L02fa76ec:
    mov r1, r5
    add r0, sb, #0xa2
    mov r2, #6
    bl ARM7i_Fill_02FA2288
    ldr r10, [r7, #0xd0]
_L02fa7700:
    ldr r0, [pc, #0x490]
    mov r1, sb
    mov r2, #0
    bl ARM7i_02FA370C
    mov r1, #0
    ldr r0, [sb, #0xec]
    mov r2, r1
    bl ARM7i_SetBlob174_02FA6564
    mov r0, sb
    mov r1, r10
    bl ARM7i_CallOp88_02FA7BA8
    ldr r0, [sb, #0xe4]
    ldr r1, [r7, #0xc0]
    ldr r2, [r0, #0x90]
    cmp r2, #0
    beq _L02fa774c
    ldr r0, [sb, #0xd4]
    mov lr, pc
    bx r2
_L02fa774c:
    ldr r0, [r7, #0x60]
    cmp r0, #0
    beq _L02fa7774
    mov r4, #0
    tst r0, #1
    orrne r4, r4, #1
    tst r0, #2
    orrne r4, r4, #2
    tst r0, #4
    orrne r4, r4, #4
_L02fa7774:
    ldr r0, [sb, #0xe4]
    ldr r2, [r0, #0x40]
    cmp r2, #0
    beq _L02fa7794
    ldr r0, [sb, #0xd4]
    mov r1, r4
    mov lr, pc
    bx r2
_L02fa7794:
    cmp r8, #0
    beq _L02fa77f0
    ldr r0, [r8, #0x54]
    cmp r0, #0
    bne _L02fa77b4
    ldr r0, [r8, #0x80]
    cmp r0, #0
    beq _L02fa77f0
_L02fa77b4:
    ldr r0, [r7, #0x58]
    tst r0, #0x23
    beq _L02fa77f0
    mov r0, #0x50
    str r0, [sp, #0x24]
    add r6, sp, #0x24
    add r3, sp, #0x8c
    mov r0, sb
    mov r1, r8
    mov r2, r7
    str r6, [sp]
    bl ARM7I_02FA7360
    cmp r0, #0
    beq _L02fa7840
    b _L02fa7b8c
_L02fa77f0:
    ldr r0, [r7, #0x58]
    tst r0, #0x33
    beq _L02fa782c
    mov r0, #0x50
    str r0, [sp, #0x24]
    add r6, sp, #0x24
    add r3, sp, #0x8c
    mov r0, sb
    mov r2, r7
    mov r1, #0
    str r6, [sp]
    bl ARM7I_02FA7360
    cmp r0, #0
    beq _L02fa7840
    b _L02fa7b8c
_L02fa782c:
    mov r0, sb
    mov r1, r7
    bl ARM7i_Configure_02FA6D8C
    mov r0, #0
    str r0, [sp, #0x24]
_L02fa7840:
    mov r1, r8
    cmp r8, #0
    moveq r1, #0
    mov r0, sb
    bl ARM7i_02FA6E68
    mov r1, #1
    ldr r0, [sb, #0xc0]
    str r1, [sp, #0x1c]
    bl ARM7i_MapState_02FA72FC
    str r0, [sp, #0x18]
    ldr r0, [sb, #0xc4]
    bl ARM7i_MapState_02FA72FC
    str r0, [sp, #0x14]
    ldr r0, [sb, #0xc8]
    cmp r0, #4
    beq _L02fa7888
    cmp r0, #8
    bne _L02fa7910
_L02fa7888:
    cmp r0, #4
    moveq r0, #0
    streq r0, [sp, #0x1c]
    add r0, r7, #0x68
    str r0, [sp, #0x20]
    mov r6, #0
_L02fa78a0:
    add r0, r7, r6, lsl #2
    ldr r0, [r0, #0xa8]
    cmp r0, #0
    beq _L02fa7904
    mov r1, #1
    str r1, [sp, #0x1c]
    mov r5, r1
    ldr r1, [r7, #0xb8]
    ldr r2, [pc, #0x2d4]
    cmp r6, r1
    moveq r1, r5
    movne r1, #0
    str r1, [sp]
    ldr r1, [pc, #0x2c4]
    mov r3, r6
    str r1, [sp, #4]
    mov r1, #0
    str r1, [sp, #8]
    ldr r1, [sp, #0x20]
    add r1, r1, r6, lsl #4
    str r1, [sp, #0xc]
    str r0, [sp, #0x10]
    mov r0, sb
    mov r1, #1
    bl ARM7i_02FA6768
_L02fa7904:
    add r6, r6, #1
    cmp r6, #4
    blt _L02fa78a0
_L02fa7910:
    ldr r0, [sb, #0xc8]
    add r6, sp, #0x8c
    cmp r0, #0x10
    bne _L02fa792c
    mov r0, sb
    mov r1, r7
    bl ARM7i_02FA67F4
_L02fa792c:
    ldr r1, [sp, #0x1c]
    mov r0, sb
    bl ARM7i_CallOp28_02FA7BD4
    mov r0, sb
    mov r1, #3
    bl ARM7i_SetState_02FA6FB4
    add r0, sp, #0x38
    mov r1, #0
    mov r2, #0x54
    bl ARM7i_Fill_02FA2288
    cmp r8, #0
    addne r0, r8, #6
    strne r8, [sp, #0x38]
    strne r0, [sp, #0x3c]
    ldrne r0, [r8, #0x28]
    strne r0, [sp, #0x40]
    ldrne r0, [r8, #0x84]
    strne r0, [sp, #0x44]
    ldreq r0, [r7, #0x10]
    streq r0, [sp, #0x3c]
    ldreq r0, [r7, #0x14]
    streq r0, [sp, #0x40]
    ldr r0, [sp, #0x24]
    str r6, [sp, #0x48]
    str r0, [sp, #0x4c]
    ldr r0, [sp, #0x18]
    str r0, [sp, #0x50]
    ldr r0, [sp, #0x14]
    str r0, [sp, #0x54]
    ldr r1, [sb, #0xc8]
    cmp r1, #8
    bgt _L02fa79d4
    cmp r1, #0
    blt _L02fa7a00
    add r0, pc, r1, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    /* 9 halfword switch offsets from 0x02fa79c4, with original alignment. */
    dcd 0x002c003c
    dcd 0x003c003c
    dcd 0x003c001c
    dcd 0x003c003c
    dcd 0x00220024
_L02fa79d4:
    cmp r1, #0x10
    beq _L02fa79f8
    b _L02fa7a00
    mov r0, #2
    b _L02fa7a04
    mov r0, #3
    b _L02fa7a04
    mov r0, #0
    b _L02fa7a04
_L02fa79f8:
    mov r0, #4
    b _L02fa7a04
_L02fa7a00:
    mov r0, #1
_L02fa7a04:
    str r0, [sp, #0x58]
    str r4, [sp, #0x5c]
    str r10, [sp, #0x60]
    mov r0, #0
    add r1, sp, #0x38
    add r4, r7, #0x68
_L02fa7a1c:
    add r2, r7, r0, lsl #2
    ldr r2, [r2, #0xa8]
    cmp r2, #0
    addne r3, r4, r0, lsl #4
    addne r2, r1, r0, lsl #2
    strne r3, [r2, #0x2c]
    add r2, r7, r0, lsl #2
    ldr r3, [r2, #0xa8]
    add r2, r1, r0, lsl #2
    add r0, r0, #1
    str r3, [r2, #0x3c]
    cmp r0, #4
    blt _L02fa7a1c
    ldr r0, [r7, #0xb8]
    str r0, [sp, #0x84]
    ldr r0, [sb, #0x128]
    cmp r0, #0
    mvnne r0, #0
    bne _L02fa7a88
    ldr r0, [sb, #0xe4]
    ldr r2, [r0, #0x3c]
    cmp r2, #0
    mvneq r0, #0
    beq _L02fa7a88
    ldr r0, [sb, #0xd4]
    mov lr, pc
    bx r2
_L02fa7a88:
    cmp r0, #0
    ldr r0, [sb, #0xc8]
    movlt r11, #1
    cmp r0, #0x10
    bne _L02fa7ad4
    mov r0, sb
    mov r1, r7
    bl ARM7i_02FA67F4
    ldr r0, [pc, #0xf4]
    mov r1, sb
    mov r2, #0
    bl ARM7i_02FA370C
    mov r0, sb
    add r1, sb, #0x9c
    bl ARM7i_RemoveAddress_02FA69E0
    mov r0, sb
    mov r1, #7
    bl ARM7i_SetState_02FA6FB4
    b _L02fa7aec
_L02fa7ad4:
    mov r1, #5
    cmp r11, #0
    moveq r1, #0xa
    mov r0, sb
    mov r2, #0
    bl ARM7i_02FA6CD0
_L02fa7aec:
    cmp r5, #0
    beq _L02fa7b7c
    add r1, sp, #0x28
    mov r0, sb
    bl ARM7i_CallOp50_02FA7C00
    cmp r0, #0
    bne _L02fa7b7c
    ldr r0, [sp, #0x34]
    tst r0, #2
    beq _L02fa7b7c
    ldr r4, [pc, #0x84]
    ldr r6, [pc, #0x7c]
    mov r5, #0
    add r8, r7, #0x68
_L02fa7b24:
    add r0, r7, r5, lsl #2
    ldr r3, [r0, #0xa8]
    cmp r3, #0
    beq _L02fa7b70
    ldr r0, [r7, #0xb8]
    mov r1, #1
    cmp r5, r0
    moveq r0, #1
    movne r0, #0
    stmia sp, {r0, r4}
    mov r0, #0
    str r0, [sp, #8]
    add r0, r8, r5, lsl #4
    str r0, [sp, #0xc]
    str r3, [sp, #0x10]
    mov r0, sb
    mov r2, r6
    mov r3, r5
    bl ARM7i_02FA6768
_L02fa7b70:
    add r5, r5, #1
    cmp r5, #4
    blt _L02fa7b24
_L02fa7b7c:
    ldr r0, [sb, #0xec]
    mov r1, r7
    str r7, [sb, #0xbc]
    bl ARM7i_SetWord134IfPresent_02FA6158
_L02fa7b8c:
    add sp, sp, #0xdc
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fa7048 /* literal loaded at 0x02fa7700 */
    dcd 0x02fcbd20 /* literal loaded at 0x02fa78c0, 0x02fa7b18 */
    dcd 0x02fcbd28 /* literal loaded at 0x02fa78d4, 0x02fa7b14 */
    dcd 0x02fa6c38 /* literal loaded at 0x02fa7aa8 */
}
#endif

#if ARM7I_FUNCTION == 0x02fa7f40
#pragma thumb off
extern void ARM7i_CallOp08_02FA809C(void);
extern void ARM7i_Copy_02FA2230(void);
extern void func_037c7798(void);
extern void func_037c7ca0(void);
/* rom: 0x02fa7f40; 348 bytes; arm. */
asm void ARM7I_02FA7F40(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #0x28
    mov r4, r0
    ldr r0, [r4, #0x128]
    add r8, sp, #0
    cmp r0, #0
    movne r0, #0
    bne _L02fa808c
    ldr r0, [r4, #0xe4]
    ldr r2, [r0, #0xc]
    cmp r2, #0
    mvneq r5, #0
    beq _L02fa7f88
    ldr r0, [r4, #0xd4]
    add r1, sp, #6
    mov lr, pc
    bx r2
    mov r5, r0
_L02fa7f88:
    cmp r5, #0
    movlt r0, #0
    blt _L02fa808c
    ldr r0, [r4, #0x128]
    cmp r0, #0
    beq _L02fa7fb4
    add r0, sp, #0
    add r1, r4, #0x9c
    mov r2, #6
    bl ARM7i_Copy_02FA2230
    b _L02fa7fcc
_L02fa7fb4:
    add r1, sp, #0
    mov r0, r4
    bl ARM7i_CallOp08_02FA809C
    cmp r0, #0
    movlt r0, #0
    blt _L02fa808c
_L02fa7fcc:
    ldr r0, [r4, #0x90]
    ldr r0, [r0, #0x10]
    cmp r0, #0
    bne _L02fa8000
    ldr r0, [r4, #0xe4]
    cmp r0, #0
    beq _L02fa8000
    ldr r0, [r0]
    ldr r1, [pc, #0xa4]
    bl func_037c7ca0
    cmp r0, #0
    moveq r6, #1
    beq _L02fa8004
_L02fa8000:
    mov r6, #0
_L02fa8004:
    ldr r0, [r4, #0x90]
    add sb, sp, #6
    ldr r4, [r0]
    mov r7, #6
    b _L02fa8080
_L02fa8018:
    ldr r0, [r4, #0xd4]
    cmp r0, #0
    bne _L02fa807c
    ldr r0, [r4, #0x14]
    cmp r5, r0
    bne _L02fa8048
    ldr r1, [r4, #0x10]
    mov r0, sb
    mov r2, r5
    bl func_037c7798
    cmp r0, #0
    beq _L02fa8050
_L02fa8048:
    cmp r6, #0
    beq _L02fa807c
_L02fa8050:
    ldr r0, [r4, #0x24]
    cmp r0, #0
    beq _L02fa8074
    mov r0, r8
    mov r2, r7
    add r1, r4, #0x1c
    bl func_037c7798
    cmp r0, #0
    bne _L02fa807c
_L02fa8074:
    mov r0, r4
    b _L02fa808c
_L02fa807c:
    ldr r4, [r4]
_L02fa8080:
    cmp r4, #0
    bne _L02fa8018
    mov r0, #0
_L02fa808c:
    add sp, sp, #0x28
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    bx lr
    dcd 0x02fcbd34 /* literal loaded at 0x02fa7fec */
}
#endif

#if ARM7I_FUNCTION == 0x02fa8730
#pragma thumb off
extern void ARM7i_02FA2314(void);
extern void ARM7i_02FA340C(void);
extern void ARM7i_02FA3FA0(void);
extern void ARM7i_02FA6164(void);
extern void ARM7i_02FA85F0(void);
extern void ARM7i_CallOp50_02FA7C00(void);
extern void ARM7i_Calloc_02FA2124(void);
extern void ARM7i_Create_02FA604C(void);
extern void ARM7i_Free_02FA21E0(void);
extern void ARM7i_SetParam_02FA61A0(void);
extern void ARM7i_SetWord104IfPresent_02FA6194(void);
extern void ARM7i_SetWords140IfPresent_02FA6184(void);
extern void ARM7i_Start_02FA83CC(void);
extern void ARM7i_StrDup_02FA22D0(void);
extern void func_037c7c80(void);
extern void func_037c7ca0(void);
/* rom: 0x02fa8730; 1216 bytes; arm. */
asm void ARM7I_02FA8730(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x10
    mov sb, r1
    movs r10, r0
    cmpne sb, #0
    mov r5, #1
    mov r11, #0
    moveq r0, #0
    beq _L02fa8ba0
    mov r0, #0x134
    bl ARM7i_Calloc_02FA2124
    movs r6, r0
    moveq r6, r11
    strne r5, [r6, #0x11c]
    cmp r6, #0
    moveq r0, #0
    beq _L02fa8ba0
    ldr r7, [sb, #8]
    mvneq r1, #0
    beq _L02fa87e4
    ldr r4, [pc, #0x424]
    ldr r0, [r4]
    cmp r0, #0
    mvneq r1, #0
    beq _L02fa87e4
    cmp r7, #0
    streq r0, [r6, #0xe4]
    moveq r1, #0
    beq _L02fa87e4
    mov r8, #0
    b _L02fa87d4
_L02fa87ac:
    ldr r1, [r0]
    mov r0, r7
    bl func_037c7ca0
    cmp r0, #0
    ldreq r0, [pc, #0x3e8]
    moveq r1, #0
    ldreq r0, [r0, r8, lsl #2]
    streq r0, [r6, #0xe4]
    beq _L02fa87e4
    add r8, r8, #1
_L02fa87d4:
    ldr r0, [r4, r8, lsl #2]
    cmp r0, #0
    bne _L02fa87ac
    mvn r1, #0
_L02fa87e4:
    cmp r1, #0
    mvnlt r0, #0
    blt _L02fa88f8
    ldr r0, [sb]
    cmp r0, #0
    beq _L02fa8864
    bl ARM7i_StrDup_02FA22D0
    str r0, [r6, #0x8c]
    bl ARM7i_02FA3FA0
    str r0, [r6, #0x90]
    cmp r0, #0
    mvneq r0, #0
    beq _L02fa88f8
    ldr r1, [sb, #4]
    cmp r1, #0
    beq _L02fa883c
    ldr r0, [r0, #0x18]
    bl ARM7i_Free_02FA21E0
    ldr r0, [sb, #4]
    bl ARM7i_StrDup_02FA22D0
    ldr r1, [r6, #0x90]
    str r0, [r1, #0x18]
_L02fa883c:
    ldr r0, [sb, #0xc]
    cmp r0, #0
    beq _L02fa8874
    ldr r0, [r6, #0x90]
    ldr r0, [r0, #0x30]
    bl ARM7i_Free_02FA21E0
    ldr r1, [sb, #0xc]
    ldr r0, [r6, #0x90]
    str r1, [r0, #0x30]
    b _L02fa8874
_L02fa8864:
    ldr r0, [sb, #4]
    ldr r1, [sb, #0xc]
    bl ARM7i_02FA340C
    str r0, [r6, #0x90]
_L02fa8874:
    ldr r0, [r6, #0x90]
    cmp r0, #0
    mvneq r0, #0
    beq _L02fa88f8
    ldr r0, [sb, #0x10]
    cmp r0, #0
    mvneq r0, #0
    beq _L02fa88f8
    bl func_037c7c80
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    cmp r0, #0x64
    mvnhs r0, #0
    bhs _L02fa88f8
    ldr r1, [sb, #0x10]
    mov r4, #0x64
    mov r2, r4
    add r0, r6, #0x16
    bl ARM7i_02FA2314
    ldr r0, [sb, #0x14]
    cmp r0, #0
    beq _L02fa88f4
    bl func_037c7c80
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    cmp r0, #0x10
    subhs r0, r4, #0x65
    bhs _L02fa88f8
    ldr r1, [sb, #0x14]
    add r0, r6, #0x7a
    mov r2, #0x10
    bl ARM7i_02FA2314
_L02fa88f4:
    mov r0, #0
_L02fa88f8:
    cmp r0, #0
    bne _L02fa8b74
    ldr r0, [r6, #0xe4]
    ldr r7, [r10, #8]
    ldr r2, [r0, #0x18]
    cmp r2, #0
    moveq r0, #0
    beq _L02fa8928
    mov r0, r6
    add r1, r6, #0x16
    mov lr, pc
    bx r2
_L02fa8928:
    str r0, [r6, #0xd4]
    cmp r0, #0
    mvneq r0, #0
    beq _L02fa8b6c
    ldr r1, [r6, #0xe4]
    ldr r3, [r6, #0x90]
    ldr r2, [r1, #0x20]
    ldr r1, [r3, #0x30]
    cmp r2, #0
    moveq r0, #0
    beq _L02fa895c
    mov lr, pc
    bx r2
_L02fa895c:
    cmp r0, #0
    mvnlt r0, #0
    blt _L02fa8b6c
    ldr r0, [r6, #0xe4]
    ldr r1, [r0, #0x58]
    cmp r1, #0
    moveq r4, #0
    beq _L02fa898c
    ldr r0, [r6, #0xd4]
    mov lr, pc
    bx r1
    mov r4, r0
_L02fa898c:
    cmp r4, #0
    beq _L02fa89b8
    mov r0, r4
    add r1, r6, #0x16
    bl func_037c7ca0
    cmp r0, #0
    beq _L02fa89b8
    mov r1, r4
    add r0, r6, #0x16
    mov r2, #0x64
    bl ARM7i_02FA2314
_L02fa89b8:
    mov r4, #0x4c
    mov r0, r4
    bl ARM7i_Calloc_02FA2124
    cmp r0, #0
    subeq r0, r4, #0x4d
    beq _L02fa8a68
    ldr r2, [pc, #0x1d8]
    str r6, [r0]
    str r2, [r0, #4]
    ldr r1, [pc, #0x1d0]
    ldr r2, [pc, #0x1d0]
    str r1, [r0, #8]
    str r2, [r0, #0xc]
    ldr r1, [pc, #0x1c8]
    ldr r2, [pc, #0x1c8]
    str r1, [r0, #0x10]
    str r2, [r0, #0x14]
    ldr r1, [pc, #0x1c0]
    ldr r2, [pc, #0x1c0]
    str r1, [r0, #0x18]
    str r2, [r0, #0x1c]
    ldr r1, [pc, #0x1b8]
    ldr r2, [pc, #0x1b8]
    str r1, [r0, #0x20]
    str r2, [r0, #0x24]
    ldr r1, [pc, #0x1b0]
    ldr r2, [pc, #0x1b0]
    str r1, [r0, #0x28]
    str r2, [r0, #0x2c]
    ldr r1, [pc, #0x1a8]
    ldr r2, [pc, #0x1a8]
    str r1, [r0, #0x34]
    str r2, [r0, #0x30]
    ldr r1, [pc, #0x1a0]
    ldr r2, [pc, #0x1a0]
    str r1, [r0, #0x40]
    ldr r1, [pc, #0x19c]
    str r2, [r0, #0x44]
    str r1, [r0, #0x48]
    bl ARM7i_Create_02FA604C
    str r0, [r6, #0xec]
    cmp r0, #0
    subeq r0, r4, #0x4d
    movne r0, #0
_L02fa8a68:
    cmp r0, #0
    mvnlt r0, #0
    blt _L02fa8b6c
    ldrsb r0, [r6, #0x7a]
    add r2, r6, #0x7a
    cmp r0, #0
    ldr r0, [r6, #0xec]
    moveq r2, #0
    add r1, r6, #0x16
    bl ARM7i_SetWords140IfPresent_02FA6184
    ldr r0, [r6, #0xec]
    ldr r1, [r6, #0xf0]
    bl ARM7i_SetWord104IfPresent_02FA6194
    ldr r0, [r6, #0x90]
    ldr r2, [r0, #0x34]
    cmp r2, #0
    beq _L02fa8ac4
    ldr r0, [r6, #0xec]
    mov r1, r11
    bl ARM7i_SetParam_02FA61A0
    cmp r0, #0
    subne r0, r11, #1
    bne _L02fa8b6c
_L02fa8ac4:
    ldr r0, [r6, #0x90]
    ldr r2, [r0, #0x38]
    cmp r2, #0
    beq _L02fa8aec
    ldr r0, [r6, #0xec]
    mov r1, r5
    bl ARM7i_SetParam_02FA61A0
    cmp r0, #0
    subne r0, r5, #2
    bne _L02fa8b6c
_L02fa8aec:
    ldr r0, [r6, #0x90]
    ldr r2, [r0, #0x3c]
    cmp r2, #0
    beq _L02fa8b18
    ldr r0, [r6, #0xec]
    mov r4, #2
    mov r1, r4
    bl ARM7i_SetParam_02FA61A0
    cmp r0, #0
    subne r0, r4, #3
    bne _L02fa8b6c
_L02fa8b18:
    mov r0, r6
    mov r1, r7
    bl ARM7i_Start_02FA83CC
    cmp r0, #0
    mvnlt r0, #0
    blt _L02fa8b6c
    ldr r0, [r6, #0xec]
    add r1, r6, #0x10
    bl ARM7i_02FA6164
    mvns r0, #0
    str r0, [r6, #0xf4]
    beq _L02fa8b6c
    add r1, sp, #0
    mov r0, r6
    bl ARM7i_CallOp50_02FA7C00
    cmp r0, #0
    bne _L02fa8b68
    ldr r0, [sp, #0xc]
    tst r0, #4
    strne r5, [r6, #0x128]
_L02fa8b68:
    mov r0, #0
_L02fa8b6c:
    cmp r0, #0
    beq _L02fa8b8c
_L02fa8b74:
    mov r0, r6
    bl ARM7i_02FA85F0
    mov r0, r6
    bl ARM7i_Free_02FA21E0
    mov r0, #0
    b _L02fa8ba0
_L02fa8b8c:
    str r10, [r6]
    ldr r1, [r10]
    mov r0, r6
    str r1, [r6, #4]
    str r6, [r10]
_L02fa8ba0:
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fcbd4c /* literal loaded at 0x02fa8780, 0x02fa87bc */
    dcd 0x02fa8230 /* literal loaded at 0x02fa89d0 */
    dcd 0x02fa823c /* literal loaded at 0x02fa89dc */
    dcd 0x02fa81b4 /* literal loaded at 0x02fa89e0 */
    dcd 0x02fa8250 /* literal loaded at 0x02fa89ec */
    dcd 0x02fa8244 /* literal loaded at 0x02fa89f0 */
    dcd 0x02fa82a0 /* literal loaded at 0x02fa89fc */
    dcd 0x02fa7048 /* literal loaded at 0x02fa8a00 */
    dcd 0x02fa825c /* literal loaded at 0x02fa8a0c */
    dcd 0x02fa8268 /* literal loaded at 0x02fa8a10 */
    dcd 0x02fa8160 /* literal loaded at 0x02fa8a1c */
    dcd 0x02fa7f04 /* literal loaded at 0x02fa8a20 */
    dcd 0x02fa80c8 /* literal loaded at 0x02fa8a2c */
    dcd 0x02fa8200 /* literal loaded at 0x02fa8a30 */
    dcd 0x02fa67d4 /* literal loaded at 0x02fa8a3c */
    dcd 0x02fa67e4 /* literal loaded at 0x02fa8a40 */
    dcd 0x02fa82e0 /* literal loaded at 0x02fa8a48 */
}
#endif

#if ARM7I_FUNCTION == 0x02fa9100
#pragma thumb off
extern void ARM7I_02FA44D0(void);
extern void ARM7I_02FA4AB0(void);
extern void ARM7I_02FA7684(void);
extern void ARM7I_02FA7F40(void);
extern void ARM7i_02FA204C(void);
extern void ARM7i_02FA2074(void);
extern void ARM7i_02FA3604(void);
extern void ARM7i_02FA370C(void);
extern void ARM7i_02FA3DC4(void);
extern void ARM7i_02FA4340(void);
extern void ARM7i_02FA60D4(void);
extern void ARM7i_02FA6114(void);
extern void ARM7i_02FA66E0(void);
extern void ARM7i_02FA6924(void);
extern void ARM7i_02FA6934(void);
extern void ARM7i_02FA6A50(void);
extern void ARM7i_02FA6BD0(void);
extern void ARM7i_02FA6C1C(void);
extern void ARM7i_02FA6CD0(void);
extern void ARM7i_02FA6D58(void);
extern void ARM7i_02FA6E68(void);
extern void ARM7i_02FA7C2C(void);
extern void ARM7i_02FA7CB8(void);
extern void ARM7i_02FA7D44(void);
extern void ARM7i_02FA8EB8(void);
extern void ARM7i_02FA8EF8(void);
extern void ARM7i_CallOps24_02FA8E8C(void);
extern void ARM7i_Configure_02FA6D8C(void);
extern void ARM7i_Copy_02FA2230(void);
extern void ARM7i_Fill_02FA2288(void);
extern void ARM7i_Nop_02FA436C(void);
extern void ARM7i_Nop_02FA6D88(void);
extern void ARM7i_SetState_02FA6FB4(void);
extern void ARM7i_SetWord134IfPresent_02FA6158(void);
extern void ARM7i_Start_02FA83CC(void);
extern void func_037c7798(void);
extern void func_037c7ca0(void);
/* rom: 0x02fa9100; 2584 bytes; arm. */
asm void ARM7I_02FA9100(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x94
    add r6, sp, #0x18
    mov r4, r0
    mov r7, r2
    cmp r1, #5
    bhi _L02fa9b00
    add r1, pc, r1, lsl #1
    ldrh r1, [r1, #4]
    add pc, pc, r1
    /* 6 halfword switch offsets from 0x02fa912c, with original alignment. */
    dcd 0x01dc0008
    dcd 0x0308025c
    dcd 0x09640958
    cmp r7, #0
    beq _L02fa9144
    mov r1, r7
    bl ARM7I_02FA8F10
_L02fa9144:
    mov r0, r4
    mov r1, #4
    bl ARM7i_SetState_02FA6FB4
    ldr r0, [r4, #0x128]
    cmp r0, #0
    beq _L02fa916c
    add r0, sp, #0x18
    add r1, r4, #0x9c
    mov r2, #6
    bl ARM7i_Copy_02FA2230
_L02fa916c:
    ldr r0, [r4, #0x128]
    cmp r0, #0
    bne _L02fa91bc
    ldr r0, [r4, #0xe4]
    ldr r2, [r0, #8]
    cmp r2, #0
    mvneq r0, #0
    beq _L02fa919c
    ldr r0, [r4, #0xd4]
    add r1, sp, #0x18
    mov lr, pc
    bx r2
_L02fa919c:
    cmp r0, #0
    blt _L02fa92b0
    add r0, sp, #0x18
    add r1, r4, #0x9c
    mov r2, #6
    bl func_037c7798
    cmp r0, #0
    beq _L02fa92b0
_L02fa91bc:
    mov r1, r6
    mov r2, #6
    add r0, r4, #0x9c
    bl ARM7i_Copy_02FA2230
    mov r2, #6
    add r0, r4, #0xa2
    mov r1, #0
    bl ARM7i_Fill_02FA2288
    mov r0, r4
    bl ARM7i_02FA8EF8
    cmp r0, #0
    beq _L02fa91f8
    mov r0, r4
    mov r1, r6
    bl ARM7i_02FA6E68
_L02fa91f8:
    ldr r0, [r4, #0x90]
    ldr r0, [r0, #0x10]
    cmp r0, #1
    bne _L02fa9218
    ldr r0, [r4, #0xbc]
    cmp r0, #0
    movne r0, #0
    bne _L02fa9298
_L02fa9218:
    mov r0, r4
    bl ARM7I_02FA7F40
    movs r6, r0
    mvneq r0, #0
    beq _L02fa9298
    ldr r0, [r6, #0xd4]
    cmp r0, #0
    mvnne r0, #0
    bne _L02fa9298
    ldr r0, [r6, #0x58]
    tst r0, #0x33
    beq _L02fa9270
    mov r0, #0x50
    str r0, [sp, #0x20]
    add r5, sp, #0x20
    add r3, sp, #0x44
    mov r0, r4
    mov r2, r6
    mov r1, #0
    str r5, [sp]
    bl ARM7I_02FA7360
    b _L02fa927c
_L02fa9270:
    mov r0, r4
    mov r1, r6
    bl ARM7i_Configure_02FA6D8C
_L02fa927c:
    ldr r0, [r4, #0xec]
    mov r1, r6
    str r6, [r4, #0xbc]
    bl ARM7i_SetWord134IfPresent_02FA6158
    mov r0, r4
    bl ARM7i_Nop_02FA6D88
    mov r0, #0
_L02fa9298:
    cmp r0, #0
    bge _L02fa92b0
    mov r0, r4
    mov r1, #3
    bl ARM7i_02FA7C2C
    b _L02fa9b00
_L02fa92b0:
    ldr r0, [r4, #0xec]
    add r1, sp, #0x18
    bl ARM7i_02FA60D4
    ldr r0, [r4, #8]
    bl ARM7i_Nop_02FA436C
    ldr r0, [r4, #0xc8]
    mov r2, #0
    cmp r0, #4
    cmpne r0, #0x10
    str r2, [r4, #0x104]
    mov r0, r4
    bne _L02fa92f4
    bl ARM7i_02FA6D58
    mov r0, r4
    mov r1, #7
    bl ARM7i_SetState_02FA6FB4
    b _L02fa92fc
_L02fa92f4:
    mov r1, #0xa
    bl ARM7i_02FA6CD0
_L02fa92fc:
    mov r0, r4
    bl ARM7i_02FA6C1C
    b _L02fa9b00
    ldr r0, [r4, #0xc8]
    mov r6, #1
    cmp r0, #0x10
    beq _L02fa9b00
    ldr r0, [r4, #0xf8]
    ldr r1, [pc, #0x7e8]
    cmp r0, #4
    addge r5, r4, #0x9c
    mov r0, r5
    mov r2, #6
    bl func_037c7798
    cmp r0, #0
    addeq r5, r4, #0xa2
    moveq r6, #0
    mov r0, r4
    mov r1, r5
    mov r2, r6
    bl ARM7i_02FA6934
    ldr r0, [r4, #0xec]
    bl ARM7i_02FA6114
    mov r0, r4
    bl ARM7i_02FA8EF8
    cmp r0, #0
    beq _L02fa937c
    mov r2, #0
    mov r0, r4
    add r1, r4, #0x9c
    str r2, [r4, #0x114]
    bl ARM7i_02FA6E68
_L02fa937c:
    mov r0, r4
    bl ARM7i_02FA8EB8
    b _L02fa9b00
    cmp r7, #0
    ldrne r0, [r7]
    mov r1, #1
    cmpne r0, #0
    movne r2, #1
    ldr r0, [r4, #0xec]
    moveq r2, #0
    bl ARM7I_02FA4AB0
    add r0, sp, #0x10
    bl ARM7i_02FA2074
    ldr r1, [r4, #0x98]
    cmp r1, #0
    beq _L02fa9428
    ldr r0, [sp, #0x10]
    sub r0, r0, r1
    cmp r0, #0x3c
    bgt _L02fa9428
    ldr r1, [pc, #0x73c]
    mov r2, #1
    mov r0, #0
    str r2, [r4, #0x94]
    bl ARM7i_02FA204C
    mov r0, r4
    mov r1, #1
    bl ARM7i_CallOps24_02FA8E8C
    mov r0, r4
    mov r1, #0xe
    bl ARM7i_02FA7CB8
    ldr r5, [pc, #0x714]
    mov r1, r4
    mov r0, r5
    mov r2, #0
    bl ARM7i_02FA370C
    mov r0, #0
    mov r2, r5
    str r0, [sp]
    mov r1, r0
    mov r0, #0x3c
    mov r3, r4
    bl ARM7i_02FA3604
_L02fa9428:
    ldr r0, [sp, #0x10]
    str r0, [r4, #0x98]
    b _L02fa9b00
    ldr r1, [r4, #0x12c]
    mov r8, #0
    str r8, [sp, #8]
    cmp r1, #0
    bne _L02fa9b00
    bl ARM7i_02FA7D44
    cmp r0, #0
    ldr r0, [r4, #0x90]
    ldr r0, [r0, #0x10]
    bge _L02fa946c
    cmp r0, #2
    beq _L02fa9b00
    mov r1, #1
    b _L02fa9a54
_L02fa946c:
    cmp r0, #2
    beq _L02fa9b00
    ldr r0, [r4, #0xb8]
    cmp r0, #0
    bne _L02fa9b00
    ldr r11, [r4, #0xdc]
    ldr r10, [r4, #0xe0]
    b _L02fa981c
_L02fa948c:
    mov sb, #0
    b _L02fa97dc
_L02fa9494:
    ldr r0, [r1, #4]
    mov r8, #0
    ldr r0, [r0, sb, lsl #2]
    mov r7, r8
    str r0, [sp, #0xc]
    b _L02fa966c
_L02fa94ac:
    mov r0, #0xa4
    mla r6, r7, r0, r11
    mov r0, r4
    mov r1, r6
    bl ARM7i_02FA6924
    cmp r0, #0
    beq _L02fa94d4
    ldr r0, [r0, #0xc]
    cmp r0, #1
    bgt _L02fa9668
_L02fa94d4:
    ldrh r0, [r6, #0x88]
    tst r0, #2
    bne _L02fa9668
    ldr r0, [r6, #0x54]
    cmp r0, #0
    bne _L02fa94f8
    ldr r0, [r6, #0x80]
    cmp r0, #0
    beq _L02fa9668
_L02fa94f8:
    ldr r5, [sp, #0xc]
    b _L02fa9660
_L02fa9500:
    ldr r0, [r5, #0xd4]
    cmp r0, #0
    bne _L02fa965c
    ldr r0, [r5, #0x14]
    cmp r0, #0
    beq _L02fa9538
    ldr r2, [r6, #0x28]
    cmp r2, r0
    bne _L02fa965c
    add r0, r6, #6
    ldr r1, [r5, #0x10]
    bl func_037c7798
    cmp r0, #0
    bne _L02fa965c
_L02fa9538:
    ldr r0, [r5, #0x24]
    cmp r0, #0
    beq _L02fa95bc
    mov r0, r6
    add r1, r5, #0x1c
    mov r2, #6
    bl func_037c7798
    cmp r0, #0
    bne _L02fa965c
    b _L02fa95bc
_L02fa9560:
    add r0, r6, #0x58
    add r2, sp, #0x24
    bl ARM7I_02FA44D0
    cmp r0, #0
    bne _L02fa9630
    ldr r1, [sp, #0x24]
    ldr r0, [r5, #0x5c]
    tst r1, r0
    beq _L02fa9630
    ldr r1, [sp, #0x28]
    ldr r0, [r5, #0x50]
    tst r1, r0
    beq _L02fa9630
    ldr r1, [sp, #0x2c]
    ldr r0, [r5, #0x54]
    tst r1, r0
    beq _L02fa9630
    ldr r1, [sp, #0x30]
    ldr r0, [r5, #0x58]
    tst r1, r0
    beq _L02fa9630
_L02fa95b4:
    mov r0, #1
    b _L02fa964c
_L02fa95bc:
    ldr r0, [r5, #0x5c]
    tst r0, #2
    beq _L02fa9630
    ldr r1, [r6, #0x80]
    cmp r1, #0
    bne _L02fa9560
    b _L02fa9630
_L02fa95d8:
    add r0, r6, #0x2c
    add r2, sp, #0x24
    bl ARM7I_02FA44D0
    cmp r0, #0
    bne _L02fa9648
    ldr r1, [sp, #0x24]
    ldr r0, [r5, #0x5c]
    tst r1, r0
    beq _L02fa9648
    ldr r1, [sp, #0x28]
    ldr r0, [r5, #0x50]
    tst r1, r0
    beq _L02fa9648
    ldr r1, [sp, #0x2c]
    ldr r0, [r5, #0x54]
    tst r1, r0
    beq _L02fa9648
    ldr r1, [sp, #0x30]
    ldr r0, [r5, #0x58]
    tst r1, r0
    beq _L02fa9648
    b _L02fa95b4
_L02fa9630:
    ldr r0, [r5, #0x5c]
    tst r0, #1
    beq _L02fa9648
    ldr r1, [r6, #0x54]
    cmp r1, #0
    bne _L02fa95d8
_L02fa9648:
    mov r0, #0
_L02fa964c:
    cmp r0, #0
    movne r8, r6
    strne r5, [sp, #8]
    bne _L02fa9668
_L02fa965c:
    ldr r5, [r5, #4]
_L02fa9660:
    cmp r5, #0
    bne _L02fa9500
_L02fa9668:
    add r7, r7, #1
_L02fa966c:
    cmp r7, r10
    bge _L02fa967c
    cmp r8, #0
    beq _L02fa94ac
_L02fa967c:
    mov r7, #0
    b _L02fa97c0
_L02fa9684:
    mov r0, #0xa4
    mla r5, r7, r0, r11
    mov r0, r4
    mov r1, r5
    bl ARM7i_02FA6924
    cmp r0, #0
    beq _L02fa96ac
    ldr r0, [r0, #0xc]
    cmp r0, #1
    bgt _L02fa97bc
_L02fa96ac:
    ldr r6, [sp, #0xc]
    b _L02fa97b4
_L02fa96b4:
    ldr r0, [r6, #0xd4]
    cmp r0, #0
    bne _L02fa97b0
    ldr r0, [r5, #0x28]
    add r3, r5, #6
    str r0, [sp]
    mov r0, #0
    str r0, [sp, #4]
    ldr r0, [r6, #0x10]
    ldr r1, [r6, #0x14]
    ldr r2, [r6, #0x18]
    bl ARM7i_02FA3DC4
    cmp r0, #0
    beq _L02fa97b0
    ldr r0, [r6, #0x24]
    cmp r0, #0
    beq _L02fa9710
    mov r0, r5
    add r1, r6, #0x1c
    mov r2, #6
    bl func_037c7798
    cmp r0, #0
    bne _L02fa97b0
_L02fa9710:
    ldr r0, [r6, #0x58]
    tst r0, #4
    bne _L02fa9724
    tst r0, #8
    beq _L02fa97b0
_L02fa9724:
    tst r0, #3
    beq _L02fa9740
    ldr r0, [r5, #0x54]
    cmp r0, #0
    ldreq r0, [r5, #0x80]
    cmpeq r0, #0
    bne _L02fa97b0
_L02fa9740:
    ldr r1, [r6, #0xc0]
    mov r0, #0
    cmp r1, #0
    movne r0, #1
    bne _L02fa9794
    mov r2, r0
    b _L02fa9774
_L02fa975c:
    add r1, r6, r2, lsl #2
    ldr r1, [r1, #0xa8]
    cmp r1, #0
    movne r0, #1
    bne _L02fa977c
    add r2, r2, #1
_L02fa9774:
    cmp r2, #4
    blt _L02fa975c
_L02fa977c:
    ldrh r1, [r5, #0x88]
    tst r1, #0x10
    bne _L02fa9794
    cmp r0, #0
    moveq r0, #1
    movne r0, #0
_L02fa9794:
    cmp r0, #0
    beq _L02fa97b0
    ldrh r0, [r5, #0x88]
    tst r0, #2
    moveq r8, r5
    streq r6, [sp, #8]
    beq _L02fa97bc
_L02fa97b0:
    ldr r6, [r6, #4]
_L02fa97b4:
    cmp r6, #0
    bne _L02fa96b4
_L02fa97bc:
    add r7, r7, #1
_L02fa97c0:
    cmp r7, r10
    bge _L02fa97d0
    cmp r8, #0
    beq _L02fa9684
_L02fa97d0:
    cmp r8, #0
    bne _L02fa97ec
    add sb, sb, #1
_L02fa97dc:
    ldr r1, [r4, #0x90]
    ldr r0, [r1, #8]
    cmp sb, r0
    blt _L02fa9494
_L02fa97ec:
    cmp r8, #0
    bne _L02fa9814
    ldr r0, [r4, #0x118]
    cmp r0, #0
    beq _L02fa9814
    mov r0, r4
    bl ARM7i_02FA6A50
    cmp r0, #0
    beq _L02fa9824
    b _L02fa981c
_L02fa9814:
    cmp r8, #0
    beq _L02fa9824
_L02fa981c:
    cmp r8, #0
    beq _L02fa948c
_L02fa9824:
    cmp r8, #0
    mov r7, #4
    mov r5, #6
    mov r6, #1
    mov r11, #0
    beq _L02fa9898
    ldr r0, [r4, #0xb4]
    cmp r0, #0
    bne _L02fa9884
    mov r0, r8
    mov r2, r5
    add r1, r4, #0x9c
    bl func_037c7798
    cmp r0, #0
    beq _L02fa9b00
    ldr r0, [r4, #0xf8]
    cmp r0, #3
    bne _L02fa9884
    mov r0, r8
    mov r2, r5
    add r1, r4, #0xa2
    bl func_037c7798
    cmp r0, #0
    beq _L02fa9b00
_L02fa9884:
    ldr r2, [sp, #8]
    mov r0, r4
    mov r1, r8
    bl ARM7I_02FA7684
    b _L02fa9b00
_L02fa9898:
    ldr r0, [r4, #0x90]
    ldr r8, [r0]
    b _L02fa98b4
_L02fa98a4:
    ldr r0, [r8, #0xd0]
    cmp r0, #0
    bne _L02fa98bc
    ldr r8, [r8]
_L02fa98b4:
    cmp r8, #0
    bne _L02fa98a4
_L02fa98bc:
    cmp r8, #0
    mvneq r0, #0
    beq _L02fa9a44
    ldr r0, [r4, #0xe4]
    str r8, [r4, #0xbc]
    ldr r2, [r0, #0x88]
    cmp r2, #0
    mvneq r0, #0
    beq _L02fa98f0
    ldr r0, [r4, #0xd4]
    mov r1, #1
    mov lr, pc
    bx r2
_L02fa98f0:
    cmp r0, #0
    mvnne r0, #0
    bne _L02fa9a44
    ldr r1, [r8, #0xc4]
    cmp r1, #0
    ldrne r0, [r4, #0xe4]
    ldrne r2, [r0, #0x8c]
    cmpne r2, #0
    beq _L02fa9920
    ldr r0, [r4, #0xd4]
    mov lr, pc
    bx r2
_L02fa9920:
    ldr r2, [r8, #0xc8]
    cmp r2, #0
    ldrne r0, [r4, #0xe4]
    ldrne r5, [r0, #0x70]
    cmpne r5, #0
    beq _L02fa994c
    ldr r0, [r4, #0xd4]
    mov r1, #1
    mov r3, #0
    mov lr, pc
    bx r5
_L02fa994c:
    mov sb, #0
    mov r0, r4
    mov r1, sb
    str r7, [r4, #0xc8]
    bl ARM7i_02FA6E68
    str r6, [r4, #0xc4]
    str r6, [r4, #0xc0]
    mov r10, sb
    add r5, r8, #0x68
_L02fa9970:
    add r0, r8, r10, lsl #2
    ldr r3, [r0, #0xa8]
    cmp r3, #0
    beq _L02fa99c4
    ldr r0, [r8, #0xb8]
    mov r1, r6
    cmp r10, r0
    str r3, [sp]
    movne r1, r11
    mov r0, r4
    mov r2, r10
    add r3, r5, r10, lsl #4
    mov sb, r6
    bl ARM7i_02FA66E0
    add r0, r8, r10, lsl #2
    ldr r0, [r0, #0xa8]
    cmp r0, #5
    movhi r0, r7
    movls r0, #2
    str r0, [r4, #0xc4]
    str r0, [r4, #0xc0]
_L02fa99c4:
    add r10, r10, #1
    cmp r10, #4
    blt _L02fa9970
    ldr r0, [r4, #0xe4]
    ldr r2, [r0, #0x28]
    cmp r2, #0
    beq _L02fa99f0
    ldr r0, [r4, #0xd4]
    mov r1, sb
    mov lr, pc
    bx r2
_L02fa99f0:
    ldr r0, [r4, #0xe4]
    ldr r2, [r0, #0x78]
    cmp r2, #0
    beq _L02fa9a10
    ldr r0, [r4, #0xd4]
    ldr r1, [pc, #0x100]
    mov lr, pc
    bx r2
_L02fa9a10:
    ldr r0, [r4, #0xe4]
    ldr r2, [r8, #0x14]
    ldr r3, [r0, #0x74]
    ldr r1, [r8, #0x10]
    cmp r3, #0
    mvneq r0, #0
    beq _L02fa9a38
    ldr r0, [r4, #0xd4]
    mov lr, pc
    bx r3
_L02fa9a38:
    cmp r0, #0
    mvnne r0, #0
    moveq r0, #0
_L02fa9a44:
    cmp r0, #0
    streq r6, [r4, #0x12c]
    beq _L02fa9b00
    mov r1, #5
_L02fa9a54:
    ldr r2, [r4, #0x120]
    cmp r2, #1
    ldreq r0, [r4, #0x90]
    ldreq r0, [r0, #0x10]
    cmpeq r0, #1
    addeq r0, r2, #1
    streq r0, [r4, #0x120]
    moveq r1, #0
    mov r0, r4
    mov r2, #0
    bl ARM7i_02FA6BD0
    b _L02fa9b00
    mov r1, r7
    bl ARM7I_02FA8F10
    b _L02fa9b00
    mov r1, r7
    add r0, r4, #0x16
    bl func_037c7ca0
    cmp r0, #0
    bne _L02fa9b00
    ldr r0, [r7, #0x64]
    cmp r0, #0
    beq _L02fa9abc
    cmp r0, #1
    beq _L02fa9ae0
    b _L02fa9b00
_L02fa9abc:
    ldr r0, [r4, #0xe8]
    cmp r0, #0
    beq _L02fa9b00
    mov r2, #0
    mov r0, r4
    mov r1, #1
    str r2, [r4, #0xe8]
    bl ARM7i_Start_02FA83CC
    b _L02fa9b00
_L02fa9ae0:
    mov r1, #1
    mov r0, r4
    str r1, [r4, #0xe8]
    bl ARM7i_02FA8EB8
    ldr r0, [r4, #8]
    bl ARM7i_02FA4340
    mov r0, #0
    str r0, [r4, #8]
_L02fa9b00:
    add sp, sp, #0x94
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fcbd44 /* literal loaded at 0x02fa931c, 0x02fa9a04 */
    dcd 0x00002710 /* literal loaded at 0x02fa93cc */
    dcd 0x02fa8e50 /* literal loaded at 0x02fa93f8 */
}
#endif


#if ARM7I_FUNCTION == 0x02fa9e84
#pragma thumb off
extern void ARM7i_TailCall_02FA9FF0(void);
extern void ARM7i_TailCall_02FA9FFC(void);
extern void ARM7i_TailCall_02FAA008(void);
extern void func_037c75d4(void);
extern void func_037c7668(void);
extern void func_037c7c80(void);
/* rom: 0x02fa9e84; 364 bytes; arm. */
asm void ARM7I_02FA9E84(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0xe0
    mov r7, r2
    mov sb, #0
    mov r5, r0
    mov r0, r7
    mov r4, r1
    mov r6, r3
    strb sb, [sp, #1]
    strb sb, [sp]
    bl func_037c7c80
    mov r3, #1
    ldr r2, [sp, #0x108]
    add r8, sp, #1
    add r1, sp, #0
    str r8, [sp, #0x18]
    str r6, [sp, #0x1c]
    str r7, [sp, #0x14]
    ldr r8, [sp, #0x110]
    ldr r6, [sp, #0x10c]
    str r0, [sp, #4]
    str r3, [sp, #8]
    str r2, [sp, #0xc]
    str r1, [sp, #0x20]
    str r3, [sp, #0x10]
    add r7, sp, #0x14
    add r11, sp, #4
    b _L02fa9fdc
_L02fa9ef4:
    sub r10, r8, sb
    cmp r10, #0x14
    blo _L02fa9f58
    add r0, sp, #0x38
    mov r1, #0
    mov r2, #0xa8
    bl func_037c75d4
    add r0, sp, #0x38
    mov r1, r5
    mov r2, r4
    bl ARM7i_TailCall_02FA9FF0
    mov r10, #0
_L02fa9f24:
    ldr r1, [r7, r10, lsl #2]
    ldr r2, [r11, r10, lsl #2]
    add r0, sp, #0x38
    bl ARM7i_TailCall_02FA9FFC
    add r0, r10, #1
    and r10, r0, #0xff
    cmp r10, #4
    blo _L02fa9f24
    add r0, sp, #0x38
    add r1, r6, sb
    bl ARM7i_TailCall_02FAA008
    add sb, sb, #0x14
    b _L02fa9fd0
_L02fa9f58:
    add r6, sp, #0x38
    mov r7, #0
    mov r0, r6
    mov r1, r7
    mov r2, #0xa8
    bl func_037c75d4
    mov r0, r6
    mov r1, r5
    mov r2, r4
    bl ARM7i_TailCall_02FA9FF0
    add r5, sp, #0x14
    add r4, sp, #4
_L02fa9f88:
    ldr r1, [r5, r7, lsl #2]
    ldr r2, [r4, r7, lsl #2]
    mov r0, r6
    bl ARM7i_TailCall_02FA9FFC
    add r0, r7, #1
    and r7, r0, #0xff
    cmp r7, #4
    blo _L02fa9f88
    add r4, sp, #0x24
    mov r0, r6
    mov r1, r4
    bl ARM7i_TailCall_02FAA008
    ldr r1, [sp, #0x10c]
    mov r0, r4
    mov r2, r10
    add r1, r1, sb
    bl func_037c7668
    b _L02fa9fe4
_L02fa9fd0:
    ldrb r0, [sp]
    add r0, r0, #1
    strb r0, [sp]
_L02fa9fdc:
    cmp sb, r8
    blo _L02fa9ef4
_L02fa9fe4:
    add sp, sp, #0xe0
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02faa15c
#pragma thumb off
extern void ARM7i_02FAA014(void);
/* rom: 0x02faa15c; 304 bytes; arm. */
asm void ARM7I_02FAA15C(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    mov r4, r0
    bl ARM7i_02FAA014
    mov r5, #0
    mov r6, #0x28
    b _L02faa1c4
_L02faa174:
    ldr r1, [r4, r5, lsl #2]
    ldr r0, [r4, r6, lsl #2]
    add r3, r4, r5, lsl #2
    str r0, [r4, r5, lsl #2]
    str r1, [r4, r6, lsl #2]
    add r2, r4, r6, lsl #2
    ldr r1, [r3, #4]
    ldr r0, [r2, #4]
    add r5, r5, #4
    str r0, [r3, #4]
    str r1, [r2, #4]
    ldr r1, [r3, #8]
    ldr r0, [r2, #8]
    sub r6, r6, #4
    str r0, [r3, #8]
    str r1, [r2, #8]
    ldr r1, [r3, #0xc]
    ldr r0, [r2, #0xc]
    str r0, [r3, #0xc]
    str r1, [r2, #0xc]
_L02faa1c4:
    cmp r6, r5
    bgt _L02faa174
    mov r3, #1
_L02faa1d0:
    ldr r2, [pc, #0xac]
    ldr r1, [pc, #0xac]
    add r4, r4, #0x10
    mov ip, #0
_L02faa1e0:
    ldr r8, [r4, ip, lsl #2]
    mov r0, r8, lsr #0x10
    and r5, r0, #0xff
    mov r0, r8, lsr #8
    and r6, r0, #0xff
    ldr r7, [r2, r5, lsl #2]
    and r5, r8, #0xff
    mov r0, r8, lsr #0x18
    ldr r6, [r2, r6, lsl #2]
    ldr r5, [r2, r5, lsl #2]
    ldr r0, [r2, r0, lsl #2]
    mov r7, r7, lsr #8
    and r7, r7, #0xff
    mov r6, r6, lsr #8
    and r6, r6, #0xff
    mov r5, r5, lsr #8
    mov lr, r0, lsr #8
    ldr r0, [r1, r7, lsl #2]
    and r5, r5, #0xff
    and lr, lr, #0xff
    ldr r8, [r1, r6, lsl #2]
    ldr r6, [r1, r5, lsl #2]
    mov sb, r0, lsl #0x18
    mov r7, r8, lsl #0x10
    mov r5, r6, lsl #8
    ldr lr, [r1, lr, lsl #2]
    orr r0, sb, r0, lsr #8
    orr r7, r7, r8, lsr #16
    eor r0, lr, r0
    orr r5, r5, r6, lsr #24
    eor r0, r7, r0
    eor r0, r5, r0
    str r0, [r4, ip, lsl #2]
    add ip, ip, #1
    cmp ip, #4
    blt _L02faa1e0
    add r3, r3, #1
    cmp r3, #0xa
    blt _L02faa1d0
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    bx lr
    dcd 0x02fcb0fc /* literal loaded at 0x02faa1d0 */
    dcd 0x02fcb4fc /* literal loaded at 0x02faa1d4 */
}
#endif

#if ARM7I_FUNCTION == 0x02faa28c
#pragma thumb off
/* rom: 0x02faa28c; 1380 bytes; arm. */
asm void ARM7I_02FAA28C(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x24
    ldrb r5, [r1, #1]
    ldrb r7, [r1, #0xd]
    ldrb r4, [r1, #5]
    ldrb r3, [r1, #9]
    mov r8, r7, lsl #0x10
    ldrb sb, [r1, #0xc]
    ldrb r6, [r1]
    mov r5, r5, lsl #0x10
    eor r6, r5, r6, lsl #24
    ldrb r7, [r1, #2]
    eor sb, r8, sb, lsl #24
    eor r7, r6, r7, lsl #8
    ldrb r8, [r1, #3]
    ldrb r11, [r1, #4]
    mov r4, r4, lsl #0x10
    eor r4, r4, r11, lsl #24
    ldrb r5, [r1, #6]
    eor r7, r8, r7
    eor r5, r4, r5, lsl #8
    ldrb r6, [r1, #7]
    ldrb r10, [r1, #8]
    mov r3, r3, lsl #0x10
    eor r3, r3, r10, lsl #24
    ldrb r11, [r1, #0xa]
    ldrb r10, [r1, #0xe]
    eor r3, r3, r11, lsl #8
    ldrb r4, [r1, #0xb]
    ldrb r11, [r1, #0xf]
    ldr r1, [r0]
    eor r6, r6, r5
    ldr r8, [r0, #4]
    eor r4, r4, r3
    eor r8, r8, r6
    eor sb, sb, r10, lsl #8
    eor r7, r1, r7
    mov r1, #5
    ldr r5, [r0, #8]
    eor r10, r11, sb
    ldr r3, [r0, #0xc]
    ldr r6, [pc, #0x4b0]
    str r1, [sp]
    eor sb, r5, r4
    eor r10, r3, r10
_L02faa340:
    mov r3, r10, lsr #0x10
    and r4, r3, #0xff
    mov r5, sb, lsr #0x10
    mov r3, sb, lsr #8
    and r5, r5, #0xff
    and r3, r3, #0xff
    ldr r5, [r6, r5, lsl #2]
    mov r11, r8, lsr #0x10
    and r11, r11, #0xff
    ldr r11, [r6, r11, lsl #2]
    ldr r4, [r6, r4, lsl #2]
    str r5, [sp, #0x10]
    mov r5, r4, lsl #0x18
    mov r1, r7, lsr #0x10
    and r1, r1, #0xff
    mov ip, r10, lsr #8
    and ip, ip, #0xff
    ldr ip, [r6, ip, lsl #2]
    ldr r3, [r6, r3, lsl #2]
    orr r5, r5, r4, lsr #8
    mov r4, r3, lsl #0x10
    orr r4, r4, r3, lsr #16
    str ip, [sp, #4]
    and r3, r8, #0xff
    str r11, [sp, #8]
    ldr r11, [r6, r3, lsl #2]
    ldr r1, [r6, r1, lsl #2]
    mov r3, r11, lsl #8
    orr lr, r3, r11, lsr #24
    mov r3, r7, lsr #0x18
    and r3, r3, #0xff
    ldr r3, [r6, r3, lsl #2]
    mov r11, r1, lsl #0x18
    eor r3, r3, r5
    eor r3, r3, r4
    eor r3, lr, r3
    orr lr, r11, r1, lsr #8
    mov r1, r7, lsr #8
    and r1, r1, #0xff
    ldr r1, [r6, r1, lsl #2]
    ldr ip, [r0, #0x10]
    str r1, [sp, #0xc]
    and r1, r7, #0xff
    ldr r7, [r6, r1, lsl #2]
    mov r4, sb, lsr #0x18
    ldr r1, [sp, #4]
    eor r5, ip, r3
    mov r3, r1, lsl #0x10
    orr r1, r3, r1, lsr #16
    and r3, sb, #0xff
    and r4, r4, #0xff
    ldr r3, [r6, r3, lsl #2]
    ldr sb, [r6, r4, lsl #2]
    mov r4, r3, lsl #8
    orr ip, r4, r3, lsr #24
    mov r3, r8, lsr #0x18
    and r3, r3, #0xff
    ldr r4, [r6, r3, lsl #2]
    mov r3, r8, lsr #8
    eor r4, r4, lr
    eor r1, r4, r1
    and r3, r3, #0xff
    and r8, r10, #0xff
    eor r1, ip, r1
    ldr r11, [r0, #0x14]
    ldr ip, [r6, r8, lsl #2]
    ldr r8, [r6, r3, lsl #2]
    eor r4, r11, r1
    mov r1, r10, lsr #0x18
    ldr r3, [sp, #8]
    and r1, r1, #0xff
    mov r10, r3, lsl #0x18
    orr r3, r10, r3, lsr #8
    eor r3, sb, r3
    ldr sb, [sp, #0x10]
    ldr r1, [r6, r1, lsl #2]
    mov r10, sb, lsl #0x18
    orr r11, r10, sb, lsr #8
    ldr sb, [sp, #0xc]
    eor r1, r1, r11
    mov r10, sb, lsl #0x10
    orr sb, r10, sb, lsr #16
    mov r10, r8, lsl #0x10
    orr r10, r10, r8, lsr #16
    eor r3, r3, sb
    mov sb, ip, lsl #8
    orr ip, sb, ip, lsr #24
    mov sb, r7, lsl #8
    eor r3, ip, r3
    ldr ip, [r0, #0x18]
    ldr r8, [r0, #0x1c]
    orr r7, sb, r7, lsr #24
    eor r1, r1, r10
    eor r1, r7, r1
    ldr r7, [sp]
    eor r3, ip, r3
    subs r7, r7, #1
    eor r1, r8, r1
    add r0, r0, #0x20
    str r7, [sp]
    beq _L02faa658
    mov r7, r1, lsr #0x10
    and sb, r7, #0xff
    mov r10, r3, lsr #0x10
    mov r7, r3, lsr #8
    mov ip, r1, lsr #8
    and r10, r10, #0xff
    mov r11, r4, lsr #0x10
    and r7, r7, #0xff
    and ip, ip, #0xff
    ldr r10, [r6, r10, lsl #2]
    ldr ip, [r6, ip, lsl #2]
    and r11, r11, #0xff
    ldr r11, [r6, r11, lsl #2]
    mov r8, r5, lsr #0x10
    and r8, r8, #0xff
    ldr r8, [r6, r8, lsl #2]
    ldr sb, [r6, sb, lsl #2]
    str r10, [sp, #0x20]
    mov lr, r8, lsl #0x18
    orr lr, lr, r8, lsr #8
    mov r8, r5, lsr #8
    and r8, r8, #0xff
    ldr r8, [r6, r8, lsl #2]
    ldr r7, [r6, r7, lsl #2]
    mov r10, sb, lsl #0x18
    str ip, [sp, #0x14]
    orr ip, r10, sb, lsr #8
    mov sb, r7, lsl #0x10
    str r11, [sp, #0x18]
    orr r11, sb, r7, lsr #16
    and r7, r4, #0xff
    ldr r10, [r6, r7, lsl #2]
    ldr sb, [r0]
    mov r7, r10, lsl #8
    orr r10, r7, r10, lsr #24
    mov r7, r5, lsr #0x18
    and r7, r7, #0xff
    ldr r7, [r6, r7, lsl #2]
    and r5, r5, #0xff
    eor r7, r7, ip
    eor r7, r7, r11
    eor r7, r10, r7
    eor r7, sb, r7
    ldr sb, [r6, r5, lsl #2]
    ldr r5, [sp, #0x14]
    str r8, [sp, #0x1c]
    mov r8, r5, lsl #0x10
    orr r5, r8, r5, lsr #16
    and r8, r3, #0xff
    mov r3, r3, lsr #0x18
    and r3, r3, #0xff
    ldr r8, [r6, r8, lsl #2]
    ldr r10, [r6, r3, lsl #2]
    mov r3, r8, lsl #8
    orr ip, r3, r8, lsr #24
    mov r3, r4, lsr #0x18
    and r3, r3, #0xff
    ldr r8, [r6, r3, lsl #2]
    mov r3, r4, lsr #8
    eor r4, r8, lr
    eor r4, r4, r5
    ldr r11, [r0, #4]
    eor r4, ip, r4
    eor r8, r11, r4
    and r4, r3, #0xff
    mov r3, r1, lsr #0x18
    and r3, r3, #0xff
    ldr r11, [r6, r3, lsl #2]
    and r1, r1, #0xff
    ldr r5, [r6, r1, lsl #2]
    ldr r3, [sp, #0x18]
    ldr r1, [r6, r4, lsl #2]
    mov r4, r3, lsl #0x18
    orr r3, r4, r3, lsr #8
    eor r4, r10, r3
    ldr r3, [sp, #0x20]
    mov r10, r3, lsl #0x18
    orr r3, r10, r3, lsr #8
    ldr r10, [sp, #0x1c]
    eor r3, r11, r3
    mov ip, r10, lsl #0x10
    orr r10, ip, r10, lsr #16
    eor r4, r4, r10
    mov r10, r5, lsl #8
    orr r5, r10, r5, lsr #24
    mov ip, r1, lsl #0x10
    orr ip, ip, r1, lsr #16
    eor r4, r5, r4
    mov r10, sb, lsl #8
    ldr r5, [r0, #8]
    ldr r1, [r0, #0xc]
    orr sb, r10, sb, lsr #24
    eor r3, r3, ip
    eor r3, sb, r3
    eor sb, r5, r4
    eor r10, r1, r3
    b _L02faa340
_L02faa658:
    ldr r8, [pc, #0x18c]
    mov r6, r1, lsr #0x10
    mov sb, r5, lsr #0x10
    mov r10, r4, lsr #0x10
    mov r7, r3, lsr #0x10
    mov r11, r5, lsr #0x18
    and r6, r6, #0xff
    mov lr, r4, lsr #0x18
    and sb, sb, #0xff
    mov ip, r3, lsr #0x18
    and r11, r11, #0xff
    ldrb r11, [r8, r11]
    ldrb r6, [r8, r6]
    and lr, lr, #0xff
    mov r6, r6, lsl #0x10
    eor r6, r6, r11, lsl #24
    and r11, r10, #0xff
    mov r10, r1, lsr #0x18
    ldrb lr, [r8, lr]
    ldrb sb, [r8, sb]
    and ip, ip, #0xff
    mov sb, sb, lsl #0x10
    eor lr, sb, lr, lsl #24
    and sb, r7, #0xff
    mov r7, r3, lsr #8
    and r7, r7, #0xff
    ldrb r7, [r8, r7]
    and r3, r3, #0xff
    eor r6, r6, r7, lsl #8
    mov r7, r1, lsr #8
    ldrb r3, [r8, r3]
    and r7, r7, #0xff
    ldrb r7, [r8, r7]
    and r1, r1, #0xff
    eor lr, lr, r7, lsl #8
    mov r7, r5, lsr #8
    eor lr, r3, lr
    mov r3, r4, lsr #8
    and r4, r4, #0xff
    ldrb r4, [r8, r4]
    ldrb r1, [r8, r1]
    eor r4, r4, r6
    and r10, r10, #0xff
    ldrb r11, [r8, r11]
    ldrb r6, [r8, sb]
    and r7, r7, #0xff
    and sb, r3, #0xff
    and r5, r5, #0xff
    ldr r3, [r0]
    ldrb r7, [r8, r7]
    eor r4, r3, r4
    ldr r3, [r0, #4]
    ldrb ip, [r8, ip]
    eor r3, r3, lr
    mov r11, r11, lsl #0x10
    eor r11, r11, ip, lsl #24
    eor lr, r11, r7, lsl #8
    mov r7, r4, lsr #0x18
    mov ip, r4, lsr #0x10
    mov r11, r4, lsr #8
    eor r1, r1, lr
    ldr lr, [r0, #8]
    strb r7, [r2]
    eor lr, lr, r1
    mov r7, r3, lsr #0x18
    mov r1, r3, lsr #0x10
    strb ip, [r2, #1]
    mov ip, r3, lsr #8
    strb r11, [r2, #2]
    mov r11, lr, lsr #0x18
    strb r4, [r2, #3]
    mov r4, lr, lsr #0x10
    strb r7, [r2, #4]
    mov r7, lr, lsr #8
    strb r1, [r2, #5]
    ldrb r10, [r8, r10]
    mov r1, r6, lsl #0x10
    ldrb r6, [r8, sb]
    eor r1, r1, r10, lsl #24
    ldrb r5, [r8, r5]
    eor r1, r1, r6, lsl #8
    ldr r6, [r0, #0xc]
    eor r0, r5, r1
    eor r6, r6, r0
    mov r5, r6, lsr #0x18
    mov r1, r6, lsr #0x10
    mov r0, r6, lsr #8
    strb ip, [r2, #6]
    strb r3, [r2, #7]
    strb r11, [r2, #8]
    strb r4, [r2, #9]
    strb r7, [r2, #0xa]
    strb lr, [r2, #0xb]
    strb r5, [r2, #0xc]
    strb r1, [r2, #0xd]
    strb r0, [r2, #0xe]
    strb r6, [r2, #0xf]
    add sp, sp, #0x24
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fcb4fc /* literal loaded at 0x02faa330 */
    dcd 0x02fcaffc /* literal loaded at 0x02faa658 */
}
#endif

#if ARM7I_FUNCTION == 0x02fac258
#pragma thumb off
extern void ARM7i_02FAF1CC(void);
extern void ARM7i_02FB0FD4(void);
/* rom: 0x02fac258; 1336 bytes; arm. */
asm void ARM7I_02FAC258(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r5, r0
    mov r4, r1
    ldr r2, [r5, #0x24c]
    ldr r0, [r4, #0xc]
    ldr r1, [r5, #0x250]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x24c]
    str r0, [r5, #0x250]
    ldr r2, [r5, #0x254]
    ldr r0, [r4, #0x10]
    ldr r1, [r5, #0x258]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x254]
    str r0, [r5, #0x258]
    ldr r2, [r5, #0x25c]
    ldr r0, [r4, #0x14]
    ldr r1, [r5, #0x260]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x25c]
    str r0, [r5, #0x260]
    ldr r2, [r5, #0x264]
    ldr r0, [r4, #0x18]
    ldr r1, [r5, #0x268]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x264]
    str r0, [r5, #0x268]
    ldr r2, [r5, #0x26c]
    ldr r0, [r4, #0x1c]
    ldr r1, [r5, #0x270]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x26c]
    str r0, [r5, #0x270]
    ldr r2, [r5, #0x274]
    ldr r0, [r4, #0x20]
    ldr r1, [r5, #0x278]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x274]
    str r0, [r5, #0x278]
    ldr r2, [r5, #0x27c]
    ldr r0, [r4, #0x24]
    ldr r1, [r5, #0x280]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x27c]
    str r0, [r5, #0x280]
    ldr r2, [r5, #0x284]
    ldr r0, [r4, #0x28]
    ldr r1, [r5, #0x288]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x284]
    str r0, [r5, #0x288]
    ldr r2, [r5, #0x28c]
    ldr r0, [r4, #0x2c]
    ldr r1, [r5, #0x290]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x28c]
    str r0, [r5, #0x290]
    mov ip, #0
    add r3, r5, #0x294
    b _L02fac398
_L02fac36c:
    add r0, r4, ip, lsl #2
    add r6, r3, ip, lsl #3
    ldr r2, [r3, ip, lsl #3]
    ldr r0, [r0, #0x30]
    ldr r1, [r6, #4]
    adds r0, r2, r0
    str r0, [r3, ip, lsl #3]
    adc r1, r1, #0
    add r0, ip, #1
    str r1, [r6, #4]
    and ip, r0, #0xff
_L02fac398:
    cmp ip, #4
    blo _L02fac36c
    ldr r2, [r5, #0x2b4]
    ldr r0, [r4, #0x50]
    ldr r1, [r5, #0x2b8]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x2b4]
    str r0, [r5, #0x2b8]
    ldr r2, [r5, #0x2bc]
    ldr r0, [r4, #0x54]
    ldr r1, [r5, #0x2c0]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x2bc]
    str r0, [r5, #0x2c0]
    ldr r2, [r5, #0x2c4]
    ldr r0, [r4, #0x58]
    ldr r1, [r5, #0x2c8]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x2c4]
    str r0, [r5, #0x2c8]
    ldr r2, [r5, #0x2cc]
    ldr r0, [r4, #0x5c]
    ldr r1, [r5, #0x2d0]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x2cc]
    str r0, [r5, #0x2d0]
    ldr r0, [r4, #0x60]
    mov r0, r0, lsl #0x18
    mov r0, r0, asr #0x18
    bl ARM7i_02FAF1CC
    str r0, [r5, #0x2d4]
    ldr r2, [r5, #0x2d8]
    ldr r0, [r4, #0x64]
    ldr r1, [r5, #0x2dc]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x2d8]
    str r0, [r5, #0x2dc]
    ldr r2, [r5, #0x2e0]
    ldr r0, [r4, #0x68]
    ldr r1, [r5, #0x2e4]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x2e0]
    str r0, [r5, #0x2e4]
    ldr r2, [r5, #0x2e8]
    ldr r0, [r4, #0x6c]
    ldr r1, [r5, #0x2ec]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x2e8]
    str r0, [r5, #0x2ec]
    ldr r2, [r5, #0x2f0]
    ldr r0, [r4, #0x70]
    ldr r1, [r5, #0x2f4]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x2f0]
    str r0, [r5, #0x2f4]
    ldr r2, [r5, #0x2f8]
    ldr r0, [r4, #0x74]
    ldr r1, [r5, #0x2fc]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x2f8]
    str r0, [r5, #0x2fc]
    ldr r2, [r5, #0x300]
    ldr r0, [r4, #0x78]
    ldr r1, [r5, #0x304]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x300]
    str r0, [r5, #0x304]
    ldr r2, [r5, #0x308]
    ldr r0, [r4, #0x7c]
    ldr r1, [r5, #0x30c]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x308]
    str r0, [r5, #0x30c]
    ldr r2, [r5, #0x310]
    ldr r0, [r4, #0x80]
    ldr r1, [r5, #0x314]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x310]
    str r0, [r5, #0x314]
    ldr r2, [r5, #0x318]
    ldr r0, [r4, #0x84]
    ldr r1, [r5, #0x31c]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x318]
    str r0, [r5, #0x31c]
    ldr r2, [r5, #0x320]
    ldr r0, [r4, #0x88]
    ldr r1, [r5, #0x324]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x320]
    str r0, [r5, #0x324]
    ldr r2, [r5, #0x328]
    ldr r0, [r4, #0x8c]
    ldr r1, [r5, #0x32c]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x328]
    str r0, [r5, #0x32c]
    ldr r2, [r5, #0x330]
    ldr r0, [r4, #0x90]
    ldr r1, [r5, #0x334]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x330]
    str r0, [r5, #0x334]
    ldr r2, [r5, #0x338]
    ldr r0, [r4, #0x94]
    ldr r1, [r5, #0x33c]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x338]
    str r0, [r5, #0x33c]
    ldr r2, [r5, #0x340]
    ldr r0, [r4, #0x98]
    ldr r1, [r5, #0x344]
    adds r2, r2, r0
    adc r0, r1, #0
    str r2, [r5, #0x340]
    str r0, [r5, #0x344]
    ldr r0, [r4, #0x9c]
    mov r0, r0, lsl #0x18
    mov r0, r0, asr #0x18
    bl ARM7i_02FAF1CC
    str r0, [r5, #0x348]
    add r2, r5, #0x34c
    ldr r3, [r5, #0x34c]
    ldr r0, [r4, #0xa0]
    ldr r1, [r2, #4]
    adds r0, r3, r0
    str r0, [r5, #0x34c]
    adc r0, r1, #0
    str r0, [r2, #4]
    ldr r3, [r5, #0x354]
    ldr r0, [r4, #0xa4]
    ldr r1, [r5, #0x358]
    adds r3, r3, r0
    adc r0, r1, #0
    str r3, [r5, #0x354]
    str r0, [r5, #0x358]
    ldr r3, [r5, #0x35c]
    ldr r0, [r4, #0xa8]
    ldr r1, [r5, #0x360]
    adds r3, r3, r0
    adc r0, r1, #0
    str r3, [r5, #0x35c]
    str r0, [r5, #0x360]
    ldr r3, [r5, #0x364]
    ldr r0, [r4, #0xac]
    ldr r1, [r5, #0x368]
    adds r3, r3, r0
    adc r0, r1, #0
    str r3, [r5, #0x364]
    str r0, [r5, #0x368]
    ldr r3, [r5, #0x36c]
    ldr r0, [r4, #0xb0]
    ldr r1, [r5, #0x370]
    adds r3, r3, r0
    adc r0, r1, #0
    str r3, [r5, #0x36c]
    str r0, [r5, #0x370]
    ldr r3, [r5, #0x374]
    ldr r0, [r4, #0xb4]
    ldr r1, [r5, #0x378]
    adds r3, r3, r0
    adc r0, r1, #0
    str r3, [r5, #0x374]
    str r0, [r5, #0x378]
    ldr r3, [r5, #0x37c]
    ldr r0, [r4, #8]
    ldr r1, [r5, #0x380]
    adds r3, r3, r0
    adc r0, r1, #0
    str r3, [r5, #0x37c]
    str r0, [r5, #0x380]
    ldr r1, [r4, #4]
    add r0, r5, #0x5c
    strh r1, [r2, #0x38]
    ldr r1, [r4, #0xc0]
    ldr r3, [r5, #0x388]
    and r1, r1, #0xff
    adds r3, r3, r1
    ldr r1, [r5, #0x38c]
    str r3, [r5, #0x388]
    adc r1, r1, #0
    str r1, [r5, #0x38c]
    ldr r6, [r5, #0x390]
    ldr r1, [r4, #0xc4]
    ldr r3, [r5, #0x394]
    adds r6, r6, r1
    adc r1, r3, #0
    str r6, [r5, #0x390]
    str r1, [r5, #0x394]
    ldr r6, [r5, #0x398]
    ldrh r1, [r4, #0xc8]
    ldr r3, [r5, #0x39c]
    adds r6, r6, r1
    adc r1, r3, #0
    str r6, [r5, #0x398]
    str r1, [r5, #0x39c]
    ldr r6, [r5, #0x3a0]
    ldrh r1, [r4, #0xca]
    ldr r3, [r5, #0x3a4]
    adds r6, r6, r1
    adc r1, r3, #0
    str r6, [r5, #0x3a0]
    str r1, [r5, #0x3a4]
    ldrb r1, [r4, #0xd3]
    mov r3, #0
    strb r1, [r5, #0x3a8]
    ldrsh r6, [r4, #0xcc]
    mov r1, #0x80
    strh r6, [r2, #0x5e]
    ldrb r6, [r4, #0xd4]
    strb r6, [r5, #0x3ac]
    ldrb r6, [r4, #0xd2]
    strb r6, [r5, #0x3ad]
    ldrh r6, [r4, #0xd0]
    strh r6, [r2, #0x62]
    ldr r6, [r4]
    ldr lr, [r5, #0x3b4]
    str r6, [r5, #0x3b0]
    ldr ip, [r4, #0xb8]
    ldrb r6, [r5, #0x3b8]
    add ip, lr, ip
    str ip, [r5, #0x3b4]
    ldrb ip, [r4, #0xbe]
    ldrb lr, [r5, #0x3b9]
    add r6, r6, ip
    strb r6, [r5, #0x3b8]
    ldrb ip, [r4, #0xbf]
    add ip, lr, ip
    strb ip, [r5, #0x3b9]
    ldrh ip, [r2, #0x6e]
    ldrh r4, [r4, #0xbc]
    add r4, ip, r4
    strh r4, [r2, #0x6e]
    str r3, [r5, #0x248]
    bl ARM7i_02FB0FD4
    ldmia sp!, {r4, r5, r6, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02facf6c
#pragma thumb off
extern void ARM7I_02FAEB00(void);
extern void ARM7i_02FAF0AC(void);
extern void func_037c75d4(void);
/* rom: 0x02facf6c; 260 bytes; arm. */
asm void ARM7I_02FACF6C(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x40
    mov r6, r0
    ldr r0, [r6, #0x34]
    mov r5, r1
    mov r1, #0
    cmp r0, #0
    mov r4, r2
    subeq r0, r1, #1
    beq _L02fad060
    add r11, sp, #0
    mov r2, #0x3f
    mov r0, r11
    bl func_037c75d4
    ldrb r1, [sp, #0x68]
    ldrb r8, [sp, #0x6c]
    ldrb r7, [sp, #0x70]
    ldrb lr, [sp, #0x74]
    ldrh ip, [sp, #0x78]
    ldr r3, [sp, #0x84]
    strb r1, [sp, #0x3c]
    ldr r1, [sp, #0x8c]
    ldr r2, [sp, #0x88]
    ldrh r10, [sp, #0x7c]
    ldr sb, [sp, #0x80]
    strb r5, [sp, #0x38]
    strb r4, [sp, #0x39]
    strb r8, [sp, #0x3b]
    ldr r8, [sp, #0x90]
    strb r7, [sp, #0x3d]
    ldr r7, [sp, #0x94]
    strb lr, [sp, #0x3e]
    ldr lr, [sp, #0x98]
    strh ip, [sp, #0x34]
    ldr ip, [sp, #0x9c]
    ldr r5, [sp, #0xa0]
    ldr r4, [sp, #0xa4]
    str r3, [sp, #4]
    ldr r3, [sp, #0xa8]
    str r2, [sp, #8]
    mov r2, #0xff
    ldr r0, [pc, #0x54]
    str r1, [sp, #0x14]
    ldr r1, [r0, #0x10]
    mov r0, r11
    strh r10, [sp, #0x36]
    str sb, [sp]
    str r8, [sp, #0x18]
    str r7, [sp, #0x1c]
    str lr, [sp, #0xc]
    str ip, [sp, #0x10]
    str r5, [sp, #0x2c]
    str r4, [sp, #0x30]
    str r3, [sp, #0x28]
    strb r2, [sp, #0x3a]
    bl ARM7i_02FAF0AC
    cmp r0, #0
    bne _L02fad060
    ldr r0, [r6]
    mov r1, r11
    bl ARM7I_02FAEB00
_L02fad060:
    add sp, sp, #0x40
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x03043d78 /* literal loaded at 0x02fad010 */
}
#endif

#if ARM7I_FUNCTION == 0x02fad5d4
#pragma thumb off
extern void func_037c75d4(void);
extern void func_037c7668(void);
/* rom: 0x02fad5d4; 368 bytes; arm. */
asm void ARM7I_02FAD5D4(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    mov sb, r0
    ldrb r0, [sb, #0x23d]
    ldrb r6, [sb, #0xb5]
    mov r8, r1
    cmp r0, #0
    mov r0, #0x42
    mov r4, #1
    mov r5, #0
    beq _L02fad610
    ldrb r0, [sb, #0xb7]
    cmp r0, #2
    moveq r0, r5
    mvnne r0, #0
    b _L02fad73c
_L02fad610:
    ldr r1, [sb, #0x3c0]
    cmp r1, #0
    mvneq r0, #0
    beq _L02fad73c
    ldrh r3, [r8, #6]
    ands r2, r3, #0xff
    beq _L02fad644
    subs r1, r2, #1
    bmi _L02fad63c
    cmp r1, #3
    ble _L02fad644
_L02fad63c:
    mvn r0, #0
    b _L02fad73c
_L02fad644:
    tst r3, #0x8000
    beq _L02fad688
    cmp r2, #0
    beq _L02fad678
    sub r1, r2, #1
    mul r6, r1, r0
    add r0, sb, #0xbe
    mov r1, r5
    add r0, r0, r6
    mov r2, #0x40
    bl func_037c75d4
    add r0, sb, r6
    strb r5, [r0, #0xbd]
_L02fad678:
    strb r4, [sb, #0xb5]
    strb r4, [sb, #0xb7]
    strb r4, [sb, #0xb9]
    b _L02fad724
_L02fad688:
    cmp r2, #0
    subne r2, r2, #1
    tst r3, #0x2000
    movne r6, #1
    bne _L02fad6a4
    tst r3, #0x4000
    movne r6, #2
_L02fad6a4:
    ldrh r1, [r8, #4]
    cmp r1, #0
    beq _L02fad6fc
    cmp r1, #5
    cmpne r1, #0xd
    cmpne r1, #0x10
    mvnne r0, #0
    bne _L02fad73c
    mul r7, r2, r0
    add r10, sb, #0xbe
    add r0, r10, r7
    mov r1, #0
    mov r2, #0x40
    bl func_037c75d4
    ldr r0, [r8]
    ldrh r2, [r8, #4]
    add r1, r10, r7
    bl func_037c7668
    ldrh r1, [r8, #4]
    add r0, sb, r7
    strb r1, [r0, #0xbd]
    b _L02fad714
_L02fad6fc:
    mla r1, r2, r0, sb
    ldrb r1, [r1, #0xbd]
    cmp r1, #0
    subeq r0, r0, #0x43
    beq _L02fad73c
    strb r2, [sb, #0xbb]
_L02fad714:
    mov r0, #2
    strb r0, [sb, #0xb7]
    strb r0, [sb, #0xb9]
    strb r6, [sb, #0xb5]
_L02fad724:
    strb r4, [sb, #0xb6]
    mov r1, r5
    add r0, sb, #0x94
    mov r2, #0x20
    bl func_037c75d4
    mov r0, r5
_L02fad73c:
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02faeb00
#pragma thumb off
extern void ARM7i_02FADCF4(void);
extern void ARM7i_03041430(void);
extern void ARM7i_03042624(void);
extern void ARM7i_AddWord08(void);
extern void ARM7i_GetWord10_0304177C(void);
extern void func_037c5794(void);
extern void func_037c57e8(void);
extern void func_037c75d4(void);
extern void func_037c7668(void);
/* rom: 0x02faeb00; 428 bytes; arm. */
asm void ARM7I_02FAEB00(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    mov r6, r1
    ldrb r1, [r6, #0x3e]
    mov r7, r0
    cmp r1, #8
    mov r4, #1
    bhs _L02faeb94
    cmp r1, #7
    bhi _L02faeb94
    ldr r0, [pc, #0x17c]
    and r1, r1, #7
    ldrb r1, [r0, r1]
    ldrb r0, [r6, #0x38]
    cmp r0, r1
    bne _L02faeb94
    ldrb r0, [r6, #0x39]
    cmp r0, #0
    cmpne r0, #1
    beq _L02faeb54
    cmp r0, #2
    bne _L02faeb94
_L02faeb54:
    ldrb r0, [r6, #0x3b]
    cmp r0, #0
    beq _L02faeb68
    cmp r0, #1
    bne _L02faeb94
_L02faeb68:
    ldrb r0, [r6, #0x3c]
    cmp r0, #0
    cmpne r0, #1
    beq _L02faeb80
    cmp r0, #2
    bne _L02faeb94
_L02faeb80:
    ldrb r0, [r6, #0x3d]
    cmp r0, #0xff
    beq _L02faeb9c
    cmp r0, #0xf
    bls _L02faeb9c
_L02faeb94:
    mov r0, #0xe
    b _L02faeca0
_L02faeb9c:
    mov sb, #0x3f
    mov r0, sb
    bl ARM7i_03041430
    movs r5, r0
    moveq r0, #2
    beq _L02faeca0
    mov r1, sb
    bl ARM7i_AddWord08
    mov r0, r5
    bl ARM7i_GetWord10_0304177C
    mov r8, r0
    mov r2, sb
    mov r1, #0
    bl func_037c75d4
    mov r1, r8
    mov r2, sb
    mov r0, r6
    bl func_037c7668
    ldrb r0, [r6, #0x3d]
    cmp r0, #0xff
    add r0, r7, #0x2c
    bne _L02faec20
    bl func_037c5794
    ldrb r0, [r6, #0x38]
    ldrb r2, [r7, #0x10]
    mov r1, r4, lsl r0
    and r3, r2, r4, lsl r0
    and r0, r1, #0xff
    orr r1, r2, r0
    add r0, r7, #0x2c
    strb r1, [r7, #0x10]
    and r4, r3, #0xff
    b _L02faec70
_L02faec20:
    bl func_037c5794
    ldrb ip, [r6, #0x38]
    ldrb r0, [r6, #0x3d]
    mov r3, ip, lsl #1
    add r2, r7, #8
    mov r0, r4, lsl r0
    ldrh r1, [r2, r3]
    mov r0, r0, lsl #0x10
    ldrb lr, [r7, #0x10]
    orr r0, r1, r0, lsr #16
    strh r0, [r2, r3]
    ldrb r0, [r6, #0x38]
    ldrb r1, [r7, #0x10]
    mov r0, r4, lsl r0
    and r0, r0, #0xff
    orr r1, r1, r0
    and r2, lr, r4, lsl ip
    strb r1, [r7, #0x10]
    add r0, r7, #0x2c
    and r4, r2, #0xff
_L02faec70:
    bl func_037c57e8
    cmp r4, #0
    bne _L02faec8c
    ldr r0, [r7, #0x14]
    ldrb r1, [r6, #0x38]
    mov r2, #1
    bl ARM7i_02FADCF4
_L02faec8c:
    mov r0, r7
    mov r1, r5
    mov r2, #5
    mov r3, #0
    bl ARM7i_03042624
_L02faeca0:
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    bx lr
    dcd 0x02fcb8fc /* literal loaded at 0x02faeb24 */
}
#endif

#if ARM7I_FUNCTION == 0x02fafb70
#pragma thumb off
extern void ARM7i_02FAFE2C(void);
extern void ARM7i_02FB03D4(void);
extern void ARM7i_030428F4(void);
extern void func_037c75d4(void);
/* rom: 0x02fafb70; 280 bytes; arm. */
asm void ARM7I_02FAFB70(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    sub sp, sp, #0x40
    mov r6, #0
    add r1, sp, #0
    mov r7, r0
    str r6, [sp]
    bl ARM7i_02FAFE2C
    movs r4, r0
    bne _L02fafc48
    ldr r1, [sp]
    ldr r2, [r1, #0x10]
    ldrh r0, [r2]
    cmp r0, #1
    bne _L02fafbb4
    ldr r0, [r1, #0x18]
    cmp r0, #8
    bhs _L02fafbbc
_L02fafbb4:
    mov r4, #0x13
    b _L02fafc48
_L02fafbbc:
    ldrh r1, [r2, #2]
    cmp r1, #0
    ldrneh r0, [r2, #4]
    cmpne r0, #0
    moveq r4, #0x13
    beq _L02fafc48
    str r1, [r7, #0xdf0]
    ldrh r3, [r2, #4]
    add r5, sp, #0x18
    mov r0, r5
    mov r1, r6
    mov r2, #0x28
    str r3, [r7, #0xdf4]
    bl func_037c75d4
    add r4, sp, #4
    mov r1, r6
    mov r0, r4
    mov r2, #0x14
    bl func_037c75d4
    ldr r0, [pc, #0x70]
    ldr r1, [pc, #0x70]
    mov ip, #8
    mov r3, #1
    str r0, [sp, #0x28]
    str r1, [sp, #0x2c]
    mov r0, r7
    mov r1, r5
    mov r2, r4
    str r7, [sp, #0x24]
    str r6, [sp, #0x30]
    str r6, [sp, #0x34]
    str ip, [sp, #0x3c]
    strh r3, [sp, #0x18]
    bl ARM7i_02FB03D4
    mov r4, r0
_L02fafc48:
    ldr r1, [sp]
    cmp r1, #0
    beq _L02fafc70
    ldr r0, [r1, #0xc]
    add r2, r7, #0x1dc
    str r0, [r1, #0x10]
    ldr r1, [sp]
    mov r0, r7
    add r2, r2, #0xc00
    bl ARM7i_030428F4
_L02fafc70:
    mov r0, r4
    add sp, sp, #0x40
    ldmia sp!, {r3, r4, r5, r6, r7, lr}
    bx lr
    dcd 0x02fb0298 /* literal loaded at 0x02fafc08 */
    dcd 0x02fb029c /* literal loaded at 0x02fafc0c */
}
#endif

#if ARM7I_FUNCTION == 0x02fb031c
#pragma thumb off
extern void ARM7i_02FB03AC(void);
extern void ARM7i_0304003C(void);
extern void ARM7i_030428F4(void);
extern void func_037c75d4(void);
/* rom: 0x02fb031c; 144 bytes; arm. */
asm void ARM7I_02FB031C(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r4, r0
    bl ARM7i_02FB03AC
    movs r7, r0
    mov r5, #2
    beq _L02fb0384
    ldr r8, [r7, #0x10]
    mov r6, #0
    mov r0, r8
    mov r1, r6
    mov r2, r5
    bl func_037c75d4
    mov r0, #4
    strh r0, [r8]
    str r6, [r7, #8]
    str r8, [r7, #0x10]
    str r5, [r7, #0x18]
    str r6, [r7, #0x1c]
    mov r0, #1
    strh r0, [r7, #0x24]
    mov r0, r4
    mov r1, r7
    mov r2, r6
    str r6, [r7, #0x28]
    bl ARM7i_0304003C
    mov r5, r0
_L02fb0384:
    cmp r7, #0
    beq _L02fb03a0
    add r2, r4, #0x1d4
    mov r0, r4
    mov r1, r7
    add r2, r2, #0xc00
    bl ARM7i_030428F4
_L02fb03a0:
    mov r0, r5
    ldmia sp!, {r4, r5, r6, r7, r8, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fb0a14
#pragma thumb off
extern void ARM7i_02FB0908(void);
extern void ARM7i_02FB1DE0(void);
extern void ARM7i_03040FE0(void);
extern void ARM7i_03041668(void);
extern void ARM7i_AllocBuffer_03041520(void);
extern void ARM7i_GetWord0C_02FAAD10(void);
extern void ARM7i_GetWord10_0304177C(void);
extern void ARM7i_GetWord14_02FAAD08(void);
extern void func_037c75d4(void);
/* rom: 0x02fb0a14; 536 bytes; arm. */
asm void ARM7I_02FB0A14(void)
{
    stmfd sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov r10, r0
    bl ARM7i_02FB0908
    mov r7, r0
    mov r8, #0
    mov r6, #0x10
    ldr r0, [pc, #0x1e8]
    mov r1, r8
    mov r2, r6
    bl func_037c75d4
    ldr r4, [pc, #0x1dc]
    mov r5, #0x400
    stmia sp, {r4, r8}
    ldr r0, [r10, #0x2c]
    ldr r2, [pc, #0x1c8]
    mov r1, r5
    mov r3, r6
    bl ARM7i_03040FE0
    add r11, r4, #1
    str r11, [sp]
    str r8, [sp, #4]
    ldr r0, [r10, #0x2c]
    ldr r2, [pc, #0x1a8]
    mov r1, r5
    mov r3, #4
    bl ARM7i_03040FE0
    ldr r0, [pc, #0x198]
    mov r1, r8
    mov r2, r6
    bl func_037c75d4
    stmia sp, {r4, r8}
    ldr r0, [r10, #0x2c]
    ldr r2, [pc, #0x180]
    mov r1, r5
    mov r3, r6
    bl ARM7i_03040FE0
    b _L02fb0bf0
_L02fb0aa8:
    mov r0, #0x600
    bl ARM7i_AllocBuffer_03041520
    movs r6, r0
    mvneq r7, #0
    beq _L02fb0c00
    ldr r1, [pc, #0x160]
    ldrb r1, [r1]
    cmp r1, #9
    mvnhs r7, #0
    bhs _L02fb0c00
    bl ARM7i_GetWord14_02FAAD08
    mov r5, r0
    str r6, [r5, #8]
    mov r0, r6
    bl ARM7i_GetWord10_0304177C
    str r0, [r5, #0x10]
    mov r0, r6
    bl ARM7i_GetWord10_0304177C
    str r0, [r5, #0xc]
    mov r0, r6
    bl ARM7i_GetWord0C_02FAAD10
    str r0, [r5, #0x14]
    ldr r0, [pc, #0x11c]
    cmp r8, #0
    ldrb r0, [r0]
    moveq sb, #1
    str r0, [r5, #0x1c]
    str r8, [r5, #0x28]
    ldr r0, [pc, #0x104]
    ldr r2, [r10, #0x34]
    ldrh r0, [r0, #2]
    movne sb, r8
    add r1, r0, #6
    add r1, r1, r2
    mvn r2, r2
    ldr r0, [r5, #0x14]
    and r3, r2, r1
    cmp r3, r0
    bls _L02fb0b6c
    cmp r8, #0
    beq _L02fb0ba4
    mov r0, #0xe
    str r0, [r5, #0x20]
    ldr r0, [r5, #0x2c]
    ldr r2, [r5, #0x28]
    mov r1, r5
    mov lr, pc
    bx r2
    b _L02fb0ba4
_L02fb0b6c:
    mov r0, r8
    cmp sb, #0
    moveq r0, r5
    add r1, r4, #0x40
    cmp sb, #0
    addeq r1, r4, #0x50
    str r1, [sp]
    str r0, [sp, #4]
    ldr r0, [r10, #0x2c]
    ldr r1, [r10, #0x38]
    ldr r2, [r5, #0x10]
    bl ARM7i_03040FE0
    cmp sb, #0
    strne r0, [r5, #0x20]
_L02fb0ba4:
    mov r0, r6
    bl ARM7i_03041668
    ldr r0, [pc, #0x68]
    mov r1, r8
    mov r2, #0x10
    bl func_037c75d4
    stmia sp, {r4, r8}
    ldr r0, [r10, #0x2c]
    ldr r2, [pc, #0x50]
    mov r1, #0x400
    mov r3, #0x10
    bl ARM7i_03040FE0
    str r11, [sp]
    str r8, [sp, #4]
    ldr r0, [r10, #0x2c]
    ldr r2, [pc, #0x34]
    mov r1, #0x400
    mov r3, #4
    bl ARM7i_03040FE0
_L02fb0bf0:
    ldr r0, [pc, #0x30]
    ldrb r0, [r0, #5]
    cmp r0, #0
    bne _L02fb0aa8
_L02fb0c00:
    cmp r7, #0
    bne _L02fb0c10
    ldr r0, [r10, #0x2c]
    bl ARM7i_02FB1DE0
_L02fb0c10:
    mov r0, r7
    ldmia sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x030463a8 /* literal loaded at 0x02fb0a2c, 0x02fb0a4c, 0x02fb0a6c, 0x02fb0a7c, 0x02fb0a94, 0x02fb0bac, 0x02fb0bc4, 0x02fb0be0 */
    dcd 0x00000259 /* literal loaded at 0x02fb0a3c */
    dcd 0x030463b0 /* literal loaded at 0x02fb0abc, 0x02fb0b00, 0x02fb0b18 */
    dcd 0x030463a8 /* literal loaded at 0x02fb0bf0 */
}
#endif

#if ARM7I_FUNCTION == 0x02fb1318
#pragma thumb off
extern void ARM7i_02FB0F88(void);
extern void func_037c5794(void);
extern void func_037c57e8(void);
extern void func_037c6408(void);
extern void func_037c66d8(void);
extern void func_037c75d4(void);
/* rom: 0x02fb1318; 352 bytes; arm. */
asm void ARM7I_02FB1318(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov r7, #0x18
    mov r10, r0
    mov r0, r7
    ldr r4, [pc, #0x138]
    mov r6, r1
    bl ARM7i_02FB0F88
    movs r5, r0
    beq _L02fb1460
    mov r11, #0
    mov r1, r11
    mov r2, r7
    bl func_037c75d4
    ldr r0, [pc, #0x118]
    str r10, [r5, #4]
    mul r0, r6, r0
    mov sb, r0, lsr #6
    bl func_037c6408
    adds r0, sb, r0
    str r0, [r5, #0x10]
    adc r0, r1, #0
    str r0, [r5, #0x14]
    ldr r0, [pc, #0xf8]
    ldr r8, [r4, #0x48]
    mov r7, r11
    mov r6, r11
    bl func_037c5794
    b _L02fb13a0
_L02fb1388:
    ldr r0, [r8, #4]
    mov r11, r8
    cmp r0, r10
    moveq r6, #1
    beq _L02fb13a8
    ldr r8, [r8]
_L02fb13a0:
    cmp r8, #0
    bne _L02fb1388
_L02fb13a8:
    ldr r0, [pc, #0xc0]
    bl func_037c57e8
    cmp r6, #0
    movne r7, r11
    ldr r0, [r7, #8]
    mov r6, #0
    str r0, [r5, #8]
    ldr r0, [r7, #0xc]
    str r0, [r5, #0xc]
    ldr r0, [pc, #0xa0]
    ldr r7, [r4, #8]
    bl func_037c5794
    b _L02fb1400
_L02fb13dc:
    ldr r3, [r5, #0x10]
    ldr r2, [r5, #0x14]
    ldr r0, [r7, #0x14]
    ldr r1, [r7, #0x10]
    cmp r2, r0
    cmpeq r3, r1
    bls _L02fb1408
    mov r6, r7
    ldr r7, [r7]
_L02fb1400:
    cmp r7, #0
    bne _L02fb13dc
_L02fb1408:
    ldr r0, [pc, #0x64]
    bl func_037c57e8
    ldr r0, [pc, #0x5c]
    bl func_037c5794
    cmp r6, #0
    bne _L02fb142c
    str r7, [r5]
    str r5, [r4, #8]
    b _L02fb1434
_L02fb142c:
    str r5, [r6]
    str r7, [r5]
_L02fb1434:
    ldr r0, [pc, #0x38]
    cmp r7, #0
    streq r5, [r4, #0xc]
    bl func_037c57e8
    ldr r1, [r10, #0x30]
    mov r0, r10
    str r1, [sp]
    ldr r3, [r10, #0x2c]
    mov r1, sb
    mov r2, #0
    bl func_037c66d8
_L02fb1460:
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x030463b8 /* literal loaded at 0x02fb1328 */
    dcd 0x000082ea /* literal loaded at 0x02fb134c */
    dcd 0x03046408 /* literal loaded at 0x02fb1370, 0x02fb13a8 */
    dcd 0x030463c8 /* literal loaded at 0x02fb13cc, 0x02fb1408, 0x02fb1410, 0x02fb1434 */
}
#endif

#if ARM7I_FUNCTION == 0x02fb22b8
#pragma thumb off
extern void ARM7i_02FB2288(void);
extern void ARM7i_02FB2558(void);
extern void ARM7i_02FB2660(void);
extern void ARM7i_02FB288C(void);
extern void ARM7i_02FBA16C(void);
extern void ARM7i_02FBC320(void);
extern void ARM7i_02FBC81C(void);
extern void ARM7i_02FBE514(void);
extern void ARM7i_Call_02FBC828(void);
extern void ARM7i_Check_02FBC354(void);
extern void ARM7i_Copy_02FB5394(void);
extern void ARM7i_Func_02FBC388(void);
extern void ARM7i_Func_02FBE420(void);
extern void ARM7i_Set_02FBE3F0(void);
/* rom: 0x02fb22b8; 672 bytes; arm. */
asm void ARM7I_02FB22B8(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x54
    ldr r4, [pc, #0x28c]
    mov r8, r0
    ldr r1, [r4]
    mov r7, #1
    cmp r1, #0
    mov r5, #0
    bne _L02fb22ec
    mov r0, #3
    bl ARM7i_Func_02FBE420
_L02fb22e4:
    mov r0, r5
    b _L02fb2548
_L02fb22ec:
    bl ARM7i_02FBE514
    cmp r0, #0
    bne _L02fb2304
    mov r0, #0xb
    bl ARM7i_Set_02FBE3F0
    b _L02fb22e4
_L02fb2304:
    mov r0, r8
    bl ARM7i_02FB288C
    mov r6, r0
    ldr r0, [r6]
    cmp r0, #0
    movne r0, r7
    bne _L02fb2548
    ldr r0, [r4]
    ldr r0, [r0, #0x358]
    bl ARM7i_02FBC81C
    add r0, r6, #0xa4
    mov r1, r6
    add r0, r0, #0x400
    b _L02fb2340
_L02fb233c:
    strb r5, [r1], #1
_L02fb2340:
    cmp r1, r0
    blo _L02fb233c
    mov r0, r8, lsl #0x10
    mov r0, r0, lsr #0x10
    str r0, [r6, #0x34]
    ldr r0, [r4]
    ldr r0, [r0, #0x358]
    bl ARM7i_Call_02FBC828
    str r7, [r6]
    ldr r0, [r6, #0x4b0]
    mov r7, r5
    tst r0, #2
    beq _L02fb23c0
    mov r0, r8
    mov r1, r6
    bl ARM7i_02FB2558
    movs r7, r0
    beq _L02fb23c0
    sub r0, r5, #2
    cmp r7, r0
    ldreq r0, [r6, #0x4b4]
    cmpeq r0, #0
    bne _L02fb23ac
    mov r0, r5
    bl ARM7i_Set_02FBE3F0
    str r5, [r6, #0x8c]
    b _L02fb23c0
_L02fb23ac:
    mov r0, #4
_L02fb23b0:
    bl ARM7i_Func_02FBE420
    mov r0, #0
    str r0, [r6]
    b _L02fb2548
_L02fb23c0:
    mov r0, r8, lsl #0x10
    add r1, sp, #0
    mov r0, r0, lsr #0x10
    bl ARM7i_02FB2660
    cmp r0, #0
    bne _L02fb23e0
    mov r0, #5
    b _L02fb23b0
_L02fb23e0:
    ldrb r0, [sp]
    cmp r0, #0xe9
    cmpne r0, #0xeb
    beq _L02fb241c
    ldr r0, [r6, #0x4b0]
    tst r0, #2
    beq _L02fb240c
    cmn r7, #2
    bne _L02fb240c
    mov r0, #0x3d
    b _L02fb2410
_L02fb240c:
    mov r0, #0x3c
_L02fb2410:
    bl ARM7i_Set_02FBE3F0
    mov r0, #1
    b _L02fb23b0
_L02fb241c:
    ldrh r0, [sp, #0xa]
    add r1, sp, #0x34
    strh r0, [r6, #0x56]
    ldrb r2, [sp, #0xc]
    add r0, r6, #0x10
    strb r2, [r6, #0x58]
    ldrh r3, [sp, #0x12]
    mov r2, #0xb
    strh r3, [r6, #0x64]
    ldrh r3, [sp, #0x14]
    str r3, [r6, #0x68]
    ldrb r3, [sp, #0x16]
    strb r3, [r6, #0x6c]
    ldrh r3, [sp, #0xe]
    strh r3, [r6, #0x60]
    ldrh r3, [sp, #0x1a]
    strh r3, [r6, #0x74]
    ldrh r3, [sp, #0x1c]
    strh r3, [r6, #0x76]
    ldrh r7, [sp, #0x1e]
    str r7, [r6, #0x78]
    ldrh r3, [sp, #0x20]
    orr r3, r7, r3, lsl #16
    str r3, [r6, #0x78]
    bl ARM7i_Copy_02FB5394
    strb r5, [r6, #0x1b]
    ldr r0, [sp, #0x30]
    str r0, [r6, #0xc]
    ldr r0, [r6, #0x68]
    cmp r0, #0
    ldreq r0, [sp, #0x24]
    streq r0, [r6, #0x68]
    ldrb r0, [r6, #0x58]
    mov r0, r0, lsl #9
    str r0, [r6, #0x20]
    sub r0, r0, #1
    str r0, [r6, #0x24]
    ldrb r0, [r6, #0x58]
    bl ARM7i_02FB2288
    str r0, [r6, #0x5c]
    add r1, sp, #0
    mov r0, r6
    bl ARM7i_02FBA16C
    ldr r0, [r6, #0x28]
    cmp r0, #8
    bne _L02fb24e0
    mov r0, r6
    bl ARM7i_02FBC320
    b _L02fb2514
_L02fb24e0:
    cmp r0, #4
    bne _L02fb24f4
    mov r0, r6
    bl ARM7i_Check_02FBC354
    b _L02fb2514
_L02fb24f4:
    cmp r0, #3
    bne _L02fb2508
    mov r0, r6
    bl ARM7i_Func_02FBC388
    b _L02fb2514
_L02fb2508:
    mov r0, #0x3c
    bl ARM7i_Set_02FBE3F0
    mov r0, #0
_L02fb2514:
    cmp r0, #0
    bne _L02fb2524
    mov r0, #9
    b _L02fb23b0
_L02fb2524:
    mov r0, #1
    str r0, [r6]
    ldr r2, [r4]
    ldr r1, [r2, #0x368]
    add r1, r1, #1
    str r1, [r2, #0x368]
    ldr r1, [r4]
    ldr r1, [r1, #0x368]
    str r1, [r6, #8]
_L02fb2548:
    add sp, sp, #0x54
    ldmia sp!, {r3, r4, r5, r6, r7, r8, lr}
    bx lr
    dcd 0x02fdcd00 /* literal loaded at 0x02fb22c0 */
}
#endif

#if ARM7I_FUNCTION == 0x02fb2a54
#pragma thumb off
extern void ARM7I_02FB2D9C(void);
extern void ARM7I_02FB33AC(void);
extern void ARM7I_02FB3CEC(void);
extern void ARM7i_02FB28C0(void);
extern void ARM7i_02FB30A0(void);
extern void ARM7i_02FB3170(void);
extern void ARM7i_02FB39AC(void);
extern void ARM7i_02FB3C50(void);
extern void ARM7i_02FB51E4(void);
extern void ARM7i_02FBC564(void);
extern void ARM7i_All_02FB3218(void);
extern void ARM7i_FillBytes(void);
extern void ARM7i_LockPath_02FB6A34(void);
extern void ARM7i_SetLowByteClearHigh_02FBAC38(void);
extern void ARM7i_Unlock_02FB6B28(void);
/* rom: 0x02fb2a54; 840 bytes; arm. */
asm void ARM7I_02FB2A54(void)
{
    stmfd sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r5, [pc, #0x328]
    mov r8, r2
    mov r10, r0
    ldr r2, [pc, #0x320]
    mov r6, #0
    mov sb, r1
    mov r0, r5
    mov r1, r6
    mov r7, r3
    ldr r4, [pc, #0x30c]
    mov r11, #1
    bl ARM7i_FillBytes
    ldr r0, [pc, #0x304]
    ldr r1, [sp, #0x30]
    str r7, [r5, #4]
    ldr r0, [r0]
    str r1, [r5, #8]
    cmp r0, #0
    str r8, [r5]
    moveq r0, r6
    beq _L02fb2d80
    add r0, sp, #0
    mov r1, #0x5c
    bl ARM7i_SetLowByteClearHigh_02FBAC38
    mov r0, r10
    strb r6, [sp, #2]
    strb r6, [sp, #3]
    bl ARM7i_LockPath_02FB6A34
    movs r7, r0
    bmi _L02fb2d7c
    bl ARM7i_Unlock_02FB6B28
    mov r0, r7
    bl ARM7i_02FB28C0
    str r0, [r5, #0xc]
    mov r0, r10
    bl ARM7i_02FBC564
    cmp r0, #0
    beq _L02fb2d7c
    bl ARM7i_02FB3170
    cmp r0, #0
    bne _L02fb2b14
    ldr r0, [r5]
    cmp r0, #0
    beq _L02fb2d7c
    mov r0, #0xc9
    mov r1, r11
    b _L02fb2b80
_L02fb2b14:
    str r11, [r4, #0x4d0]
    mov r0, #2
    str r0, [r4, #0x4c8]
    add r1, r0, #0x10000
    str r1, [r4, #0x4cc]
    ldr r0, [r5, #0xc]
    ldr r8, [pc, #0x264]
    ldr r0, [r0, #0x38]
    mov r7, #0x2000
    add r0, r0, #1
    cmp r1, r0
    strhi r0, [r4, #0x4cc]
    b _L02fb2be8
_L02fb2b48:
    mov r0, #0
    str r0, [r5, #0x10]
    str r0, [r5, #0x14]
    mov r1, #0
    add r0, sp, #0
    str r1, [r5, #0x18]
    bl ARM7I_02FB33AC
    cmp r0, #0
    bne _L02fb2b88
    ldr r0, [r5]
    cmp r0, #0
    beq _L02fb2d7c
    mov r0, #0xca
_L02fb2b7c:
    mov r1, #1
_L02fb2b80:
    bl ARM7i_02FB51E4
    b _L02fb2d7c
_L02fb2b88:
    ldr r0, [r5, #0xc]
    bl ARM7i_02FB39AC
    cmp r0, #0
    bne _L02fb2bac
    ldr r0, [r5]
    cmp r0, #0
    beq _L02fb2d7c
    mov r0, #0xcb
    b _L02fb2b7c
_L02fb2bac:
    ldr r0, [r4, #0x4cc]
    mov r2, r7
    str r0, [r4, #0x4c8]
    add r1, r0, #0x10000
    str r1, [r4, #0x4cc]
    ldr r0, [r5, #0xc]
    ldr r0, [r0, #0x38]
    add r0, r0, #1
    cmp r1, r0
    strhi r0, [r4, #0x4cc]
    mov r1, #0
    mov r3, r1
    mov r0, r8
    str r3, [r4, #0x4d0]
    bl ARM7i_FillBytes
_L02fb2be8:
    ldr r0, [r5, #0xc]
    ldr r2, [r4, #0x4c8]
    ldr r1, [r0, #0x38]
    cmp r2, r1
    blo _L02fb2b48
    ldr r1, [r5, #0x290]
    cmp r1, #0
    beq _L02fb2c0c
    bl ARM7i_02FB3C50
_L02fb2c0c:
    ldr r0, [r5, #4]
    cmp r0, #0
    ldrne r0, [r5, #0x290]
    cmpne r0, #0
    beq _L02fb2cac
    ldr r0, [r5, #8]
    cmp r0, #0
    beq _L02fb2c64
    ldr r0, [r5]
    cmp r0, #0
    beq _L02fb2c44
    mov r0, #0xcc
    mov r1, #1
    bl ARM7i_02FB51E4
_L02fb2c44:
    bl ARM7i_All_02FB3218
    cmp r0, #0
    bne _L02fb2cac
    ldr r0, [r5]
    cmp r0, #0
    beq _L02fb2d7c
    mov r0, #0xcd
    b _L02fb2b7c
_L02fb2c64:
    mov r8, #0
    mvn r7, #0
    b _L02fb2ca0
_L02fb2c70:
    ldr r0, [r5, #0xc]
    add r1, r5, r8, lsl #2
    ldr r2, [r0, #0x570]
    ldr r1, [r1, #0x1c8]
    ldr r10, [r2, #0x14]
    mov r2, #0
    mov r3, r7
    mov lr, pc
    bx r10
    cmp r0, #0
    beq _L02fb2d7c
    add r8, r8, #1
_L02fb2ca0:
    ldr r0, [r5, #0x290]
    cmp r8, r0
    blt _L02fb2c70
_L02fb2cac:
    ldr r0, [r5, #0x1c4]
    cmp r0, #0
    beq _L02fb2cdc
    add r0, sp, #0
    bl ARM7I_02FB3CEC
    cmp r0, #0
    bne _L02fb2cdc
    ldr r0, [r5]
    cmp r0, #0
    beq _L02fb2d7c
    mov r0, #0xcf
    b _L02fb2b7c
_L02fb2cdc:
    ldr r0, [pc, #0xa4]
    ldr r1, [r0]
    cmp r1, #0
    beq _L02fb2cf0
    bl ARM7I_02FB2D9C
_L02fb2cf0:
    ldr r0, [r5, #0x1c4]
    cmp r0, #0
    ldrne r0, [r5]
    cmpne r0, #0
    beq _L02fb2d18
    mov r0, #0xd0
    mov r1, #1
    bl ARM7i_02FB51E4
    mov r0, r5
    bl ARM7i_02FB30A0
_L02fb2d18:
    ldr r0, [r5, #0x10]
    mov r6, #1
    str r0, [sb]
    ldr r0, [r5, #0x14]
    str r0, [sb, #4]
    ldr r0, [r5, #0x18]
    str r0, [sb, #8]
    ldr r0, [r5, #0x1c]
    str r0, [sb, #0xc]
    ldr r0, [r5, #0x20]
    str r0, [sb, #0x10]
    ldr r0, [r5, #0x24]
    str r0, [sb, #0x14]
    ldr r0, [r5, #0x28]
    str r0, [sb, #0x18]
    ldr r0, [r5, #0x2c]
    str r0, [sb, #0x1c]
    ldr r0, [r5, #0x1c4]
    str r0, [sb, #0x20]
    ldr r0, [r5, #0x290]
    str r0, [sb, #0x24]
    ldr r0, [r5, #0x294]
    str r0, [sb, #0x28]
    ldr r0, [r4, #0x4c4]
    str r0, [sb, #0x2c]
_L02fb2d7c:
    mov r0, r6
_L02fb2d80:
    ldmia sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fd410c /* literal loaded at 0x02fb2a58, 0x02fb2cdc */
    dcd 0x000024d4 /* literal loaded at 0x02fb2a64 */
    dcd 0x02fd610c /* literal loaded at 0x02fb2a7c */
    dcd 0x02fdcd00 /* literal loaded at 0x02fb2a88 */
    dcd 0x02fd43a4 /* literal loaded at 0x02fb2b2c */
}
#endif

#if ARM7I_FUNCTION == 0x02fb2d9c
#pragma thumb off
extern void ARM7i_02FB51E4(void);
extern void ARM7i_Print_02FB522C(void);
/* rom: 0x02fb2d9c; 772 bytes; arm. */
asm void ARM7I_02FB2D9C(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    ldr r1, [pc, #0x2f4]
    mov r7, r0
    ldr r0, [r1]
    mov r4, #1
    cmp r0, #0
    beq _L02fb3094
    mov r6, #0x6b
    mov r5, #0
    mov r0, r6
    mov r1, r5
    bl ARM7i_02FB51E4
    ldr r0, [r7, #0x10]
    mov r1, r5
    bl ARM7i_Print_02FB522C
    mov r1, r5
    mov r0, #0xd2
    bl ARM7i_02FB51E4
    ldr r0, [r7, #0x18]
    mov r1, r4
    bl ARM7i_Print_02FB522C
    ldr r1, [r7, #0xc]
    mov r0, r6
    ldr r8, [r1, #0x68]
    mov r1, r5
    bl ARM7i_02FB51E4
    mov r0, r8, lsr #1
    mov r1, r5
    bl ARM7i_Print_02FB522C
    mov r0, #0xd4
    mov r1, r4
    bl ARM7i_02FB51E4
    ldr r1, [r7, #0xc]
    ldr r3, [r7, #0x28]
    ldrb r2, [r1, #0x58]
    mov r0, r6
    mul r8, r3, r2
    mov r1, r5
    bl ARM7i_02FB51E4
    mov r0, r8, lsr #1
    mov r1, r5
    bl ARM7i_Print_02FB522C
    mov r0, #0xd6
    mov r1, r5
    bl ARM7i_02FB51E4
    ldr r0, [r7, #0x14]
    mov r1, r5
    bl ARM7i_Print_02FB522C
    mov r0, #0xd7
    mov r1, r4
    bl ARM7i_02FB51E4
    ldr r1, [r7, #0xc]
    ldr ip, [r7, #0x2c]
    ldrb r3, [r1, #0x58]
    ldr r2, [r1, #0x40]
    mov r0, r6
    mla r8, ip, r3, r2
    mov r1, r5
    bl ARM7i_02FB51E4
    mov r0, r8, lsr #1
    mov r1, r5
    bl ARM7i_Print_02FB522C
    mov r0, #0xd9
    mov r1, r5
    bl ARM7i_02FB51E4
    ldr r0, [r7, #0x18]
    mov r1, r5
    bl ARM7i_Print_02FB522C
    mov r0, #0xda
    mov r1, r4
    bl ARM7i_02FB51E4
    ldr r0, [r7, #0xc]
    ldr r2, [r7, #0x24]
    ldrb r1, [r0, #0x58]
    mov r0, r6
    mul r8, r2, r1
    mov r1, r5
    bl ARM7i_02FB51E4
    mov r1, r5
    mov r0, r8, lsr #1
    bl ARM7i_Print_02FB522C
    mov r1, r5
    mov r0, #0xdc
    bl ARM7i_02FB51E4
    ldr r0, [r7, #0x10]
    mov r1, r5
    bl ARM7i_Print_02FB522C
    mov r1, r4
    mov r0, #0xdd
    bl ARM7i_02FB51E4
    ldr r3, [r7, #0x20]
    ldr r1, [r7, #0xc]
    mov r0, r6
    ldrb r2, [r1, #0x58]
    mov r1, r5
    mul r8, r3, r2
    bl ARM7i_02FB51E4
    mov r0, r8, lsr #1
    mov r1, r5
    bl ARM7i_Print_02FB522C
    mov r0, #0xdf
    mov r1, r4
    bl ARM7i_02FB51E4
    ldr r3, [r7, #0x1c]
    ldr r1, [r7, #0xc]
    mov r0, r6
    ldrb r2, [r1, #0x58]
    mov r1, r5
    mul r8, r3, r2
    bl ARM7i_02FB51E4
    mov r0, r8
    mov r1, r5
    bl ARM7i_Print_02FB522C
    mov r0, #0xe1
    mov r1, r4
    bl ARM7i_02FB51E4
    ldr r1, [r7, #0xc]
    mov r0, r6
    ldrb r2, [r1, #0x58]
    mov r1, r4
    mov r8, r2, lsl #9
    bl ARM7i_02FB51E4
    mov r0, r6
    mov r1, r5
    bl ARM7i_02FB51E4
    mov r0, r8
    mov r1, r5
    bl ARM7i_Print_02FB522C
    mov r0, #0xe4
    mov r1, r4
    bl ARM7i_02FB51E4
    ldr r1, [r7, #0xc]
    mov r0, #0xe5
    ldr r2, [r1, #0x38]
    mov r1, r4
    sub r8, r2, #1
    bl ARM7i_02FB51E4
    mov r0, r6
    mov r1, r5
    bl ARM7i_02FB51E4
    mov r0, r8
    mov r1, r5
    bl ARM7i_Print_02FB522C
    mov r1, r4
    mov r0, #0xe7
    bl ARM7i_02FB51E4
    mov r1, r4
    mov r0, #0x64
    bl ARM7i_02FB51E4
    ldr r0, [r7, #0x290]
    cmp r0, #0
    beq _L02fb3038
    mov r0, r6
    mov r1, r5
    bl ARM7i_02FB51E4
    ldr r0, [r7, #0x294]
    mov r1, r5
    bl ARM7i_Print_02FB522C
    mov r1, r5
    mov r0, #0xea
    bl ARM7i_02FB51E4
    ldr r0, [r7, #0x290]
    mov r1, r5
    bl ARM7i_Print_02FB522C
    mov r1, r4
    mov r0, #0xeb
    bl ARM7i_02FB51E4
_L02fb3038:
    add r0, r7, #0x2000
    ldr r0, [r0, #0x4c4]
    cmp r0, #0
    beq _L02fb3094
    mov r4, #0
    mov r1, r4
    mov r0, #0x6b
    bl ARM7i_02FB51E4
    add r0, r7, #0x2000
    ldr r0, [r0, #0x4c4]
    mov r1, r4
    bl ARM7i_Print_02FB522C
    mov r1, r4
    mov r0, #0xed
    bl ARM7i_02FB51E4
    ldr r0, [r7, #4]
    mov r1, #1
    cmp r0, #0
    beq _L02fb308c
    mov r0, #0xee
    b _L02fb3090
_L02fb308c:
    mov r0, #0xef
_L02fb3090:
    bl ARM7i_02FB51E4
_L02fb3094:
    ldmia sp!, {r4, r5, r6, r7, r8, lr}
    bx lr
    dcd 0x02fd410c /* literal loaded at 0x02fb2da0 */
}
#endif

#if ARM7I_FUNCTION == 0x02fb33ac
#pragma thumb off
extern void ARM7I_02FB3730(void);
extern void ARM7i_02FB551C(void);
extern void ARM7i_02FB8124(void);
extern void ARM7i_02FB8780(void);
extern void ARM7i_02FBAFD8(void);
extern void ARM7i_Free_02FB95E0(void);
extern void ARM7i_GetWord14_02FB96C4(void);
extern void ARM7i_IsDotDot_02FB8070(void);
extern void ARM7i_IsDot_02FB802C(void);
extern void ARM7i_Print_02FB5200(void);
/* rom: 0x02fb33ac; 900 bytes; arm. */
asm void ARM7I_02FB33AC(void)
{
_L02fb33ac:
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x210
    ldr r5, [pc, #0x364]
    ldr r4, [pc, #0x364]
    ldr r1, [r5, #0x4c0]
    mov r10, r0
    cmp r1, #0x10
    mov r6, #2
    ble _L02fb33f4
    ldr r0, [r4]
    cmp r0, #0
    beq _L02fb33ec
    mov r1, r10
    mov r0, #0xf4
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb33ec:
    mov r0, #0
    b _L02fb3714
_L02fb33f4:
    add r1, r1, #1
    str r1, [r5, #0x4c0]
    ldr r1, [r5, #0x4d0]
    cmp r1, #0
    beq _L02fb3450
    bl ARM7I_02FB8558
    movs r7, r0
    bne _L02fb3434
    ldr r0, [r4]
    cmp r0, #0
    beq _L02fb3430
    mov r1, r10
    mov r0, #0xf5
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb3430:
    b _L02fb33ec
_L02fb3434:
    ldr r1, [r4, #4]
    bl ARM7i_02FB8124
    ldr r1, [r5, #0x4c4]
    add r1, r1, r0
    mov r0, r7
    str r1, [r5, #0x4c4]
    bl ARM7i_Free_02FB95E0
_L02fb3450:
    mov r0, r10
    bl ARM7I_02FB8558
    movs sb, r0
    ldr r0, [r4]
    bne _L02fb3480
    cmp r0, #0
    beq _L02fb347c
    mov r1, r10
    mov r0, #0xf6
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb347c:
    b _L02fb33ec
_L02fb3480:
    cmp r0, #0
    ldrne r0, [r5, #0x4d0]
    cmpne r0, #0
    beq _L02fb34a0
    mov r1, r10
    mov r0, #0x64
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb34a0:
    mov r0, sb
    bl ARM7i_GetWord14_02FB96C4
    cmp r0, #0
    ldreq r0, [r4, #0x18]
    mov r1, r10
    addeq r0, r0, #1
    streq r0, [r4, #0x18]
    mov r0, sb
    bl ARM7I_02FB3730
    cmp r0, #0
    bne _L02fb34f4
    mov r0, sb
    bl ARM7i_Free_02FB95E0
    ldr r0, [r4]
    cmp r0, #0
    beq _L02fb34f0
    mov r1, r10
    mov r0, #0xf7
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb34f0:
    b _L02fb33ec
_L02fb34f4:
    mov r0, #0
    mov r1, sb
    mov r2, r0
    mov r3, r0
    str r6, [sp]
    bl ARM7i_02FB8780
    movs r7, r0
    beq _L02fb35fc
    ldr r11, [pc, #0x20c]
    ldr r8, [pc, #0x20c]
_L02fb351c:
    ldr r1, [r7, #4]
    ldrb r0, [r1, #0xb]
    tst r0, #0x18
    bne _L02fb35d4
    mov r0, r11
    add r2, r1, #8
    bl ARM7i_02FBAFD8
    mov r0, r8
    mov r1, r10
    mov r2, r11
    bl ARM7i_02FB551C
    ldr r0, [r4]
    cmp r0, #0
    ldrne r0, [r5, #0x4d0]
    cmpne r0, #0
    beq _L02fb356c
    mov r0, #0xf8
    mov r1, r8
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb356c:
    ldr r0, [r7, #4]
    mov r1, r8
    ldrb r0, [r0, #0xb]
    tst r0, #2
    ldrne r0, [r4, #0x14]
    addne r0, r0, #1
    strne r0, [r4, #0x14]
    ldreq r0, [r4, #0x10]
    addeq r0, r0, #1
    streq r0, [r4, #0x10]
    mov r0, r7
    bl ARM7I_02FB3730
    cmp r0, #0
    bne _L02fb35d4
    mov r0, r7
    bl ARM7i_Free_02FB95E0
    mov r0, sb
    bl ARM7i_Free_02FB95E0
    ldr r0, [r4]
    cmp r0, #0
    beq _L02fb35d0
    mov r1, r8
    mov r0, #0xf9
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb35d0:
    b _L02fb33ec
_L02fb35d4:
    mov r2, #0
    mov r0, r7
    mov r1, sb
    mov r3, r2
    str r6, [sp]
    bl ARM7i_02FB8780
    cmp r0, #0
    bne _L02fb351c
    mov r0, r7
    bl ARM7i_Free_02FB95E0
_L02fb35fc:
    mov r0, sb
    bl ARM7i_Free_02FB95E0
    mov r0, r10
    bl ARM7I_02FB8558
    movs r7, r0
    bne _L02fb3634
    ldr r0, [r4]
    cmp r0, #0
    beq _L02fb3630
    mov r1, r10
    mov r0, #0xfa
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb3630:
    b _L02fb33ec
_L02fb3634:
    mov r0, #0
    mov r1, r7
    mov r2, r0
    mov r3, r0
    str r6, [sp]
    bl ARM7i_02FB8780
    movs r4, r0
    beq _L02fb36fc
    ldr sb, [pc, #0xcc]
    add r8, sp, #4
_L02fb365c:
    ldr r0, [r4, #4]
    ldrb r1, [r0, #0xb]
    tst r1, #0x10
    beq _L02fb36d4
    add r1, r0, #8
    bl ARM7i_IsDot_02FB802C
    cmp r0, #0
    bne _L02fb36d4
    ldr r0, [r4, #4]
    add r1, r0, #8
    bl ARM7i_IsDotDot_02FB8070
    cmp r0, #0
    bne _L02fb36d4
    ldr r1, [r4, #4]
    mov r0, sb
    add r2, r1, #8
    bl ARM7i_02FBAFD8
    mov r0, r8
    mov r1, r10
    mov r2, sb
    bl ARM7i_02FB551C
    mov r0, r8
    bl _L02fb33ac
    cmp r0, #0
    bne _L02fb36d4
    mov r0, r7
    bl ARM7i_Free_02FB95E0
    mov r0, r4
    bl ARM7i_Free_02FB95E0
    b _L02fb33ec
_L02fb36d4:
    mov r2, #0
    mov r0, r4
    mov r1, r7
    mov r3, r2
    str r6, [sp]
    bl ARM7i_02FB8780
    cmp r0, #0
    bne _L02fb365c
    mov r0, r4
    bl ARM7i_Free_02FB95E0
_L02fb36fc:
    mov r0, r7
    bl ARM7i_Free_02FB95E0
    ldr r1, [r5, #0x4c0]
    mov r0, #1
    sub r1, r1, #1
    str r1, [r5, #0x4c0]
_L02fb3714:
    add sp, sp, #0x210
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fd610c /* literal loaded at 0x02fb33b4 */
    dcd 0x02fd410c /* literal loaded at 0x02fb33b8 */
    dcd 0x02fd63a4 /* literal loaded at 0x02fb3514, 0x02fb3654 */
    dcd 0x02fd63be /* literal loaded at 0x02fb3518 */
}
#endif

#if ARM7I_FUNCTION == 0x02fb3730
#pragma thumb off
extern void ARM7i_02FB2980(void);
extern void ARM7i_02FB40F4(void);
extern void ARM7i_02FB8F00(void);
extern void ARM7i_GetWord14_02FB96C4(void);
extern void ARM7i_Print_02FB5200(void);
extern void ARM7i_ReadSplitIndex(void);
extern void ARM7i_TestBit(void);
extern void ARM7i_WriteSplitIndex(void);
/* rom: 0x02fb3730; 636 bytes; arm. */
asm void ARM7I_02FB3730(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r4, [pc, #0x264]
    mov r10, r0
    mov sb, r1
    mov r8, #0
    bl ARM7i_GetWord14_02FB96C4
    cmp r0, #0
    beq _L02fb3778
    ldr r0, [r10]
    ldr r1, [r0, #0x28]
    cmp r1, #8
    bne _L02fb3774
    ldr r1, [r0, #0x2c]
    bl ARM7i_02FB2980
    mov r5, r0
    mov r7, #1
    b _L02fb37a4
_L02fb3774:
    b _L02fb3994
_L02fb3778:
    ldr r1, [r10, #4]
    ldrb r0, [r1, #0xb]
    tst r0, #0x10
    movne r7, #1
    bne _L02fb3798
    tst r0, #2
    movne r8, #1
    mov r7, #0
_L02fb3798:
    ldr r0, [r10]
    bl ARM7i_ReadSplitIndex
    mov r5, r0
_L02fb37a4:
    mov r6, #0
    str r6, [sp]
    cmp r5, #2
    blo _L02fb37c4
    ldr r0, [r10]
    ldr r0, [r0, #0x38]
    cmp r5, r0
    bls _L02fb37c8
_L02fb37c4:
    mov r5, #0
_L02fb37c8:
    mvn r11, #0
    b _L02fb3874
_L02fb37d0:
    ldr r0, [pc, #0x1cc]
    add r6, r6, #1
    ldr r1, [r0, #0x4c8]
    cmp r1, r5
    bhi _L02fb3858
    ldr r0, [r0, #0x4cc]
    cmp r5, r0
    bhs _L02fb3858
    ldr r0, [pc, #0x1b0]
    sub r1, r5, r1
    bl ARM7i_TestBit
    cmp r0, #0
    beq _L02fb382c
    ldr r0, [sp]
    cmp r0, #0
    bne _L02fb382c
    mov r0, r5
    bl ARM7i_02FB40F4
    cmp r0, #0
    moveq r0, #0
    beq _L02fb3998
    mov r0, #1
    str r0, [sp]
_L02fb382c:
    ldr r0, [pc, #0x170]
    ldr r0, [r0, #0x4c8]
    sub r1, r5, r0
    add r0, r4, r1, lsr #3
    and r2, r1, #7
    mov r1, #1
    mov r1, r1, lsl r2
    ldrb r2, [r0, #0x298]
    and r1, r1, #0xff
    orr r1, r2, r1
    strb r1, [r0, #0x298]
_L02fb3858:
    ldr r0, [r10]
    mov r1, r5
    ldr r2, [r0, #0x570]
    ldr r2, [r2, #4]
    mov lr, pc
    bx r2
    mov r5, r0
_L02fb3874:
    cmp r5, #0
    beq _L02fb3884
    cmp r5, r11
    bne _L02fb37d0
_L02fb3884:
    ldr r0, [pc, #0x118]
    ldr r0, [r0, #0x4d0]
    cmp r0, #0
    beq _L02fb3994
    cmp r7, #0
    ldrne r0, [r4, #0x2c]
    addne r0, r0, r6
    strne r0, [r4, #0x2c]
    bne _L02fb3994
    cmp r8, #0
    ldrne r0, [r4, #0x28]
    addne r0, r0, r6
    strne r0, [r4, #0x28]
    ldreq r0, [r4, #0x24]
    addeq r0, r0, r6
    streq r0, [r4, #0x24]
    ldmia r10, {r1, r2}
    ldrb r0, [r1, #0x58]
    ldr r1, [r1, #0x5c]
    mov r0, r0, lsl #9
    sub r5, r0, #1
    ldr r0, [r2, #0x1c]
    mov r3, r6, lsl r1
    add r1, r0, r5
    mvn r0, r5
    and r0, r1, r0
    cmp r0, r3, lsl #9
    mov r1, r3, lsl #9
    beq _L02fb3994
    ldr r0, [r4, #4]
    cmp r0, #0
    beq _L02fb3978
    str r1, [r2, #0x1c]
    ldr r1, [r10, #4]
    ldr r0, [r1, #0x1c]
    cmp r0, #0
    bne _L02fb3924
    ldr r0, [r10]
    mov r2, #0
    bl ARM7i_WriteSplitIndex
_L02fb3924:
    mov r1, #1
    mov r0, r10
    mov r2, r1
    bl ARM7i_02FB8F00
    cmp r0, #0
    ldr r0, [r4]
    bne _L02fb3960
    cmp r0, #0
    beq _L02fb3958
    mov r1, sb
    mov r2, #1
    mov r0, #0xfb
    bl ARM7i_Print_02FB5200
_L02fb3958:
    mov r0, #0
    b _L02fb3998
_L02fb3960:
    cmp r0, #0
    beq _L02fb3994
    mov r1, sb
    mov r2, #1
    mov r0, #0xfc
    b _L02fb3990
_L02fb3978:
    ldr r0, [r4]
    cmp r0, #0
    beq _L02fb3994
    mov r1, sb
    mov r0, #0xfd
    mov r2, #1
_L02fb3990:
    bl ARM7i_Print_02FB5200
_L02fb3994:
    mov r0, #1
_L02fb3998:
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fd410c /* literal loaded at 0x02fb3734 */
    dcd 0x02fd610c /* literal loaded at 0x02fb37d0, 0x02fb382c, 0x02fb3884 */
    dcd 0x02fd43a4 /* literal loaded at 0x02fb37f0 */
}
#endif

#if ARM7I_FUNCTION == 0x02fb3cec
#pragma thumb off
extern void ARM7i_02FB3FAC(void);
extern void ARM7i_02FB551C(void);
extern void ARM7i_02FB8780(void);
extern void ARM7i_02FBAFD8(void);
extern void ARM7i_Free_02FB95E0(void);
extern void ARM7i_GetWord14_02FB96C4(void);
extern void ARM7i_IsDotDot_02FB8070(void);
extern void ARM7i_IsDot_02FB802C(void);
extern void ARM7i_Print_02FB5200(void);
/* rom: 0x02fb3cec; 704 bytes; arm. */
asm void ARM7I_02FB3CEC(void)
{
_L02fb3cec:
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x210
    ldr r4, [pc, #0x298]
    mov r10, r0
    mov r6, #2
    bl ARM7I_02FB8558
    movs r7, r0
    ldr r0, [r4]
    bne _L02fb3d30
    cmp r0, #0
    beq _L02fb3d28
    mov r1, r10
    mov r0, #0xff
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb3d28:
    mov r0, #0
    b _L02fb3f88
_L02fb3d30:
    cmp r0, #0
    beq _L02fb3d48
    mov r1, r10
    mov r0, #0x64
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb3d48:
    mov r0, r7
    bl ARM7i_GetWord14_02FB96C4
    cmp r0, #0
    ldreq r0, [r4, #0x18]
    mov r1, r10
    addeq r0, r0, #1
    streq r0, [r4, #0x18]
    mov r0, r7
    bl ARM7i_02FB3FAC
    cmp r0, #0
    bne _L02fb3d9c
    mov r0, r7
    bl ARM7i_Free_02FB95E0
    ldr r0, [r4]
    cmp r0, #0
    beq _L02fb3d98
    mov r1, r10
    mov r0, #0x100
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb3d98:
    b _L02fb3d28
_L02fb3d9c:
    mov r0, #0
    mov r1, r7
    mov r2, r0
    mov r3, r0
    str r6, [sp]
    bl ARM7i_02FB8780
    movs r8, r0
    beq _L02fb3e7c
    ldr r11, [pc, #0x1d4]
    ldr r5, [pc, #0x1d4]
    ldr sb, [pc, #0x1d4]
_L02fb3dc8:
    ldr r1, [r8, #4]
    ldrb r0, [r1, #0xb]
    tst r0, #0x18
    bne _L02fb3e54
    mov r0, r5
    add r2, r1, #8
    bl ARM7i_02FBAFD8
    mov r0, sb
    mov r1, r10
    mov r2, r5
    bl ARM7i_02FB551C
    ldr r0, [r4]
    cmp r0, #0
    beq _L02fb3e10
    mov r0, r11
    mov r1, sb
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb3e10:
    mov r0, r8
    mov r1, sb
    bl ARM7i_02FB3FAC
    cmp r0, #0
    bne _L02fb3e54
    mov r0, r8
    bl ARM7i_Free_02FB95E0
    mov r0, r7
    bl ARM7i_Free_02FB95E0
    ldr r0, [r4]
    cmp r0, #0
    beq _L02fb3e50
    ldr r0, [pc, #0x15c]
    mov r1, sb
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb3e50:
    b _L02fb3d28
_L02fb3e54:
    mov r2, #0
    mov r0, r8
    mov r1, r7
    mov r3, r2
    str r6, [sp]
    bl ARM7i_02FB8780
    cmp r0, #0
    bne _L02fb3dc8
    mov r0, r8
    bl ARM7i_Free_02FB95E0
_L02fb3e7c:
    mov r0, r7
    bl ARM7i_Free_02FB95E0
    mov r0, r10
    bl ARM7I_02FB8558
    movs r7, r0
    bne _L02fb3eb4
    ldr r0, [r4]
    cmp r0, #0
    beq _L02fb3eb0
    ldr r0, [pc, #0x100]
    mov r1, r10
    mov r2, #1
    bl ARM7i_Print_02FB5200
_L02fb3eb0:
    b _L02fb3d28
_L02fb3eb4:
    mov r0, #0
    mov r1, r7
    mov r2, r0
    mov r3, r0
    str r6, [sp]
    bl ARM7i_02FB8780
    movs r8, r0
    beq _L02fb3f7c
    ldr r5, [pc, #0xc0]
    add r4, sp, #4
_L02fb3edc:
    ldr r0, [r8, #4]
    ldrb r1, [r0, #0xb]
    tst r1, #0x10
    beq _L02fb3f54
    add r1, r0, #8
    bl ARM7i_IsDot_02FB802C
    cmp r0, #0
    bne _L02fb3f54
    ldr r0, [r8, #4]
    add r1, r0, #8
    bl ARM7i_IsDotDot_02FB8070
    cmp r0, #0
    bne _L02fb3f54
    ldr r1, [r8, #4]
    mov r0, r5
    add r2, r1, #8
    bl ARM7i_02FBAFD8
    mov r0, r4
    mov r1, r10
    mov r2, r5
    bl ARM7i_02FB551C
    mov r0, r4
    bl _L02fb3cec
    cmp r0, #0
    bne _L02fb3f54
    mov r0, r7
    bl ARM7i_Free_02FB95E0
    mov r0, r8
    bl ARM7i_Free_02FB95E0
    b _L02fb3d28
_L02fb3f54:
    mov r2, #0
    mov r0, r8
    mov r1, r7
    mov r3, r2
    str r6, [sp]
    bl ARM7i_02FB8780
    cmp r0, #0
    bne _L02fb3edc
    mov r0, r8
    bl ARM7i_Free_02FB95E0
_L02fb3f7c:
    mov r0, r7
    bl ARM7i_Free_02FB95E0
    mov r0, #1
_L02fb3f88:
    add sp, sp, #0x210
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fd410c /* literal loaded at 0x02fb3cf4 */
    dcd 0x00000101 /* literal loaded at 0x02fb3dbc */
    dcd 0x02fd63a4 /* literal loaded at 0x02fb3dc0, 0x02fb3ed4 */
    dcd 0x02fd63be /* literal loaded at 0x02fb3dc4 */
    dcd 0x00000102 /* literal loaded at 0x02fb3e40 */
    dcd 0x00000103 /* literal loaded at 0x02fb3ea0 */
}
#endif

#if ARM7I_FUNCTION == 0x02fb4214
#pragma thumb off
extern void ARM7I_02FB606C(void);
extern void ARM7I_02FB6440(void);
extern void ARM7I_02FB6758(void);
extern void ARM7i_02FB29DC(void);
extern void ARM7i_02FB4B70(void);
extern void ARM7i_02FB68BC(void);
extern void ARM7i_02FB702C(void);
extern void ARM7i_02FBC848(void);
extern void ARM7i_02FBE40C(void);
extern void ARM7i_Copy_02FB5394(void);
extern void ARM7i_Invalidate_02FB69E0(void);
extern void ARM7i_ReadSplitIndex(void);
extern void ARM7i_Set_02FBE3F0(void);
extern void ARM7i_Unlock_02FB6B70(void);
extern void ARM7i_WriteSplitIndex(void);
/* rom: 0x02fb4214; 1596 bytes; arm. */
asm void ARM7I_02FB4214(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x24
    ldr r3, [pc, #0x620]
    mov r4, r0
    ldr r0, [r3]
    mov r10, r1
    cmp r0, #0
    mov sb, r2
    mvneq r0, #0
    beq _L02fb4838
    cmp sb, #0
    moveq r0, #0
    beq _L02fb4838
    mov r8, #0
    mov r0, r8
    bl ARM7i_Set_02FBE3F0
    mov r0, r4
    mov r1, #3
    bl ARM7I_02FB6440
    movs r4, r0
    subeq r7, r8, #1
    beq _L02fb4824
    ldr r1, [r4]
    ldr r0, [r1, #4]
    ldr r5, [r1]
    ldr r0, [r0, #0x1c]
    cmp r0, #0
    streq r8, [r4, #0xc]
    ldr r0, [r4]
    ldr r3, [r5, #0x24]
    ldr r0, [r0, #4]
    mvn r1, r3
    ldr r2, [r0, #0x1c]
    add r0, r2, r3
    and r0, r1, r0
    str r0, [sp, #0x10]
    cmp r0, r2
    mvnlo r0, #0
    strlo r0, [sp, #0x10]
    mov r0, r4
    bl ARM7I_02FB6758
    cmp r0, #0
    mvneq r7, #0
    beq _L02fb4790
    ldrh r0, [r4, #4]
    tst r0, #8
    ldrne r0, [r4]
    ldrne r0, [r0, #4]
    ldrne r0, [r0, #0x1c]
    cmpne r0, #0
    beq _L02fb4314
    add r2, sp, #0x1c
    mov r0, r4
    mov r1, #0
    mov r3, #2
    bl ARM7I_02FB606C
    cmp r0, #0
    mvneq r7, #0
    beq _L02fb4790
    mov r0, r4
    bl ARM7I_02FB6758
    cmp r0, #0
    mvneq r7, #0
    beq _L02fb4790
_L02fb4314:
    ldr r0, [r4, #8]
    add r1, r0, sb
    str r1, [sp, #0x1c]
    ldr r0, [r4, #8]
    cmp r1, r0
    movlo r8, #0xf
    sublo r7, r8, #0x10
    blo _L02fb4790
    cmp r1, #0x80000000
    movhi r8, #0xf
    subhi r7, r8, #0x10
    bhi _L02fb4790
    mov r7, #0
    b _L02fb4734
_L02fb434c:
    mov r0, #0
    str r0, [sp, #0x18]
    str r0, [sp, #0xc]
    ldr r2, [r4, #8]
    ldr r0, [sp, #0x10]
    ldr r1, [r5, #0x24]
    cmp r2, r0
    and r0, r2, r1
    blo _L02fb4448
    mov r1, #1
    str r1, [sp, #0xc]
    str sb, [sp, #0x1c]
    add r1, sb, #0xff
    add r1, r1, #0x100
    mov r1, r1, lsr #9
    add r0, r1, r0, lsr #9
    ldr r6, [r5, #0x570]
    sub r2, r0, #1
    ldr r1, [r5, #0x5c]
    ldr r3, [sp, #0xc]
    mov r1, r2, lsr r1
    add r2, r1, #1
    ldr r6, [r6]
    mov r0, r5
    add r1, r4, #0xc
    mov lr, pc
    bx r6
    movs r11, r0
    bne _L02fb43d8
    bl ARM7i_02FBE40C
    cmp r0, #7
    beq _L02fb473c
    ldr r0, [sp, #0xc]
    sub r7, r0, #2
    b _L02fb4790
_L02fb43d8:
    ldr r0, [r4, #0xc]
    add r0, r0, r11
    sub r0, r0, #1
    str r0, [sp, #0x20]
    ldr r1, [r4]
    ldmia r1, {r0, r1}
    bl ARM7i_ReadSplitIndex
    cmp r0, #0
    bne _L02fb440c
    ldr r1, [r4]
    ldr r2, [r4, #0xc]
    ldmia r1, {r0, r1}
    bl ARM7i_WriteSplitIndex
_L02fb440c:
    ldr r1, [r4, #0xc]
    mov r0, r5
    bl ARM7i_02FB29DC
    str r0, [r4, #0x10]
    ldr r0, [r5, #0x5c]
    mov r1, r11, lsl r0
    mov r0, r1, lsl #9
    str r0, [sp, #0x1c]
    ldr r0, [sp, #0x10]
    add r0, r0, r1, lsl #9
    str r0, [sp, #0x10]
    cmp r0, r1, lsl #9
    mvnlo r0, #0
    strlo r0, [sp, #0x10]
    b _L02fb44a8
_L02fb4448:
    add r1, sb, #0xff
    add r1, r1, #0x100
    mov r1, r1, lsr #9
    add r0, r1, r0, lsr #9
    str sb, [sp, #0x1c]
    sub r2, r0, #1
    ldr r0, [r5, #0x5c]
    add r1, sp, #0x18
    mov r0, r2, lsr r0
    add r3, r0, #1
    ldr r0, [sp, #0xc]
    add r2, sp, #0x20
    str r0, [sp, #0x18]
    str r1, [sp]
    ldr r6, [r5, #0x570]
    ldr r1, [r4, #0xc]
    ldr r6, [r6, #0x1c]
    mov r0, r5
    mov lr, pc
    bx r6
    movs r11, r0
    ldreq r0, [sp, #0xc]
    subeq r7, r0, #1
    beq _L02fb4790
_L02fb44a8:
    ldr r0, [r4, #8]
    ldr r1, [pc, #0x394]
    ands r1, r0, r1
    str r1, [sp, #8]
    bne _L02fb44c4
    cmp sb, #0x200
    bge _L02fb45f4
_L02fb44c4:
    ldr r2, [r5, #0x24]
    ldr r1, [sp, #8]
    ldr r3, [r4, #0x10]
    rsb r6, r1, #0x200
    and r0, r0, r2
    add r1, r3, r0, lsr #9
    cmp r6, sb
    mov r0, r4
    movgt r6, sb
    bl ARM7i_02FB68BC
    cmp r0, #0
    beq _L02fb473c
    cmp r10, #0
    beq _L02fb4520
    ldr r0, [r4]
    mov r1, r10
    ldr r0, [r0, #4]
    mov r2, r6
    ldr r0, [r0, #0x2c]
    add r3, r0, #0x1c
    ldr r0, [sp, #8]
    add r0, r3, r0
    bl ARM7i_Copy_02FB5394
_L02fb4520:
    ldr r0, [r4]
    ldr r1, [r0, #4]
    mov r0, #1
    str r0, [r1, #0x30]
    ldr r0, [r4]
    ldr r0, [r0, #4]
    ldr r0, [r0, #0x28]
    tst r0, #0x10
    bne _L02fb4558
    mov r0, r4
    mov r1, #0
    bl ARM7i_02FB68BC
    cmp r0, #0
    beq _L02fb473c
_L02fb4558:
    ldr r0, [r4, #8]
    cmp r10, #0
    add r1, r0, r6
    str r1, [r4, #8]
    ldr r0, [r5, #0x24]
    addne r10, r10, r6
    sub sb, sb, r6
    add r7, r7, r6
    tst r1, r0
    bne _L02fb45f4
    subs r11, r11, #1
    ldrne r1, [r4, #0x10]
    ldrneb r0, [r5, #0x58]
    addne r0, r1, r0
    strne r0, [r4, #0x10]
    ldrne r0, [r4, #0xc]
    addne r0, r0, #1
    strne r0, [r4, #0xc]
    bne _L02fb45f4
    ldr r0, [sp, #0xc]
    cmp r0, #0
    bne _L02fb45dc
    ldr r0, [sp, #0x10]
    cmp r1, r0
    bhs _L02fb45dc
    ldr r0, [sp, #0x18]
    cmp r0, #0
    ldrne r0, [r4, #8]
    movne r8, #0x65
    subne r0, r0, r6
    strne r0, [r4, #8]
    subne r7, r8, #0x66
    bne _L02fb4790
_L02fb45dc:
    ldr r1, [sp, #0x20]
    mov r0, r5
    str r1, [r4, #0xc]
    ldr r1, [sp, #0x20]
    bl ARM7i_02FB29DC
    str r0, [r4, #0x10]
_L02fb45f4:
    cmp r11, #0
    ldrne r0, [pc, #0x248]
    cmpne sb, r0
    ble _L02fb4734
    ldr r2, [r4, #8]
    ldr r0, [r5, #0x24]
    ldr r1, [r4, #0x10]
    and r0, r2, r0
    str sb, [sp, #0x1c]
    add r1, r1, r0, lsr #9
    ldr r2, [r5, #0x5c]
    str r1, [sp, #4]
    mov r1, r11, lsl r2
    sub r11, r1, r0, lsr #9
    cmp r11, sb, lsr #9
    mov r3, sb, lsr #9
    ldrhi r1, [r4, #0xc]
    addhi r0, r3, r0, lsr #9
    addhi r0, r1, r0, lsr r2
    movhi r11, r3
    strhi r0, [sp, #0x20]
    str r11, [sp, #0x1c]
    mov r1, r11
    b _L02fb4700
_L02fb4654:
    ldr r0, [pc, #0x1f0]
    cmp r1, r0
    movhi r6, r0
    movls r0, r1, lsl #0x10
    movls r6, r0, lsr #0x10
    ldr r0, [r5, #0x4b0]
    cmp r10, #0
    orr r0, r0, #0x20
    str r0, [r5, #0x4b0]
    beq _L02fb46c0
    mov r0, #0
    str r0, [sp]
    mov r3, r6, lsl #0x10
    ldr r0, [r5, #0x34]
    ldr r1, [sp, #4]
    mov r2, r10
    mov r3, r3, lsr #0x10
    bl ARM7i_02FB702C
    cmp r0, #0
    bne _L02fb46c0
    ldr r0, [r5, #0x4b0]
    bic r0, r0, #0x20
    str r0, [r5, #0x4b0]
    bl ARM7i_02FBE40C
    cmp r0, #0
    moveq r8, #0xd
    b _L02fb4790
_L02fb46c0:
    ldr r1, [r5, #0x4b0]
    mov r0, r4
    bic r1, r1, #0x20
    str r1, [r5, #0x4b0]
    ldr r1, [sp, #4]
    mov r2, r6
    mov r3, #0
    bl ARM7i_Invalidate_02FB69E0
    ldr r0, [sp, #4]
    cmp r10, #0
    add r0, r0, r6
    str r0, [sp, #4]
    ldr r0, [sp, #0x1c]
    addne r10, r10, r6, lsl #9
    sub r1, r0, r6
    str r1, [sp, #0x1c]
_L02fb4700:
    cmp r1, #0
    bne _L02fb4654
    ldr r1, [r4, #8]
    mov r0, r5
    add r1, r1, r11, lsl #9
    str r1, [r4, #8]
    ldr r1, [sp, #0x20]
    sub sb, sb, r11, lsl #9
    str r1, [r4, #0xc]
    add r7, r7, r11, lsl #9
    ldr r1, [sp, #0x20]
    bl ARM7i_02FB29DC
    str r0, [r4, #0x10]
_L02fb4734:
    cmp sb, #0
    bne _L02fb434c
_L02fb473c:
    ldr r0, [r4]
    cmp r0, #0
    cmpne r7, #0
    ble _L02fb4790
    add r0, sp, #0x14
    bl ARM7i_02FBC848
    ldr r0, [r4]
    ldr r1, [r0, #4]
    ldrb r0, [r1, #0xb]
    orr r0, r0, #0x20
    strb r0, [r1, #0xb]
    ldr r0, [r4]
    ldrh r1, [sp, #0x16]
    ldr r0, [r0, #4]
    strh r1, [r0, #0x16]
    ldr r0, [r4]
    ldrh r1, [sp, #0x14]
    ldr r0, [r0, #4]
    strh r1, [r0, #0x18]
    mov r0, #1
    str r0, [r4, #0x14]
_L02fb4790:
    ldr r0, [r4]
    cmp r0, #0
    beq _L02fb47dc
    ldr r0, [r0, #4]
    ldr r1, [r4, #8]
    ldr r0, [r0, #0x1c]
    cmp r1, r0
    bls _L02fb47dc
    mov r0, #1
    str r0, [r4, #0x14]
    ldr r0, [r4]
    ldr r1, [r4, #8]
    ldr r0, [r0, #4]
    str r1, [r0, #0x1c]
    ldr r0, [r4]
    ldr r1, [r0, #4]
    ldrb r0, [r1, #0xb]
    orr r0, r0, #0x20
    strb r0, [r1, #0xb]
_L02fb47dc:
    ldr r1, [r4, #8]
    ldr r0, [sp, #0x10]
    cmp r1, r0
    movhs r0, #1
    movlo r0, #0
    str r0, [r4, #0x1c]
    ldrh r0, [r4, #4]
    tst r0, #0x20
    beq _L02fb4810
    mov r0, r4
    bl ARM7i_02FB4B70
    cmp r0, #0
    mvneq r7, #0
_L02fb4810:
    ldr r0, [r5, #0x34]
    bl ARM7i_Unlock_02FB6B70
    cmp r0, #0
    mvneq r0, #0
    beq _L02fb4838
_L02fb4824:
    cmp r8, #0
    beq _L02fb4834
    mov r0, r8
    bl ARM7i_Set_02FBE3F0
_L02fb4834:
    mov r0, r7
_L02fb4838:
    add sp, sp, #0x24
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fdcd00 /* literal loaded at 0x02fb421c */
    dcd 0x000001ff /* literal loaded at 0x02fb44ac, 0x02fb45f8 */
    dcd 0x0000ffff /* literal loaded at 0x02fb4654 */
}
#endif

#if ARM7I_FUNCTION == 0x02fb4850
#pragma thumb off
extern void ARM7I_02FB606C(void);
extern void ARM7I_02FB6440(void);
extern void ARM7I_02FB6758(void);
extern void ARM7i_02FB29DC(void);
extern void ARM7i_02FB2A08(void);
extern void ARM7i_02FB68BC(void);
extern void ARM7i_02FB8F00(void);
extern void ARM7i_ReadSplitIndex(void);
extern void ARM7i_Set_02FBE3F0(void);
extern void ARM7i_Unlock_02FB6B70(void);
extern void ARM7i_WriteSplitIndex(void);
/* rom: 0x02fb4850; 800 bytes; arm. */
asm void ARM7I_02FB4850(void)
{
    stmfd sp!, {r0, r1, r2, r3}
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r1, [pc, #0x30c]
    mov r4, r0
    ldr r0, [r1]
    cmp r0, #0
    moveq r0, #0
    beq _L02fb4b60
    mov sb, #0
    mov r0, sb
    bl ARM7i_Set_02FBE3F0
    mov r0, r4
    mov r1, #3
    mov r6, sb
    bl ARM7I_02FB6440
    movs r4, r0
    beq _L02fb4b4c
    ldr r2, [r4]
    ldr r1, [r2, #4]
    ldr r5, [r2]
    ldr r1, [r1, #0x24]
    cmp r1, #1
    movgt sb, #1
    bgt _L02fb4b38
    bl ARM7I_02FB6758
    cmp r0, #0
    beq _L02fb4b38
    mov r0, r4
    mov r1, sb
    bl ARM7i_02FB68BC
    ldr r0, [r4]
    ldr r1, [sp, #0x2c]
    ldr r0, [r0, #4]
    ldr r0, [r0, #0x1c]
    cmp r1, r0
    movhi sb, #9
    bhi _L02fb4b38
    add r2, sp, #0x2c
    mov r0, r4
    mov r3, sb
    bl ARM7I_02FB606C
    cmp r0, #0
    beq _L02fb4b38
    ldr r0, [r4]
    ldr r1, [sp, #0x2c]
    ldr r0, [r0, #4]
    ldr r0, [r0, #0x1c]
    cmp r1, r0
    moveq r6, #1
    beq _L02fb4b38
    mov r0, #1
    str r0, [r4, #0x14]
    ldr r1, [r4]
    mov r0, r5
    ldr r1, [r1, #4]
    ldr r1, [r1, #0x1c]
    bl ARM7i_02FB2A08
    mov r10, r0
    ldr r1, [sp, #0x2c]
    mov r0, r5
    bl ARM7i_02FB2A08
    sub r0, r10, r0
    ldr r2, [sp, #0x2c]
    ldr r1, [r5, #0x24]
    str r0, [sp]
    tst r2, r1
    bne _L02fb4a10
    ldr r1, [r4]
    mov r0, r5
    ldr r1, [r1, #4]
    ldr r7, [r4, #0xc]
    bl ARM7i_ReadSplitIndex
    mov r1, r0
    mov r8, r1
    mov r11, sb
    b _L02fb49c8
_L02fb4980:
    cmp r1, #2
    blo _L02fb499c
    ldr r0, [r5, #0x38]
    cmp r1, r0
    addls r11, r11, #1
    cmpls r11, r10
    bls _L02fb49a8
_L02fb499c:
    mov r0, #0x65
    bl ARM7i_Set_02FBE3F0
    b _L02fb4b38
_L02fb49a8:
    ldr r2, [r5, #0x570]
    mov r0, r5
    ldr r2, [r2, #4]
    mov r8, r1
    mov lr, pc
    bx r2
    movs r1, r0
    beq _L02fb4b38
_L02fb49c8:
    cmp r1, r7
    bne _L02fb4980
    str r8, [r4, #0xc]
    cmp r8, #0
    beq _L02fb4a04
    cmp r1, #2
    blo _L02fb49f0
    ldr r0, [r5, #0x38]
    cmp r1, r0
    bls _L02fb49f4
_L02fb49f0:
    b _L02fb499c
_L02fb49f4:
    mov r0, r5
    mov r1, r8
    bl ARM7i_02FB29DC
    b _L02fb4a08
_L02fb4a04:
    mov r0, #0
_L02fb4a08:
    str r0, [r4, #0x10]
    b _L02fb4a44
_L02fb4a10:
    ldr r0, [r5, #0x570]
    ldr r8, [r4, #0xc]
    ldr r2, [r0, #4]
    mov r0, r5
    mov r1, r8
    mov lr, pc
    bx r2
    movs r7, r0
    beq _L02fb4b38
    mov r0, #1
    sub r0, r0, #2
    cmp r7, r0
    moveq r7, sb
_L02fb4a44:
    mov r0, #1
    str r0, [r4, #0x1c]
    ldr r0, [r4]
    ldr r1, [sp, #0x2c]
    ldr r0, [r0, #4]
    str r1, [r0, #0x1c]
    ldr r0, [sp, #0x2c]
    cmp r0, #0
    bne _L02fb4a90
    ldr r0, [r4]
    mov r8, #0
    ldr r1, [r0, #4]
    mov r0, r5
    mov r2, r8
    bl ARM7i_WriteSplitIndex
    str r8, [r4, #0xc]
    str r8, [r4, #0x10]
    str r8, [r4, #8]
    str r8, [r4, #0x1c]
_L02fb4a90:
    ldr r0, [r4]
    mov r6, #1
    mov r1, r6
    mov r2, r6
    bl ARM7i_02FB8F00
    cmp r0, #0
    moveq r6, #0
    cmp r6, #0
    ldrne r0, [sp]
    cmpne r0, #0
    cmpne r7, #0
    beq _L02fb4ae8
    ldr r1, [r5, #0x570]
    ldr r2, [sp]
    ldr r4, [r1, #0x14]
    mov r0, r5
    mov r1, r7
    mov r3, r2
    mov lr, pc
    bx r4
    cmp r0, #0
    moveq r6, #0
_L02fb4ae8:
    cmp r6, #0
    cmpne r8, #0
    beq _L02fb4b14
    ldr r1, [r5, #0x570]
    mov r0, r5
    ldr r2, [r1, #0x20]
    mov r1, r8
    mov lr, pc
    bx r2
    cmp r0, #0
    moveq r6, #0
_L02fb4b14:
    cmp r6, #0
    beq _L02fb4b38
    ldr r1, [r5, #0x570]
    ldr r0, [r5, #0x34]
    ldr r1, [r1, #0x10]
    mov lr, pc
    bx r1
    cmp r0, #0
    moveq r6, #0
_L02fb4b38:
    ldr r0, [r5, #0x34]
    bl ARM7i_Unlock_02FB6B70
    cmp r0, #0
    moveq r0, #0
    beq _L02fb4b60
_L02fb4b4c:
    cmp sb, #0
    beq _L02fb4b5c
    mov r0, sb
    bl ARM7i_Set_02FBE3F0
_L02fb4b5c:
    mov r0, r6
_L02fb4b60:
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    add sp, sp, #0x10
    bx lr
    dcd 0x02fdcd00 /* literal loaded at 0x02fb4858 */
}
#endif

#if ARM7I_FUNCTION == 0x02fb5294
#pragma thumb off
extern void func_037c3bc8(void);
/* rom: 0x02fb5294; 132 bytes; arm. */
asm void ARM7I_02FB5294(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #0x24
    mov r2, #0
    mov r7, r1
    mov sb, #0xa
    strb r2, [sp, #0x20]
    add r6, sp, #0x20
    mov r8, r0
    mov r5, r7
    mov r4, sb
_L02fb52bc:
    mov r0, r8
    mov r1, r4
    bl func_037c3bc8
    add r0, r1, #0x30
    cmp r1, #0xa
    addge r0, r1, #0x57
    and r2, r0, #0xff
    mov r0, r8
    mov r1, sb
    strb r2, [r6, #-1]!
    bl func_037c3bc8
    movs r8, r0
    bne _L02fb52bc
_L02fb52f0:
    ldrb r0, [r6], #1
    mov r1, r7
    strb r0, [r7], #1
    ldrb r0, [r1]
    cmp r0, #0
    bne _L02fb52f0
    mov r0, r5
    add sp, sp, #0x24
    ldmia sp!, {r4, r5, r6, r7, r8, sb, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fb5700
#pragma thumb off
/* rom: 0x02fb5700; 44 bytes; arm. */
asm void ARM7I_02FB5700(void)
{
    ldrb r3, [r0, #3]
    ldrb r2, [r0, #2]
    ldrb r1, [r0, #1]
    ldrb r0, [r0]
    mov r3, r3, lsl #0x18
    mov r2, r2, lsl #0x18
    orr r2, r3, r2, lsr #8
    mov r1, r1, lsl #0x18
    orr r1, r2, r1, lsr #16
    orr r0, r1, r0
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fb5b0c
#pragma thumb off
extern void ARM7I_02FB6440(void);
extern void ARM7I_02FB6758(void);
extern void ARM7i_02FB29DC(void);
extern void ARM7i_02FB68BC(void);
extern void ARM7i_02FB6EBC(void);
extern void ARM7i_02FBE40C(void);
extern void ARM7i_Copy_02FB5394(void);
extern void ARM7i_Invalidate_02FB69E0(void);
extern void ARM7i_Set_02FBE3F0(void);
extern void ARM7i_Unlock_02FB6B28(void);
/* rom: 0x02fb5b0c; 1092 bytes; arm. */
asm void ARM7I_02FB5B0C(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x20
    ldr r3, [pc, #0x428]
    mov r4, r0
    ldr r0, [r3]
    mov r10, r1
    cmp r0, #0
    mov sb, r2
    mvneq r0, #0
    beq _L02fb5f38
    mov r6, #0
    mov r0, r6
    mov r7, r6
    bl ARM7i_Set_02FBE3F0
    cmp sb, #0
    beq _L02fb5f24
    mov r0, r4
    mov r1, r6
    bl ARM7I_02FB6440
    movs r8, r0
    subeq r7, r6, #1
    beq _L02fb5f24
    ldr r3, [r8]
    ldr r2, [r8, #8]
    ldr r1, [r3, #4]
    ldr r4, [r3]
    ldr r1, [r1, #0x1c]
    cmp r2, r1
    bhs _L02fb5f1c
    bl ARM7I_02FB6758
    cmp r0, #0
    subeq r7, r6, #1
    beq _L02fb5f1c
    ldr r1, [r8]
    ldr r2, [r8, #8]
    ldr r1, [r1, #4]
    add r0, r2, sb
    cmp r2, r0
    subhi r0, r6, #1
    subhi sb, r0, r2
    ldr r1, [r1, #0x1c]
    add r0, r2, sb
    cmp r0, r1
    subhs sb, r1, r2
    mov r7, #0
    b _L02fb5f14
_L02fb5bc4:
    ldr r2, [r8, #8]
    ldr r1, [r4, #0x24]
    ldr r0, [r8, #0x10]
    and r1, r2, r1
    add r2, sb, #0xff
    mov r1, r1, lsl #0x10
    mov r11, r1, lsr #0x10
    add r2, r2, #0x100
    mov r1, r2, lsr #9
    ldrb r2, [r4, #0x58]
    add r1, r1, r11, lsr #9
    add r1, r2, r1
    sub r3, r1, #1
    ldr r2, [r4, #0x5c]
    mov r1, #0
    mov r3, r3, lsr r2
    add r0, r0, r11, lsr #9
    str r0, [sp, #0x14]
    str r1, [sp, #0x18]
    add r5, sp, #0x18
    str r5, [sp]
    ldr r5, [r4, #0x570]
    ldr r1, [r8, #0xc]
    ldr r5, [r5, #0x1c]
    add r2, sp, #0x1c
    mov r0, r4
    mov lr, pc
    bx r5
    str r0, [sp, #4]
    cmp r0, #0
    moveq r0, #0
    subeq r7, r0, #1
    beq _L02fb5f1c
    ldr r1, [r8, #8]
    ldr r0, [pc, #0x2f4]
    tst r1, r0
    bne _L02fb5c60
    cmp sb, #0x200
    bhs _L02fb5d70
_L02fb5c60:
    ldr r1, [sp, #0x14]
    mov r0, r8
    bl ARM7i_02FB68BC
    cmp r0, #0
    beq _L02fb5f1c
    ldr r1, [r8, #8]
    ldr r0, [pc, #0x2c8]
    and r0, r1, r0
    mov r0, r0, lsl #0x10
    mov r1, r0, lsr #0x10
    rsb r5, r1, #0x200
    cmp r5, sb
    movhi r5, sb
    cmp r10, #0
    beq _L02fb5cbc
    ldr r2, [r8]
    mov r0, r10
    ldr r3, [r2, #4]
    mov r2, r5
    ldr r3, [r3, #0x2c]
    add r3, r3, #0x1c
    add r1, r3, r1
    bl ARM7i_Copy_02FB5394
_L02fb5cbc:
    ldr r0, [r8]
    ldr r0, [r0, #4]
    ldr r0, [r0, #0x28]
    tst r0, #0x10
    bne _L02fb5cdc
    mov r0, r8
    mov r1, #0
    bl ARM7i_02FB68BC
_L02fb5cdc:
    ldr r0, [r8, #8]
    cmp r10, #0
    add r0, r0, r5
    str r0, [r8, #8]
    ldr r1, [r4, #0x24]
    addne r10, r10, r5
    sub sb, sb, r5
    add r7, r7, r5
    tst r0, r1
    bne _L02fb5f14
    ldr r1, [sp, #4]
    subs r1, r1, #1
    ldrne r1, [r8, #0x10]
    ldrneb r0, [r4, #0x58]
    addne r0, r1, r0
    strne r0, [r8, #0x10]
    ldrne r0, [r8, #0xc]
    addne r0, r0, #1
    strne r0, [r8, #0xc]
    bne _L02fb5f14
    ldr r1, [r8]
    ldr r1, [r1, #4]
    ldr r1, [r1, #0x1c]
    cmp r0, r1
    bhs _L02fb5d5c
    ldr r1, [sp, #0x18]
    cmp r1, #0
    subne r0, r0, r5
    movne r6, #0x65
    strne r0, [r8, #8]
    subne r7, r6, #0x66
    bne _L02fb5f1c
_L02fb5d5c:
    ldr r1, [sp, #0x1c]
    mov r0, r4
    str r1, [r8, #0xc]
    ldr r1, [sp, #0x1c]
    b _L02fb5f0c
_L02fb5d70:
    ldr r1, [r4, #0x5c]
    ldr r0, [sp, #4]
    mov r0, r0, lsl r1
    sub r5, r0, r11, lsr #9
    mov r0, sb, lsr #9
    cmp r5, sb, lsr #9
    movhi r5, r0
    cmp r5, #0
    beq _L02fb5f14
    ldr r0, [r8, #0x10]
    str r5, [sp, #0xc]
    add r0, r0, r11, lsr #9
    str r0, [sp, #8]
    b _L02fb5e78
_L02fb5da8:
    ldr r1, [sp, #0xc]
    ldr r0, [pc, #0x198]
    mov r3, #1
    cmp r1, r0
    strhi r0, [sp, #0x10]
    movls r0, r1
    ldr r1, [r4, #0x4b0]
    movls r0, r0, lsl #0x10
    movls r0, r0, lsr #0x10
    strls r0, [sp, #0x10]
    orr r1, r1, #0x20
    str r1, [r4, #0x4b0]
    ldr r1, [sp, #8]
    ldr r2, [sp, #0x10]
    mov r0, r8
    bl ARM7i_Invalidate_02FB69E0
    cmp r0, #0
    beq _L02fb5e24
    cmp r10, #0
    beq _L02fb5e40
    ldr r3, [sp, #0x10]
    mov r0, #0
    str r0, [sp]
    mov r3, r3, lsl #0x10
    ldr r0, [r4, #0x34]
    ldr r1, [sp, #8]
    mov r2, r10
    mov r3, r3, lsr #0x10
    bl ARM7i_02FB6EBC
    cmp r0, #0
    bne _L02fb5e40
_L02fb5e24:
    ldr r0, [r4, #0x4b0]
    bic r0, r0, #0x20
    str r0, [r4, #0x4b0]
    bl ARM7i_02FBE40C
    cmp r0, #0
    moveq r6, #0xc
    b _L02fb5f1c
_L02fb5e40:
    ldr r0, [r4, #0x4b0]
    cmp r10, #0
    bic r0, r0, #0x20
    str r0, [r4, #0x4b0]
    ldrne r0, [sp, #0x10]
    ldr r1, [sp, #8]
    addne r10, r10, r0, lsl #9
    ldr r0, [sp, #0x10]
    add r0, r1, r0
    str r0, [sp, #8]
    ldr r1, [sp, #0xc]
    ldr r0, [sp, #0x10]
    sub r0, r1, r0
    str r0, [sp, #0xc]
_L02fb5e78:
    ldr r0, [sp, #0xc]
    cmp r0, #0
    bne _L02fb5da8
    ldr r0, [r8, #8]
    add r2, r5, r11, lsr #9
    add r0, r0, r5, lsl #9
    str r0, [r8, #8]
    ldr r1, [r4, #0x5c]
    ldr r0, [sp, #4]
    sub sb, sb, r5, lsl #9
    cmp r0, r2, lsr r1
    add r7, r7, r5, lsl #9
    mov r1, r2, lsr r1
    bne _L02fb5ef8
    ldr r0, [r8]
    ldr r2, [r8, #8]
    ldr r0, [r0, #4]
    ldr r1, [r0, #0x1c]
    cmp r2, r1
    bhs _L02fb5ee4
    ldr r0, [sp, #0x18]
    cmp r0, #0
    subne r0, r2, r5, lsl #9
    movne r6, #0x65
    strne r0, [r8, #8]
    subne r7, r6, #0x66
    bne _L02fb5f1c
_L02fb5ee4:
    cmp r2, r1
    moveq r0, #1
    streq r0, [r8, #0x1c]
    ldr r0, [sp, #0x1c]
    b _L02fb5f00
_L02fb5ef8:
    ldr r0, [r8, #0xc]
    add r0, r0, r1
_L02fb5f00:
    str r0, [r8, #0xc]
    ldr r1, [r8, #0xc]
    mov r0, r4
_L02fb5f0c:
    bl ARM7i_02FB29DC
    str r0, [r8, #0x10]
_L02fb5f14:
    cmp sb, #0
    bne _L02fb5bc4
_L02fb5f1c:
    ldr r0, [r4, #0x34]
    bl ARM7i_Unlock_02FB6B28
_L02fb5f24:
    cmp r6, #0
    beq _L02fb5f34
    mov r0, r6
    bl ARM7i_Set_02FBE3F0
_L02fb5f34:
    mov r0, r7
_L02fb5f38:
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fdcd00 /* literal loaded at 0x02fb5b14 */
    dcd 0x000001ff /* literal loaded at 0x02fb5c4c, 0x02fb5c78 */
    dcd 0x0000ffff /* literal loaded at 0x02fb5dac */
}
#endif

#if ARM7I_FUNCTION == 0x02fb606c
#pragma thumb off
extern void ARM7I_02FBF898(void);
extern void ARM7i_02FB29DC(void);
extern void ARM7i_02FBF820(void);
extern void ARM7i_ReadSplitIndex(void);
extern void ARM7i_Set_02FBE3F0(void);
extern void func_037c70d4(void);
/* rom: 0x02fb606c; 648 bytes; arm. */
asm void ARM7I_02FB606C(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x10
    mov r10, r0
    ldr r4, [r10]
    mov r8, #0
    ldr r0, [r4, #4]
    ldr r4, [r4]
    ldr r0, [r0, #0x1c]
    mov sb, r1
    cmp r0, #0
    moveq r0, r2
    str r2, [sp, #4]
    streq r8, [r0]
    moveq r7, #1
    beq _L02fb62d4
    ldr r1, [r10, #8]
    mov r0, r2
    mov r7, r8
    str r1, [r0]
    cmp r3, #0
    beq _L02fb6124
    cmp r3, #1
    bne _L02fb60dc
    ldr r0, [r10, #8]
    add sb, r0, sb
    cmp sb, r0
    sublo sb, r8, #1
    b _L02fb6124
_L02fb60dc:
    cmp r3, #3
    bne _L02fb60fc
    ldr r0, [r10, #8]
    cmp r0, sb
    subhs sb, r0, sb
    bhs _L02fb6124
_L02fb60f4:
    mov r8, #9
    b _L02fb62d4
_L02fb60fc:
    cmp r3, #2
    bne _L02fb6120
    ldr r0, [r10]
    ldr r0, [r0, #4]
    ldr r0, [r0, #0x1c]
    cmp r0, sb
    subhs sb, r0, sb
    bhs _L02fb6124
    b _L02fb60f4
_L02fb6120:
    b _L02fb60f4
_L02fb6124:
    ldr r0, [r10]
    ldr r0, [r0, #4]
    ldr r2, [r0, #0x1c]
    cmp sb, r2
    movhi r8, #9
    bhi _L02fb62d4
    bne _L02fb616c
    ldr r0, [r4, #0x24]
    mov sb, r2
    mvn r1, r0
    add r0, r2, r0
    and r0, r1, r0
    cmp r0, r2
    mvnlo r0, #0
    cmp r2, r0
    movhs r11, #1
    movlo r11, #0
    b _L02fb6170
_L02fb616c:
    mov r11, #0
_L02fb6170:
    ldr r1, [r4, #0x5c]
    ldr r0, [r10, #0x28]
    add r5, r1, #9
    cmp r0, #0
    beq _L02fb61e8
    add r6, sp, #0xc
    mov r0, r10
    mov r1, sb
    mov r2, r6
    bl ARM7i_02FBF820
    cmp r0, #0
    bne _L02fb62a8
    ldr r0, [r10, #8]
    cmp sb, r0
    bhs _L02fb61e8
    add r0, r10, #0x20
    str r0, [sp]
    ldr r2, [r10, #0x28]
    ldr r3, [r10, #0x24]
    mov r0, r10
    mov r1, sb
    bl ARM7I_02FBF898
    mov r0, r10
    mov r1, sb
    mov r2, r6
    bl ARM7i_02FBF820
    cmp r0, #0
    bne _L02fb62a8
    bl func_037c70d4
    b _L02fb62a8
_L02fb61e8:
    ldr r1, [r10, #8]
    ldr r6, [r10, #0xc]
    cmp sb, r1
    mov r0, sb, lsr r5
    blo _L02fb620c
    cmp r0, r1, lsr r5
    subhs r5, r0, r1, lsr r5
    movlo r5, #0
    b _L02fb6230
_L02fb620c:
    cmp r0, r1, lsr r5
    moveq r5, #0
    beq _L02fb6230
    ldr r1, [r10]
    mov r0, r4
    ldr r1, [r1, #4]
    bl ARM7i_ReadSplitIndex
    mov r5, sb, lsr r5
    mov r6, r0
_L02fb6230:
    str r6, [sp, #0xc]
    mov r7, #0
    b _L02fb62a0
_L02fb623c:
    str r7, [sp, #8]
    add r0, sp, #8
    str r0, [sp]
    ldr r1, [r4, #0x570]
    mov r0, r4
    ldr ip, [r1, #0x1c]
    mov r1, r6
    add r2, sp, #0xc
    mov r3, r5
    mov lr, pc
    bx ip
    cmp r0, #0
    beq _L02fb62d4
    cmp r11, #0
    ldreq r1, [sp, #0xc]
    cmpeq r6, r1
    moveq r8, #0x65
    beq _L02fb62d4
    subs r5, r5, r0
    ldrne r0, [sp, #8]
    cmpne r0, #0
    movne r8, #0x65
    movne r7, #0
    bne _L02fb62d4
    ldr r6, [sp, #0xc]
_L02fb62a0:
    cmp r5, #0
    bne _L02fb623c
_L02fb62a8:
    ldr r1, [sp, #0xc]
    mov r0, r4
    str r1, [r10, #0xc]
    ldr r1, [sp, #0xc]
    bl ARM7i_02FB29DC
    str r0, [r10, #0x10]
    ldr r0, [sp, #4]
    str sb, [r10, #8]
    str r11, [r10, #0x1c]
    str sb, [r0]
    mov r7, #1
_L02fb62d4:
    cmp r8, #0
    beq _L02fb62e4
    mov r0, r8
    bl ARM7i_Set_02FBE3F0
_L02fb62e4:
    mov r0, r7
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fb6440
#pragma thumb off
extern void ARM7i_02FBC81C(void);
extern void ARM7i_Call_02FBC828(void);
extern void ARM7i_Get_02FBE500(void);
extern void ARM7i_Set_02FBE3F0(void);
/* rom: 0x02fb6440; 256 bytes; arm. */
asm void ARM7I_02FB6440(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    ldr r6, [pc, #0xf0]
    movs r7, r0
    mov r5, r1
    bmi _L02fb6528
    bl ARM7i_Get_02FBE500
    cmp r7, r0
    bge _L02fb6528
    ldr r0, [r6]
    mov r1, #0x2c
    ldr r2, [r0, #0xf8]
    ldr r0, [r0, #0x358]
    mla r4, r7, r1, r2
    bl ARM7i_02FBC81C
    ldr r0, [r4, #0x18]
    cmp r0, #0
    bne _L02fb6510
    ldr r1, [r4]
    cmp r1, #0
    bne _L02fb6498
    mov r0, #0xe
    b _L02fb6514
_L02fb6498:
    cmp r5, #0
    beq _L02fb64ac
    ldrh r0, [r4, #4]
    tst r0, r5
    beq _L02fb6508
_L02fb64ac:
    ldr r0, [r6]
    ldr r5, [r1]
    ldr r0, [r0, #0x358]
    bl ARM7i_Call_02FBC828
    ldr r1, [r6]
    ldr r0, [r5, #0x34]
    add r0, r1, r0, lsl #2
    ldr r0, [r0, #0x2e4]
    ldr r0, [r0, #0x4d4]
    bl ARM7i_02FBC81C
    ldr r0, [r4]
    cmp r0, #0
    movne r0, r4
    bne _L02fb6534
    ldr r1, [r6]
    ldr r0, [r5, #0x34]
    add r0, r1, r0, lsl #2
    ldr r0, [r0, #0x2e4]
    ldr r0, [r0, #0x4d4]
    bl ARM7i_Call_02FBC828
    mov r0, #0xe
    bl ARM7i_Set_02FBE3F0
    b _L02fb6530
_L02fb6508:
    mov r0, #1
    b _L02fb6514
_L02fb6510:
    mov r0, #2
_L02fb6514:
    bl ARM7i_Set_02FBE3F0
    ldr r0, [r6]
    ldr r0, [r0, #0x358]
    bl ARM7i_Call_02FBC828
    b _L02fb6530
_L02fb6528:
    mov r0, #2
    bl ARM7i_Set_02FBE3F0
_L02fb6530:
    mov r0, #0
_L02fb6534:
    ldmia sp!, {r3, r4, r5, r6, r7, lr}
    bx lr
    dcd 0x02fdcd00 /* literal loaded at 0x02fb6444 */
}
#endif

#if ARM7I_FUNCTION == 0x02fb6758
#pragma thumb off
extern void ARM7i_02FB29DC(void);
extern void ARM7i_ReadSplitIndex(void);
/* rom: 0x02fb6758; 168 bytes; arm. */
asm void ARM7I_02FB6758(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r4, r0
    ldr r0, [r4, #0xc]
    mov r5, #0
    cmp r0, #0
    bne _L02fb679c
    ldr r1, [r4]
    ldmia r1, {r0, r1}
    bl ARM7i_ReadSplitIndex
    movs r1, r0
    str r1, [r4, #0xc]
    streq r5, [r4, #0x10]
    beq _L02fb679c
    ldr r0, [r4]
    ldr r0, [r0]
    bl ARM7i_02FB29DC
    str r0, [r4, #0x10]
_L02fb679c:
    ldr r0, [r4, #0x1c]
    cmp r0, #0
    ldrne r1, [r4, #0xc]
    cmpne r1, #0
    beq _L02fb67f4
    ldr r0, [r4]
    ldr r0, [r0]
    ldr r2, [r0, #0x570]
    ldr r2, [r2, #4]
    mov lr, pc
    bx r2
    movs r1, r0
    moveq r0, #0
    beq _L02fb67f8
    cmn r1, #1
    beq _L02fb67f4
    ldr r0, [r4]
    str r1, [r4, #0xc]
    ldr r0, [r0]
    bl ARM7i_02FB29DC
    str r0, [r4, #0x10]
    str r5, [r4, #0x1c]
_L02fb67f4:
    mov r0, #1
_L02fb67f8:
    ldmia sp!, {r3, r4, r5, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fb7184
#pragma thumb off
extern void ARM7i_02FB29DC(void);
extern void ARM7i_02FB7830(void);
extern void ARM7i_02FB7E6C(void);
extern void ARM7i_02FB8FEC(void);
extern void ARM7i_02FB9078(void);
extern void ARM7i_02FB91F8(void);
extern void ARM7i_02FBA2EC(void);
extern void ARM7i_02FBA364(void);
extern void ARM7i_02FBC848(void);
extern void ARM7i_02FBD30C(void);
extern void ARM7i_02FBD368(void);
extern void ARM7i_02FBD4EC(void);
extern void ARM7i_02FBD68C(void);
extern void ARM7i_02FBE40C(void);
extern void ARM7i_030435F0(void);
extern void ARM7i_Checksum_02FB74FC(void);
extern void ARM7i_ClearHistory(void);
extern void ARM7i_CountBytePairs(void);
extern void ARM7i_Link_02FB92F4(void);
extern void ARM7i_Load_02FB2810(void);
extern void ARM7i_Resolve_02FB9188(void);
extern void ARM7i_Set_02FBE3F0(void);
extern void ARM7i_Tick_02FB7B6C(void);
extern void ARM7i_UpdateHistory(void);
extern void _s32_div_f(void);
/* rom: 0x02fb7184; 768 bytes; arm. */
asm void ARM7I_02FB7184(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x28
    mov r10, r0
    ldr r0, [sp, #0x50]
    mov sb, r1
    mov r7, r2
    mov r6, r3
    mov r8, #0
    bl ARM7i_CountBytePairs
    add r0, r0, #0xc
    mov r1, #0xd
    bl _s32_div_f
    add r4, sp, #0x14
    ldr r2, [sp, #0x50]
    add r5, sp, #0x1c
    str r0, [sp, #0xc]
    mov r0, r5
    mov r1, r4
    mov r3, sb
    bl ARM7i_02FB7E6C
    cmp r0, #0
    moveq r0, r8
    beq _L02fb7478
    add r0, sp, #0x18
    bl ARM7i_02FBC848
    stmia sp, {r6, r8}
    str r0, [sp, #8]
    ldr r0, [r10, #4]
    mov r1, r5
    mov r2, r4
    mov r3, r7
    bl ARM7i_02FB8FEC
    ldr r0, [sb]
    str r0, [sp, #0x10]
    ldr r1, [sp, #0x10]
    mov r0, sb
    str r1, [r10]
    str r8, [r10, #0x14]
    bl ARM7i_Resolve_02FB9188
    movs r1, r0
    str r1, [r10, #8]
    str r1, [r10, #0xc]
    bne _L02fb7240
    mov r0, #0x64
    bl ARM7i_Set_02FBE3F0
    mov r0, r8
    b _L02fb7478
_L02fb7240:
    ldr r0, [r10]
    str r8, [r10, #0x10]
    bl ARM7i_030435F0
    movs r5, r0
    str r5, [r10, #0x1c]
    moveq r0, r8
    beq _L02fb7478
    ldr r0, [r10, #4]
    ldrb r1, [r0]
    cmp r1, #0xe5
    bne _L02fb7290
    mov r1, #5
    strb r1, [r0]
    ldr r0, [r10, #4]
    bl ARM7i_Checksum_02FB74FC
    ldr r1, [r10, #4]
    mov r2, #0xe5
    mov r4, r0
    strb r2, [r1]
    b _L02fb7298
_L02fb7290:
    bl ARM7i_Checksum_02FB74FC
    mov r4, r0
_L02fb7298:
    ldr r0, [r10, #4]
    mov r11, #0
    add r0, r0, #0x4c
    bl ARM7i_ClearHistory
    ldr r0, [r10, #4]
    strb r4, [r0, #0x60]
    b _L02fb7454
_L02fb72b4:
    ldr r0, [sp, #0xc]
    mov r7, #0
    str r7, [r10, #0x10]
    add r6, r5, #0x1c
    add r4, r0, #1
    b _L02fb73a8
_L02fb72cc:
    ldrb r0, [r6]
    cmp r0, #0
    moveq r11, #1
    cmp r0, #0xe5
    beq _L02fb72e8
    cmp r11, #0
    beq _L02fb7394
_L02fb72e8:
    ldr r1, [r10, #4]
    ldr r0, [r1, #0x4c]
    cmp r0, r4
    beq _L02fb7308
    add r0, r1, #0x4c
    ldr r1, [r10, #0xc]
    mov r2, r7
    bl ARM7i_UpdateHistory
_L02fb7308:
    ldr r1, [r10, #4]
    ldr r0, [r1, #0x4c]
    cmp r0, r4
    bne _L02fb73a0
    add r0, r1, #0x4c
    bl ARM7i_Tick_02FB7B6C
    ldmia r10, {r0, r1}
    ldr r2, [sp, #0x50]
    add r1, r1, #0x4c
    bl ARM7i_02FB7830
    cmp r0, #0
    bne _L02fb7344
    mov r0, r5
    bl ARM7i_02FBD368
    b _L02fb745c
_L02fb7344:
    ldr r1, [r10, #4]
    mov r0, r6
    str r7, [r10, #0x10]
    bl ARM7i_02FB9078
    mov r0, r5
    bl ARM7i_02FBD68C
    cmp r0, #0
    beq _L02fb7388
    ldr r0, [r10, #4]
    ldr r1, [r10]
    ldr r2, [r10, #0xc]
    ldr r3, [r10, #0x10]
    bl ARM7i_Link_02FB92F4
    mov r0, r5
    bl ARM7i_02FBD30C
    mov r0, #1
    b _L02fb7478
_L02fb7388:
    mov r0, r5
    bl ARM7i_02FBD30C
    b _L02fb7474
_L02fb7394:
    ldr r0, [r10, #4]
    add r0, r0, #0x4c
    bl ARM7i_ClearHistory
_L02fb73a0:
    add r7, r7, #1
    add r6, r6, #0x20
_L02fb73a8:
    cmp r7, #0x10
    blt _L02fb72cc
    mov r0, r5
    bl ARM7i_02FBD30C
    mov r0, #0
    bl ARM7i_Set_02FBE3F0
    mov r0, r10
    bl ARM7i_02FB91F8
    cmp r0, #0
    bne _L02fb7440
    bl ARM7i_02FBE40C
    cmp r0, #0
    movne r0, #0
    bne _L02fb7478
    ldr r0, [r10]
    mov r1, sb
    bl ARM7i_02FBA2EC
    movs r8, r0
    moveq r0, #0
    beq _L02fb7478
    ldr r0, [r10]
    mov r1, r8
    bl ARM7i_02FB29DC
    str r0, [r10, #0xc]
    mov r2, #0
    ldr r0, [r10]
    mov r1, r8
    str r2, [r10, #0x10]
    bl ARM7i_Load_02FB2810
    cmp r0, #0
    beq _L02fb745c
    ldr r0, [r10]
    ldr r1, [r10, #0xc]
    bl ARM7i_02FBD4EC
    movs r5, r0
    str r5, [r10, #0x1c]
    beq _L02fb745c
    b _L02fb7454
_L02fb7440:
    ldr r0, [r10]
    ldr r1, [r10, #0xc]
    bl ARM7i_030435F0
    mov r5, r0
    str r5, [r10, #0x1c]
_L02fb7454:
    cmp r5, #0
    bne _L02fb72b4
_L02fb745c:
    cmp r8, #0
    beq _L02fb7474
    ldr r0, [sp, #0x10]
    mov r1, sb
    mov r2, r8
    bl ARM7i_02FBA364
_L02fb7474:
    mov r0, #0
_L02fb7478:
    add sp, sp, #0x28
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fb7564
#pragma thumb off
extern void ARM7i_02FB7540(void);
extern void ARM7i_02FBD30C(void);
extern void ARM7i_02FBD368(void);
extern void ARM7i_02FBD68C(void);
extern void ARM7i_030435F0(void);
/* rom: 0x02fb7564; 332 bytes; arm. */
asm void ARM7I_02FB7564(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r5, r1
    ldr r1, [r5]
    mov r6, r0
    cmp r1, #0
    moveq r0, #1
    beq _L02fb76a8
    ldr r1, [r5, #8]
    bl ARM7i_030435F0
    movs r7, r0
    moveq r0, #0
    beq _L02fb76a8
    ldr r0, [r5, #4]
    ldr r1, [r5]
    add r4, r0, #1
    add r2, r7, #0x1c
    cmp r1, r4
    movle r4, r1
    add r0, r2, r0, lsl #5
    cmp r4, #0
    ble _L02fb75c0
    mov r1, r4
    bl ARM7i_02FB7540
_L02fb75c0:
    mov r0, r7
    bl ARM7i_02FBD68C
    cmp r0, #0
    mov r0, r7
    bne _L02fb75e0
_L02fb75d4:
    bl ARM7i_02FBD368
    mov r0, #0
    b _L02fb76a8
_L02fb75e0:
    bl ARM7i_02FBD30C
    ldr r1, [r5, #0xc]
    cmp r1, #0
    beq _L02fb76a4
    mov r0, r6
    bl ARM7i_030435F0
    movs r8, r0
    moveq r0, #0
    beq _L02fb76a8
    ldr r0, [r5]
    sub r7, r0, r4
    cmp r7, #0x10
    movgt r7, #0x10
    cmp r7, #0
    ble _L02fb7628
    mov r1, r7
    add r0, r8, #0x1fc
    bl ARM7i_02FB7540
_L02fb7628:
    mov r0, r8
    bl ARM7i_02FBD68C
    cmp r0, #0
    mov r0, r8
    bne _L02fb7640
    b _L02fb75d4
_L02fb7640:
    bl ARM7i_02FBD30C
    ldr r1, [r5, #0x10]
    cmp r1, #0
    beq _L02fb76a4
    mov r0, r6
    bl ARM7i_030435F0
    movs r6, r0
    moveq r0, #0
    beq _L02fb76a8
    ldr r1, [r5]
    add r0, r7, r4
    sub r1, r1, r0
    cmp r1, #0x10
    movgt r1, #0x10
    cmp r1, #0
    ble _L02fb7688
    add r0, r6, #0x1fc
    bl ARM7i_02FB7540
_L02fb7688:
    mov r0, r6
    bl ARM7i_02FBD68C
    cmp r0, #0
    mov r0, r6
    bne _L02fb76a0
    b _L02fb75d4
_L02fb76a0:
    bl ARM7i_02FBD30C
_L02fb76a4:
    mov r0, #1
_L02fb76a8:
    ldmia sp!, {r4, r5, r6, r7, r8, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fb8a4c
#pragma thumb off
extern void ARM7I_02FB7184(void);
extern void ARM7i_02FB29DC(void);
extern void ARM7i_02FB8F00(void);
extern void ARM7i_02FB8FEC(void);
extern void ARM7i_02FB9078(void);
extern void ARM7i_02FB954C(void);
extern void ARM7i_02FBA274(void);
extern void ARM7i_02FBA2A4(void);
extern void ARM7i_02FBAE04(void);
extern void ARM7i_02FBD30C(void);
extern void ARM7i_02FBD368(void);
extern void ARM7i_02FBD4EC(void);
extern void ARM7i_02FBD68C(void);
extern void ARM7i_02FBE754(void);
extern void ARM7i_030435F0(void);
extern void ARM7i_Create_02FB9404(void);
extern void ARM7i_Load_02FB2810(void);
extern void ARM7i_Set_02FBE3F0(void);
/* rom: 0x02fb8a4c; 916 bytes; arm. */
asm void ARM7I_02FB8A4C(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x84
    movs sb, r0
    ldrne r0, [sb]
    ldr r7, [sp, #0xa8]
    mov r11, r1
    str r2, [sp, #0xc]
    mov r8, r3
    mov r10, #1
    cmpne r0, #0
    bne _L02fb8a80
    mov r0, #0x67
    b _L02fb8a98
_L02fb8a80:
    mov r0, r11
    mov r1, r2
    bl ARM7i_02FBAE04
    cmp r0, #0
    bne _L02fb8aa0
    mov r0, #0xa
_L02fb8a98:
    bl ARM7i_Set_02FBE3F0
    b _L02fb8dd0
_L02fb8aa0:
    ldr r5, [sb]
    mov r4, r7
    ands r6, r8, #0x10
    beq _L02fb8b00
    cmp r7, #0
    bne _L02fb8b00
    mov r0, r5
    mov r1, sb
    bl ARM7i_02FBA2A4
    movs r4, r0
    moveq r10, #0
    beq _L02fb8b00
    mov r0, r5
    mov r1, r4
    bl ARM7i_Load_02FB2810
    cmp r0, #0
    bne _L02fb8b00
    ldr r1, [r5, #0x570]
    mov r0, r5
    ldr r2, [r1, #8]
    mov r1, r4
    mov lr, pc
    bx r2
    mov r10, #0
_L02fb8b00:
    cmp r10, #0
    moveq r0, #0
    beq _L02fb8dd4
    str r8, [sp, #0x10]
    cmp r6, #0
    movne r0, #0
    strne r0, [sp, #0x10]
    bl ARM7i_Create_02FB9404
    movs r10, r0
    moveq r0, #0
    beq _L02fb8dd4
    ldr r2, [sb]
    mov r1, sb
    str r2, [r10]
    str r11, [sp]
    ldr r2, [sp, #0x10]
    ldr sb, [sp, #0xc]
    mov r3, r4
    str sb, [sp, #4]
    bl ARM7I_02FB7184
    cmp r0, #0
    bne _L02fb8b9c
    cmp r4, #0
    beq _L02fb8b80
    cmp r7, #0
    bne _L02fb8b80
    ldr r1, [r5, #0x570]
    mov r0, r5
    ldr r2, [r1, #8]
    mov r1, r4
    mov lr, pc
    bx r2
_L02fb8b80:
    cmp r10, #0
    beq _L02fb8b98
    ldr r0, [r10, #4]
    bl ARM7i_02FB954C
    mov r0, r10
    bl ARM7i_02FBE754
_L02fb8b98:
    b _L02fb8dd0
_L02fb8b9c:
    cmp r6, #0
    beq _L02fb8d98
    cmp r7, #0
    mov r0, r5
    beq _L02fb8be8
    mov r1, r7
    bl ARM7i_02FB29DC
    mov r1, r0
    mov r0, r5
    bl ARM7i_030435F0
    movs sb, r0
    bne _L02fb8c38
    cmp r10, #0
    beq _L02fb8be4
    ldr r0, [r10, #4]
    bl ARM7i_02FB954C
    mov r0, r10
    bl ARM7i_02FBE754
_L02fb8be4:
    b _L02fb8dd0
_L02fb8be8:
    mov r1, r4
    bl ARM7i_02FB29DC
    mov r1, r0
    mov r0, r5
    bl ARM7i_02FBD4EC
    movs sb, r0
    bne _L02fb8c38
    cmp r10, #0
    beq _L02fb8c1c
    ldr r0, [r10, #4]
    bl ARM7i_02FB954C
    mov r0, r10
    bl ARM7i_02FBE754
_L02fb8c1c:
    ldr r1, [r5, #0x570]
    mov r0, r5
    ldr r2, [r1, #8]
    mov r1, r4
    mov lr, pc
    bx r2
    b _L02fb8dd0
_L02fb8c38:
    mov r11, #0x2e
    strb r11, [sp, #0x18]
    mov r0, #0
    strb r0, [sp, #0x19]
    strb r0, [sp, #0x14]
    ldr r0, [r10, #4]
    add r6, sp, #0x1c
    ldrh r0, [r0, #0x16]
    add r1, sp, #0x18
    strh r0, [sp, #0x1e]
    ldr r0, [r10, #4]
    add r2, sp, #0x14
    ldrh r0, [r0, #0x18]
    mov r3, #0x10
    strh r0, [sp, #0x1c]
    str r4, [sp]
    mov r0, #0
    str r0, [sp, #4]
    add r0, sp, #0x20
    str r6, [sp, #8]
    bl ARM7i_02FB8FEC
    add r0, sb, #0x1c
    add r1, sp, #0x20
    bl ARM7i_02FB9078
    mov r0, r5
    mov r1, r10
    bl ARM7i_02FBA274
    strb r11, [sp, #0x18]
    strb r11, [sp, #0x19]
    mov r11, #0
    strb r11, [sp, #0x1a]
    strb r11, [sp, #0x14]
    str r0, [sp]
    mov r0, r11
    stmib sp, {r0, r6}
    add r1, sp, #0x18
    add r2, sp, #0x14
    mov r3, #0x10
    add r0, sp, #0x20
    bl ARM7i_02FB8FEC
    add r1, sp, #0x20
    add r0, sb, #0x3c
    bl ARM7i_02FB9078
    mov r0, sb
    bl ARM7i_02FBD68C
    cmp r0, #0
    mov r0, sb
    bne _L02fb8d38
    bl ARM7i_02FBD368
    cmp r10, #0
    beq _L02fb8d14
    ldr r0, [r10, #4]
    bl ARM7i_02FB954C
    mov r0, r10
    bl ARM7i_02FBE754
_L02fb8d14:
    cmp r7, #0
    bne _L02fb8d34
    ldr r1, [r5, #0x570]
    mov r0, r5
    ldr r2, [r1, #8]
    mov r1, r4
    mov lr, pc
    bx r2
_L02fb8d34:
    b _L02fb8dd0
_L02fb8d38:
    bl ARM7i_02FBD30C
    ldr r3, [r10, #4]
    mov r0, r10
    mov r1, r11
    mov r2, #1
    strb r8, [r3, #0xb]
    bl ARM7i_02FB8F00
    cmp r0, #0
    bne _L02fb8d98
    cmp r10, #0
    beq _L02fb8d74
    ldr r0, [r10, #4]
    bl ARM7i_02FB954C
    mov r0, r10
    bl ARM7i_02FBE754
_L02fb8d74:
    cmp r7, #0
    bne _L02fb8d94
    ldr r1, [r5, #0x570]
    mov r0, r5
    ldr r2, [r1, #8]
    mov r1, r4
    mov lr, pc
    bx r2
_L02fb8d94:
    b _L02fb8dd0
_L02fb8d98:
    ldr r1, [r5, #0x570]
    ldr r0, [r5, #0x34]
    ldr r1, [r1, #0x10]
    mov lr, pc
    bx r1
    cmp r0, #0
    movne r0, r10
    bne _L02fb8dd4
    cmp r10, #0
    beq _L02fb8dd0
    ldr r0, [r10, #4]
    bl ARM7i_02FB954C
    mov r0, r10
    bl ARM7i_02FBE754
_L02fb8dd0:
    mov r0, #0
_L02fb8dd4:
    add sp, sp, #0x84
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fb8de0
#pragma thumb off
extern void ARM7i_02FB8F00(void);
extern void ARM7i_02FBD908(void);
extern void ARM7i_02FBE40C(void);
extern void ARM7i_Call7564_02FB80BC(void);
extern void ARM7i_Func_02FBE420(void);
extern void ARM7i_ReadSplitIndex(void);
extern void ARM7i_Set_02FBE3F0(void);
extern void ARM7i_WriteSplitIndex(void);
/* rom: 0x02fb8de0; 288 bytes; arm. */
asm void ARM7I_02FB8DE0(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r6, r0
    ldr r1, [r6, #4]
    mov r7, #0
    ldr r0, [r1, #0x24]
    cmp r0, #1
    ble _L02fb8e10
    mov r0, #1
    bl ARM7i_Set_02FBE3F0
_L02fb8e04:
    mov r0, #8
    bl ARM7i_Func_02FBE420
    b _L02fb8ef4
_L02fb8e10:
    ldr r5, [r6]
    mov r0, #0xff
    strb r0, [r1]
    ldr r1, [r6, #4]
    mov r0, r5
    bl ARM7i_ReadSplitIndex
    mov r8, r0
    mov r0, r6
    bl ARM7i_Call7564_02FB80BC
    cmp r0, #0
    beq _L02fb8e04
    ldr r1, [r6, #4]
    mov r0, r5
    mov r2, r7
    bl ARM7i_WriteSplitIndex
    mov r4, #1
    mov r0, r6
    mov r1, r4
    mov r2, r4
    bl ARM7i_02FB8F00
    cmp r0, #0
    beq _L02fb8ef4
    cmp r8, #0
    moveq r0, r4
    beq _L02fb8ef8
    mov r0, r5
    mov r1, r8
    bl ARM7i_02FBD908
    ldr r1, [r5, #0x570]
    mov r0, r5
    ldr ip, [r1, #0x14]
    mov r1, r8
    mov r2, r7
    sub r3, r4, #2
    mov lr, pc
    bx ip
    cmp r0, #0
    bne _L02fb8ed0
    bl ARM7i_02FBE40C
    cmp r0, #0x65
    bne _L02fb8ecc
    ldr r0, [r6]
    ldr r1, [r5, #0x570]
    ldr r0, [r0, #0x34]
    ldr r1, [r1, #0x10]
    mov lr, pc
    bx r1
_L02fb8ecc:
    b _L02fb8ef4
_L02fb8ed0:
    ldr r0, [r6]
    ldr r1, [r5, #0x570]
    ldr r0, [r0, #0x34]
    ldr r1, [r1, #0x10]
    mov lr, pc
    bx r1
    cmp r0, #0
    movne r0, r4
    bne _L02fb8ef8
_L02fb8ef4:
    mov r0, #0
_L02fb8ef8:
    ldmia sp!, {r4, r5, r6, r7, r8, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fb9e28
#pragma thumb off
extern void ARM7i_02FB53AC(void);
extern void ARM7i_02FB6BBC(void);
extern void ARM7i_02FB6F84(void);
extern void ARM7i_02FBD434(void);
extern void ARM7i_FillBytes(void);
extern void ARM7i_Release_02FBD48C(void);
extern void ARM7i_Set_02FBE3F0(void);
extern void ARM7i_WriteLittle16(void);
extern void ARM7i_WriteLittle32(void);
extern void func_037c3bc8(void);
/* rom: 0x02fb9e28; 836 bytes; arm. */
asm void ARM7I_02FB9E28(void)
{
    stmfd sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r8, [pc, #0x32c]
    movs sb, r2
    str r0, [sp, #4]
    mov r10, r1
    beq _L02fb9e44
    bl ARM7i_02FB6BBC
_L02fb9e44:
    mov r6, #0
    bl ARM7i_02FBD434
    str r0, [sp, #8]
    cmp r0, #0
    moveq r0, r6
    beq _L02fba158
    add r4, r0, #0x1c
    mov r0, r4
    mov r1, r6
    mov r2, #0x200
    bl ARM7i_FillBytes
    ldr r0, [sp, #8]
    mov r1, #0xe9
    strb r1, [r0, #0x1c]
    strb r6, [r4, #1]
    mov r1, r10
    strb r6, [r4, #2]
    add r0, r4, #3
    mov r2, #8
    bl ARM7i_02FB53AC
    add r0, r4, #0xb
    mov r1, #0x200
    bl ARM7i_WriteLittle16
    ldrb r1, [r10, #9]
    add r0, r4, #0xe
    strb r1, [r4, #0xd]
    ldrh r1, [r10, #0xa]
    bl ARM7i_WriteLittle16
    ldrh r1, [r10, #0x18]
    add r0, r4, #0x11
    bl ARM7i_WriteLittle16
    ldrh r3, [r10, #0x20]
    ldrh r1, [r10, #0x1c]
    ldrh r0, [r10, #0x1e]
    mul r2, r3, r1
    mul r1, r2, r0
    ldr r0, [r10, #0x14]
    sub r7, r1, r0
    cmp r7, r8
    movhi r1, r6
    movls r0, r7, lsl #0x10
    movls r1, r0, lsr #0x10
    add r0, r4, #0x13
    bl ARM7i_WriteLittle16
    ldrb r1, [r10, #0x1a]
    add r0, r4, #0x18
    strb r1, [r4, #0x15]
    ldrh r1, [r10, #0x1c]
    bl ARM7i_WriteLittle16
    ldrh r1, [r10, #0x1e]
    add r0, r4, #0x1a
    bl ARM7i_WriteLittle16
    ldr r1, [r10, #0x14]
    add r0, r4, #0x1c
    bl ARM7i_WriteLittle32
    ldrb r1, [r10, #0xc]
    add r0, r4, #0x16
    strb r1, [r4, #0x10]
    ldr r1, [r10, #0x10]
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    bl ARM7i_WriteLittle16
    cmp r7, r8
    bls _L02fb9f50
    mov r1, r7
    add r0, r4, #0x20
    b _L02fb9f58
_L02fb9f50:
    add r0, r4, #0x20
    mov r1, #0
_L02fb9f58:
    bl ARM7i_WriteLittle32
    ldrb r1, [r10, #0x22]
    mov r0, #0x29
    strb r1, [r4, #0x24]
    strb r0, [r4, #0x26]
    ldr r1, [r10, #0x24]
    add r0, r4, #0x27
    bl ARM7i_WriteLittle32
    add r0, r4, #0x2b
    add r1, r10, #0x28
    mov r2, #0xb
    bl ARM7i_02FB53AC
    add r0, r4, #0xfe
    ldr r1, [pc, #0x1d0]
    add r0, r0, #0x100
    bl ARM7i_WriteLittle16
    ldr r5, [r10, #0x10]
    ldrb r1, [r10, #0xc]
    ldrh r0, [r10, #0xa]
    mul r2, r1, r5
    sub r1, r7, r2
    sub r0, r1, r0
    ldrh r7, [r10, #0x18]
    ldrb r1, [r10, #9]
    sub r0, r0, r7, lsr #4
    bl func_037c3bc8
    cmp r0, r8
    bls _L02fb9fd4
_L02fb9fc8:
    mov r0, #9
    bl ARM7i_Set_02FBE3F0
    b _L02fba14c
_L02fb9fd4:
    ldr r2, [pc, #0x18c]
    mov r1, r0, lsl #0x10
    mov r8, #3
    cmp r2, r1, lsr #16
    movls r8, #4
    mul r1, r0, r8
    cmp r1, r5, lsl #10
    ble _L02fb9ff8
    b _L02fb9fc8
_L02fb9ff8:
    mov r1, r7, lsr #0x1f
    rsb r0, r1, r7, lsl #28
    adds r0, r1, r0, ror #28
    beq _L02fba00c
    b _L02fb9fc8
_L02fba00c:
    str sb, [sp]
    ldr r1, [r10, #0x14]
    ldr r0, [sp, #4]
    mov r2, r4
    mov r3, #1
    bl ARM7i_02FB6F84
    cmp r0, #0
    beq _L02fba14c
    mov r7, #0
    b _L02fba0d4
_L02fba034:
    mov r0, r4
    mov r1, #0
    mov r2, #0x200
    bl ARM7i_FillBytes
    ldrb r0, [r10, #0x1a]
    cmp r8, #4
    strb r0, [r4]
    mov r0, #0xff
    strb r0, [r4, #1]
    strb r0, [r4, #2]
    streqb r0, [r4, #3]
    ldr r2, [r10, #0x14]
    ldrh r1, [r10, #0xa]
    ldr r0, [r10, #0x10]
    add r1, r2, r1
    mla r11, r7, r0, r1
    mov r5, #0
    b _L02fba0bc
_L02fba07c:
    ldr r0, [sp, #4]
    mov r1, r11
    mov r2, r4
    mov r3, #1
    str sb, [sp]
    bl ARM7i_02FB6F84
    cmp r0, #0
    beq _L02fba14c
    mov r0, r4
    mov r1, #0
    mov r2, #0x200
    add r11, r11, #1
    bl ARM7i_FillBytes
    add r0, r5, #1
    mov r0, r0, lsl #0x10
    mov r5, r0, lsr #0x10
_L02fba0bc:
    ldr r0, [r10, #0x10]
    cmp r5, r0
    blo _L02fba07c
    add r0, r7, #1
    mov r0, r0, lsl #0x10
    mov r7, r0, lsr #0x10
_L02fba0d4:
    ldrb r3, [r10, #0xc]
    cmp r7, r3
    blt _L02fba034
    ldr r2, [r10, #0x14]
    ldrh r1, [r10, #0xa]
    ldr r0, [r10, #0x10]
    add r1, r2, r1
    mla r5, r3, r0, r1
    mov r7, #0
    mov r0, r4
    mov r1, r7
    mov r2, #0x200
    bl ARM7i_FillBytes
    b _L02fba13c
_L02fba10c:
    ldr r0, [sp, #4]
    mov r1, r5
    mov r2, r4
    mov r3, #1
    str sb, [sp]
    bl ARM7i_02FB6F84
    cmp r0, #0
    beq _L02fba14c
    add r0, r7, #1
    mov r0, r0, lsl #0x10
    add r5, r5, #1
    mov r7, r0, lsr #0x10
_L02fba13c:
    ldrh r0, [r10, #0x18]
    cmp r7, r0, lsr #4
    blt _L02fba10c
    mov r6, #1
_L02fba14c:
    ldr r0, [sp, #8]
    bl ARM7i_Release_02FBD48C
    mov r0, r6
_L02fba158:
    ldmia sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x0000ffff /* literal loaded at 0x02fb9e2c */
    dcd 0x0000aa55 /* literal loaded at 0x02fb9f8c */
    dcd 0x00000ff7 /* literal loaded at 0x02fb9fd4 */
}
#endif

#if ARM7I_FUNCTION == 0x02fba3d4
#pragma thumb off
extern void ARM7i_02FB53AC(void);
extern void ARM7i_02FB6BBC(void);
extern void ARM7i_02FB6F84(void);
extern void ARM7i_02FBD434(void);
extern void ARM7i_FillBytes(void);
extern void ARM7i_Release_02FBD48C(void);
extern void ARM7i_Set_02FBE3F0(void);
extern void ARM7i_WriteLittle16(void);
extern void ARM7i_WriteLittle32(void);
extern void func_037c3bc8(void);
/* rom: 0x02fba3d4; 1212 bytes; arm. */
asm void ARM7I_02FBA3D4(void)
{
    stmfd sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    movs r8, r2
    mov r10, r0
    mov sb, r1
    beq _L02fba3ec
    bl ARM7i_02FB6BBC
_L02fba3ec:
    mov r5, #0
    bl ARM7i_02FBD434
    str r0, [sp, #4]
    cmp r0, #0
    moveq r0, r5
    beq _L02fba874
    add r4, r0, #0x1c
    mov r0, r4
    mov r1, r5
    mov r2, #0x200
    bl ARM7i_FillBytes
    mov r6, r5
    b _L02fba450
_L02fba420:
    str r8, [sp]
    ldr r1, [sb, #0x14]
    mov r0, r10
    mov r2, r4
    mov r3, #1
    add r1, r1, r6
    bl ARM7i_02FB6F84
    cmp r0, #0
    beq _L02fba868
    add r0, r6, #1
    mov r0, r0, lsl #0x10
    mov r6, r0, lsr #0x10
_L02fba450:
    ldrh r0, [sb, #0xa]
    cmp r6, r0
    blo _L02fba420
    mov r6, #0
    mov r0, r4
    mov r1, r6
    mov r2, #0x200
    bl ARM7i_FillBytes
    mov r0, #0xe9
    strb r0, [r4]
    strb r6, [r4, #1]
    strb r6, [r4, #2]
    mov r0, #0x80
    strb r0, [r4, #0x40]
    strb r6, [r4, #0x41]
    mov r0, #0x29
    strb r0, [r4, #0x42]
    mov r1, sb
    add r0, r4, #3
    mov r2, #8
    bl ARM7i_02FB53AC
    add r0, r4, #0xb
    mov r1, #0x200
    bl ARM7i_WriteLittle16
    ldrb r1, [sb, #9]
    add r0, r4, #0xe
    strb r1, [r4, #0xd]
    ldrh r1, [sb, #0xa]
    bl ARM7i_WriteLittle16
    ldrh r1, [sb, #0x18]
    add r0, r4, #0x11
    bl ARM7i_WriteLittle16
    ldrh r2, [sb, #0x20]
    ldrh r1, [sb, #0x1c]
    ldrh r0, [sb, #0x1e]
    mul r1, r2, r1
    mul r2, r1, r0
    ldr r1, [sb, #0x14]
    ldr r0, [pc, #0x38c]
    sub r7, r2, r1
    cmp r7, r0
    movls r0, r7, lsl #0x10
    movls r6, r0, lsr #0x10
    mov r1, r6
    add r0, r4, #0x13
    bl ARM7i_WriteLittle16
    ldr r0, [sb, #0x10]
    cmp r0, #0
    bne _L02fba52c
    ldrb r0, [sb, #9]
    mov r1, r0, lsl #7
    add r0, r7, r0, lsl #7
    add r1, r1, #1
    bl func_037c3bc8
    str r0, [sb, #0x10]
_L02fba52c:
    ldrb r1, [sb, #0x1a]
    add r0, r4, #0x18
    strb r1, [r4, #0x15]
    ldrh r1, [sb, #0x1c]
    bl ARM7i_WriteLittle16
    ldrh r1, [sb, #0x1e]
    add r0, r4, #0x1a
    bl ARM7i_WriteLittle16
    ldr r1, [sb, #0x14]
    add r0, r4, #0x1c
    bl ARM7i_WriteLittle32
    ldrb r1, [sb, #0xc]
    add r0, r4, #0x16
    strb r1, [r4, #0x10]
    mov r1, #0
    bl ARM7i_WriteLittle16
    ldr r1, [sb, #0x10]
    add r0, r4, #0x24
    bl ARM7i_WriteLittle32
    add r0, r4, #0x28
    mov r1, #0
    bl ARM7i_WriteLittle32
    add r0, r4, #0x2c
    mov r1, #2
    bl ARM7i_WriteLittle32
    add r0, r4, #0x30
    mov r1, #1
    bl ARM7i_WriteLittle16
    add r0, r4, #0x32
    mov r1, #6
    bl ARM7i_WriteLittle16
    mov r0, #1
    rsb r0, r0, #0x10000
    cmp r7, r0
    bls _L02fba5c0
    mov r1, r7
    b _L02fba5c4
_L02fba5c0:
    mov r1, #0
_L02fba5c4:
    add r0, r4, #0x20
    bl ARM7i_WriteLittle32
    ldr r1, [sb, #0x24]
    add r0, r4, #0x43
    bl ARM7i_WriteLittle32
    add r0, r4, #0x47
    add r1, sb, #0x28
    mov r2, #0xb
    bl ARM7i_02FB53AC
    ldr r1, [pc, #0x290]
    add r0, r4, #0x52
    mov r2, #8
    bl ARM7i_02FB53AC
    add r0, r4, #0xfe
    ldr r1, [pc, #0x280]
    add r0, r0, #0x100
    bl ARM7i_WriteLittle16
    ldr r6, [sb, #0x10]
    ldrb r1, [sb, #0xc]
    ldrh r0, [sb, #0xa]
    mul r2, r1, r6
    sub r1, r7, r2
    sub r0, r1, r0
    ldrh r7, [sb, #0x18]
    ldrb r1, [sb, #9]
    sub r0, r0, r7, lsr #4
    bl func_037c3bc8
    mov r11, r0
    mov r0, r11, lsl #3
    cmp r0, r6, lsl #10
    ble _L02fba64c
_L02fba640:
    mov r0, #9
    bl ARM7i_Set_02FBE3F0
    b _L02fba868
_L02fba64c:
    mov r1, r7, lsr #0x1f
    rsb r0, r1, r7, lsl #28
    adds r0, r1, r0, ror #28
    beq _L02fba660
    b _L02fba640
_L02fba660:
    str r8, [sp]
    ldr r1, [sb, #0x14]
    mov r0, r10
    mov r2, r4
    mov r3, #1
    bl ARM7i_02FB6F84
    cmp r0, #0
    beq _L02fba868
    mov r6, #0
    mov r0, r4
    mov r1, r6
    mov r2, #0x200
    bl ARM7i_FillBytes
    ldr r1, [pc, #0x1ec]
    mov r0, r4
    bl ARM7i_WriteLittle32
    ldr r1, [pc, #0x1e4]
    add r0, r4, #0x1e4
    bl ARM7i_WriteLittle32
    sub r1, r11, #1
    add r0, r4, #0x1e8
    bl ARM7i_WriteLittle32
    add r0, r4, #0x1ec
    mov r1, #3
    bl ARM7i_WriteLittle32
    add r0, r4, #0xfe
    ldr r1, [pc, #0x1b4]
    add r0, r0, #0x100
    bl ARM7i_WriteLittle16
    str r8, [sp]
    ldr r1, [sb, #0x14]
    mov r0, r10
    mov r2, r4
    add r1, r1, #7
    mov r3, #1
    bl ARM7i_02FB6F84
    cmp r0, #0
    beq _L02fba868
    str r8, [sp]
    ldr r1, [sb, #0x14]
    mov r0, r10
    mov r2, r4
    add r1, r1, #1
    mov r3, #1
    bl ARM7i_02FB6F84
    cmp r0, #0
    beq _L02fba868
    b _L02fba7f4
_L02fba720:
    mov r0, r4
    mov r1, #0
    mov r2, #0x200
    bl ARM7i_FillBytes
    ldrb r1, [sb, #0x1a]
    mov r0, #0xff
    strb r1, [r4]
    strb r0, [r4, #1]
    strb r0, [r4, #2]
    mov r7, #0xc
    mov r2, r0
    mov r3, #0xf
    b _L02fba778
_L02fba754:
    mov r1, r7, lsr #0x1f
    rsb r0, r1, r7, lsl #30
    adds r0, r1, r0, ror #30
    sub r0, r7, #1
    mov r0, r0, lsl #0x10
    streqb r3, [r4, r0, lsr #16]
    moveq r7, r0, lsr #0x10
    strneb r2, [r4, r0, lsr #16]
    movne r7, r0, lsr #0x10
_L02fba778:
    cmp r7, #3
    bhi _L02fba754
    ldr r2, [sb, #0x14]
    ldrh r1, [sb, #0xa]
    ldr r0, [sb, #0x10]
    add r1, r2, r1
    mla r11, r6, r0, r1
    mov r7, #0
    b _L02fba7dc
_L02fba79c:
    mov r0, r10
    mov r1, r11
    mov r2, r4
    mov r3, #1
    str r8, [sp]
    bl ARM7i_02FB6F84
    cmp r0, #0
    beq _L02fba868
    mov r0, r4
    mov r1, #0
    mov r2, #0x200
    add r11, r11, #1
    bl ARM7i_FillBytes
    add r0, r7, #1
    mov r0, r0, lsl #0x10
    mov r7, r0, lsr #0x10
_L02fba7dc:
    ldr r0, [sb, #0x10]
    cmp r7, r0
    blo _L02fba79c
    add r0, r6, #1
    mov r0, r0, lsl #0x10
    mov r6, r0, lsr #0x10
_L02fba7f4:
    ldrb r3, [sb, #0xc]
    cmp r6, r3
    blt _L02fba720
    ldr r2, [sb, #0x14]
    ldrh r1, [sb, #0xa]
    ldr r0, [sb, #0x10]
    add r1, r2, r1
    mla r7, r3, r0, r1
    mov r6, #0
    mov r0, r4
    mov r1, r6
    mov r2, #0x200
    bl ARM7i_FillBytes
    b _L02fba858
_L02fba82c:
    mov r0, r10
    mov r2, r4
    mov r3, #1
    add r1, r7, r6
    str r8, [sp]
    bl ARM7i_02FB6F84
    cmp r0, #0
    beq _L02fba868
    add r0, r6, #1
    mov r0, r0, lsl #0x10
    mov r6, r0, lsr #0x10
_L02fba858:
    ldrb r0, [sb, #9]
    cmp r6, r0
    blt _L02fba82c
    mov r5, #1
_L02fba868:
    ldr r0, [sp, #4]
    bl ARM7i_Release_02FBD48C
    mov r0, r5
_L02fba874:
    ldmia sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x0000ffff /* literal loaded at 0x02fba4e8 */
    dcd 0x02fcc044 /* literal loaded at 0x02fba5e8 */
    dcd 0x0000aa55 /* literal loaded at 0x02fba5fc, 0x02fba6c8 */
    dcd 0x41615252 /* literal loaded at 0x02fba694 */
    dcd 0x61417272 /* literal loaded at 0x02fba6a0 */
}
#endif

#if ARM7I_FUNCTION == 0x02fbbbf0
#pragma thumb off
extern void ARM7i_02FBAA3C(void);
extern void ARM7i_02FBC1D0(void);
extern void ARM7i_Set_02FBE3F0(void);
extern void ARM7i_WriteLittle16(void);
extern void ARM7i_WriteLittle32(void);
/* rom: 0x02fbbbf0; 680 bytes; arm. */
asm void ARM7I_02FBBBF0(void)
{
    stmfd sp!, {r2, r3, r4, r5, r6, r7, r8, sb, r10, lr}
    mov r10, r1
    add r6, sp, #0
    mov r4, r0
    mov sb, r2
    cmp r10, #2
    mov r5, #0
    blo _L02fbbc1c
    ldr r1, [r4, #0x38]
    cmp r10, r1
    bls _L02fbbc2c
_L02fbbc1c:
    mov r0, #0x65
    bl ARM7i_Set_02FBE3F0
    mov r0, #0
    b _L02fbbe90
_L02fbbc2c:
    ldr r1, [r4, #0x28]
    mov r7, #1
    str r7, [r4, #0x44]
    cmp r1, #3
    bne _L02fbbe2c
    add r1, r10, r10, lsl #1
    mov r8, r1, lsr #2
    mov r1, r8
    mov r2, r6
    mov r3, r5
    and r10, r10, #3
    bl ARM7i_02FBC1D0
    cmp r0, #0
    moveq r0, r5
    beq _L02fbbe90
    cmp r10, #0
    bne _L02fbbcb4
    ldrb r1, [sp, #1]
    mov r0, sb, lsr #8
    and r2, r1, #0xf0
    and r1, r0, #0xf
    and r0, r2, #0xff
    orr r10, r0, r1
    mov r0, r4
    mov r1, r8
    mov r2, r6
    mov r3, r7
    strb r10, [sp, #1]
    strb sb, [sp]
    bl ARM7i_02FBC1D0
    cmp r0, #0
    bne _L02fbbe8c
_L02fbbcac:
    mov r0, r5
    b _L02fbbe90
_L02fbbcb4:
    cmp r10, #1
    bne _L02fbbd4c
    ldrb r1, [sp, #1]
    mov r0, sb, lsl #4
    and r0, r0, #0xf0
    and r1, r1, #0xf
    and r0, r0, #0xff
    orr r10, r1, r0
    mov r0, r4
    mov r1, r8
    mov r2, r6
    mov r3, r7
    strb r10, [sp, #1]
    bl ARM7i_02FBC1D0
    cmp r0, #0
    moveq r0, r5
    beq _L02fbbe90
    add r0, r8, #1
    mov r0, r0, lsl #0x10
    mov r10, r0, lsr #0x10
    mov r0, r4
    mov r1, r10
    mov r2, r6
    mov r3, r5
    bl ARM7i_02FBC1D0
    cmp r0, #0
    moveq r0, r5
    beq _L02fbbe90
    mov r8, sb, lsr #4
    mov r0, r4
    mov r1, r10
    mov r2, r6
    mov r3, r7
    strb r8, [sp]
    bl ARM7i_02FBC1D0
    cmp r0, #0
    bne _L02fbbe8c
    b _L02fbbcac
_L02fbbd4c:
    cmp r10, #2
    bne _L02fbbde0
    mov r0, r4
    mov r1, r8
    mov r2, r6
    mov r3, r7
    strb sb, [sp, #1]
    bl ARM7i_02FBC1D0
    cmp r0, #0
    moveq r0, r5
    beq _L02fbbe90
    add r0, r8, #1
    mov r0, r0, lsl #0x10
    mov r8, r0, lsr #0x10
    mov r0, r4
    mov r1, r8
    mov r2, r6
    mov r3, r5
    bl ARM7i_02FBC1D0
    cmp r0, #0
    moveq r0, r5
    beq _L02fbbe90
    ldrb r1, [sp]
    mov r0, sb, lsr #8
    and r1, r1, #0xf0
    and r0, r0, #0xf
    and r1, r1, #0xff
    orr sb, r1, r0
    mov r0, r4
    mov r1, r8
    mov r2, r6
    mov r3, r7
    strb sb, [sp]
    bl ARM7i_02FBC1D0
    cmp r0, #0
    bne _L02fbbe8c
    b _L02fbbcac
_L02fbbde0:
    cmp r10, #3
    bne _L02fbbe8c
    ldrb r1, [sp]
    mov r0, sb, lsl #4
    and r0, r0, #0xf0
    mov sb, sb, lsr #4
    and r1, r1, #0xf
    and r0, r0, #0xff
    orr r10, r1, r0
    mov r0, r4
    mov r1, r8
    mov r2, r6
    mov r3, r7
    strb r10, [sp]
    strb sb, [sp, #1]
    bl ARM7i_02FBC1D0
    cmp r0, #0
    bne _L02fbbe8c
    b _L02fbbcac
_L02fbbe2c:
    cmp r1, #8
    bne _L02fbbe5c
    mov r0, r6
    mov r1, sb
    bl ARM7i_WriteLittle32
    mov r0, r4
    mov r1, r10
    mov r2, r6
    bl ARM7i_02FBAA3C
    cmp r0, #0
    bne _L02fbbe8c
    b _L02fbbcac
_L02fbbe5c:
    mov r1, sb, lsl #0x10
    mov r0, r6
    mov r1, r1, lsr #0x10
    bl ARM7i_WriteLittle16
    mov r0, r4
    mov r1, r10
    mov r2, r6
    mov r3, r7
    bl ARM7i_02FBC1D0
    cmp r0, #0
    moveq r0, r5
    beq _L02fbbe90
_L02fbbe8c:
    mov r0, #1
_L02fbbe90:
    ldmia sp!, {r2, r3, r4, r5, r6, r7, r8, sb, r10, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fbcc28
#pragma thumb off
extern void ARM7I_02FB6440(void);
extern void ARM7I_02FB6758(void);
extern void ARM7i_02FB2A08(void);
extern void ARM7i_02FB8F00(void);
extern void ARM7i_02FBD144(void);
extern void ARM7i_02FBE40C(void);
extern void ARM7i_Set_02FBE3F0(void);
extern void ARM7i_Unlock_02FB6B70(void);
extern void ARM7i_WriteSplitIndex(void);
/* rom: 0x02fbcc28; 1308 bytes; arm. */
asm void ARM7I_02FBCC28(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x38
    ldr r4, [pc, #0x508]
    str r1, [sp, #4]
    ldr r5, [r4]
    mov r4, r0
    mvn r0, #0
    ldr r10, [sp, #0x60]
    mov r1, #0
    str r2, [sp, #8]
    str r3, [sp, #0xc]
    cmp r5, #0
    str r0, [sp, #0x2c]
    moveq r0, r1
    beq _L02fbd134
    ldr r0, [sp, #4]
    cmp r0, #0
    moveq r0, r2
    streq r1, [r0]
    moveq r11, #1
    beq _L02fbd130
    mov r11, r1
    mov r0, r11
    bl ARM7i_Set_02FBE3F0
    mov r5, #3
    mov r0, r4
    mov r1, r5
    bl ARM7I_02FB6440
    movs r8, r0
    beq _L02fbd130
    str r11, [sp, #0x34]
    ldr r1, [r8]
    ldr sb, [r1]
    bl ARM7I_02FB6758
    cmp r0, #0
    beq _L02fbd120
    ldr r0, [r8]
    ldr r0, [r0, #4]
    ldr r4, [r0, #0x1c]
    ldr r0, [sp, #4]
    add r7, r4, r0
    cmp r7, #0x80000000
    bhi _L02fbccdc
    cmp r7, r4
    bhs _L02fbcce4
_L02fbccdc:
    mov r0, #0xf
_L02fbcce0:
    b _L02fbcda8
_L02fbcce4:
    ldr r3, [sb, #0x24]
    mvn r2, r3
    add r0, r7, r3
    and r1, r2, r0
    add r0, r4, r3
    cmp r1, r7
    and r6, r2, r0
    sublo r1, r5, #4
    cmp r6, r4
    mvnlo r6, #0
    cmp r10, #4
    bne _L02fbcd34
    cmp r1, r7
    cmpeq r6, r4
    bne _L02fbcd2c
    ldr r0, [sp, #0xc]
    cmp r0, #0
    bne _L02fbcd34
_L02fbcd2c:
    mov r0, #9
    b _L02fbcce0
_L02fbcd34:
    mov r0, sb
    mov r1, r7
    bl ARM7i_02FB2A08
    mov r5, r0
    mov r1, r4
    mov r0, sb
    bl ARM7i_02FB2A08
    subs r4, r5, r0
    beq _L02fbd0d8
    ldr r0, [r8]
    ldr r1, [sb, #0x24]
    ldr r0, [r0]
    ldr r3, [r8, #8]
    ldr r0, [r0, #0x5c]
    mvn r2, r1
    ldr r5, [r8, #0xc]
    and r2, r3, r2
    add r0, r0, #9
    sub r2, r6, r2
    movs r0, r2, lsr r0
    mov r1, r5
    str r0, [sp, #0x18]
    beq _L02fbce20
    cmp r5, #2
    blo _L02fbcda4
    ldr r0, [sb, #0x38]
    cmp r5, r0
    bls _L02fbcdb0
_L02fbcda4:
    mov r0, #0x65
_L02fbcda8:
    bl ARM7i_Set_02FBE3F0
    b _L02fbd120
_L02fbcdb0:
    mov r0, #0
    str r0, [sp, #0x1c]
    b _L02fbcdf4
_L02fbcdbc:
    ldr r0, [sp, #0x1c]
    add r2, r0, #1
    ldr r0, [sp, #0x18]
    str r2, [sp, #0x1c]
    cmp r2, r0
    bhi _L02fbce00
    ldr r2, [sb, #0x570]
    mov r0, sb
    ldr r2, [r2, #4]
    mov r5, r1
    mov lr, pc
    bx r2
    movs r1, r0
    beq _L02fbd120
_L02fbcdf4:
    ldr r0, [sp, #0x2c]
    cmp r1, r0
    bne _L02fbcdbc
_L02fbce00:
    ldr r1, [sp, #0x1c]
    ldr r0, [sp, #0x18]
    cmp r1, r0
    beq _L02fbce14
    b _L02fbcda4
_L02fbce14:
    bl ARM7i_02FBE40C
    cmp r0, #0
    bne _L02fbd120
_L02fbce20:
    mov r0, #0
    str r0, [sp, #0x28]
    str r0, [sp, #0x20]
    cmp r10, #4
    beq _L02fbce48
    ldr r0, [r8]
    ldr r0, [r0, #4]
    ldr r0, [r0, #0x1c]
    cmp r6, r0
    beq _L02fbcf00
_L02fbce48:
    cmp r10, #4
    ldreq r0, [sp, #0xc]
    str r4, [sp, #0x24]
    streq r0, [sp, #0x10]
    addne r0, r5, #1
    strne r0, [sp, #0x10]
    b _L02fbceb8
_L02fbce64:
    ldr r3, [sb, #0x570]
    ldr r1, [sp, #0x10]
    ldr r3, [r3, #0xc]
    mov r0, sb
    add r2, sp, #0x30
    mov lr, pc
    bx r3
    cmp r0, #0
    beq _L02fbcec4
    ldr r0, [sp, #0x30]
    cmp r0, #0
    bne _L02fbcec4
    ldr r0, [sp, #0x20]
    add r0, r0, #1
    str r0, [sp, #0x20]
    ldr r0, [sp, #0x24]
    sub r0, r0, #1
    str r0, [sp, #0x24]
    ldr r0, [sp, #0x10]
    add r0, r0, #1
    str r0, [sp, #0x10]
_L02fbceb8:
    ldr r0, [sp, #0x24]
    cmp r0, #0
    bne _L02fbce64
_L02fbcec4:
    bl ARM7i_02FBE40C
    cmp r0, #0
    bne _L02fbd120
    ldr r0, [sp, #0x24]
    cmp r0, #0
    bne _L02fbcf9c
    mov r0, #0
    cmp r10, #4
    str r0, [sp, #0x20]
    ldreq r0, [sp, #0xc]
    str r4, [sp, #0x28]
    streq r0, [sp, #0x34]
    addne r0, r5, #1
    strne r0, [sp, #0x34]
    b _L02fbcf9c
_L02fbcf00:
    cmp r5, #0
    ldreq r0, [sb, #0x7c]
    str r5, [sp, #0x14]
    b _L02fbcf6c
_L02fbcf10:
    ldr r1, [sp, #0x14]
    mov r0, sb
    add r2, sp, #0x34
    mov r3, r4
    str r10, [sp]
    bl ARM7i_02FBD144
    ldr r1, [sp, #0x2c]
    str r0, [sp, #0x28]
    cmp r0, r1
    moveq r11, #0
    beq _L02fbd120
    cmp r0, r4
    bhs _L02fbcf9c
    ldr r1, [sp, #0x20]
    cmp r1, r0
    strlo r0, [sp, #0x20]
    ldr r0, [sp, #0x14]
    cmp r0, r5
    bne _L02fbcf74
    ldr r0, [sb, #0x7c]
    str r0, [sp, #0x14]
    cmp r5, r0
    moveq r0, #2
_L02fbcf6c:
    streq r0, [sp, #0x14]
    b _L02fbcf90
_L02fbcf74:
    ldr r1, [sb, #0x7c]
    cmp r0, r1
    bne _L02fbcf9c
    cmp r1, #2
    beq _L02fbcf9c
    mov r0, #2
    str r0, [sp, #0x14]
_L02fbcf90:
    ldr r0, [sp, #0x14]
    cmp r0, #0
    bne _L02fbcf10
_L02fbcf9c:
    ldr r0, [sp, #0x28]
    cmp r0, r4
    bhs _L02fbcfe4
    ldr r0, [sb, #0x5c]
    add r1, r0, #9
    ldr r0, [sp, #0x20]
    mov r1, r0, lsl r1
    ldr r0, [sp, #8]
    str r1, [r0]
    ldr r0, [r8]
    ldr r0, [r0, #4]
    ldr r0, [r0, #0x1c]
    cmp r6, r0
    subhi r0, r6, r0
    addhi r1, r1, r0
    ldrhi r0, [sp, #8]
    strhi r1, [r0]
    b _L02fbd120
_L02fbcfe4:
    mov r0, #0
    ldr r6, [sp, #0x34]
    str r0, [sp, #0x30]
    sub r4, r4, #1
    b _L02fbd038
_L02fbcff8:
    ldr r1, [sb, #0x570]
    mov r0, sb
    ldr r3, [r1, #0x24]
    mov r1, r6
    add r2, r6, #1
    mov lr, pc
    bx r3
    cmp r0, #0
    beq _L02fbd120
    ldr r0, [sb, #0x84]
    add r6, r6, #1
    sub r0, r0, #1
    str r0, [sb, #0x84]
    ldr r0, [sp, #0x30]
    add r0, r0, #1
    str r0, [sp, #0x30]
_L02fbd038:
    cmp r0, r4
    blo _L02fbcff8
    ldr r1, [sb, #0x570]
    mov r0, sb
    ldr r2, [r1, #0x20]
    mov r1, r6
    mov lr, pc
    bx r2
    cmp r0, #0
    beq _L02fbd120
    ldr r0, [sb, #0x84]
    cmp r5, #0
    sub r0, r0, #1
    str r0, [sb, #0x84]
    beq _L02fbd09c
    ldr r0, [sb, #0x570]
    ldr r2, [sp, #0x34]
    ldr r3, [r0, #0x24]
    mov r0, sb
    mov r1, r5
    mov lr, pc
    bx r3
    cmp r0, #0
    beq _L02fbd120
    b _L02fbd0bc
_L02fbd09c:
    ldr r1, [r8]
    ldr r2, [sp, #0x34]
    ldmia r1, {r0, r1}
    bl ARM7i_WriteSplitIndex
    mov r0, #0
    str r0, [r8, #0xc]
    str r0, [r8, #0x10]
    str r0, [r8, #8]
_L02fbd0bc:
    ldr r1, [sb, #0x570]
    ldr r0, [sb, #0x34]
    ldr r1, [r1, #0x10]
    mov lr, pc
    bx r1
    cmp r0, #0
    beq _L02fbd120
_L02fbd0d8:
    ldr r1, [sp, #4]
    ldr r0, [sp, #8]
    mov r11, #1
    str r1, [r0]
    ldr r0, [r8]
    mov r1, r11
    ldr r0, [r0, #4]
    mov r2, r11
    str r7, [r0, #0x1c]
    ldr r0, [r8]
    bl ARM7i_02FB8F00
    cmp r0, #0
    moveq r11, #0
    beq _L02fbd120
    mov r0, r8
    bl ARM7I_02FB6758
    cmp r0, #0
    moveq r11, #0
_L02fbd120:
    ldr r0, [sb, #0x34]
    bl ARM7i_Unlock_02FB6B70
    cmp r0, #0
    moveq r11, #0
_L02fbd130:
    mov r0, r11
_L02fbd134:
    add sp, sp, #0x38
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fdcd00 /* literal loaded at 0x02fbcc30 */
}
#endif

#if ARM7I_FUNCTION == 0x02fbda9c
#pragma thumb off
extern void ARM7i_02FBD2D0(void);
extern void ARM7i_02FBE0C8(void);
extern void ARM7i_02FBE134(void);
extern void ARM7i_02FBE40C(void);
extern void ARM7i_Func_02FBE420(void);
extern void ARM7i_Set_02FBE3F0(void);
/* rom: 0x02fbda9c; 320 bytes; arm. */
asm void ARM7I_02FBDA9C(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r5, r0
    add r6, r5, #0x128
    add r0, r6, #0x400
    mov r7, #1
    mov r4, #0
    bl ARM7i_02FBE0C8
    ldr r0, [r6, #0x414]
    cmp r0, #0
    moveq r0, r7
    beq _L02fbdbd4
    add r0, r6, #0x400
    bl ARM7i_02FBE134
    ldr r8, [r6, #0x414]
    b _L02fbdb18
_L02fbdad8:
    mov r0, r5
    mov r1, r8
    mov r2, r4
    bl ARM7i_02FBD2D0
    cmp r0, #0
    bne _L02fbdb14
    bl ARM7i_02FBE40C
    cmp r0, #0
    bne _L02fbdb04
_L02fbdafc:
    mov r0, #0x49
    bl ARM7i_Set_02FBE3F0
_L02fbdb04:
    mov r0, r4
    bl ARM7i_Func_02FBE420
    mov r0, r4
    b _L02fbdbd4
_L02fbdb14:
    ldr r8, [r8]
_L02fbdb18:
    cmp r8, #0
    bne _L02fbdad8
    ldrb r0, [r5, #0x62]
    cmp r0, #2
    blo _L02fbdb68
    ldr r8, [r6, #0x414]
    b _L02fbdb60
_L02fbdb34:
    mov r0, r5
    mov r1, r8
    mov r2, r7
    bl ARM7i_02FBD2D0
    cmp r0, #0
    bne _L02fbdb5c
    bl ARM7i_02FBE40C
    cmp r0, #0
    bne _L02fbdb04
    b _L02fbdafc
_L02fbdb5c:
    ldr r8, [r8]
_L02fbdb60:
    cmp r8, #0
    bne _L02fbdb34
_L02fbdb68:
    ldr r7, [r6, #0x414]
    mov r1, #0
    mov ip, #3
    b _L02fbdba8
_L02fbdb78:
    str ip, [r7, #0xc]
    ldr r5, [r7, #0x10]
    ldr r0, [r6, #0x430]
    ldr r3, [r6, #0x434]
    and r2, r5, r0
    ldr r1, [r3, r2, lsl #2]
    bic r0, r1, #0xf0000000
    cmp r0, r5
    biceq r0, r1, #0xc0000000
    streq r0, [r3, r2, lsl #2]
    mov r1, r7
    ldr r7, [r7]
_L02fbdba8:
    cmp r7, #0
    bne _L02fbdb78
    ldr r0, [r6, #0x410]
    cmp r0, #0
    strne r1, [r0, #4]
    ldr r0, [r6, #0x410]
    str r0, [r1]
    ldr r1, [r6, #0x414]
    mov r0, #1
    str r1, [r6, #0x410]
    str r4, [r6, #0x414]
_L02fbdbd4:
    ldmia sp!, {r4, r5, r6, r7, r8, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fbdbdc
#pragma thumb off
extern void ARM7i_02FB6EBC(void);
extern void ARM7i_02FBD2D0(void);
extern void ARM7i_02FBE038(void);
extern void ARM7i_02FBE0C8(void);
extern void ARM7i_02FBE40C(void);
extern void ARM7i_Requeue_02FBE06C(void);
extern void ARM7i_Set_02FBE3F0(void);
/* rom: 0x02fbdbdc; 840 bytes; arm. */
asm void ARM7I_02FBDBDC(void)
{
    stmfd sp!, {r2, r3, r4, r5, r6, r7, r8, sb, r10, lr}
    mov r8, r0
    add sb, r8, #0x128
    ldr r3, [sb, #0x430]
    mov r7, r1
    ldr r0, [sb, #0x434]
    and r4, r7, r3
    ldr r3, [r0, r4, lsl #2]
    mov r6, r2
    bic r1, r3, #0xf0000000
    cmp r1, r7
    mov r10, #0
    bne _L02fbdc38
    ldr r1, [sb, #0x400]
    cmp r6, #0
    add r1, r1, #1
    str r1, [sb, #0x400]
    ldrne r1, [r0, r4, lsl #2]
    orrne r1, r1, r6
    strne r1, [r0, r4, lsl #2]
    ldr r0, [sb, #0x438]
    ldr r0, [r0, r4, lsl #2]
    b _L02fbdf1c
_L02fbdc38:
    and r0, r3, #0xc0000000
    cmp r0, #0x80000000
    bne _L02fbdc64
    add r0, sb, #0x400
    bl ARM7i_02FBE038
    movs r1, r0
    beq _L02fbdc5c
    add r0, sb, #0x400
    bl ARM7i_Requeue_02FBE06C
_L02fbdc5c:
    ldr r0, [sb, #0x434]
    str r10, [r0, r4, lsl #2]
_L02fbdc64:
    mov r1, r7
    add r0, sb, #0x400
    bl ARM7i_02FBE038
    cmp r0, #0
    beq _L02fbdca4
    ldr r1, [sb, #0x404]
    add r1, r1, #1
    str r1, [sb, #0x404]
    ldr r1, [r0, #0xc]
    add r0, r0, #0x14
    cmp r1, #2
    orreq r7, r7, #0x40000000
    cmp r6, #0
    ldr r1, [sb, #0x434]
    orrne r7, r7, r6
    b _L02fbdef4
_L02fbdca4:
    ldr r0, [sb, #0x418]
    cmp r0, #0
    bne _L02fbde50
    add r0, sb, #0x400
    bl ARM7i_02FBE0C8
    ldr r5, [sb, #0x410]
    cmp r5, #0
    bne _L02fbdd90
    ldr r5, [sb, #0x414]
    b _L02fbdcd0
_L02fbdccc:
    mov r5, r0
_L02fbdcd0:
    cmp r5, #0
    beq _L02fbdce4
    ldr r0, [r5]
    cmp r0, #0
    bne _L02fbdccc
_L02fbdce4:
    cmp r5, #0
    beq _L02fbdddc
    ldr r1, [sb, #0x40c]
    mov r0, r8
    add r3, r1, #1
    mov r1, r5
    mov r2, #0
    str r3, [sb, #0x40c]
    bl ARM7i_02FBD2D0
    cmp r0, #0
    bne _L02fbdd28
_L02fbdd10:
    bl ARM7i_02FBE40C
    cmp r0, #0
    bne _L02fbdd24
    mov r0, #0x49
    bl ARM7i_Set_02FBE3F0
_L02fbdd24:
    b _L02fbdf18
_L02fbdd28:
    ldrb r0, [r8, #0x62]
    cmp r0, #2
    blo _L02fbdd4c
    mov r0, r8
    mov r1, r5
    mov r2, #1
    bl ARM7i_02FBD2D0
    cmp r0, #0
    beq _L02fbdd10
_L02fbdd4c:
    ldr r1, [r5]
    cmp r1, #0
    ldrne r0, [r5, #4]
    strne r0, [r1, #4]
    ldr r1, [r5, #4]
    cmp r1, #0
    ldrne r0, [r5]
    strne r0, [r1]
    ldr r0, [sb, #0x414]
    cmp r5, r0
    ldreq r0, [r5]
    streq r0, [sb, #0x414]
    ldr r0, [sb, #0x40c]
    add r0, r0, #1
    str r0, [sb, #0x40c]
    b _L02fbdddc
_L02fbdd8c:
    mov r5, r0
_L02fbdd90:
    cmp r5, #0
    beq _L02fbdda4
    ldr r0, [r5]
    cmp r0, #0
    bne _L02fbdd8c
_L02fbdda4:
    cmp r5, #0
    beq _L02fbdddc
    ldr r1, [r5]
    cmp r1, #0
    ldrne r0, [r5, #4]
    strne r0, [r1, #4]
    ldr r1, [r5, #4]
    cmp r1, #0
    ldrne r0, [r5]
    strne r0, [r1]
    ldr r0, [sb, #0x410]
    cmp r5, r0
    ldreq r0, [r5]
    streq r0, [sb, #0x410]
_L02fbdddc:
    cmp r5, #0
    beq _L02fbde5c
    ldr r3, [r5, #0x10]
    ldr r0, [sb, #0x430]
    ldr r2, [sb, #0x434]
    and r0, r3, r0
    ldr r1, [r2, r0, lsl #2]
    bic r1, r1, #0xf0000000
    cmp r1, r3
    streq r10, [r2, r0, lsl #2]
    ldr r2, [sb, #0x43c]
    ldr r1, [r2, r0, lsl #2]
    cmp r5, r1
    bne _L02fbde38
    ldr r1, [r5, #8]
    str r1, [r2, r0, lsl #2]
    b _L02fbde40
_L02fbde20:
    ldr r0, [r1, #8]
    cmp r0, r5
    ldreq r0, [r5, #8]
    streq r0, [r1, #8]
    beq _L02fbde40
    mov r1, r0
_L02fbde38:
    cmp r1, #0
    bne _L02fbde20
_L02fbde40:
    ldr r0, [sb, #0x418]
    str r0, [r5]
    str r5, [sb, #0x418]
    b _L02fbde5c
_L02fbde50:
    ldr r0, [sb, #0x408]
    add r0, r0, #1
    str r0, [sb, #0x408]
_L02fbde5c:
    ldr r5, [sb, #0x418]
    cmp r5, #0
    bne _L02fbde74
    mov r0, #0x70
    bl ARM7i_Set_02FBE3F0
    b _L02fbdf18
_L02fbde74:
    str r10, [sp]
    ldr r0, [r8, #0x34]
    mov r1, r7
    add r2, r5, #0x14
    mov r3, #1
    bl ARM7i_02FB6EBC
    cmp r0, #0
    beq _L02fbdf04
    ldr r1, [sb, #0x408]
    mov r0, #3
    add r1, r1, #1
    str r1, [sb, #0x408]
    ldr r1, [r5]
    str r1, [sb, #0x418]
    str r0, [r5, #0xc]
    str r7, [r5, #0x10]
    ldr r0, [sb, #0x410]
    cmp r0, #0
    strne r5, [r0, #4]
    str r10, [r5, #4]
    ldr r0, [sb, #0x410]
    cmp r6, #0
    str r0, [r5]
    ldr r0, [sb, #0x43c]
    str r5, [sb, #0x410]
    ldr r0, [r0, r4, lsl #2]
    orrne r7, r7, r6
    str r0, [r5, #8]
    ldr r0, [sb, #0x43c]
    str r5, [r0, r4, lsl #2]
    ldr r1, [sb, #0x434]
    add r0, r5, #0x14
_L02fbdef4:
    str r7, [r1, r4, lsl #2]
    ldr r1, [sb, #0x438]
    str r0, [r1, r4, lsl #2]
    b _L02fbdf1c
_L02fbdf04:
    bl ARM7i_02FBE40C
    cmp r0, #0
    bne _L02fbdf18
    mov r0, #0x47
    bl ARM7i_Set_02FBE3F0
_L02fbdf18:
    mov r0, #0
_L02fbdf1c:
    ldmia sp!, {r2, r3, r4, r5, r6, r7, r8, sb, r10, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fbf898
#pragma thumb off
extern void ARM7i_ReadSplitIndex(void);
extern void ARM7i_Set_02FBE3F0(void);
extern void func_037c3bc8(void);
/* rom: 0x02fbf898; 596 bytes; arm. */
asm void ARM7I_02FBF898(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x2c
    mov r4, #0
    mov r10, r0
    mov r8, r2
    mov r0, r4
    ldr r7, [sp, #0x50]
    str r4, [sp, #0x20]
    mov sb, r1
    str r3, [sp, #4]
    mov r5, r4
    bl ARM7i_Set_02FBE3F0
    cmp r8, #0
    beq _L02fbf8d8
    tst r8, #3
    beq _L02fbf8e8
_L02fbf8d8:
    mov r0, #9
    bl ARM7i_Set_02FBE3F0
    mov r0, #0
    b _L02fbfae0
_L02fbf8e8:
    cmp r10, #0
    bne _L02fbf900
    mov r0, #9
    bl ARM7i_Set_02FBE3F0
    mov r0, r4
    b _L02fbfae0
_L02fbf900:
    ldr r0, [r10]
    mov r1, #1
    ldr r4, [r0]
    ldr r0, [r0, #4]
    ldr r2, [r4, #0x5c]
    ldr r6, [r0, #0x1c]
    str r0, [sp, #0xc]
    add r0, r2, #9
    str r0, [sp, #0x18]
    mov r0, r1, lsl r0
    cmp r6, #0
    str r0, [sp, #0x1c]
    beq _L02fbfadc
    ldr r1, [sp, #0x1c]
    mov r0, sb
    bl func_037c3bc8
    cmp r1, #0
    cmpeq sb, r6
    ldreq r0, [sp, #0x18]
    str r1, [sp, #8]
    moveq r6, sb, lsr r0
    ldrne r0, [sp, #0x18]
    moveq r11, r6
    movne r6, sb, lsr r0
    ldr r1, [sp, #0xc]
    mov r0, r4
    addne r11, r6, #1
    bl ARM7i_ReadSplitIndex
    ldr r1, [sp, #8]
    str r0, [sp, #0x24]
    str r0, [sp, #0x14]
    mov r0, #0
    cmp r1, #0
    str r0, [sp, #0x10]
    ldreq r0, [r10]
    ldreq r0, [r0, #4]
    ldreq r0, [r0, #0x1c]
    cmpeq sb, r0
    ldr r0, [r4, #0x28]
    subeq r6, r6, #1
    cmp r0, #8
    ldreq r0, [sp, #4]
    moveq r0, r0, lsr #2
    ldrne r0, [sp, #4]
    movne r0, r0, lsr #1
    cmp r0, #0
    bne _L02fbf9c0
    b _L02fbf8d8
_L02fbf9c0:
    cmp r6, r0
    addhs r1, r6, #1
    subhs r0, r1, r0
    strhs r0, [r7]
    bhs _L02fbfa08
    mov r1, #0
    str r1, [r7]
    ldr r1, [r10]
    ldr r1, [r1, #4]
    ldr r2, [r1, #0x1c]
    ldr r1, [sp, #0x1c]
    add r1, r2, r1
    sub r2, r1, #1
    ldr r1, [sp, #0x18]
    cmp r0, r2, lsr r1
    mov r1, r2, lsr r1
    movhs r0, r1
    mov r11, r0
_L02fbfa08:
    add sb, sp, #0x28
    add r6, sp, #0x24
    b _L02fbfacc
_L02fbfa14:
    mov r0, #0
    str r0, [sp, #0x28]
    str sb, [sp]
    ldr r1, [r4, #0x570]
    mov r0, r4
    ldr r10, [r1, #0x1c]
    ldr r1, [sp, #0x14]
    mov r2, r6
    mov r3, r11
    mov lr, pc
    bx r10
    cmp r0, #0
    bne _L02fbfa54
_L02fbfa48:
    mov r0, #0x65
    bl ARM7i_Set_02FBE3F0
    b _L02fbfadc
_L02fbfa54:
    mov r1, #0
    b _L02fbfaa8
_L02fbfa5c:
    ldr r3, [r7]
    ldr r2, [sp, #0x10]
    cmp r2, r3
    blo _L02fbfa98
    ldr r2, [r4, #0x28]
    cmp r2, #8
    ldreq r2, [sp, #0x14]
    addeq r2, r2, r1
    streq r2, [r8, r5, lsl #2]
    ldrne r2, [sp, #0x14]
    addeq r5, r5, #1
    movne r3, r5, lsl #1
    addne r2, r2, r1
    strneh r2, [r8, r3]
    addne r5, r5, #1
_L02fbfa98:
    ldr r2, [sp, #0x10]
    add r1, r1, #1
    add r2, r2, #1
    str r2, [sp, #0x10]
_L02fbfaa8:
    cmp r1, r0
    blo _L02fbfa5c
    subs r11, r11, r0
    ldrne r0, [sp, #0x28]
    cmpne r0, #0
    beq _L02fbfac4
    b _L02fbfa48
_L02fbfac4:
    ldr r0, [sp, #0x24]
    str r0, [sp, #0x14]
_L02fbfacc:
    cmp r11, #0
    bne _L02fbfa14
    mov r0, #1
    str r0, [sp, #0x20]
_L02fbfadc:
    ldr r0, [sp, #0x20]
_L02fbfae0:
    add sp, sp, #0x2c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fc1688
#pragma thumb off
extern void ARM7I_02FC1CF4(void);
extern void ARM7I_02FC452C(void);
extern void ARM7i_02FC21E0(void);
extern void ARM7i_02FC2F28(void);
extern void ARM7i_02FC3CA4(void);
extern void ARM7i_02FC3D0C(void);
extern void ARM7i_02FC3D68(void);
extern void ARM7i_02FC3E6C(void);
extern void ARM7i_02FC3FD4(void);
extern void ARM7i_02FC4088(void);
extern void ARM7i_02FC4188(void);
extern void ARM7i_02FC4218(void);
extern void ARM7i_02FC431C(void);
extern void ARM7i_02FC44B4(void);
extern void ARM7i_02FC4634(void);
extern void ARM7i_02FC4680(void);
extern void ARM7i_02FC47CC(void);
extern void ARM7i_03043BB4(void);
extern void ARM7i_Call67BC_02FC2258(void);
extern void ARM7i_Call_02FC464C(void);
extern void ARM7i_Clear4824Bit8_02FC4664(void);
extern void ARM7i_ClearBits34_02FC4B1C(void);
extern void ARM7i_DisableIme_02FC1268(void);
extern void ARM7i_Reset_02FC443C(void);
extern void ARM7i_SetBits34_02FC4AEC(void);
extern void ARM7i_Set_02FC4154(void);
extern void ARM7i_Start_02FC3BB8(void);
extern void ARM7i_Start_02FC3F3C(void);
extern void func_037c513c(void);
extern void func_037c5540(void);
extern void func_037c55cc(void);
extern void func_037c56fc(void);
/* rom: 0x02fc1688; 1644 bytes; arm. */
asm void ARM7I_02FC1688(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x10
    mov r0, #0
    ldr r6, [pc, #0x608]
    ldr r11, [pc, #0x608]
    ldr r4, [pc, #0x608]
    ldr r5, [pc, #0x608]
    mov sb, r0
    mov r8, #1
    mov r7, r0
    b _L02fc1c90
_L02fc16b4:
    ldr r0, [pc, #0x5f8]
    str r8, [r6, #0x2c]
    strh r7, [r0]
    ldr r0, [r5, #8]
    ldr r2, [pc, #0x5ec]
    str r7, [r0, #0x38]
    ldr r1, [r5, #8]
    ldr r3, [pc, #0x5e4]
    strh r7, [r1, #0x2e]
    ldr r10, [r5, #8]
    sub r0, r2, #0xdc
    strh r7, [r10, #0x30]
    ldr r10, [r5, #8]
    mov r1, #0x120
    strh r7, [r10, #0x32]
    str r7, [r6, #0xc]
    ldrh r10, [r2]
    and r3, r10, r3
    strh r3, [r2]
    strh r7, [r2, #-0x28]
    bl ARM7i_03043BB4
    bl ARM7i_Call_02FC464C
    mov r0, r8
    bl func_037c513c
    bl ARM7i_Clear4824Bit8_02FC4664
    bl ARM7i_02FC4634
    bl ARM7i_Call_02FC464C
    bl ARM7i_DisableIme_02FC1268
    mov r10, r0
    ldr r0, [r6, #0x10]
    cmp r0, #0
    bne _L02fc174c
    ldr r1, [r5, #8]
    ldr r0, [pc, #0x580]
    str r7, [r1, #0x34]
    mov r1, r7
    mov r2, r7
    bl func_037c56fc
_L02fc174c:
    ldrh r0, [r11]
    ldr r0, [pc, #0x56c]
    strh r10, [r11]
    bl ARM7i_02FC21E0
    ldr r10, [pc, #0x564]
    mov r1, r7
    mov r0, r10
    bl ARM7i_03043BB4
    add r0, r10, #2
    mov r1, r7
    bl ARM7i_03043BB4
    mov r0, r7
    bl ARM7i_Start_02FC3BB8
    ldr r1, [r5, #8]
    ldr r0, [r1, #0x34]
    cmp r0, #0
    ldrne r0, [r1, #0x34]
    bne _L02fc1c7c
    mov r0, #1
    bl func_037c513c
    bl ARM7i_Start_02FC3F3C
    ldr r0, [pc, #0x50c]
    ldr r10, [pc, #0x520]
    ldrsh r0, [r0]
    cmp r0, #0
    ldreq r0, [r5, #8]
    streq r7, [r0, #0x34]
    b _L02fc1838
_L02fc17bc:
    strh r7, [r1, #0x2c]
    ldr r0, [r5, #8]
    ldrsh r0, [r0, #0x2e]
    cmp r0, #0
    bne _L02fc1818
    bl ARM7i_02FC3CA4
    cmp r0, #0
    bne _L02fc17f8
    ldr r0, [r5, #8]
    strh r7, [r0, #0x2e]
    bl ARM7i_02FC3D68
    cmp r0, #0
    ldreq r0, [r5, #8]
    streqh r8, [r0, #0x32]
    b _L02fc1848
_L02fc17f8:
    ldr r1, [r5, #8]
    ldr r0, [r1, #0x34]
    cmp r0, #8
    cmpeq r1, r10
    bne _L02fc1848
    strh r8, [r1, #0x2e]
    ldr r0, [r5, #8]
    str r7, [r0, #0x34]
_L02fc1818:
    ldr r1, [r5, #8]
    ldrsh r0, [r1, #0x2e]
    cmp r0, #0
    beq _L02fc1838
    strh r8, [r1, #0x2c]
    bl ARM7i_02FC3E6C
    cmp r0, #0
    beq _L02fc1848
_L02fc1838:
    ldr r1, [r5, #8]
    ldr r0, [r1, #0x34]
    tst r0, #0x100
    beq _L02fc17bc
_L02fc1848:
    bl ARM7i_Call67BC_02FC2258
    ldr r1, [r5, #8]
    ldr r0, [r1, #0x34]
    cmp r0, #0
    beq _L02fc1884
    ldr r0, [r1, #0x34]
    tst r0, #0x100
    beq _L02fc1878
    mov r0, #0x100
    bl ARM7i_ClearBits34_02FC4B1C
    mov r0, #0x2000
    bl ARM7i_SetBits34_02FC4AEC
_L02fc1878:
    ldr r0, [r5, #8]
    strh r7, [r0, #0x2e]
    b _L02fc1bfc
_L02fc1884:
    mov r0, #0x320
    bl ARM7i_02FC21E0
    mov r0, #1
    bl ARM7i_02FC4218
    ldr r0, [r5, #8]
    ldr r0, [r0, #0x34]
    cmp r0, #0
    bne _L02fc1bfc
_L02fc18a4:
    bl ARM7i_02FC3FD4
    ldr r1, [r5, #8]
    ldr r0, [r1, #0x34]
    cmp r0, #0
    bne _L02fc1bfc
    ldrh r0, [r1, #0x2c]
    cmp r0, #0
    beq _L02fc18a4
    bl ARM7i_02FC431C
    ldr r0, [r5, #8]
    ldr r0, [r0, #0x34]
    cmp r0, #0
    bne _L02fc1bfc
    ldr r0, [pc, #0x3f0]
    ldrh r0, [r0]
    bl ARM7I_02FC452C
    ldr r0, [r5, #8]
    ldr r0, [r0, #0x34]
    cmp r0, #0
    bne _L02fc1bfc
    bl ARM7i_02FC4088
    ldr r0, [r5, #8]
    ldr r0, [r0, #0x34]
    cmp r0, #0
    bne _L02fc1bfc
    ldr r1, [pc, #0x3c4]
    mov r0, #0x200
    str r7, [r4]
    str r0, [r1]
    bl ARM7i_02FC4188
    ldr r1, [r5, #8]
    ldr r0, [r1, #0x34]
    cmp r0, #0
    bne _L02fc1bfc
    ldrsh r0, [r1, #0x32]
    cmp r0, #0
    beq _L02fc194c
    bl ARM7i_02FC3CA4
    cmp r0, #0
    bne _L02fc1bfc
    mov r0, r7
    bl ARM7i_02FC3D0C
_L02fc194c:
    mov r0, r7
    bl ARM7i_02FC4680
    ldr r1, [r5, #8]
    ldr r0, [r1, #0x34]
    cmp r0, #0
    bne _L02fc1bfc
    ldrsh r0, [r1, #0x32]
    cmp r0, #0
    beq _L02fc1a78
    bl ARM7i_Call67BC_02FC2258
    bl ARM7i_DisableIme_02FC1268
    str r0, [sp]
    ldr r1, [pc, #0x354]
    ldr r0, [pc, #0x354]
    str r1, [r0]
    ldr r1, [r5, #8]
    mov r0, #8
    str r7, [r1, #0x34]
    ldr r1, [pc, #0x338]
    ldr r10, [r1]
    str r0, [r1]
    bl ARM7i_Set_02FC4154
    ldr r0, [pc, #0x334]
    str r8, [r4]
    str r8, [r0]
    ldr r0, [r5, #8]
    add r1, r0, #0x24
    ldr r0, [pc, #0x324]
    str r1, [r0]
    ldrh r0, [r11]
    ldr r0, [sp]
    strh r0, [r11]
    bl ARM7i_Call_02FC464C
    mov r0, #0x190
    bl ARM7i_02FC21E0
    bl ARM7i_02FC3CA4
    cmp r0, #0
    bne _L02fc1a2c
    str r7, [r6, #0x2c]
    ldr r0, [r5, #8]
    str r7, [r0, #0x34]
    str r8, [r6, #4]
    bl ARM7i_Reset_02FC443C
    ldr r0, [pc, #0x2c0]
    mov r2, r8
    mov r1, r7
    bl func_037c55cc
    str r7, [r6, #4]
    ldr r1, [r5, #8]
    b _L02fc1a20
_L02fc1a14:
    ldr r0, [r1, #0x34]
    cmp r0, #0
    bne _L02fc1a2c
_L02fc1a20:
    ldr r0, [r6, #0x2c]
    cmp r0, #0
    beq _L02fc1a14
_L02fc1a2c:
    bl ARM7i_Call67BC_02FC2258
    bl ARM7i_DisableIme_02FC1268
    ldr r1, [pc, #0x298]
    str r0, [sp, #4]
    str r7, [r4]
    str r10, [r1]
    mov r0, r10
    bl ARM7i_Set_02FC4154
    ldrh r0, [r11]
    ldr r0, [sp, #4]
    strh r0, [r11]
    bl ARM7i_Clear4824Bit8_02FC4664
    ldr r1, [r5, #8]
    ldr r0, [r1, #0x34]
    ldr r0, [r1, #0x34]
    cmp r0, #0
    bne _L02fc1bfc
    mov r0, #0x1f4
    bl ARM7i_02FC21E0
_L02fc1a78:
    bl ARM7i_Call_02FC464C
    ldr r1, [r5, #8]
    ldrsh r0, [r1, #0x2e]
    cmp r0, #0
    beq _L02fc1ab8
    ldrh r0, [r1, #0x1e]
    and r0, r0, #0x3c
    mov r0, r0, asr #2
    cmp r0, #4
    blt _L02fc1ad0
    mov r0, r8
    bl ARM7i_02FC47CC
    ldr r0, [pc, #0x238]
    rsb r1, r8, #0x8000
    bl ARM7i_02FC2F28
    b _L02fc1ad0
_L02fc1ab8:
    mov r0, #1
    bl ARM7i_02FC4680
    ldr r0, [r5, #8]
    ldr r0, [r0, #0x34]
    cmp r0, #0
    bne _L02fc1bfc
_L02fc1ad0:
    bl ARM7i_Call67BC_02FC2258
    ldr r0, [r5, #8]
    ldrsh r0, [r0, #0x32]
    cmp r0, #0
    beq _L02fc1bec
    bl ARM7i_DisableIme_02FC1268
    str r0, [sp, #8]
    ldr r1, [pc, #0x1e4]
    ldr r0, [pc, #0x1e4]
    str r1, [r0]
    ldr r1, [r5, #8]
    mov r0, #0x40
    str r7, [r1, #0x34]
    ldr r1, [pc, #0x1c8]
    ldr r10, [r1]
    str r0, [r1]
    bl ARM7i_Set_02FC4154
    ldr r0, [pc, #0x1c4]
    ldr r1, [pc, #0x1cc]
    str r8, [r0]
    ldr r0, [pc, #0x1bc]
    str r8, [r4]
    str r1, [r0]
    ldrh r0, [r11]
    ldr r0, [sp, #8]
    strh r0, [r11]
    bl ARM7i_Call_02FC464C
    mov r0, #0xfa0
    bl ARM7i_02FC21E0
    bl ARM7i_02FC3CA4
    cmp r0, #0
    bne _L02fc1b98
    str r7, [r6, #0x2c]
    ldr r0, [r5, #8]
    str r7, [r0, #0x34]
    str r8, [r6, #4]
    bl ARM7i_02FC44B4
    ldr r0, [pc, #0x154]
    mov r2, r8
    mov r1, r7
    bl func_037c55cc
    str r7, [r6, #4]
    ldr r1, [r5, #8]
    b _L02fc1b8c
_L02fc1b80:
    ldr r0, [r1, #0x34]
    cmp r0, #0
    bne _L02fc1b98
_L02fc1b8c:
    ldr r0, [r6, #0x2c]
    cmp r0, #0
    beq _L02fc1b80
_L02fc1b98:
    bl ARM7i_Call67BC_02FC2258
    bl ARM7i_DisableIme_02FC1268
    ldr r1, [pc, #0x12c]
    str r0, [sp, #0xc]
    str r7, [r4]
    str r10, [r1]
    mov r0, r10
    bl ARM7i_Set_02FC4154
    ldrh r0, [r11]
    ldr r0, [sp, #0xc]
    strh r0, [r11]
    bl ARM7i_Clear4824Bit8_02FC4664
    ldr r1, [r5, #8]
    ldr r0, [r1, #0x34]
    mov r0, r0, lsl #0x10
    movs r0, r0, lsr #0x10
    bne _L02fc1bfc
    ldr r0, [pc, #0x108]
    ldrh r0, [r0, #2]
    tst r0, #0xff
    strneh r7, [r1, #0x32]
_L02fc1bec:
    bl ARM7I_02FC1CF4
    ldr r0, [pc, #0xec]
    str r7, [r0]
    b _L02fc1c74
_L02fc1bfc:
    ldr r1, [pc, #0xe0]
    ldr r0, [pc, #0xe8]
    str r7, [r1]
    str r7, [r4]
    mov r1, r7
    mov r2, r7
    bl func_037c5540
    mov r0, #0x1f4
    bl ARM7i_02FC21E0
    ldr r0, [r5, #8]
    ldr r10, [r0, #0x34]
    str r7, [r0, #0x34]
    bl ARM7i_Call_02FC464C
    mov r0, r8
    bl func_037c513c
    ldr r0, [pc, #0x88]
    mov r1, r7
    bl ARM7i_03043BB4
    ldr r0, [pc, #0x7c]
    mov r1, r7
    add r0, r0, #2
    bl ARM7i_03043BB4
    mov r0, r7
    bl ARM7i_Start_02FC3BB8
    bl ARM7i_Call67BC_02FC2258
    mov r0, r8
    bl func_037c513c
    bl ARM7i_Clear4824Bit8_02FC4664
    ldr r0, [r5, #8]
    str r10, [r0, #0x34]
_L02fc1c74:
    ldr r0, [r5, #8]
    ldr r0, [r0, #0x34]
_L02fc1c7c:
    cmp r0, #0
    beq _L02fc1c98
    tst r0, #0x2100
    bne _L02fc1c98
    add sb, sb, #1
_L02fc1c90:
    cmp sb, #0xa
    blt _L02fc16b4
_L02fc1c98:
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fdd2a0 /* literal loaded at 0x02fc1694 */
    dcd 0x04000208 /* literal loaded at 0x02fc1698 */
    dcd 0x037fc4b8 /* literal loaded at 0x02fc169c */
    dcd 0x02fcc1c4 /* literal loaded at 0x02fc16a0 */
    dcd 0x02fe1604 /* literal loaded at 0x02fc16b4, 0x02fc17a0 */
    dcd 0x04004900 /* literal loaded at 0x02fc16c4 */
    dcd 0x0000fffd /* literal loaded at 0x02fc16d0 */
    dcd 0x02fdd304 /* literal loaded at 0x02fc1738, 0x02fc19f8, 0x02fc1b64 */
    dcd 0x000005dc /* literal loaded at 0x02fc1750 */
    dcd 0x04004804 /* literal loaded at 0x02fc175c, 0x02fc1c38, 0x02fc1c44 */
    dcd 0x02fdd424 /* literal loaded at 0x02fc17a4 */
    dcd 0x04004816 /* literal loaded at 0x02fc18d8 */
    dcd 0x037fc4bc /* literal loaded at 0x02fc1908, 0x02fc1994, 0x02fc1a34, 0x02fc1b04, 0x02fc1ba0 */
    dcd 0x02fc37dc /* literal loaded at 0x02fc197c, 0x02fc1aec */
    dcd 0x02fe15f8 /* literal loaded at 0x02fc1980, 0x02fc1af0 */
    dcd 0x037fc4b0 /* literal loaded at 0x02fc19a4, 0x02fc1b14 */
    dcd 0x037fc4b4 /* literal loaded at 0x02fc19b8, 0x02fc1b20, 0x02fc1bf0, 0x02fc1bfc */
    dcd 0x04004828 /* literal loaded at 0x02fc1aa8 */
    dcd 0x02fdd3e4 /* literal loaded at 0x02fc1b18, 0x02fc1bdc */
    dcd 0x02fdd324 /* literal loaded at 0x02fc1c00 */
}
#endif

#if ARM7I_FUNCTION == 0x02fc1cf4
#pragma thumb off
extern void ARM7i_SwapBytes_02FC4A98(void);
extern void func_037c3bc8(void);
/* rom: 0x02fc1cf4; 420 bytes; arm. */
asm void ARM7I_02FC1CF4(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    ldr r0, [pc, #0x178]
    ldr r4, [pc, #0x178]
    ldr r2, [r0, #8]
    ldrh r0, [r2, #0x1e]
    and r0, r0, #0xc0
    mov r0, r0, asr #6
    cmp r0, #1
    bne _L02fc1d7c
    mov r0, #1
    str r0, [r4, #0x110]
    ldrh r0, [r2, #0x14]
    ldrh r1, [r2, #0x16]
    and r0, r0, #0xff00
    mov r1, r1, lsl #0x12
    mov r0, r0, asr #8
    add r0, r0, r1, lsr #10
    add r0, r0, #1
    mov r5, r0, lsl #0xa
    str r5, [r4, #0x114]
    ldr r0, [pc, #0x134]
    str r5, [r4, #0xc]
    bl ARM7i_SwapBytes_02FC4A98
    mov r6, r0
    ldr r0, [pc, #0x128]
    bl ARM7i_SwapBytes_02FC4A98
    add r1, r0, r6, lsl #16
    mov r0, r1, asr #8
    add r0, r1, r0, lsr #23
    mov r1, r0, asr #9
    str r1, [r4, #0x118]
    ldr r1, [r4, #0x114]
    add r0, r1, r0, asr #9
    b _L02fc1e48
_L02fc1d7c:
    mov r0, #0
    str r0, [r4, #0x110]
    ldrh r0, [r2, #0x14]
    ldrh r1, [r2, #0x18]
    ldrsh r5, [r2, #0x2e]
    and r0, r0, #0x380
    mov r6, r1, lsl #0x1e
    mov r0, r0, asr #7
    cmp r5, #0
    andne r1, r1, #0xf00
    add r0, r0, #2
    movne r1, r1, lsl #8
    mov r3, r0, lsl #0x10
    ldreqh r1, [r2, #0x10]
    ldrh r7, [r2, #0x16]
    ldr r0, [pc, #0xc8]
    ldreqh r2, [r2, #0x12]
    and r0, r7, r0
    mov r6, r6, lsr #0x14
    andeq r1, r1, #0xc000
    add r0, r6, r0, asr #6
    ldr r8, [pc, #0xb4]
    moveq r2, r2, lsl #0x1e
    moveq r1, r1, asr #0xe
    orreq r1, r1, r2, lsr #28
    moveq r1, r1, lsl #0x10
    mov r6, r1, lsr #0x10
    add r0, r0, #1
    mov r7, r3, lsr #0x10
    mov r0, r0, lsl r7
    mov r5, r0, lsl r6
    ldr r1, [r8]
    mov r0, r5
    bl func_037c3bc8
    mov r5, r0
    str r5, [r4, #0x114]
    ldr r0, [pc, #0x6c]
    str r5, [r4, #0xc]
    bl ARM7i_SwapBytes_02FC4A98
    mov sb, r0
    ldr r0, [pc, #0x60]
    bl ARM7i_SwapBytes_02FC4A98
    add r0, r0, sb, lsl #16
    mov r0, r0, lsl r7
    mov r0, r0, lsl r6
    str r0, [r4, #0x118]
    ldr r1, [r8]
    bl func_037c3bc8
    str r0, [r4, #0x118]
    ldr r1, [r4, #0x114]
    add r0, r1, r0
_L02fc1e48:
    ldr r1, [pc, #0x3c]
    str r0, [r4, #0x11c]
    ldr r1, [r1]
    ldr r0, [pc, #0x1c]
    str r1, [r4, #0x130]
    ldr r1, [r0, #8]
    ldr r0, [pc, #0x28]
    cmp r1, r0
    ldreq r0, [pc, #0x24]
    streq r5, [r0]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    bx lr
    dcd 0x02fcc1c4 /* literal loaded at 0x02fc1cf8, 0x02fc1e54 */
    dcd 0x02fdd2a0 /* literal loaded at 0x02fc1cfc */
    dcd 0x02fdd3e8 /* literal loaded at 0x02fc1d44, 0x02fc1e0c */
    dcd 0x02fdd3ea /* literal loaded at 0x02fc1d54, 0x02fc1e1c */
    dcd 0x0000ffc0 /* literal loaded at 0x02fc1db8 */
    dcd 0x037fc4bc /* literal loaded at 0x02fc1dd0, 0x02fc1e48 */
    dcd 0x02fdd468 /* literal loaded at 0x02fc1e60 */
    dcd 0x02fe1610 /* literal loaded at 0x02fc1e68 */
}
#endif

#if ARM7I_FUNCTION == 0x02fc2288
#pragma thumb off
extern void ARM7i_02FC21E0(void);
extern void ARM7i_02FC2F5C(void);
extern void ARM7i_02FC3208(void);
extern void ARM7i_02FC49BC(void);
extern void ARM7i_Call67BC_02FC2258(void);
extern void ARM7i_ContainsMask(void);
extern void ARM7i_Setup4804_02FC43FC(void);
/* rom: 0x02fc2288; 236 bytes; arm. */
asm void ARM7I_02FC2288(void)
{
    stmfd sp!, {r2, r3, r4, r5, r6, r7, r8, lr}
    bl ARM7i_Call67BC_02FC2258
    ldr r6, [pc, #0xd0]
    mov r8, #0
    ldr r1, [r6, #8]
    mov r0, #0x7d0
    ldr r4, [r1, #0x38]
    ldr r5, [r1, #0x34]
    str r8, [r1, #0x34]
    bl ARM7i_02FC21E0
    ldr r7, [pc, #0xb4]
    mov r1, #0x4000
    ldrh r0, [r7]
    bl ARM7i_ContainsMask
    cmp r0, #0
    movne r0, #0x700
    strneh r0, [sp]
    bne _L02fc2300
    bl ARM7i_Setup4804_02FC43FC
    ldr r0, [pc, #0x94]
    mov r1, r8
    mov r2, r8
    bl ARM7i_02FC49BC
    add r0, sp, #0
    sub r1, r7, #0x12
    bl ARM7i_02FC2F5C
    ldrh r0, [sp]
    and r0, r0, #0x1e00
    mov r0, r0, asr #1
    strh r0, [sp]
_L02fc2300:
    ldr r0, [r6, #8]
    ldr r0, [r0, #0x34]
    cmp r0, #0
    bne _L02fc232c
    ldrh r0, [sp]
    cmp r0, #0x500
    cmpne r0, #0x600
    bne _L02fc2324
    b _L02fc232c
_L02fc2324:
    mov r0, #0
    b _L02fc2330
_L02fc232c:
    mov r0, #1
_L02fc2330:
    bl ARM7i_02FC3208
    bl ARM7i_Call67BC_02FC2258
    ldr r1, [r6, #8]
    ldr r0, [r1, #0x34]
    orr r0, r0, r5
    str r0, [r1, #0x34]
    ldr r0, [r6, #8]
    str r4, [r0, #0x38]
    ldr r0, [r6, #8]
    ldr r0, [r0, #0x34]
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    ldmia sp!, {r2, r3, r4, r5, r6, r7, r8, lr}
    bx lr
    dcd 0x02fcc1c4 /* literal loaded at 0x02fc2290 */
    dcd 0x0400481e /* literal loaded at 0x02fc22b0 */
    dcd 0xf93f0008 /* literal loaded at 0x02fc22d4 */
}
#endif

#if ARM7I_FUNCTION == 0x02fc452c
#pragma thumb off
extern void ARM7i_03043BB4(void);
/* rom: 0x02fc452c; 264 bytes; arm. */
asm void ARM7I_02FC452C(void)
{
    stmfd sp!, {r3, lr}
    and r1, r0, #0x700
    mov r2, r0, asr #0xb
    mov r0, r1, lsl #0x10
    mov r0, r0, lsr #0x18
    and r2, r2, #0xf
    cmp r0, #3
    bhi _L02fc45f4
    add r1, pc, r0, lsl #1
    ldrh r1, [r1, #4]
    add pc, pc, r1
    /* 4 halfword switch offsets from 0x02fc455c, with original alignment. */
    dcd 0x00400004
    dcd 0x00940078
    ldr r0, [pc, #0xbc]
    cmp r2, #0xc
    bls _L02fc4574
_L02fc456c:
    mov r1, #0x110
_L02fc4570:
    b _L02fc4604
_L02fc4574:
    cmp r2, #6
    bls _L02fc4584
    mov r1, #0x120
    b _L02fc4570
_L02fc4584:
    cmp r2, #1
    bne _L02fc4594
    mov r1, #0x180
    b _L02fc4570
_L02fc4594:
    mov r1, #0x140
    b _L02fc4570
    ldr r0, [pc, #0x80]
    cmp r2, #1
    bne _L02fc45ac
    b _L02fc456c
_L02fc45ac:
    cmp r2, #5
    bhi _L02fc45bc
    mov r1, #0x108
    b _L02fc4570
_L02fc45bc:
    cmp r2, #9
    bhi _L02fc45cc
    mov r1, #0x104
    b _L02fc4570
_L02fc45cc:
    ldr r1, [pc, #0x54]
    b _L02fc4570
    ldr r0, [pc, #0x48]
    cmp r2, #4
    bls _L02fc45e8
    mov r1, #0x100
    b _L02fc4570
_L02fc45e8:
    ldr r1, [pc, #0x3c]
    b _L02fc4570
    b _L02fc45fc
_L02fc45f4:
    cmp r0, #7
    beq _L02fc4608
_L02fc45fc:
    ldr r0, [pc, #0x20]
    mov r1, #0x100
_L02fc4604:
    bl ARM7i_03043BB4
_L02fc4608:
    ldr r0, [pc, #0x20]
    ldr r0, [r0]
    ldr r0, [r0, #0x34]
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    ldmia sp!, {r3, lr}
    bx lr
    dcd 0x04004824 /* literal loaded at 0x02fc4560, 0x02fc459c, 0x02fc45d4, 0x02fc45fc */
    dcd 0x00000102 /* literal loaded at 0x02fc45cc */
    dcd 0x00000101 /* literal loaded at 0x02fc45e8 */
    dcd 0x02fcc1cc /* literal loaded at 0x02fc4608 */
}
#endif

#if ARM7I_FUNCTION == 0x02fc4c58
#pragma thumb off
extern void ARM7I_02FC1CF4(void);
extern void ARM7i_02FB288C(void);
extern void ARM7i_02FC0AE0(void);
extern void ARM7i_02FC540C(void);
extern void ARM7i_ContainsMask(void);
extern void ARM7i_FillBytes(void);
extern void func_037c3bc8(void);
extern void func_037c75d4(void);
extern void func_037c7668(void);
/* rom: 0x02fc4c58; 1972 bytes; arm. */
asm void ARM7I_02FC4C58(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x26c
    mov r10, r1
    ldr r4, [pc, #0x774]
    str r0, [sp, #4]
    str r2, [sp, #8]
    mov r11, #0x10
    mov r6, #0x3f
    mov r7, #0x20
    mov sb, #1
    mov r5, #0
    bl ARM7i_02FB288C
    mov r8, r0
    cmp r10, #5
    bhi _L02fc53d0
    add r0, pc, r10, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    /* 6 halfword switch offsets from 0x02fc4ca4, with original alignment. */
    dcd 0x06b80614
    dcd 0x072c072c
    dcd 0x00080498
    ldr r0, [r8, #0x4b0]
    tst r0, #0x80
    bne _L02fc4ce0
    ldr r0, [pc, #0x724]
    mov r1, r7
    ldrh r0, [r0]
    bl ARM7i_ContainsMask
    cmp r0, #0
    subeq r0, r7, #0x21
    beq _L02fc53d4
    ldr r0, [pc, #0x70c]
    bl ARM7i_02FC540C
    str r0, [sp, #0x18]
_L02fc4ce0:
    ldr r0, [sp, #0x18]
    cmp r0, #0
    mvnne r0, #0
    bne _L02fc53d4
    add r0, sp, #0x224
    mov r1, #0
    mov r2, #0x48
    bl ARM7i_FillBytes
    bl ARM7I_02FC1CF4
    ldr r0, [r4, #0xc]
    mov r0, r0, lsr #0xb
_L02fc4d0c:
    cmp r0, #2
    movls r0, #2
    strlsh r0, [r4, #0x14]
    strlsh r11, [r4, #0x16]
    bls _L02fc4ddc
    cmp r0, #0x10
    movls r0, #2
    strlsh r0, [r4, #0x14]
    strlsh r7, [r4, #0x16]
    bls _L02fc4ddc
    cmp r0, #0x20
    movls r0, #4
    strlsh r0, [r4, #0x14]
    strlsh r7, [r4, #0x16]
    bls _L02fc4ddc
    cmp r0, #0x80
    movls r0, #8
    strlsh r0, [r4, #0x14]
    strlsh r7, [r4, #0x16]
    bls _L02fc4ddc
    cmp r0, #0x100
    strlsh r11, [r4, #0x14]
    strlsh r7, [r4, #0x16]
    bls _L02fc4ddc
    cmp r0, #0x1f8
    strlsh r11, [r4, #0x14]
    strlsh r6, [r4, #0x16]
    bls _L02fc4ddc
    cmp r0, #0x3f0
    strlsh r7, [r4, #0x14]
    strlsh r6, [r4, #0x16]
    bls _L02fc4ddc
    cmp r0, #0x7e0
    movls r0, #0x40
    strlsh r0, [r4, #0x14]
    strlsh r6, [r4, #0x16]
    bls _L02fc4ddc
    cmp r0, #0x800
    movls r0, #0x80
    strlsh r0, [r4, #0x14]
    strlsh r6, [r4, #0x16]
    bls _L02fc4ddc
    cmp r0, #0xfc0
    movls r0, #0x80
    strlsh r0, [r4, #0x14]
    strlsh r6, [r4, #0x16]
    bls _L02fc4ddc
    cmp r0, #0x8000
    bhi _L02fc4d0c
    mov r0, #0xff
    strh r0, [r4, #0x14]
    strh r6, [r4, #0x16]
_L02fc4ddc:
    ldrh r2, [r4, #0x14]
    ldrh r0, [r4, #0x16]
    mul r1, r2, r0
    ldr r0, [r4, #4]
    bl func_037c3bc8
    strh r0, [r4, #0x18]
    ldrh r1, [r4, #0x14]
    ldrh r0, [r4, #0x16]
    ldrh r2, [r4, #0x18]
    mul r0, r1, r0
    mul r0, r2, r0
    str r0, [r4, #0x10]
    ldr r0, [r4, #0xc]
    mov r1, r0, lsr #0xb
    cmp r1, #0x40
    movls r0, #0xc
    strlsh r0, [r4, #0x28]
    movls r0, #0x200
    strlsh r0, [r4, #0x1e]
    strls sb, [r4, #0x24]
    bls _L02fc4e50
    cmp r1, #0x800
    strlsh r11, [r4, #0x28]
    movls r0, #0x200
    strlsh r0, [r4, #0x1e]
    strls sb, [r4, #0x24]
    strhih r7, [r4, #0x28]
    strhih r5, [r4, #0x1e]
    strhi sb, [r4, #0x24]
_L02fc4e50:
    cmp r1, #8
    strlsh r11, [r4, #0x1a]
    strlsh r11, [r4, #0x1c]
    bls _L02fc4ec4
    cmp r1, #0x40
    strlsh r7, [r4, #0x1a]
    strlsh r7, [r4, #0x1c]
    bls _L02fc4ec4
    cmp r1, #0x100
    strlsh r7, [r4, #0x1a]
    movls r0, #0x40
    strlsh r0, [r4, #0x1c]
    bls _L02fc4ec4
    cmp r1, #0x400
    strlsh r7, [r4, #0x1a]
    movls r0, #0x80
    strlsh r0, [r4, #0x1c]
    bls _L02fc4ec4
    cmp r1, #0x800
    movls r0, #0x40
    strlsh r0, [r4, #0x1a]
    movls r0, #0x80
    strlsh r0, [r4, #0x1c]
    bls _L02fc4ec4
    cmp r1, #0x8000
    movls r0, #0x40
    strlsh r0, [r4, #0x1a]
    movls r0, #0x2000
    strlsh r0, [r4, #0x1c]
_L02fc4ec4:
    ldr r6, [r4, #0x10]
    ldrh r11, [r4, #0x1a]
    mov r0, r6
    mov r1, r11
    bl func_037c3bc8
    ldrh r1, [r4, #0x28]
    mul r2, r1, r0
    ldr r0, [pc, #0x504]
    tst r2, r0
    movne r0, #1
    moveq r0, #0
    add r0, r0, r2, lsr #12
    strh r0, [r4, #0x2a]
    ldr r0, [r4]
    cmp r0, #0
    beq _L02fc4fdc
    ldrh r0, [r4, #0x1c]
    str r0, [r4, #0x30]
_L02fc4f0c:
    ldrh r0, [r4, #0x2a]
    ldrh r7, [r4, #0x1c]
    mov r8, r0, lsl #1
    mov r0, r8
    mov r1, r7
    bl func_037c3bc8
    cmp r1, #0
    mov r10, #1
    moveq r10, #0
    mov r0, r8
    mov r1, r7
    bl func_037c3bc8
    add r0, r0, r10
    mul r0, r7, r0
    sub r1, r0, r8
    str r1, [r4, #0x24]
    cmp r1, #9
    ldrloh r0, [r4, #0x1c]
    addlo r0, r1, r0
    strlo r0, [r4, #0x24]
    ldr r1, [r4, #0x24]
    ldrh r0, [r4, #0x2a]
    add r0, r1, r0, lsl #1
    str r0, [r4, #0x2c]
_L02fc4f6c:
    ldr r7, [r4, #0x30]
    ldr r0, [r4, #0x2c]
    sub r1, r6, r7
    sub r0, r1, r0
    mov r1, r11
    bl func_037c3bc8
    add r1, r0, #2
    ldrh r0, [r4, #0x28]
    mul r2, r1, r0
    ldr r0, [pc, #0x454]
    tst r2, r0
    movne r0, sb
    moveq r0, r5
    add r1, r0, r2, lsr #12
    ldrh r0, [r4, #0x2a]
    cmp r1, r0
    ldrhi r0, [r4, #0x2c]
    ldrhih r1, [r4, #0x1c]
    addhi r0, r0, r1
    strhi r0, [r4, #0x2c]
    ldrhi r0, [r4, #0x24]
    addhi r0, r0, r1
    strhi r0, [r4, #0x24]
    bhi _L02fc4f6c
    beq _L02fc5090
    sub r0, r0, #1
    strh r0, [r4, #0x2a]
    b _L02fc4f0c
_L02fc4fdc:
    ldrh r0, [r4, #0x2a]
    mov r0, r0, lsl #1
    add r8, r0, #0x21
    str r8, [r4, #0x2c]
    ldrh r7, [r4, #0x1c]
    mov r0, r8
    mov r1, r7
    bl func_037c3bc8
    cmp r1, #0
    mov r10, #1
    moveq r10, #0
    mov r0, r8
    mov r1, r7
    bl func_037c3bc8
    add r0, r0, r10
    mul r0, r7, r0
    sub r1, r0, r8
    str r1, [r4, #0x30]
    ldrh r0, [r4, #0x1c]
    cmp r1, r0
    addne r0, r1, r0
    strne r0, [r4, #0x30]
_L02fc5034:
    ldr r7, [r4, #0x30]
    ldr r0, [r4, #0x2c]
    sub r1, r6, r7
    sub r0, r1, r0
    mov r1, r11
    bl func_037c3bc8
    add r1, r0, #2
    ldrh r0, [r4, #0x28]
    mul r2, r1, r0
    ldr r0, [pc, #0x38c]
    tst r2, r0
    movne r0, sb
    moveq r0, r5
    add r1, r0, r2, lsr #12
    ldrh r0, [r4, #0x2a]
    cmp r1, r0
    ldrhi r1, [r4, #0x30]
    ldrhih r0, [r4, #0x1c]
    addhi r0, r1, r0
    strhi r0, [r4, #0x30]
    bhi _L02fc5034
    strneh r1, [r4, #0x2a]
    bne _L02fc4fdc
_L02fc5090:
    ldr r1, [r4, #0x10]
    ldrh r10, [r4, #0x14]
    ldrh r8, [r4, #0x18]
    ldrh r6, [r4, #0x16]
    mov r3, #0x54
    mov r2, #0x57
    str r1, [sp, #0x230]
    str sb, [sp, #0x234]
    strb r3, [sp, #0x238]
    strb r2, [sp, #0x239]
    mov r1, #0x4c
    str r10, [sp, #0x224]
    str r8, [sp, #0x228]
    str r6, [sp, #0x22c]
    strb r5, [sp, #0x23b]
    strb r1, [sp, #0x23a]
    ldrh r1, [r4, #0x1a]
    add sb, sp, #0x21c
    strb r1, [sp, #0x241]
    ldr r1, [r4, #0x24]
    ldr r3, [pc, #0x308]
    strh r1, [sb, #0x26]
    mov r1, #2
    strb r1, [sp, #0x244]
    str r0, [sp, #0x248]
    str r7, [sp, #0x24c]
    ldrh r7, [r4, #0x1e]
    mov r4, #0xf8
    strh r7, [sb, #0x34]
    strb r4, [sp, #0x252]
    strh r6, [sb, #0x38]
    strh r10, [sb, #0x3a]
    strh r8, [sb, #0x3c]
    ldr r4, [sp, #4]
    ldr r1, [sp, #8]
    add r0, sp, #0x224
    mov r2, #0x48
    strb r4, [sp, #0x25a]
    str r3, [sp, #0x25c]
    strb r5, [sp, #0x260]
    bl func_037c7668
_L02fc5134:
    mov r0, r5
    b _L02fc53d4
    ldrh r8, [r4, #0x16]
    ldrh r0, [r4, #0x14]
    ldr r10, [r4, #0x30]
    mul r11, r0, r8
    mov r0, r10
    mov r1, r11
    bl func_037c3bc8
    str r1, [sp, #0x10]
    mov r0, r1
    mov r1, r8
    bl func_037c3bc8
    str r0, [sp, #0x10]
    mov r0, r10
    mov r1, r8
    bl func_037c3bc8
    add r0, r1, #1
    str r0, [sp, #0x14]
    mov r0, r10
    mov r1, r11
    bl func_037c3bc8
    mov r7, r0
    ldr r0, [r4, #0x10]
    mov r1, r11
    sub r6, r0, r10
    add r0, r10, r6
    sub r10, r0, #1
    mov r0, r10
    bl func_037c3bc8
    str r1, [sp, #0xc]
    mov r0, r1
    mov r1, r8
    bl func_037c3bc8
    str r0, [sp, #0xc]
    mov r1, r8
    mov r0, r10
    bl func_037c3bc8
    add r8, r1, #1
    mov r0, r10
    mov r1, r11
    bl func_037c3bc8
    mov r10, r0
    ldrh r0, [r4, #0x28]
    cmp r0, #0x20
    bne _L02fc5200
    ldr r0, [pc, #0x200]
    cmp r6, r0
    movlo sb, #0xb
    movhs sb, #0xc
    b _L02fc5214
_L02fc5200:
    ldr r0, [pc, #0x1f0]
    cmp r6, r0
    movhs sb, #4
    cmphs r6, #0x10000
    movhs sb, #6
_L02fc5214:
    add r11, sp, #0x24
    mov r0, r11
    mov r1, r5
    mov r2, #0x200
    bl func_037c75d4
    ldr r0, [sp, #0xc]
    add r1, sp, #0x11c
    add r0, sb, r0, lsl #8
    strh r0, [r1, #0xca]
    ldr r0, [sp, #0x10]
    mov r2, r7, lsr #2
    mov r0, r0, lsl #8
    strh r0, [r1, #0xc6]
    mov r0, r10, lsr #2
    and r2, r2, #0xc0
    and r0, r0, #0xc0
    add r3, r2, r7, lsl #8
    add r2, r0, r10, lsl #8
    ldr r0, [sp, #0x14]
    add r3, r0, r3
    add r0, r8, r2
    strh r3, [r1, #0xc8]
    strh r0, [r1, #0xcc]
    ldr r7, [r4, #0x30]
    ldr r2, [pc, #0x180]
    strh r7, [r1, #0xce]
    mov r3, r7, lsr #0x10
    strh r3, [r1, #0xd0]
    strh r6, [r1, #0xd2]
    mov r0, r6, lsr #0x10
    strh r0, [r1, #0xd4]
    add r0, sp, #0x21c
    strh r2, [r0, #6]
    add r4, sp, #0x1c
    mov r0, r11
    mov r2, r5
    mov r1, #1
    mov r3, #0x400
    str r4, [sp]
    bl ARM7i_02FC0AE0
    b _L02fc5134
    ldr r0, [r8, #0x4b0]
    tst r0, #0x40
    moveq r0, r5
    beq _L02fc53d4
    tst r0, #0x80
    beq _L02fc5310
    ldr r0, [pc, #0x128]
    ldrh r0, [r0]
    cmp r0, #1
    moveq r0, r5
    beq _L02fc53d4
    cmp r0, #0
    bne _L02fc5300
    ldr r0, [pc, #0xf4]
    bl ARM7i_02FC540C
    cmp r0, #0
    moveq r0, r5
    b _L02fc5344
_L02fc5300:
    cmp r0, #0xff
    bne _L02fc535c
    mov r0, #2
    b _L02fc53d4
_L02fc5310:
    ldr r0, [pc, #0xcc]
    mov r1, r7
    ldrh r0, [r0]
    bl ARM7i_ContainsMask
    cmp r0, #1
    bne _L02fc534c
    ldr r1, [r8, #0x4b0]
    ldr r0, [pc, #0xb4]
    orr r1, r1, #0x80
    str r1, [r8, #0x4b0]
    bl ARM7i_02FC540C
    cmp r0, #0
    moveq r0, #3
_L02fc5344:
    movne r0, #2
    b _L02fc53d4
_L02fc534c:
    ldr r0, [pc, #0xac]
    strh r5, [r0]
    mov r0, sb
    b _L02fc53d4
_L02fc535c:
    ldr r0, [pc, #0x9c]
    ldr r1, [pc, #0x9c]
    strh r5, [r0]
    ldr r3, [r1]
    ldr r2, [pc, #0x94]
    cmp r3, r2
    strne r3, [r0, #4]
    strne r2, [r1]
    ldr r0, [r8, #0x4b0]
    mov r1, #0x20
    orr r0, r0, #0x43
    str r0, [r8, #0x4b0]
    ldr r0, [pc, #0x50]
    str r5, [r8, #0x4b4]
    ldrh r0, [r0]
    bl ARM7i_ContainsMask
    cmp r0, #1
    ldr r0, [r8, #0x4b0]
    bne _L02fc53c4
    tst r0, #0x40
    bne _L02fc53b8
    ldr r0, [pc, #0x30]
    bl ARM7i_02FC540C
_L02fc53b8:
    ldr r0, [r8, #0x4b0]
    orr r0, r0, #0x80
    b _L02fc53c8
_L02fc53c4:
    bic r0, r0, #0x80
_L02fc53c8:
    str r0, [r8, #0x4b0]
    b _L02fc53d0
_L02fc53d0:
    mov r0, #0
_L02fc53d4:
    add sp, sp, #0x26c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fdd3b0 /* literal loaded at 0x02fc4c64 */
    dcd 0x0400481c /* literal loaded at 0x02fc4cb8, 0x02fc5310, 0x02fc538c */
    dcd 0x02fe1608 /* literal loaded at 0x02fc4cd4, 0x02fc52ec, 0x02fc532c, 0x02fc53b0 */
    dcd 0x00000fff /* literal loaded at 0x02fc4ee0, 0x02fc4f90, 0x02fc5058 */
    dcd 0x12345678 /* literal loaded at 0x02fc50e0 */
    dcd 0x00fb0400 /* literal loaded at 0x02fc51ec */
    dcd 0x00007fa8 /* literal loaded at 0x02fc5200 */
    dcd 0x0000aa55 /* literal loaded at 0x02fc5274 */
    dcd 0x02fe1608 /* literal loaded at 0x02fc52d0, 0x02fc534c, 0x02fc535c */
    dcd 0x02fdd298 /* literal loaded at 0x02fc5360 */
    dcd 0x02fc546c /* literal loaded at 0x02fc536c */
}
#endif

#if ARM7I_FUNCTION == 0x02fc5548
#pragma thumb off
extern void ARM7I_02FC1CF4(void);
extern void ARM7i_02FB288C(void);
extern void ARM7i_02FC0948(void);
extern void ARM7i_FillBytes(void);
extern void func_037c3bc8(void);
extern void func_037c75d4(void);
extern void func_037c7668(void);
/* rom: 0x02fc5548; 3264 bytes; arm. */
asm void ARM7I_02FC5548(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x33c
    mov sb, r1
    ldr r7, [pc, #0xc5c]
    ldr r5, [pc, #0xc5c]
    str r0, [sp, #4]
    str r2, [sp, #8]
    mov r4, #0x38
    mov r8, #0
    bl ARM7i_02FB288C
    mov r6, r0
    cmp sb, #6
    bhi _L02fc61a8
    add r0, pc, sb, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    /* 7 halfword switch offsets from 0x02fc558c, with original alignment. */
    dcd 0x0bf40bf0
    dcd 0x0c1c0c1c
    dcd 0x000c089c
    dcd 0x0bda0bdc
    ldr r0, [r7, #0x18]
    cmp r0, #0
    mvneq r0, #0
    beq _L02fc61ac
    add r0, sp, #0x2f4
    mov r1, r8
    mov r2, #0x48
    mov sb, r8
    bl ARM7i_FillBytes
    ldr r0, [r7, #0x1c]
    cmp r0, #0
    bne _L02fc5ce8
    bl ARM7I_02FC1CF4
    ldr r1, [r7, #0x18]
    mov r0, r8
    str r1, [r5, #8]
    ldr r1, [r7, #0xc]
    str r1, [r5, #0x40]
    ldr r1, [r7, #0x10]
    str r1, [r5, #0x78]
    ldr r1, [r7, #0x14]
    str r1, [r5, #0xb0]
    ldr r11, [r7, #4]
    sub r1, r11, #1
    b _L02fc560c
_L02fc55fc:
    mla r2, r0, r4, r5
    ldr r2, [r2, #8]
    add r0, r0, #1
    add sb, sb, r2
_L02fc560c:
    cmp r0, r1
    blo _L02fc55fc
    ldr r0, [pc, #0xba4]
    ldr r0, [r0, #4]
    str r0, [sp, #0x30]
    cmp sb, r0
    movhs r0, #0
    bhs _L02fc5814
    ldr r3, [r7, #4]
    sub r2, r0, sb
    mul r1, r3, r4
    ldr r0, [pc, #0xb84]
    str r2, [r0, r1]
    b _L02fc5650
_L02fc5644:
    mla r0, r3, r4, r5
    str r8, [r0, #8]
    add r3, r3, #1
_L02fc5650:
    cmp r3, #4
    blo _L02fc5644
    ldr r0, [pc, #0xb60]
    mov r10, #0
    ldr r0, [r0, #0xc]
    mov r7, r0, lsr #0xb
    b _L02fc5808
_L02fc566c:
    cmp r7, #2
    mlals sb, r10, r4, r5
    movls r0, #2
    strlsh r0, [sb, #0x12]
    movls r0, #0x10
    strlsh r0, [sb, #0x14]
    bls _L02fc57a0
    cmp r7, #0x10
    mlals sb, r10, r4, r5
    movls r0, #2
    strlsh r0, [sb, #0x12]
    movls r0, #0x20
    strlsh r0, [sb, #0x14]
    bls _L02fc57a0
    cmp r7, #0x20
    mlals sb, r10, r4, r5
    movls r0, #4
    strlsh r0, [sb, #0x12]
    movls r0, #0x20
    strlsh r0, [sb, #0x14]
    bls _L02fc57a0
    cmp r7, #0x80
    mlals sb, r10, r4, r5
    movls r0, #8
    strlsh r0, [sb, #0x12]
    movls r0, #0x20
    strlsh r0, [sb, #0x14]
    bls _L02fc57a0
    cmp r7, #0x100
    mlals sb, r10, r4, r5
    movls r0, #0x10
    strlsh r0, [sb, #0x12]
    movls r0, #0x20
    strlsh r0, [sb, #0x14]
    bls _L02fc57a0
    cmp r7, #0x1f8
    mlals sb, r10, r4, r5
    movls r0, #0x10
    strlsh r0, [sb, #0x12]
    movls r0, #0x3f
    strlsh r0, [sb, #0x14]
    bls _L02fc57a0
    cmp r7, #0x3f0
    mlals sb, r10, r4, r5
    movls r0, #0x20
    strlsh r0, [sb, #0x12]
    movls r0, #0x3f
    strlsh r0, [sb, #0x14]
    bls _L02fc57a0
    cmp r7, #0x7e0
    mlals sb, r10, r4, r5
    movls r0, #0x40
    strlsh r0, [sb, #0x12]
    movls r0, #0x3f
    strlsh r0, [sb, #0x14]
    bls _L02fc57a0
    cmp r7, #0x800
    mlals sb, r10, r4, r5
    movls r0, #0x80
    strlsh r0, [sb, #0x12]
    movls r0, #0x3f
    strlsh r0, [sb, #0x14]
    bls _L02fc57a0
    cmp r7, #0xfc0
    mlals sb, r10, r4, r5
    movls r0, #0x80
    strlsh r0, [sb, #0x12]
    movls r0, #0x3f
    strlsh r0, [sb, #0x14]
    bls _L02fc57a0
    cmp r7, #0x8000
    bhi _L02fc566c
    mla sb, r10, r4, r5
    mov r0, #0xff
    strh r0, [sb, #0x12]
    mov r0, #0x3f
    strh r0, [sb, #0x14]
_L02fc57a0:
    ldr r0, [sp, #0x30]
    str r0, [sb]
    ldrh r2, [sb, #0x12]
    ldrh r1, [sb, #0x14]
    mul r1, r2, r1
    bl func_037c3bc8
    strh r0, [sb, #0x16]
    ldrh r1, [sb, #0x12]
    ldrh r0, [sb, #0x14]
    ldrh r2, [sb, #0x16]
    mul r0, r1, r0
    mul r0, r2, r0
    str r0, [sb, #4]
    ldrh r2, [sb, #0x12]
    ldrh r1, [sb, #0x14]
    ldr r0, [sb, #8]
    mul r1, r2, r1
    bl func_037c3bc8
    strh r0, [sb, #0x10]
    ldrh r1, [sb, #0x12]
    ldrh r0, [sb, #0x14]
    ldrh r2, [sb, #0x10]
    mul r0, r1, r0
    mul r0, r2, r0
    str r0, [sb, #0xc]
    add r10, r10, #1
_L02fc5808:
    cmp r10, r11
    blo _L02fc566c
    mov r0, #1
_L02fc5814:
    cmp r0, #0
    mov r2, #0x200
    mov r1, #0x40
    mvneq r0, #0
    beq _L02fc61ac
    cmp r11, #0
    mov sb, #0
    bls _L02fc5918
    ldr r0, [pc, #0x984]
    mov r3, #0xc
    ldr r0, [r0, #0xc]
    mov r7, r0, lsr #0xb
    mov r0, #0x2000
    b _L02fc5910
_L02fc584c:
    cmp r7, #0x40
    mlals r10, sb, r4, r5
    strlsh r3, [r10, #0x28]
    strlsh r2, [r10, #0x1c]
    movls ip, #1
    strls ip, [r10, #0x24]
    bls _L02fc5898
    mla r10, sb, r4, r5
    cmp r7, #0x800
    movls ip, #0x10
    strlsh ip, [r10, #0x28]
    strlsh r2, [r10, #0x1c]
    movls ip, #1
    strls ip, [r10, #0x24]
    movhi ip, #0x20
    strhih ip, [r10, #0x28]
    strhih r8, [r10, #0x1c]
    movhi ip, #1
    strhi ip, [r10, #0x24]
_L02fc5898:
    cmp r7, #8
    movls ip, #0x10
    strlsh ip, [r10, #0x18]
    strlsh ip, [r10, #0x1a]
    bls _L02fc590c
    cmp r7, #0x40
    movls ip, #0x20
    strlsh ip, [r10, #0x18]
    strlsh ip, [r10, #0x1a]
    bls _L02fc590c
    cmp r7, #0x100
    movls ip, #0x20
    strlsh ip, [r10, #0x18]
    strlsh r1, [r10, #0x1a]
    bls _L02fc590c
    cmp r7, #0x400
    movls ip, #0x20
    strlsh ip, [r10, #0x18]
    movls ip, #0x80
    strlsh ip, [r10, #0x1a]
    bls _L02fc590c
    cmp r7, #0x800
    strlsh r1, [r10, #0x18]
    movls ip, #0x80
    strlsh ip, [r10, #0x1a]
    bls _L02fc590c
    cmp r7, #0x8000
    strlsh r1, [r10, #0x18]
    strlsh r0, [r10, #0x1a]
_L02fc590c:
    add sb, sb, #1
_L02fc5910:
    cmp sb, r11
    blo _L02fc584c
_L02fc5918:
    ldr r10, [pc, #0x89c]
    mov sb, #0
    ldr r3, [r10, #0xc]
    ldr r0, [r10, #0x44]
    ldr r2, [r10, #0x7c]
    ldr r1, [r10, #0xb4]
    str r0, [sp, #0xe8]
    str sb, [r10, #0x34]
    ldr r0, [r10, #8]
    str r2, [sp, #0xec]
    add r2, r0, #0
    mov r0, #1
    str r0, [sp, #0xd4]
    ldr r0, [pc, #0x864]
    str r2, [r10, #0x6c]
    str r1, [sp, #0xf0]
    ldr r1, [r10, #0x40]
    ldr r0, [r0, #8]
    add r1, r2, r1
    str r0, [sp, #0x44]
    mov r0, #1
    str r1, [r10, #0xa4]
    str r0, [sp, #0xd8]
    str r0, [sp, #0xdc]
    str r0, [sp, #0xe0]
    ldr r0, [r10, #0x78]
    str r3, [sp, #0xe4]
    add r0, r1, r0
    str r0, [r10, #0xdc]
    str sb, [sp, #0x48]
    b _L02fc5c88
_L02fc5994:
    mov r0, #0x38
    mla r7, sb, r0, r10
    ldrh r0, [r7, #0x18]
    str r0, [sp, #0x40]
    add r0, sp, #0xe4
    ldr r0, [r0, sb, lsl #2]
    ldr r1, [sp, #0x40]
    str r0, [sp, #0x24]
    bl func_037c3bc8
    ldrh r1, [r7, #0x28]
    mul r1, r0, r1
    ldr r0, [pc, #0x800]
    tst r1, r0
    movne r0, #1
    moveq r0, #0
    add r0, r0, r1, lsr #12
    strh r0, [r7, #0x2a]
    ldr r0, [pc, #0x7e0]
    ldr r0, [r0]
    cmp r0, #0
    beq _L02fc5b38
    cmp sb, #0
    bne _L02fc5a3c
    mov r0, #0x38
    mla r0, sb, r0, r10
    str r0, [sp, #0x2c]
    ldrh r0, [r0, #0x1a]
    str r0, [sp, #0x28]
    ldr r0, [sp, #0x44]
    ldr r1, [sp, #0x28]
    bl func_037c3bc8
    cmp r1, #0
    mov r5, #1
    ldr r0, [sp, #0x44]
    ldr r1, [sp, #0x28]
    moveq r5, #0
    bl func_037c3bc8
    add r1, r0, r5
    ldr r0, [sp, #0x28]
    mul r1, r0, r1
    ldr r0, [sp, #0x2c]
    b _L02fc5a44
_L02fc5a3c:
    ldr r0, [pc, #0x77c]
    ldrh r1, [r0, #0x1c]
_L02fc5a44:
    str r1, [r0, #0x30]
_L02fc5a48:
    ldrh r5, [r7, #0x1a]
    ldrh r0, [r7, #0x2a]
    mov r1, r5
    mov r0, r0, lsl #1
    str r0, [sp, #0x20]
    bl func_037c3bc8
    cmp r1, #0
    movne r0, #1
    strne r0, [sp, #0x10]
    ldreq r0, [sp, #0x48]
    mov r1, r5
    streq r0, [sp, #0x10]
    ldr r0, [sp, #0x20]
    bl func_037c3bc8
    ldr r1, [sp, #0x10]
    add r0, r0, r1
    mul r1, r0, r5
    ldr r0, [sp, #0x20]
    sub r0, r1, r0
    str r0, [r7, #0x24]
    cmp r0, #9
    ldrlo r1, [r7, #0x24]
    ldrloh r0, [r7, #0x1a]
    addlo r0, r1, r0
    strlo r0, [r7, #0x24]
    ldr r1, [r7, #0x24]
    ldrh r0, [r7, #0x2a]
    add r0, r1, r0, lsl #1
    str r0, [r7, #0x2c]
_L02fc5abc:
    ldr r2, [r7, #0x30]
    ldr r0, [sp, #0x24]
    ldr r1, [r7, #0x2c]
    sub r0, r0, r2
    sub r0, r0, r1
    ldr r1, [sp, #0x40]
    bl func_037c3bc8
    add r1, r0, #2
    ldrh r0, [r7, #0x28]
    mul r2, r1, r0
    ldr r0, [pc, #0x6dc]
    tst r2, r0
    movne r0, #1
    ldreq r0, [sp, #0x48]
    add r1, r0, r2, lsr #12
    ldrh r0, [r7, #0x2a]
    cmp r1, r0
    bls _L02fc5b28
    ldr r1, [r7, #0x2c]
    ldrh r0, [r7, #0x1a]
    add r0, r1, r0
    str r0, [r7, #0x2c]
    ldr r1, [r7, #0x24]
    ldrh r0, [r7, #0x1a]
    add r0, r1, r0
    str r0, [r7, #0x24]
    b _L02fc5abc
_L02fc5b28:
    beq _L02fc5c7c
    sub r0, r0, #1
    strh r0, [r7, #0x2a]
    b _L02fc5a48
_L02fc5b38:
    add r0, sp, #0xd4
    ldr r0, [r0, sb, lsl #2]
    str r0, [sp, #0x34]
    ldr r0, [pc, #0x674]
    ldr r0, [r0, #4]
    str r0, [sp, #0x38]
    add r0, sp, #0xe4
    ldr r0, [r0, sb, lsl #2]
    str r0, [sp, #0x4c]
_L02fc5b5c:
    ldrh r1, [r7, #0x2a]
    ldr r0, [sp, #0x34]
    add r0, r0, r1, lsl #1
    add r0, r0, #0x20
    str r0, [sp, #0x18]
    str r0, [r7, #0x2c]
    ldrh r0, [r7, #0x1a]
    str r0, [sp, #0x1c]
    ldr r0, [sp, #0x18]
    ldr r1, [sp, #0x1c]
    bl func_037c3bc8
    cmp r1, #0
    mov r5, #1
    ldreq r5, [sp, #0x48]
    ldr r0, [sp, #0x18]
    ldr r1, [sp, #0x1c]
    bl func_037c3bc8
    add r5, r0, r5
    cmp sb, #0
    bne _L02fc5be4
    ldr r0, [sp, #0x44]
    ldr r1, [sp, #0x1c]
    bl func_037c3bc8
    cmp r1, #0
    movne r0, #1
    strne r0, [sp, #0xc]
    ldreq r0, [sp, #0x48]
    ldr r1, [sp, #0x1c]
    streq r0, [sp, #0xc]
    ldr r0, [sp, #0x44]
    bl func_037c3bc8
    ldr r1, [sp, #0xc]
    add r0, r0, r1
    add r5, r5, r0
_L02fc5be4:
    ldr r0, [sp, #0x1c]
    mul r1, r5, r0
    ldr r0, [sp, #0x18]
    sub r0, r1, r0
    str r0, [r7, #0x30]
    ldrh r1, [r7, #0x1a]
    cmp r0, r1
    ldrne r0, [r7, #0x30]
    addne r0, r0, r1
    strne r0, [r7, #0x30]
_L02fc5c0c:
    ldr r1, [r7, #0x30]
    ldr r0, [sp, #0x38]
    cmp r1, r0
    movhs r1, #0
    bhs _L02fc5cd0
    ldr r0, [sp, #0x4c]
    sub r2, r0, r1
    ldr r0, [r7, #0x2c]
    ldr r1, [sp, #0x40]
    sub r0, r2, r0
    bl func_037c3bc8
    add r1, r0, #2
    ldrh r0, [r7, #0x28]
    mul r2, r1, r0
    ldr r0, [pc, #0x57c]
    tst r2, r0
    movne r0, #1
    ldreq r0, [sp, #0x48]
    add r1, r0, r2, lsr #12
    ldrh r0, [r7, #0x2a]
    cmp r1, r0
    ldrhi r1, [r7, #0x30]
    ldrhih r0, [r7, #0x1a]
    addhi r0, r1, r0
    strhi r0, [r7, #0x30]
    bhi _L02fc5c0c
    strneh r1, [r7, #0x2a]
    bne _L02fc5b5c
_L02fc5c7c:
    add r0, sb, #1
    mov r0, r0, lsl #0x10
    mov sb, r0, lsr #0x10
_L02fc5c88:
    cmp sb, r11
    blo _L02fc5994
    ldr r0, [pc, #0x520]
    mov r7, #0
    ldr r5, [r0, #4]
    b _L02fc5cc4
_L02fc5ca0:
    mov r0, #0x38
    mla r3, r7, r0, r10
    ldr r2, [r3, #0x30]
    ldr r1, [r3, #0x34]
    add r0, r7, #1
    add r1, r2, r1
    mov r0, r0, lsl #0x10
    str r1, [r3, #0x30]
    mov r7, r0, lsr #0x10
_L02fc5cc4:
    cmp r7, r5
    blo _L02fc5ca0
    mov r1, #1
_L02fc5cd0:
    ldr r0, [pc, #0x4e0]
    cmp r1, #0
    mov r1, #1
    mvneq r0, #0
    beq _L02fc61ac
    str r1, [r0, #0x1c]
_L02fc5ce8:
    ldr r0, [r6, #0x4b4]
    ldr r1, [pc, #0x4d8]
    mul r2, r0, r4
    ldr r0, [pc, #0x4d4]
    ldr r1, [r1, r2]
    ldr r0, [r0, r2]
    ldr r7, [pc, #0x4cc]
    add r0, r1, r0
    str r0, [sp, #0x300]
    ldr r1, [r6, #0x4b4]
    ldr r5, [pc, #0x4c0]
    mul r2, r1, r4
    ldrh r3, [r7, r2]
    str r3, [sp, #0x2f4]
    ldr r1, [r6, #0x4b4]
    mul r2, r1, r4
    ldrh r2, [r5, r2]
    mul r1, r3, r2
    str r2, [sp, #0x2fc]
    bl func_037c3bc8
    mov r1, #1
    mov r3, #0x54
    str r1, [sp, #0x304]
    mov r1, #0x4c
    strb r1, [sp, #0x30a]
    mov r2, #0x57
    strb r3, [sp, #0x308]
    str r0, [sp, #0x2f8]
    strb r8, [sp, #0x30b]
    strb r2, [sp, #0x309]
    ldr r2, [r6, #0x4b4]
    ldr r1, [pc, #0x470]
    mul r3, r2, r4
    ldrh r2, [r1, r3]
    ldr r1, [pc, #0x468]
    strb r2, [sp, #0x311]
    ldr r2, [r6, #0x4b4]
    mul r3, r2, r4
    ldr r2, [r1, r3]
    mov r1, #2
    strb r1, [sp, #0x314]
    add r3, sp, #0x254
    strh r2, [r3, #0xbe]
    ldr r2, [r6, #0x4b4]
    ldr r1, [pc, #0x444]
    mul sb, r2, r4
    ldrh r2, [r1, sb]
    ldr r1, [pc, #0x43c]
    str r2, [sp, #0x318]
    ldr sb, [r6, #0x4b4]
    ldr r2, [pc, #0x434]
    mul r10, sb, r4
    ldr sb, [r1, r10]
    mov r1, #0xf8
    str sb, [sp, #0x31c]
    ldr r10, [r6, #0x4b4]
    ldr sb, [pc, #0x420]
    strb r1, [sp, #0x322]
    mul r1, r10, r4
    ldrh r2, [r2, r1]
    ldr r1, [sp, #8]
    strh r2, [r3, #0xcc]
    ldr r10, [r6, #0x4b4]
    mov r2, #0x48
    mul r11, r10, r4
    ldrh r5, [r5, r11]
    strh r5, [r3, #0xd0]
    ldr r5, [r6, #0x4b4]
    strh r0, [r3, #0xd4]
    mul r4, r5, r4
    ldrh r4, [r7, r4]
    add r0, sp, #0x2f4
    strh r4, [r3, #0xd2]
    ldr r3, [sp, #4]
    str sb, [sp, #0x32c]
    strb r3, [sp, #0x32a]
    strb r8, [sp, #0x330]
    bl func_037c7668
_L02fc5e20:
    mov r0, r8
    b _L02fc61ac
    ldr r0, [r7, #4]
    str r8, [sp, #0x50]
    str r0, [sp, #0x3c]
_L02fc5e34:
    ldr r0, [sp, #0x3c]
    cmp r8, r0
    bhs _L02fc5f78
    mla r11, r8, r4, r5
    ldrh r7, [r11, #0x14]
    ldrh r1, [r11, #0x12]
    ldr sb, [r11, #0x30]
    mul r0, r1, r7
    str r0, [sp, #0x14]
    ldr r1, [sp, #0x14]
    mov r0, sb
    bl func_037c3bc8
    add r0, sp, #0x54
    str r1, [r0, r8, lsl #2]
    mov r0, r1
    mov r1, r7
    bl func_037c3bc8
    add r1, sp, #0x54
    str r0, [r1, r8, lsl #2]
    mov r0, sb
    mov r1, r7
    bl func_037c3bc8
    add r1, r1, #1
    add r0, sp, #0x64
    str r1, [r0, r8, lsl #2]
    ldr r1, [sp, #0x14]
    mov r0, sb
    bl func_037c3bc8
    add r1, sp, #0x74
    str r0, [r1, r8, lsl #2]
    ldr r2, [r11, #0x34]
    ldr r0, [r11, #0xc]
    ldr r1, [sp, #0x14]
    add r0, r2, r0
    sub r10, r0, sb
    add r0, sb, r10
    sub sb, r0, #1
    add r0, sp, #0xb4
    str r10, [r0, r8, lsl #2]
    mov r0, sb
    bl func_037c3bc8
    add r0, sp, #0x84
    str r1, [r0, r8, lsl #2]
    mov r0, r1
    mov r1, r7
    bl func_037c3bc8
    add r2, sp, #0x84
    str r0, [r2, r8, lsl #2]
    mov r1, r7
    mov r0, sb
    bl func_037c3bc8
    add r2, r1, #1
    add r1, sp, #0x94
    str r2, [r1, r8, lsl #2]
    ldr r1, [sp, #0x14]
    mov r0, sb
    bl func_037c3bc8
    add r1, sp, #0xa4
    str r0, [r1, r8, lsl #2]
    ldrh r0, [r11, #0x28]
    cmp r0, #0x20
    bne _L02fc5f48
    ldr r0, [pc, #0x2c0]
    cmp r10, r0
    add r0, sp, #0xc4
    movlo r1, #0xb
    strlo r1, [r0, r8, lsl #2]
    movhs r1, #0xc
    b _L02fc5f70
_L02fc5f48:
    ldr r0, [pc, #0x2a8]
    cmp r10, r0
    add r0, sp, #0xc4
    movlo r1, #1
    strlo r1, [r0, r8, lsl #2]
    blo _L02fc5fbc
    cmp r10, #0x10000
    movlo r1, #4
    strlo r1, [r0, r8, lsl #2]
    movhs r1, #6
_L02fc5f70:
    strhs r1, [r0, r8, lsl #2]
    b _L02fc5fbc
_L02fc5f78:
    ldr r1, [sp, #0x50]
    add r0, sp, #0x54
    str r1, [r0, r8, lsl #2]
    add r0, sp, #0x64
    str r1, [r0, r8, lsl #2]
    add r0, sp, #0x74
    str r1, [r0, r8, lsl #2]
    add r0, sp, #0xb4
    str r1, [r0, r8, lsl #2]
    add r0, sp, #0x84
    str r1, [r0, r8, lsl #2]
    add r0, sp, #0x94
    str r1, [r0, r8, lsl #2]
    add r0, sp, #0xa4
    str r1, [r0, r8, lsl #2]
    add r0, sp, #0xc4
    str r1, [r0, r8, lsl #2]
_L02fc5fbc:
    add r0, r8, #1
    mov r0, r0, lsl #0x10
    mov r8, r0, lsr #0x10
    cmp r8, #4
    blo _L02fc5e34
    add r4, sp, #0xf4
    mov r5, #0
    mov r0, r4
    mov r1, r5
    mov r2, #0x200
    bl func_037c75d4
    add r1, sp, #0x54
    add r0, sp, #0x74
    add r11, sp, #0x64
    add r10, sp, #0x84
    add sb, sp, #0xc4
    add lr, sp, #0xa4
    mov r7, r5
_L02fc6004:
    mov r2, r5, lsl #4
    ldr r3, [r1, r5, lsl #2]
    add r8, r2, #0xbe
    add r8, r8, #0x100
    add r8, r8, r8, lsr #31
    mov r8, r8, asr #1
    mov r3, r3, lsl #8
    mov r8, r8, lsl #1
    strh r3, [r4, r8]
    ldr r8, [r0, r5, lsl #2]
    ldr r3, [r11, r5, lsl #2]
    mov ip, r8, lsr #2
    and ip, ip, #0xc0
    add r8, ip, r8, lsl #8
    add r3, r3, r8
    add r8, r2, #0x1c0
    add r8, r8, r8, lsr #31
    mov r8, r8, asr #1
    mov r8, r8, lsl #1
    strh r3, [r4, r8]
    add r3, r2, #0xc2
    add r3, r3, #0x100
    add r3, r3, r3, lsr #31
    mov r3, r3, asr #1
    ldr ip, [r10, r5, lsl #2]
    ldr r8, [sb, r5, lsl #2]
    mov r3, r3, lsl #1
    add r8, r8, ip, lsl #8
    strh r8, [r4, r3]
    ldr r8, [lr, r5, lsl #2]
    add r3, sp, #0x94
    mov ip, r8, lsr #2
    and ip, ip, #0xc0
    ldr r3, [r3, r5, lsl #2]
    add r8, ip, r8, lsl #8
    add r3, r3, r8
    add r8, r2, #0x1c4
    add r8, r8, r8, lsr #31
    mov r8, r8, asr #1
    mov r8, r8, lsl #1
    strh r3, [r4, r8]
    ldr r3, [pc, #0x10c]
    mov r8, #0x38
    mla r3, r5, r8, r3
    add r8, r2, #0xc6
    add r8, r8, #0x100
    add r8, r8, r8, lsr #31
    mov r8, r8, asr #1
    ldr r3, [r3, #0x30]
    mov r8, r8, lsl #1
    strh r3, [r4, r8]
    add r8, r2, #0x1c8
    add r8, r8, r8, lsr #31
    mov r8, r8, asr #1
    mov r3, r3, lsr #0x10
    mov r8, r8, lsl #1
    strh r3, [r4, r8]
    add r8, r2, #0xca
    add r3, sp, #0xb4
    add r8, r8, #0x100
    add r8, r8, r8, lsr #31
    mov r8, r8, asr #1
    add r2, r2, #0x1cc
    add r2, r2, r2, lsr #31
    mov r2, r2, asr #1
    ldr r3, [r3, r5, lsl #2]
    mov r8, r8, lsl #1
    strh r3, [r4, r8]
    mov r3, r3, lsr #0x10
    mov r2, r2, lsl #1
    strh r3, [r4, r2]
    add r2, r5, #1
    mov r2, r2, lsl #0x10
    mov r5, r2, lsr #0x10
    cmp r5, #4
    blo _L02fc6004
    ldr r1, [pc, #0xc0]
    add r0, sp, #0x254
    strh r1, [r0, #0x9e]
    str r7, [sp]
    ldr r5, [r6, #0x4cc]
    ldr r0, [sp, #4]
    mov r1, r7
    mov r2, r4
    mov r3, #1
    mov lr, pc
    bx r5
    mov r0, r7
    b _L02fc61ac
    ldr r1, [r6, #0x4b0]
    mov r0, r8
    bic r1, r1, #0x80
_L02fc6174:
    str r1, [r6, #0x4b0]
    b _L02fc61ac
    b _L02fc5e20
    ldr r1, [pc, #0x78]
    ldr r0, [pc, #0x78]
    ldr r1, [r1]
    ldr r2, [r0]
    mov r0, #2
    bl ARM7i_02FC0948
    ldr r1, [r6, #0x4b0]
    mov r0, r8
    orr r1, r1, #0x83
    b _L02fc6174
_L02fc61a8:
    mov r0, #0
_L02fc61ac:
    add sp, sp, #0x33c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fe1618 /* literal loaded at 0x02fc5554, 0x02fc594c, 0x02fc5c90, 0x02fc5cd0 */
    dcd 0x02fe1638 /* literal loaded at 0x02fc5558, 0x02fc5918, 0x02fc60a8 */
    dcd 0x02fdd3b0 /* literal loaded at 0x02fc5614, 0x02fc5658, 0x02fc5834, 0x02fc59d8, 0x02fc5a3c, 0x02fc5b44 */
    dcd 0x02fe1608 /* literal loaded at 0x02fc5638 */
    dcd 0x00000fff /* literal loaded at 0x02fc59c0, 0x02fc5ae4, 0x02fc5c44 */
    dcd 0x02fe166c /* literal loaded at 0x02fc5cec */
    dcd 0x02fe1640 /* literal loaded at 0x02fc5cf4 */
    dcd 0x02fe164a /* literal loaded at 0x02fc5d00 */
    dcd 0x02fe164c /* literal loaded at 0x02fc5d10 */
    dcd 0x02fe1650 /* literal loaded at 0x02fc5d64 */
    dcd 0x02fe165c /* literal loaded at 0x02fc5d70 */
    dcd 0x02fe1662 /* literal loaded at 0x02fc5d98 */
    dcd 0x02fe1668 /* literal loaded at 0x02fc5da4 */
    dcd 0x02fe1654 /* literal loaded at 0x02fc5db0 */
    dcd 0x12345678 /* literal loaded at 0x02fc5dc8 */
    dcd 0x00fb0400 /* literal loaded at 0x02fc5f2c */
    dcd 0x00007fa8 /* literal loaded at 0x02fc5f48 */
    dcd 0x0000aa55 /* literal loaded at 0x02fc6134 */
    dcd 0x02fdd29c /* literal loaded at 0x02fc6180 */
    dcd 0x02fdd298 /* literal loaded at 0x02fc6184 */
}
#endif

#if ARM7I_FUNCTION == 0x02fc63e0
#pragma thumb off
extern void ARM7i_02FC6370(void);
extern void ARM7i_02FC6540(void);
extern void func_037cc774(void);
extern void func_037cc7d8(void);
extern void func_037da124(void);
extern void func_037da188(void);
extern void func_037da444(void);
/* rom: 0x02fc63e0; 136 bytes; arm. */
asm void ARM7I_02FC63E0(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    bl ARM7i_02FC6540
    cmp r0, #0
    moveq r0, #0
    beq _L02fc6458
    ldr r4, [pc, #0x64]
    ldr r0, [r4, #8]
    cmp r0, #0
    moveq r0, #0
    beq _L02fc6458
    ldr r0, [r4, #4]
    bl func_037cc774
    mov r0, #0xa
    bl ARM7i_02FC6370
    cmp r0, #1
    bne _L02fc644c
    bl func_037da124
    mov r5, #1
    ldr r0, [r4, #8]
    ldr r2, [pc, #0x30]
    mov r1, r5
    bl func_037da444
    bl func_037da188
    ldr r0, [r4, #4]
    bl func_037cc7d8
    mov r0, r5
    b _L02fc6458
_L02fc644c:
    ldr r0, [r4, #4]
    bl func_037cc7d8
    mov r0, #0
_L02fc6458:
    ldmia sp!, {r3, r4, r5, lr}
    bx lr
    dcd 0x02fe1718 /* literal loaded at 0x02fc63f4 */
    dcd 0x02fe1718 /* literal loaded at 0x02fc642c */
}
#endif

#if ARM7I_FUNCTION == 0x02fc64e8
#pragma thumb off
/* rom: 0x02fc64e8; 88 bytes; arm. */
asm void ARM7I_02FC64E8(void)
{
    ldr r0, [pc, #0x4c]
    mov r3, #1
    ldrb ip, [r0]
    mov r2, #0
_L02fc64f8:
    mov r0, ip, asr r2
    and r1, r0, #1
    add r0, r2, #1
    add r1, r3, r1
    and r2, r0, #0xff
    cmp r2, #7
    and r3, r1, #0xff
    blo _L02fc64f8
    ldr r0, [pc, #0x1c]
    mov r1, r3, lsl #7
    ldrb r2, [r0]
    and r1, r1, #0x80
    and r2, r2, #0x7f
    and r1, r1, #0xff
    orr r2, r2, r1
    strb r2, [r0]
    bx lr
    dcd 0x02fe1718 /* literal loaded at 0x02fc64e8, 0x02fc6518 */
}
#endif

#if ARM7I_FUNCTION == 0x02fc67cc
#pragma thumb off
/* rom: 0x02fc67cc; 80 bytes; arm. */
asm void ARM7I_02FC67CC(void)
{
    stmfd sp!, {r3, lr}
    cmp r0, #0
    mov lr, #0
    beq _L02fc680c
    sub r3, r0, #1
    and r1, r3, #7
    mov r0, #0xc
    mul r2, r1, r0
    ldr ip, [pc, #0x24]
    ldr r0, [ip, r2]
    mov r1, r0, lsl #7
    cmp r3, r1, lsr #7
    bne _L02fc680c
    mov r0, r0, lsl #2
    movs r0, r0, lsr #0x1f
    addne lr, ip, r2
_L02fc680c:
    mov r0, lr
    ldmia sp!, {r3, lr}
    bx lr
    dcd 0x02fe172c /* literal loaded at 0x02fc67ec */
}
#endif

#if ARM7I_FUNCTION == 0x02fc70a0
#pragma thumb off
extern void ARM7i_02FBE40C(void);
extern void ARM7i_02FC07C0(void);
extern void ARM7i_02FC0820(void);
extern void ARM7i_02FC08B4(void);
extern void ARM7i_02FC6B74(void);
/* rom: 0x02fc70a0; 292 bytes; arm. */
asm void ARM7I_02FC70A0(void)
{
    stmfd sp!, {r2, r3, r4, r5, r6, r7, r8, lr}
    mov r4, r0
    mov r7, r1
    mov r6, r2
    mov r5, r3
    bl ARM7i_02FC6B74
    mov r1, #0x54
    mla r0, r7, r1, r0
    ldrb r0, [r0, #1]
    mov r0, r0, lsl #0x1d
    movs r0, r0, lsr #0x1d
    moveq r8, #0x400
    ldrne r8, [pc, #0xe0]
    mov r0, r8
    bl ARM7i_02FC0820
    cmp r0, #0
    movne r2, #9
    bne _L02fc71a0
    mov r0, r8
    bl ARM7i_02FC08B4
    cmp r0, #0
    movne r2, #0xe
    bne _L02fc71a0
    cmp r4, #0
    bne _L02fc719c
    bl ARM7i_02FBE40C
    mov r4, #0
    mov r7, r0
    str r4, [sp, #4]
    add r1, sp, #4
    add r2, sp, #0
    mov r0, r8
    str r4, [sp]
    bl ARM7i_02FC07C0
    ldr r0, [sp, #4]
    tst r0, #0x40
    movne r2, #8
    bne _L02fc71a0
    cmp r7, #6
    bne _L02fc7150
    mov r2, #7
    cmp r6, #1
    movne r2, #0xa
    b _L02fc71a0
_L02fc7150:
    cmp r7, #3
    bne _L02fc716c
    cmp r6, #0
    cmpne r6, #2
    moveq r2, #7
    movne r2, #1
    b _L02fc71a0
_L02fc716c:
    ldr r1, [pc, #0x48]
    mov r2, #1
    b _L02fc7190
_L02fc7178:
    ldr r0, [r1, r4, lsl #3]
    cmp r7, r0
    ldreq r0, [pc, #0x38]
    ldreq r2, [r0, r4, lsl #3]
    beq _L02fc71a0
    add r4, r4, #1
_L02fc7190:
    cmp r4, #0x13
    blt _L02fc7178
    b _L02fc71a0
_L02fc719c:
    mov r2, #0
_L02fc71a0:
    str r2, [r5]
    mov r0, #1
    cmp r2, #0
    movne r0, #0
    ldmia sp!, {r2, r3, r4, r5, r6, r7, r8, lr}
    bx lr
    dcd 0x00000401 /* literal loaded at 0x02fc70d0 */
    dcd 0x02fcba28 /* literal loaded at 0x02fc716c */
    dcd 0x02fcba2c /* literal loaded at 0x02fc7180 */
}
#endif

#if ARM7I_FUNCTION == 0x02fc71c4
#pragma thumb off
extern void ARM7i_02FC6B74(void);
extern void ARM7i_02FC76FC(void);
extern void ARM7i_Compare16_02FC76B4(void);
extern void ARM7i_Widen_02FC6A40(void);
extern void func_037c6f3c(void);
extern void func_037c7c20(void);
extern void func_037c7ca0(void);
extern void func_037c7ccc(void);
extern void func_037c7d18(void);
/* rom: 0x02fc71c4; 1264 bytes; arm. */
asm void ARM7I_02FC71C4(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x270
    mov r10, r0
    mov r6, #0
    mov r0, #0xb
    ldr r4, [pc, #0x4a0]
    mov sb, r1
    mov r11, r2
    mov r5, r3
    strh r6, [r10]
    str r0, [sp, #0x10]
    b _L02fc7210
_L02fc71f4:
    cmp r6, #0x10
    addle r0, sp, #0x14
    strleb r1, [r0, r6]
    addle r1, r0, r6
    movle r0, #0
    strleb r0, [r1, #1]
    add r6, r6, #1
_L02fc7210:
    mov r0, r6, lsl #1
    ldrh r1, [sb, r0]
    cmp r1, #0
    beq _L02fc7228
    cmp r1, #0x3a
    bne _L02fc71f4
_L02fc7228:
    cmp r6, #0x10
    bge _L02fc7670
    bl ARM7i_02FC6B74
    cmp r5, #0
    mov r7, #6
    add r5, r0, #0x3c0
    ldr r1, [pc, #0x43c]
    mov r0, sb
    moveq r7, #0
    bl ARM7i_Compare16_02FC76B4
    cmp r0, #0
    bne _L02fc7274
    ldr r1, [pc, #0x428]
    add sb, sp, #0x66
    ldr r2, [pc, #0x418]
    mov r0, sb
_L02fc7268:
    bl ARM7i_Widen_02FC6A40
    mov r7, #6
    b _L02fc7400
_L02fc7274:
    ldr r1, [pc, #0x410]
    mov r0, sb
    bl ARM7i_Compare16_02FC76B4
    cmp r0, #0
    bne _L02fc72d0
    bl func_037c6f3c
    cmp r0, #3
    bne _L02fc72d0
    ldr r1, [pc, #0x3f4]
    mov r0, r5
    bl func_037c7c20
    cmp r0, #0
    beq _L02fc7400
    sub r7, r0, r5
    add sb, sp, #0x66
    mov r0, sb
    mov r1, r5
    add r2, r7, #1
    bl ARM7i_Widen_02FC6A40
    ldr r1, [pc, #0x3cc]
    sub r2, r4, r7
    add r0, sb, r7, lsl #1
    b _L02fc7268
_L02fc72d0:
    ldrsb r0, [r5]
    cmp r0, #0
    beq _L02fc7324
    add r0, sp, #0x14
    mov r1, r5
    mov r2, r6
    bl func_037c7ccc
    cmp r0, #0
    ldreqsb r0, [r5, r6]
    cmpeq r0, #0x3a
    bne _L02fc7324
    ldr r1, [pc, #0x394]
    add r0, sb, r6, lsl #1
    bl ARM7i_Compare16_02FC76B4
    cmp r0, #0
    bne _L02fc7324
    add sb, sp, #0x66
    ldr r2, [pc, #0x364]
    mov r0, sb
    mov r1, r5
    b _L02fc73f8
_L02fc7324:
    ldr r1, [pc, #0x370]
    mov r0, sb
    bl ARM7i_Compare16_02FC76B4
    cmp r0, #0
    bne _L02fc734c
    add sb, sp, #0x66
    ldr r1, [pc, #0x35c]
    ldr r2, [pc, #0x338]
    mov r0, sb
    b _L02fc73f8
_L02fc734c:
    ldr r1, [pc, #0x350]
    mov r0, sb
    bl ARM7i_Compare16_02FC76B4
    cmp r0, #0
    bne _L02fc7400
    ldr r0, [pc, #0x340]
    mov r4, #0
    ldrb r3, [r0]
    sub r2, r0, #9
    mov r5, #8
    mov r0, #0xff
    b _L02fc73c0
_L02fc737c:
    ldrb r1, [r2], #1
    cmp r1, #0x30
    blo _L02fc7398
    cmp r1, #0x39
    subls r1, r1, #0x30
    andls r1, r1, #0xff
    bls _L02fc73b4
_L02fc7398:
    cmp r1, #0x61
    blo _L02fc73b0
    cmp r1, #0x66
    subls r1, r1, #0x57
    andls r1, r1, #0xff
    bls _L02fc73b4
_L02fc73b0:
    mov r1, r0
_L02fc73b4:
    cmp r1, #0x10
    bhs _L02fc73cc
    orr r4, r1, r4, lsl #4
_L02fc73c0:
    cmp r5, #0
    sub r5, r5, #1
    bgt _L02fc737c
_L02fc73cc:
    ldr r2, [pc, #0x2d8]
    add r7, sp, #0x25
    mov r5, #0x41
    mov r0, r7
    mov r1, r5
    str r4, [sp]
    bl func_037c7d18
    add sb, sp, #0x66
    mov r1, r7
    mov r0, sb
    add r2, r5, #0xc2
_L02fc73f8:
    bl ARM7i_Widen_02FC6A40
    mov r7, #4
_L02fc7400:
    bl ARM7i_02FC6B74
    mov r5, r0
    mov r8, #0
    b _L02fc75b4
_L02fc7410:
    add r0, r5, r4
    add r1, r0, #4
    add r0, sp, #0x14
    bl func_037c7ca0
    cmp r0, #0
    bne _L02fc75b0
    add r0, r5, r4
    ldrb r1, [r0, #2]
    mov r1, r1, lsl #0x1d
    orr r1, r7, r1, lsr #29
    and r1, r11, r1
    cmp r11, r1
    ldrne r0, [sp, #0x298]
    movne r1, #8
    strne r1, [r0, #4]
    bne _L02fc75d0
    ldrb r1, [r0, #1]
    mov r1, r1, lsl #0x1b
    mov r1, r1, lsr #0x1e
    cmp r1, #1
    bhi _L02fc7480
    ldrb r3, [r0]
    add r0, r10, #2
    add r1, sb, r6, lsl #1
    mov r2, #0x114
    strh r3, [r10]
    bl ARM7i_02FC76FC
    b _L02fc75a0
_L02fc7480:
    cmp r1, #2
    bne _L02fc75a0
    add r11, r0, #0x14
    mov r7, #0
    b _L02fc7498
_L02fc7494:
    add r7, r7, #1
_L02fc7498:
    ldrsb r0, [r11, r7]
    cmp r0, #0
    beq _L02fc74ac
    cmp r0, #0x3a
    bne _L02fc7494
_L02fc74ac:
    add r0, r5, r7
    str r0, [sp, #0xc]
    mov r4, #0
    b _L02fc7580
_L02fc74bc:
    ldr r0, [sp, #4]
    mov r2, r7
    add r0, r5, r0
    str r0, [sp, #8]
    ldr r1, [sp, #8]
    mov r0, r11
    add r1, r1, #4
    bl func_037c7ccc
    cmp r0, #0
    ldreq r1, [sp, #0xc]
    ldreq r0, [sp, #4]
    addeq r0, r1, r0
    ldreqsb r0, [r0, #4]
    cmpeq r0, #0
    bne _L02fc757c
    ldr r0, [sp, #8]
    ldrb r0, [r0]
    strh r0, [r10]
    mov r0, #0
    add r2, r0, #1
    b _L02fc7524
_L02fc7510:
    mov r0, r2, lsl #1
    and r1, r1, #0xff
    strh r1, [r10, r0]
    add r2, r2, #1
    add r7, r7, #1
_L02fc7524:
    ldrsb r1, [r11, r7]
    cmp r1, #0
    bne _L02fc7510
    mov r0, r6, lsl #1
    ldrh r0, [sb, r0]
    cmp r0, #0x3a
    moveq r0, #1
    movne r0, #0
    add r3, r6, r0
    b _L02fc755c
_L02fc754c:
    mov r0, r2, lsl #1
    strh r1, [r10, r0]
    add r2, r2, #1
    add r3, r3, #1
_L02fc755c:
    mov r0, r3, lsl #1
    ldrh r1, [sb, r0]
    cmp r1, #0
    bne _L02fc754c
    mov r1, r2, lsl #1
    mov r0, #0
    strh r0, [r10, r1]
    b _L02fc75a0
_L02fc757c:
    add r4, r4, #1
_L02fc7580:
    cmp r4, #0xb
    bhs _L02fc75a0
    mov r0, #0x54
    mul r0, r4, r0
    str r0, [sp, #4]
    ldrb r0, [r5, r0]
    cmp r0, #0
    bne _L02fc74bc
_L02fc75a0:
    ldrh r0, [r10]
    cmp r0, #0
    strne r8, [sp, #0x10]
    b _L02fc75d0
_L02fc75b0:
    add r8, r8, #1
_L02fc75b4:
    cmp r8, #0xb
    bhs _L02fc75d0
    mov r0, #0x54
    mul r4, r8, r0
    ldrb r0, [r5, r4]
    cmp r0, #0
    bne _L02fc7410
_L02fc75d0:
    ldrh r0, [r10]
    cmp r0, #0
    bne _L02fc7670
    ldrh r0, [sb, #2]
    cmp r0, #0x3a
    beq _L02fc75f0
    cmp r0, #0
    bne _L02fc7670
_L02fc75f0:
    bl ARM7i_02FC6B74
    mov r3, #0
    b _L02fc7654
_L02fc75fc:
    ldrh r2, [sb]
    cmp r2, r5
    bne _L02fc761c
    add r1, r0, r4
    ldrb r1, [r1, #1]
    mov r1, r1, lsl #0x1b
    movs r1, r1, lsr #0x1e
    beq _L02fc7638
_L02fc761c:
    cmp r2, r5
    addeq r1, r0, r4
    ldreqb r1, [r1, #1]
    moveq r1, r1, lsl #0x1b
    moveq r1, r1, lsr #0x1e
    cmpeq r1, #1
    bne _L02fc7650
_L02fc7638:
    ldr r2, [pc, #0x70]
    mov r0, r10
    mov r1, sb
    str r3, [sp, #0x10]
    bl ARM7i_02FC76FC
    b _L02fc7670
_L02fc7650:
    add r3, r3, #1
_L02fc7654:
    cmp r3, #0xb
    bhs _L02fc7670
    mov r1, #0x54
    mul r4, r3, r1
    ldrb r5, [r0, r4]
    cmp r5, #0
    bne _L02fc75fc
_L02fc7670:
    ldr r0, [sp, #0x10]
    add sp, sp, #0x270
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x00000103 /* literal loaded at 0x02fc71d8, 0x02fc7260, 0x02fc7314, 0x02fc7340 */
    dcd 0x02fcc238 /* literal loaded at 0x02fc7240 */
    dcd 0x02fcc258 /* literal loaded at 0x02fc7258 */
    dcd 0x02fcc26c /* literal loaded at 0x02fc7274 */
    dcd 0x02fcc28c /* literal loaded at 0x02fc7294 */
    dcd 0x02fcc298 /* literal loaded at 0x02fc72c0 */
    dcd 0x02fcc2ac /* literal loaded at 0x02fc72fc */
    dcd 0x02fcc2bc /* literal loaded at 0x02fc7324 */
    dcd 0x02fcc2e4 /* literal loaded at 0x02fc733c */
    dcd 0x02fcc300 /* literal loaded at 0x02fc734c */
    dcd 0x02ffd7b9 /* literal loaded at 0x02fc7360 */
    dcd 0x02fcc320 /* literal loaded at 0x02fc73cc */
    dcd 0x00000116 /* literal loaded at 0x02fc7638 */
}
#endif

#if ARM7I_FUNCTION == 0x02fc7764
#pragma thumb off
extern void ARM7I_02FC71C4(void);
extern void ARM7i_02FC6FBC(void);
/* rom: 0x02fc7764; 216 bytes; arm. */
asm void ARM7I_02FC7764(void)
{
    stmfd sp!, {r2, r3, r4, r5, r6, r7, r8, lr}
    ldr r4, [pc, #0xc4]
    mov r6, r3
    ldr r8, [r4, #4]
    ldr r7, [pc, #0xbc]
    add r5, r8, #1
    ldr ip, [r6, #8]
    and lr, r5, #3
    mov r3, #0x26c
    mla r5, r8, r3, r7
    mov r8, r0
    tst ip, #1
    moveq r3, #1
    mov r7, r1
    movne r3, #0
    mov r0, r5
    mov r1, r8
    str lr, [r4, #4]
    str r6, [sp]
    bl ARM7I_02FC71C4
    mov r4, r0
    cmp r4, #0xb
    blo _L02fc77d4
    ldr r0, [r6, #4]
    cmp r0, #8
    movne r0, #0xa
    strne r0, [r6, #4]
    b _L02fc7818
_L02fc77d4:
    bl ARM7i_02FC6FBC
    cmp r0, #0
    movne r0, #9
    strne r0, [r6, #4]
    movne r4, #0xb
    bne _L02fc7818
    mov r2, #0
    mov r1, #0x5c
    b _L02fc7808
_L02fc77f8:
    cmp r0, #0x2f
    moveq r0, r2, lsl #1
    streqh r1, [r5, r0]
    add r2, r2, #1
_L02fc7808:
    mov r0, r2, lsl #1
    ldrh r0, [r5, r0]
    cmp r0, #0
    bne _L02fc77f8
_L02fc7818:
    cmp r7, #0
    strne r4, [r7]
    cmp r4, #0xb
    movhs r5, #0
    mov r0, r5
    ldmia sp!, {r2, r3, r4, r5, r6, r7, r8, lr}
    bx lr
    dcd 0x02fe4a14 /* literal loaded at 0x02fc7768 */
    dcd 0x030470e8 /* literal loaded at 0x02fc7774 */
}
#endif

#if ARM7I_FUNCTION == 0x02fc7a5c
#pragma thumb off
extern void ARM7I_02FC7764(void);
extern void ARM7i_02FB986C(void);
extern void ARM7i_02FB9910(void);
extern void ARM7i_GetGeometry_02FB97A8(void);
extern void ARM7i_Widen_02FC6A40(void);
/* rom: 0x02fc7a5c; 148 bytes; arm. */
asm void ARM7I_02FC7A5C(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x68
    mov r8, r0
    add r5, sp, #0
    mov r0, r5
    add r1, r8, #0x10
    mov r2, #0x10
    mov r4, #1
    bl ARM7i_Widen_02FC6A40
    mov r7, #0
    mov r0, r5
    mov r1, r7
    mov r3, r8
    mov r2, #2
    bl ARM7I_02FC7764
    movs r6, r0
    beq _L02fc7ae4
    add r5, sp, #0x20
    mov r1, r5
    bl ARM7i_GetGeometry_02FB97A8
    cmp r0, #0
    streq r4, [r8, #4]
    beq _L02fc7ae4
    ldr r0, [r8, #0x20]
    mov r1, r5
    cmp r0, #0
    mov r0, r6
    beq _L02fc7ad4
    bl ARM7i_02FB986C
    b _L02fc7ad8
_L02fc7ad4:
    bl ARM7i_02FB9910
_L02fc7ad8:
    cmp r0, #0
    streq r4, [r8, #4]
    strne r7, [r8, #4]
_L02fc7ae4:
    add sp, sp, #0x68
    ldmia sp!, {r4, r5, r6, r7, r8, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fc90f8
#pragma thumb off
extern void ARM7I_02FC70A0(void);
extern void ARM7I_02FC7764(void);
extern void ARM7i_02FB2038(void);
extern void ARM7i_02FB6368(void);
extern void ARM7i_02FBED6C(void);
extern void ARM7i_02FBFAEC(void);
extern void ARM7i_02FC681C(void);
extern void ARM7i_02FC6888(void);
extern void ARM7i_02FC6B10(void);
extern void ARM7i_02FC6B74(void);
extern void ARM7i_02FC76FC(void);
extern void ARM7i_02FC7868(void);
extern void ARM7i_SetSlot_02FC783C(void);
extern void ARM7i_Widen_02FC6A40(void);
extern void func_037c4920(void);
extern void func_037c74b4(void);
extern void func_037c7b78(void);
extern void func_037c7ca0(void);
/* rom: 0x02fc90f8; 1420 bytes; arm. */
asm void ARM7I_02FC90F8(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x70
    mov r10, r0
    mov r5, #5
    bl ARM7i_02FC6B74
    ldrsb r1, [r10, #0x1c]
    mov r4, r0
    cmp r1, #0
    bne _L02fc9208
    ldr r3, [r10, #0x18]
    cmp r3, #4
    strhs r5, [r10, #4]
    bhs _L02fc9640
    ldr r0, [pc, #0x518]
    ldr r0, [r0, r3, lsl #3]
    cmp r0, #0
    moveq r0, #7
    streq r0, [r10, #4]
    beq _L02fc9640
    ldr r2, [pc, #0x504]
    mov r0, #0x54
    ldr r1, [r2, r3, lsl #3]
    add r6, r2, r3, lsl #3
    mul r5, r1, r0
    ldrb r7, [r4, r5]
    cmp r7, #0x41
    blt _L02fc9170
    cmp r7, #0x5a
    suble r7, r7, #0x41
    ble _L02fc9180
_L02fc9170:
    cmp r7, #0x61
    blt _L02fc9180
    cmp r7, #0x7a
    suble r7, r7, #0x61
_L02fc9180:
    mov r0, r7
    bl ARM7I_02FBEFC0
    cmp r0, #0
    moveq r0, #1
    streq r0, [r10, #4]
    beq _L02fc91e0
    ldr r0, [r6, #4]
    ldr r0, [r0, #4]
    bl ARM7i_02FB6368
    cmp r0, #0
    movge r0, #1
    movlt r0, #0
    mov r1, r7
    add r3, r10, #4
    mov r2, #5
    bl ARM7I_02FC70A0
    cmp r0, #0
    beq _L02fc91e0
    mov r0, r7
    bl ARM7i_02FC7868
    ldr r0, [r6, #4]
    bl ARM7i_02FC6888
    mov r0, #0
    str r0, [r10, #4]
_L02fc91e0:
    mov r0, #0
    mov r2, #0x54
    add r1, r4, r5
    bl func_037c74b4
    mov r0, #0x54
    sub r0, r0, #0x55
    str r0, [r6]
    mov r0, #0
    str r0, [r6, #4]
    b _L02fc9640
_L02fc9208:
    ldr r1, [pc, #0x444]
    add r0, r10, #0x1c
    bl func_037c7ca0
    cmp r0, #0
    mov sb, #1
    add r0, r10, #0x1c
    movne sb, #0
    bl ARM7i_02FC6B10
    mov r1, #0
    ldr r2, [pc, #0x41c]
    str r1, [sp, #4]
    str r0, [sp, #8]
    mov r5, r1
    b _L02fc9258
_L02fc9240:
    add r1, r2, r5, lsl #3
    ldr r0, [r1, #4]
    cmp r0, #0
    streq r1, [sp, #4]
    beq _L02fc9260
    add r5, r5, #1
_L02fc9258:
    cmp r5, #4
    blt _L02fc9240
_L02fc9260:
    ldr r0, [sp, #4]
    cmp r0, #0
    moveq r0, #6
    streq r0, [r10, #4]
    beq _L02fc9640
    ldr r1, [pc, #0x3dc]
    mov r3, #1
    ldrb r0, [r1, #0x234]
    tst r0, #0x10
    movne r3, #0
    bne _L02fc937c
    ldr r0, [sp, #8]
    cmp r0, #0
    bne _L02fc9320
    ldrb r7, [r1, #-0x800]
    ldr r0, [pc, #0x3b8]
    cmp r7, #0x76
    movhi r7, #0x76
    mov r6, #0
    b _L02fc9314
_L02fc92b0:
    ldr r2, [r10, #0x10]
    ldr r1, [r10, #0x14]
    mov r8, r6, lsl #3
    add r8, r8, #0x2f00000
    add r8, r8, #0xfd000
    ldr r11, [r8, #0x850]
    ldr r8, [r8, #0x854]
    cmp r1, r8
    cmpeq r2, r11
    bne _L02fc9310
    cmp sb, #0
    addne r8, r0, #0x10
    mov r2, r6, asr #3
    addeq r8, r0, #0x20
    ldrb r8, [r8, r2]
    add r2, r2, #0x2f00000
    add r2, r2, #0xfd000
    ldrb r2, [r2, #0x840]
    and r1, r6, #7
    and r8, r8, r2
    mov r2, #1
    tst r8, r2, lsl r1
    movne r3, #0
    bne _L02fc937c
_L02fc9310:
    add r6, r6, #1
_L02fc9314:
    cmp r6, r7
    blt _L02fc92b0
    b _L02fc937c
_L02fc9320:
    ldrb r0, [r1, #0x1b4]
    tst r0, #0x40
    beq _L02fc937c
    ldr r0, [r10, #0x14]
    ldr r7, [r10, #0x10]
    cmp r0, #0
    cmpeq r7, #6
    mov r1, #6
    bhs _L02fc937c
    ldr r6, [pc, #0x314]
    add r2, sp, #0x62
_L02fc934c:
    ldrh r0, [r6], #2
    subs r1, r1, #1
    strh r0, [r2], #2
    bne _L02fc934c
    add r0, sp, #0x62
    mov r1, r7, lsl #1
    ldrh r0, [r0, r1]
    add r0, r0, #0x2f00000
    add r0, r0, #0xfe000
    ldrb r0, [r0]
    cmp r0, #0
    movne r3, #0
_L02fc937c:
    cmp r3, #0
    movne r0, #8
    strne r0, [r10, #4]
    bne _L02fc9640
    mov r11, #0
    mov r8, r11
    b _L02fc93a8
_L02fc9398:
    sub r1, r0, #0x41
    mov r0, #1
    orr r11, r11, r0, lsl r1
    add r8, r8, #1
_L02fc93a8:
    cmp r8, #0xb
    bhs _L02fc93c4
    mov r0, #0x54
    mul r0, r8, r0
    ldrb r0, [r4, r0]
    cmp r0, #0
    bne _L02fc9398
_L02fc93c4:
    cmp r8, #0xb
    movhs r0, #6
    strhs r0, [r10, #4]
    bhs _L02fc9640
    bl ARM7i_02FC681C
    movs r6, r0
    moveq r0, #6
    streq r0, [r10, #4]
    beq _L02fc9640
    mov r7, #0x41
    b _L02fc93f8
_L02fc93f0:
    add r7, r7, #1
    mov r11, r11, asr #1
_L02fc93f8:
    tst r11, #1
    bne _L02fc93f0
    mov r0, #0x54
    mul r0, r8, r0
    strb r7, [r4, r0]
    add r4, r4, r0
    ldrb r1, [r4, #1]
    add r0, r4, #4
    bic r1, r1, #7
    orr r1, r1, #1
    and r1, r1, #0xff
    bic r1, r1, #0x18
    orr r1, r1, #8
    and r1, r1, #0xff
    bic r1, r1, #0x60
    and r1, r1, #0xff
    bic r1, r1, #0x80
    strb r1, [r4, #1]
    ldrb r2, [r4, #2]
    add r1, r10, #0x1c
    bic r2, r2, #7
    orr r2, r2, #6
    strb r2, [r4, #2]
    bl func_037c7b78
    ldr r0, [sp, #8]
    cmp r0, #0
    beq _L02fc947c
    ldr r0, [r10, #0x10]
    ldr r1, [pc, #0x1f4]
    mov r2, r0, lsl #0x10
    add r0, r4, #0x14
    mov r2, r2, lsr #0x10
    b _L02fc949c
_L02fc947c:
    ldr r1, [pc, #0x1e4]
    cmp sb, #0
    ldreq r1, [pc, #0x1e0]
    ldr r3, [r10, #0x10]
    ldr r2, [r10, #0x14]
    add r0, r4, #0x14
    str r1, [sp]
    ldr r1, [pc, #0x1d0]
_L02fc949c:
    bl func_037c4920
    ldrb r0, [r4, #1]
    bic r0, r0, #0x18
    orr r0, r0, #0x10
    strb r0, [r4, #1]
    ldr r0, [sp, #8]
    cmp r0, #0
    beq _L02fc951c
    add sb, sp, #0x40
    add r1, r10, #0x1c
    mov r0, sb
    mov r2, #0x11
    bl ARM7i_Widen_02FC6A40
    ldr r1, [pc, #0x19c]
    mov r3, #0
    b _L02fc94e0
_L02fc94dc:
    add r3, r3, #1
_L02fc94e0:
    cmp r3, #0x11
    bge _L02fc94f8
    mov r0, r3, lsl #1
    ldrh r0, [sb, r0]
    cmp r0, #0
    bne _L02fc94dc
_L02fc94f8:
    add sb, sp, #0x40
    rsb r2, r3, #0x11
    add r0, sb, r3, lsl #1
    bl ARM7i_02FC76FC
    mov r0, sb
    add r1, sp, #0xc
    mov r2, #0
    mov r3, r10
    b _L02fc9534
_L02fc951c:
    ldr r0, [pc, #0x154]
    cmp sb, #0
    ldreq r0, [pc, #0x150]
    add r1, sp, #0xc
    mov r3, r10
    mov r2, #0
_L02fc9534:
    bl ARM7I_02FC7764
    ldrb r1, [r4, #1]
    mov sb, #0
    bic r1, r1, #0x18
    orr r2, r1, #8
    ldr r1, [pc, #0x130]
    strb r2, [r4, #1]
    mov r2, sb
    bl ARM7i_02FBFAEC
    str r0, [r6, #4]
    cmp r0, #0
    movge sb, #1
    ldr r1, [sp, #0xc]
    mov r0, sb
    add r3, r10, #4
    mov r2, #5
    bl ARM7I_02FC70A0
    cmp r0, #0
    beq _L02fc9604
    ldr r0, [r6, #4]
    add r1, sp, #0x10
    bl ARM7i_02FB2038
    cmp r0, #0
    bne _L02fc95a0
    ldr r0, [sp, #0x24]
    cmp r0, #0
    bne _L02fc95a8
_L02fc95a0:
    mov r0, #0xa
    b _L02fc9600
_L02fc95a8:
    ldr r0, [r6]
    sub r1, r7, #0x41
    bic r2, r0, #0x1e000000
    mov r0, r8, lsl #0x1c
    orr r0, r2, r0, lsr #3
    str r0, [r6]
    and r7, r1, #0xff
    ldr r0, [r6, #4]
    mov r1, r7
    bl ARM7i_02FBED6C
    cmp r0, #0
    moveq r0, #1
    streq r0, [r10, #4]
    beq _L02fc9604
    mov r0, r7
    mov r1, r6
    bl ARM7i_SetSlot_02FC783C
    ldr r0, [sp, #4]
    str r6, [r0, #4]
    str r8, [r0]
    str r5, [r10, #0x18]
    mov r0, #0
_L02fc9600:
    str r0, [r10, #4]
_L02fc9604:
    ldr r0, [r10, #4]
    cmp r0, #0
    beq _L02fc9640
    cmp r6, #0
    beq _L02fc9630
    ldr r0, [r6, #4]
    cmp r0, #0
    blt _L02fc9628
    bl ARM7i_02FB6368
_L02fc9628:
    mov r0, r6
    bl ARM7i_02FC6888
_L02fc9630:
    mov r1, r4
    mov r0, #0
    mov r2, #0x54
    bl func_037c74b4
_L02fc9640:
    add sp, sp, #0x70
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x02fcc1fc /* literal loaded at 0x02fc912c */
    dcd 0x02fcc1f8 /* literal loaded at 0x02fc9144, 0x02fc922c */
    dcd 0x02fcc358 /* literal loaded at 0x02fc9208 */
    dcd 0x02ffe000 /* literal loaded at 0x02fc9274 */
    dcd 0x02ffd800 /* literal loaded at 0x02fc929c */
    dcd 0x02fcb998 /* literal loaded at 0x02fc9344 */
    dcd 0x02fcc364 /* literal loaded at 0x02fc9468 */
    dcd 0x02fcc378 /* literal loaded at 0x02fc947c */
    dcd 0x02fcc384 /* literal loaded at 0x02fc9484 */
    dcd 0x02fcc390 /* literal loaded at 0x02fc9498 */
    dcd 0x02fcc3b0 /* literal loaded at 0x02fc94d0 */
    dcd 0x02fcc3b4 /* literal loaded at 0x02fc951c */
    dcd 0x02fcc3c8 /* literal loaded at 0x02fc9524 */
    dcd 0x00008002 /* literal loaded at 0x02fc9548 */
}
#endif

#if ARM7I_FUNCTION == 0x02fc9f9c
#pragma thumb off
extern void ARM7i_02FBAFD8(void);
extern void ARM7i_03043280(void);
extern void func_037c75d4(void);
/* rom: 0x02fc9f9c; 304 bytes; arm. */
asm void ARM7I_02FC9F9C(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x10
    mov r8, r2
    ldr r5, [sp, #0x38]
    mov r11, #0
    mov r10, r0
    tst r8, #0x18
    mov sb, r1
    mov r7, r3
    moveq r0, r11
    beq _L02fca0c0
    tst r8, #8
    beq _L02fca02c
    add r6, sp, #4
    mov r4, r11
    mov r0, r6
    mov r1, r4
    mov r2, #0xa
    bl func_037c75d4
    b _L02fca020
_L02fc9fec:
    ldrsb r0, [r7]
    cmp r0, #0
    beq _L02fca028
    cmp r0, #0x41
    blt _L02fca014
    cmp r0, #0x5a
    addle r0, r0, #0x20
    addle r7, r7, #1
    strleb r0, [r6], #1
    ble _L02fca01c
_L02fca014:
    ldrsb r0, [r7], #1
    strb r0, [r6], #1
_L02fca01c:
    add r4, r4, #1
_L02fca020:
    cmp r4, #0xa
    blt _L02fc9fec
_L02fca028:
    add r7, sp, #4
_L02fca02c:
    tst r8, #0x10
    beq _L02fca088
    mov r3, #0
    ldr r2, [sp, #0x38]
    add r1, sp, #0
    str r3, [sp]
    b _L02fca07c
_L02fca048:
    ldrsb r0, [r2]
    cmp r0, #0
    beq _L02fca084
    cmp r0, #0x41
    blt _L02fca070
    cmp r0, #0x5a
    addle r0, r0, #0x20
    addle r2, r2, #1
    strleb r0, [r1], #1
    ble _L02fca078
_L02fca070:
    ldrsb r0, [r2], #1
    strb r0, [r1], #1
_L02fca078:
    add r3, r3, #1
_L02fca07c:
    cmp r3, #4
    blt _L02fca048
_L02fca084:
    add r5, sp, #0
_L02fca088:
    mov r0, r10
    mov r1, r7
    mov r2, r5
    bl ARM7i_03043280
    tst r8, #0x80
    beq _L02fca0bc
    strb r11, [sb, #1]
    ldrsb r3, [sb, #1]
    mov r0, sb
    mov r1, r7
    mov r2, r5
    strb r3, [sb]
    bl ARM7i_02FBAFD8
_L02fca0bc:
    mov r0, #1
_L02fca0c0:
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fcc414
#pragma thumb on
/* rom: 0x02fcc414; 12 bytes; thumb. */
asm void ARM7I_02FCC414(void)
{
    mov r3, #0x60
    add r3, r0
    mov r2, #0
    str r2, [r3]
    swi 0x24
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fcc420
#pragma thumb on
/* rom: 0x02fcc420; 4 bytes; thumb. */
asm void ARM7I_02FCC420(void)
{
    swi 0x25
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x02fcc430
#pragma thumb on
/* rom: 0x02fcc430; 4 bytes; thumb. */
asm void ARM7I_02FCC430(void)
{
    swi 0x27
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x03040318
#pragma thumb off
extern void ARM7i_03040108(void);
extern void func_037c5794(void);
extern void func_037c57e8(void);
/* rom: 0x03040318; 248 bytes; arm. */
asm void ARM7I_03040318(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    mov r8, r0
    add r0, r8, #0x228
    mov r4, #0
    add r0, r0, #0xc00
    mov r7, r1
    mov r6, r2
    mov r5, r4
    mov sb, r4
    bl func_037c5794
    mov r1, r4
    mov r3, #1
    mov r2, #0x70
    b _L03040398
_L03040350:
    ldrb ip, [r7]
    cmp ip, #9
    bhs _L030403a0
    mla r0, ip, r2, r8
    cmp ip, #0
    ldreq lr, [r0, #0x34]
    ldreqb ip, [r7, #1]
    movne r5, r3
    addeq ip, lr, ip
    streq ip, [r0, #0x34]
    ldrne lr, [r0, #0x38]
    ldrneb ip, [r7, #1]
    add r1, r1, #1
    addne ip, lr, ip
    strne ip, [r0, #0x38]
    ldrb r0, [r7, #1]
    add r7, r7, #2
    add r4, r4, r0
_L03040398:
    cmp r1, r6
    blt _L03040350
_L030403a0:
    cmp r5, #0
    beq _L030403c4
    ldr r1, [r8, #0xdd0]
    ldr r0, [r8, #0xdec]
    ldr r1, [r1]
    ldr r3, [r8, #0xde4]
    mov r2, #0
    mov lr, pc
    bx r3
_L030403c4:
    add r0, r8, #0x228
    add r0, r0, #0xc00
    bl func_037c57e8
    cmp r4, #0
    beq _L03040408
    ldr r4, [r8, #0xdd0]
    b _L03040400
_L030403e0:
    ldr r1, [r4, #0x34]
    ldr r0, [r1, #0x68]
    cmp r0, #0
    ble _L030403fc
    mov r0, r8
    mov r2, sb
    bl ARM7i_03040108
_L030403fc:
    ldr r4, [r4]
_L03040400:
    cmp r4, #0
    bne _L030403e0
_L03040408:
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    bx lr
}
#endif

#if ARM7I_FUNCTION == 0x030404bc
#pragma thumb off
extern void ARM7I_03040318(void);
extern void ARM7i_02FAFD9C(void);
/* rom: 0x030404bc; 500 bytes; arm. */
asm void ARM7I_030404BC(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x10
    mov r10, r1
    ldr r4, [r10, #0x10]
    ldr r1, [r10, #0x30]
    ldrb r7, [r4, #3]
    ldrb r6, [r4, #2]
    ldrb r5, [r4, #1]
    ldrb r3, [r4]
    strb r5, [sp, #0xd]
    strb r6, [sp, #0xe]
    strb r7, [sp, #0xf]
    strb r3, [sp, #0xc]
    ldr r3, [sp, #0xc]
    orr r8, r6, r7, lsl #8
    str r0, [sp]
    mov sb, r2
    cmp r3, r1
    mov r0, r8, lsl #0x10
    mov r7, #0
    beq _L03040538
    ldr r2, [pc, #0x188]
    add r0, r10, #0x30
    mov r1, #4
    bl ARM7i_02FAFD9C
    ldr r2, [pc, #0x17c]
    mov r0, r4
    mov r1, #6
    bl ARM7i_02FAFD9C
_L03040530:
    mov r7, #0x13
    b _L03040670
_L03040538:
    tst r5, #2
    beq _L03040658
    ldrb r8, [r4, #4]
    cmp r8, #2
    blo _L03040554
    cmp r8, r0, lsr #16
    ble _L03040558
_L03040554:
    b _L03040530
_L03040558:
    add r1, r4, #6
    add r0, r1, r0, lsr #16
    sub r5, r0, r8
    ldr r0, [r10, #0x1c]
    mov r6, r8
    str r0, [sp, #8]
    str r5, [sp, #4]
    b _L03040620
_L03040578:
    cmp r6, #2
    movlo r7, #0x13
    blo _L03040628
    mov r11, r5
    ldrb r2, [r11, #1]
    sub r6, r6, #2
    cmp r2, r6
    add r5, r5, #2
    movgt r7, #0x13
    bgt _L03040628
    ldrb r0, [r11]
    cmp r0, #1
    beq _L030405b8
    cmp r0, #2
    beq _L030405d0
    b _L0304060c
_L030405b8:
    ldr r0, [sp]
    ldr r3, [sp, #8]
    mov r1, r5
    mov r2, r2, lsr #1
    bl ARM7I_03040318
    b _L0304060c
_L030405d0:
    ldrb r0, [r5, #5]
    ldrb r1, [r5]
    mvn r0, r0
    and r0, r0, #0xff
    cmp r1, r0
    bne _L0304060c
    cmp sb, #0
    ldrneb r0, [r5, #1]
    strneb r0, [sb]
    ldrneb r0, [r5, #2]
    strneb r0, [sb, #1]
    ldrneb r0, [r5, #3]
    strneb r0, [sb, #2]
    ldrneb r0, [r5, #4]
    strneb r0, [sb, #3]
_L0304060c:
    cmp r7, #0
    bne _L03040628
    ldrb r0, [r11, #1]
    add r5, r5, r0
    sub r6, r6, r0
_L03040620:
    cmp r6, #0
    bgt _L03040578
_L03040628:
    cmp r7, #0
    beq _L03040644
    ldr r2, [pc, #0x70]
    mov r1, r8, lsl #0x10
    ldr r0, [sp, #4]
    mov r1, r1, lsr #0x10
    bl ARM7i_02FAFD9C
_L03040644:
    cmp r7, #0
    bne _L03040670
    ldr r0, [r10, #0x18]
    sub r0, r0, r8
    str r0, [r10, #0x18]
_L03040658:
    ldr r1, [r10, #0x10]
    ldr r0, [r10, #0x18]
    add r1, r1, #6
    sub r0, r0, #6
    str r1, [r10, #0x10]
    str r0, [r10, #0x18]
_L03040670:
    cmp r7, #0
    beq _L03040690
    ldr r0, [r10, #0x18]
    ldr r2, [pc, #0x28]
    mov r1, r0, lsl #0x10
    mov r0, r4
    mov r1, r1, lsr #0x10
    bl ARM7i_02FAFD9C
_L03040690:
    mov r0, r7
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x03043e9c /* literal loaded at 0x03040510 */
    dcd 0x03043eb8 /* literal loaded at 0x03040520 */
    dcd 0x03043ed0 /* literal loaded at 0x03040630 */
    dcd 0x03043ee4 /* literal loaded at 0x0304067c */
}
#endif

#if ARM7I_FUNCTION == 0x03040cf4
#pragma thumb off
extern void ARM7i_03040BB8(void);
extern void ARM7i_03040FE0(void);
/* rom: 0x03040cf4; 136 bytes; arm. */
asm void ARM7I_03040CF4(void)
{
    stmfd sp!, {r2, r3, r4, lr}
    mov r4, r0
    ldr r1, [r4, #0x2f4]
    mov r2, #0
    cmp r1, #0
    beq _L03040d68
    bl ARM7i_03040BB8
    movs r2, r0
    moveq r2, #2
    beq _L03040d68
    ldr r0, [pc, #0x50]
    str r0, [r2, #0x28]
    str r4, [r2, #0x2c]
    ldr r3, [r4, #0x3c]
    cmp r3, #0
    beq _L03040d48
    ldr r0, [r4, #0x2c]
    ldr r1, [r2, #0x10]
    mov lr, pc
    bx r3
    b _L03040d64
_L03040d48:
    ldr r0, [pc, #0x28]
    mov r1, #0x400
    stmia sp, {r0, r2}
    ldr r0, [r4, #0x2c]
    ldr r2, [r2, #0x10]
    mov r3, #0x10
    bl ARM7i_03040FE0
_L03040d64:
    mov r2, r0
_L03040d68:
    mov r0, r2
    ldmia sp!, {r2, r3, r4, lr}
    bx lr
    dcd 0x03040c3c /* literal loaded at 0x03040d1c */
    dcd 0x00000269 /* literal loaded at 0x03040d48 */
}
#endif

#if ARM7I_FUNCTION == 0x03040d7c
#pragma thumb off
extern void ARM7i_03040FE0(void);
extern void ARM7i_Call_03041288(void);
extern void ARM7i_Close_02FB0F30(void);
/* rom: 0x03040d7c; 612 bytes; arm. */
asm void ARM7I_03040D7C(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x1c
    ldr r6, [pc, #0x24c]
    ldr r1, [pc, #0x24c]
    mov r10, r0
    mov r0, #0
    mov r7, r0
    str r0, [sp, #0x18]
    mov r11, r0
    sub r5, r6, #0xff
    sub r4, r1, #1
    b _L03040fa8
_L03040dac:
    ldr r3, [r10, #0x3c]
    mov sb, #0
    mov r8, sb
    cmp r3, #0
    beq _L03040dfc
    ldr r0, [r10, #0x2c]
    add r1, sp, #8
    mov r2, sb
    mov lr, pc
    bx r3
    cmp r0, #0
    bne _L03040e54
    ldr r1, [sp, #8]
    tst r1, #2
    ldrne r8, [sp, #0xc]
    tst r1, #1
    beq _L03040e54
    ldrb r1, [r10, #0x28]
    tst r1, #0xd0
    beq _L03040e54
_L03040dfc:
    stmia sp, {r6, r11}
    ldr r0, [r10, #0x2c]
    mov r1, #0x400
    add r2, r10, #0x18
    mov r3, #0x10
    bl ARM7i_03040FE0
    cmp r0, #0
    bne _L03040e54
    ldr r1, [r10, #0x3c]
    ldrb r3, [r10, #0x18]
    ldrb r2, [r10, #0x28]
    cmp r1, #0
    and sb, r3, r2
    bne _L03040e50
    tst sb, #1
    beq _L03040e54
    ldrb r1, [r10, #0x1d]
    and sb, sb, #0xfe
    tst r1, #1
    ldrne r8, [r10, #0x20]
    b _L03040e54
_L03040e50:
    and sb, sb, #0xfe
_L03040e54:
    cmp r0, #0
    bne _L03040f84
    cmp sb, #0
    cmpeq r8, #0
    moveq r7, #1
    beq _L03040f84
    cmp r8, #0
    beq _L03040e94
    ldr r0, [r10, #0x40]
    ldr r3, [r10, #0x2f0]
    mov r1, r8
    add r2, sp, #0x18
    mov lr, pc
    bx r3
    cmp r0, #0
    bne _L03040f84
_L03040e94:
    and r1, sb, #0x40
    movs r1, r1, asr #6
    beq _L03040ef8
    ldrb r2, [r10, #0x19]
    ldrb r0, [r10, #0x29]
    mov r1, r2
    and r2, r2, r0
    mvn r0, r2
    and r0, r0, #0xff
    and r0, r1, r0
    strb r0, [r10, #0x19]
    mov r0, #0
    strb r2, [sp, #0x10]
    strb r0, [sp, #0x11]
    strb r0, [sp, #0x12]
    strb r0, [sp, #0x13]
    str r5, [sp]
    str r0, [sp, #4]
    ldr r0, [r10, #0x2c]
    mov r1, r4
    add r2, sp, #0x10
    mov r3, #4
    bl ARM7i_03040FE0
    cmp r0, #0
    bne _L03040f84
_L03040ef8:
    and r1, sb, #0x80
    movs r1, r1, asr #7
    beq _L03040f58
    ldrb r0, [r10, #0x1a]
    mov r3, #4
    and r2, r0, #0xf
    mov r1, r0
    mvn r0, r2
    and r0, r0, #0xff
    and r0, r1, r0
    strb r0, [r10, #0x1a]
    mov r0, #0
    strb r2, [sp, #0x14]
    strb r0, [sp, #0x15]
    strb r0, [sp, #0x16]
    strb r0, [sp, #0x17]
    str r5, [sp]
    str r0, [sp, #4]
    ldr r0, [r10, #0x2c]
    ldr r1, [pc, #0x90]
    add r2, sp, #0x14
    bl ARM7i_03040FE0
    cmp r0, #0
    bne _L03040f84
_L03040f58:
    and r1, sb, #0x10
    movs r1, r1, asr #4
    beq _L03040f84
    ldrb r1, [r10, #0x1b]
    ldrb r0, [r10, #0x2b]
    and r0, r1, r0
    tst r0, #1
    moveq r0, #0
    beq _L03040f84
    mov r0, r10
    bl ARM7i_Close_02FB0F30
_L03040f84:
    cmp r0, #0
    bne _L03040fb0
    ldr r1, [r10, #0x2f4]
    cmp r1, #0
    moveq r1, #0
    streq r1, [sp, #0x18]
    ldr r1, [sp, #0x18]
    cmp r1, #0
    bne _L03040fb0
_L03040fa8:
    cmp r7, #0
    beq _L03040dac
_L03040fb0:
    cmp r0, #0
    ldreq r0, [sp, #0x18]
    cmpeq r0, #0
    bne _L03040fc8
    ldr r0, [r10, #0x2c]
    bl ARM7i_Call_03041288
_L03040fc8:
    mov r0, #0
    add sp, sp, #0x1c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x00000259 /* literal loaded at 0x03040d84 */
    dcd 0x00000402 /* literal loaded at 0x03040d88, 0x03040f44 */
}
#endif

#if ARM7I_FUNCTION == 0x03041200
#pragma thumb off
extern void func_037c5794(void);
extern void func_037c57e8(void);
/* rom: 0x03041200; 100 bytes; arm. */
asm void ARM7I_03041200(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    ldr r5, [pc, #0x50]
    ldr r1, [r0, #0x40]
    ldr r7, [r0, #0x3c]
    mov r8, #0
    cmp r1, #0
    mov r0, r5
    mvnlt r8, #0
    ldr r6, [r7, #8]
    bl func_037c5794
    ldr r4, [pc, #0x30]
    mov r0, r5
    ldr r1, [r4]
    str r1, [r7]
    str r7, [r4]
    bl func_037c57e8
    ldr r2, [r4, #0x5c]
    mov r0, r6
    mov r1, r8
    mov lr, pc
    bx r2
    ldmia sp!, {r4, r5, r6, r7, r8, lr}
    bx lr
    dcd 0x03046d94 /* literal loaded at 0x03041204 */
    dcd 0x03046d90 /* literal loaded at 0x03041228 */
}
#endif

#if ARM7I_FUNCTION == 0x030420d4
#pragma thumb off
extern void ARM7I_02FAC258(void);
extern void ARM7i_02FABDF4(void);
extern void ARM7i_02FABE50(void);
extern void ARM7i_02FABFFC(void);
extern void ARM7i_02FAC0A4(void);
extern void ARM7i_02FAC7F8(void);
extern void ARM7i_02FADCF4(void);
extern void ARM7i_02FADFA0(void);
extern void ARM7i_03041668(void);
extern void ARM7i_GetWord08_03041784(void);
extern void ARM7i_GetWord10_0304177C(void);
extern void ARM7i_Transfer08To10(void);
extern void ARM7i_Gap_02FAB184(unsigned char*, unsigned short);
extern void ARM7i_Gap_02FAC118(unsigned char*, unsigned int);
extern void ARM7i_Gap_02FAC130(unsigned char*, int, const void*);
extern void ARM7i_Gap_02FAC164(unsigned char*, unsigned int);
extern void ARM7i_Gap_02FAC16C(unsigned char*, unsigned char);
extern void func_02fac184(void);
extern void ARM7i_Gap_02FAC7E0(void*, unsigned int);
extern void ARM7i_Gap_02FAC7E4(void*, unsigned char, unsigned char, unsigned char, const unsigned char*);
extern void ARM7i_Gap_02FAC7E8(void*, const void*);
extern void ARM7i_Gap_02FAD824(unsigned char*, unsigned char);
extern void ARM7i_Gap_02FAD83C(void*);
extern void func_02fad840(void);
extern void func_037c5794(void);
extern void func_037c57e8(void);
extern void func_037c75d4(void);
extern void func_037c7668(void);
/* rom: 0x030420d4; 1360 bytes; arm. */
asm void ARM7I_030420D4(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x18
    mov r8, r1
    mov sb, r0
    mov r0, r8
    mov r7, #0
    mov r10, #1
    bl ARM7i_GetWord08_03041784
    cmp r0, #2
    bhs _L03042118
    ldr r1, [sb, #0x18]
    mov r0, r8
    add r1, r1, #1
    str r1, [sb, #0x18]
    bl ARM7i_03041668
    sub r0, r10, #2
    b _L0304260c
_L03042118:
    mov r0, r8
    bl ARM7i_GetWord10_0304177C
    mov r11, #2
    ldrh r4, [r0]
    mov r0, r8
    mov r1, r11
    bl ARM7i_Transfer08To10
    cmp r0, #0
    beq _L03042158
    ldr r1, [sb, #0x18]
    mov r0, r8
    add r1, r1, #1
    str r1, [sb, #0x18]
    bl ARM7i_03041668
    sub r0, r11, #3
    b _L0304260c
_L03042158:
    mov r0, r8
    bl ARM7i_GetWord10_0304177C
    mov r6, r0
    mov r0, r8
    bl ARM7i_GetWord08_03041784
    ldr r1, [pc, #0x4a4]
    mov r5, r0
    ldr r0, [r1]
    cmp r4, #0x35
    add r0, r0, #1
    str r0, [r1]
    bgt _L030421ac
    cmp r4, #0x35
    bge _L03042534
    cmp r4, #0xe
    bgt _L030421a0
    beq _L0304224c
    b _L030425e8
_L030421a0:
    cmp r4, #0x1c
    beq _L0304226c
    b _L030425e8
_L030421ac:
    ldr r0, [pc, #0x468]
    cmp r4, r0
    bgt _L0304220c
    sub r0, r0, #0x16
    subs r0, r4, r0
    bmi _L03042200
    add r0, pc, r0, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    /* 23 halfword switch offsets from 0x030421d4, with original alignment. */
    dcd 0x00dc00b4
    dcd 0x01a40140
    dcd 0x01cc0294
    dcd 0x023c01e8
    dcd 0x02740184
    dcd 0x041402a8
    dcd 0x041402cc
    dcd 0x030402e8
    dcd 0x04140318
    dcd 0x037c0414
    dcd 0x04140344
    dcd 0x03920394
_L03042200:
    cmp r4, #0x3e
    beq _L030425c8
    b _L030425e8
_L0304220c:
    add r0, r10, #0xf000
    cmp r4, r0
    bne _L030425e8
    cmp r5, #1
    movlo r7, #0xe
    blo _L030425f8
    ldrsb r1, [r6]
    sub r0, r11, #3
    cmp r1, r0
    moveq r1, r0
    ldrne r0, [pc, #0x3e4]
    ldrne r1, [r0, r1, lsl #2]
    ldr r0, [sb, #0x14]
    bl ARM7i_Gap_02FAC118
_L03042244:
    mov r7, #0
    b _L030425f8
_L0304224c:
    cmp r5, #4
    movlo r7, #0xe
    blo _L030425f8
    ldr r0, [sb, #0x14]
    ldrsb r1, [r6, #1]
    add r2, r6, #2
    bl ARM7i_Gap_02FAC130
    b _L030425f8
_L0304226c:
    cmp r5, #1
    movlo r7, #0xe
    blo _L030425f8
    ldr r0, [sb, #0x14]
    ldrb r1, [r6]
    bl ARM7i_Gap_02FAC16C
    b _L030425f8
    cmp r5, #0xc
    movlo r7, #0xe
    blo _L030422ac
    str r10, [sb]
    ldr r0, [sb, #0x14]
    ldrb r2, [r6, #6]
    ldr r3, [r6, #8]
    mov r1, r6
    bl ARM7i_02FABDF4
_L030422ac:
    b _L03042380
    cmp r5, #0x14
    movlo r7, #0xe
    blo _L03042310
    add r0, r6, #2
    add r1, sb, #0x20
    mov r2, #6
    bl func_037c7668
    ldrh r1, [r6, #0xa]
    add r0, r6, #0x13
    str r1, [sp]
    ldr r1, [r6, #0xc]
    add r2, r6, #2
    str r1, [sp, #4]
    ldrb r1, [r6, #0x10]
    str r1, [sp, #8]
    ldrb r1, [r6, #0x11]
    str r1, [sp, #0xc]
    ldrb r1, [r6, #0x12]
    str r1, [sp, #0x10]
    str r0, [sp, #0x14]
    ldr r0, [sb, #0x14]
    ldrh r1, [r6]
    ldrh r3, [r6, #8]
    bl ARM7i_02FABE50
_L03042310:
    b _L03042380
    cmp r5, #0xb
    movlo r7, #0xe
    blo _L03042354
    mov r1, r7
    add r0, sb, #0x20
    mov r2, #6
    bl func_037c75d4
    add r0, r6, #0xa
    str r0, [sp]
    ldrh r0, [r6]
    add r2, r6, #2
    str r0, [sp, #4]
    ldr r0, [sb, #0x14]
    ldrb r1, [r6, #8]
    ldrb r3, [r6, #9]
    bl ARM7i_02FABFFC
_L03042354:
    b _L03042380
    cmp r5, #2
    movlo r7, #0xe
    blo _L030425f8
    ldr r0, [sb, #0x14]
    ldrb r1, [r6]
    ldrb r2, [r6, #1]
    bl ARM7i_02FAC0A4
    b _L030425f8
    cmp r5, #0x10
    movls r7, #0xe
_L03042380:
    str r8, [sp]
    ldr r0, [sb, #0x14]
    mov r1, r4
    mov r2, r6
    mov r3, r5
    bl ARM7i_02FAC7F8
    mov r10, #0
    b _L030425f8
    cmp r5, #4
    movlo r7, #0xe
    blo _L030425f8
    ldr r0, [sb, #0x14]
    ldr r1, [r6]
    bl ARM7i_Gap_02FAC164
    b _L030425f8
    cmp r5, #4
    movlo r7, #0xe
    blo _L0304240c
    add r0, sb, #0x2c
    bl func_037c5794
    ldrb r1, [r6, #3]
    add r0, sb, #0x2c
    add r1, sb, r1, lsl #1
    strh r7, [r1, #8]
    ldrb r1, [r6, #3]
    ldrb r2, [sb, #0x10]
    mvn r1, r10, lsl r1
    and r1, r1, #0xff
    and r1, r2, r1
    strb r1, [sb, #0x10]
    bl func_037c57e8
    ldr r0, [sb, #0x14]
    ldrb r1, [r6, #3]
    mov r2, r7
    bl ARM7i_02FADCF4
_L0304240c:
    b _L03042380
    cmp r5, #8
    movlo r7, #0xe
    blo _L030425f8
    ldrsb r1, [r6]
    sub r0, r1, #1
    rsb r0, r0, r0, lsl #3
    add r0, r0, #8
    cmp r5, r0
    movlo r7, #0xe
    blo _L030425f8
    ldr r0, [sb, #0x14]
    add r2, r6, #1
    bl func_02fac184
    b _L030425f8
    str r8, [sp]
    ldr r0, [sb, #0x14]
    mov r1, r4
    mov r2, r6
    mov r3, r5
    bl ARM7i_02FAC7F8
    mov r10, r7
    b _L030425f8
    ldrb r0, [r6, #2]
    cmp r0, #1
    cmpne r0, #2
    movne r7, #0
    b _L030425f8
    add r0, r5, #3
    bic r0, r0, #3
    cmp r0, #0xd8
    movlo r7, #0xe
    blo _L030425f8
    ldr r0, [sb, #0x14]
    mov r1, r6
    bl ARM7I_02FAC258
    b _L030425f8
    cmp r5, #4
    movlo r7, #0xe
    blo _L030424b8
    ldr r0, [sb, #0x14]
    ldr r1, [r6]
    bl ARM7i_Gap_02FAC7E0
_L030424b8:
    b _L03042380
    cmp r5, #0x14
    movlo r7, #0xe
    blo _L030425f8
    ldr r0, [sb, #0x14]
    mov r1, r6
    bl func_02fad840
    b _L030425f8
    mov r0, sb
    mov r1, r8
    bl ARM7i_02FADFA0
    mov r7, r0
    b _L030425f8
    cmp r5, #0x42
    movlo r7, #0xe
    blo _L030425f8
    add r0, r6, #3
    str r0, [sp]
    ldr r0, [sb, #0x14]
    ldrb r1, [r6]
    ldrb r2, [r6, #1]
    ldrb r3, [r6, #2]
    bl ARM7i_Gap_02FAC7E4
    b _L030425f8
    cmp r5, #0x27
    movlo r7, #0xe
    blo _L030425f8
    ldr r0, [sb, #0x14]
    mov r1, r6
    bl ARM7i_Gap_02FAC7E8
    b _L030425f8
_L03042534:
    cmp r5, #2
    movlo r7, #0xe
    blo _L030425f8
    ldr r0, [sb, #0x14]
    ldrh r1, [r6]
    bl ARM7i_Gap_02FAB184
    b _L030425f8
    cmp r5, #1
    movlo r7, #0xe
    blo _L03042564
    ldr r0, [sb, #0x14]
    bl ARM7i_Gap_02FAD83C
_L03042564:
    b _L03042380
    cmp r5, #0xa
    movlo r7, #0xe
    blo _L030425f8
    ldrb r0, [r6]
    cmp r0, #1
    addeq r2, r6, #2
    moveq r1, #8
    beq _L0304258c
    b _L030425a4
_L0304258c:
    ldrb r0, [r6, #1]
    sub r0, r0, #1
    mul r1, r0, r1
    add r0, r1, #0xa
    cmp r5, r0
    bhs _L030425b8
_L030425a4:
    mov r7, #0xe
    b _L030425f8
_L030425ac:
    add r0, r7, #1
    add r2, r2, #8
    and r7, r0, #0xff
_L030425b8:
    ldrb r0, [r6, #1]
    cmp r7, r0
    blo _L030425ac
    b _L03042244
_L030425c8:
    cmp r5, #5
    movlo r7, #0xe
    blo _L030425f8
    ldr r1, [r6]
    ldr r0, [sb, #0x14]
    and r1, r1, #0xff
    bl ARM7i_Gap_02FAD824
    b _L03042244
_L030425e8:
    ldr r0, [sb, #0x1c]
    mvn r7, #0
    add r0, r0, #1
    str r0, [sb, #0x1c]
_L030425f8:
    cmp r10, #0
    beq _L03042608
    mov r0, r8
    bl ARM7i_03041668
_L03042608:
    mov r0, r7
_L0304260c:
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x03045d28 /* literal loaded at 0x0304216c */
    dcd 0x00001017 /* literal loaded at 0x030421ac */
    dcd 0x02fcb904 /* literal loaded at 0x03042234 */
}
#endif

#if ARM7I_FUNCTION == 0x0304279c
#pragma thumb off
extern void ARM7I_02FAEB00(void);
extern void ARM7i_GetWord10_0304177C(void);
extern unsigned int ARM7i_Gap_02FABE3C(const unsigned char*);
extern void func_037c5794(void);
extern void func_037c57e8(void);
extern void func_037c75d4(void);
/* rom: 0x0304279c; 244 bytes; arm. */
asm void ARM7I_0304279C(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #0x40
    mov sb, r0
    mov r0, r1
    mov r7, r3
    mov r8, r2
    mov r6, #0
    mov r4, #0x800
    bl ARM7i_GetWord10_0304177C
    cmp r7, #0xff
    mov r5, r0
    moveq r0, r4, lsl #0x18
    ldreqh r2, [r5, #0x16]
    andeq r1, r4, #0xff00
    moveq r0, r0, lsr #0x10
    orreq r0, r0, r1, lsr #8
    moveq r0, r0, lsl #0x10
    cmpeq r2, r0, lsr #16
    bne _L030427f4
    add r0, r5, #0x18
    bl ARM7i_Gap_02FABE3C
    mov r7, r0
_L030427f4:
    cmp r7, #8
    ldrlo r0, [pc, #0x88]
    andlo r1, r7, #7
    ldrlob r6, [r0, r1]
    cmp r8, #0
    moveq r0, r7, lsl #0x1d
    moveq r0, r0, lsr #0x1b
    ldreqb r1, [r5, #1]
    andeq r0, r0, #0xff
    orreq r0, r1, r0
    streqb r0, [r5, #1]
    add r0, sb, #0x2c
    bl func_037c5794
    ldrb r4, [sb, #0x10]
    add r0, sb, #0x2c
    bl func_037c57e8
    mov r0, #1
    tst r4, r0, lsl r6
    bne _L03042878
    add r4, sp, #0
    mov r1, #0
    mov r0, r4
    mov r2, #0x3f
    bl func_037c75d4
    ldr r3, [pc, #0x30]
    mov r2, #0xff
    mov r0, sb
    mov r1, r4
    strb r6, [sp, #0x38]
    strb r7, [sp, #0x3e]
    str r3, [sp, #8]
    strb r2, [sp, #0x3d]
    bl ARM7I_02FAEB00
_L03042878:
    mov r0, r6
    add sp, sp, #0x40
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    bx lr
    dcd 0x02fcb8fc /* literal loaded at 0x030427f8 */
    dcd 0x00001388 /* literal loaded at 0x03042854 */
}
#endif

#if ARM7I_FUNCTION == 0x03042938
#pragma thumb off
extern void ARM7i_03042A1C(void);
extern void func_037c75d4(void);
extern void func_037c7668(void);
/* rom: 0x03042938; 228 bytes; arm. */
asm void ARM7I_03042938(void)
{
    stmfd sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r4, [pc, #0xcc]
    mov sb, #0
    mov r8, r0
    mov r7, r1
    mov r6, r2
    mov r0, r4
    mov r1, sb
    mov r2, #0x208
    bl func_037c75d4
    ldr r0, [pc, #0xac]
    ldr r0, [r0]
    cmp r0, #0
    subne r0, sb, #1
    bne _L03042a08
    mov r0, #0xe
    mov r5, r6
    str r0, [sp, #4]
    add r10, sp, #4
    add r11, sp, #0
    add sb, sb, #8
    b _L030429fc
_L03042990:
    mov r2, r5
    cmp r5, #0x1f8
    movhs r2, #0x1f8
    str r2, [sp]
    mov r0, r10
    mov r1, r4
    mov r2, #4
    bl func_037c7668
    ldr r1, [pc, #0x60]
    mov r0, r11
    mov r2, #4
    bl func_037c7668
    sub r0, r6, r5
    ldr r2, [sp]
    add r0, r7, r0
    add r1, r4, sb
    bl func_037c7668
    ldr r1, [sp]
    mov r0, r8
    add r2, sb, r1
    mov r1, r4
    bl ARM7i_03042A1C
    cmp r0, #0
    mvnne r0, #0
    bne _L03042a08
    ldr r0, [sp]
    sub r5, r5, r0
_L030429fc:
    cmp r5, #0
    bne _L03042990
    mov r0, #0
_L03042a08:
    ldmia sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x03045f88 /* literal loaded at 0x0304293c */
    dcd 0x03045d2c /* literal loaded at 0x03042960 */
    dcd 0x03045f8c /* literal loaded at 0x030429b0 */
}
#endif

#if ARM7I_FUNCTION == 0x03042af8
#pragma thumb off
extern void ARM7i_03042A1C(void);
extern void func_037c75d4(void);
extern void func_037c7668(void);
/* rom: 0x03042af8; 264 bytes; arm. */
asm void ARM7I_03042AF8(void)
{
    stmfd sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r4, [pc, #0xec]
    mov sb, #0
    mov r8, r0
    mov r7, r2
    str r1, [sp, #8]
    mov r5, #3
    mov r0, r4
    mov r1, sb
    mov r2, #0x20c
    mov r6, r3
    str r5, [sp, #4]
    bl func_037c75d4
    ldr r0, [pc, #0xc0]
    ldr r0, [r0]
    cmp r0, #0
    subne r0, sb, #1
    bne _L03042be8
    mov r5, r6
    add r10, sp, #4
    add r11, sp, #8
    add sb, sb, #0xc
    b _L03042bdc
_L03042b54:
    mov r0, r5
    cmp r5, #0x1f4
    movhs r0, #0x1f4
    str r0, [sp]
    mov r0, r10
    mov r1, r4
    mov r2, #4
    bl func_037c7668
    ldr r1, [pc, #0x7c]
    mov r0, r11
    mov r2, #4
    bl func_037c7668
    ldr r1, [pc, #0x70]
    add r0, sp, #0
    mov r2, #4
    bl func_037c7668
    sub r0, r6, r5
    ldr r2, [sp]
    add r0, r7, r0
    add r1, r4, sb
    bl func_037c7668
    ldr r1, [sp]
    mov r0, r8
    add r2, sb, r1
    mov r1, r4
    bl ARM7i_03042A1C
    cmp r0, #0
    mvnne r0, #0
    bne _L03042be8
    ldr r1, [sp]
    ldr r0, [sp, #8]
    sub r5, r5, r1
    add r0, r0, r1
    str r0, [sp, #8]
_L03042bdc:
    cmp r5, #0
    bne _L03042b54
    mov r0, #0
_L03042be8:
    ldmia sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x03046190 /* literal loaded at 0x03042afc */
    dcd 0x03045d2c /* literal loaded at 0x03042b2c */
    dcd 0x03046194 /* literal loaded at 0x03042b74 */
    dcd 0x03046198 /* literal loaded at 0x03042b84 */
}
#endif

#if ARM7I_FUNCTION == 0x03043a20
#pragma thumb off
extern void ARM7I_02FC2288(void);
extern void ARM7i_02FC21E0(void);
extern void ARM7i_02FC49BC(void);
extern void ARM7i_03043CF8(void);
extern void ARM7i_Call67BC_02FC2258(void);
extern void ARM7i_Call_02FC464C(void);
extern void ARM7i_Clear4824Bit8_02FC4664(void);
extern void ARM7i_DisableIme_02FC1268(void);
extern void ARM7i_Set4808_02FC4AB8(void);
extern void ARM7i_SetBits34_02FC4AEC(void);
extern void ARM7i_Setup4804_02FC43FC(void);
extern void func_037c55cc(void);
extern void func_037c56fc(void);
/* rom: 0x03043a20; 404 bytes; arm. */
asm void ARM7I_03043A20(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov r8, r0
    mov r10, r1
    mov sb, r2
    mov r11, #1
    ldr r5, [pc, #0x154]
    mov r7, #0
    ldr r4, [pc, #0x150]
    bl ARM7i_DisableIme_02FC1268
    ldr r1, [pc, #0x14c]
    ldr r2, [pc, #0x14c]
    str r8, [r1]
    ldr r6, [pc, #0x148]
    mov r1, r7
    str r1, [r6, #0x2c]
    str r10, [r2]
    ldr r2, [r6, #0x10]
    mov r8, r0
    cmp r2, #0
    bne _L03043a88
    str r10, [r5]
    ldr r3, [r4, #8]
    ldr r0, [pc, #0x124]
    mov r2, r1
    str r1, [r3, #0x34]
    bl func_037c56fc
_L03043a88:
    ldr r0, [r5]
    bl ARM7i_Set4808_02FC4AB8
    ldr r1, [pc, #0x110]
    ldrh r0, [r1]
    strh r8, [r1]
    bl ARM7i_Call_02FC464C
    mov r0, #0xfa0
    bl ARM7i_02FC21E0
    str r11, [r6, #4]
    ldr r0, [r4, #8]
    ldrsh r0, [r0, #0x30]
    cmp r0, #0
    beq _L03043ac4
    mov r0, sb
    b _L03043ad0
_L03043ac4:
    ldr r0, [pc, #0xe0]
    ldr r0, [r0]
    mul r0, sb, r0
_L03043ad0:
    bl ARM7i_03043CF8
    ldr r0, [r4, #8]
    ldr r0, [r0, #0x34]
    tst r0, #0x800
    beq _L03043aec
    str r7, [r6, #4]
    b _L03043b60
_L03043aec:
    ldr r0, [pc, #0xb0]
    mov r1, r7
    mov r2, #1
    bl func_037c55cc
    str r7, [r6, #4]
    ldr r1, [r4, #8]
_L03043b04:
    ldr r0, [r6, #0x2c]
    cmp r0, #0
    bne _L03043b1c
    ldr r0, [r1, #0x34]
    cmp r0, #0
    beq _L03043b04
_L03043b1c:
    ldr r0, [r1, #0x34]
    cmp r0, #0
    beq _L03043b2c
    b _L03043b60
_L03043b2c:
    bl ARM7i_Setup4804_02FC43FC
    ldr r0, [pc, #0x78]
    mov r1, #0
    mov r2, #1
    bl ARM7i_02FC49BC
    ldr r0, [r4, #8]
    ldr r0, [r0, #0x38]
    and r0, r0, #0x1e00
    mov r0, r0, lsr #1
    cmp r0, #0x400
    beq _L03043b64
    mov r0, #0x800
    bl ARM7i_SetBits34_02FC4AEC
_L03043b60:
    bl ARM7I_02FC2288
_L03043b64:
    bl ARM7i_Call67BC_02FC2258
    bl ARM7i_DisableIme_02FC1268
    ldr r2, [pc, #0x34]
    str r7, [r5]
    ldrh r1, [r2]
    strh r0, [r2]
    bl ARM7i_Clear4824Bit8_02FC4664
    ldr r0, [r4, #8]
    ldr r0, [r0, #0x34]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x037fc4b8 /* literal loaded at 0x03043a34 */
    dcd 0x02fcc1c4 /* literal loaded at 0x03043a3c */
    dcd 0x037fc4b4 /* literal loaded at 0x03043a44 */
    dcd 0x037fc4b0 /* literal loaded at 0x03043a48 */
    dcd 0x02fdd2a0 /* literal loaded at 0x03043a50 */
    dcd 0x02fdd304 /* literal loaded at 0x03043a78, 0x03043aec */
    dcd 0x04000208 /* literal loaded at 0x03043a90, 0x03043b6c */
    dcd 0x037fc4bc /* literal loaded at 0x03043ac4 */
    dcd 0xf9ff0008 /* literal loaded at 0x03043b30 */
}
#endif
