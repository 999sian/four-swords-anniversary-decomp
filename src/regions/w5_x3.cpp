
extern "C" void OS_GetArenaLo(...);

extern "C" void OS_GetArenaHi(...);

extern "C" void func_020a3950(...);

extern "C" void func_0218ac04(...);

extern "C" void func_02012e68(...);
extern "C" void func_020188f4(...);

extern "C" void func_02019780(...);
extern "C" void func_0218aa10(...);

extern "C" void func_0201cc94(...);
extern "C" void func_020a395c(...);

extern "C" void func_0201c7c4(...);
extern "C" void func_020a4144(...);

extern "C" void func_02015918(...);
extern "C" void func_0218aa2c(...);
extern "C" void func_0200de84(...);
extern "C" void func_02015ae4(...);
extern "C" void func_0218afd8(...);
extern "C" void OSi_ThreadInfo(...);

extern "C" void func_0218982c(...);
extern "C" void func_021894e4(...);
extern "C" void func_0218b0e4(...);
extern "C" void func_020a4798(...);
extern "C" void func_0200de4c(...);
extern "C" void Mem_Copy1(...);
extern "C" void func_020197d8(...);

extern "C" void func_02189840(...);
extern "C" void func_0201a1dc(...);
extern "C" void func_020173dc(...);
extern "C" void func_020172bc(...);
extern "C" void func_0218a514(...);
extern "C" void func_02017f64(...);
extern "C" void func_0218947c(...);
extern "C" void func_0218a9cc(...);
extern "C" void func_02017080(...);
extern "C" void func_0218a7c8(...);
extern "C" void DC_FlushRange(...);
extern "C" void func_020a39cc(...);
extern "C" void func_02015c28(...);
extern "C" void OS_WakeupThreadDirect(...);
extern "C" void func_0200db54(...);
extern "C" void func_0200de64(...);
extern "C" void func_02017a5c(...);
extern "C" void func_0218b598(...);

extern "C" void func_02189854(...);
extern "C" void func_020046b9_unk(...);
extern "C" void func_02017238(...);
extern "C" void func_02017434(...);
extern "C" void func_0218a4ec(...);
extern "C" void func_02019718(...);
extern "C" void OS_EnableIrqMask(...);
extern "C" void func_02018cf0(...);
extern "C" void func_021894ac(...);
extern "C" void func_0218a7b8(...);
extern "C" void func_0218a880(...);
extern "C" void func_02019704(...);
extern "C" void func_0201d56c(...);
extern "C" void func_0201d650(...);
extern "C" void data_020dfbe4(...);
extern "C" void func_02019e54(...);
extern "C" void func_0218b768(...);
extern "C" void func_020a4300(...);
extern "C" void func_02019dd4(...);
extern "C" void func_0218ae54(...);
extern "C" void func_0218ad74(...);
extern "C" void func_0218ac60(...);
extern "C" void func_0218aec0(...);
extern "C" void func_0218b390(...);
// arm9i (ARM9i autoload 0x021870C0) functions transcribed from the ROM.

// rom: 0x218a25c arm9i_0218a25c
#define EXTERN_C_DECL extern "C"

asm void arm9i_0218a25c(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    cmp r0, #0
    addeq r2, r2, r2, lsr #31
    moveq r2, r2, asr #1
    add r2, r1, r2
    mov lr, r1
    cmp r1, r2
    bge _L218a2b4
    ldr r4, =0x21bfab0
    mov ip, r1, lsl #1
    add r4, r4, r0, lsl #4
    ldrh ip, [ip, r4]
    and r4, ip, #0x300
    and ip, ip, #3
    mov r4, r4, asr #8
_L218a298:
    cmp ip, #3
    cmpeq r4, #3
    movne r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    add lr, lr, #1
    cmp lr, r2
    blt _L218a298
_L218a2b4:
    mov r5, r1
    cmp r1, r2
    bge _L218a2e8
    ldr r4, =0x21bfab0
    add lr, r4, r0, lsl #4
_L218a2c8:
    mov r4, r5, lsl #1
    ldrh ip, [r4, lr]
    add r5, r5, #1
    cmp r5, r2
    bic ip, ip, #0x300
    orr ip, ip, r3, lsl #8
    strh ip, [r4, lr]
    blt _L218a2c8
_L218a2e8:
    cmp r0, #0
    bne _L218a2fc
    mov r0, r1
    bl func_0218982c
    ldmia sp!, {r3, r4, r5, pc}
_L218a2fc:
    cmp r0, #1
    bne _L218a310
    mov r0, r1
    bl func_02189840
    ldmia sp!, {r3, r4, r5, pc}
_L218a310:
    cmp r0, #2
    movne r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    mov r0, r1
    bl func_02189854
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x218a32c arm9i_0218a32c
asm void arm9i_0218a32c(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r5, #4
    cmp r0, #0
    movne r5, #8
    mov lr, #0
    cmp r5, #0
    mov r4, #0
    ble _L218a380
    ldr r2, =0x21bfab0
    add r3, r2, r0, lsl #4
_L218a354:
    mov ip, r4, lsl #1
    ldrh r2, [ip, r3]
    add r4, r4, #1
    and r0, r2, #0x300
    cmp r1, r0, asr #8
    biceq r0, r2, #0x300
    orreq r0, r0, #0x300
    streqh r0, [ip, r3]
    addeq lr, lr, #1
    cmp r4, r5
    blt _L218a354
_L218a380:
    mov r0, lr
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x218a38c arm9i_0218a38c
asm void arm9i_0218a38c(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    cmp r0, #0
    addeq r2, r2, r2, lsr #31
    moveq r2, r2, asr #1
    add r5, r1, r2
    cmp r1, r5
    mov r4, #0
    bge _L218a3e0
    ldr r2, =0x21bfab0
    add ip, r2, r0, lsl #4
_L218a3b4:
    mov lr, r1, lsl #1
    ldrh r2, [lr, ip]
    add r1, r1, #1
    and r0, r2, #0x300
    cmp r3, r0, asr #8
    biceq r0, r2, #0x300
    orreq r0, r0, #0x300
    streqh r0, [lr, ip]
    addeq r4, r4, #1
    cmp r1, r5
    blt _L218a3b4
_L218a3e0:
    mov r0, r4
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x218a3ec arm9i_0218a3ec
asm void arm9i_0218a3ec(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r5, #4
    cmp r0, #0
    movne r5, #8
    mov lr, #0
    cmp r5, #0
    mov r4, #0
    ble _L218a44c
    ldr r3, =0x21bfab0
    mov r2, #1
    add ip, r3, r0, lsl #4
_L218a418:
    mov r0, r4, lsl #1
    ldrh r0, [r0, ip]
    and r3, r0, #0x300
    and r0, r0, #3
    cmp r0, #3
    mov r0, r3, asr #8
    bne _L218a440
    cmp r0, r1
    cmpne r0, #3
    orreq lr, lr, r2, lsl r4
_L218a440:
    add r4, r4, #1
    cmp r4, r5
    blt _L218a418
_L218a44c:
    mov r0, lr
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x218a458 arm9i_0218a458
asm void arm9i_0218a458(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r7, r0
    mov r2, r7
    mov r0, #0x12
    mov r6, r1
    bl func_0201a1dc
    cmp r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, pc}
    mov r5, #1
    mov r4, #0x12
_L218a480:
    mov r0, r5
    bl func_020046b9_unk
    mov r0, r4
    mov r1, r6
    mov r2, r7
    bl func_0201a1dc
    cmp r0, #0
    bne _L218a480
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x218a4a4 arm9i_0218a4a4
asm void arm9i_0218a4a4(void)
{
    cmp r1, #0
    movne ip, r0, lsr #0x14
    andne ip, ip, #0xf
    strne ip, [r1]
    cmp r2, #0
    movne r1, r0, lsr #0x12
    andne r1, r1, #3
    strne r1, [r2]
    cmp r3, #0
    movne r1, r0, lsr #0x10
    andne r1, r1, #3
    strne r1, [r3]
    ldr r1, [sp]
    cmp r1, #0
    movne r0, r0, lsl #0x10
    movne r0, r0, lsr #0x10
    strne r0, [r1]
    bx lr
}

// rom: 0x218a4ec arm9i_0218a4ec
asm void arm9i_0218a4ec(void)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    bl func_020173dc
    strh r0, [r4]
    ldrh r0, [r4]
    ldr r1, =0x2fff680
    mov r2, #0
    bl func_02017238
    ldmia sp!, {r4, pc}
}

// rom: 0x218a514 arm9i_0218a514
asm void arm9i_0218a514(void)
{
    stmfd sp!, {r4, lr}
    ldr r1, =0x2fff680
    mov r4, r0
    mov r2, #0
    bl func_020172bc
    mov r0, r4
    bl func_02017434
    ldmia sp!, {r4, pc}
}

// rom: 0x218a538 arm9i_0218a538
asm void arm9i_0218a538(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r5, r0
    bl func_02019704
    mov r4, r0
    mov r0, r5
    bl func_0218a4ec
    mov r0, r4
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x218a558 arm9i_0218a558
asm void arm9i_0218a558(void)
{
    stmfd sp!, {r4, lr}
    mov r4, r1
    bl func_0218a514
    mov r0, r4
    bl func_02019718
    ldmia sp!, {r4, pc}
}

// rom: 0x218a570 arm9i_0218a570
asm void arm9i_0218a570(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r3, #0xc
    mul r6, r0, r3
    ldr ip, =0x21298b4
    add r4, r0, #0x1c
    mov r5, #1
    mov r0, r5, lsl r4
    ldr r3, =0x21298bc
    str r1, [ip, r6]
    str r2, [r3, r6]
    bl OS_EnableIrqMask
    and r1, r0, r5, lsl r4
    ldr r0, =0x21298b8
    str r1, [r0, r6]
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x218a5b8 arm9i_0218a5b8
asm void arm9i_0218a5b8(void)
{
    stmfd sp!, {r3, lr}
    bl func_02017f64
    mov r0, #3
    mov r1, #0x8000000
    mov r2, #0x32
    bl func_02018cf0
    ldmia sp!, {r3, pc}
}

// rom: 0x218a620 arm9i_0218a620
asm void arm9i_0218a620(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    ldr r4, =0x2ffd800
    mov ip, #0
    ldrb r4, [r4]
    cmp r4, #0x76
    movhi r4, #0x76
    cmp r4, #0
    ble _L218a6a0
    and r1, r1, r3
    and lr, r0, r2
_L218a648:
    mov r0, ip, lsl #3
    add r5, r0, #0x2f00000
    add r5, r5, #0xfd000
    ldr r7, [r5, #0x850]
    ldr r8, [r5, #0x854]
    and r6, r2, r7
    and r5, r3, r8
    cmp r1, r5
    cmpeq lr, r6
    bne _L218a694
    and r5, r8, #8
    and r6, r7, #0
    cmp r5, #0
    cmpeq r6, #0
    ldreq r1, =0x2ffd800
    addeq r1, r1, r0
    ldreq r0, [r1, #0x50]
    ldreq r1, [r1, #0x54]
    ldmeqfd sp!, {r4, r5, r6, r7, r8, pc}
_L218a694:
    add ip, ip, #1
    cmp ip, r4
    blt _L218a648
_L218a6a0:
    mov r0, #0
    mov r1, r0
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x218a6b0 arm9i_0218a6b0
asm void arm9i_0218a6b0(void)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    mov r1, #0x1c
    mul r3, r4, r1
    add r1, r3, #0x4000000
    add r1, r1, #0x4000
    ldr r2, [r1, #0x11c]
    ldr r1, =0x400411c
    tst r2, #0x10000000
    beq _L218a6e0
    bl func_0218947c
    ldmia sp!, {r4, pc}
_L218a6e0:
    ldr r0, [r3, r1]
    and r0, r0, #0xf000000
    cmp r0, #0x8000000
    bhi _L218a700
    bhs _L218a730
    cmp r0, #0x4000000
    beq _L218a71c
    b _L218a744
_L218a700:
    cmp r0, #0x9000000
    bhi _L218a710
    beq _L218a730
    b _L218a744
_L218a710:
    cmp r0, #0xb000000
    beq _L218a738
    b _L218a744
_L218a71c:
    ldr r1, =0x40001a4
_L218a720:
    ldr r0, [r1]
    tst r0, #0x80000000
    bne _L218a720
    ldmia sp!, {r4, pc}
_L218a730:
    mov r0, r4
    bl func_0218947c
_L218a738:
    mov r0, r4
    bl func_021894ac
    ldmia sp!, {r4, pc}
_L218a744:
    ldr r0, [r3, r1]
    tst r0, #0x20000000
    mov r0, r4
    bne _L218a75c
    bl func_0218947c
    ldmia sp!, {r4, pc}
_L218a75c:
    bl func_021894ac
    ldmia sp!, {r4, pc}
}

// rom: 0x218a76c arm9i_0218a76c
asm void arm9i_0218a76c(void)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    bl func_0218a9cc
    cmp r0, #0
    ldmeqfd sp!, {r4, pc}
    ldr r0, =0x21bfae8
    ldr r1, =0x212b920
    ldr r0, [r0]
    str r4, [r1, #0x14]
    bl func_0201d650
    ldr r0, =data_020dfbe4
    ldr r0, [r0, #4]
    cmp r0, #0
    ldmeqfd sp!, {r4, pc}
    bl func_0218a7b8
    ldmia sp!, {r4, pc}
}

// rom: 0x218a7b8 arm9i_0218a7b8
asm void arm9i_0218a7b8(void)
{
    ldr ip, =func_0218a880
    mov r0, #1
    bx ip
}

// rom: 0x218a7c8 arm9i_0218a7c8
asm void arm9i_0218a7c8(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    ldr r6, =0x2fffff4
    mov r0, #0
    sub r5, r6, #4
    mov r1, r5
    strb r0, [r6]
    bl func_02017080
    mov r4, #1
    mov r0, r4
    mov r1, r5
    bl func_02017080
    bl func_02019704
    strb r4, [r6]
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x218a804 arm9i_0218a804
asm void arm9i_0218a804(void)
{
    mov r1, r0
    ldr r0, =0x21bfae8
    ldr ip, =func_0201d56c
    mov r2, #0xff
    mov r3, #0
    bx ip
}

// rom: 0x218a824 arm9i_0218a824
asm void arm9i_0218a824(void)
{
    mov r3, r0
    mov r2, r1
    mov r1, r3
    ldr r0, =0x21bfaf0
    ldr ip, =func_0201d56c
    mov r3, #0
    bx ip
}

// rom: 0x218a848 arm9i_0218a848
asm void arm9i_0218a848(void)
{
    ldr r0, =0x21bfaf0
    ldr ip, =func_0201d650
    ldr r0, [r0]
    bx ip
}

// rom: 0x218a860 arm9i_0218a860
asm void arm9i_0218a860(void)
{
    ldr r1, =data_020dfbe4
    str r0, [r1, #4]
    bx lr
}

// rom: 0x218a870 arm9i_0218a870
asm void arm9i_0218a870(void)
{
    ldr r0, =data_020dfbe4
    ldr r0, [r0, #4]
    bx lr
}

// rom: 0x218a880 arm9i_0218a880
asm void arm9i_0218a880(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r1, =0x21bfaf0
    mov r5, r0
    ldr r0, [r1]
    bl func_0201d650
    bl func_02012e68
    ldr r2, =0x4001000
    ldr r1, =0x4000204
    ldr r0, [r2]
    mov r4, #0
    bic r0, r0, #0x10000
    str r0, [r2]
    ldrh r0, [r1]
    orr r0, r0, #0x8000
    strh r0, [r1]
    ldr r7, =0x2fffc3c
    mov r6, #0x32
_L218a8c4:
    ldr r8, [r7]
    ldr r0, [r7]
    cmp r8, r0
    bne _L218a8e8
_L218a8d4:
    mov r0, r6
    bl func_02019780
    ldr r0, [r7]
    cmp r8, r0
    beq _L218a8d4
_L218a8e8:
    add r4, r4, #1
    cmp r4, #3
    blt _L218a8c4
    cmp r5, #0
    mov sb, #1
    mov r4, #0
    ldr r5, =0x51d23
    ldr r11, =0x2000300
    ldr r8, =0x2fff684
    movne sb, #0
    add r6, sp, #0
    mov r7, r4
_L218a918:
    ldr r0, [r8]
    mov r10, #0x13
    cmp sb, #0
    moveq r10, #0x14
    cmp r0, #1
    ldr r0, =data_020dfbe4
    moveq r10, #0x14
    streq r7, [r11]
    mov r1, #0xe
    str r1, [r0]
    mov r0, r10
    mov r1, #0
    mov r2, r6
    bl func_0201cc94
    cmp r0, #0
    beq _L218a97c
_L218a958:
    mov r0, r5
    bl func_02019780
    bl func_0201c7c4
    mov r0, r10
    mov r1, r4
    mov r2, r6
    bl func_0201cc94
    cmp r0, #0
    bne _L218a958
_L218a97c:
    ldrh r0, [sp]
    cmp r0, #0
    beq _L218a994
    mov r0, r5
    bl func_02019780
    b _L218a918
_L218a994:
    bl func_02019704
    bl func_02015918
    bl func_021894e4
    bl func_0218a7c8
    bl func_02019e54
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x218a9cc arm9i_0218a9cc
asm void arm9i_0218a9cc(void)
{
    stmfd sp!, {r4, lr}
    bl func_02019704
    ldr r1, =0x21bfaec
    ldr r2, [r1]
    cmp r2, #0
    beq _L218a9f0
    bl func_02019718
    mov r0, #0
    ldmia sp!, {r4, pc}
_L218a9f0:
    mov r4, #1
    str r4, [r1]
    bl func_02019718
    mov r0, r4
    ldmia sp!, {r4, pc}
}

// rom: 0x218aa10 arm9i_0218aa10
asm void arm9i_0218aa10(void)
{
    stmfd sp!, {r4, lr}
    ldr r0, =0x21bfb28
    mov r4, r3
    bl func_0218b768
    mov r0, r4
    ldmia sp!, {r4, pc}
}

// rom: 0x218aa2c arm9i_0218aa2c
asm void arm9i_0218aa2c(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    ldr ip, =0x217dae0
    mov r4, r0
    ldr r0, [ip, #0x508]
    mov r5, r3
    cmn r0, #1
    mov r7, r1
    mov r6, r2
    moveq r5, #0
    beq _L218aa88
    mov r0, r7
    mov r1, r5
    bl DC_FlushRange
    ldr r2, =func_0218ae54
    ldr r0, =0x21bfb0c
    mov r1, #0
    stmib r0, {r2, r4}
    str r6, [r0, #0xc]
    str r7, [r0, #0x10]
    str r5, [r0, #0x14]
    str r1, [r0]
    str r1, [r0, #0x18]
    bl func_020a4300
_L218aa88:
    mov r0, r5
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x218aa9c arm9i_0218aa9c
asm void arm9i_0218aa9c(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0xc
    mov r4, #0
    mov r0, r4
    bl OS_GetArenaLo
    add r1, r0, #0x1f
    mov r0, r4
    bic r8, r1, #0x1f
    bl OS_GetArenaHi
    mov r5, r0
    bl func_020a3950
    bl func_0218ac04
    mov r7, r0
    add r1, r8, r7
    bic r0, r5, #0x1f
    cmp r1, r0
    bls _L218aaec
    bl func_02019dd4
    add sp, sp, #0xc
    ldmia sp!, {r3, r4, r5, r6, r7, r8, pc}
_L218aaec:
    mov r0, r4
    bl func_020188f4
    ldr r6, =0x21bfb04
    ldr r5, =0x21bfb08
    str r8, [r6]
    str r7, [r5]
    bl func_020197d8
    cmp r0, #1
    addne sp, sp, #0xc
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, pc}
    ldr r0, =0x2ffe01c
    ldrb r0, [r0]
    tst r0, #1
    addeq sp, sp, #0xc
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, pc}
    ldr r1, =0x217dae0
    sub r3, r4, #1
    ldr r2, =func_0218aa10
    ldr r0, =0x217e004
    str r3, [r1, #0x508]
    str r2, [r0, #4]
    bl func_020173dc
    mov r0, r0, lsl #0x10
    mov r7, r0, lsr #0x10
    mov r0, r7
    bl func_020a395c
    bl func_020a3950
    mov r1, r0
    ldr r2, =func_020a4144
    ldr r0, =func_0218aa2c
    str r2, [sp]
    str r0, [sp, #4]
    ldr r0, =0x21bfb28
    str r0, [sp, #8]
    ldr r2, [r6]
    ldr r3, [r5]
    bl func_0218b0e4
    str r4, [r6]
    str r4, [r5]
    mov r0, r7
    bl func_020a39cc
    mov r0, r7
    bl func_02017434
    add sp, sp, #0xc
    ldmia sp!, {r3, r4, r5, r6, r7, r8, pc}
}

// rom: 0x218ac04 arm9i_0218ac04
asm void arm9i_0218ac04(void)
{
    ldr r2, [r0, #0x204]
    mov r1, #0x14
    mul r1, r2, r1
    add r1, r1, #0xff
    ldr r2, [r0, #0x1fc]
    ldr r0, [r0, #0x200]
    mov ip, #0
    add r2, r2, #0x1f
    mov r0, r0, lsl #5
    bic r3, r2, #0x1f
    add r2, r0, #0x1f
    add r1, r1, #0x500
    sub r0, ip, #0x600
    and r0, r1, r0
    mov r0, r0, lsl #2
    add r0, r0, #0x1f
    add r3, r3, #0
    bic r1, r2, #0x1f
    add r1, r3, r1
    bic r0, r0, #0x1f
    add r0, r1, r0
    add r0, r0, #0x260
    bx lr
}

// rom: 0x218ac60 arm9i_0218ac60
asm void arm9i_0218ac60(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    sub sp, sp, #0x78
    mov r8, r0
    add r10, sp, #0x14
    mov r7, r1
    ldr r0, =0x21bfbfc
    mov sb, #0x64
    mov r6, r2
    mov r1, r10
    mov r2, sb
    add r5, sp, #0
    mov r4, #0
    bl Mem_Copy1
    mov r0, r10
    mov r1, r7
    mov r2, r6
    bl func_0200de64
    mov r0, r10
    mov r1, r5
    bl func_0200de84
    ldr r0, =0x21bfb98
    mov r2, sb
    mov r1, r10
    bl Mem_Copy1
    mov r0, r10
    mov r1, r5
    mov r2, #0x14
    bl func_0200de64
    mov r0, r10
    mov r1, r5
    bl func_0200de84
    ldr r0, [r5]
    ldmia r8, {r1, r2}
    eor r0, r1, r0
    orr r3, r0, #0
    ldr r0, [r5, #4]
    ldr r1, [r8, #8]
    eor r0, r2, r0
    orr r2, r3, r0
    ldr r0, [r5, #8]
    ldr r3, [r8, #0xc]
    eor r0, r1, r0
    orr ip, r2, r0
    ldr r2, [r5, #0xc]
    ldr r1, [r8, #0x10]
    ldr r0, [r5, #0x10]
    eor r2, r3, r2
    orr r2, ip, r2
    eor r0, r1, r0
    orrs r0, r2, r0
    addeq sp, sp, #0x78
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
    bl func_020197d8
    cmp r0, #1
    bne _L218ad60
    bl func_020a4798
    cmp r0, #0
    beq _L218ad60
    mov r0, r7
    mov r1, r4
    mov r2, r6
    bl func_02015c28
    add sp, sp, #0x78
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L218ad60:
    bl func_02019dd4
    add sp, sp, #0x78
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x218ad74 arm9i_0218ad74
asm void arm9i_0218ad74(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r4, #0
    mov r7, r0
    mov r5, r4
    mov r6, r4
    bl func_02019704
    ldr r1, [r7, #0x40]
    cmp r1, #0
    bne _L218ae00
    ldr r2, [r7, #0x50]
    cmp r2, #0
    beq _L218ade8
    ldr r1, [r2, #8]
    ldr r3, =0x1ff
    ldr r4, [r2, #0x10]
    and r6, r1, r3
    add r3, r4, r6
    str r3, [r2, #0xc]
    mov r3, #0x14
    ldr r4, [r7, #0x24]
    str r2, [r7, #0x40]
    mla r5, r4, r3, r6
    add r4, r5, #0xff
    add r4, r4, #0x100
    sub r3, r3, #0x214
    sub r5, r1, r6
    and r6, r4, r3
    ldr r4, [r2, #0x10]
    b _L218ae00
_L218ade8:
    ldr r1, [r7, #0x44]
    cmp r1, #0
    strne r1, [r7, #0x40]
    ldrne r4, [r1, #0xc]
    ldrne r5, [r1, #8]
    ldrne r6, [r7, #0x20]
_L218ae00:
    bl func_02019718
    cmp r4, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, pc}
    ldr r0, [r7, #0x30]
    ldr ip, [r7, #0x38]
    mov r1, r4
    mov r2, r5
    mov r3, r6
    blx ip
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, r6, r7, pc}
    ldr r0, [r7, #0x30]
    ldr ip, [r7, #0x34]
    mov r1, r4
    mov r2, r5
    mov r3, r6
    blx ip
    mov r0, r7
    bl func_0218ae54
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x218ae54 arm9i_0218ae54
asm void arm9i_0218ae54(void)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    bl func_02019704
    ldr r3, [r4, #0x44]
    ldr r1, [r4, #0x40]
    cmp r1, r3
    bne _L218ae88
    ldr r2, [r3]
    ldr r1, [r4, #0x48]
    str r2, [r4, #0x44]
    str r1, [r3]
    str r3, [r4, #0x48]
    b _L218aea0
_L218ae88:
    ldr r3, [r4, #0x50]
    ldr r1, [r4, #0x54]
    ldr r2, [r3]
    str r2, [r4, #0x50]
    str r1, [r3]
    str r3, [r4, #0x54]
_L218aea0:
    mov r1, #0
    str r1, [r4, #0x40]
    bl func_02019718
    ldr r0, [r4, #0x3c]
    bl OS_WakeupThreadDirect
    mov r0, r4
    bl func_0218ad74
    ldmia sp!, {r4, pc}
}

// rom: 0x218aec0 arm9i_0218aec0
asm void arm9i_0218aec0(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r8, r0
    mov r0, r1
    ldr r1, [r8, #0x24]
    bl func_0200db54
    mov r4, r0
    add r7, r8, #0x58
_L218aedc:
    ldr r6, [r7]
    ldr r0, [r6, #4]
    mov r5, r6
    cmp r0, r4
    bne _L218af08
    ldr r0, [r6]
    str r0, [r7]
    ldr r0, [r8, #0x58]
    str r0, [r6]
    str r6, [r8, #0x58]
    b _L218afd0
_L218af08:
    ldr r0, [r6]
    cmp r0, #0
    bne _L218afc8
    bl func_02019704
    ldr r2, [r8, #0x54]
    cmp r2, #0
    beq _L218af44
_L218af24:
    ldr r1, [r2, #4]
    cmp r1, r4
    moveq r5, r2
    moveq r6, #0
    beq _L218af44
    ldr r2, [r2]
    cmp r2, #0
    bne _L218af24
_L218af44:
    cmp r6, #0
    beq _L218afb0
    ldr r3, [r8, #0x50]
    add r2, r8, #0x50
    cmp r3, #0
    beq _L218af80
_L218af5c:
    ldr r1, [r3, #4]
    cmp r1, r4
    moveq r5, r3
    moveq r6, #0
    beq _L218af80
    mov r2, r3
    ldr r3, [r3]
    cmp r3, #0
    bne _L218af5c
_L218af80:
    cmp r6, #0
    beq _L218afb0
    mov r1, #0
    str r1, [r7]
    str r6, [r2]
    str r4, [r6, #4]
    ldr r2, [r8, #0x24]
    mov r1, #0x14
    mul r1, r2, r1
    ldr r2, [r8, #0x10]
    mla r1, r4, r1, r2
    str r1, [r6, #8]
_L218afb0:
    bl func_02019718
    cmp r6, #0
    beq _L218afd0
    mov r0, r8
    bl func_0218ad74
    b _L218afd0
_L218afc8:
    mov r7, r6
    b _L218aedc
_L218afd0:
    mov r0, r5
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x218afd8 arm9i_0218afd8
asm void arm9i_0218afd8(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r8, r0
    mov r7, r1
    ldr r3, [r8]
    mov r5, r7
    ldr r2, [r8, #4]
    sub r5, r5, r3
    cmp r5, r2
    mov r4, #0
    blo _L218b020
    ldr r1, [r8, #8]
    ldr r0, [r8, #0xc]
    sub r1, r3, r1
    add r5, r5, r1
    cmp r5, r0
    addlo r5, r5, r2
    blo _L218b020
    bl func_02019dd4
_L218b020:
    ldr r1, [r8, #0x20]
    mov r0, r5
    bl func_0200db54
    mov r5, r0
    add r6, r8, #0x4c
_L218b034:
    ldr r1, [r6]
    ldr r0, [r1, #4]
    cmp r0, r5
    bne _L218b060
    ldr r0, [r1]
    str r0, [r6]
    ldr r0, [r8, #0x4c]
    str r0, [r1]
    str r1, [r8, #0x4c]
    ldr r4, [r1, #0xc]
    b _L218b0dc
_L218b060:
    ldr r0, [r1]
    cmp r0, #0
    bne _L218b0d4
    bl func_02019704
    ldr r2, [r6]
    mov r1, #0
    str r1, [r6]
    ldr r3, [r8, #0x44]
    add r1, r8, #0x44
    cmp r3, #0
    beq _L218b09c
_L218b08c:
    mov r1, r3
    ldr r3, [r3]
    cmp r3, #0
    bne _L218b08c
_L218b09c:
    str r2, [r1]
    str r5, [r2, #4]
    ldr r1, [r8, #0x20]
    sub r1, r1, #1
    mvn r1, r1
    and r1, r7, r1
    str r1, [r2, #8]
    bl func_02019718
    mov r0, r8
    mov r1, r5
    bl func_0218aec0
    mov r0, r8
    bl func_0218ad74
    b _L218b0dc
_L218b0d4:
    mov r6, r1
    b _L218b034
_L218b0dc:
    mov r0, r4
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x218b0e4 arm9i_0218b0e4
asm void arm9i_0218b0e4(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x80
    mov r7, r1
    ldr r5, [r7, #0x204]
    mov sb, #0x14
    mul r1, r5, sb
    add r6, r1, #0xff
    ldr r4, [r7, #0x200]
    ldr r8, [r7, #0x1fc]
    mov r10, #0x600
    add r1, r2, #0x1f
    add r8, r8, #0x1f
    mov r2, r4, lsl #5
    bic r1, r1, #0x1f
    bic ip, r8, #0x1f
    add r11, r2, #0x1f
    add r2, r1, r3
    mov r8, r0
    add r3, r1, ip
    bic r0, r11, #0x1f
    add r0, r3, r0
    add r6, r6, #0x500
    rsb r10, r10, #0
    and r6, r6, r10
    mov r6, r6, lsl #2
    add r6, r6, #0x1f
    bic r6, r6, #0x1f
    add r10, r0, r6
    add r6, r10, #0x200
    bic r11, r2, #0x1f
    add r2, r6, #0x60
    str r3, [r8, #0x60]
    str r1, [r8, #0x5c]
    str r0, [r8, #0x64]
    str r10, [r8, #0x68]
    str r6, [r8, #0x6c]
    cmp r2, r11
    bls _L218b188
    bl func_02019dd4
    add sp, sp, #0x80
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L218b188:
    mov r6, #0
    mov r0, r6
    sub r2, r2, r1
    bl func_02015ae4
    ldr r2, [r7, #0x1e0]
    ldr r1, [r7, #0x1e4]
    ldr r0, [r7, #0x1e8]
    ldr r10, [r7, #0x1ec]
    ldr lr, [r7, #0x1f0]
    ldr ip, [r7, #0x1f4]
    ldr r3, [r7, #0x1f8]
    ldr r11, [r7, #0x1fc]
    str r2, [r8]
    ldr r2, [sp, #0xa8]
    str r1, [r8, #4]
    ldr r1, [sp, #0xac]
    str r0, [r8, #8]
    ldr r0, [sp, #0xb0]
    str r10, [r8, #0xc]
    mov r10, #4
    str lr, [r8, #0x10]
    mov lr, #0x20
    str r3, [r8, #0x18]
    str r2, [r8, #0x34]
    str r0, [r8, #0x30]
    str ip, [r8, #0x14]
    str r11, [r8, #0x1c]
    str r4, [r8, #0x20]
    str r5, [r8, #0x24]
    str r10, [r8, #0x28]
    str lr, [r8, #0x2c]
    str r1, [r8, #0x38]
    ldr r3, =0x218abc4
    add r2, sp, #0x40
    add r0, sp, #0
    b _L218b230
_L218b218:
    ldrb r1, [r3, r6]
    eor r4, r1, #0x36
    eor r1, r1, #0x5c
    strb r4, [r2, r6]
    strb r1, [r0, r6]
    add r6, r6, #1
_L218b230:
    cmp r6, #0x40
    blt _L218b218
    ldr r4, =0x21bfbfc
    mov r0, r4
    bl func_0200de4c
    ldr r6, =0x21bfb98
    mov r0, r6
    bl func_0200de4c
    mov r0, r4
    mov r4, #0x40
    add r1, sp, #0x40
    mov r2, r4
    bl func_0200de64
    mov r0, r6
    mov r2, r4
    add r1, sp, #0
    bl func_0200de64
    ldr r0, [r8, #0x30]
    ldr r1, [r8, #0x5c]
    ldr r2, [r8, #0x18]
    ldr r3, [r8, #0x1c]
    ldr r4, [r8, #0x34]
    blx r4
    ldr r1, [r8, #0x5c]
    ldr r2, [r8, #0x1c]
    add r0, r7, #0x328
    bl func_0218ac60
    ldr r4, [r8, #0x68]
    mov r6, #0
    mvn r1, #0
    b _L218b2d4
_L218b2ac:
    sub r0, r6, #1
    add r0, r4, r0, lsl #4
    str r0, [r4, r6, lsl #4]
    ldr r3, [r8, #0x60]
    ldr r2, [r8, #0x20]
    add r0, r4, r6, lsl #4
    mla r2, r6, r2, r3
    str r2, [r0, #0xc]
    str r1, [r0, #4]
    add r6, r6, #1
_L218b2d4:
    ldr r0, [r8, #0x2c]
    cmp r6, r0
    blo _L218b2ac
    mul r1, r5, sb
    ldr r2, [r8, #0x68]
    mov r0, #0
    str r0, [r2]
    ldr r2, [r8, #0x2c]
    ldr r3, [r8, #0x68]
    sub r2, r2, #1
    add r3, r3, r2, lsl #4
    add r1, r1, #0xff
    add r2, r1, #0x500
    sub r1, r0, #0x600
    str r3, [r8, #0x4c]
    str r0, [r8, #0x44]
    str r0, [r8, #0x48]
    and r6, r2, r1
    ldr r5, [r8, #0x6c]
    mvn r3, #0
    b _L218b350
_L218b328:
    add r4, r0, #1
    mul r1, r0, sb
    mla r2, r4, sb, r5
    str r2, [r5, r1]
    add r2, r5, r1
    str r3, [r2, #4]
    ldr r1, [r8, #0x64]
    mla r1, r0, r6, r1
    mov r0, r4
    str r1, [r2, #0x10]
_L218b350:
    ldr r1, [r8, #0x28]
    cmp r0, r1
    blo _L218b328
    sub r0, r1, #1
    mul r1, r0, sb
    ldr r2, [r8, #0x6c]
    mov r0, #0
    str r2, [r8, #0x58]
    str r0, [r2, r1]
    str r0, [r8, #0x50]
    str r0, [r8, #0x54]
    add sp, sp, #0x80
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x218b390 arm9i_0218b390
asm void arm9i_0218b390(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x14
    str r2, [sp]
    mov r10, r0
    ldr r0, [sp]
    ldr r5, [r10]
    mov r4, r2
    add r0, r3, r0
    str r0, [sp, #0xc]
    ldr r0, [r10, #0x24]
    ldr r2, [r10, #4]
    sub r4, r4, r5
    mov sb, r1
    cmp r4, r2
    ldr r8, [r10, #0x20]
    str r0, [sp, #0x10]
    blo _L218b3f4
    ldr r1, [r10, #8]
    ldr r0, [r10, #0xc]
    sub r1, r5, r1
    add r4, r4, r1
    cmp r4, r0
    addlo r4, r4, r2
    blo _L218b3f4
    bl func_02019dd4
_L218b3f4:
    ldr r1, [r10, #0x20]
    mov r0, r4
    bl func_0200db54
    mov r11, r0
    ldr r1, [sp]
    ldr r0, [sp, #0xc]
    cmp r1, r0
    addhs sp, sp, #0x14
    ldmhsfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r0, [sp, #0x10]
    mov r1, #0x14
    mul r1, r0, r1
    str r1, [sp, #4]
_L218b428:
    ldr r2, [sp]
    ldr r4, [sp, #0xc]
    mov r3, r2
    ldr r0, [r10, #0x30]
    ldr r5, [r10, #0x34]
    mov r1, sb
    sub r3, r4, r3
    blx r5
    mov r5, r0
    mov r0, r10
    mov r1, r11
    bl func_0218aec0
    ldr r4, [r10, #0x38]
    cmp r4, #0
    beq _L218b48c
    ldr r0, [sp]
    add r2, r0, r5
    ldr r0, [sp, #0xc]
    cmp r2, r0
    bhs _L218b48c
    ldr r1, [sp, #0xc]
    ldr r0, [r10, #0x30]
    sub r3, r1, r2
    mov r1, #0
    blx r4
_L218b48c:
    cmp r5, r8
    blo _L218b580
    mov r4, #0
_L218b498:
    mov r0, r10
    mov r1, r11
    bl func_0218aec0
    mov r6, r0
    ldr r1, [r6, #4]
    ldr r0, [sp, #0x10]
    mul r0, r1, r0
    sub r7, r11, r0
    b _L218b564
_L218b4bc:
    ldr r0, [r10, #0x58]
    cmp r6, r0
    beq _L218b530
    bl func_02019704
    str r0, [sp, #8]
    ldr r0, [r10, #0x50]
    cmp r0, #0
    beq _L218b4f0
_L218b4dc:
    mov r0, r4
    bl func_02017a5c
    ldr r0, [r10, #0x50]
    cmp r0, #0
    bne _L218b4dc
_L218b4f0:
    ldr r0, [r10, #0x54]
    cmp r6, r0
    ldreq r0, [r6]
    streq r0, [r10, #0x54]
    ldr r0, [sp, #8]
    bl func_02019718
    ldr r3, [r10, #0x5c]
    ldr r2, [r6, #4]
    mov r0, #0x14
    mla r0, r2, r0, r3
    ldr r1, [r6, #0xc]
    ldr r2, [sp, #4]
    bl func_0218ac60
    ldr r0, [r10, #0x58]
    str r0, [r6]
    str r6, [r10, #0x58]
_L218b530:
    ldr r2, [r6, #0xc]
    mov r0, #0x14
    mla r0, r7, r0, r2
    mov r1, sb
    mov r2, r8
    bl func_0218ac60
    ldr r0, [sp]
    sub r5, r5, r8
    add r0, r0, r8
    str r0, [sp]
    add sb, sb, r8
    add r7, r7, #1
    add r11, r11, #1
_L218b564:
    ldr r0, [sp, #0x10]
    cmp r7, r0
    bhs _L218b578
    cmp r5, r8
    bhs _L218b4bc
_L218b578:
    cmp r5, r8
    bhs _L218b498
_L218b580:
    ldr r1, [sp]
    ldr r0, [sp, #0xc]
    cmp r1, r0
    blo _L218b428
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x218b598 arm9i_0218b598
asm void arm9i_0218b598(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    movs r8, r3
    mov r10, r0
    mov sb, r2
    str r1, [sp]
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L218b5b0:
    mov r0, r10
    mov r1, sb
    bl func_0218afd8
    cmp r0, #0
    beq _L218b60c
    ldr r2, [r10, #0x20]
    sub r1, r2, #1
    mvn r1, r1
    and r1, sb, r1
    sub r3, sb, r1
    sub r4, r2, r3
    cmp r8, r4
    movls r4, r8
    ldr r1, [sp]
    mov r2, r4
    add r0, r0, r3
    bl Mem_Copy1
    ldr r0, [sp]
    sub r8, r8, r4
    add r0, r0, r4
    str r0, [sp]
    add sb, sb, r4
    b _L218b75c
_L218b60c:
    ldr r0, [r10, #0x20]
    add r5, sb, r8
    sub r0, r0, #1
    mvn r0, r0
    and r4, sb, r0
    b _L218b640
_L218b624:
    ldr r0, [r10, #0x20]
    add r4, r4, r0
    cmp r4, r5
    bhs _L218b658
    mov r0, r10
    mov r1, r4
    bl func_0218afd8
_L218b640:
    ldr r0, [r10, #0x4c]
    cmp r0, #0
    beq _L218b658
    ldr r0, [r10, #0x58]
    cmp r0, #0
    bne _L218b624
_L218b658:
    mov r4, #0
    mov r11, #0x14
_L218b660:
    bl func_02019704
    mov r5, r0
    mov r7, #0
    b _L218b678
_L218b670:
    mov r0, r4
    bl func_02017a5c
_L218b678:
    ldr r0, [r10, #0x44]
    cmp r0, #0
    beq _L218b690
    ldr r0, [r10, #0x48]
    cmp r0, #0
    beq _L218b670
_L218b690:
    ldr r0, [r10, #0x50]
    cmp r0, #0
    beq _L218b6a8
    ldr r0, [r10, #0x54]
    cmp r0, #0
    beq _L218b670
_L218b6a8:
    ldr r6, [r10, #0x54]
    cmp r6, #0
    ldrne r0, [r6]
    strne r0, [r10, #0x54]
    bne _L218b6cc
    ldr r7, [r10, #0x48]
    cmp r7, #0
    ldrne r0, [r7]
    strne r0, [r10, #0x48]
_L218b6cc:
    mov r0, r5
    bl func_02019718
    cmp r6, #0
    beq _L218b70c
    ldr r0, [r10, #0x24]
    ldr r3, [r10, #0x5c]
    mul r2, r0, r11
    ldr r1, [r6, #4]
    mov r0, #0x14
    mla r0, r1, r0, r3
    ldr r1, [r6, #0xc]
    bl func_0218ac60
    ldr r0, [r10, #0x58]
    str r0, [r6]
    str r6, [r10, #0x58]
    b _L218b660
_L218b70c:
    cmp r7, #0
    beq _L218b75c
    ldr r1, [r7, #4]
    mov r0, r10
    bl func_0218aec0
    ldr r3, [r0, #4]
    ldr r2, [r10, #0x24]
    ldr r5, [r7, #4]
    mul r2, r3, r2
    sub r3, r5, r2
    ldr r0, [r0, #0xc]
    mov r2, #0x14
    mla r0, r3, r2, r0
    ldr r1, [r7, #0xc]
    ldr r2, [r10, #0x20]
    bl func_0218ac60
    ldr r0, [r10, #0x4c]
    str r0, [r7]
    str r7, [r10, #0x4c]
    b _L218b660
_L218b75c:
    cmp r8, #0
    bne _L218b5b0
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x218b768 arm9i_0218b768
asm void arm9i_0218b768(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    ldr r4, =OSi_ThreadInfo
    mov r8, r0
    ldr ip, [r4, #4]
    mov r4, #0
    ldr r0, [r8, #0x20]
    mov r5, r3
    mov r7, r1
    mov r6, r2
    str ip, [r8, #0x3c]
    str r4, [r8, #0x40]
    cmp r5, r0, lsl #4
    blo _L218b810
    bl func_020197d8
    cmp r0, #1
    beq _L218b810
    ldr r0, [r8, #0x20]
    sub r1, r0, #1
    sub r0, r0, r6
    ands r4, r1, r0
    mvn r1, r1
    sub r0, r5, r4
    and sb, r1, r0
    beq _L218b7e8
    mov r0, r8
    mov r1, r7
    mov r2, r6
    mov r3, r4
    bl func_0218b598
    add r6, r6, r4
    sub r5, r5, r4
    add r7, r7, r4
_L218b7e8:
    cmp sb, #0
    beq _L218b810
    mov r0, r8
    mov r1, r7
    mov r2, r6
    mov r3, sb
    bl func_0218b390
    add r6, r6, sb
    sub r5, r5, sb
    add r7, r7, sb
_L218b810:
    mov r0, r8
    mov r1, r7
    mov r2, r6
    mov r3, r5
    bl func_0218b598
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}
