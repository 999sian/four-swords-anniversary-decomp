
extern "C" void func_0218a4a4(...);

extern "C" void func_02189c68(...);

extern "C" void func_02189da8(...);

extern "C" void func_02189eb0(...);

extern "C" void func_02189f40(...);

extern "C" void func_02189fd4(...);

extern "C" void func_0218a154(...);

extern "C" void func_02189628(...);
extern "C" void func_0218a25c(...);

extern "C" void func_02189638(...);
extern "C" void func_0218a32c(...);

extern "C" void func_02016ecc(...);
extern "C" void func_02189648(...);
extern "C" void func_0218a38c(...);
extern "C" void func_0218982c(...);
extern "C" void func_0218a538(...);

extern "C" void func_0218902c(...);
extern "C" void func_02189528(...);
extern "C" void func_02019704(...);
extern "C" void func_0218950c(...);
extern "C" void func_02189a3c(...);
extern "C" void func_0218a3ec(...);
extern "C" void func_02189840(...);
extern "C" void func_021896ac(...);
extern "C" void func_0218a0c0(...);

extern "C" void func_02019718(...);
extern "C" void func_02189548(...);
extern "C" void func_021890d0(...);
extern "C" void func_021891ec(...);
extern "C" void func_021894ac(...);
extern "C" void func_0218945c(...);
extern "C" void func_021897bc(...);
extern "C" void func_021897dc(...);
extern "C" void func_02189804(...);
extern "C" void func_0201a16c(...);
extern "C" void func_0218a458(...);
extern "C" void func_02189854(...);
extern "C" void func_02189744(...);
extern "C" void func_0218a558(...);
// w5_x2: asm transcriptions of arm9i internal functions

// rom: 0x218902c arm9i_0218902c
#define EXTERN_C_DECL extern "C"

asm void arm9i_0218902c(void)
{
    cmp r0, #0xa
    addls pc, pc, r0, lsl #2
    b _L21890b4
    b _L2189064
    b _L218906c
    b _L2189074
    b _L2189084
    b _L218908c
    b _L218909c
    b _L21890a4
    b _L21890ac
    b _L2189074
    b _L218907c
    b _L2189094
_L2189064:
    mov r0, #0x6000
    bx lr
_L218906c:
    mov r0, #0
    bx lr
_L2189074:
    mov r0, #0x800
    bx lr
_L218907c:
    ldr r0, =0x40000800
    bx lr
_L2189084:
    mov r0, #0x4000
    bx lr
_L218908c:
    mov r0, #0x4800
    bx lr
_L2189094:
    ldr r0, =0x60005000
    bx lr
_L218909c:
    ldr r0, =0x20001000
    bx lr
_L21890a4:
    ldr r0, =0x60001000
    bx lr
_L21890ac:
    ldr r0, =0x20000800
    bx lr
_L21890b4:
    mov r0, #0
    bx lr
}

// rom: 0x21890d0 arm9i_021890d0
asm void arm9i_021890d0(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, lr}
    ldr r4, [sp, #0x24]
    ldr r6, [sp, #0x28]
    mov sb, r0
    mov r8, r1
    mov r5, r2
    mov r7, r3
    cmp r4, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
    bl func_02019704
    mov r4, r0
    mov r0, r8
    bl func_0218950c
    cmp sb, #0
    movne r0, #0x1c
    mulne r0, r8, r0
    addne r0, r0, #0x4000000
    addne r0, r0, #0x4000
    strne r5, [r0, #0x104]
    mov r0, #0x1c
    mul r5, r8, r0
    add r0, r5, #0x4000000
    add r0, r0, #0x4000
    str r7, [r0, #0x108]
    ldr r2, [r6]
    ldr r1, [r6, #4]
    cmp sb, #0
    orr r1, r2, r1
    str r1, [r0, #0x114]
    ldreq r1, [sp, #0x20]
    streq r1, [r0, #0x118]
    ldr r0, [sp, #0x2c]
    mvn r1, #0
    cmp r0, r1
    bne _L2189174
    ldr r1, [sp, #0x24]
    add r0, r5, #0x4000000
    mov r1, r1, lsr #2
    add r0, r0, #0x4000
    str r1, [r0, #0x110]
    b _L21891a0
_L2189174:
    ldr r2, [sp, #0x24]
    add r0, r5, #0x4000000
    mov r2, r2, lsr #2
    add r0, r0, #0x4000
    str r2, [r0, #0x10c]
    ldr r0, [r6, #0xc]
    cmp r0, r1
    movne r2, r0
    add r0, r5, #0x4000000
    add r0, r0, #0x4000
    str r2, [r0, #0x110]
_L21891a0:
    ldr r0, [sp, #0x30]
    ldr r2, [r6, #8]
    and r1, r0, #0x80000000
    mov r0, sb
    orr r6, r2, r1
    bl func_0218902c
    ldr r2, [sp, #0x2c]
    orr r6, r6, r0
    cmn r2, #1
    moveq r2, #0x10000000
    add r1, r5, #0x4000000
    mov r0, r8
    orr r2, r6, r2
    add r1, r1, #0x4000
    str r2, [r1, #0x11c]
    bl func_0218950c
    mov r0, r4
    bl func_02019718
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, pc}
}

// rom: 0x21891ec arm9i_021891ec
asm void arm9i_021891ec(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    ldr r6, [sp, #0x24]
    mov r5, r0
    mov r4, r1
    mov r7, r2
    mov r10, r3
    cmp r6, #0
    ldr sb, [sp, #0x28]
    ldr r8, [sp, #0x30]
    bne _L2189228
    cmp sb, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
    ldr r0, [sp, #0x2c]
    blx sb
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L2189228:
    bl func_02019704
    mov r6, r0
    mov r0, r4
    bl func_0218950c
    cmp sb, #0
    beq _L2189250
    ldr r2, [sp, #0x2c]
    mov r0, r4
    mov r1, sb
    bl func_02016ecc
_L2189250:
    cmp r5, #0
    movne r0, #0x1c
    mulne r0, r4, r0
    addne r0, r0, #0x4000000
    addne r0, r0, #0x4000
    strne r7, [r0, #0x104]
    mov r0, #0x1c
    mul r7, r4, r0
    add r0, r7, #0x4000000
    add r0, r0, #0x4000
    str r10, [r0, #0x108]
    ldr r2, [r8]
    ldr r1, [r8, #4]
    cmp r5, #0
    orr r1, r2, r1
    str r1, [r0, #0x114]
    ldreq r1, [sp, #0x20]
    streq r1, [r0, #0x118]
    ldr r0, [sp, #0x34]
    mvn r1, #0
    cmp r0, r1
    bne _L21892c0
    ldr r1, [sp, #0x24]
    add r0, r7, #0x4000000
    mov r1, r1, lsr #2
    add r0, r0, #0x4000
    str r1, [r0, #0x110]
    b _L21892ec
_L21892c0:
    ldr r2, [sp, #0x24]
    add r0, r7, #0x4000000
    mov r2, r2, lsr #2
    add r0, r0, #0x4000
    str r2, [r0, #0x10c]
    ldr r0, [r8, #0xc]
    cmp r0, r1
    movne r2, r0
    add r0, r7, #0x4000000
    add r0, r0, #0x4000
    str r2, [r0, #0x110]
_L21892ec:
    ldr r0, [sp, #0x38]
    ldr r2, [r8, #8]
    and r1, r0, #0x80000000
    mov r0, r5
    orr r4, r2, r1
    bl func_0218902c
    ldr r1, [sp, #0x34]
    orr r4, r4, r0
    cmn r1, #1
    moveq r1, #0x10000000
    orr r4, r4, r1
    add r0, r7, #0x4000000
    cmp sb, #0
    add r1, r0, #0x4000
    orrne r4, r4, #0x40000000
    mov r0, r6
    str r4, [r1, #0x11c]
    bl func_02019718
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x2189338 arm9i_02189338
asm void arm9i_02189338(void)
{
    stmfd sp!, {r3, lr}
    mov r0, #0x80000000
    mov r1, #0x60000
    bl func_02189528
    bl func_02189548
    ldmia sp!, {r3, pc}
}

// rom: 0x2189350 arm9i_02189350
asm void arm9i_02189350(void)
{
    stmfd sp!, {r3, r4, lr}
    sub sp, sp, #0x14
    ldr ip, =0x21bfa60
    mov r4, r0
    mov lr, r1
    stmia sp, {r2, r3}
    add r1, ip, r4, lsl #4
    mov r0, #0
    str r1, [sp, #8]
    mvn ip, #0
    str ip, [sp, #0xc]
    mov ip, #0x80000000
    mov r1, r4
    mov r2, r0
    mov r3, lr
    str ip, [sp, #0x10]
    bl func_021890d0
    add sp, sp, #0x14
    ldmia sp!, {r3, r4, pc}
}

// rom: 0x21893a0 arm9i_021893a0
asm void arm9i_021893a0(void)
{
    stmfd sp!, {r4, r5, lr}
    sub sp, sp, #0x14
    mov lr, #0
    str lr, [sp]
    ldr ip, =0x21bfa60
    mov r5, r1
    add r1, ip, r0, lsl #4
    str r3, [sp, #4]
    mov r4, r2
    str r1, [sp, #8]
    sub ip, lr, #1
    mov r1, r0
    str ip, [sp, #0xc]
    mov ip, #0x80000000
    mov r2, r5
    mov r3, r4
    mov r0, #1
    str ip, [sp, #0x10]
    bl func_021890d0
    add sp, sp, #0x14
    ldmia sp!, {r4, r5, pc}
}

// rom: 0x21893f8 arm9i_021893f8
asm void arm9i_021893f8(void)
{
    stmfd sp!, {r4, r5, lr}
    sub sp, sp, #0x1c
    mov r4, #0
    str r4, [sp]
    str r3, [sp, #4]
    ldr lr, [sp, #0x28]
    mov r5, r1
    ldr ip, =0x21bfa60
    mov r3, r2
    ldr r1, [sp, #0x2c]
    str lr, [sp, #8]
    str r1, [sp, #0xc]
    add r1, ip, r0, lsl #4
    str r1, [sp, #0x10]
    sub ip, r4, #1
    mov r1, r0
    str ip, [sp, #0x14]
    mov ip, #0x80000000
    mov r2, r5
    mov r0, #1
    str ip, [sp, #0x18]
    bl func_021891ec
    add sp, sp, #0x1c
    ldmia sp!, {r4, r5, pc}
}

// rom: 0x218945c arm9i_0218945c
asm void arm9i_0218945c(void)
{
    mov r1, #0x1c
    mul r1, r0, r1
    add r0, r1, #0x4000000
    add r0, r0, #0x4000
    ldr r0, [r0, #0x11c]
    and r0, r0, #0x80000000
    mov r0, r0, lsr #0x1f
    bx lr
}

// rom: 0x218947c arm9i_0218947c
asm void arm9i_0218947c(void)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    bl func_02019704
    mov r1, #0x1c
    mul r3, r4, r1
    ldr r1, =0x400411c
_L2189494:
    ldr r2, [r3, r1]
    tst r2, #0x80000000
    bne _L2189494
    bl func_02019718
    ldmia sp!, {r4, pc}
}

// rom: 0x21894ac arm9i_021894ac
asm void arm9i_021894ac(void)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    bl func_02019704
    mov r1, #0x1c
    mul r1, r4, r1
    add r1, r1, #0x4000000
    add r1, r1, #0x4000
    ldr r2, [r1, #0x11c]
    bic r2, r2, #0x80000000
    str r2, [r1, #0x11c]
    ldr r2, [r1, #0x11c]
    ldr r1, [r1, #0x11c]
    bl func_02019718
    ldmia sp!, {r4, pc}
}

// rom: 0x21894e4 arm9i_021894e4
asm void arm9i_021894e4(void)
{
    stmfd sp!, {r3, lr}
    mov r0, #0
    bl func_021894ac
    mov r0, #1
    bl func_021894ac
    mov r0, #2
    bl func_021894ac
    mov r0, #3
    bl func_021894ac
    ldmia sp!, {r3, pc}
}

// rom: 0x218950c arm9i_0218950c
asm void arm9i_0218950c(void)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
_L2189514:
    mov r0, r4
    bl func_0218945c
    cmp r0, #1
    beq _L2189514
    ldmia sp!, {r4, pc}
}

// rom: 0x2189528 arm9i_02189528
asm void arm9i_02189528(void)
{
    cmp r0, #0x80000000
    ldr r0, =0x4004100
    orreq r1, r1, #0x80000000
    streq r1, [r0]
    movne r1, #0
    strne r1, [r0]
    bx lr
}

// rom: 0x2189548 arm9i_02189548
asm void arm9i_02189548(void)
{
    stmfd sp!, {r3, lr}
    mov lr, #0
    ldr ip, =0x21bfa60
    mov r3, #1
    mov r2, lr
    mov r1, #0x40000
    mvn r0, #0
_L2189564:
    str r3, [ip]
    str r2, [ip, #4]
    str r1, [ip, #8]
    add lr, lr, #1
    str r0, [ip, #0xc]
    cmp lr, #3
    add ip, ip, #0x10
    ble _L2189564
    ldmia sp!, {r3, pc}
}

// rom: 0x218958c arm9i_0218958c
asm void arm9i_0218958c(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r7, r0
    mov r6, r1
    mov r5, r2
    bl func_02019704
    mov r4, r0
    mov r0, r7
    bl func_0218950c
    mov r0, #0x1c
    mul r0, r7, r0
    add r0, r0, #0x4000000
    add r1, r0, #0x4000
    str r6, [r1, #0x104]
    ldr r0, [pc, #0x2c]
    str r5, [r1, #0x108]
    mov r2, #1
    str r2, [r1, #0x10c]
    str r2, [r1, #0x110]
    add r0, r0, r7, lsl #4
    ldr r2, [r0, #8]
    mov r0, r4
    orr r2, r2, #0x4000
    orr r2, r2, #0xa4000000
    str r2, [r1, #0x11c]
    bl func_02019718
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
    dcd 0x21bfa60
}

// rom: 0x2189628 arm9i_02189628
asm void arm9i_02189628(void)
{
    add r0, r0, #0x4000000
    add r0, r0, #0x4000
    ldrb r0, [r0, #0x40]
    bx lr
}

// rom: 0x2189638 arm9i_02189638
asm void arm9i_02189638(void)
{
    add r0, r0, #0x4000000
    add r0, r0, #0x4000
    ldrb r0, [r0, #0x44]
    bx lr
}

// rom: 0x2189648 arm9i_02189648
asm void arm9i_02189648(void)
{
    add r0, r0, #0x4000000
    add r0, r0, #0x4000
    ldrb r0, [r0, #0x4c]
    bx lr
}

// rom: 0x21896ac arm9i_021896ac
asm void arm9i_021896ac(void)
{
    stmfd sp!, {r3, lr}
    ldr r3, [pc, #0x10]
    ldr r3, [r3, r0, lsl #2]
    mov r0, r1
    mov r1, r2
    blx r3
    ldmia sp!, {r3, pc}
    dcd 0x218961c
}

// rom: 0x2189744 arm9i_02189744
asm void arm9i_02189744(void)
{
    stmfd sp!, {r3, lr}
    ldr r3, [pc, #0x10]
    ldr r3, [r3, r0, lsl #2]
    mov r0, r1
    mov r1, r2
    blx r3
    ldmia sp!, {r3, pc}
    dcd 0x2189610
}

// rom: 0x21897a0 arm9i_021897a0
asm void arm9i_021897a0(void)
{
    stmfd sp!, {r3, lr}
    ldr r2, =0x2189604
    ldr r2, [r2, r0, lsl #2]
    mov r0, r1
    blx r2
    ldmia sp!, {r3, pc}
}

// rom: 0x21897bc arm9i_021897bc
asm void arm9i_021897bc(void)
{
    ldr r0, =0x4004054
    ldr r0, [r0]
    and r0, r0, #0xff0
    mov r0, r0, lsr #4
    mov r0, r0, lsl #0x10
    add r0, r0, #0x3000000
    bx lr
}

// rom: 0x21897dc arm9i_021897dc
asm void arm9i_021897dc(void)
{
    ldr r1, =0x4004058
    ldr r0, =0xff8
    ldr r1, [r1]
    and r0, r1, r0
    mov r0, r0, lsr #3
    mov r0, r0, lsl #0xf
    add r0, r0, #0x3000000
    bx lr
}

// rom: 0x2189804 arm9i_02189804
asm void arm9i_02189804(void)
{
    ldr r1, =0x400405c
    ldr r0, =0xff8
    ldr r1, [r1]
    and r0, r1, r0
    mov r0, r0, lsr #3
    mov r0, r0, lsl #0xf
    add r0, r0, #0x3000000
    bx lr
}

// rom: 0x218982c arm9i_0218982c
asm void arm9i_0218982c(void)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    bl func_021897bc
    add r0, r0, r4, lsl #16
    ldmia sp!, {r4, pc}
}

// rom: 0x2189840 arm9i_02189840
asm void arm9i_02189840(void)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    bl func_021897dc
    add r0, r0, r4, lsl #15
    ldmia sp!, {r4, pc}
}

// rom: 0x2189854 arm9i_02189854
asm void arm9i_02189854(void)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    bl func_02189804
    add r0, r0, r4, lsl #15
    ldmia sp!, {r4, pc}
}

// rom: 0x2189868 arm9i_02189868
asm void arm9i_02189868(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    ldr r0, =0x21bfaa0
    ldr r1, [r0]
    cmp r1, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    mov r1, #1
    ldr r4, =0x21bfab0
    str r1, [r0]
    mov r5, #0
_L218988c:
    mov r0, r5
    bl func_02189628
    ands r0, r0, #1
    beq _L21898a8
    cmp r0, #1
    beq _L21898c8
    b _L21898ec
_L21898a8:
    mov r1, r5, lsl #1
    ldrh r0, [r4, r1]
    bic r0, r0, #0x300
    strh r0, [r4, r1]
    ldrh r0, [r4, r1]
    bic r0, r0, #3
    strh r0, [r4, r1]
    b _L21898ec
_L21898c8:
    mov r1, r5, lsl #1
    ldrh r0, [r4, r1]
    bic r0, r0, #0x300
    orr r0, r0, #0x100
    strh r0, [r4, r1]
    ldrh r0, [r4, r1]
    bic r0, r0, #3
    orr r0, r0, #1
    strh r0, [r4, r1]
_L21898ec:
    add r5, r5, #1
    cmp r5, #4
    blt _L218988c
    ldr r4, =0x21bfab0
    mov r5, #0
_L2189900:
    mov r0, r5
    bl func_02189638
    ands r0, r0, #3
    beq _L218991c
    cmp r0, #1
    beq _L2189938
    b _L218995c
_L218991c:
    add r1, r4, r5, lsl #1
    ldrh r0, [r1, #0x10]
    bic r0, r0, #0x300
    strh r0, [r1, #0x10]
    ldrh r0, [r1, #0x10]
    bic r0, r0, #3
_L2189934:
    b _L218997c
_L2189938:
    add r1, r4, r5, lsl #1
    ldrh r0, [r1, #0x10]
    bic r0, r0, #0x300
    orr r0, r0, #0x100
    strh r0, [r1, #0x10]
    ldrh r0, [r1, #0x10]
    bic r0, r0, #3
    orr r0, r0, #1
    b _L2189934
_L218995c:
    add r1, r4, r5, lsl #1
    ldrh r0, [r1, #0x10]
    bic r0, r0, #0x300
    orr r0, r0, #0x200
    strh r0, [r1, #0x10]
    ldrh r0, [r1, #0x10]
    bic r0, r0, #3
    orr r0, r0, #2
_L218997c:
    strh r0, [r1, #0x10]
    add r5, r5, #1
    cmp r5, #8
    blt _L2189900
    ldr r4, =0x21bfab0
    mov r5, #0
_L2189994:
    mov r0, r5
    bl func_02189648
    ands r0, r0, #3
    beq _L21899b0
    cmp r0, #1
    beq _L21899cc
    b _L21899f0
_L21899b0:
    add r1, r4, r5, lsl #1
    ldrh r0, [r1, #0x20]
    bic r0, r0, #0x300
    strh r0, [r1, #0x20]
    ldrh r0, [r1, #0x20]
    bic r0, r0, #3
_L21899c8:
    b _L2189a10
_L21899cc:
    add r1, r4, r5, lsl #1
    ldrh r0, [r1, #0x20]
    bic r0, r0, #0x300
    orr r0, r0, #0x100
    strh r0, [r1, #0x20]
    ldrh r0, [r1, #0x20]
    bic r0, r0, #3
    orr r0, r0, #1
    b _L21899c8
_L21899f0:
    add r1, r4, r5, lsl #1
    ldrh r0, [r1, #0x20]
    bic r0, r0, #0x300
    orr r0, r0, #0x200
    strh r0, [r1, #0x20]
    ldrh r0, [r1, #0x20]
    bic r0, r0, #3
    orr r0, r0, #2
_L2189a10:
    strh r0, [r1, #0x20]
    add r5, r5, #1
    cmp r5, #8
    blt _L2189994
    ldr r1, =func_02189a3c
    mov r0, #0x12
    bl func_0201a16c
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x2189a3c arm9i_02189a3c
asm void arm9i_02189a3c(void)
{
    stmfd sp!, {r3, r4, lr}
    sub sp, sp, #0x14
    cmp r2, #0
    bne _L2189c20
    add ip, sp, #0xc
    mov r0, r1
    add r1, sp, #0x10
    add r2, sp, #8
    add r3, sp, #4
    str ip, [sp]
    mov r4, #0
    bl func_0218a4a4
    ldr r0, [sp, #0x10]
    cmp r0, #0xe
    addls pc, pc, r0, lsl #2
    b _L2189c0c
    b _L2189c0c
    b _L2189ab8
    b _L2189ad8
    b _L2189af8
    b _L2189b08
    b _L2189b28
    b _L2189b44
    b _L2189b70
    b _L2189b88
    b _L2189ba8
    b _L2189bb8
    b _L2189bd8
    b _L2189c0c
    b _L2189c0c
    b _L2189bfc
_L2189ab8:
    ldr r1, [sp, #0xc]
    ldr r0, [sp, #8]
    mov r1, r1, lsr #8
    ldr r2, [sp, #4]
    and r1, r1, #0xff
    bl func_02189c68
_L2189ad0:
    mov r4, r0
    b _L2189c0c
_L2189ad8:
    ldr r2, [sp, #0xc]
    ldr r0, [sp, #8]
    mov r1, r2, lsr #8
    ldr r3, [sp, #4]
    and r1, r1, #0xff
    and r2, r2, #0xff
    bl func_02189da8
    b _L2189ad0
_L2189af8:
    ldr r0, [sp, #8]
    ldr r1, [sp, #4]
    bl func_02189eb0
    b _L2189ad0
_L2189b08:
    ldr r2, [sp, #0xc]
    ldr r0, [sp, #8]
    mov r1, r2, lsr #8
    ldr r3, [sp, #4]
    and r1, r1, #0xff
    and r2, r2, #0xff
    bl func_02189f40
    b _L2189ad0
_L2189b28:
    ldr r1, [sp, #0xc]
    ldr r0, [sp, #8]
    mov r2, r1, lsr #0xc
    ldr r1, [sp, #4]
    and r2, r2, #3
    bl func_02189fd4
    b _L2189ad0
_L2189b44:
    ldr r2, [sp, #0xc]
    mov r0, r2, lsr #0xc
    and r0, r0, #3
    str r0, [sp]
    mov r1, r2, lsr #8
    ldr r0, [sp, #8]
    ldr r3, [sp, #4]
    and r1, r1, #0xf
    and r2, r2, #0xff
    bl func_0218a0c0
    b _L2189ad0
_L2189b70:
    ldr r1, [sp, #0xc]
    ldr r0, [sp, #8]
    ldr r2, [sp, #4]
    and r1, r1, #0xff
    bl func_0218a154
    b _L2189ad0
_L2189b88:
    ldr r2, [sp, #0xc]
    ldr r0, [sp, #8]
    mov r1, r2, lsr #8
    ldr r3, [sp, #4]
    and r1, r1, #0xff
    and r2, r2, #0xff
    bl func_0218a25c
    b _L2189ad0
_L2189ba8:
    ldr r0, [sp, #8]
    ldr r1, [sp, #4]
    bl func_0218a32c
    b _L2189ad0
_L2189bb8:
    ldr r2, [sp, #0xc]
    ldr r0, [sp, #8]
    mov r1, r2, lsr #8
    ldr r3, [sp, #4]
    and r1, r1, #0xff
    and r2, r2, #0xff
    bl func_0218a38c
    b _L2189ad0
_L2189bd8:
    ldr r0, [sp, #0xc]
    ldr r3, [sp, #8]
    ldr r2, =0x21bfab0
    mov r1, r0, lsl #1
    add r0, r2, r3, lsl #4
    ldrh r0, [r1, r0]
    and r0, r0, #0x300
    mov r4, r0, asr #8
    b _L2189c0c
_L2189bfc:
    ldr r0, [sp, #8]
    ldr r1, [sp, #4]
    bl func_0218a3ec
    and r4, r0, #0xff
_L2189c0c:
    mov r1, r4
    mov r0, #1
    bl func_0218a458
    add sp, sp, #0x14
    ldmia sp!, {r3, r4, pc}
_L2189c20:
    ldr r0, =0x21bfaa8
    ldr r0, [r0]
    cmp r0, #0
    strne r1, [r0]
    ldr r0, =0x21bfaa4
    ldr r1, [r0]
    cmp r1, #0
    movne r0, #1
    strne r0, [r1]
    ldr r0, =0x21bfaac
    mov r1, #0
    str r1, [r0]
    add sp, sp, #0x14
    ldmia sp!, {r3, r4, pc}
}

// rom: 0x2189c68 arm9i_02189c68
asm void arm9i_02189c68(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    mov r5, r1
    movs r6, r0
    mov r4, r2
    addeq r0, r5, r5, lsr #31
    moveq r5, r0, asr #1
    mov r2, #4
    cmp r6, #0
    movne r2, #8
    mov r0, #0
    cmp r2, #0
    mov r1, #0
    ble _L2189cfc
    ldr r7, =0x21bfab0
    mov r3, r1
    add r10, r7, r6, lsl #4
_L2189ca8:
    mov r7, r1, lsl #1
    ldrh r7, [r7, r10]
    and sb, r7, #0x300
    and r7, r7, #3
    cmp r7, #3
    mov r7, sb, asr #8
    bne _L2189cec
    cmp r7, r4
    beq _L2189cd4
    cmp r7, #3
    bne _L2189cec
_L2189cd4:
    cmp r0, #0
    add r0, r0, #1
    moveq r8, r1
    cmp r0, r5
    bge _L2189cfc
    b _L2189cf0
_L2189cec:
    mov r0, r3
_L2189cf0:
    add r1, r1, #1
    cmp r1, r2
    blt _L2189ca8
_L2189cfc:
    cmp r0, r5
    movlt r0, #0
    ldmltfd sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
    cmp r5, #0
    mov sb, #0
    ble _L2189d64
    ldr r0, =0x21bfab0
    mov r10, #1
    add r0, r0, r6, lsl #4
    add r7, r0, r8, lsl #1
_L2189d24:
    mov r3, sb, lsl #1
    ldrh r1, [r3, r7]
    mov r0, r6
    mov r2, r4
    bic r1, r1, #3
    orr ip, r4, r1
    add r1, r8, sb
    strh ip, [r3, r7]
    bl func_021896ac
    mov r0, r6
    mov r2, r10
    add r1, r8, sb
    bl func_02189744
    add sb, sb, #1
    cmp sb, r5
    blt _L2189d24
_L2189d64:
    cmp r6, #0
    bne _L2189d78
    mov r0, r8
    bl func_0218982c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L2189d78:
    cmp r6, #1
    bne _L2189d8c
    mov r0, r8
    bl func_02189840
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L2189d8c:
    cmp r6, #2
    movne r0, #0
    ldmnefd sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
    mov r0, r8
    bl func_02189854
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x2189da8 arm9i_02189da8
asm void arm9i_02189da8(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    movs sb, r0
    addeq r0, r2, r2, lsr #31
    mov r8, r1
    moveq r2, r0, asr #1
    add r5, r8, r2
    mov r7, r3
    mov r3, r8
    cmp r8, r5
    bge _L2189e14
    ldr r0, =0x21bfab0
    add r2, r0, sb, lsl #4
_L2189dd8:
    mov r0, r3, lsl #1
    ldrh r0, [r0, r2]
    and r1, r0, #0x300
    and r0, r0, #3
    cmp r0, #3
    mov r0, r1, asr #8
    bne _L2189e00
    cmp r0, r7
    cmpne r0, #3
    beq _L2189e08
_L2189e00:
    mov r0, #0
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L2189e08:
    add r3, r3, #1
    cmp r3, r5
    blt _L2189dd8
_L2189e14:
    mov r6, r8
    cmp r8, r5
    bge _L2189e6c
    ldr r0, =0x21bfab0
    mov r10, #1
    add r4, r0, sb, lsl #4
_L2189e2c:
    mov r3, r6, lsl #1
    ldrh r2, [r3, r4]
    mov r0, sb
    mov r1, r6
    bic r2, r2, #3
    orr ip, r7, r2
    mov r2, r7
    strh ip, [r3, r4]
    bl func_021896ac
    mov r0, sb
    mov r1, r6
    mov r2, r10
    bl func_02189744
    add r6, r6, #1
    cmp r6, r5
    blt _L2189e2c
_L2189e6c:
    cmp sb, #0
    bne _L2189e80
    mov r0, r8
    bl func_0218982c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L2189e80:
    cmp sb, #1
    bne _L2189e94
    mov r0, r8
    bl func_02189840
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L2189e94:
    cmp sb, #2
    movne r0, #0
    ldmnefd sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
    mov r0, r8
    bl func_02189854
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x2189eb0 arm9i_02189eb0
asm void arm9i_02189eb0(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    movs r10, r0
    moveq r8, #4
    movne r8, #8
    mov sb, r1
    mov r7, #0
    cmp r8, #0
    mov r6, #0
    ble _L2189f34
    ldr r0, =0x21bfab0
    mov r4, #1
    add r5, r0, r10, lsl #4
    mov r11, r6
_L2189ee4:
    mov r3, r6, lsl #1
    ldrh r1, [r3, r5]
    and r0, r1, #3
    cmp r0, sb
    bne _L2189f28
    bic r0, r1, #3
    orr ip, r0, #3
    mov r0, r10
    mov r1, r6
    mov r2, r4
    strh ip, [r3, r5]
    bl func_021896ac
    mov r0, r10
    mov r1, r6
    mov r2, r11
    bl func_02189744
    add r7, r7, #1
_L2189f28:
    add r6, r6, #1
    cmp r6, r8
    blt _L2189ee4
_L2189f34:
    mov r0, r7
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x2189f40 arm9i_02189f40
asm void arm9i_02189f40(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    movs r10, r0
    addeq r0, r2, r2, lsr #31
    mov sb, r1
    moveq r2, r0, asr #1
    add r7, sb, r2
    mov r8, r3
    cmp sb, r7
    mov r6, #0
    bge _L2189fc8
    ldr r0, =0x21bfab0
    mov r4, #1
    add r5, r0, r10, lsl #4
    mov r11, r6
_L2189f78:
    mov r3, sb, lsl #1
    ldrh r1, [r3, r5]
    and r0, r1, #3
    cmp r0, r8
    bne _L2189fbc
    bic r0, r1, #3
    orr ip, r0, #3
    mov r0, r10
    mov r1, sb
    mov r2, r4
    strh ip, [r3, r5]
    bl func_021896ac
    mov r0, r10
    mov r1, sb
    mov r2, r11
    bl func_02189744
    add r6, r6, #1
_L2189fbc:
    add sb, sb, #1
    cmp sb, r7
    blt _L2189f78
_L2189fc8:
    mov r0, r6
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x2189fd4 arm9i_02189fd4
asm void arm9i_02189fd4(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    movs r10, r0
    moveq r7, #4
    movne r7, #8
    mov sb, r1
    mov r8, r2
    mov r6, #0
    cmp r7, #0
    mov r5, #0
    ble _L218a058
    ldr r0, =0x21bfab0
    mov r11, #1
    add r4, r0, r10, lsl #4
_L218a008:
    mov r3, r5, lsl #1
    ldrh r1, [r3, r4]
    and r0, r1, #3
    cmp r0, sb
    bne _L218a04c
    bic r0, r1, #3
    orr ip, r8, r0
    mov r0, r10
    mov r1, r5
    mov r2, r8
    strh ip, [r3, r4]
    bl func_021896ac
    mov r0, r10
    mov r1, r5
    mov r2, r11
    bl func_02189744
    add r6, r6, #1
_L218a04c:
    add r5, r5, #1
    cmp r5, r7
    blt _L218a008
_L218a058:
    mov r0, r6
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x218a064 arm9i_0218a064
asm void arm9i_0218a064(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #8
    mov r8, r0
    add r0, sp, #4
    mov r7, r1
    mov r6, r2
    mov r4, r3
    bl func_0218a538
    ldr r1, [sp, #0x20]
    mov r5, r0
    str r1, [sp]
    mov r0, r8
    mov r1, r7
    mov r2, r6
    mov r3, r4
    bl func_0218a0c0
    mov r4, r0
    ldrh r0, [sp, #4]
    mov r1, r5
    bl func_0218a558
    mov r0, r4
    add sp, sp, #8
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x218a0c0 arm9i_0218a0c0
asm void arm9i_0218a0c0(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    movs r10, r0
    addeq r0, r2, r2, lsr #31
    mov sb, r1
    moveq r2, r0, asr #1
    add r6, sb, r2
    mov r8, r3
    ldr r7, [sp, #0x28]
    cmp sb, r6
    mov r5, #0
    bge _L218a148
    ldr r0, =0x21bfab0
    mov r11, #1
    add r4, r0, r10, lsl #4
_L218a0f8:
    mov r3, sb, lsl #1
    ldrh r1, [r3, r4]
    and r0, r1, #3
    cmp r0, r8
    bne _L218a13c
    bic r0, r1, #3
    orr ip, r7, r0
    mov r0, r10
    mov r1, sb
    mov r2, r7
    strh ip, [r3, r4]
    bl func_021896ac
    mov r0, r10
    mov r1, sb
    mov r2, r11
    bl func_02189744
    add r5, r5, #1
_L218a13c:
    add sb, sb, #1
    cmp sb, r6
    blt _L218a0f8
_L218a148:
    mov r0, r5
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x218a154 arm9i_0218a154
asm void arm9i_0218a154(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    cmp r0, #0
    addeq r1, r1, r1, lsr #31
    moveq r1, r1, asr #1
    mov r4, #4
    cmp r0, #0
    movne r4, #8
    mov r3, #0
    cmp r4, #0
    mov lr, #0
    ble _L218a1d4
    ldr r6, =0x21bfab0
    mov r5, lr
    add r8, r6, r0, lsl #4
_L218a18c:
    mov r6, lr, lsl #1
    ldrh r6, [r6, r8]
    and r7, r6, #0x300
    and r6, r6, #3
    cmp r6, #3
    mov r6, r7, asr #8
    cmpeq r6, #3
    bne _L218a1c4
    cmp r3, #0
    add r3, r3, #1
    moveq ip, lr
    cmp r3, r1
    bge _L218a1d4
    b _L218a1c8
_L218a1c4:
    mov r3, r5
_L218a1c8:
    add lr, lr, #1
    cmp lr, r4
    blt _L218a18c
_L218a1d4:
    cmp r3, r1
    movlt r0, #0
    ldmltfd sp!, {r4, r5, r6, r7, r8, pc}
    cmp r1, #0
    mov r5, #0
    ble _L218a218
    ldr r3, =0x21bfab0
    add r3, r3, r0, lsl #4
    add r4, r3, ip, lsl #1
_L218a1f8:
    mov lr, r5, lsl #1
    ldrh r3, [lr, r4]
    add r5, r5, #1
    cmp r5, r1
    bic r3, r3, #0x300
    orr r3, r3, r2, lsl #8
    strh r3, [lr, r4]
    blt _L218a1f8
_L218a218:
    cmp r0, #0
    bne _L218a22c
    mov r0, ip
    bl func_0218982c
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_L218a22c:
    cmp r0, #1
    bne _L218a240
    mov r0, ip
    bl func_02189840
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_L218a240:
    cmp r0, #2
    movne r0, #0
    ldmnefd sp!, {r4, r5, r6, r7, r8, pc}
    mov r0, ip
    bl func_02189854
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}
