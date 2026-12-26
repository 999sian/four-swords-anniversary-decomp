/* Static ARM7 instruction source; literal slots retain their runtime layout. */

#if ARM7_FUNCTION == 1
extern void FUN_02f970a4(void);
extern void FUN_02f97f2c(void);
extern void FUN_037c072c(void);
extern void FUN_037c27d8(void);
extern void FUN_037c2800(void);
extern void FUN_037c3974(void);
extern void OS_CancelAlarm(void);
extern void OS_SetAlarm(void);
// rom: 0x037c1d58 FUN_037c1d58
asm void FUN_037c1d58(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x3c
    ldr r0, [pc, #0x49c]
    ldr r2, [pc, #0x49c]
    ldr r3, [r0]
    mov r1, #1
    add r0, r3, #0x600
    ldrh r4, [r0, #0x94]
    add r6, r3, #0x344
    strh r1, [r2]
    ldrh r1, [r6, #0xc]
    add r0, r3, #0xdc
    cmp r1, #0
    add r7, r0, #0x400
    ldreqh r0, [r2, #0x44]
    and r4, r4, #1
    streqh r0, [r2, #0x4a]
    ldr r0, [pc, #0x468]
    sub r0, r0, #4
    str r0, [sp, #0x24]
    ldr r0, [pc, #0x45c]
    sub r11, r0, #0x70
    add r0, r0, #0x1b4
    str r0, [sp, #0x28]
    ldr r0, [pc, #0x450]
    sub r0, r0, #0x154
    str r0, [sp, #0x14]
    ldr r0, [pc, #0x440]
    sub r0, r0, #0x44
    str r0, [sp, #0x10]
    ldr r0, [pc, #0x43c]
    sub r0, r0, #0x29
    str r0, [sp, #0x2c]
    ldr r0, [pc, #0x430]
    add r0, r0, #0x3d
    str r0, [sp, #0x30]
    ldr r0, [pc, #0x428]
    sub r0, r0, #0x24
    str r0, [sp, #0x34]
    ldr r0, [pc, #0x418]
    add r0, r0, #0x710
    str r0, [sp, #0x38]
L_037c1e00:
    ldr r0, [sp, #0x10]
    ldrh sb, [r7, #4]
    ldrh r10, [r0]
    cmp sb, r10
    beq L_037c218c
    ldr r0, [pc, #0x3f0]
    ldr r1, [sp, #0x14]
    ldrh r0, [r0, #0x60]
    ldrh r3, [r1]
    ldr r1, [pc, #0x3e0]
    ldrh r2, [r1, #0x60]
    ldr r1, [sp, #0x14]
    cmp r0, r2
    ldrh r1, [r1]
    movhi r0, r1, lsl #0xc
    orrhi r0, r0, r2, lsr #4
    strhi r0, [sp, #4]
    movls r1, r3, lsl #0xc
    orrls r0, r1, r0, lsr #4
    strls r0, [sp, #4]
    ldr r0, [sp, #0x2c]
    cmp sb, r0
    blo L_037c1e6c
    ldr r0, [pc, #0x3b0]
    cmp sb, r0
    bhi L_037c1e6c
    bl FUN_02f970a4
L_037c1e6c:
    mov r0, sb, lsl #1
    str r0, [sp, #0x18]
    add r0, r0, #0x4000
    add r8, r0, #0x4800000
    add r0, r8, #2
    bl FUN_037c27d8
    mov r5, r0
    add r0, r5, #2
    bl FUN_037c27d8
    str r0, [sp, #0x1c]
    add r0, r0, #4
    bl FUN_037c27d8
    str r0, [sp, #0x20]
    add r0, r8, #0xe
    bl FUN_037c27d8
    str r0, [sp, #0xc]
    ldr r0, [sp, #0x18]
    ldrh r1, [r5]
    add r0, r0, #0x4800000
    add r2, r0, #0x4000
    mov r1, r1, lsl #1
    and r1, r1, #0x400
    ldrh r0, [r2]
    mov r1, r1, lsl #0x10
    orr r0, r0, r1, lsr #16
    strh r0, [r2]
    ldr r1, [sp, #4]
    ldr r0, [sp, #0x1c]
    strh r1, [r0]
    ldr r0, [sp, #0x20]
    ldrh r1, [r0]
    add r0, r1, sb, lsl #1
    add r0, r0, #0xf
    mov r0, r0, lsr #2
    mov sb, r0, lsl #1
    cmp sb, #0xfb0
    ldrhsh r0, [r6, #0x9a]
    subhs sb, sb, r0, lsr #1
    ldr r0, [sp, #0x30]
    cmp r1, r0
    ldrhi r0, [pc, #0x308]
    movhi sb, r10
    strhih r0, [r8]
    ldrhih r0, [r6, #0xb4]
    addhi r0, r0, #1
    strhih r0, [r6, #0xb4]
    bhi L_037c1fb0
    cmp r4, #0
    cmpne sb, r10
    beq L_037c1fb0
    ldr r3, [sp, #0x34]
    mov r2, sb, lsl #1
    add r0, r2, #0x4000
    add r0, r0, #0x4800000
    cmp r0, r3
    ldrloh r0, [r0, #6]
    add r2, r2, #0x4800000
    add r2, r2, #0x4000
    ldrhsh r3, [r6, #0x9a]
    andlo r0, r0, #0xff
    subhs r0, r0, r3
    ldrh r2, [r2]
    ldrhsh r0, [r0, #6]
    tst r2, #0x7c00
    bne L_037c1f88
    cmp r0, #0xa
    cmpne r0, #0x14
    bne L_037c1f88
    ldr r0, [sp, #0x38]
    cmp r1, r0
    bls L_037c1fb0
L_037c1f88:
    ldrh r0, [r6, #0xb4]
    ldr r1, [pc, #0x288]
    add r0, r0, #1
    strh r0, [r6, #0xb4]
    mov r0, r10, lsl #0x10
    strh r1, [r8]
    mov r0, r0, lsr #0x10
    strh r0, [r7, #4]
    strh r0, [r5]
    b L_037c218c
L_037c1fb0:
    ldrh r0, [r8]
    and r0, r0, #0xf
    cmp r0, #0xc
    bne L_037c2128
    add r0, r8, #0xc
    bl FUN_037c27d8
    ldrh r0, [r0]
    str r0, [sp, #8]
    add r0, r8, #0x22
    bl FUN_037c27d8
    ldrh r10, [r0]
    ldrh r0, [r7]
    cmp r0, r10
    bne L_037c2010
    ldr r0, [sp, #8]
    tst r0, #0x800
    ldrne r0, [pc, #0x20c]
    ldrne r1, [r0]
    ldrne r0, [r1, #0x580]
    addne r0, r0, #1
    strne r0, [r1, #0x580]
    ldrne r0, [pc, #0x210]
    strneh r0, [r8]
    bne L_037c20fc
L_037c2010:
    ldr r0, [pc, #0x1ec]
    ldr r0, [r0]
    add r1, r0, #0x300
    ldrh r2, [r1, #0x3a]
    mov r2, r2, lsl #0x18
    movs r2, r2, lsr #0x1f
    ldreqh r1, [r1, #0x4c]
    cmpeq r1, #0x40
    bne L_037c20fc
    ldrh r1, [r11]
    cmp r1, #0
    beq L_037c20d4
    ldr r1, [pc, #0x1c4]
    ldrh r1, [r1]
    tst r1, #0x8000
    bne L_037c2060
    ldr r1, [sp, #0x24]
    ldrh r1, [r1]
    tst r1, #0x8000
    bne L_037c20d4
L_037c2060:
    add r0, r0, #0x264
    add r0, r0, #0x400
    bl OS_CancelAlarm
    ldr r0, [sp, #0xc]
    mov r3, #0
    ldrh r1, [r0]
    ldr r0, [pc, #0x1a0]
    mov r2, #0x3e8
    umull ip, r8, r1, r0
    mov r0, r3
    mla r8, r1, r0, r8
    mov r0, ip, lsr #6
    ldr r1, [pc, #0x188]
    mov ip, r3
    mla r8, ip, r1, r8
    mov r1, r8, lsr #6
    orr r0, r0, r8, lsl #26
    bl FUN_037c3974
    mov r2, #0
    str r2, [sp]
    mov r2, r1
    mov r1, r0
    ldr r0, [pc, #0x144]
    ldr r3, [pc, #0x160]
    ldr r0, [r0]
    add r0, r0, #0x264
    add r0, r0, #0x400
    bl OS_SetAlarm
    b L_037c20fc
L_037c20d4:
    ldr r1, [pc, #0x140]
    ldr r0, [pc, #0x138]
    mov r10, r1
    strh r1, [r0]
    ldr r0, [sp, #0x28]
    strh r1, [r0]
    ldr r0, [pc, #0x11c]
    strh r1, [r0]
    mov r0, r1
    strh r0, [r8]
L_037c20fc:
    strh r10, [r7]
    bl FUN_037c2800
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    tst r0, #1
    ldrne r0, [pc, #0xec]
    ldrne r1, [r0]
    ldrne r0, [r1, #0x5ac]
    addne r0, r0, #1
    strne r0, [r1, #0x5ac]
    b L_037c2178
L_037c2128:
    cmp r0, #0xd
    bne L_037c2178
    ldr r0, [pc, #0xcc]
    ldr r0, [r0]
    add r0, r0, #0x300
    ldrh r1, [r0, #0x3a]
    mov r1, r1, lsl #0x18
    movs r1, r1, lsr #0x1f
    ldreqh r0, [r0, #0x4c]
    cmpeq r0, #0x40
    bne L_037c2178
    ldrh r0, [r11]
    cmp r0, #0
    beq L_037c2170
    ldr r0, [pc, #0xa4]
    ldrh r0, [r0]
    tst r0, #0x8000
    bne L_037c2178
L_037c2170:
    ldr r0, [pc, #0xa4]
    strh r0, [r8]
L_037c2178:
    mov r0, sb, lsl #0x10
    mov r0, r0, lsr #0x10
    strh r0, [r7, #4]
    strh r0, [r5]
    b L_037c1e00
L_037c218c:
    cmp r4, #0
    beq L_037c21d8
    ldr r5, [pc, #0x8c]
    ldrh r4, [r5]
    bl FUN_037c2800
    mov r0, r0, lsl #0x10
    movs r1, r0, lsr #0x10
    beq L_037c21d8
    ldrh r0, [r5]
    cmp r4, r0
    bne L_037c21d8
    tst r1, #2
    beq L_037c21c8
    mov r0, #0x80
    b L_037c21d4
L_037c21c8:
    tst r1, #1
    beq L_037c21d8
    mov r0, #0x100
L_037c21d4:
    bl FUN_02f97f2c
L_037c21d8:
    ldr r0, [pc, #0x4c]
    ldrh r1, [r0]
    ldrh r0, [r0, #-6]
    cmp r1, r0
    beq L_037c21f8
    mov r0, #0
    mov r1, #0xf
    bl FUN_037c072c
L_037c21f8:
    add sp, sp, #0x3c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x0380fff4 // literal loaded at 0x037c2130
    dcd 0x04808010 // literal loaded at 0x037c1d64
    dcd 0x04808098 // literal loaded at 0x037c2160
    dcd 0x0480824e // literal loaded at 0x037c20ec
    dcd 0x000008ef // literal loaded at 0x037c1e5c
    dcd 0x04805f7e // literal loaded at 0x037c20d8
    dcd 0x0000ffff // literal loaded at 0x037c2170
    dcd 0x000082ea // literal loaded at 0x037c2090
    dcd 0x02f96fb8 // literal loaded at 0x037c20bc
    dcd 0x04808054 // literal loaded at 0x037c2194
    dcd 0x0480805a // literal loaded at 0x037c21d8
}
#endif

#if ARM7_FUNCTION == 2
extern void FUN_02f970a4(void);
extern void FUN_02f97f2c(void);
extern void FUN_037c072c(void);
extern void FUN_037c0a98(void);
extern void FUN_037c0b18(void);
extern void FUN_037c27d8(void);
extern void FUN_037c2f00(void);
extern void arm7_arm_02f9f230(void);
extern void arm7_arm_02f9f3c0(void);
extern void arm7_arm_02f9f56c(void);
extern void arm7_arm_02f9f640(void);
// rom: 0x037c2a70 FUN_037c2a70
asm void FUN_037c2a70(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r5, [pc, #0x2e4]
    ldr r11, [pc, #0x2e4]
    ldr r4, [r5]
    add r0, r4, #0xdc
    add r6, r0, #0x400
L_037c2a88:
    ldrh r7, [r11]
    ldrh r0, [r6, #4]
    cmp r7, r0
    beq L_037c2d58
    ldr r0, [pc, #0x2c8]
    cmp r7, r0
    blo L_037c2aa8
    bl FUN_02f970a4
L_037c2aa8:
    mov r7, r7, lsl #1
    add r0, r7, #0x4000
    add r8, r0, #0x4800000
    add r0, r8, #2
    bl FUN_037c27d8
    add r1, r7, #0x4800000
    add r1, r1, #0x4000
    ldrh r2, [r1]
    ldr r1, [pc, #0x29c]
    ldrh r7, [r0]
    cmp r2, r1
    streqh r7, [r11]
    beq L_037c2a88
    add r0, r8, #8
    bl FUN_037c27d8
    ldrh r1, [r0]
    mov r0, r8
    bl FUN_037c2f00
    movs sb, r0
    strh r7, [r11]
    bne L_037c2b20
    ldrh r0, [r8]
    and r0, r0, #0xf
    cmp r0, #0xc
    bne L_037c2b14
    mov r0, #0x10
    b L_037c2b18
L_037c2b14:
    mov r0, #8
L_037c2b18:
    bl FUN_02f97f2c
    b L_037c2a88
L_037c2b20:
    ldr r0, [r5]
    add r0, r0, #0x600
    ldrh r0, [r0, #0x94]
    tst r0, #8
    beq L_037c2b44
    ldrh r0, [sb, #0x14]
    tst r0, #0x4000
    movne r0, #0
    strneh r0, [r6, #2]
L_037c2b44:
    ldrh r0, [sb, #8]
    mov r10, #1
    mov r7, r10
    tst r0, #0x200
    beq L_037c2b9c
    ldrh r0, [sb, #0x14]
    mov r0, r0, lsl #0x15
    mov r0, r0, lsr #0x1f
    cmp r0, #1
    beq L_037c2b7c
    ldrh r0, [sb, #0x2a]
    mov r0, r0, lsl #0x1c
    movs r0, r0, lsr #0x1c
    beq L_037c2cfc
L_037c2b7c:
    add r0, r4, #0x188
    add r1, r4, #0x1e8
    sub r2, sb, #0x10
    mov r7, #0
    bl FUN_037c0b18
    mov r0, #2
    mov r1, #9
L_037c2b98:
    b L_037c2c44
L_037c2b9c:
    and r0, r0, #0xf
    cmp r0, #0xf
    bhi L_037c2cfc
    add r0, pc, r0, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    dcd 0x004c0064 // halfword switch table dispatched at 0x037c2bb0
    dcd 0x01440144 // halfword switch table dispatched at 0x037c2bb0
    dcd 0x00940144 // halfword switch table dispatched at 0x037c2bb0
    dcd 0x01440144 // halfword switch table dispatched at 0x037c2bb0
    dcd 0x0144001c // halfword switch table dispatched at 0x037c2bb0
    dcd 0x01440144 // halfword switch table dispatched at 0x037c2bb0
    dcd 0x011400cc // halfword switch table dispatched at 0x037c2bb0
    dcd 0x00ac00ac // halfword switch table dispatched at 0x037c2bb0
    ldrh r0, [sb, #0x14]
    and r0, r0, #0xf
    cmp r0, #8
    bne L_037c2cfc
    add r0, r4, #0x188
    add r1, r4, #0x1c4
    sub r2, sb, #0x10
    mov r7, #0
    bl FUN_037c0b18
    mov r0, #2
    mov r1, #6
    b L_037c2b98
    ldrh r0, [sb, #0x14]
    cmp r0, #0x80
    bne L_037c2cfc
    mov r0, sb
    bl arm7_arm_02f9f640
    b L_037c2cfc
    ldrh r0, [sb, #0x14]
    tst r0, #0xf
    bne L_037c2cfc
L_037c2c28:
    add r0, r4, #0x188
    add r1, r4, #0x1dc
    sub r2, sb, #0x10
    mov r7, #0
    bl FUN_037c0b18
    mov r0, r10
    mov r1, #7
L_037c2c44:
    bl FUN_037c072c
    b L_037c2cfc
    ldrh r1, [sb, #0x14]
    rsb r0, r10, #0xe800
    and r0, r1, r0
    cmp r0, #0xa4
    bne L_037c2cfc
    b L_037c2c28
    ldrh r1, [sb, #0x14]
    ldr r0, [pc, #0x100]
    and r0, r1, r0
    cmp r0, #0x118
    bne L_037c2cfc
    mov r0, sb
    bl arm7_arm_02f9f3c0
    b L_037c2cfc
    ldrh r1, [sb, #0x14]
    rsb r0, r10, #0xe800
    and r0, r1, r0
    cmp r0, #0x228
    bne L_037c2cfc
    ldr r0, [r5]
    add r0, r0, #0x300
    ldrh r0, [r0, #0x54]
    cmp r0, #0
    ldreq r0, [pc, #0xc4]
    streqh r10, [r0]
    ldr r2, [r5]
    mov r0, sb
    ldr r1, [r2, #0x5b0]
    add r1, r1, #1
    str r1, [r2, #0x5b0]
    bl arm7_arm_02f9f230
    b L_037c2cf8
    ldrh r1, [sb, #0x14]
    rsb r0, r10, #0xe800
    and r0, r1, r0
    cmp r0, #0x218
    bne L_037c2cfc
    ldr r2, [r5]
    mov r0, sb
    ldr r1, [r2, #0x5b4]
    add r1, r1, #1
    str r1, [r2, #0x5b4]
    bl arm7_arm_02f9f56c
L_037c2cf8:
    mov r7, r0
L_037c2cfc:
    cmp r7, #0
    beq L_037c2d10
    add r0, r4, #0x188
    sub r1, sb, #0x10
    bl FUN_037c0a98
L_037c2d10:
    ldr r0, [r5]
    add r0, r0, #0x600
    ldrh r0, [r0, #0x94]
    tst r0, #1
    beq L_037c2a88
    ldr r2, [pc, #0x40]
    ldr r1, [pc, #0x48]
    mov r3, #0
L_037c2d30:
    cmp r8, r1
    ldrhs r0, [r5]
    add r3, r3, #1
    addhs r0, r0, #0x300
    ldrhsh r0, [r0, #0xde]
    subhs r8, r8, r0
    cmp r3, #7
    strh r2, [r8], #2
    blo L_037c2d30
    b L_037c2a88
L_037c2d58:
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0x0380fff4 // literal loaded at 0x037c2a74
    dcd 0x0480805a // literal loaded at 0x037c2a78
    dcd 0x000008c6 // literal loaded at 0x037c2a98
    dcd 0x0000ffff // literal loaded at 0x037c2d24
    dcd 0x0000e7bf // literal loaded at 0x037c2c68
    dcd 0x0480803c // literal loaded at 0x037c2ca8
    dcd 0x04805f60 // literal loaded at 0x037c2d28
}
#endif

#if ARM7_FUNCTION == 3
extern void FUN_037c5510(void);
// rom: 0x037c3584 FUN_037c3584
asm void FUN_037c3584(void)
{
    ldr pc, [pc, #-4]
    dcd FUN_037c5510 // literal loaded at 0x037c3584
}
#endif

#if ARM7_FUNCTION == 4
extern void OS_Terminate(void);
// rom: 0x037c3590 FUN_037c3590
asm void FUN_037c3590(void)
{
    ldr pc, [pc, #-4]
    dcd OS_Terminate // literal loaded at 0x037c3590
}
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037c35d0 FUN_037c35d0
asm void FUN_037c35d0(void)
{
    ldr pc, [pc, #-4]
    dcd 0x02fcc434 // literal loaded at 0x037c35d0
}
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037c363c FUN_037c363c
asm void FUN_037c363c(void)
{
    ldr pc, [pc, #-4]
    dcd 0x02fcc51c // literal loaded at 0x037c363c
}
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037c3674 FUN_037c3674
asm void FUN_037c3674(void)
{
    ldr pc, [pc, #-4]
    dcd 0x02fcc5d0 // literal loaded at 0x037c3674
}
#endif


#if ARM7_FUNCTION == 9
extern void FUN_037c39bc(void);
// rom: 0x037c37c4 FUN_037c37c4
asm void FUN_037c37c4(void)
{
    stmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    eor r4, r1, r3
    mov r4, r4, asr #1
    mov r4, r4, lsl #1
    orrs r5, r3, r2
    bne L_037c37e4
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
L_037c37e4:
    mov r5, r0, lsr #0x1f
    add r5, r5, r1
    mov r6, r2, lsr #0x1f
    add r6, r6, r3
    orrs r6, r5, r6
    bne L_037c3818
    mov r1, r2
    bl FUN_037c39bc
    ands r4, r4, #1
    movne r0, r1
    mov r1, r0, asr #0x1f
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
L_037c3818:
    cmp r1, #0
    bge L_037c3828
    rsbs r0, r0, #0
    rsc r1, r1, #0
L_037c3828:
    cmp r3, #0
    bge L_037c3838
    rsbs r2, r2, #0
    rsc r3, r3, #0
L_037c3838:
    orrs r5, r1, r0
    beq L_037c395c
    mov r5, #0
    mov r6, #1
    cmp r3, #0
    bmi L_037c3864
L_037c3850:
    add r5, r5, #1
    adds r2, r2, r2
    adcs r3, r3, r3
    bpl L_037c3850
    add r6, r6, r5
L_037c3864:
    cmp r1, #0
    blt L_037c3884
L_037c386c:
    cmp r6, #1
    beq L_037c3884
    sub r6, r6, #1
    adds r0, r0, r0
    adcs r1, r1, r1
    bpl L_037c386c
L_037c3884:
    mov r7, #0
    mov ip, #0
    mov r11, #0
    b L_037c38ac
L_037c3894:
    orr ip, ip, #1
    subs r6, r6, #1
    beq L_037c3904
    adds r0, r0, r0
    adcs r1, r1, r1
    adcs r7, r7, r7
L_037c38ac:
    subs r0, r0, r2
    sbcs r1, r1, r3
    sbcs r7, r7, #0
    adds ip, ip, ip
    adc r11, r11, r11
    cmp r7, #0
    bge L_037c3894
L_037c38c8:
    subs r6, r6, #1
    beq L_037c38fc
    adds r0, r0, r0
    adcs r1, r1, r1
    adc r7, r7, r7
    adds r0, r0, r2
    adcs r1, r1, r3
    adc r7, r7, #0
    adds ip, ip, ip
    adc r11, r11, r11
    cmp r7, #0
    bge L_037c3894
    b L_037c38c8
L_037c38fc:
    adds r0, r0, r2
    adc r1, r1, r3
L_037c3904:
    ands r7, r4, #1
    moveq r0, ip
    moveq r1, r11
    beq L_037c393c
    subs r7, r5, #0x20
    movge r0, r1, lsr r7
    bge L_037c3960
    rsb r7, r5, #0x20
    mov r0, r0, lsr r5
    orr r0, r0, r1, lsl r7
    mov r1, r1, lsr r5
    b L_037c393c
    mov r0, r1, lsr r7
    mov r1, #0
L_037c393c:
    cmp r4, #0
    blt L_037c394c
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
L_037c394c:
    rsbs r0, r0, #0
    rsc r1, r1, #0
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
L_037c395c:
    mov r0, #0
L_037c3960:
    mov r1, #0
    cmp r4, #0
    blt L_037c394c
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
}
#endif

#if ARM7_FUNCTION == 10
extern void FUN_037c3bd0(void);
extern void arm7_arm_037c3838(void);
// rom: 0x037c3974 FUN_037c3974
asm void FUN_037c3974(void)
{
    stmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    mov r4, #0
    b L_037c3988
    stmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    mov r4, #1
L_037c3988:
    orrs r5, r3, r2
    bne L_037c3998
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
L_037c3998:
    orrs r5, r1, r3
    bne arm7_arm_037c3838
    mov r1, r2
    bl FUN_037c3bd0
    cmp r4, #0
    movne r0, r1
    mov r1, #0
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037c39bc FUN_037c39bc
asm void FUN_037c39bc(void)
{
    eor ip, r0, r1
    and ip, ip, #0x80000000
    cmp r0, #0
    rsblt r0, r0, #0
    addlt ip, ip, #1
    cmp r1, #0
    rsblt r1, r1, #0
    beq L_037c3bb4
    cmp r0, r1
    movlo r1, r0
    movlo r0, #0
    blo L_037c3bb4
    mov r2, #0x1c
    mov r3, r0, lsr #4
    cmp r1, r3, lsr #12
    suble r2, r2, #0x10
    movle r3, r3, lsr #0x10
    cmp r1, r3, lsr #4
    suble r2, r2, #8
    movle r3, r3, lsr #8
    cmp r1, r3
    suble r2, r2, #4
    movle r3, r3, lsr #4
    mov r0, r0, lsl r2
    rsb r1, r1, #0
    adds r0, r0, r0
    add r2, r2, r2, lsl #1
    add pc, pc, r2, lsl #2
    mov r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    mov r1, r3
L_037c3bb4:
    ands r3, ip, #0x80000000
    rsbne r0, r0, #0
    ands r3, ip, #1
    rsbne r1, r1, #0
    bx lr
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037c3bc8 FUN_037c3bc8
asm void FUN_037c3bc8(void)
{
    cmp r1, #0
    bxeq lr
}
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037c3bd0 FUN_037c3bd0
asm void FUN_037c3bd0(void)
{
    cmp r0, r1
    movlo r1, r0
    movlo r0, #0
    bxlo lr
    mov r2, #0x1c
    mov r3, r0, lsr #4
    cmp r1, r3, lsr #12
    suble r2, r2, #0x10
    movle r3, r3, lsr #0x10
    cmp r1, r3, lsr #4
    suble r2, r2, #8
    movle r3, r3, lsr #8
    cmp r1, r3
    suble r2, r2, #4
    movle r3, r3, lsr #4
    mov r0, r0, lsl r2
    rsb r1, r1, #0
    adds r0, r0, r0
    add r2, r2, r2, lsl #1
    add pc, pc, r2, lsl #2
    mov r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    adcs r3, r1, r3, lsl #1
    sublo r3, r3, r1
    adcs r0, r0, r0
    mov r1, r3
    bx lr
}
#endif

#if ARM7_FUNCTION == 14
extern void data_037e4f48(void);
extern void data_037e4f84(void);
// rom: 0x037c3dd0 OS_IrqHandler
asm void OS_IrqHandler(void)
{
    stmdb sp!, {lr}
    mov ip, #0x4000000
    add ip, ip, #0x210
    ldr r1, [ip, #-8]
    cmp r1, #0
    ldmeqia sp!, {pc}
    ldmia ip, {r1, r2}
    ands r1, r1, r2
    beq L_037c3e18
    mov r3, #1
    mov r0, #0
L_037c3dfc:
    ands r2, r1, r3, lsl r0
    addeq r0, r0, #1
    beq L_037c3dfc
    str r2, [ip, #4]
    ldr r1, [pc, #0x44]
    ldr r0, [r1, r0, lsl #2]
    b L_037c3e48
L_037c3e18:
    add ip, ip, #8
    ldmia ip, {r1, r2}
    ands r1, r1, r2
    ldmeqia sp!, {pc}
    mov r3, #1
    mov r0, #0
L_037c3e30:
    ands r2, r1, r3, lsl r0
    addeq r0, r0, #1
    beq L_037c3e30
    str r2, [ip, #4]
    ldr r1, [pc, #0x14]
    ldr r0, [r1, r0, lsl #2]
L_037c3e48:
    ldr r2, [pc, #0x10]
    stmia r2, {r4, r5, r6, r7, r8, sb, r10, r11, sp}
    ldr lr, [pc, #0xc]
    bx r0
    dcd data_037e4f84 // literal loaded at 0x037c3e0c
    dcd data_037e4f48 // literal loaded at 0x037c3e40
    dcd 0x037fc4c8 // literal loaded at 0x037c3e48
    dcd 0x037c3e90 // literal loaded at 0x037c3e50
}
#endif

#if ARM7_FUNCTION == 15
extern void data_037fc4c0(void);
extern void data_037fc5ac(void);
// rom: 0x037c3e68 OS_IrqHandler_ThreadSwitch
asm void OS_IrqHandler_ThreadSwitch(void)
{
    mrs r0, cpsr
    bic r0, r0, #0x1f
    orr r1, r0, #0x92
    msr cpsr_c, r1
    ldr r2, [pc, #8]
    ldmia r2, {r4, r5, r6, r7, r8, sb, r10, r11, sp}
    ldr lr, [pc, #4]
    bx lr
    dcd 0x037fc4c8 // literal loaded at 0x037c3e78
    dcd 0x037c3e90 // literal loaded at 0x037c3e80
    ldr ip, [pc, #0x114]
    mov r3, #0
    ldr ip, [ip]
    mov r2, #1
    cmp ip, #0
    beq L_037c3ee0
L_037c3ea8:
    str r2, [ip, #0x48]
    str r3, [ip, #0x5c]
    str r3, [ip, #0x60]
    ldr r0, [ip, #0x64]
    str r3, [ip, #0x64]
    mov ip, r0
    cmp ip, #0
    bne L_037c3ea8
    ldr ip, [pc, #0xdc]
    str r3, [ip]
    str r3, [ip, #4]
    ldr ip, [pc, #0xd4]
    mov r1, #1
    strh r1, [ip]
L_037c3ee0:
    ldr ip, [pc, #0xc8]
    ldrh r1, [ip]
    cmp r1, #0
    ldreq pc, [sp], #4
    mov r1, #0
    strh r1, [ip]
    mov r3, #0xd2
    msr cpsr_c, r3
    add r2, ip, #8
    ldr r1, [r2]
L_037c3f08:
    cmp r1, #0
    ldrneh r0, [r1, #0x48]
    cmpne r0, #1
    ldrne r1, [r1, #0x4c]
    bne L_037c3f08
    cmp r1, #0
    bne L_037c3f30
L_037c3f24:
    mov r3, #0x92
    msr cpsr_c, r3
    ldr pc, [sp], #4
L_037c3f30:
    ldr r0, [ip, #4]
    cmp r1, r0
    beq L_037c3f24
    ldr r3, [ip, #0xc]
    cmp r3, #0
    beq L_037c3f58
    stmfd sp!, {r0, r1, ip}
    mov lr, pc
    bx r3
    ldmia sp!, {r0, r1, ip}
L_037c3f58:
    str r1, [ip, #4]
    mrs r2, spsr
    str r2, [r0, #0]!
    ldmib sp!, {r2, r3}
    stmib r0!, {r2, r3}
    ldmib sp!, {r2, r3, ip, lr}
    stmib r0!, {r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, ip, sp, lr} ^
    stmib r0!, {lr}
    mov r3, #0xd3
    msr cpsr_c, r3
    stmib r0!, {sp}
    ldr sp, [r1, #0x44]
    mov r3, #0xd2
    msr cpsr_c, r3
    ldr r2, [r1, #0]!
    msr spsr_fc, r2
    ldr lr, [r1, #0x40]
    ldmib r1, {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, ip, sp, lr} ^
    mov r0, r0
    stmda sp!, {r0, r1, r2, r3, ip, lr}
    ldmia sp!, {pc}
    dcd data_037fc4c0 // literal loaded at 0x037c3ec8
    dcd data_037fc5ac // literal loaded at 0x037c3ee0
    bx lr
}
#endif

#if ARM7_FUNCTION == 16
extern void FUN_037c4564(void);
// rom: 0x037c4644 FUN_037c4644
asm void FUN_037c4644(void)
{
    stmfd sp!, {r4, lr}
    ldr r2, [pc, #0x44]
    ldr r0, [r2]
    cmp r0, #0
    bne L_037c468c
    ldr r4, [pc, #0x38]
    mov r0, #1
    sub r1, r0, #2
    mov r3, #0x10000
    str r1, [r4]
    rsb r3, r3, #0
    add r1, r4, #0x38
    str r0, [r2]
    str r3, [r4, #4]
    bl FUN_037c4564
    add r1, r4, #0x38
    mov r0, #0
    bl FUN_037c4564
L_037c468c:
    ldmia sp!, {r4, lr}
    bx lr
    dcd 0x037fc58c // literal loaded at 0x037c4648
    dcd 0x02ffffb8 // literal loaded at 0x037c4658
}
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037c4858 FUN_037c4858
asm void FUN_037c4858(void)
{
    ldr r3, [pc, #0x88]
    ldr r1, [r3]
    mov r2, #0
    mov r0, #0x80000000
L_037c4868:
    tst r1, r0
    bne L_037c4884
    add r2, r2, #1
    cmp r2, #0x20
    beq L_037c4884
    mov r0, r0, lsr #1
    b L_037c4868
L_037c4884:
    cmp r2, #0x20
    movne r0, #0x80
    bne L_037c48cc
    add r3, r3, #4
    ldr r1, [r3]
    mov r2, #0
    mov r0, #0x80000000
L_037c48a0:
    tst r1, r0
    bne L_037c48bc
    add r2, r2, #1
    cmp r2, #0x20
    beq L_037c48bc
    mov r0, r0, lsr #1
    b L_037c48a0
L_037c48bc:
    cmp r2, #0x20
    ldr r0, [pc, #0x24]
    bxeq lr
    mov r0, #0xa0
L_037c48cc:
    add r0, r0, r2
    mov r1, #0x80000000
    mov r1, r1, lsr r2
    ldr r2, [r3]
    bic r2, r2, r1
    str r2, [r3]
    bx lr
    dcd 0x02ffffb8 // literal loaded at 0x037c4858
    dcd 0xfffffffd // literal loaded at 0x037c48c0
}
#endif

#if ARM7_FUNCTION == 18
// rom: 0x037c48f0 FUN_037c48f0
asm void FUN_037c48f0(void)
{
    ldr r3, [pc, #0x24]
    cmp r0, #0xa0
    addpl r3, r3, #4
    subpl r0, r0, #0xa0
    submi r0, r0, #0x80
    mov r1, #0x80000000
    mov r1, r1, lsr r0
    ldr r2, [r3]
    orr r2, r2, r1
    str r2, [r3]
    bx lr
    dcd 0x02ffffb8 // literal loaded at 0x037c48f0
}
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037c52ac OS_InitContext
asm void OS_InitContext(void)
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
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037c5318 OS_SaveContext
asm void OS_SaveContext(void)
{
    add r1, r0, #0
    mrs r2, cpsr
    str r2, [r1], #4
    mov r0, #0xd3
    msr cpsr_c, r0
    str sp, [r1, #0x40]
    msr cpsr_c, r2
    mov r0, #1
    stmia r1, {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, ip, sp, lr}
    add r0, pc, #8
    str r0, [r1, #0x3c]
    mov r0, #0
    bx lr
}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037c534c OS_LoadContext
asm void OS_LoadContext(void)
{
    mrs r1, cpsr
    bic r1, r1, #0x1f
    orr r1, r1, #0xd3
    msr cpsr_c, r1
    ldr r1, [r0], #4
    msr spsr_fsxc, r1
    ldr sp, [r0, #0x40]
    ldr lr, [r0, #0x3c]
    ldmia r0, {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, ip, sp, lr} ^
    mov r0, r0
    subs pc, lr, #4
}
#endif

#if ARM7_FUNCTION == 22
extern void FUN_037c6204(void);
extern void FUN_037c6284(void);
// rom: 0x037c61f0 FUN_037c61f0
asm void FUN_037c61f0(void)
{
    stmfd sp!, {r0, lr}
    bl FUN_037c6204
    bl FUN_037c6284
    ldmia sp!, {r0, lr}
    bx lr
}
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037c6204 FUN_037c6204
asm void FUN_037c6204(void)
{
    ldr r1, [pc, #0x74]
    str r0, [r1, #0x50]
    ldr r0, [ip]
    str r0, [r1, #4]
    ldr r0, [ip, #4]
    str r0, [r1, #8]
    ldr r0, [ip, #8]
    str r0, [r1, #0xc]
    ldr r0, [ip, #0xc]
    str r0, [r1, #0x10]
    ldr r2, [ip, #0x10]
    bic r2, r2, #1
    add r0, r1, #0x14
    stmia r0, {r4, r5, r6, r7, r8, sb, r10, r11}
    mov r0, #0
    str r0, [r1, #0x48]
    ldr r3, [r2]
    str r3, [r1]
    ldr r0, [r2, #4]
    str r0, [r1, #0x34]
    ldr r0, [r2, #8]
    str r0, [r1, #0x40]
    mrs r0, cpsr
    orr r3, r3, #0x80
    bic r3, r3, #0x20
    msr cpsr_fsxc, r3
    str sp, [r1, #0x38]
    str lr, [r1, #0x3c]
    mrs r2, spsr
    msr cpsr_fsxc, r0
    bx lr
    dcd 0x037fc7d4 // literal loaded at 0x037c6204
}
#endif

#if ARM7_FUNCTION == 24
extern void data_037fc7c4(void);
// rom: 0x037c6284 FUN_037c6284
asm void FUN_037c6284(void)
{
    stmfd sp!, {r3, lr}
    ldr r0, [pc, #0x54]
    ldr r0, [r0]
    cmp r0, #0
    beq L_037c62dc
    mrs r2, cpsr
    mov r0, sp
    ldr r1, [pc, #0x40]
    msr cpsr_fsxc, r1
    mov r1, sp
    mov sp, r0
    stmfd sp!, {r1, r2}
    ldr r0, [pc, #0x30]
    ldr r1, [pc, #0x30]
    ldr r1, [r1]
    ldr ip, [pc, #0x2c]
    ldr ip, [ip]
    ldr lr, [pc, #0x28]
    bx ip
    ldmia sp!, {r1, r2}
    mov sp, r1
    msr cpsr_fsxc, r2
L_037c62dc:
    ldmia sp!, {r3, lr}
    bx lr
    dcd data_037fc7c4 // literal loaded at 0x037c6288
    dcd 0x0000009f // literal loaded at 0x037c62a0
    dcd 0x037fc7d4 // literal loaded at 0x037c62b4
    dcd 0x037fc7c8 // literal loaded at 0x037c62b8
    dcd data_037fc7c4 // literal loaded at 0x037c62c0
    dcd 0x037c62d0 // literal loaded at 0x037c62c8
}
#endif

#if ARM7_FUNCTION == 25
// rom: 0x037c6eac OS_EnableIrq
asm void OS_EnableIrq(void)
{
    mrs r0, cpsr
    bic r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}
#endif

#if ARM7_FUNCTION == 26
// rom: 0x037c6ec0 OS_DisableIrq
asm void OS_DisableIrq(void)
{
    mrs r0, cpsr
    orr r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
}
#endif

#if ARM7_FUNCTION == 27
// rom: 0x037c6ed4 OS_RestoreIrq
asm void OS_RestoreIrq(void)
{
    mrs r1, cpsr
    bic r2, r1, #0x80
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0x80
    bx lr
}
#endif

#if ARM7_FUNCTION == 28
// rom: 0x037c6eec OS_DisableIrqFiq
asm void OS_DisableIrqFiq(void)
{
    mrs r0, cpsr
    orr r1, r0, #0xc0
    msr cpsr_c, r1
    and r0, r0, #0xc0
    bx lr
}
#endif

#if ARM7_FUNCTION == 29
// rom: 0x037c6f00 OS_RestoreIrqFiq
asm void OS_RestoreIrqFiq(void)
{
    mrs r1, cpsr
    bic r2, r1, #0xc0
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0xc0
    bx lr
}
#endif

#if ARM7_FUNCTION == 30
// rom: 0x037c6f18 OS_GetProcMode
asm void OS_GetProcMode(void)
{
    mrs r0, cpsr
    and r0, r0, #0x1f
    bx lr
}
#endif

#if ARM7_FUNCTION == 31
// rom: 0x037c74b4 MIi_CpuFill32
asm void MIi_CpuFill32(void)
{
    add ip, r1, r2
L_037c74b8:
    cmp r1, ip
    stmltia r1!, {r0}
    blt L_037c74b8
    bx lr
}
#endif

#if ARM7_FUNCTION == 32
// rom: 0x037c74c8 MIi_CpuCopy32
asm void MIi_CpuCopy32(void)
{
    add ip, r1, r2
L_037c74cc:
    cmp r1, ip
    ldmltia r0!, {r2}
    stmltia r1!, {r2}
    blt L_037c74cc
    bx lr
}
#endif

#if ARM7_FUNCTION == 33
// rom: 0x037c75d4 MI_CpuFill8
asm void MI_CpuFill8(void)
{
    cmp r2, #0
    bxeq lr
    tst r0, #1
    beq L_037c7600
    ldrh ip, [r0, #-1]
    and ip, ip, #0xff
    orr r3, ip, r1, lsl #8
    strh r3, [r0, #-1]
    add r0, r0, #1
    subs r2, r2, #1
    bxeq lr
L_037c7600:
    cmp r2, #2
    blo L_037c7648
    orr r1, r1, r1, lsl #8
    tst r0, #2
    beq L_037c7620
    strh r1, [r0], #2
    subs r2, r2, #2
    bxeq lr
L_037c7620:
    orr r1, r1, r1, lsl #16
    bics r3, r2, #3
    beq L_037c7640
    sub r2, r2, r3
    add ip, r3, r0
L_037c7634:
    str r1, [r0], #4
    cmp r0, ip
    blo L_037c7634
L_037c7640:
    tst r2, #2
    strneh r1, [r0], #2
L_037c7648:
    tst r2, #1
    bxeq lr
    ldrh r3, [r0]
    and r3, r3, #0xff00
    and r1, r1, #0xff
    orr r1, r1, r3
    strh r1, [r0]
    bx lr
}
#endif

#if ARM7_FUNCTION == 34
// rom: 0x037c7668 MI_CpuCopy8
asm void MI_CpuCopy8(void)
{
    cmp r2, #0
    bxeq lr
    tst r1, #1
    beq L_037c76a8
    ldrh ip, [r1, #-1]
    and ip, ip, #0xff
    tst r0, #1
    ldrneh r3, [r0, #-1]
    movne r3, r3, lsr #8
    ldreqh r3, [r0]
    orr r3, ip, r3, lsl #8
    strh r3, [r1, #-1]
    add r0, r0, #1
    add r1, r1, #1
    subs r2, r2, #1
    bxeq lr
L_037c76a8:
    eor ip, r1, r0
    tst ip, #1
    beq L_037c76fc
    bic r0, r0, #1
    ldrh ip, [r0], #2
    mov r3, ip, lsr #8
    subs r2, r2, #2
    blo L_037c76e0
L_037c76c8:
    ldrh ip, [r0], #2
    orr ip, r3, ip, lsl #8
    strh ip, [r1], #2
    mov r3, ip, lsr #0x10
    subs r2, r2, #2
    bhs L_037c76c8
L_037c76e0:
    tst r2, #1
    bxeq lr
    ldrh ip, [r1]
    and ip, ip, #0xff00
    orr ip, ip, r3
    strh ip, [r1]
    bx lr
L_037c76fc:
    tst ip, #2
    beq L_037c7728
    bics r3, r2, #1
    beq L_037c7774
    sub r2, r2, r3
    add ip, r3, r1
L_037c7714:
    ldrh r3, [r0], #2
    strh r3, [r1], #2
    cmp r1, ip
    blo L_037c7714
    b L_037c7774
L_037c7728:
    cmp r2, #2
    blo L_037c7774
    tst r1, #2
    beq L_037c7748
    ldrh r3, [r0], #2
    strh r3, [r1], #2
    subs r2, r2, #2
    bxeq lr
L_037c7748:
    bics r3, r2, #3
    beq L_037c7768
    sub r2, r2, r3
    add ip, r3, r1
L_037c7758:
    ldr r3, [r0], #4
    str r3, [r1], #4
    cmp r1, ip
    blo L_037c7758
L_037c7768:
    tst r2, #2
    ldrneh r3, [r0], #2
    strneh r3, [r1], #2
L_037c7774:
    tst r2, #1
    bxeq lr
    ldrh r2, [r1]
    ldrh r0, [r0]
    and r2, r2, #0xff00
    and r0, r0, #0xff
    orr r0, r2, r0
    strh r0, [r1]
    bx lr
}
#endif


#if ARM7_FUNCTION == 36
typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned long size_t;
typedef char* va_list;
#define va_arg(ap, type) (*(type*)((ap += ((sizeof(type) + 3U) & ~3U)) - ((sizeof(type) + 3U) & ~3U)))

typedef struct dst_string_tag {
    size_t len;
    char* cur;
    char* base;
} dst_string;

static inline void string_put_char(dst_string* p, char c)
{
    if (p->len > 0)
        *p->cur = c, --p->len;
    ++p->cur;
}

static inline void string_fill_char(dst_string* p, char c, int n)
{
    if (n > 0) {
        size_t i, k = p->len;
        if (k > (size_t)n)
            k = (size_t)n;
        for (i = 0; i < k; ++i)
            p->cur[i] = c;
        p->len -= k;
        p->cur += n;
    }
}

static inline void string_put_string(dst_string* p, const char* s, int n)
{
    if (n > 0) {
        size_t i, k = p->len;
        if (k > (size_t)n)
            k = (size_t)n;
        for (i = 0; i < k; ++i)
            p->cur[i] = s[i];
        p->len -= k;
        p->cur += n;
    }
}

// rom: 0x037c7d40 STD_TVSNPrintf
int STD_TVSNPrintf(char* dst, size_t len, const char* fmt, va_list vlist)
{
    char buf[24];
    int n_buf;
    char prefix[2];
    int n_prefix;

    const char* s = fmt;

    dst_string str;
    str.len = len, str.cur = str.base = dst;

    while (*s) {
        if ((unsigned int)(((unsigned char)*s ^ 0x20) - 0xA1) < 0x3C) {
            /* Shift JIS character */
            string_put_char(&str, *s++);
            if (*s)
                string_put_char(&str, *s++);
        } else if (*s != '%') {
            string_put_char(&str, *s++);
        } else {
            enum {
                flag_blank = 000001,    /* ' ' */
                flag_plus = 000002,     /* '+' */
                flag_sharp = 000004,    /* '#' */
                flag_minus = 000010,    /* '-' */
                flag_zero = 000020,     /* '0' */
                flag_l1 = 000040,       /* "l" */
                flag_h1 = 000100,       /* "h" */
                flag_l2 = 000200,       /* "ll" */
                flag_h2 = 000400,       /* "hh" */
                flag_unsigned = 010000, /* 'o', 'u', ... */
                flag_end
            };
            int flag = 0, width = 0, precision = -1, radix = 10;
            char hex_char = 'a' - 10;
            const char* p_start = s;
            /* flags */
            for (;;) {
                switch (*++s) {
                case '+':
                    if (s[-1] != ' ')
                        break;
                    flag |= flag_plus;
                    continue;
                case ' ':
                    flag |= flag_blank;
                    continue;
                case '-':
                    flag |= flag_minus;
                    continue;
                case '0':
                    flag |= flag_zero;
                    continue;
                }
                break;
            }
            /* width */
            if (*s == '*') {
                ++s, width = va_arg(vlist, int);
                if (width < 0)
                    width = -width, flag |= flag_minus;
            } else {
                while ((*s >= '0') && (*s <= '9'))
                    width = (width * 10) + *s++ - '0';
            }
            /* precision */
            if (*s == '.') {
                ++s, precision = 0;
                if (*s == '*') {
                    ++s, precision = va_arg(vlist, int);
                    if (precision < 0)
                        precision = -1;
                } else {
                    while ((*s >= '0') && (*s <= '9'))
                        precision = (precision * 10) + *s++ - '0';
                }
            }
            /* length modifier */
            switch (*s) {
            case 'h':
                if (*++s != 'h')
                    flag |= flag_h1;
                else
                    ++s, flag |= flag_h2;
                break;
            case 'l':
                if (*++s != 'l')
                    flag |= flag_l1;
                else
                    ++s, flag |= flag_l2;
                break;
            }

            /* conversion */
            switch (*s) {
            case 'd':
            case 'i':
                goto put_integer;
            case 'o':
                radix = 8;
                flag |= flag_unsigned;
                goto put_integer;
            case 'u':
                flag |= flag_unsigned;
                goto put_integer;
            case 'X':
                hex_char = 'A' - 10;
                goto put_hexadecimal;
            case 'x':
                goto put_hexadecimal;
            case 'p':
                flag |= flag_sharp;
                precision = 8;
                goto put_hexadecimal;

            case 'c':
                if (precision >= 0)
                    goto put_invalid;
                {
                    int c = va_arg(vlist, int);
                    width -= 1;
                    if (flag & flag_minus) {
                        string_put_char(&str, (char)c);
                        string_fill_char(&str, ' ', width);
                    } else {
                        char pad = (char)((flag & flag_zero) ? '0' : ' ');
                        string_fill_char(&str, pad, width);
                        string_put_char(&str, (char)c);
                    }
                    ++s;
                }
                break;

            case 's': {
                int n_buf = 0;
                const char* p_string = va_arg(vlist, const char*);
                if (precision < 0) {
                    while (p_string[n_buf])
                        ++n_buf;
                } else {
                    while ((n_buf < precision) && p_string[n_buf])
                        ++n_buf;
                }
                width -= n_buf;
                if (flag & flag_minus) {
                    string_put_string(&str, p_string, n_buf);
                    string_fill_char(&str, ' ', width);
                } else {
                    char pad = (char)((flag & flag_zero) ? '0' : ' ');
                    string_fill_char(&str, pad, width);
                    string_put_string(&str, p_string, n_buf);
                }
                ++s;
            } break;

            case '%':
                if (p_start + 1 != s)
                    goto put_invalid;
                string_put_char(&str, *s++);
                break;

            default:
                goto put_invalid;

            put_invalid:
                string_put_string(&str, p_start, s - p_start);
                break;

            put_hexadecimal:
                radix = 16;
                flag |= flag_unsigned;
            put_integer: {
                u64 val = 0;
                n_prefix = 0;

                if (flag & flag_minus)
                    flag &= ~flag_zero;
                if (precision < 0)
                    precision = 1;
                else
                    flag &= ~flag_zero;

                if (flag & flag_unsigned) {
                    if (flag & flag_h2)
                        val = (unsigned char)va_arg(vlist, int);
                    else if (flag & flag_h1)
                        val = (unsigned short)va_arg(vlist, int);
                    else if (flag & flag_l2)
                        val = va_arg(vlist, u64);
                    else
                        val = va_arg(vlist, unsigned long);
                    flag &= ~(flag_plus | flag_blank);
                    if (flag & flag_sharp) {
                        if (radix == 16) {
                            if (val != 0) {
                                prefix[0] = (char)(hex_char + (10 + 'x' - 'a'));
                                prefix[1] = '0';
                                n_prefix = 2;
                            }
                        } else if (radix == 8) {
                            prefix[0] = '0';
                            n_prefix = 1;
                        }
                    }
                } else {
                    if (flag & flag_h2)
                        val = (char)va_arg(vlist, int);
                    else if (flag & flag_h1)
                        val = (short)va_arg(vlist, int);
                    else if (flag & flag_l2)
                        val = va_arg(vlist, u64);
                    else
                        val = va_arg(vlist, long);
                    if ((val >> 32) & 0x80000000) {
                        val = ~val + 1;
                        prefix[0] = '-';
                        n_prefix = 1;
                    } else {
                        if (val || precision) {
                            if (flag & flag_plus) {
                                prefix[0] = '+';
                                n_prefix = 1;
                            } else if (flag & flag_blank) {
                                prefix[0] = ' ';
                                n_prefix = 1;
                            }
                        }
                    }
                }
                n_buf = 0;
                switch (radix) {
                case 8:
                    while (val != 0) {
                        int d = (int)(val & 0x07);
                        val >>= 3;
                        buf[n_buf++] = (char)(d + '0');
                    }
                    break;
                case 10:
                    if ((val >> 32) == 0) {
                        /* u32 division by a constant becomes a magic-number multiply.
                           MWCC applies this setting to the whole function. */
#pragma optimize_for_size off
                        u32 v = (u32)val;
                        while (v != 0) {
                            u32 r = v / 10;
                            int d = (int)(v - (r * 10));
                            v = r;
                            buf[n_buf++] = (char)(d + '0');
                        }
                    } else {
                        while (val != 0) {
                            u64 r = val / 10;
                            int d = (int)(val - (r * 10));
                            val = r;
                            buf[n_buf++] = (char)(d + '0');
                        }
                    }
                    break;
                case 16:
                    while (val != 0) {
                        int d = (int)(val & 0x0f);
                        val >>= 4;
                        buf[n_buf++] = (char)((d < 10) ? (d + '0') : (d + hex_char));
                    }
                    break;
                }
                if ((n_prefix > 0) && (prefix[0] == '0')) {
                    n_prefix = 0;
                    buf[n_buf++] = '0';
                }
            }
                goto put_to_stream;

            put_to_stream: {
                int n_pad = precision - n_buf;
                if (flag & flag_zero) {
                    if (n_pad < width - n_buf - n_prefix)
                        n_pad = width - n_buf - n_prefix;
                }
                if (n_pad > 0)
                    width -= n_pad;
                width -= n_prefix + n_buf;
                if (!(flag & flag_minus))
                    string_fill_char(&str, ' ', width);
                while (n_prefix > 0)
                    string_put_char(&str, prefix[--n_prefix]);
                string_fill_char(&str, '0', n_pad);
                while (n_buf > 0)
                    string_put_char(&str, buf[--n_buf]);
                if (flag & flag_minus)
                    string_fill_char(&str, ' ', width);
                ++s;
            } break;
            }
        }
    }

    if (str.len > 0)
        *str.cur = '\0';
    else if (len > 0)
        str.base[len - 1] = '\0';
    return str.cur - str.base;
}
#pragma optimize_for_size reset
#endif

#if ARM7_FUNCTION == 37
typedef struct SndPlayer SndPlayer;
extern int FUN_037cae54(SndPlayer*, int);
extern void PlayerGetTrack(void);
extern void PlayerStop(void);
extern void TrackUpdateChannel(void);
extern void data_037fce90(void);
extern void data_037fd3d4(void);
// rom: 0x037ca114 FUN_037ca114
asm void FUN_037ca114(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    mov r7, #0
    mov r10, r0
    mov r6, r7
    mov r4, #1
L_037ca128:
    mov r0, #0x24
    mul r0, r6, r0
    ldr r2, [pc, #0x12c]
    ldrb r1, [r2, r0]
    add r5, r2, r0
    mov r0, r1, lsl #0x1f
    movs r0, r0, lsr #0x1f
    beq L_037ca240
    mov r0, r1, lsl #0x1e
    movs r0, r0, lsr #0x1f
    beq L_037ca230
    cmp r10, #0
    beq L_037ca200
    mov r0, r1, lsl #0x1d
    movs r0, r0, lsr #0x1f
    bne L_037ca200
    mov sb, #0
    b L_037ca180
L_037ca170:
    ldrh r0, [r5, #0x1c]
    add sb, sb, #1
    sub r0, r0, #0xf0
    strh r0, [r5, #0x1c]
L_037ca180:
    ldrh r0, [r5, #0x1c]
    cmp r0, #0xf0
    bhs L_037ca170
    mov r8, #0
    b L_037ca1b8
L_037ca194:
    mov r0, r5
    mov r1, r4
    bl FUN_037cae54
    cmp r0, #0
    beq L_037ca1b4
    mov r0, r5
    bl PlayerStop
    b L_037ca1c0
L_037ca1b4:
    add r8, r8, #1
L_037ca1b8:
    cmp r8, sb
    blt L_037ca194
L_037ca1c0:
    ldr r0, [pc, #0xa0]
    ldr r2, [r0]
    cmp r2, #0
    ldrneb r1, [r5, #1]
    movne r0, #0x24
    mlane r2, r1, r0, r2
    ldrne r0, [r2, #0x40]
    addne r0, r0, r8
    strne r0, [r2, #0x40]
    ldrh r2, [r5, #0x18]
    ldrh r0, [r5, #0x1a]
    ldrh r1, [r5, #0x1c]
    mul r0, r2, r0
    mov r0, r0, lsl #8
    add r0, r1, r0, lsr #16
    strh r0, [r5, #0x1c]
L_037ca200:
    mov r8, #0
L_037ca204:
    mov r0, r5
    mov r1, r8
    bl PlayerGetTrack
    cmp r0, #0
    beq L_037ca224
    mov r1, r5
    mov r2, r4
    bl TrackUpdateChannel
L_037ca224:
    add r8, r8, #1
    cmp r8, #0x10
    blt L_037ca204
L_037ca230:
    ldrb r0, [r5]
    mov r0, r0, lsl #0x1f
    movs r0, r0, lsr #0x1f
    orrne r7, r7, r4, lsl r6
L_037ca240:
    add r6, r6, #1
    cmp r6, #0x10
    blt L_037ca128
    ldr r0, [pc, #0x14]
    ldr r0, [r0]
    cmp r0, #0
    strne r7, [r0, #4]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    bx lr
    dcd data_037fd3d4 // literal loaded at 0x037ca130
    dcd data_037fce90 // literal loaded at 0x037ca24c
}
#endif

#if ARM7_FUNCTION == 38
extern void FUN_037c9af8(void);
extern void data_037dbe34(void);
// rom: 0x037cacfc TrackUpdateChannel
asm void TrackUpdateChannel(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    mov r10, r0
    ldrb r0, [r10, #7]
    ldrb r6, [r10, #4]
    ldrb r3, [r10, #5]
    ldrb r11, [r1, #5]
    mov r5, r0, lsl #6
    mov r8, r3, lsl #1
    ldrb r4, [r10, #1]
    ldrsb r7, [r10, #6]
    mov sb, r6, lsl #1
    ldr r0, [pc, #0x120]
    mul r6, r7, r5
    mov r3, r11, lsl #1
    ldrsh sb, [r0, sb]
    ldrsh r7, [r0, r8]
    ldrsh r0, [r0, r3]
    add r8, sb, r7
    ldrsb r3, [r10, #8]
    cmp r4, #0x7f
    mulne r4, r3, r4
    addne r3, r4, #0x40
    mov r4, #0x8000
    ldrsh r5, [r10, #0xc]
    mov sb, r2
    add r2, r5, r6, asr #7
    ldrsh r7, [r10, #0xa]
    ldrsh r1, [r1, #6]
    ldrsb r5, [r10, #9]
    movne r3, r3, asr #7
    add r0, r0, r8
    rsb r4, r4, #0
    cmp r0, r4
    movlt r0, r4
    mov r4, #0x8000
    add r1, r7, r1
    rsb r4, r4, #0
    cmp r1, r4
    movlt r1, r4
    add r3, r3, r5
    mvn r4, #0x7f
    cmp r3, r4
    movlt r3, r4
    blt L_037cadb4
    cmp r3, #0x7f
    movgt r3, #0x7f
L_037cadb4:
    mov r0, r0, lsl #0x10
    mov r2, r2, lsl #0x10
    mov r3, r3, lsl #0x18
    mov r1, r1, lsl #0x10
    ldr r8, [r10, #0x3c]
    mov r6, r0, asr #0x10
    mov r5, r2, asr #0x10
    mov r4, r3, asr #0x18
    mov r7, r1, asr #0x10
    mov r11, #1
    b L_037cae40
L_037cade0:
    strh r7, [r8, #6]
    ldrb r0, [r8, #2]
    cmp r0, #3
    beq L_037cae3c
    strh r6, [r8, #0xc]
    strh r5, [r8, #0xe]
    strb r4, [r8, #0xb]
    ldrb r0, [r10, #1]
    strb r0, [r8, #4]
    ldrh r0, [r10, #0x18]
    strh r0, [r8, #0x28]
    ldrh r0, [r10, #0x1a]
    strh r0, [r8, #0x2a]
    ldrh r0, [r10, #0x1c]
    strh r0, [r8, #0x2c]
    ldr r0, [r8, #0x34]
    cmp r0, #0
    bne L_037cae3c
    cmp sb, #0
    beq L_037cae3c
    mov r0, r8
    strb r11, [r8, #0x22]
    bl FUN_037c9af8
L_037cae3c:
    ldr r8, [r8, #0x50]
L_037cae40:
    cmp r8, #0
    bne L_037cade0
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd data_037dbe34 // literal loaded at 0x037cad28
}
#endif


#if ARM7_FUNCTION == 40
extern void FUN_037ce350(void);
extern void OS_ReceiveMessage(void);
extern void data_037fe540(void);
// rom: 0x037ce398 FUN_037ce398
asm void FUN_037ce398(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r5, [pc, #0x94]
    mov r11, #0
    ldr r4, [pc, #0x90]
    ldr sb, [pc, #0x90]
    add r8, sp, #0
    mov r6, r11
    mov r7, #1
L_037ce3b8:
    mov r0, sb
    mov r1, r8
    mov r2, r7
    bl OS_ReceiveMessage
    ldr r0, [sp]
    cmp r0, #1
    beq L_037ce3e0
    cmp r0, #2
    beq L_037ce420
    b L_037ce3b8
L_037ce3e0:
    mov r10, r6
L_037ce3e4:
    ldrh r0, [r5]
    mov r1, r10, lsl #0x10
    tst r0, #1
    moveq r0, r10, lsl #1
    addeq r0, r0, #0x4000000
    movne r2, r11
    addeq r0, r0, #0x4d00
    ldreqh r2, [r0]
    mov r0, #1
    mov r1, r1, lsr #0x10
    bl FUN_037ce350
    add r10, r10, #1
    cmp r10, #4
    blt L_037ce3e4
    b L_037ce3b8
L_037ce420:
    ldrb r1, [r4]
    mov r0, #2
    and r2, r1, #3
    mov r1, #0
    bl FUN_037ce350
    b L_037ce3b8
    dcd 0x04004d08 // literal loaded at 0x037ce39c
    dcd 0x0380ffc8 // literal loaded at 0x037ce3a4
    dcd data_037fe540 // literal loaded at 0x037ce3a8
}
#endif

#if ARM7_FUNCTION == 41
extern void data_037fea04(void);
extern void data_037fea08(void);
// rom: 0x037ce6fc FUN_037ce6fc
asm void FUN_037ce6fc(void)
{
    stmfd sp!, {r3, lr}
    ldr r0, [r0]
    ldr r3, [pc, #0xac]
    mov r2, r0, lsl #7
    mov lr, #0
    movs r2, r2, lsr #0x1f
    streqb lr, [r3, #1]
    streqb lr, [r3]
    beq L_037ce7b0
    mov r0, r0, lsl #5
    movs r0, r0, lsr #0x1e
    beq L_037ce764
    strb lr, [r3]
    ldrb r0, [r3, #1]
    add r0, r0, #1
    and r1, r0, #0xff
    strb r0, [r3, #1]
    cmp r1, #4
    blo L_037ce7b0
    ldr r0, [pc, #0x6c]
    strb lr, [r3, #1]
    ldr r1, [r0, #0x24]
    cmp r1, #0x23
    addlt r1, r1, #1
    strlt r1, [r0, #0x24]
    b L_037ce7b0
L_037ce764:
    ldr r2, [pc, #0x50]
    strb lr, [r3, #1]
    ldr ip, [r2, #0x24]
    cmp r1, ip, asr #1
    strgeb lr, [r3]
    bge L_037ce7b0
    ldrb r0, [r3]
    add r0, r0, #1
    and r1, r0, #0xff
    strb r0, [r3]
    cmp r1, #4
    blo L_037ce7b0
    strb lr, [r3]
    ldr r0, [r2, #0x28]
    cmp ip, r0
    subgt r0, ip, #1
    strgt r0, [r2, #0x24]
    movgt r0, #3
    strgtb r0, [r3, #1]
L_037ce7b0:
    ldmia sp!, {r3, lr}
    bx lr
    dcd data_037fea04 // literal loaded at 0x037ce704
    dcd data_037fea08 // literal loaded at 0x037ce764
}
#endif

#if ARM7_FUNCTION == 42
extern void FUN_037ceb28(void);
// rom: 0x037ceb4c TPi_ReadAdcXY
asm void TPi_ReadAdcXY(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #0x14
    mov r5, r3
    ldr r3, [pc, #0x1bc]
    cmp r2, #0
    moveq sb, #0xd1
    moveq r4, #1
    add r8, sp, #0
    mov r7, r0
    mov r6, r1
    mov r2, #0
    movne sb, #0x91
    movne r4, #2
L_037ceb80:
    ldrh r0, [r3]
    tst r0, #0x80
    bne L_037ceb80
    ldr r1, [pc, #0x18c]
    ldr r0, [pc, #0x18c]
    strh r1, [r3]
    and sb, sb, #0xff
    strh sb, [r0]
    sub r1, r0, #2
L_037ceba4:
    ldrh r0, [r1]
    tst r0, #0x80
    bne L_037ceba4
    ldr r1, [pc, #0x164]
    mov r0, sb, lsl #0x10
    ldr lr, [pc, #0x168]
    mov r3, #0
    mov r0, r0, lsr #0x10
L_037cebc4:
    strh r2, [r1, #2]
L_037cebc8:
    ldrh sb, [r1]
    tst sb, #0x80
    bne L_037cebc8
    ldrh sb, [r1, #2]
    and sb, sb, #0xff
    mov ip, sb, lsl #0x10
    mov sb, ip, lsr #8
    str sb, [r8, r3, lsl #2]
    strh r0, [r1, #2]
L_037cebec:
    ldrh sb, [r1]
    tst sb, #0x80
    bne L_037cebec
    ldrh ip, [r1, #2]
    ldr sb, [r8, r3, lsl #2]
    and ip, ip, #0xff
    mov ip, ip, lsl #0x10
    orr sb, sb, ip, lsr #16
    and ip, sb, lr
    mov ip, ip, asr #3
    str ip, [r8, r3, lsl #2]
    add r3, r3, #1
    cmp r3, #5
    blt L_037cebc4
    ldr r0, [pc, #0x100]
    strh r0, [r1]
    bl FUN_037ceb28
    mov r3, #0
    mov sb, r3
L_037cec38:
    ldr r1, [r8, sb, lsl #2]
    add r2, sb, #1
    b L_037cec5c
L_037cec44:
    ldr r0, [r8, r2, lsl #2]
    add r2, r2, #1
    subs r0, r1, r0
    rsbmi r0, r0, #0
    cmp r0, r3
    movgt r3, r0
L_037cec5c:
    cmp r2, #5
    blt L_037cec44
    add sb, sb, #1
    cmp sb, #4
    blt L_037cec38
    strh r3, [r5]
    mov r5, #0
    b L_037cecec
L_037cec7c:
    ldr r2, [r8, r5, lsl #2]
    add sb, r5, #1
    b L_037cece0
L_037cec88:
    ldr r1, [r8, sb, lsl #2]
    subs r0, r2, r1
    rsbmi r0, r0, #0
    cmp r0, r6
    bgt L_037cecdc
    add r0, sb, #1
    b L_037cecd4
L_037ceca4:
    ldr r3, [r8, r0, lsl #2]
    subs ip, r2, r3
    rsbmi ip, ip, #0
    cmp ip, r6
    addle r0, r1, r2, lsl #1
    addle r0, r3, r0
    movle r0, r0, asr #2
    bicle r0, r0, #7
    strleh r0, [r7]
    movle r0, #0
    ble L_037ced10
    add r0, r0, #1
L_037cecd4:
    cmp r0, #5
    blt L_037ceca4
L_037cecdc:
    add sb, sb, #1
L_037cece0:
    cmp sb, #4
    blt L_037cec88
    add r5, r5, #1
L_037cecec:
    cmp r5, #3
    blt L_037cec7c
    ldr r2, [sp]
    ldr r1, [sp, #0x10]
    mov r0, r4
    add r1, r2, r1
    mov r1, r1, asr #1
    bic r1, r1, #7
    strh r1, [r7]
L_037ced10:
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, r6, r7, r8, sb, lr}
    bx lr
    dcd 0x040001c0 // literal loaded at 0x037cebb0
    dcd 0x00008a01 // literal loaded at 0x037ceb8c
    dcd 0x040001c2 // literal loaded at 0x037ceb90
    dcd 0x00007ff8 // literal loaded at 0x037cebb8
    dcd 0x00008201 // literal loaded at 0x037cec24
}
#endif

#if ARM7_FUNCTION == 43
extern void FUN_037ceb28(void);
extern void OS_Terminate(void);
extern void TPi_CheckPenDown(void);
extern void TPi_ReadAdcXY(void);
extern void data_037feadc(void);
// rom: 0x037ced30 FUN_037ced30
asm void FUN_037ced30(void)
{
    stmfd sp!, {r2, r3, r4, r5, r6, r7, r8, sb, r10, lr}
    movs sb, r1
    mov r8, r2
    mov r6, #0
    ldr r4, [pc, #0x1a0]
    mov r10, r0
    strh r6, [r8]
    rsbmi sb, sb, #0
    bl TPi_CheckPenDown
    movs r7, r0
    bne L_037ced8c
    ldr r2, [r10]
    mov r0, #0x1000
    rsb r0, r0, #0
    ldr r1, [pc, #0x17c]
    and r0, r2, r0
    and r0, r0, r1
    bic r0, r0, #0x1000000
    bic r0, r0, #0x6000000
    orr r0, r0, #0x6000000
L_037ced80:
    str r0, [r10]
    strh r6, [r4]
    b L_037ceee0
L_037ced8c:
    add r5, sp, #4
    add r3, sp, #2
    mov r0, r5
    mov r1, sb
    mov r2, r6
    bl TPi_ReadAdcXY
    ldr r1, [r10]
    mov r0, r0, lsl #0x1e
    bic r1, r1, #0x6000000
    orr r1, r1, r0, lsr #5
    str r1, [r10]
    sub r0, r6, #0x1000
    and r3, r1, r0
    ldrh r2, [sp, #4]
    ldr r1, [pc, #0x124]
    mov r0, r5
    and r1, r2, r1
    orr r5, r3, r1
    str r5, [r10]
    add r3, sp, #0
    mov r1, sb
    mov r2, #1
    bl TPi_ReadAdcXY
    cmp r0, #2
    ldreq r1, [r10]
    mov r5, #0
    moveq r0, r1, lsl #5
    moveq r0, r0, lsr #0x1e
    orreq r0, r0, #2
    biceq r1, r1, #0x6000000
    moveq r0, r0, lsl #0x1e
    orreq r0, r1, r0, lsr #5
    streq r0, [r10]
    ldrh r1, [sp, #4]
    ldr r2, [r10]
    ldr r0, [pc, #0xcc]
    mov r1, r1, lsl #0x14
    and r0, r2, r0
    orr r2, r0, r1, lsr #8
    ldr r1, [pc, #0xc4]
    ldr r0, [pc, #0xc4]
    str r2, [r10]
    strh r1, [r0]
L_037cee38:
    bl FUN_037ceb28
    add r5, r5, #1
    cmp r5, #0xc
    blt L_037cee38
    ldr r1, [pc, #0xac]
    ldr r0, [pc, #0xa4]
    strh r1, [r0]
    bl FUN_037ceb28
    cmp r7, #2
    ldreq r0, [r10]
    biceq r0, r0, #0x6000000
    orreq r0, r0, #0x6000000
    streq r0, [r10]
    bl TPi_CheckPenDown
    cmp r0, #0
    beq L_037ceed0
    cmp r0, #1
    beq L_037ceea4
    cmp r0, #2
    ldreq r0, [r10]
    orreq r0, r0, #0x1000000
    biceq r0, r0, #0x6000000
    orreq r0, r0, #0x6000000
    streq r0, [r10]
    streqh r6, [r4]
    bne L_037ceedc
    b L_037ceee0
L_037ceea4:
    ldr r0, [r10]
    orr r0, r0, #0x1000000
    str r0, [r10]
    mov r0, #1
    strh r0, [r4]
    ldrh r0, [sp]
    ldrh r1, [sp, #2]
    cmp r1, r0
    movlo r1, r0
    strh r1, [r8]
    b L_037ceee0
L_037ceed0:
    ldr r0, [r10]
    bic r0, r0, #0x1000000
    b L_037ced80
L_037ceedc:
    bl OS_Terminate
L_037ceee0:
    ldmia sp!, {r2, r3, r4, r5, r6, r7, r8, sb, r10, lr}
    bx lr
    dcd data_037feadc // literal loaded at 0x037ced40
    dcd 0xff000fff // literal loaded at 0x037cee18
    dcd 0x00000fff // literal loaded at 0x037cedc4
    dcd 0x00008a01 // literal loaded at 0x037cee28
    dcd 0x040001c0 // literal loaded at 0x037cee4c
    dcd 0x00008201 // literal loaded at 0x037cee48
}
#endif

#if ARM7_FUNCTION == 44
extern void FUN_037cc8f8(void);
extern void FUN_037cc914(void);
extern void FUN_037cc92c(void);
extern void FUN_037cf498(void);
extern void FUN_037cf898(void);
extern void FUN_037cf8c0(void);
extern void FUN_037cf8cc(void);
extern void FUN_037d3ba8(void);
extern void MICi_GetSample12(void);
extern void MICi_GetSample8(void);
extern void OS_DisableIrq(void);
extern void OS_EnableIrqMask(void);
extern void OS_IsRunOnTwl(void);
extern void OS_RestoreIrq(void);
extern void SPIi_ReturnResult(void);
extern void data_037feae0_buf(void);
// rom: 0x037cf27c FUN_037cf27c
asm void FUN_037cf27c(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    ldr r7, [pc, #0x1ec]
    mov r6, r0
    mov r5, #2
    mov r4, #0
    bl OS_IsRunOnTwl
    cmp r0, #1
    bne L_037cf2a8
    mov r0, r6
    bl FUN_037d3ba8
    b L_037cf46c
L_037cf2a8:
    ldr r1, [r6, #4]
    cmp r1, #0x40
    beq L_037cf2c8
    cmp r1, #0x41
    beq L_037cf364
    cmp r1, #0x42
    beq L_037cf3e4
    b L_037cf46c
L_037cf2c8:
    bl OS_DisableIrq
    mov r4, r0
    mov r0, r5
    bl FUN_037cc8f8
    cmp r0, #0
    bne L_037cf2f4
    mov r0, r4
    bl OS_RestoreIrq
    ldr r0, [r6, #4]
    mov r1, #4
    b L_037cf3c8
L_037cf2f4:
    mov r0, r5
    bl FUN_037cc914
    mov r0, r4
    bl OS_RestoreIrq
    ldr r0, [r6, #8]
    and r0, r0, #1
    cmp r0, #1
    bne L_037cf328
    bl MICi_GetSample12
    ldr r1, [r6, #8]
    tst r1, #2
    eorne r0, r0, #0x8000
    b L_037cf338
L_037cf328:
    bl MICi_GetSample8
    ldr r1, [r6, #8]
    tst r1, #2
    eorne r0, r0, #0x80
L_037cf338:
    ldr r1, [pc, #0x138]
    strh r0, [r1]
    str r1, [r1, #-4]
    ldr r0, [r6, #4]
    mov r1, #0
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    bl SPIi_ReturnResult
    mov r0, #2
    bl FUN_037cc92c
    b L_037cf46c
L_037cf364:
    ldr r0, [r7, #0x20]
    cmp r0, #1
    bne L_037cf3d4
    strh r4, [r7, #0x3a]
    strh r4, [r7, #0x38]
    bl OS_DisableIrq
    mov r8, #0x40
    mov sb, r0
    mov r0, r8
    bl OS_EnableIrqMask
    ldr r1, [pc, #0xe8]
    mov r0, r8
    bl FUN_037cf898
    bl FUN_037cf8c0
    ldrh r1, [r7, #0x34]
    ldr r2, [pc, #0xd8]
    mov r0, sb
    strh r1, [r2]
    ldrh r1, [r7, #0x36]
    orr r1, r1, #0xc0
    strh r1, [r2, #2]
    str r5, [r7, #0x20]
    bl OS_RestoreIrq
    ldr r0, [r6, #4]
    mov r1, r4
L_037cf3c8:
    mov r0, r0, lsl #0x10
    mov r0, r0, lsr #0x10
    b L_037cf468
L_037cf3d4:
    mov r0, r1, lsl #0x10
    mov r0, r0, lsr #0x10
    mov r1, #3
    b L_037cf468
L_037cf3e4:
    ldr r1, [r7, #0x20]
    sub r0, r1, #3
    cmp r0, #1
    bhi L_037cf450
    ldr r2, [pc, #0x88]
    ldr r0, [pc, #0x88]
    ldrh r1, [r2]
    and r0, r1, r0
    strh r0, [r2]
    bl OS_DisableIrq
    mov r5, r0
    mov r1, r4
    mov r0, #0x40
    bl FUN_037cf898
    bl FUN_037cf8cc
    mov r0, r5
    bl OS_RestoreIrq
    ldr r0, [r7, #0x20]
    mov r1, r4
    cmp r0, #3
    bne L_037cf440
    mov r0, #0x42
    b L_037cf444
L_037cf440:
    mov r0, #0x51
L_037cf444:
    bl SPIi_ReturnResult
    str r4, [r7, #0x20]
    b L_037cf46c
L_037cf450:
    cmp r1, #3
    mov r1, #3
    bne L_037cf464
    mov r0, #0x42
    b L_037cf468
L_037cf464:
    mov r0, #0x51
L_037cf468:
    bl SPIi_ReturnResult
L_037cf46c:
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    bx lr
    dcd data_037feae0_buf // literal loaded at 0x037cf280
    dcd 0x02ffff94 // literal loaded at 0x037cf338
    dcd FUN_037cf498 // literal loaded at 0x037cf38c
    dcd 0x0400010c // literal loaded at 0x037cf3a0
    dcd 0x0400010e // literal loaded at 0x037cf3f4
    dcd 0x0000ff7f // literal loaded at 0x037cf3f8
}
#endif

#if ARM7_FUNCTION == 45
extern void FUN_037cc8f8(void);
extern void FUN_037cca38(void);
extern void MICi_GetSample12(void);
extern void MICi_GetSample8(void);
extern void SPIi_ReturnResult(void);
extern void SPIi_SendCommandMessage(void);
extern void data_037feae0_buf(void);
// rom: 0x037cf4cc FUN_037cf4cc
asm void FUN_037cf4cc(void)
{
    stmfd sp!, {r4, r5, r6, r7, lr}
    ldr r4, [pc, #0x14c]
    ldrh r5, [r4, #0x26]
    and r0, r5, #4
    cmp r0, #4
    ldrh r6, [r4, #0x38]
    ldrneh r7, [r4, #0x3a]
    ldreq r7, [pc, #0x138]
    bl FUN_037cca38
    cmp r0, #0
    bne L_037cf538
    mov r0, #2
    bl FUN_037cc8f8
    cmp r0, #0
    beq L_037cf538
    and r0, r5, #1
    cmp r0, #1
    bne L_037cf528
    bl MICi_GetSample12
    tst r5, #2
    moveq r7, r0
    eorne r7, r0, #0x8000
    b L_037cf538
L_037cf528:
    bl MICi_GetSample8
    tst r5, #2
    moveq r7, r0
    eorne r7, r0, #0x80
L_037cf538:
    and r0, r5, #1
    ldr r3, [pc, #0xe8]
    ldr r1, [r4, #0x2c]
    cmp r0, #1
    bne L_037cf568
    ldr r2, [r4, #0x28]
    strh r7, [r2, r1]!
    str r2, [r3, #0x390]
    add r3, r3, #0x394
    strh r7, [r3]
    add r1, r1, #2
    b L_037cf5a0
L_037cf568:
    and r7, r7, #0xff
    tst r1, #1
    bne L_037cf580
    mov r6, r7
    add r1, r1, #1
    b L_037cf5a0
L_037cf580:
    orr r0, r6, r7, lsl #8
    ldr r2, [r4, #0x28]
    sub r1, r1, #1
    strh r0, [r2, r1]!
    str r2, [r3, #0x390]
    add r3, r3, #0x394
    strh r0, [r3]
    add r1, r1, #2
L_037cf5a0:
    strh r6, [r4, #0x38]
    strh r7, [r4, #0x3a]
    ldr r0, [r4, #0x30]
    cmp r1, r0
    movhs r1, #0
    str r1, [r4, #0x2c]
    blo L_037cf61c
    ldrh r0, [r4, #0x24]
    and r0, r0, #0x10
    cmp r0, #0x10
    bne L_037cf5dc
    mov r0, #0x51
    mov r1, #0
    bl SPIi_ReturnResult
    b L_037cf61c
L_037cf5dc:
    mov r0, #2
    mov r1, #0x42
    mov r2, #0
    bl SPIi_SendCommandMessage
    cmp r0, #0
    bne L_037cf604
    mov r0, #0x51
    mov r1, #4
    bl SPIi_ReturnResult
    b L_037cf61c
L_037cf604:
    mov r0, #4
    str r0, [r4, #0x20]
    ldr r1, [pc, #0x1c]
    ldrh r0, [r1]
    bic r0, r0, #0x80
    strh r0, [r1]
L_037cf61c:
    ldmia sp!, {r4, r5, r6, r7, lr}
    bx lr
    dcd data_037feae0_buf // literal loaded at 0x037cf4d0
    dcd 0x0000ffff // literal loaded at 0x037cf4e8
    dcd 0x02fffc00 // literal loaded at 0x037cf53c
    dcd 0x0400010e // literal loaded at 0x037cf60c
}
#endif

#if ARM7_FUNCTION == 46
extern void FUN_037d0898(void);
extern void PXI_SetFifoRecvCallback(void);
extern void data_037feb40(void);
// rom: 0x037cfa1c FUN_037cfa1c
asm void FUN_037cfa1c(void)
{
    ldr r3, [pc, #0x14]
    mov r2, #0x80000000
    ldr r1, [pc, #0x10]
    ldr ip, [pc, #0x10]
    mov r0, #0xb
    str r2, [r3]
    bx ip
    dcd data_037feb40 // literal loaded at 0x037cfa1c
    dcd FUN_037d0898 // literal loaded at 0x037cfa24
    dcd PXI_SetFifoRecvCallback // literal loaded at 0x037cfa28
}
#endif

#if ARM7_FUNCTION == 47
extern void FUN_037c8814(void);
extern void FUN_037cc774(void);
extern void FUN_037cc7d8(void);
extern void FUN_037d0d14(void);
extern void FUN_037d10f4(void);
extern void FUN_037d1324(void);
extern void FUN_037d196c(void);
extern void FUN_037d1bc8(void);
extern void FUN_037d1dd0(void);
extern void FUN_037d2058(void);
extern void FUN_037d2a8c(void);
extern void FUN_037d31a0(void);
extern void FUN_037d31dc(void);
extern void FUN_037d3294(void);
extern void FUN_037d3b78(void);
extern void OS_DisableIrq(void);
extern void OS_IsRunOnTwl(void);
extern void OS_ReceiveMessage(void);
extern void OS_RestoreIrq(void);
extern void OS_SetPeriodicAlarm(void);
extern void data_037ff140(void);
extern void data_037ff168(void);
extern void data_037ff188(void);
// rom: 0x037d2ae4 FUN_037d2ae4
asm void FUN_037d2ae4(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x1c
    ldr r5, [pc, #0x68c]
    mov r8, #0
    ldrh r1, [r5]
    ldrh r0, [r5]
    and r1, r1, #0x4000
    and r0, r0, #0x2000
    mov r0, r0, asr #0xd
    str r8, [sp, #0x10]
    and r0, r0, #0xff
    str r0, [sp, #0xc]
    ldr r0, [pc, #0x668]
    mov r1, r1, asr #0xe
    sub r0, r0, #0x4000
    ldr r4, [pc, #0x660]
    str r0, [sp, #0x14]
    and r11, r1, #0xff
L_037d2b2c:
    ldr r0, [pc, #0x658]
    add r1, sp, #0x18
    mov r2, #1
    bl OS_ReceiveMessage
    ldr r1, [sp, #0x18]
    and r0, r1, #0xff0000
    mov r0, r0, lsr #0x10
    and r6, r0, #0xff
    cmp r6, #0xc2
    and sb, r1, #0xff
    bgt L_037d2bdc
    cmp r6, #0xc2
    bge L_037d3010
    cmp r6, #0x83
    bgt L_037d2ba4
    bge L_037d2e6c
    cmp r6, #0x81
    bgt L_037d2b98
    bge L_037d2d50
    cmp r6, #5
    bhi L_037d316c
    add r0, pc, r6, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    dcd 0x00b405dc // halfword switch table dispatched at 0x037d2b88
    dcd 0x00dc00c8 // halfword switch table dispatched at 0x037d2b88
    dcd 0x01ac00f0 // halfword switch table dispatched at 0x037d2b88
L_037d2b98:
    cmp r6, #0x82
    beq L_037d2d7c
    b L_037d316c
L_037d2ba4:
    cmp r6, #0x86
    bgt L_037d2bd0
    cmp r6, #0x85
    blt L_037d2bc4
    beq L_037d2fb4
    cmp r6, #0x86
    beq L_037d2f8c
    b L_037d316c
L_037d2bc4:
    cmp r6, #0x84
    beq L_037d2e90
    b L_037d316c
L_037d2bd0:
    cmp r6, #0xc1
    beq L_037d2ff8
    b L_037d316c
L_037d2bdc:
    cmp r6, #0xc7
    bgt L_037d2c20
    cmp r6, #0xc6
    blt L_037d2bfc
    beq L_037d3030
    cmp r6, #0xc7
    beq L_037d3038
    b L_037d316c
L_037d2bfc:
    cmp r6, #0xc4
    bgt L_037d2c14
    bge L_037d3020
    cmp r6, #0xc3
    beq L_037d3018
    b L_037d316c
L_037d2c14:
    cmp r6, #0xc5
    beq L_037d3028
    b L_037d316c
L_037d2c20:
    cmp r6, #0xfc
    bgt L_037d2c38
    bge L_037d30bc
    cmp r6, #0xfb
    beq L_037d3058
    b L_037d316c
L_037d2c38:
    cmp r6, #0xfe
    beq L_037d312c
    b L_037d316c
    mov r1, #0
    mov r0, r6
    str r1, [r4, #0x14]
    mov r2, r11
    b L_037d2e44
    mov r1, #0
    str r1, [r4, #0x14]
    ldr r2, [sp, #0xc]
    mov r0, r6
    b L_037d2e44
    ldrh r2, [r5]
    mov r0, r6
    mov r1, #0
    and r2, r2, #0xf
    b L_037d2e3c
    and r0, sb, #0x80
    movs r0, r0, asr #7
    ldrne r0, [r4, #4]
    cmpne r0, #0
    ldrneb r7, [r4, #2]
    bne L_037d2cc8
    mov r0, #0x40
    bl FUN_037d31a0
    mov r7, r0
    cmp r7, #0xff
    andne r7, r7, #0x1f
    bne L_037d2cc8
    mov r0, #0
    str r0, [r4, #0x14]
    mov r0, r6
    mov r1, #5
    mov r2, #0
    bl FUN_037d2a8c
L_037d2cc8:
    and r0, sb, #0x40
    movs r0, r0, asr #6
    beq L_037d2d28
    cmp r7, #2
    movlo r7, #0
    blo L_037d2d28
    cmp r7, #5
    movlo r7, #1
    blo L_037d2d28
    cmp r7, #9
    movlo r7, #2
    blo L_037d2d28
    cmp r7, #0xe
    movlo r7, #3
    blo L_037d2d28
    cmp r7, #0x13
    movlo r7, #4
    blo L_037d2d28
    cmp r7, #0x18
    movlo r7, #5
    blo L_037d2d28
    cmp r7, #0x1d
    movlo r7, #6
    movhs r7, #7
L_037d2d28:
    mov r0, r6
    mov r2, r7
L_037d2d30:
    mov r1, #0
    str r1, [r4, #0x14]
    b L_037d2e44
    mov r1, #0
    str r1, [r4, #0x14]
    ldr r2, [sp, #0x10]
    mov r0, r6
    b L_037d2e44
L_037d2d50:
    cmp sb, #1
    movhi sb, #0
    cmp r8, #0
    ldreqh r0, [r5]
    mov r2, r11
    biceq r0, r0, #0x4000
    orreq r0, r0, sb, lsl #14
    streqh r0, [r5]
    mov r11, sb
    mov r0, r6
    b L_037d2d30
L_037d2d7c:
    bl OS_DisableIrq
    mov r7, r0
    bl OS_IsRunOnTwl
    cmp r0, #1
    cmpeq r8, #0
    bne L_037d2e4c
    bl FUN_037d3b78
    cmp r0, #0
    bne L_037d2e4c
    ldr r10, [sp, #0xc]
    cmp sb, #1
    movhi sb, #0
    str sb, [sp, #0xc]
    mov r0, r7
    ldrh r7, [r5]
    ldrh r2, [r5]
    ldr r1, [sp, #0x14]
    and r1, r2, r1
    strh r1, [r5]
    bl OS_RestoreIrq
    ldr r0, [r4, #0x18]
    bl FUN_037cc774
    mov r0, #1
    mov r1, r0
    mov r2, r0
    bl FUN_037d10f4
    ldrh r0, [r5]
    cmp sb, #1
    bic r0, r0, #0x2000
    orr r0, r0, sb, lsl #13
    strh r0, [r5]
    moveq r0, #1
    movne r0, #0
    bl FUN_037d0d14
    mov r0, #1
    mov r1, r0
    mov r2, r0
    bl FUN_037d1324
    ldr r0, [r4, #0x18]
    bl FUN_037cc7d8
    and r0, r7, #0x8000
    mov r3, r0, lsl #0x10
    mov r0, r6
    ldrh r6, [r5]
    mov r2, r10
    orr r3, r6, r3, lsr #16
    strh r3, [r5]
    mov r1, #0
L_037d2e3c:
    mov r3, r1
    str r3, [r4, #0x14]
L_037d2e44:
    bl FUN_037d2a8c
    b L_037d2b2c
L_037d2e4c:
    mov r0, r7
    bl OS_RestoreIrq
L_037d2e54:
    mov r1, #0
    str r1, [r4, #0x14]
    mov r0, r6
    mov r1, #4
L_037d2e64:
    mov r2, #0
    b L_037d2e44
L_037d2e6c:
    ldrh r2, [r5]
    cmp sb, #8
    bic r1, r2, #0xf
    movhi sb, #8
    orr r1, r1, sb
    mov r0, r6
    strh r1, [r5]
    and r2, r2, #0xf
    b L_037d2d30
L_037d2e90:
    mov r0, #0x40
    bl FUN_037d31a0
    and r10, r0, #0x1f
    and r0, sb, #0x40
    and r7, sb, #0x1f
    movs r0, r0, asr #6
    beq L_037d2f04
    cmp r7, #0
    moveq r7, #0
    beq L_037d2f0c
    cmp r7, #1
    moveq r7, #2
    beq L_037d2f0c
    cmp r7, #2
    moveq r7, #6
    beq L_037d2f0c
    cmp r7, #3
    moveq r7, #0xb
    beq L_037d2f0c
    cmp r7, #4
    moveq r7, #0x10
    beq L_037d2f0c
    cmp r7, #5
    moveq r7, #0x15
    beq L_037d2f0c
    cmp r7, #6
    moveq r7, #0x1a
    movne r7, #0x1f
    b L_037d2f0c
L_037d2f04:
    cmp r7, #0x1f
    movhi r7, #0x1f
L_037d2f0c:
    cmp r7, r10
    beq L_037d2f20
    ldr r0, [r4, #4]
    cmp r0, #0
    beq L_037d2f28
L_037d2f20:
    strb r7, [r4, #2]
    b L_037d2f6c
L_037d2f28:
    mov r0, r7
    bl FUN_037d31dc
    cmp r0, #1
    mov r2, #0
    bne L_037d2f78
    mov r0, #1
    str r0, [r4, #4]
    ldr r0, [pc, #0x244]
    strb r7, [r4, #2]
    str r0, [sp, #4]
    mov r0, #0
    str r0, [sp, #8]
    ldr r3, [pc, #0x234]
    str r0, [sp]
    ldr r0, [pc, #0x230]
    mov r1, r3
    bl OS_SetPeriodicAlarm
L_037d2f6c:
    mov r0, r6
    mov r2, r10
    b L_037d2d30
L_037d2f78:
    mov r1, #0
    str r1, [r4, #0x14]
    mov r0, r6
    mov r1, #5
    b L_037d2e44
L_037d2f8c:
    mov r0, #0x40
    bl FUN_037d31a0
    and r0, r0, #0x1f
    cmp sb, r0
    beq L_037d2fa8
    mov r0, sb
    bl FUN_037d31dc
L_037d2fa8:
    mov r0, #0
    str r0, [r4, #0x14]
    b L_037d2b2c
L_037d2fb4:
    bl OS_IsRunOnTwl
    cmp r0, #1
    bne L_037d2ff4
    ldr r7, [sp, #0x10]
    cmp sb, #3
    movhi sb, #0
    cmp r8, #0
    str sb, [sp, #0x10]
    bne L_037d2ff0
    ldr r0, [r4, #0x18]
    bl FUN_037cc774
    mov r0, sb
    bl FUN_037d1dd0
    ldr r0, [r4, #0x18]
    bl FUN_037cc7d8
L_037d2ff0:
    b L_037d2d28
L_037d2ff4:
    b L_037d2e54
L_037d2ff8:
    strb sb, [r4, #1]
L_037d2ffc:
    mov r0, r6
    mov r1, #0
L_037d3004:
    str r1, [r4, #0x14]
    mov r2, r1
    b L_037d2e44
L_037d3010:
    strh r1, [r4, #0x1c]
    b L_037d2ffc
L_037d3018:
    strh r1, [r4, #0x1e]
    b L_037d2ffc
L_037d3020:
    strh r1, [r4, #0x20]
    b L_037d2ffc
L_037d3028:
    strh r1, [r4, #0x22]
    b L_037d2ffc
L_037d3030:
    strh r1, [r4, #0x24]
    b L_037d2ffc
L_037d3038:
    ldr r0, [r4, #0x18]
    bl FUN_037cc774
    ldrb r0, [r4, #1]
    ldr r1, [pc, #0x150]
    bl FUN_037d2058
    ldr r0, [r4, #0x18]
    bl FUN_037cc7d8
    b L_037d2ffc
L_037d3058:
    bl OS_IsRunOnTwl
    cmp r0, #1
    bne L_037d30b8
    cmp r8, #1
    beq L_037d30b4
    ldrh r0, [r5]
    and r0, r0, #0xf
    strb r0, [r4]
    ldrh r0, [r5]
    bic r0, r0, #0xf
    strh r0, [r5]
    ldr r0, [r4, #0x18]
    bl FUN_037cc774
    ldrh r1, [r5]
    ldr r0, [pc, #0xec]
    and r0, r1, r0
    strh r0, [r5]
    bl FUN_037d196c
    ldr r0, [r4, #0x18]
    bl FUN_037cc7d8
    mov r0, #1
    str r0, [r4, #0xc]
    mov r8, r0
L_037d30b4:
    b L_037d311c
L_037d30b8:
    b L_037d2e54
L_037d30bc:
    ldrh r7, [r5]
    bl OS_IsRunOnTwl
    cmp r0, #1
    bne L_037d3128
    cmp r8, #1
    bne L_037d311c
    ldr r0, [r4, #0x18]
    bl FUN_037cc774
    bl FUN_037d1bc8
    ldrh r1, [r5]
    ldr r0, [sp, #0x10]
    bic r1, r1, #0x4000
    orr r1, r1, r11, lsl #14
    strh r1, [r5]
    bl FUN_037d1dd0
    ldr r0, [r4, #0x18]
    bl FUN_037cc7d8
    ldrb r0, [r4]
    bic r1, r7, #0xf
    orr r0, r1, r0
    mov r8, #0
    strh r0, [r5]
    mov r0, r8
    str r0, [r4, #0xc]
L_037d311c:
    mov r0, r6
    mov r2, sb
    b L_037d2d30
L_037d3128:
    b L_037d2e54
L_037d312c:
    mov r0, #0x20
    bl FUN_037c8814
    ands r0, r0, #0xff
    mov r1, #0
    bne L_037d3148
    mov r0, r6
    b L_037d3004
L_037d3148:
    cmp r0, #0x20
    mov r0, r6
    bne L_037d3160
    str r1, [r4, #0x14]
    mov r2, #1
    b L_037d2e44
L_037d3160:
    str r1, [r4, #0x14]
    mov r1, #5
    b L_037d2e64
L_037d316c:
    mov r1, #0
    str r1, [r4, #0x14]
    mov r0, r6
    mov r1, #1
    b L_037d2e64
    dcd 0x04004700 // literal loaded at 0x037d2aec
    dcd 0x0000bfff // literal loaded at 0x037d3090
    dcd data_037ff140 // literal loaded at 0x037d2b20
    dcd data_037ff168 // literal loaded at 0x037d2b2c
    dcd FUN_037d3294 // literal loaded at 0x037d2f44
    dcd 0x0001538e // literal loaded at 0x037d2f58
    dcd data_037ff188 // literal loaded at 0x037d2f60
    dcd 0x037ff15c // literal loaded at 0x037d3044
}
#endif

#if ARM7_FUNCTION == 48
extern void FUN_037c39bc(void);
extern void FUN_037d2624(void);
extern void FUN_037d278c(void);
// rom: 0x037d35bc FUN_037d35bc
asm void FUN_037d35bc(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x38
    mov r3, #0
    strb r3, [sp]
    mov r8, r0
    mov r7, r1
    mov r0, #3
    mov r1, #9
    mov r6, r2
    add sb, sp, #2
    add r10, sp, #0xc
    mov r4, #1
    bl FUN_037d2624
    strb r0, [sp]
    ldrb r0, [sp]
    and r0, r0, #0xc0
    cmp r0, #0x40
    moveq r4, #0
    cmp r4, #0
    ldreq r1, [r8]
    moveq r0, #1
    biceq r1, r1, #0x1000000
    biceq r1, r1, #0x6000000
    orreq r1, r1, #0x6000000
    streq r1, [r8]
    beq L_037d3834
    mov r0, #3
    mov r1, #0xe
    bl FUN_037d2624
    tst r0, #2
    movne r0, #0
    bne L_037d3834
    add r4, sp, #0x16
    mov r0, #0xfc
    mov r2, r4
    mov r1, #1
    mov r3, #0x14
    bl FUN_037d278c
    mov r2, #0
L_037d3658:
    add r0, r4, r2, lsl #1
    ldrb r5, [r4, r2, lsl #1]
    ldrb r0, [r0, #1]
    add r3, r2, #5
    orr r0, r0, r5, lsl #8
    mov r1, r2, lsl #1
    add r2, r2, #1
    add r11, r4, r3, lsl #1
    ldrb r5, [r4, r3, lsl #1]
    ldrb r3, [r11, #1]
    strh r0, [r10, r1]
    orr r3, r3, r5, lsl #8
    strh r3, [sb, r1]
    cmp r2, #5
    blt L_037d3658
    mov r2, #0
    b L_037d36c4
L_037d369c:
    mov r1, r2, lsl #1
    ldrh r0, [r10, r1]
    tst r0, #0xf000
    bne L_037d36b8
    ldrh r0, [sb, r1]
    tst r0, #0xf000
    beq L_037d36c0
L_037d36b8:
    mov r0, #0
    b L_037d3834
L_037d36c0:
    add r2, r2, #1
L_037d36c4:
    cmp r2, #5
    blt L_037d369c
    mov r2, #0
    mov r3, r2
L_037d36d4:
    mov r4, r3, lsl #1
    ldrh r0, [r10, r4]
    ldrh r11, [sb, r4]
    add r1, r3, #1
    b L_037d371c
L_037d36e8:
    mov r4, r1, lsl #1
    mov r5, r1, lsl #1
    ldrh r4, [r10, r4]
    ldrh r5, [sb, r5]
    subs r4, r0, r4
    rsbmi r4, r4, #0
    subs r5, r11, r5
    rsbmi r5, r5, #0
    cmp r4, r5
    movle r4, r5
    cmp r4, r2
    movgt r2, r4
    add r1, r1, #1
L_037d371c:
    cmp r1, #5
    blt L_037d36e8
    add r3, r3, #1
    cmp r3, #4
    blt L_037d36d4
    mov r0, #0
    mov r4, r0
    mov r5, r0
    mov r1, r0
    strh r2, [r6]
    b L_037d37bc
L_037d3748:
    mov r0, r1, lsl #1
    ldrh r11, [sb, r0]
    ldrh ip, [r10, r0]
    mov r5, #0
    mov r0, ip
    mov r4, r11
    mov r2, r5
L_037d3764:
    cmp r1, r2
    beq L_037d37a4
    mov r3, r2, lsl #1
    ldrh r3, [r10, r3]
    subs r6, ip, r3
    rsbmi r6, r6, #0
    cmp r6, r7
    bge L_037d37a4
    mov r6, r2, lsl #1
    ldrh r6, [sb, r6]
    subs lr, r11, r6
    rsbmi lr, lr, #0
    cmp lr, r7
    addlt r0, r0, r3
    addlt r4, r4, r6
    addlt r5, r5, #1
L_037d37a4:
    add r2, r2, #1
    cmp r2, #5
    blt L_037d3764
    cmp r5, #2
    bge L_037d37c4
    add r1, r1, #1
L_037d37bc:
    cmp r1, #4
    blt L_037d3748
L_037d37c4:
    add r1, r5, #1
    bl FUN_037c39bc
    mov r1, #0x1000
    rsb r1, r1, #0
    ldr r2, [r8]
    and r0, r0, r1, lsr #20
    and r1, r2, r1
    orr r0, r1, r0
    str r0, [r8]
    mov r0, r4
    add r1, r5, #1
    bl FUN_037c39bc
    ldr r2, [r8]
    ldr r1, [pc, #0x40]
    mov r0, r0, lsl #0x14
    and r1, r2, r1
    orr r0, r1, r0, lsr #8
    orr r0, r0, #0x1000000
    str r0, [r8]
    ldr r1, [r8]
    mov r0, #0
    cmp r5, #2
    movlt r0, #3
    mov r0, r0, lsl #0x1e
    bic r1, r1, #0x6000000
    orr r0, r1, r0, lsr #5
    str r0, [r8]
    mov r0, #1
L_037d3834:
    add sp, sp, #0x38
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd 0xff000fff // literal loaded at 0x037d37f8
}
#endif

#if ARM7_FUNCTION == 49
extern void data_037e4f48(void);
extern void data_037e4f84(void);
extern void data_037fc5ac(void);
extern void data_037ff458(void);
// rom: 0x037d4108 FUN_037d4108
asm void FUN_037d4108(void)
{
    stmdb sp!, {lr}
    ldr ip, [pc, #0x2b8]
    ldrh r0, [ip]
    tst r0, r0
    ldmeqia sp!, {pc}
    ldr ip, [pc, #0x2ac]
    ldrh r0, [ip, #2]
    add r0, r0, #1
    strh r0, [ip, #2]
    cmp r0, #2
    beq L_037d4310
    cmp r0, #1
    beq L_037d4148
    mov r0, #0
    strh r0, [ip, #2]
    ldmia sp!, {pc}
L_037d4148:
    mrs r0, spsr
    stmdb sp!, {r0}
    stmdb sp, {sp, lr} ^
    sub sp, sp, #8
    msr cpsr_c, #0x9f
    ldr ip, [pc, #0x270]
    ldr sp, [ip, #4]
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, ip}
L_037d4168:
    ldr ip, [pc, #0x268]
    ldr r11, [pc, #0x260]
    ldr r10, [pc, #0x264]
    ldr sb, [r11, #0xc]
    ldr r8, [r11, #8]
    ldrh r7, [ip, #0x1c]
    ldr r6, [ip, #0x14]
    ldrh r5, [ip, #0x18]
    ldr r4, [ip, #0x10]
    orr r1, r7, sb
    and r1, r1, r5
    orr r0, r6, r8
    and r0, r0, r4
    ldr r3, [r10, #4]
    ldr r2, [r10]
    tst r1, r3
    tsteq r0, r2
    beq L_037d41ec
    bic sb, sb, r3
    str sb, [r11, #0xc]
    bic r8, r8, r2
    str r8, [r11, #8]
    tst r7, r3
    strneh r3, [ip, #0x1c]
    tst r6, r2
    strne r2, [ip, #0x14]
    tst r1, r3
    ldrne r1, [pc, #0x204]
    ldrne r0, [r10, #0xc]
    ldreq r1, [pc, #0x200]
    ldreq r0, [r10, #8]
    ldr r0, [r1, r0, lsl #2]
    b L_037d4294
L_037d41ec:
    ldr r3, [pc, #0x1f4]
    bics r3, r1, r3
    beq L_037d4208
    bic sb, sb, r3
    str sb, [r11, #0xc]
    tst r7, r3
    strneh r3, [ip, #0x1c]
L_037d4208:
    ldr r2, [pc, #0x1dc]
    bics r2, r0, r2
    beq L_037d4224
    bic r8, r8, r2
    str r8, [r11, #8]
    tst r6, r2
    strne r2, [ip, #0x14]
L_037d4224:
    bic r1, r1, r3
    bics r0, r0, r2
    tsteq r1, r1
    beq L_037d42a4
    mov r4, #1
    add r5, r10, #4
L_037d423c:
    ldr r3, [r5, r4, lsl #4]
    ldr r2, [r10, r4, lsl #4]
    tst r3, r1
    tsteq r2, r0
    addeq r4, r4, #1
    beq L_037d423c
    bic sb, sb, r3
    str sb, [r11, #0xc]
    bic r8, r8, r2
    str r8, [r11, #8]
    tst r7, r3
    strneh r3, [ip, #0x1c]
    tst r6, r2
    strne r2, [ip, #0x14]
    add r10, r10, r4, lsl #4
    tst r1, r3
    ldrne r1, [pc, #0x15c]
    ldrne r0, [r10, #0xc]
    ldreq r1, [pc, #0x158]
    ldreq r0, [r10, #8]
    ldr r0, [r1, r0, lsl #2]
    msr cpsr_c, #0x1f
L_037d4294:
    mov lr, pc
    bx r0
    msr cpsr_c, #0x9f
    b L_037d4168
L_037d42a4:
    ldr ip, [pc, #0x12c]
    ldr r11, [pc, #0x124]
    ldr sb, [r11, #0xc]
    ldr r8, [r11, #8]
    ldrh r5, [ip, #0x18]
    ldr r4, [ip, #0x10]
    bics r1, sb, r5
    bicne sb, sb, r1
    strne sb, [r11, #0xc]
    bics r0, r8, r4
    bicne r8, r8, r0
    strne r8, [r11, #8]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, ip}
    msr cpsr_c, #0x92
    ldmia sp, {sp, lr} ^
    mov r0, r0
    add sp, sp, #8
    ldmia sp!, {r0}
    msr spsr_fc, r0
    ldr ip, [pc, #0xd8]
    ldrh r0, [ip, #2]
    sub r0, r0, #1
    strh r0, [ip, #2]
    ldr r0, [pc, #0xe8]
    mov lr, pc
    bx r0
    ldmia sp!, {pc}
L_037d4310:
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, ip}
    ldr ip, [pc, #0xbc]
    ldr r10, [pc, #0xbc]
    ldrh r7, [ip, #0x1c]
    ldr r6, [ip, #0x14]
    ldrh r5, [ip, #0x18]
    ldr r4, [ip, #0x10]
    and r1, r7, r5
    and r0, r6, r4
    ldr r3, [r10, #4]
    ldr r2, [r10]
    tst r0, r2
    beq L_037d4354
    str r2, [ip, #0x14]
    ldr r0, [r10, #8]
    ldr r1, [pc, #0x90]
    b L_037d4368
L_037d4354:
    tst r1, r3
    beq L_037d4374
    strh r3, [ip, #0x1c]
    ldr r0, [r10, #0xc]
    ldr r1, [pc, #0x74]
L_037d4368:
    ldr r0, [r1, r0, lsl #2]
    mov lr, pc
    bx r0
L_037d4374:
    ldr ip, [pc, #0x5c]
    ldr r11, [pc, #0x54]
    ldr sb, [r11, #0xc]
    ldr r8, [r11, #8]
    ldrh r7, [ip, #0x1c]
    ldr r6, [ip, #0x14]
    ldr r5, [ip, #0x18]
    ldr r4, [ip, #0x10]
    ands r1, r7, r5
    orrne sb, sb, r1
    strne sb, [r11, #0xc]
    strneh r1, [ip, #0x1c]
    ands r0, r6, r4
    orrne r8, r8, r0
    strne r8, [r11, #8]
    strne r0, [ip, #0x14]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, ip}
    ldr ip, [pc, #0x10]
    ldrh r0, [ip, #2]
    sub r0, r0, #1
    strh r0, [ip, #2]
    ldmia sp!, {pc}
    dcd 0x04000208 // literal loaded at 0x037d410c
    dcd data_037fc5ac // literal loaded at 0x037d43b8
    dcd data_037ff458 // literal loaded at 0x037d4378
    dcd 0x04000200 // literal loaded at 0x037d4374
    dcd 0x037dd24c // literal loaded at 0x037d4318
    dcd data_037e4f48 // literal loaded at 0x037d4364
    dcd data_037e4f84 // literal loaded at 0x037d434c
    dcd 0x00007ff7 // literal loaded at 0x037d41ec
    dcd 0xffffffff // literal loaded at 0x037d4208
    dcd 0x037c3e90 // literal loaded at 0x037d4300
}
#endif

#if ARM7_FUNCTION == 50
extern void FUN_037d4b3c(void);
extern void FUN_037d4b8c(void);
extern void FUN_037d5cfc(void);
extern void data_037ff468(void);
// rom: 0x037d5e58 FUN_037d5e58
asm void FUN_037d5e58(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x1c
    mov r7, r0
    ldr r4, [r7, #0xd4]
L_037d5e68:
    mov r6, #0
    mov r0, r7
    bl FUN_037d5cfc
    cmp r0, #0
    ldrge r0, [r7, #0xb0]
    cmpge r0, #0
    bne L_037d5f50
    ldr r5, [pc, #0xd4]
    ldr r0, [r5]
    add r0, r0, #0x58
    bl FUN_037d4b3c
    cmp r0, #0
    blt L_037d5f50
    ldr r0, [r5]
    add r3, sp, #0
    ldr r2, [r0, #0x54]
    mov r0, #1
    b L_037d5efc
L_037d5eb0:
    sub r1, r2, #0
    ldr r8, [r1, #0x34]
    cmp r8, r4
    bne L_037d5ef8
    ldrb ip, [r1, #0x48]
    ldrb r8, [r4, #0x188]
    mov ip, r0, lsl ip
    and lr, ip, #0xff
    tst lr, r8
    movne ip, r8
    mvnne r8, lr
    andne r8, r8, #0xff
    andne r8, ip, r8
    strneb r8, [r4, #0x188]
    ldrne r8, [r1, #0x20]
    cmpne r8, #0
    strne r1, [r3, r6, lsl #2]
    addne r6, r6, #1
L_037d5ef8:
    ldr r2, [r2, #4]
L_037d5efc:
    ldr r1, [r5]
    add r1, r1, #0x50
    cmp r2, r1
    bne L_037d5eb0
    ldr r0, [pc, #0x4c]
    mov r5, #0
    strb r5, [r4, #0x188]
    ldr r0, [r0]
    add r0, r0, #0x58
    bl FUN_037d4b8c
    add r8, sp, #0
    b L_037d5f44
L_037d5f2c:
    ldr r1, [r8, r5, lsl #2]
    ldr r0, [r1, #0x28]
    ldr r1, [r1, #0x20]
    mov lr, pc
    bx r1
    add r5, r5, #1
L_037d5f44:
    cmp r5, r6
    blo L_037d5f2c
    b L_037d5e68
L_037d5f50:
    mov r0, #0
    add sp, sp, #0x1c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, lr}
    bx lr
    dcd data_037ff468 // literal loaded at 0x037d5f0c
}
#endif

#if ARM7_FUNCTION == 51
extern void FUN_037da0cc(void);
extern void SPIi_ReturnResult(void);
extern void SPIi_SendCommandMessage(void);
extern void data_03800b50(void);
// rom: 0x037d9cac FUN_037d9cac
asm void FUN_037d9cac(void)
{
    stmfd sp!, {r2, r3, r4, r5, r6, r7, r8, lr}
    tst r0, #0x2000000
    beq L_037d9cd8
    ldr r1, [pc, #0x1a4]
    mov r4, #0
    mov r3, r4
L_037d9cc4:
    mov r2, r4, lsl #1
    add r4, r4, #1
    strh r3, [r1, r2]
    cmp r4, #0x10
    blt L_037d9cc4
L_037d9cd8:
    ldr r1, [pc, #0x184]
    and r2, r0, #0xf0000
    mov r2, r2, lsr #0x10
    mov r2, r2, lsl #1
    strh r0, [r1, r2]
    tst r0, #0x1000000
    beq L_037d9e5c
    ldr r4, [pc, #0x16c]
    ldrh r0, [r4]
    and r1, r0, #0xff00
    mov r1, r1, lsl #8
    mov r5, r1, lsr #0x10
    sub r1, r5, #0x20
    cmp r1, #0xd
    bhi L_037d9d3c
    add r1, pc, r1, lsl #1
    ldrh r1, [r1, #4]
    add pc, pc, r1
    dcd 0x00240024 // halfword switch table dispatched at 0x037d9d1c
    dcd 0x00240024 // halfword switch table dispatched at 0x037d9d1c
    dcd 0x00240018 // halfword switch table dispatched at 0x037d9d1c
    dcd 0x00180018 // halfword switch table dispatched at 0x037d9d1c
    dcd 0x00180018 // halfword switch table dispatched at 0x037d9d1c
    dcd 0x00180018 // halfword switch table dispatched at 0x037d9d1c
    dcd 0x00240018 // halfword switch table dispatched at 0x037d9d1c
L_037d9d3c:
    mov r0, r5
    mov r1, #1
    b L_037d9e58
    sub r1, r5, #0x22
    cmp r1, #0xa
    bhi L_037d9e30
    add r1, pc, r1, lsl #1
    ldrh r1, [r1, #4]
    add pc, pc, r1
    dcd 0x00400014 // halfword switch table dispatched at 0x037d9d5c
    dcd 0x00800040 // halfword switch table dispatched at 0x037d9d5c
    dcd 0x00c00080 // halfword switch table dispatched at 0x037d9d5c
    dcd 0x00cc00c0 // halfword switch table dispatched at 0x037d9d5c
    dcd 0x00cc00cc // halfword switch table dispatched at 0x037d9d5c
    dcd 0x00120014 // halfword switch table dispatched at 0x037d9d5c
    ldrh r2, [r4, #4]
    ldrh r1, [r4, #2]
    mov r0, r0, lsl #0x18
    and r2, r2, #0xff00
    orr r0, r0, r1, lsl #8
    orr r8, r0, r2, lsr #8
    mov r0, r8
    bl FUN_037da0cc
    cmp r0, #0
    bne L_037d9e30
    b L_037d9e00
    ldrh r1, [r4, #8]
    ldrh r0, [r4, #0xa]
    orr r8, r0, r1, lsl #16
    mov r0, r8
    bl FUN_037da0cc
    cmp r0, #0
    bne L_037d9dc4
    b L_037d9e00
L_037d9dc4:
    ldrh r0, [r4]
    ldrh r2, [r4, #2]
    mov r3, r0, lsl #0x18
    ldrh r1, [r4, #4]
    ldrh r0, [r4, #6]
    orr r6, r2, r3, lsr #8
    orr r7, r0, r1, lsl #16
    b L_037d9e30
    ldrh r1, [r4, #6]
    ldrh r0, [r4, #8]
    orr r8, r0, r1, lsl #16
    mov r0, r8
    bl FUN_037da0cc
    cmp r0, #0
    bne L_037d9e0c
L_037d9e00:
    mov r0, r5
    mov r1, #2
    b L_037d9e58
L_037d9e0c:
    ldrh r1, [r4]
    ldrh r0, [r4, #2]
    mov r1, r1, lsl #0x18
    ldrh r7, [r4, #4]
    orr r6, r0, r1, lsr #8
    b L_037d9e30
    ldrh r1, [r4, #2]
    mov r0, r0, lsl #0x18
    orr r6, r1, r0, lsr #8
L_037d9e30:
    mov r1, r5
    mov r3, r6
    mov r0, #1
    mov r2, #3
    stmia sp, {r7, r8}
    bl SPIi_SendCommandMessage
    cmp r0, #0
    bne L_037d9e5c
    mov r0, r5
    mov r1, #4
L_037d9e58:
    bl SPIi_ReturnResult
L_037d9e5c:
    ldmia sp!, {r2, r3, r4, r5, r6, r7, r8, lr}
    bx lr
    dcd data_03800b50 // literal loaded at 0x037d9cd8
    dcd data_03800b50 // literal loaded at 0x037d9cf4
}
#endif

#if ARM7_FUNCTION == 52
extern void FUN_037c3bc8(void);
extern void FUN_037c87bc(void);
extern void FUN_037c87dc(void);
extern void FUN_037dacc0(void);
extern void FUN_037dadfc(void);
extern void FUN_037db260(void);
extern void FUN_037db2e8(void);
extern void FUN_037db39c(void);
extern void FUN_037db4e4(void);
extern void FUN_037db510(void);
extern void FUN_037db848(void);
extern void FUN_037db874(void);
extern void FUN_037db8ac(void);
extern void FUN_037db8d8(void);
extern void FUN_037e4d84(void);
extern void OS_CreateThread(void);
extern void OS_DisableIrq(void);
extern void OS_EnableIrqMask(void);
extern void OS_InitMessageQueue(void);
extern void OS_InitMutex(void);
extern void OS_RestoreIrq(void);
extern void OS_SetIrqFunction(void);
extern void OS_WakeupThreadDirect(void);
extern void PXI_Init_Veneer(void);
extern void PXI_SetFifoRecvCallback(void);
extern void data_02fffde8(void);
extern void data_03800b70(void);
extern void data_03800b74(void);
extern void data_03800b8c(void);
// rom: 0x037da8cc RTC_Init
asm void RTC_Init(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x10
    mov r8, r0
    bl OS_DisableIrq
    ldr r2, [pc, #0x25c]
    ldrh r1, [r2]
    cmp r1, #0
    beq L_037da8f0
    b L_037dab30
L_037da8f0:
    ldr r1, [pc, #0x24c]
    mov r3, #1
    strh r3, [r2]
    str r3, [r1, #0x1d4]
    bl OS_RestoreIrq
    add r0, sp, #8
    bl FUN_037db848
    add r0, sp, #0xa
    bl FUN_037db8ac
    ldrh r0, [sp, #8]
    mov r1, r0, lsl #0x18
    movs r1, r1, lsr #0x1f
    bne L_037da940
    mov r0, r0, lsl #0x19
    movs r0, r0, lsr #0x1f
    bne L_037da940
    ldrh r0, [sp, #0xa]
    mov r0, r0, lsl #0x18
    movs r0, r0, lsr #0x1f
    beq L_037da968
L_037da940:
    ldrh r1, [sp, #8]
    add r0, sp, #8
    bic r1, r1, #1
    orr r1, r1, #1
    strh r1, [sp, #8]
    bl FUN_037db874
    mov r1, #0x8000
    add r0, sp, #0xc
    strh r1, [sp, #0xc]
    bl FUN_037e4d84
L_037da968:
    ldrh r0, [sp, #8]
    mov r1, r0, lsl #0x1b
    movs r1, r1, lsr #0x1f
    bne L_037da984
    mov r0, r0, lsl #0x1a
    movs r0, r0, lsr #0x1f
    beq L_037da9a4
L_037da984:
    ldrh r1, [sp, #0xa]
    add r0, sp, #0xa
    bic r1, r1, #0xf
    strh r1, [sp, #0xa]
    ldrh r1, [sp, #0xa]
    bic r1, r1, #0x40
    strh r1, [sp, #0xa]
    bl FUN_037db8d8
L_037da9a4:
    ldr r4, [pc, #0x19c]
    mov r0, r4
    bl FUN_037db4e4
    ldr r0, [r4]
    mov r0, r0, lsl #0xa
    mov r0, r0, lsr #0x1a
    bl FUN_037db2e8
    ldr r1, [r4]
    mov r5, r0
    mov r0, r1, lsl #0x13
    mov r0, r0, lsr #0x1b
    bl FUN_037db2e8
    ldr r1, [r4]
    mov r6, r0
    mov r0, r1, lsl #0x18
    mov r0, r0, lsr #0x18
    bl FUN_037db2e8
    sub r1, r6, #1
    cmp r1, #1
    add r7, r0, #0x7d0
    subls r7, r7, #1
    mov r0, r7
    mov r1, #0x190
    addls r6, r6, #0xc
    bl FUN_037c3bc8
    mov r4, r0
    mov r0, r7
    mov r1, #0x64
    bl FUN_037c3bc8
    mov r1, #0xd
    mul r1, r6, r1
    mov r6, r0
    add r0, r1, #8
    mov r1, #5
    bl FUN_037c3bc8
    add r1, r7, r7, lsr #2
    sub r1, r1, r6
    add r1, r4, r1
    add r0, r1, r0
    add r0, r5, r0
    mov r1, #7
    bl FUN_037c3bc8
    ldr r0, [pc, #0xf4]
    ldr r2, [r0]
    mov r3, r2, lsl #5
    mov r3, r3, lsr #0x1d
    cmp r3, r1
    beq L_037daa78
    bic r2, r2, #0x7000000
    mov r1, r1, lsl #0x1d
    orr r1, r2, r1, lsr #5
    str r1, [r0]
    bl FUN_037db510
L_037daa78:
    mov r0, #1
    bl FUN_037db39c
    ldr r0, [pc, #0xc4]
    bl OS_InitMutex
    ldr r4, [pc, #0xb4]
    ldr r1, [pc, #0xbc]
    mov r0, r4
    mov r2, #4
    bl OS_InitMessageQueue
    mov r6, #0
    ldr r0, [pc, #0x98]
    mov r1, #2
    strh r1, [r0]
    str r6, [r4, #0x1d4]
    bl PXI_Init_Veneer
    ldr r1, [pc, #0x98]
    mov r0, #5
    bl PXI_SetFifoRecvCallback
    ldr r4, [pc, #0x90]
    ldr r3, [pc, #0x90]
    mov r5, #0x100
    ldr r1, [pc, #0x8c]
    mov r0, r4
    mov r2, r6
    add r3, r3, #0x100
    stmia sp, {r5, r8}
    bl OS_CreateThread
    mov r0, r4
    bl OS_WakeupThreadDirect
    mov r0, #0x8000
    bl FUN_037c87dc
    mov r1, r6
    mov r0, #0x40
    bl FUN_037c87bc
    mov r0, r5
    mov r1, r5
    bl FUN_037c87bc
    bl OS_DisableIrq
    ldr r1, [pc, #0x4c]
    mov r4, #0x80
    mov r5, r0
    mov r0, r4
    bl OS_SetIrqFunction
    mov r0, r4
    bl OS_EnableIrqMask
    mov r0, r5
L_037dab30:
    bl OS_RestoreIrq
    add sp, sp, #0x10
    ldmia sp!, {r4, r5, r6, r7, r8, lr}
    bx lr
    dcd data_03800b70 // literal loaded at 0x037daaa0
    dcd data_03800b8c // literal loaded at 0x037daa88
    dcd data_02fffde8 // literal loaded at 0x037daa4c
    dcd data_03800b74 // literal loaded at 0x037daa80
    dcd 0x03800bac // literal loaded at 0x037daa8c
    dcd FUN_037dacc0 // literal loaded at 0x037daab4
    dcd 0x03800bbc // literal loaded at 0x037daac0
    dcd 0x03800c60 // literal loaded at 0x037daac4
    dcd FUN_037dadfc // literal loaded at 0x037daacc
    dcd FUN_037db260 // literal loaded at 0x037dab10
}
#endif

#if ARM7_FUNCTION == 53
// rom: 0x037dbbcc RTCi_StartTransfer
asm void RTCi_StartTransfer(void)
{
    mov ip, #0x4000000
    add ip, ip, #0x138
    ldrh r0, [ip]
    bic r0, r0, #0x77
    orr r0, r0, #0x72
    strh r0, [ip]
    mov r3, #2
L_037dbbe8:
    subs r3, r3, #1
    bne L_037dbbe8
    bic r0, r0, #4
    orr r0, r0, #4
    strh r0, [ip]
    mov r3, #2
L_037dbc00:
    subs r3, r3, #1
    bne L_037dbc00
    bx lr
}
#endif

#if ARM7_FUNCTION == 54
// rom: 0x037dbc0c RTCi_EndTransfer
asm void RTCi_EndTransfer(void)
{
    mov ip, #0x4000000
    add ip, ip, #0x138
    mov r3, #2
L_037dbc18:
    subs r3, r3, #1
    bne L_037dbc18
    ldrh r0, [ip]
    bic r0, r0, #4
    orr r0, r0, #0
    strh r0, [ip]
    mov r3, #2
L_037dbc34:
    subs r3, r3, #1
    bne L_037dbc34
    bx lr
}
#endif

#if ARM7_FUNCTION == 55
// rom: 0x037dbc40 RTCi_WriteCommand
asm void RTCi_WriteCommand(void)
{
    mov ip, #0x4000000
    add ip, ip, #0x138
    orr r1, r0, r1
    ldrh r0, [ip]
    bic r0, r0, #0x77
    orr r0, r0, #0x74
    mov r2, #0
L_037dbc5c:
    bic r0, r0, #3
    orr r0, r0, #0
    mov r3, #1
    tst r3, r1, lsr r2
    movne r3, #1
    moveq r3, #0
    orr r0, r0, r3
    strh r0, [ip]
    mov r3, #9
L_037dbc80:
    subs r3, r3, #1
    bne L_037dbc80
    bic r0, r0, #2
    orr r0, r0, #2
    strh r0, [ip]
    mov r3, #9
L_037dbc98:
    subs r3, r3, #1
    bne L_037dbc98
    add r2, r2, #1
    cmp r2, #8
    bne L_037dbc5c
    bx lr
}
#endif

#if ARM7_FUNCTION == 56
// rom: 0x037dbcb0 RTCi_WriteData
asm void RTCi_WriteData(void)
{
    mov ip, #0x4000000
    add ip, ip, #0x138
L_037dbcb8:
    stmfd sp!, {r0, r1}
    tst r0, #1
    ldreqh r1, [r0]
    ldrneh r1, [r0, #-1]
    movne r1, r1, lsr #8
    ldrh r0, [ip]
    bic r0, r0, #0x77
    orr r0, r0, #0x74
    mov r2, #0
L_037dbcdc:
    bic r0, r0, #3
    orr r0, r0, #0
    mov r3, #1
    tst r3, r1, lsr r2
    movne r3, #1
    moveq r3, #0
    orr r0, r0, r3
    strh r0, [ip]
    mov r3, #9
L_037dbd00:
    subs r3, r3, #1
    bne L_037dbd00
    bic r0, r0, #2
    orr r0, r0, #2
    strh r0, [ip]
    mov r3, #9
L_037dbd18:
    subs r3, r3, #1
    bne L_037dbd18
    add r2, r2, #1
    cmp r2, #8
    bne L_037dbcdc
    ldmia sp!, {r0, r1}
    add r0, r0, #1
    subs r1, r1, #1
    bne L_037dbcb8
    bx lr
}
#endif

#if ARM7_FUNCTION == 57
// rom: 0x037dbd40 RTCi_ReadData
asm void RTCi_ReadData(void)
{
    mov ip, #0x4000000
    add ip, ip, #0x138
L_037dbd48:
    stmfd sp!, {r0, r1}
    ldrh r0, [ip]
    bic r0, r0, #0x77
    orr r0, r0, #0x64
    mov r2, #0
    mov r1, #0
L_037dbd60:
    bic r0, r0, #3
    orr r0, r0, #0
    strh r0, [ip]
    mov r3, #9
L_037dbd70:
    subs r3, r3, #1
    bne L_037dbd70
    ldrh r0, [ip]
    and r3, r0, #1
    cmp r3, #1
    moveq r3, #0x80
    movne r3, #0
    orr r2, r3, r2, lsr #1
    bic r0, r0, #2
    orr r0, r0, #2
    strh r0, [ip]
    mov r3, #9
L_037dbda0:
    subs r3, r3, #1
    bne L_037dbda0
    add r1, r1, #1
    cmp r1, #8
    bne L_037dbd60
    ldmia sp!, {r0, r1}
    tst r0, #1
    beq L_037dbdd8
    ldrh r3, [r0, #-1]
    bic r3, r3, #0xff00
    mov r2, r2, lsl #8
    orr r3, r2, r3
    strh r3, [r0, #-1]
    b L_037dbde8
L_037dbdd8:
    ldrh r3, [r0]
    bic r3, r3, #0xff
    orr r3, r3, r2
    strh r3, [r0]
L_037dbde8:
    add r0, r0, #1
    subs r1, r1, #1
    bne L_037dbd48
    bx lr
}
#endif

#if ARM7_FUNCTION == 58
// rom: 0x037dd558 OSi_BootStub
asm void OSi_BootStub(void)
{
    mov ip, #0x4000000
    str ip, [ip, #0x208]
    ldr r1, [pc, #0x58]
    mov r0, #0
    str r0, [r1]
    ldr r1, [pc, #0x50]
    mov r0, #0x100
    strh r0, [r1]
L_037dd578:
    ldrh r0, [r1]
    and r0, r0, #0xf
    cmp r0, #1
    bne L_037dd578
    ldr r1, [pc, #0x34]
    mov r0, #0
    strh r0, [r1]
L_037dd594:
    ldrh r0, [r1]
    cmp r0, #1
    beq L_037dd594
    ldr r3, [pc, #0x20]
    ldr ip, [r3, #0x34]
    mov lr, ip
    mov r0, #0
    mov r1, #0
    mov r2, #0
    mov r3, #0
    bx ip
    dcd 0x0380fffc // literal loaded at 0x037dd560
    dcd 0x04000180 // literal loaded at 0x037dd588
    dcd 0x02fffe00 // literal loaded at 0x037dd5a0
}
#endif

#if ARM7_FUNCTION == 59
// rom: 0x037dd7c8 FUN_037dd7c8
asm void FUN_037dd7c8(void)
{
    ldr r0, [pc, #0xcc]
    ldr r1, [pc, #0xcc]
    ldrh r2, [r0]
    ldrh r3, [r1]
L_037dd7d8:
    add r3, r3, #1
    strh r3, [r1]
    ldrh ip, [r0]
    cmp r2, ip
    beq L_037dd7d8
    add r3, r3, #1
    strh r3, [r1]
    ldr r0, [pc, #0xa8]
L_037dd7f8:
    ldrh r1, [r0]
    cmp r1, #3
    beq L_037dd86c
    cmp r1, #2
    bne L_037dd7f8
    ldr ip, [pc, #0x94]
    ldr r0, [ip, #0x1dc]
    cmp r0, #0
    beq L_037dd83c
    ldr r2, [ip, #0x1d8]
    ldr r0, [pc, #0x84]
    ldr r3, [r0]
    sub r1, r3, #0x4000
L_037dd82c:
    ldr r0, [r1], #4
    str r0, [r2], #4
    cmp r1, r3
    blt L_037dd82c
L_037dd83c:
    ldr r0, [ip, #0x1cc]
    cmp r0, #0
    beq L_037dd86c
    ldr r2, [ip, #0x1c8]
    ldr r0, [pc, #0x58]
    ldr r0, [r0]
    sub r3, r0, #0x4000
    sub r1, r3, #0x4000
L_037dd85c:
    ldr r0, [r1], #4
    str r0, [r2], #4
    cmp r1, r3
    blt L_037dd85c
L_037dd86c:
    ldr r0, [pc, #0x28]
    ldr r1, [pc, #0x28]
    ldrh r2, [r0]
    ldrh r3, [r1]
L_037dd87c:
    add r3, r3, #1
    strh r3, [r1]
    ldrh ip, [r0]
    cmp r2, ip
    beq L_037dd87c
    add r3, r3, #1
    strh r3, [r1]
    bx lr
    dcd 0x02fffc24 // literal loaded at 0x037dd86c
    dcd 0x02fffc26 // literal loaded at 0x037dd870
    dcd 0x02fffc28 // literal loaded at 0x037dd7f4
    dcd 0x02ffe000 // literal loaded at 0x037dd80c
    dcd 0x037dbe0c // literal loaded at 0x037dd84c
}
#endif

#if ARM7_FUNCTION == 60
extern void FUN_037df0d0(void);
extern void FUN_037df548(void);
extern void FUN_037df69c(void);
extern void FUN_037df740(void);
extern void FUN_037df808(void);
extern void FUN_037df898(void);
extern void FUN_037df960(void);
extern void FUN_037dfa60(void);
extern void FUN_037dfaa4(void);
extern void FUN_037dfae0(void);
extern void FUN_037dfd54(void);
extern void OS_Sleep(void);
extern void data_037dc20c(void);
extern void data_037df0b8(void);
extern void data_037df0bc(void);
extern void data_037df0c0(void);
extern void data_037df0c4(void);
extern void data_037df0c8(void);
extern void data_037df0cc(void);
extern void data_037e54d8(void);
extern void data_037e54dc(void);
extern void data_037e54e0(void);
extern void data_037e54e4(void);
extern void data_037e54e8(void);
// rom: 0x037e05ec FUN_037e05ec
asm void FUN_037e05ec(void)
{
    stmfd sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r4, [pc, #0x554]
    mov sb, #1
    ldr r1, [r4]
    mov r10, r0
    mvn r0, r10
    and r0, r1, r0
    ldr r5, [pc, #0x540]
    str r0, [r4]
    mov r8, #0
    str r5, [sp]
    ldr r3, [pc, #0x534]
    mov r0, r8
    mov r1, r10
    mov r2, sb
    mov r11, sb
    mov r5, r8
    bl FUN_037df0d0
    cmp r0, #0
    beq L_037e0778
    mov r0, sb
    bl OS_Sleep
    ldr r0, [pc, #0x50c]
    ldr r3, [pc, #0x50c]
    str r0, [sp]
    mov r0, r8
    mov r1, r10
    mov r2, sb
    bl FUN_037df0d0
    cmp r0, #0
    beq L_037e0778
    mov r0, sb
    bl OS_Sleep
    ldr r0, [pc, #0x4e8]
    mov r7, #3
    str r0, [sp]
    ldr r3, [pc, #0x4e0]
    mov r0, r8
    mov r1, r10
    mov r2, r7
    bl FUN_037df0d0
    cmp r0, #0
    beq L_037e0778
    str r8, [sp]
    mov r6, #0x3e8
    mov r0, #4
    mov r1, r10
    mov r2, #0x18
    mov r3, #0x4000
    str r6, [sp, #4]
    bl FUN_037df0d0
    cmp r0, #0
    beq L_037e0778
    ldr r2, [pc, #0x4a0]
    str r8, [sp]
    mov r0, r7
    mov r1, r10
    mov r3, #4
    str r6, [sp, #4]
    bl FUN_037df0d0
    cmp r0, #0
    beq L_037e0778
    ldr r6, [pc, #0x480]
    ldr r3, [pc, #0x480]
    mov r1, r10
    mov r0, #8
    mov r2, #5
    str r6, [sp]
    bl FUN_037df0d0
    cmp r0, #0
    moveq sb, r8
    cmp sb, #0
    mov r8, #0
    beq L_037e0778
    ldr r6, [pc, #0x458]
    add r2, sp, #8
    mov r0, r10
    mov r1, r6
    bl FUN_037df548
    cmp r0, #0
    beq L_037e0778
    ldrh r1, [sp, #8]
    mov r0, r10
    orr r2, r1, #2
    mov r1, r6
    bl FUN_037df69c
    cmp r0, #0
    beq L_037e0778
    mov r0, #0xa
    bl OS_Sleep
    ldr r2, [pc, #0x41c]
    ldr r3, [pc, #0x41c]
    str r2, [sp]
    mov r1, r10
    mov r0, #8
    mov r2, #2
    bl FUN_037df0d0
    cmp r0, #0
    movne r8, #1
L_037e0778:
    cmp r8, #0
    moveq r0, #0
    beq L_037e0994
    mov r0, r10
    bl FUN_037df960
    cmp r0, #0
    moveq r0, #0
    beq L_037e07d4
    ldr r6, [pc, #0x3e0]
    ldr r3, [pc, #0x3e0]
    mov r1, r10
    mov r0, #8
    mov r2, #0x1d
    str r6, [sp]
    bl FUN_037df0d0
    cmp r0, #0
    moveq r0, #0
    beq L_037e07d4
    mov r0, r10
    bl FUN_037df740
    cmp r0, #0
    moveq r0, #0
    movne r0, #1
L_037e07d4:
    cmp r0, #0
    moveq r0, #0
    beq L_037e0994
    ldr r6, [pc, #0x3a0]
    mov r7, #0
    ldr r3, [pc, #0x39c]
    mov r0, r7
    mov r1, r10
    mov r2, #0x66
    str r6, [sp]
    bl FUN_037df0d0
    cmp r0, #0
    beq L_037e0824
    ldr r2, [pc, #0x380]
    mov r0, r11
    mov r1, r10
    mov r3, #8
    bl FUN_037df0d0
    cmp r0, #0
    movne r7, r11
L_037e0824:
    cmp r7, #0
    moveq r0, #0
    beq L_037e0994
    ldr r6, [pc, #0x35c]
    mov r7, #0xc
    ldr r3, [pc, #0x358]
    mov r0, #8
    mov r1, r10
    mov r2, r7
    str r6, [sp]
    bl FUN_037df0d0
    cmp r0, #0
    moveq r0, #0
    beq L_037e08c4
    ldr r6, [pc, #0x338]
    ldr r3, [pc, #0x338]
    mov r0, #8
    mov r1, r10
    mov r2, #2
    str r6, [sp]
    bl FUN_037df0d0
    cmp r0, #0
    moveq r0, #0
    beq L_037e08b8
    mov r0, r10
    bl FUN_037df740
    cmp r0, #0
    moveq r0, #0
    beq L_037e08b8
    mov r0, #7
    mov r1, r10
    mov r3, r7
    add r2, r0, #0xa200
    bl FUN_037df0d0
    cmp r0, #0
    moveq r0, #0
    movne r0, #1
L_037e08b8:
    cmp r0, #0
    moveq r0, #0
    movne r0, #1
L_037e08c4:
    cmp r0, #0
    moveq r0, #0
    beq L_037e0994
    ldr r6, [pc, #0x2cc]
    ldr r3, [pc, #0x2cc]
    mov r1, r10
    mov r0, #8
    mov r2, #9
    str r6, [sp]
    bl FUN_037df0d0
    cmp r0, #0
    mov r7, #0
    beq L_037e091c
    ldr r6, [pc, #0x2ac]
    ldr r3, [pc, #0x2ac]
    mov r0, r7
    mov r1, r10
    mov r2, #3
    str r6, [sp]
    bl FUN_037df0d0
    cmp r0, #0
    movne r7, #1
L_037e091c:
    cmp r7, #0
    moveq r0, #0
    beq L_037e0994
    mov r0, r10
    bl FUN_037dfa60
    cmp r0, #0
    moveq r0, #0
    beq L_037e0994
    ldr r6, [pc, #0x270]
    mov r7, #0
    ldr r3, [pc, #0x26c]
    mov r0, r7
    mov r1, r10
    mov r2, #2
    str r6, [sp]
    bl FUN_037df0d0
    cmp r0, #0
    beq L_037e0988
    ldr r6, [pc, #0x250]
    ldr r3, [pc, #0x250]
    mov r1, r10
    mov r0, #8
    mov r2, #0xf
    str r6, [sp]
    bl FUN_037df0d0
    cmp r0, #0
    movne r7, #1
L_037e0988:
    mov r0, #0
    cmp r7, #0
    movne r0, #1
L_037e0994:
    cmp r0, #0
    beq L_037e0b38
    ands r7, r10, #1
    beq L_037e0a04
    ldr r6, [pc, #0x218]
    mov r8, #1
    ldr r3, [pc, #0x214]
    mov r1, r8
    mov r0, #8
    mov r2, #2
    str r6, [sp]
    bl FUN_037df0d0
    cmp r0, #0
    moveq r8, #0
    cmp r8, #0
    moveq r6, #0
    beq L_037e0a08
    mov r6, #1
    mov r0, r6
    bl FUN_037dfae0
    cmp r0, #0
    moveq r6, #0
    beq L_037e0a08
    mov r0, r6
    bl FUN_037df898
    cmp r0, #0
    moveq r6, #0
    b L_037e0a08
L_037e0a04:
    mov r6, #1
L_037e0a08:
    ands r8, r10, #2
    beq L_037e0a70
    ldr sb, [pc, #0x1b4]
    mov r1, #2
    ldr r3, [pc, #0x1b0]
    mov r2, r1
    mov r0, #8
    str sb, [sp]
    bl FUN_037df0d0
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    moveq r0, #0
    beq L_037e0a74
    mov r0, #2
    bl FUN_037dfaa4
    cmp r0, #0
    moveq r0, #0
    beq L_037e0a74
    mov r0, #2
    bl FUN_037df808
    cmp r0, #0
    moveq r0, #0
    movne r0, #1
    b L_037e0a74
L_037e0a70:
    mov r0, #1
L_037e0a74:
    cmp r6, #0
    cmpne r7, #0
    beq L_037e0abc
    ldr r2, [r4]
    ldr sb, [pc, #0x148]
    orr r2, r2, #1
    ldr r1, [pc, #0x144]
    str r2, [r4]
    ldr ip, [pc, #0x140]
    ldr r7, [pc, #0x140]
    ldr r3, [pc, #0x140]
    ldr r11, [pc, #0x140]
    ldr r2, [pc, #0x140]
    str r5, [sb]
    str ip, [r7]
    str ip, [r3]
    str r11, [r2]
    str r5, [r1]
L_037e0abc:
    cmp r0, #0
    cmpne r8, #0
    beq L_037e0b04
    ldr r2, [r4]
    ldr r8, [pc, #0x11c]
    orr ip, r2, #2
    ldr r1, [pc, #0x118]
    ldr r11, [pc, #0xfc]
    ldr r7, [pc, #0x114]
    ldr r3, [pc, #0x114]
    ldr sb, [pc, #0xfc]
    ldr r2, [pc, #0x110]
    str ip, [r4]
    str r5, [r8]
    str r11, [r7]
    str r11, [r3]
    str sb, [r2]
    str r5, [r1]
L_037e0b04:
    tst r6, r0
    beq L_037e0b34
    mov r0, r10
    bl FUN_037df740
    cmp r0, #0
    beq L_037e0b30
    mov r0, r10
    bl FUN_037dfd54
    cmp r0, #0
    movne r0, #1
    bne L_037e0b44
L_037e0b30:
    b L_037e0b40
L_037e0b34:
    b L_037e0b40
L_037e0b38:
    mov r0, r10
    bl FUN_037dfd54
L_037e0b40:
    mov r0, #0
L_037e0b44:
    ldmia sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd data_037e54e8 // literal loaded at 0x037e05f0
    dcd 0x037dbf8c // literal loaded at 0x037e0608
    dcd 0x037dbf9c // literal loaded at 0x037e0618
    dcd 0x037dbf98 // literal loaded at 0x037e0644
    dcd 0x037dbf9e // literal loaded at 0x037e0648
    dcd 0x037dbff8 // literal loaded at 0x037e0670
    dcd 0x037dbfec // literal loaded at 0x037e067c
    dcd 0x0000301a // literal loaded at 0x037e06c0
    dcd 0x037dc0a8 // literal loaded at 0x037e06e4
    dcd 0x037dc0d0 // literal loaded at 0x037e06e8
    dcd 0x0000a115 // literal loaded at 0x037e0714
    dcd 0x037dbfa4 // literal loaded at 0x037e0754
    dcd 0x037dbfd4 // literal loaded at 0x037e0758
    dcd 0x037dc2b6 // literal loaded at 0x037e0798
    dcd 0x037dc27c // literal loaded at 0x037e079c
    dcd 0x037dc966 // literal loaded at 0x037e07e0
    dcd 0x037dc89a // literal loaded at 0x037e07e8
    dcd 0x00003210 // literal loaded at 0x037e0808
    dcd 0x037dc144 // literal loaded at 0x037e0830
    dcd 0x037dc12c // literal loaded at 0x037e0838
    dcd 0x037dbfcc // literal loaded at 0x037e085c
    dcd 0x037dbfdc // literal loaded at 0x037e0860
    dcd 0x037dc102 // literal loaded at 0x037e08d0
    dcd 0x037dc0f0 // literal loaded at 0x037e08d4
    dcd 0x037dc004 // literal loaded at 0x037e08f8
    dcd 0x037dbff2 // literal loaded at 0x037e08fc
    dcd 0x037dbfa0 // literal loaded at 0x037e093c
    dcd 0x037dbfc0 // literal loaded at 0x037e0944
    dcd 0x037dc1ae // literal loaded at 0x037e0964
    dcd 0x037dc190 // literal loaded at 0x037e0968
    dcd 0x037dbfb4 // literal loaded at 0x037e09a4
    dcd 0x037dbfac // literal loaded at 0x037e09ac
    dcd 0x037dbfd8 // literal loaded at 0x037e0a10
    dcd 0x037dbfc8 // literal loaded at 0x037e0a18
    dcd data_037e54e4 // literal loaded at 0x037e0a84
    dcd data_037e54d8 // literal loaded at 0x037e0a8c
    dcd data_037dc20c // literal loaded at 0x037e0ad8
    dcd data_037df0c4 // literal loaded at 0x037e0a98
    dcd data_037df0bc // literal loaded at 0x037e0a9c
    dcd 0x037dc566 // literal loaded at 0x037e0ae4
    dcd data_037df0c0 // literal loaded at 0x037e0aa4
    dcd data_037e54e0 // literal loaded at 0x037e0acc
    dcd data_037e54dc // literal loaded at 0x037e0ad4
    dcd data_037df0b8 // literal loaded at 0x037e0adc
    dcd data_037df0cc // literal loaded at 0x037e0ae0
    dcd data_037df0c8 // literal loaded at 0x037e0ae8
}
#endif

#if ARM7_FUNCTION == 61
extern void FUN_037df0d0(void);
extern void FUN_037df458(void);
extern void FUN_037df740(void);
extern void FUN_037df808(void);
extern void FUN_037df898(void);
extern void FUN_037dfaa4(void);
extern void FUN_037dfb1c(void);
extern void FUN_037dfbfc(void);
extern void FUN_037dfcd8(void);
extern void FUN_037dfd14(void);
extern void FUN_037e1dac(void);
extern void FUN_037e2050(void);
extern void data_037e54e8(void);
// rom: 0x037e151c FUN_037e151c
asm void FUN_037e151c(void)
{
    stmfd sp!, {r2, r3, r4, r5, r6, lr}
    ldr r2, [pc, #0x400]
    mov r4, r0
    cmp r1, #4
    mov r5, #2
    mov r6, #1
    bhi L_037e191c
    add r0, pc, r1, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    dcd 0x00800008 // halfword switch table dispatched at 0x037e1540
    dcd 0x01a000c4 // halfword switch table dispatched at 0x037e1540
    dcd 0x02ae02b0 // halfword switch table dispatched at 0x037e1540
    ldr r0, [r2]
    mov r1, #0x16
    mvn r0, r0
    and r0, r4, r0
    mov r2, #0x20
    bl FUN_037df458
    cmp r0, #0
    movne r0, r6
    moveq r0, #0
    cmp r0, #0
    beq L_037e159c
    tst r4, #2
    moveq r0, #1
    beq L_037e1590
    mov r0, #2
    bl FUN_037dfaa4
L_037e1590:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
L_037e159c:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    beq L_037e15c4
    mov r0, r4
    bl FUN_037df808
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
L_037e15c4:
    b L_037e1904
    ldr r0, [r2]
    mov r1, #0x16
    mvn r0, r0
    and r0, r4, r0
    mov r2, #0x20
    mov r5, #0
    bl FUN_037df458
    cmp r0, #0
    beq L_037e15fc
    mov r0, r4
    bl FUN_037df898
    cmp r0, #0
    movne r5, r6
L_037e15fc:
    mov r0, #1
    cmp r5, #0
    moveq r0, #0
    b L_037e1920
    ldr r0, [r2]
    mov r1, #0x16
    mvn r0, r0
    and r0, r4, r0
    mov r2, #0x20
    bl FUN_037df458
    cmp r0, #0
    movne r0, r6
    moveq r0, #0
    cmp r0, #0
    beq L_037e1658
    tst r4, #2
    moveq r0, #1
    beq L_037e164c
    mov r0, #2
    bl FUN_037dfaa4
L_037e164c:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
L_037e1658:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    beq L_037e16e4
    mov r0, r4
    bl FUN_037dfd14
    cmp r0, #0
    mov r5, #0
    beq L_037e16d8
    mov r0, r4
    mov r1, r5
    bl FUN_037e1dac
    cmp r0, #0
    beq L_037e16d8
    mov r0, r4
    bl FUN_037dfcd8
    cmp r0, #0
    beq L_037e16d8
    mov r0, r4
    mov r1, r6
    bl FUN_037e2050
    cmp r0, #0
    beq L_037e16d8
    mov r0, r4
    bl FUN_037df740
    cmp r0, #0
    beq L_037e16d8
    mov r0, r4
    bl FUN_037dfbfc
    cmp r0, #0
    movne r5, r6
L_037e16d8:
    mov r0, #1
    cmp r5, #0
    moveq r0, #0
L_037e16e4:
    b L_037e1904
    ldr r0, [r2]
    mov r1, #0x16
    mvn r0, r0
    and r0, r4, r0
    mov r2, #0x20
    bl FUN_037df458
    cmp r0, #0
    movne r0, r6
    moveq r0, #0
    cmp r0, #0
    beq L_037e1734
    tst r4, #2
    moveq r0, #1
    beq L_037e1728
    mov r0, #2
    bl FUN_037dfaa4
L_037e1728:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
L_037e1734:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    beq L_037e17f4
    ldr ip, [pc, #0x1dc]
    mov r6, #0
    ldr r3, [pc, #0x1d8]
    mov r0, r6
    mov r1, r4
    mov r2, #4
    str ip, [sp]
    bl FUN_037df0d0
    cmp r0, #0
    movne r6, #1
    cmp r6, #0
    moveq r0, #0
    beq L_037e17e8
    mov r0, r4
    mov r1, r5
    bl FUN_037e1dac
    cmp r0, #0
    moveq r0, #0
    beq L_037e17e8
    mov r0, r4
    bl FUN_037dfcd8
    cmp r0, #0
    moveq r0, #0
    beq L_037e17e8
    mov r0, r4
    bl FUN_037dfb1c
    cmp r0, #0
    moveq r0, #0
    beq L_037e17e8
    mov r0, r4
    sub r1, r5, #3
    bl FUN_037e2050
    cmp r0, #0
    moveq r0, #0
    beq L_037e17e8
    mov r0, r4
    bl FUN_037df740
    cmp r0, #0
    moveq r0, #0
    movne r0, #1
L_037e17e8:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
L_037e17f4:
    b L_037e1904
    ldr r0, [r2]
    mov r1, #0x16
    mvn r0, r0
    and r0, r4, r0
    mov r2, #0x20
    bl FUN_037df458
    cmp r0, #0
    movne r0, r6
    moveq r0, #0
    cmp r0, #0
    beq L_037e1844
    tst r4, #2
    moveq r0, #1
    beq L_037e1838
    mov r0, #2
    bl FUN_037dfaa4
L_037e1838:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
L_037e1844:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    beq L_037e1904
    mov r0, r4
    bl FUN_037dfd14
    cmp r0, #0
    moveq r0, #0
    beq L_037e18f8
    mov r0, r4
    mov r1, #2
    bl FUN_037e1dac
    cmp r0, #0
    moveq r0, #0
    beq L_037e18f8
    ldr ip, [pc, #0xa8]
    ldr r3, [pc, #0xa8]
    mov r1, r4
    mov r0, #8
    mov r2, #0x26
    str ip, [sp]
    bl FUN_037df0d0
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    moveq r0, #0
    beq L_037e18f8
    mov r0, r4
    bl FUN_037dfb1c
    cmp r0, #0
    moveq r0, #0
    beq L_037e18f8
    mov r0, r4
    mov r1, #2
    bl FUN_037e2050
    cmp r0, #0
    moveq r0, #0
    beq L_037e18f8
    mov r0, r4
    bl FUN_037df740
    cmp r0, #0
    moveq r0, #0
    movne r0, #1
L_037e18f8:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
L_037e1904:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    movne r0, #1
    b L_037e1920
L_037e191c:
    mov r0, #0
L_037e1920:
    ldmia sp!, {r2, r3, r4, r5, r6, lr}
    bx lr
    dcd data_037e54e8 // literal loaded at 0x037e1520
    dcd 0x037dc018 // literal loaded at 0x037e1748
    dcd 0x037dc010 // literal loaded at 0x037e1750
    dcd 0x037dc702 // literal loaded at 0x037e1884
    dcd 0x037dc6b6 // literal loaded at 0x037e1888
}
#endif

#if ARM7_FUNCTION == 62
extern void FUN_037df458(void);
extern void FUN_037df69c(void);
extern void FUN_037df740(void);
extern void OS_Sleep(void);
extern void data_037df0c0(void);
extern void data_037df0c8(void);
extern void data_037e54d8(void);
extern void data_037e54dc(void);
extern void data_037e54e8(void);
// rom: 0x037e1dac FUN_037e1dac
asm void FUN_037e1dac(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    mov r5, r1
    ldr r8, [pc, #0x268]
    ldr r4, [pc, #0x268]
    mov r7, r0
    cmn r5, #5
    mov r6, #6
    blt L_037e2018
    cmp r5, #6
    bge L_037e2018
    ldr r0, [r8]
    mov r1, #0x16
    mvn r0, r0
    and r0, r7, r0
    mov r2, #0x20
    bl FUN_037df458
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    beq L_037e2000
    tst r7, #1
    addne r0, r5, #5
    mlane r1, r0, r6, r4
    ldrne r0, [pc, #0x218]
    ldr sb, [pc, #0x218]
    strne r1, [r0]
    tst r7, #2
    addne r0, r5, #5
    mlane r1, r0, r6, r4
    ldrne r0, [pc, #0x208]
    strne r1, [r0]
    add r0, r5, #5
    mul r6, r0, r6
    ldr r0, [pc, #0x1fc]
    mov r1, sb
    ldrh r2, [r0, r6]
    mov r0, r7
    bl FUN_037df69c
    cmp r0, #0
    beq L_037e1ff0
    mov r5, #1
    mov r0, r7
    mov r2, r5
    sub r1, sb, #0x138
    bl FUN_037df69c
    cmp r0, #0
    beq L_037e1ff0
    ldr sb, [pc, #0x1c8]
    ldrh r2, [r4, r6]
    mov r0, r7
    mov r1, sb
    bl FUN_037df69c
    cmp r0, #0
    beq L_037e1ff0
    ldr r1, [pc, #0x1b0]
    mov r0, r7
    ldrh r2, [r1, r6]
    add r1, sb, #0xc
    bl FUN_037df69c
    cmp r0, #0
    beq L_037e1ff0
    mov r0, r7
    bl FUN_037df740
    cmp r0, #0
    beq L_037e1ff0
    ldr r0, [r8]
    tst r0, r7
    beq L_037e1fe8
    add r1, sb, #0xea
    mov r2, #4
    bl FUN_037df69c
    cmp r0, #0
    moveq r0, #0
    beq L_037e1ff4
    ldr r1, [r8]
    tst r1, #1
    beq L_037e1f44
    ldr r0, [pc, #0x158]
    ldr r0, [r0]
    cmp r0, #0xb
    bhi L_037e1f44
    add r0, pc, r0, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    dcd 0x00340024 // halfword switch table dispatched at 0x037e1efc
    dcd 0x002c003c // halfword switch table dispatched at 0x037e1efc
    dcd 0x001c0034 // halfword switch table dispatched at 0x037e1efc
    dcd 0x00140034 // halfword switch table dispatched at 0x037e1efc
    dcd 0x00340034 // halfword switch table dispatched at 0x037e1efc
    dcd 0x00340034 // halfword switch table dispatched at 0x037e1efc
    mov r5, #0x21
    b L_037e1f44
    mov r5, #0x32
    b L_037e1f44
    mov r5, #0x42
    b L_037e1f44
    mov r5, #0x75
    b L_037e1f44
    mov r5, #0xc8
    b L_037e1f44
    mov r5, #0x1f4
L_037e1f44:
    tst r1, #2
    beq L_037e1fc4
    ldr r0, [pc, #0xf4]
    ldr r0, [r0]
    cmp r0, #0xb
    bhi L_037e1fc4
    add r0, pc, r0, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    dcd 0x0044002c // halfword switch table dispatched at 0x037e1f64
    dcd 0x00380050 // halfword switch table dispatched at 0x037e1f64
    dcd 0x00200044 // halfword switch table dispatched at 0x037e1f64
    dcd 0x00140044 // halfword switch table dispatched at 0x037e1f64
    dcd 0x00440044 // halfword switch table dispatched at 0x037e1f64
    dcd 0x00440044 // halfword switch table dispatched at 0x037e1f64
    cmp r5, #0x21
    movlo r5, #0x21
    b L_037e1fc4
    cmp r5, #0x32
    movlo r5, #0x32
    b L_037e1fc4
    cmp r5, #0x42
    movlo r5, #0x42
    b L_037e1fc4
    cmp r5, #0x75
    movlo r5, #0x75
    b L_037e1fc4
    cmp r5, #0xc8
    movlo r5, #0xc8
    b L_037e1fc4
    cmp r5, #0x1f4
    movlo r5, #0x1f4
L_037e1fc4:
    mov r0, r5
    bl OS_Sleep
    ldr r0, [r8]
    ldr r1, [pc, #0x74]
    mov r2, #0x12
    bl FUN_037df69c
    cmp r0, #0
    moveq r0, #0
    beq L_037e1ff4
L_037e1fe8:
    mov r0, #1
    b L_037e1ff4
L_037e1ff0:
    mov r0, #0
L_037e1ff4:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
L_037e2000:
    cmp r0, #0
    movne r0, #1
    moveq r0, #0
    cmp r0, #0
    movne r0, #1
    b L_037e201c
L_037e2018:
    mov r0, #0
L_037e201c:
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    bx lr
    dcd data_037e54e8 // literal loaded at 0x037e1db4
    dcd 0x037dc548 // literal loaded at 0x037e1db8
    dcd data_037df0c0 // literal loaded at 0x037e1e0c
    dcd 0x0000a24f // literal loaded at 0x037e1e10
    dcd data_037df0c8 // literal loaded at 0x037e1e24
    dcd 0x037dc54c // literal loaded at 0x037e1e34
    dcd 0x0000a11d // literal loaded at 0x037e1e6c
    dcd 0x037dc54a // literal loaded at 0x037e1e88
    dcd data_037e54d8 // literal loaded at 0x037e1ee4
    dcd data_037e54dc // literal loaded at 0x037e1f4c
    dcd 0x0000a207 // literal loaded at 0x037e1fd0
}
#endif

#if ARM7_FUNCTION == 63
extern void FUN_037e2670(void);
extern void FUN_037e27a0(void);
extern void FUN_037e27c8(void);
extern void MI_CpuCopy8(void);
extern void data_037e5514(void);
// rom: 0x037e2804 FUN_037e2804
asm void FUN_037e2804(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r4, [pc, #0x1e0]
    mov r10, r0
    ldr r0, [r4]
    add r0, r0, #0x300
    ldrsb r0, [r0, #0x74]
    bl FUN_037e27a0
    ldr r1, [r4]
    mov r5, r0
    add r0, r1, #0x300
    ldrsb r0, [r0, #0x98]
    bl FUN_037e27a0
    ldr r3, [r4]
    mov r6, r0
    add r0, r3, #0x300
    ldrsb r0, [r0, #0x78]
    ldr r7, [pc, #0x1a8]
    ldr sb, [r4]
    mov r8, #1
    cmp r0, #0
    moveq r8, #0
    mov r2, #0x6f
    mla r11, r8, r2, r7
    add r7, sb, #0x300
    ldrsb r8, [r7, #0x9c]
    ldrb r1, [r3, #0x377]
    cmp r8, #0
    mov r2, #0x25
    mla r7, r1, r2, r11
    ldrb r2, [sb, #0x39b]
    mov sb, #1
    ldr r8, [pc, #0x16c]
    moveq sb, #0
    mov r1, #0x6f
    mla r8, sb, r1, r8
    add r1, r3, #0x300
    mov r3, #0x25
    ldrsb r1, [r1, #0x75]
    mla r8, r2, r3, r8
    bl FUN_037e27c8
    ldr r1, [r4]
    str r0, [sp]
    add r1, r1, #0x300
    ldrsb r0, [r1, #0x9c]
    ldrsb r1, [r1, #0x99]
    bl FUN_037e27c8
    cmp r5, #0
    cmpne r6, #0
    cmpne r7, #0
    mov r11, r0
    cmpne r8, #0
    ldrne r0, [sp]
    cmpne r0, #0
    cmpne r11, #0
    moveq r0, #0
    beq L_037e29e8
    ands sb, r10, #1
    beq L_037e293c
    ldrb r2, [r7]
    ldr r0, [pc, #0x100]
    ldr r1, [r4]
    strb r2, [r0, #1]
    add r0, r1, #0x300
    ldrsb r0, [r0, #0x78]
    ldr r1, [pc, #0xf0]
    cmp r0, #0
    addne r0, r5, #0x1d
    addeq r0, r5, #0x18
    mov r2, #5
    bl MI_CpuCopy8
    ldr r1, [pc, #0xdc]
    add r0, r7, #1
    mov r2, #0x24
    bl MI_CpuCopy8
    ldr r1, [pc, #0xd0]
    ldr r0, [sp]
    mov r2, #8
    bl MI_CpuCopy8
L_037e293c:
    ands r5, r10, #2
    beq L_037e2994
    ldrb r2, [r8]
    ldr r1, [pc, #0xb8]
    ldr r0, [r4]
    strb r2, [r1, #1]
    add r0, r0, #0x300
    ldrsb r0, [r0, #0x9c]
    ldr r1, [pc, #0xa8]
    cmp r0, #0
    addne r0, r6, #0x1d
    addeq r0, r6, #0x18
    mov r2, #5
    bl MI_CpuCopy8
    ldr r1, [pc, #0x94]
    add r0, r8, #1
    mov r2, #0x24
    bl MI_CpuCopy8
    ldr r1, [pc, #0x88]
    mov r0, r11
    mov r2, #8
    bl MI_CpuCopy8
L_037e2994:
    cmp sb, #0
    mov r4, #0
    mov r0, #1
    beq L_037e29b4
    ldr r1, [pc, #0x6c]
    ldr r2, [pc, #0x48]
    mov r3, #6
    bl FUN_037e2670
L_037e29b4:
    cmp r0, #0
    beq L_037e29e4
    cmp r5, #0
    moveq r0, #1
    beq L_037e29dc
    ldr r1, [pc, #0x48]
    ldr r2, [pc, #0x34]
    mov r0, #2
    mov r3, #6
    bl FUN_037e2670
L_037e29dc:
    cmp r0, #0
    movne r4, #1
L_037e29e4:
    mov r0, r4
L_037e29e8:
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd data_037e5514 // literal loaded at 0x037e2808
    dcd 0x037dcd81 // literal loaded at 0x037e2880
    dcd 0x037e2458 // literal loaded at 0x037e29a8
    dcd 0x037e245b // literal loaded at 0x037e2904
    dcd 0x037e2460 // literal loaded at 0x037e291c
    dcd 0x037e2484 // literal loaded at 0x037e292c
    dcd 0x037e248c // literal loaded at 0x037e29cc
    dcd 0x037e248f // literal loaded at 0x037e295c
    dcd 0x037e2494 // literal loaded at 0x037e2974
    dcd 0x037e24b8 // literal loaded at 0x037e2984
    dcd 0x037dcae4 // literal loaded at 0x037e29c8
}
#endif

#if ARM7_FUNCTION == 64
extern void FUN_037c5ca4(void);
extern void FUN_037e24c0(void);
extern void FUN_037e2670(void);
extern void FUN_037e2ec0(void);
extern void FUN_037e2ee4(void);
extern void FUN_037e3730(void);
extern void MI_CpuCopy8(void);
extern void OS_CancelAlarm(void);
extern void OS_CreateAlarm(void);
extern void OS_CreateThread(void);
extern void OS_GetThreadPriority(void);
extern void OS_GetTick(void);
extern void OS_InitMessageQueue(void);
extern void OS_SetPeriodicAlarm(void);
extern void OS_Terminate(void);
extern void OS_WakeupThreadDirect(void);
extern void data_037e5514(void);
extern void data_037fc5ac(void);
// rom: 0x037e33d4 FUN_037e33d4
asm void FUN_037e33d4(void)
{
    stmfd sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r5, [pc, #0x30c]
    mov r10, r0
    ldr r0, [r5]
    mov r4, #1
    cmp r0, #0
    mov r7, #0
    bne L_037e34dc
    mov r0, #8
    sub r1, r0, #9
    mov r2, #0x3a8
    bl FUN_037c5ca4
    str r0, [r5]
    cmp r0, #0
    bne L_037e3414
    bl OS_Terminate
L_037e3414:
    ldr r1, [r5]
    mov r2, #4
    add r0, r1, #0x2a4
    add r1, r1, #0x2c4
    bl OS_InitMessageQueue
    ldr r0, [pc, #0x2c0]
    ldr r6, [r5]
    ldr r0, [r0, #4]
    bl OS_GetThreadPriority
    mov r1, #0x200
    str r1, [sp]
    str r0, [sp, #4]
    add r0, r6, #0x200
    ldr r1, [pc, #0x2a4]
    mov r3, r0
    mov r2, r7
    bl OS_CreateThread
    ldr r0, [r5]
    add r0, r0, #0x200
    bl OS_WakeupThreadDirect
    ldr r0, [r5]
    add r0, r0, #0x2d4
    bl OS_CreateAlarm
    ldr r0, [r5]
    add r0, r0, #0x300
    bl OS_CreateAlarm
    ldr r0, [r5]
    add r0, r0, #0x32c
    bl OS_CreateAlarm
    ldr r0, [r5]
    strb r7, [r0, #0x39a]
    ldr r1, [r5]
    ldrb r0, [r1, #0x39a]
    strb r0, [r1, #0x376]
    ldr r0, [r5]
    strb r7, [r0, #0x39b]
    ldr r1, [r5]
    ldrb r0, [r1, #0x39b]
    strb r0, [r1, #0x377]
    bl OS_GetTick
    adds r6, r0, #1
    ldr r0, [pc, #0x238]
    adc r2, r1, r7
    stmib sp, {r0, r7}
    str r7, [sp]
    ldr r0, [r5]
    ldr r3, [pc, #0x228]
    add r0, r0, #0x2d4
    mov r1, r6
    bl OS_SetPeriodicAlarm
L_037e34dc:
    ldr r0, [r5]
    add r0, r0, #0x300
    bl OS_CancelAlarm
    ldr r0, [r5]
    add r0, r0, #0x32c
    bl OS_CancelAlarm
    ands r8, r10, #1
    beq L_037e3550
    ldr r0, [r5]
    mov r6, #0xc
    str r4, [r0, #0x358]
    ldr r0, [r5]
    mov r2, r6
    strb r7, [r0, #0x374]
    ldr r0, [r5]
    strb r7, [r0, #0x375]
    ldr r1, [r5]
    ldr r0, [pc, #0x1d8]
    strb r7, [r1, #0x378]
    ldr r1, [r5]
    strb r4, [r1, #0x379]
    ldr r1, [r5]
    add r1, r1, #0x35c
    bl MI_CpuCopy8
    ldr r1, [r5]
    ldr r0, [pc, #0x1bc]
    mov r2, r6
    add r1, r1, #0x368
    bl MI_CpuCopy8
L_037e3550:
    ands sb, r10, #2
    beq L_037e35ac
    ldr r0, [r5]
    mov r6, #0xc
    str r4, [r0, #0x37c]
    ldr r0, [r5]
    mov r2, r6
    strb r7, [r0, #0x398]
    ldr r0, [r5]
    strb r7, [r0, #0x399]
    ldr r1, [r5]
    ldr r0, [pc, #0x184]
    strb r7, [r1, #0x39c]
    ldr r1, [r5]
    strb r4, [r1, #0x39d]
    ldr r1, [r5]
    add r1, r1, #0x380
    bl MI_CpuCopy8
    ldr r1, [r5]
    ldr r0, [pc, #0x168]
    mov r2, r6
    add r1, r1, #0x38c
    bl MI_CpuCopy8
L_037e35ac:
    ldr r5, [pc, #0x15c]
    ldr r11, [pc, #0x15c]
    mov r6, #0
    b L_037e35ec
L_037e35bc:
    add r0, r11, r6, lsl #1
    ldrb r7, [r0, #1]
    ldrb r1, [r11, r6, lsl #1]
    mov r0, r10
    mov r2, r5
    mov r3, r7
    bl FUN_037e24c0
    cmp r0, #0
    moveq r0, #0
    beq L_037e35f8
    add r5, r5, r7
    add r6, r6, #1
L_037e35ec:
    cmp r6, #0x43
    blt L_037e35bc
    mov r0, #1
L_037e35f8:
    cmp r0, #0
    beq L_037e36d8
    cmp r8, #0
    beq L_037e3654
    ldr r6, [pc, #0x108]
    ldr r5, [pc, #0x108]
    mov r7, #0
    b L_037e3648
L_037e3618:
    add r0, r5, r7, lsl #1
    ldrb r8, [r0, #1]
    ldrb r1, [r5, r7, lsl #1]
    mov r0, r4
    mov r2, r6
    mov r3, r8
    bl FUN_037e24c0
    cmp r0, #0
    moveq r6, #0
    beq L_037e3658
    add r6, r6, r8
    add r7, r7, #1
L_037e3648:
    cmp r7, #0xb
    blt L_037e3618
    b L_037e3654
L_037e3654:
    mov r6, #1
L_037e3658:
    cmp sb, #0
    beq L_037e36b0
    ldr r7, [pc, #0xb8]
    ldr r5, [pc, #0xb8]
    mov r8, #0
    mov r4, #2
    b L_037e36a4
L_037e3674:
    add r0, r5, r8, lsl #1
    ldrb sb, [r0, #1]
    ldrb r1, [r5, r8, lsl #1]
    mov r0, r4
    mov r2, r7
    mov r3, sb
    bl FUN_037e24c0
    cmp r0, #0
    moveq r0, #0
    beq L_037e36b4
    add r7, r7, sb
    add r8, r8, #1
L_037e36a4:
    cmp r8, #4
    blt L_037e3674
    b L_037e36b0
L_037e36b0:
    mov r0, #1
L_037e36b4:
    tst r6, r0
    moveq r0, #0
    beq L_037e36e4
    ldr r1, [pc, #0x60]
    ldr r2, [pc, #0x60]
    mov r0, r10
    mov r3, #3
    bl FUN_037e2670
    b L_037e36e4
L_037e36d8:
    mov r0, r10
    bl FUN_037e3730
    mov r0, #0
L_037e36e4:
    ldmia sp!, {r1, r2, r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    bx lr
    dcd data_037e5514 // literal loaded at 0x037e33d8
    dcd data_037fc5ac // literal loaded at 0x037e3428
    dcd FUN_037e2ee4 // literal loaded at 0x037e3448
    dcd FUN_037e2ec0 // literal loaded at 0x037e34b8
    dcd 0x004fe752 // literal loaded at 0x037e34cc
    dcd 0x037dcab4 // literal loaded at 0x037e3520
    dcd 0x037dcaf0 // literal loaded at 0x037e3540
    dcd 0x037dcac0 // literal loaded at 0x037e357c
    dcd 0x037dcacc // literal loaded at 0x037e359c
    dcd 0x037dce5f // literal loaded at 0x037e35ac
    dcd 0x037dcc37 // literal loaded at 0x037e35b0
    dcd 0x037dcb0a // literal loaded at 0x037e3608
    dcd 0x037dcb2f // literal loaded at 0x037e360c
    dcd 0x037dca62 // literal loaded at 0x037e3660
    dcd 0x037dca8a // literal loaded at 0x037e3664
    dcd 0x037dca84 // literal loaded at 0x037e36c0
    dcd 0x037dca40 // literal loaded at 0x037e36c4
}
#endif




#if ARM7_FUNCTION == 68
// rom: 0x037c33f0 FUN_037c33f0
asm void FUN_037c33f0(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    ldr r1, [pc, #0x58]
    ldr lr, [pc, #0x58]
    mov r5, #1
    add r2, r1, #0x1ec
    add r3, r1, #0x174
    mov ip, #0
    b L_037c3444
L_037c3410:
    ldrh r4, [lr]
    strh ip, [lr]
    ldrh r0, [r3]
    and r0, r0, #3
    cmp r0, #3
    ldrneh r0, [r2]
    cmpne r0, #5
    cmpne r0, #7
    cmpne r0, #8
    strneh ip, [r1]
    ldrh r0, [lr]
    movne r5, ip
    strh r4, [lr]
L_037c3444:
    cmp r5, #0
    bne L_037c3410
    ldmia sp!, {r3, r4, r5, lr}
    bx lr
    dcd 0x04808028 // literal loaded at 0x037c33f4
    dcd 0x04000208 // literal loaded at 0x037c33f8
}
#endif

#if ARM7_FUNCTION == 69
extern void arm7_arm_037c37d4(void);
// rom: 0x037c37b4 FUN_037c37b4
asm void FUN_037c37b4(void)
{
    stmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    mov r4, r1
    orr r4, r4, #1
    b arm7_arm_037c37d4
}
#endif











#if ARM7_FUNCTION == 80
extern void FUN_037c61f0(void);
// rom: 0x037c617c FUN_037c617c
asm void FUN_037c617c(void)
{
    ldr ip, [pc, #0x64]
    ldr ip, [ip]
    cmp ip, #0
    movne lr, pc
    bxne ip
    ldr ip, [pc, #0x54]
    stmdb ip!, {r0, r1, r2, r3, sp, lr}
    and r0, sp, #1
    mov sp, ip
    mrs r1, cpsr
    and r1, r1, #0x1f
    teq r1, #0x17
    bne L_037c61b8
    bl FUN_037c61f0
    b L_037c61c4
L_037c61b8:
    teq r1, #0x1b
    bne L_037c61c4
    bl FUN_037c61f0
L_037c61c4:
    ldr ip, [pc, #0x1c]
    ldr ip, [ip]
    cmp ip, #0
L_037c61d0:
    beq L_037c61d0
L_037c61d4:
    mov r0, r0
    b L_037c61d4
    ldmia sp!, {r0, r1, r2, r3, ip, lr}
    mov sp, ip
    bx lr
    dcd 0x037fc7d0 // literal loaded at 0x037c61c4
    dcd 0x03806000 // literal loaded at 0x037c6190
}
#endif


#if ARM7_FUNCTION == 82
extern void OSi_AlarmHandler(void);
// rom: 0x037c6840 FUN_037c6840
asm void FUN_037c6840(void)
{
    stmfd sp!, {r0, lr}
    bl OSi_AlarmHandler
    ldmia sp!, {r0, lr}
    bx lr
}
#endif

#if ARM7_FUNCTION == 83
// rom: 0x037c7448 FUN_037c7448
asm void FUN_037c7448(void)
{
    mov r3, #0
L_037c744c:
    cmp r3, r2
    strlth r0, [r1, r3]
    addlt r3, r3, #2
    blt L_037c744c
    bx lr
    mov ip, #0
L_037c7464:
    cmp ip, r2
    ldrlth r3, [r0, ip]
    strlth r3, [r1, ip]
    addlt ip, ip, #2
    blt L_037c7464
    bx lr
    mov ip, #0
L_037c7480:
    cmp ip, r2
    ldrlth r3, [r0, ip]
    strlth r3, [r1]
    addlt ip, ip, #2
    blt L_037c7480
    bx lr
    mov ip, #0
L_037c749c:
    cmp ip, r2
    ldrlth r3, [r0]
    strlth r3, [r1, ip]
    addlt ip, ip, #2
    blt L_037c749c
    bx lr
}
#endif

#if ARM7_FUNCTION == 84
// rom: 0x037c74e0 FUN_037c74e0
asm void FUN_037c74e0(void)
{
    mov ip, #0
L_037c74e4:
    cmp ip, r2
    ldrlt r3, [r0]
    strlt r3, [r1]
    addlt ip, ip, #4
    blt L_037c74e4
    bx lr
    stmfd sp!, {r4, r5, r6, r7, r8, sb}
    add sb, r1, r2
    mov ip, r2, lsr #5
    add ip, r1, ip, lsl #5
    mov r2, r0
    mov r3, r2
    mov r4, r2
    mov r5, r2
    mov r6, r2
    mov r7, r2
    mov r8, r2
L_037c7528:
    cmp r1, ip
    stmltia r1!, {r0, r2, r3, r4, r5, r6, r7, r8}
    blt L_037c7528
L_037c7534:
    cmp r1, sb
    stmltia r1!, {r0}
    blt L_037c7534
    ldmia sp!, {r4, r5, r6, r7, r8, sb}
    bx lr
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10}
    add r10, r1, r2
    mov ip, r2, lsr #5
    add ip, r1, ip, lsl #5
L_037c7558:
    cmp r1, ip
    ldmltia r0!, {r2, r3, r4, r5, r6, r7, r8, sb}
    stmltia r1!, {r2, r3, r4, r5, r6, r7, r8, sb}
    blt L_037c7558
L_037c7568:
    cmp r1, r10
    ldmltia r0!, {r2}
    stmltia r1!, {r2}
    blt L_037c7568
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10}
    bx lr
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10}
    add r10, r0, r2
    mov ip, r2, lsr #5
    add ip, r0, ip, lsl #5
L_037c7590:
    cmp r0, ip
    ldmltia r0!, {r2, r3, r4, r5, r6, r7, r8, sb}
    strlt r2, [r1]
    strlt r3, [r1]
    strlt r4, [r1]
    strlt r5, [r1]
    strlt r6, [r1]
    strlt r7, [r1]
    strlt r8, [r1]
    strlt sb, [r1]
    blt L_037c7590
L_037c75bc:
    cmp r0, r10
    ldmltia r0!, {r2}
    strlt r2, [r1]
    blt L_037c75bc
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10}
    bx lr
}
#endif


#if ARM7_FUNCTION == 86
extern void OS_DisableIrq(void);
extern void OS_EnableIrqMask(void);
extern void OS_ResetRequestIrqMask(void);
extern void OS_RestoreIrq(void);
extern void OS_SetIrqFunction(void);
extern void OS_SpinWait(void);
extern void PXIi_HandlerRecvFifoNotEmpty(void);
extern void data_037fc8b4(void);
// rom: 0x037c78cc FUN_037c78cc
asm void FUN_037c78cc(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    bl OS_DisableIrq
    ldr r1, [pc, #0xb4]
    mov r4, r0
    ldrh r0, [r1]
    cmp r0, #0
    bne L_037c7980
    ldr r0, [pc, #0xa4]
    mov r2, #1
    strh r2, [r1]
    mov r2, #0
    str r2, [r0, #0x38c]
    ldr r0, [pc, #0x94]
    mov r1, r2
L_037c7904:
    str r1, [r0, r2, lsl #2]
    add r2, r2, #1
    cmp r2, #0x20
    blt L_037c7904
    ldr r1, [pc, #0x80]
    ldr r6, [pc, #0x80]
    mov r5, #0x40000
    mov r0, r5
    strh r1, [r6]
    bl OS_ResetRequestIrqMask
    ldr r1, [pc, #0x70]
    mov r0, r5
    bl OS_SetIrqFunction
    mov r0, r5
    bl OS_EnableIrqMask
    mov r5, #8
    sub r8, r6, #4
    mov r6, r5
    mov r7, #0x3e8
    b L_037c7978
L_037c7954:
    mov r0, r5, lsl #8
    strh r0, [r8]
    mov r0, r7
    bl OS_SpinWait
    ldrh r0, [r8]
    and r0, r0, #0xf
    cmp r0, r5
    movne r5, r6
    sub r5, r5, #1
L_037c7978:
    cmp r5, #0
    bge L_037c7954
L_037c7980:
    mov r0, r4
    bl OS_RestoreIrq
    ldmia sp!, {r4, r5, r6, r7, r8, lr}
    bx lr
    dcd 0x037fc8b0 // literal loaded at 0x037c78d4
    dcd 0x02fffc00 // literal loaded at 0x037c78e8
    dcd data_037fc8b4 // literal loaded at 0x037c78fc
    dcd 0x0000c408 // literal loaded at 0x037c7914
    dcd 0x04000184 // literal loaded at 0x037c7918
    dcd PXIi_HandlerRecvFifoNotEmpty // literal loaded at 0x037c792c
}
#endif

#if ARM7_FUNCTION == 87
// rom: 0x037c7ca0 FUN_037c7ca0
asm void FUN_037c7ca0(void)
{
    b L_037c7cac
L_037c7ca4:
    add r0, r0, #1
    add r1, r1, #1
L_037c7cac:
    ldrsb r3, [r1]
    ldrsb r2, [r0]
    cmp r2, r3
    bne L_037c7cc4
    cmp r2, #0
    bne L_037c7ca4
L_037c7cc4:
    sub r0, r2, r3
    bx lr
}
#endif

#if ARM7_FUNCTION == 90
// rom: 0x037c8898 FUN_037c8898
int FUN_037c8898(void)
{
    unsigned short enabled = *(volatile unsigned short *)0x04004c04 & 0x100;
    return enabled != 0;
}
#endif

#if ARM7_FUNCTION == 92
extern void FUN_037ccb68(void);
extern void FUN_037d9cac(void);
extern void MICi_CommandProc(void);
extern void TPi_CommandProc(void);
// rom: 0x037ccac0 FUN_037ccac0
asm void FUN_037ccac0(void)
{
    stmfd sp!, {r3, lr}
    cmp r2, #0
    bne L_037ccb1c
    sub r0, r0, #4
    cmp r0, #5
    bhi L_037ccb1c
    add r0, pc, r0, lsl #1
    ldrh r0, [r0, #4]
    add pc, pc, r0
    dcd 0x0034002c // halfword switch table dispatched at 0x037ccae0
    dcd 0x00340008 // halfword switch table dispatched at 0x037ccae0
    dcd 0x00140020 // halfword switch table dispatched at 0x037ccae0
    mov r0, r1
    bl TPi_CommandProc
    b L_037ccb1c
    mov r0, r1
    bl MICi_CommandProc
    b L_037ccb1c
    mov r0, r1
    bl FUN_037ccb68
    b L_037ccb1c
    mov r0, r1
    bl FUN_037d9cac
L_037ccb1c:
    ldmia sp!, {r3, lr}
    bx lr
}
#endif



#if ARM7_FUNCTION == 95
// rom: 0x037cfef8 FUN_037cfef8
asm void FUN_037cfef8(void)
{
    stmfd sp!, {r2, r3}
    ldr r1, [r0, #4]
    ldr r2, [pc, #0x34]
    ldrb r1, [r1]
    strh r1, [r2]
    ldr r1, [r0, #4]
    add r1, r1, #1
    str r1, [r0, #4]
    sub r1, r2, #2
L_037cff1c:
    ldrh r0, [r1]
    tst r0, #0x80
    bne L_037cff1c
    ldr r0, [pc, #0xc]
    ldrh r0, [r0]
    strh r0, [sp]
    ldmia sp!, {r2, r3}
    bx lr
    dcd 0x040001a2 // literal loaded at 0x037cff28
}
#endif













#if ARM7_FUNCTION == 108
extern void FUN_037c4638(void);
extern void FUN_037c57e8(void);
extern void OS_LockMutex(void);
extern void PXI_SendWordByFifo(void);
// rom: 0x037dd618 FUN_037dd618
asm void FUN_037dd618(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    ldr r0, [pc, #0x3c]
    bl OS_LockMutex
    ldr r4, [pc, #0x38]
    mov r5, #0x100
    b L_037dd638
L_037dd630:
    mov r0, r5
    bl FUN_037c4638
L_037dd638:
    ldrh r1, [r4]
    tst r1, #1
    bne L_037dd630
    ldr r0, [pc, #0x1c]
    orr r1, r1, #1
    strh r1, [r4]
    ldr r0, [r0, #0x54c]
    ldr r0, [r0, #8]
    ldmia sp!, {r3, r4, r5, lr}
    bx lr
    dcd 0x02fcecc4 // literal loaded at 0x037dd61c
    dcd 0x02ffff96 // literal loaded at 0x037dd624
    dcd 0x02fce79c // literal loaded at 0x037dd644
}
#endif


#if ARM7_FUNCTION == 110
extern void data_037e5464(void);
// rom: 0x037ddd90 FUN_037ddd90
asm void FUN_037ddd90(void)
{
    stmfd sp!, {r3, lr}
    ldr ip, [pc, #0x38]
    mov lr, #0
    mov r3, #1
    mov r2, lr
    mov r1, #0x40000
    mvn r0, #0
L_037dddac:
    str r3, [ip]
    str r2, [ip, #4]
    str r1, [ip, #8]
    add lr, lr, #1
    str r0, [ip, #0xc]
    cmp lr, #3
    add ip, ip, #0x10
    ble L_037dddac
    ldmia sp!, {r3, lr}
    bx lr
    dcd data_037e5464 // literal loaded at 0x037ddd94
}
#endif








#if ARM7_FUNCTION == 118
// rom: 0x037e4eac FUN_037e4eac
asm void FUN_037e4eac(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb}
    mov ip, r2, lsr #5
    add ip, r1, ip, lsl #5
L_037e4eb8:
    cmp r1, ip
    ldrlt r2, [r0]
    ldrlt r3, [r0]
    ldrlt r4, [r0]
    ldrlt r5, [r0]
    ldrlt r6, [r0]
    ldrlt r7, [r0]
    ldrlt r8, [r0]
    ldrlt sb, [r0]
    stmltia r1!, {r2, r3, r4, r5, r6, r7, r8, sb}
    blt L_037e4eb8
    ldmia sp!, {r4, r5, r6, r7, r8, sb}
    bx lr
}
#endif

#if ARM7_FUNCTION == 119
// rom: 0x037e4eec FUN_037e4eec
asm void FUN_037e4eec(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb}
    mov ip, r2, lsr #5
    add ip, r0, ip, lsl #5
L_037e4ef8:
    cmp r0, ip
    ldmltia r0!, {r2, r3, r4, r5, r6, r7, r8, sb}
    strlt r2, [r1]
    strlt r3, [r1]
    strlt r4, [r1]
    strlt r5, [r1]
    strlt r6, [r1]
    strlt r7, [r1]
    strlt r8, [r1]
    strlt sb, [r1]
    blt L_037e4ef8
    ldmia sp!, {r4, r5, r6, r7, r8, sb}
    bx lr
}
#endif
