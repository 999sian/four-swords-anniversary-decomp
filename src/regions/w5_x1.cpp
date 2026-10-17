
extern "C" void func_0200eccc(...);

extern "C" void func_0200e578(...);

extern "C" void func_02187780(...);

extern "C" void func_02188e9c(...);

extern "C" void data_021b2c08(...);

extern "C" void func_02188ea8(...);

extern "C" void data_021b2c18(...);

extern "C" void func_0201d6b8(...);

extern "C" void data_021b2c40(...);
extern "C" void func_02018c20(...);
extern "C" void func_02187a28(...);
extern "C" void func_021877c4(...);
extern "C" void func_0201849c(...);
extern "C" void func_0218a824(...);

extern "C" void data_021ba100(...);
extern "C" void func_020154b0(...);
extern "C" void func_02187a80(...);
extern "C" void func_0200e6c4(...);
extern "C" void func_02187d50(...);
extern "C" void data_021b2bd8(...);
extern "C" void func_0200ee64(...);

extern "C" void data_021b2c00(...);
extern "C" void data_021b2be0(...);
extern "C" void func_0200ea3c(...);
extern "C" void func_02187b78(...);
extern "C" void func_02018480(...);
extern "C" void func_0200e080(...);
extern "C" void DC_FlushRange(...);
extern "C" void func_0200e85c(...);
extern "C" void func_021878f8(...);
extern "C" void FS_InitFile(...);
extern "C" void func_0200e5f8(...);
extern "C" void STD_CopyLString(...);

extern "C" void data_021b4900(...);
extern "C" void func_021897a0(...);
extern "C" void func_02187af4(...);
extern "C" void func_021879d4(...);
extern "C" void func_0200eab4(...);
extern "C" void func_0200eb28(...);
extern "C" void func_0200eb9c(...);
extern "C" void func_0200ebf4(...);
extern "C" void func_0200ec60(...);
extern "C" void func_0200ed24(...);
extern "C" void func_0200e9c0(...);
extern "C" void func_0200ed94(...);
extern "C" void func_0200e680(...);
extern "C" void func_02015d0c(...);
extern "C" void func_0200e718(...);
extern "C" void func_0200e76c(...);
extern "C" void func_0200e7c0(...);
extern "C" void func_0200e42c(...);
extern "C" void func_0200e8a4(...);
extern "C" void func_0200e818(...);
extern "C" void func_0200edfc(...);
extern "C" void func_0200e8f0(...);
extern "C" void func_0200fd08(...);
extern "C" void func_02188eb4(...);
extern "C" void func_0200e934(...);
extern "C" void func_0200feb4(...);
extern "C" void func_02011010(...);

extern "C" void data_021b2bdc(...);
extern "C" void func_0218a064(...);
extern "C" void data_021b2c04(...);
extern "C" void func_02010fdc(...);
extern "C" void func_02187ca4(...);
extern "C" void func_0218898c(...);
extern "C" void func_0200fec4(...);
extern "C" void func_0201d96c(...);
extern "C" void func_02010ef8(...);
extern "C" void func_02010ffc(...);
extern "C" void func_020100b8(...);
// ARM9i (autoload 0x021870C0) functions, asm transcriptions of the ROM.

// rom: 0x2187780 arm9i_02187780
#define EXTERN_C_DECL extern "C"

asm void arm9i_02187780(void)
{
    stmfd sp!, {r3, lr}
    ldr lr, =data_021b2c40
    ldr r2, =data_021b2bd8
    ldr ip, =data_021ba100
    ldr r1, =data_021b2c00
    ldr r3, =data_021b4900
    ldr r0, =data_021b2bdc
    str lr, [r2]
    str ip, [r1]
    str r3, [r0]
    ldmia sp!, {r3, pc}
}

// rom: 0x21877c4 arm9i_021877c4
asm void arm9i_021877c4(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r6, r0
    mov r7, r1
    mov r4, #1
    bl func_02018c20
    add r7, r6, r7
    cmp r7, r0
    bls _L21877f4
    add r0, r0, #0x4000
    cmp r6, r0
    movlo r0, #0
    ldmlofd sp!, {r3, r4, r5, r6, r7, pc}
_L21877f4:
    cmp r6, #0x2000000
    blo _L2187808
    cmp r7, #0x3000000
    movls r0, #1
    ldmlsfd sp!, {r3, r4, r5, r6, r7, pc}
_L2187808:
    cmp r6, #0x6000000
    blo _L2187820
    bl func_020154b0
    cmp r7, r0
    movls r0, #1
    ldmlsfd sp!, {r3, r4, r5, r6, r7, pc}
_L2187820:
    cmp r6, #0x3000000
    blo _L21878ec
    cmp r6, #0x4000000
    bhi _L21878ec
    mov r1, #0x8000
    rsb r1, r1, #0
    add r0, r7, #0xff
    and r2, r6, r1
    add r0, r0, #0x7f00
    add r2, r2, #0x8000
    and r0, r0, r1
    cmp r2, r0
    bne _L21878ec
    sub r0, r6, #0x3700000
    mov r0, r0, lsr #0xf
    cmp r0, #8
    mov r6, r1, asr #0xf
    movlo r6, r0
    movlo r5, #2
    blo _L218787c
    cmp r0, #0x10
    sublo r6, r0, #8
    movlo r5, #1
_L218787c:
    cmp r6, #0
    blt _L21878ec
    ldr r0, =data_021b2be0
    mov r1, #0
    ldr r0, [r0]
    cmp r5, #1
    movne r1, #8
    mov r0, r0, asr r1
    tst r0, r4, lsl r6
    beq _L21878ec
    mov r0, r5
    mov r1, r6
    bl func_021897a0
    cmp r0, #1
    beq _L21878e4
    mov r0, r5
    mov r1, r6
    bl func_021897a0
    mov r3, r0
    mov r0, r5
    mov r1, r6
    mov r2, r4
    str r4, [sp]
    bl func_0218a064
    cmp r0, #0
    blt _L21878ec
_L21878e4:
    mov r0, #1
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
_L21878ec:
    mov r0, #0
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x21879d4 arm9i_021879d4
asm void arm9i_021879d4(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r2, r1, lsr #0x19
    and r2, r2, #0x7f
    add r2, r2, #0x3bc
    mov r4, r1, lsr #0x15
    mov lr, r1, lsr #0x10
    add r5, r2, #0x400
    mov ip, r1, lsr #0xb
    mov r3, r1, lsr #5
    mov r1, r1, lsl #0x1b
    and r4, r4, #0xf
    and lr, lr, #0x1f
    str r5, [r0]
    stmib r0, {r4, lr}
    and ip, ip, #0x1f
    and r2, r3, #0x3f
    mov r1, r1, lsr #0x1a
    str ip, [r0, #0xc]
    str r2, [r0, #0x10]
    str r1, [r0, #0x14]
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x2187a28 arm9i_02187a28
asm void arm9i_02187a28(void)
{
    stmfd sp!, {r4, lr}
    ldr r3, [r1, #0x14]
    ldr r2, [r1, #0x10]
    mov r3, r3, lsr #1
    ldr ip, [r1, #0xc]
    and r3, r3, #0x1f
    mov r2, r2, lsl #0x1a
    ldmib r1, {r4, lr}
    orr r2, r3, r2, lsr #21
    mov ip, ip, lsl #0x1b
    orr r2, r2, ip, lsr #16
    mov r3, lr, lsl #0x1b
    ldr ip, [r1]
    ldr r1, =0xfffff844
    orr r2, r2, r3, lsr #11
    mov r4, r4, lsl #0x1c
    add r3, ip, r1
    orr r1, r2, r4, lsr #7
    orr r1, r1, r3, lsl #25
    str r1, [r0]
    ldmia sp!, {r4, pc}
}

// rom: 0x2187a80 arm9i_02187a80
asm void arm9i_02187a80(void)
{
    ldr r2, [r0, #4]
    ldr r1, =0x4ec4ec4f
    umull r1, r3, r2, r1
    movs r3, r3, lsr #2
    movne r0, #0
    bxne lr
    ldr r2, [r0, #0xc]
    ldr r1, =0xaaaaaaab
    umull r1, r3, r2, r1
    movs r3, r3, lsr #4
    movne r0, #0
    bxne lr
    ldr r2, [r0, #0x10]
    ldr r1, =0x88888889
    umull r1, r3, r2, r1
    movs r3, r3, lsr #5
    movne r0, #0
    bxne lr
    ldr r1, [r0, #0x14]
    ldr r0, =0x4325c53f
    umull r0, r2, r1, r0
    movs r2, r2, lsr #4
    moveq r0, #1
    movne r0, #0
    bx lr
}

// rom: 0x2187af4 arm9i_02187af4
asm void arm9i_02187af4(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    ldrh r4, [r0]
    mov r2, #0
    mov r3, r2
    cmp r4, #0
    beq _L2187b70
    mov lr, #1
    mov r4, r2
_L2187b14:
    ldrh ip, [r1]
    mov r5, r4
    cmp ip, #0
    beq _L2187b54
    mov ip, r2, lsl #1
    ldrh r6, [r0, ip]
_L2187b2c:
    mov ip, r5, lsl #1
    ldrh ip, [r1, ip]
    cmp r6, ip
    moveq r3, lr
    beq _L2187b54
    add r5, r5, #1
    mov ip, r5, lsl #1
    ldrh ip, [r1, ip]
    cmp ip, #0
    bne _L2187b2c
_L2187b54:
    cmp r3, #0
    bne _L2187b70
    add r2, r2, #1
    mov ip, r2, lsl #1
    ldrh ip, [r0, ip]
    cmp ip, #0
    bne _L2187b14
_L2187b70:
    mov r0, r2
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x2187b78 arm9i_02187b78
asm void arm9i_02187b78(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    ldr r1, =0x218777c
    mov r10, r0
    ldr r8, [r1]
    mov r4, #1
    cmp r8, #0
    ldrneh r0, [r8]
    mov r6, #0
    cmpne r0, #0
    beq _L2187c94
    mov r7, r6
    mov sb, r6
    b _L2187bb0
_L2187bac:
    add sb, sb, #1
_L2187bb0:
    mov r0, sb, lsl #1
    ldrh r0, [r10, r0]
    cmp r0, #0
    beq _L2187bc8
    cmp r0, #0x3a
    bne _L2187bac
_L2187bc8:
    mov r0, sb, lsl #1
    ldrh r0, [r10, r0]
    cmp r0, #0x3a
    moveq r0, #1
    movne r0, #0
    add sb, sb, r0
    mov r0, sb, lsl #1
    ldrh r0, [r10, r0]
    cmp r0, #0x2f
    moveq r0, #1
    movne r0, #0
    add sb, sb, r0
    mov r0, sb, lsl #1
    ldrh r0, [r10, r0]
    cmp r0, #0x3c
    addeq sb, sb, #1
    mov r0, sb, lsl #1
    ldrh r0, [r10, r0]
    moveq r7, #1
    cmp r0, #0
    beq _L2187c7c
    mov r5, #0
_L2187c20:
    mov r1, r8
    add r0, r10, sb, lsl #1
    bl func_02187af4
    add sb, sb, r0
    mov r1, sb, lsl #1
    ldrh r0, [r10, r1]
    cmp r0, #0
    beq _L2187c6c
    cmp r7, #0
    beq _L2187c64
    cmp r0, #0x3e
    addeq r0, r10, r1
    ldreqh r0, [r0, #2]
    cmpeq r0, #0
    moveq r7, r5
    addeq sb, sb, #1
    beq _L2187c6c
_L2187c64:
    mov r6, #1
    b _L2187c7c
_L2187c6c:
    mov r0, sb, lsl #1
    ldrh r0, [r10, r0]
    cmp r0, #0
    bne _L2187c20
_L2187c7c:
    orrs r6, r6, r7
    beq _L2187c94
    ldr r0, =data_021b2c04
    ldr r1, [r0]
    cmp r1, #0
    streq r4, [r0]
_L2187c94:
    mov r0, r6
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x2187ca4 arm9i_02187ca4
asm void arm9i_02187ca4(void)
{
    cmp r0, #0
    moveq r0, #0
    bxeq lr
    cmp r0, #2
    moveq r0, #2
    bxeq lr
    cmp r0, #3
    moveq r0, #1
    bxeq lr
    cmp r0, #4
    moveq r0, #4
    bxeq lr
    cmp r0, #5
    moveq r0, #6
    bxeq lr
    cmp r0, #7
    moveq r0, #8
    bxeq lr
    cmp r0, #8
    moveq r0, #9
    bxeq lr
    cmp r0, #6
    moveq r0, #7
    bxeq lr
    cmp r0, #9
    moveq r0, #0xa
    bxeq lr
    cmp r0, #0xa
    moveq r0, #0xb
    bxeq lr
    cmp r0, #0xb
    moveq r0, #0xc
    bxeq lr
    cmp r0, #0xc
    moveq r0, #0xd
    bxeq lr
    cmp r0, #0xd
    moveq r0, #0xe
    bxeq lr
    cmp r0, #0xe
    moveq r0, #3
    movne r0, #5
    bx lr
}

// rom: 0x2187d80 arm9i_02187d80
asm void arm9i_02187d80(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x250
    ldr r0, [r0, #0x20]
    mov r1, r2
    mov r4, r3
    bl func_021878f8
    mov r5, r0
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    mov r0, r5
    bl func_02187b78
    cmp r0, #0
    movne r4, #6
    bne _L2187e30
    add r1, sp, #0x20
    mov r0, r5
    bl func_0200ea3c
    cmp r0, #0
    beq _L2187e24
    ldr r1, [sp, #0x24c]
    str r1, [r4]
    ldr r0, [sp, #0x24c]
    tst r0, #0x10
    orrne r0, r1, #0x100
    strne r0, [r4]
    ldr r1, [sp, #0x23c]
    add r0, r4, #0x34
    str r1, [r4, #0x4c]
    ldr r1, [sp, #0x240]
    bl func_021879d4
    ldr r1, [sp, #0x244]
    add r0, r4, #0x1c
    bl func_021879d4
    ldr r1, [sp, #0x248]
    add r0, r4, #4
    bl func_021879d4
    mvn r0, #0
    str r0, [r4, #0x50]
    mov r4, #0
    b _L2187e30
_L2187e24:
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2187e30:
    mov r0, r5
    bl func_02010fdc
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x250
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x2187e50 arm9i_02187e50
asm void arm9i_02187e50(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x250
    ldr r0, [r0, #0x20]
    mov r1, r2
    mov r4, r3
    bl func_021878f8
    mov r5, r0
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    add r0, sp, #0x240
    add r1, r4, #0x34
    bl func_02187a28
    add r0, sp, #0x244
    add r1, r4, #0x1c
    bl func_02187a28
    add r0, sp, #0x248
    add r1, r4, #4
    bl func_02187a28
    ldr r2, [r4]
    ldr r0, =0x10000ff
    bic r1, r2, #0x1000000
    and r0, r2, r0
    str r0, [sp, #0x24c]
    str r1, [r4]
    ldr r0, [sp, #0x24c]
    tst r0, #0x1000000
    beq _L2187ed4
    add r0, r4, #0x1c
    bl func_02187a80
    cmp r0, #0
    moveq r4, #6
    beq _L2187f0c
_L2187ed4:
    mov r0, r5
    bl func_02187b78
    cmp r0, #0
    movne r4, #6
    bne _L2187f0c
    add r1, sp, #0x20
    mov r0, r5
    bl func_0200eab4
    cmp r0, #0
    movne r4, #0
    bne _L2187f0c
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2187f0c:
    mov r0, r5
    bl func_02010fdc
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x250
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x2187f30 arm9i_02187f30
asm void arm9i_02187f30(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x30
    ldr r0, [r0, #0x20]
    mov r1, r2
    add r6, sp, #0x20
    mov r4, r3
    bl func_021878f8
    mov r5, r0
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    tst r4, #1
    movne r0, #0x72
    strneb r0, [r6], #1
    tst r4, #2
    movne r0, #0x77
    strneb r0, [r6], #1
    mov r4, #0
    mov r0, r5
    strb r4, [r6]
    bl func_02187b78
    cmp r0, #0
    movne r4, #6
    bne _L2187fb4
    add r2, sp, #0x20
    mov r0, r5
    mov r1, #1
    bl func_0200eb28
    cmp r0, #0
    bne _L2187fb4
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2187fb4:
    mov r0, r5
    bl func_02010fdc
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x30
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x2187fd4 arm9i_02187fd4
asm void arm9i_02187fd4(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x20
    ldr r0, [r0, #0x20]
    mov r1, r2
    bl func_021878f8
    mov r5, r0
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    mov r0, r5
    bl func_02187b78
    cmp r0, #0
    movne r4, #6
    bne _L218802c
    mov r0, r5
    bl func_0200eb9c
    cmp r0, #0
    movne r4, #0
    bne _L218802c
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L218802c:
    mov r0, r5
    bl func_02010fdc
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x218804c arm9i_0218804c
asm void arm9i_0218804c(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x20
    ldr r4, [r0, #0x20]
    mov r1, r2
    mov r0, r4
    bl func_021878f8
    mov r5, r0
    ldr r1, [sp, #0x30]
    mov r0, r4
    bl func_021878f8
    mov r6, r0
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    mov r0, r5
    bl func_02187b78
    cmp r0, #0
    movne r4, #6
    bne _L21880d0
    mov r0, r6
    bl func_02187b78
    cmp r0, #0
    movne r4, #6
    bne _L21880d0
    mov r0, r5
    mov r1, r6
    bl func_0200ebf4
    cmp r0, #0
    movne r4, #0
    bne _L21880d0
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L21880d0:
    mov r0, r5
    bl func_02010fdc
    mov r0, r6
    bl func_02010fdc
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x20
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x21880f8 arm9i_021880f8
asm void arm9i_021880f8(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x30
    ldr r0, [r0, #0x20]
    mov r1, r2
    add r6, sp, #0x20
    mov r4, r3
    bl func_021878f8
    mov r5, r0
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    tst r4, #1
    movne r0, #0x72
    strneb r0, [r6], #1
    tst r4, #2
    movne r0, #0x77
    strneb r0, [r6], #1
    mov r4, #0
    mov r0, r5
    strb r4, [r6]
    bl func_02187b78
    cmp r0, #0
    movne r4, #6
    bne _L2188178
    add r1, sp, #0x20
    mov r0, r5
    bl func_0200ec60
    cmp r0, #0
    bne _L2188178
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2188178:
    mov r0, r5
    bl func_02010fdc
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x30
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x2188210 arm9i_02188210
asm void arm9i_02188210(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x20
    ldr r4, [r0, #0x20]
    mov r1, r2
    mov r0, r4
    bl func_021878f8
    mov r5, r0
    ldr r1, [sp, #0x30]
    mov r0, r4
    bl func_021878f8
    mov r6, r0
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    mov r0, r5
    bl func_02187b78
    cmp r0, #0
    movne r4, #6
    bne _L2188294
    mov r0, r6
    bl func_02187b78
    cmp r0, #0
    movne r4, #6
    bne _L2188294
    mov r0, r5
    mov r1, r6
    bl func_0200ed24
    cmp r0, #0
    movne r4, #0
    bne _L2188294
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2188294:
    mov r0, r5
    bl func_02010fdc
    mov r0, r6
    bl func_02010fdc
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x20
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x21882bc arm9i_021882bc
asm void arm9i_021882bc(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    sub sp, sp, #0x20
    ldr r5, [r0, #0x20]
    mov r7, r1
    ldr r1, =0x20dfb68
    mov r0, r5
    bl func_021878f8
    mov r6, r0
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    mov r0, r6
    bl func_02187b78
    cmp r0, #0
    movne r4, #6
    bne _L2188380
    mov r0, r6
    add r1, r5, #0x268
    bl func_0200e9c0
    cmp r0, #0
    beq _L2188374
    add r0, r5, #0x268
    ldmia r0, {r2, r3}
    stmia r7, {r2, r3}
    add r1, r5, #0x270
    add r0, r7, #8
    ldmia r1, {r2, r3}
    stmia r0, {r2, r3}
    ldr r0, [r5, #0x278]
    mov r4, #0
    str r0, [r7, #0x10]
    ldr r0, [r5, #0x27c]
    str r0, [r7, #0x14]
    ldr r0, [r5, #0x280]
    str r0, [r7, #0x18]
    ldr r0, [r5, #0x284]
    str r0, [r7, #0x1c]
    ldr r0, [r5, #0x288]
    str r0, [r7, #0x20]
    ldr r0, [r5, #0x28c]
    str r0, [r7, #0x24]
    ldr r0, [r5, #0x290]
    str r0, [r7, #0x28]
    ldr r0, [r5, #0x294]
    str r0, [r7, #0x2c]
    b _L2188380
_L2188374:
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2188380:
    mov r0, r6
    bl func_02010fdc
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x21883a4 arm9i_021883a4
asm void arm9i_021883a4(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    sub sp, sp, #0x30
    ldr r10, [sp, #0x50]
    mov r6, r0
    add r7, sp, #0x20
    mov r5, r1
    add r0, sp, #0
    mov r1, #1
    mov r4, r3
    mov sb, r7
    ldr r8, [r6, #0x20]
    bl func_0200e42c
    tst r10, #1
    beq _L21883fc
    mov r0, #0x72
    strb r0, [r7]
    tst r10, #2
    add sb, r7, #1
    movne r0, #0x2b
    strneb r0, [r7, #1]
    addne sb, r7, #2
    b _L218840c
_L21883fc:
    tst r10, #2
    movne r0, #0x77
    strneb r0, [r7]
    addne sb, r7, #1
_L218840c:
    tst r10, #4
    movne r0, #0x6c
    mov r7, #0
    strneb r0, [sb], #1
    strb r7, [sb]
    ldr r0, [r5, #0xc]
    tst r0, #0x80
    bne _L2188440
    mov r0, r8
    mov r1, r4
    bl func_021878f8
    mov r7, r0
    mov r4, r7
_L2188440:
    mov r0, r4
    bl func_02187b78
    cmp r0, #0
    movne r4, #6
    bne _L2188490
    add r1, sp, #0x20
    mov r0, r4
    bl func_0200ed94
    cmp r0, #0
    beq _L2188484
    ldr r1, [r5, #0xc]
    mov r4, #0
    orr r1, r1, #0x10
    bic r1, r1, #0x20
    str r1, [r5, #0xc]
    stmib r5, {r0, r6}
    b _L2188490
_L2188484:
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2188490:
    mov r0, r7
    bl func_02010fdc
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x30
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x21884b0 arm9i_021884b0
asm void arm9i_021884b0(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x20
    mov r5, r1
    ldr r4, [r5, #4]
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    mov r0, r4
    bl func_0200e680
    cmp r0, #0
    beq _L21884f4
    ldr r0, [r5, #0xc]
    mov r4, #0
    bic r0, r0, #0x30
    str r4, [r5, #4]
    str r0, [r5, #0xc]
    b _L2188500
_L21884f4:
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2188500:
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x2188518 arm9i_02188518
asm void arm9i_02188518(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x28
    ldr r4, [r1, #0xc]
    ldr r11, [r1, #4]
    tst r4, #4
    ldr r4, [r0, #0x20]
    mov r0, r3
    ldr r5, [r0]
    mov r0, #0
    moveq r8, #1
    str r0, [sp, #4]
    movne r8, r0
    add r0, sp, #8
    mov r1, #1
    str r3, [sp]
    mov r10, r2
    bl func_0200e42c
    cmp r5, #0
    beq _L21886b0
_L2188564:
    mov r6, r10
    mov sb, r5
    mov r0, r10
    mov r1, r5
    bl func_021877c4
    cmp r0, #0
    bne _L2188584
    b _L2188598
_L2188584:
    orr r0, r10, r5
    tst r0, #0x1f
    beq _L21885c0
    cmp r5, #0x800
    bhi _L21885a8
_L2188598:
    cmp r5, #0x800
    ldr r6, [r4, #0x264]
    movhi sb, #0x800
    b _L21885c0
_L21885a8:
    tst r10, #0x1f
    addne r0, r10, #0x1f
    bicne r0, r0, #0x1f
    subne sb, r0, r10
    ldrne r6, [r4, #0x264]
    biceq sb, r5, #0x1f
_L21885c0:
    cmp r6, r10
    bne _L21885e8
    cmp r6, #0x2000000
    blo _L21885e8
    add r0, r6, sb
    cmp r0, #0x3000000
    bhi _L21885e8
    mov r0, r6
    mov r1, sb
    bl DC_FlushRange
_L21885e8:
    mov r0, #0
    cmp r6, r10
    cmpeq sb, r5
    moveq r0, #1
    ands r8, r8, r0
    beq _L2188638
    ldr r1, =data_021b2bd8
    ldr r0, =data_021b2c00
    ldr r2, [r1]
    ldr r3, =0x621b97c3
    sub ip, r4, r2
    smull r7, r2, r3, ip
    mov r3, ip, lsr #0x1f
    add r2, r3, r2, asr #8
    ldr r0, [r0]
    mov r3, #0x820
    mla r0, r2, r3, r0
    ldr r1, =func_02187d50
    mov r2, r4
    bl func_0200e080
_L2188638:
    mov r0, r11
    mov r1, r6
    mov r2, sb
    bl func_0200e6c4
    cmp r8, #0
    mov r7, r0
    movne r0, #0x100
    subne r5, r5, sb
    strne r0, [sp, #4]
    bne _L21886b0
    cmp r6, r10
    cmpne r7, #0
    ble _L2188688
    mov r0, r6
    mov r1, r7
    bl func_02018480
    mov r0, r6
    mov r1, r10
    mov r2, r7
    bl func_02015d0c
_L2188688:
    cmp r7, sb
    add r10, r10, r7
    sub r5, r5, r7
    beq _L21886a8
    ldr r0, [sp, #0x14]
    bl func_02187ca4
    str r0, [sp, #4]
    b _L21886b0
_L21886a8:
    cmp r5, #0
    bne _L2188564
_L21886b0:
    ldr r0, [sp]
    ldr r2, [sp]
    ldr r1, [r0]
    add r0, sp, #8
    sub r3, r1, r5
    mov r1, #0
    str r3, [r2]
    bl func_0200e42c
    ldr r0, [sp, #4]
    add sp, sp, #0x28
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x21886ec arm9i_021886ec
asm void arm9i_021886ec(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x28
    ldr r4, [r1, #0xc]
    ldr r5, [r1, #4]
    tst r4, #4
    ldr r4, [r0, #0x20]
    mov r0, r3
    ldr r6, [r0]
    mov r0, #0
    moveq r8, #1
    str r0, [sp, #4]
    movne r8, r0
    add r0, sp, #8
    mov r1, #1
    str r3, [sp]
    mov r10, r2
    bl func_0200e42c
    cmp r6, #0
    beq _L2188874
    ldr r11, =data_021b2c00
_L218873c:
    mov r7, r10
    mov sb, r6
    mov r0, r10
    mov r1, r6
    bl func_021877c4
    cmp r0, #0
    beq _L2188764
    orr r0, r10, r6
    ands r0, r0, #0x1f
    beq _L218876c
_L2188764:
    mov sb, r6
    b _L218877c
_L218876c:
    cmp r0, #0
    beq _L21887a4
    cmp r6, #0x800
    bhi _L218878c
_L218877c:
    cmp r6, #0x800
    ldr r7, [r4, #0x264]
    movhi sb, #0x800
    b _L21887a4
_L218878c:
    tst r10, #0x1f
    addne r0, r10, #0x1f
    bicne r0, r0, #0x1f
    subne sb, r0, r10
    ldrne r7, [r4, #0x264]
    biceq sb, r6, #0x1f
_L21887a4:
    cmp r7, r10
    beq _L21887bc
    mov r0, r10
    ldr r1, [r4, #0x264]
    mov r2, sb
    bl func_02015d0c
_L21887bc:
    cmp r7, #0x2000000
    blo _L21887dc
    add r0, r7, sb
    cmp r0, #0x3000000
    bhi _L21887dc
    mov r0, r7
    mov r1, sb
    bl func_0201849c
_L21887dc:
    mov r0, #0
    cmp r7, r10
    cmpeq sb, r6
    moveq r0, #1
    ands r8, r8, r0
    beq _L2188828
    ldr r0, =data_021b2bd8
    ldr lr, [r11]
    ldr r0, [r0]
    ldr r1, =func_02187d50
    sub r3, r4, r0
    ldr r0, =0x621b97c3
    smull r2, ip, r0, r3
    mov r0, r3, lsr #0x1f
    add ip, r0, ip, asr #8
    mov r0, #0x820
    mla r0, ip, r0, lr
    mov r2, r4
    bl func_0200e080
_L2188828:
    mov r1, r7
    mov r0, r5
    mov r2, sb
    bl func_0200e718
    cmp r8, #0
    movne r0, #0x100
    subne r6, r6, sb
    strne r0, [sp, #4]
    bne _L2188874
    cmp r0, sb
    add r10, r10, r0
    sub r6, r6, r0
    beq _L218886c
    ldr r0, [sp, #0x14]
    bl func_02187ca4
    str r0, [sp, #4]
    b _L2188874
_L218886c:
    cmp r6, #0
    bne _L218873c
_L2188874:
    ldr r0, [sp]
    ldr r2, [sp]
    ldr r1, [r0]
    add r0, sp, #8
    sub r3, r1, r6
    mov r1, #0
    str r3, [r2]
    bl func_0200e42c
    ldr r0, [sp, #4]
    add sp, sp, #0x28
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x21888b0 arm9i_021888b0
asm void arm9i_021888b0(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    sub sp, sp, #0x20
    ldr r4, [r1, #4]
    add r0, sp, #0
    mov r6, r2
    mov r1, #1
    mov r5, r3
    bl func_0200e42c
    cmp r6, #0
    beq _L21888f4
    cmp r6, #0x2000000
    blo _L21888ec
    add r0, r6, r5
    cmp r0, #0x3000000
    bls _L21888f4
_L21888ec:
    mov r4, #6
    b _L2188974
_L21888f4:
    cmp r6, #0
    beq _L2188908
    cmp r5, #0x20
    movlo r4, #1
    blo _L2188974
_L2188908:
    ands r7, r6, #0x1f
    beq _L2188924
    rsb r0, r7, #0x20
    sub r0, r5, r0
    cmp r0, #0x20
    movlo r4, #1
    blo _L2188974
_L2188924:
    cmp r6, #0
    beq _L2188938
    mov r0, r6
    mov r1, r5
    bl DC_FlushRange
_L2188938:
    cmp r7, #0
    andne r0, r6, #0x1f
    rsbne r0, r0, #0x20
    addne r6, r6, r0
    subne r5, r5, r0
    mov r0, r4
    mov r1, r6
    bic r2, r5, #0x1f
    bl func_0200e76c
    cmp r0, #0
    movne r4, #0
    bne _L2188974
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2188974:
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x218898c arm9i_0218898c
asm void arm9i_0218898c(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    sub sp, sp, #0x20
    mov r5, #1
    ldr r4, [r1, #4]
    add r0, sp, #0
    mov r6, r3
    mov r1, r5
    mov r7, r2
    bl func_0200e42c
    cmp r6, #0
    moveq r5, #0
    beq _L21889cc
    cmp r6, #1
    beq _L21889cc
    cmp r6, #2
    moveq r5, #2
_L21889cc:
    ldr r1, [r7]
    mov r0, r4
    mov r2, r5
    bl func_0200e7c0
    cmp r0, #0
    str r0, [r7]
    movge r4, #0
    bge _L21889f8
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L21889f8:
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x2188a10 arm9i_02188a10
asm void arm9i_02188a10(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x20
    ldr r0, [r1, #4]
    mov r5, r2
    bl func_0200e85c
    mov r4, r0
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    cmp r4, #0
    strge r4, [r5]
    movge r4, #0
    bge _L2188a50
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2188a50:
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x2188a68 arm9i_02188a68
asm void arm9i_02188a68(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x20
    ldr r4, [r1, #4]
    add r0, sp, #0
    mov r5, r2
    mov r1, #1
    bl func_0200e42c
    mov r0, r4
    mov r1, r5
    bl func_0200e8a4
    cmp r0, #0
    movne r4, #0
    bne _L2188aa8
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2188aa8:
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x2188ac0 arm9i_02188ac0
asm void arm9i_02188ac0(void)
{
    stmfd sp!, {r3, lr}
    mov ip, #0
    mov r3, #1
    str ip, [r2]
    bl func_0218898c
    ldmia sp!, {r3, pc}
}

// rom: 0x2188ad8 arm9i_02188ad8
asm void arm9i_02188ad8(void)
{
    stmfd sp!, {r4, lr}
    sub sp, sp, #0x20
    ldr r4, [r1, #4]
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    mov r0, r4
    bl func_0200e818
    cmp r0, #0
    movne r4, #0
    bne _L2188b10
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2188b10:
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x20
    ldmia sp!, {r4, pc}
}

// rom: 0x2188b28 arm9i_02188b28
asm void arm9i_02188b28(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    sub sp, sp, #0x30
    mov r6, r0
    mov r5, r1
    add r0, sp, #0
    mov r1, #1
    add r10, sp, #0x20
    mov r4, r3
    ldr r8, [r6, #0x20]
    mov r7, #0
    bl func_0200e42c
    ldr r0, [sp, #0x50]
    mov sb, #0
    tst r0, #1
    movne r0, #0x72
    strneb r0, [r10], #1
    ldr r0, [sp, #0x50]
    tst r0, #2
    movne r0, #0x77
    strneb r0, [r10], #1
    ldr r0, [sp, #0x50]
    tst r0, #0x1000
    movne r0, #0x73
    strneb r0, [r10], #1
    strb sb, [r10]
    ldr r0, [r5, #0xc]
    tst r0, #0x80
    bne _L2188bac
    mov r0, r8
    mov r1, r4
    bl func_021878f8
    mov sb, r0
    mov r4, sb
_L2188bac:
    ldrh r0, [r4]
    cmp r0, #0
    beq _L2188c30
    cmp r0, #0
    mov r0, #0
    beq _L2188bd8
_L2188bc4:
    add r0, r0, #1
    mov r1, r0, lsl #1
    ldrh r1, [r4, r1]
    cmp r1, #0
    bne _L2188bc4
_L2188bd8:
    b _L2188bdc
_L2188bdc:
    sub r0, r0, #1
    cmp r0, #0
    ble _L2188bf8
    mov r1, r0, lsl #1
    ldrh r1, [r4, r1]
    cmp r1, #0x2a
    beq _L2188bdc
_L2188bf8:
    mov r1, r0, lsl #1
    ldrh r1, [r4, r1]
    cmp r1, #0x2f
    addne r0, r0, #1
    movne r1, r0, lsl #1
    movne r2, #0x2f
    strneh r2, [r4, r1]
    add r1, r0, #1
    add r0, r0, #2
    mov r1, r1, lsl #1
    mov r2, #0x2a
    strh r2, [r4, r1]
    mov r0, r0, lsl #1
    strh r7, [r4, r0]
_L2188c30:
    add r1, sp, #0x20
    mov r0, r4
    bl func_0200edfc
    cmp r0, #0
    beq _L2188c60
    ldr r1, [r5, #0xc]
    mov r4, #0
    orr r1, r1, #0x20
    bic r1, r1, #0x10
    str r1, [r5, #0xc]
    stmib r5, {r0, r6}
    b _L2188c6c
_L2188c60:
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2188c6c:
    mov r0, sb
    bl func_02010fdc
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x30
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x2188c8c arm9i_02188c8c
asm void arm9i_02188c8c(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x20
    mov r5, r1
    ldr r4, [r5, #4]
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    mov r0, r4
    bl func_0200e8f0
    cmp r0, #0
    beq _L2188cd0
    ldr r0, [r5, #0xc]
    mov r4, #0
    bic r0, r0, #0x30
    str r4, [r5, #4]
    str r0, [r5, #0xc]
    b _L2188cdc
_L2188cd0:
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2188cdc:
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x2188eb4 arm9i_02188eb4
asm void arm9i_02188eb4(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    mov r6, r1
    mov r7, r0
    mov r0, r6
    mov r5, r2
    bl func_0201d96c
    mov r4, r0
    mov r0, r7
    str r5, [r7, #0x264]
    bl FS_InitFile
    mov r0, r7
    mov r1, r6
    mov r2, r4
    bl func_0200fd08
    cmp r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, pc}
    ldr r2, =0x20c8fc8
    mov r0, r7
    mov r1, r7
    mov r3, #0
    bl func_0200fec4
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x2188f10 arm9i_02188f10
asm void arm9i_02188f10(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    bl func_0200e578
    bl func_02187780
    ldr r5, =0xfffe
    ldr r3, =func_02188e9c
    ldr r0, =data_021b2c08
    ldr r2, =func_02188ea8
    ldr r4, =data_021b2c18
    mov r1, r5
    str r3, [r0]
    str r2, [r4]
    bl func_0201d6b8
    mov r0, r4
    mov r1, r5
    bl func_0218a824
    ldr r8, =data_021b2bd8
    ldr r0, [r8]
    cmp r0, #0
    ldrne r7, =data_021b2bdc
    ldrne r0, [r7]
    cmpne r0, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, pc}
    mov r4, #0
    bl func_0200e5f8
    mov r5, r0
    mov r6, #0x29c
    b _L2188fa8
_L2188f7c:
    ldr r0, [r8]
    ldr r2, [r7]
    mla r0, r4, r6, r0
    mov r1, r5
    add r2, r2, r4, lsl #11
    bl func_02188eb4
    mov r0, r5
    bl func_0201d96c
    add r0, r0, #1
    add r5, r5, r0
    add r4, r4, #1
_L2188fa8:
    cmp r4, #0xb
    ldmgefd sp!, {r4, r5, r6, r7, r8, pc}
    ldrsb r0, [r5]
    cmp r0, #0
    bne _L2188f7c
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x2188fdc arm9i_02188fdc
asm void arm9i_02188fdc(void)
{
    stmfd sp!, {r4, lr}
    sub sp, sp, #0x20
    mov r4, r0
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    mov r0, r4
    bl func_0200e934
    cmp r0, #0
    movne r4, #0
    bne _L2189014
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L2189014:
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x20
    ldmia sp!, {r4, pc}
}

// rom: 0x021878f8 arm9i_021878f8
asm void arm9i_021878f8(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    sub sp, sp, #8
    mov r4, #0
    mov r6, r0
    mov r0, r4
    mov r7, r1
    bl func_02010ef8
    ldr r1, =0x113
    mov r5, r0
    mov r0, r6
    str r1, [sp, #4]
    bl func_0200feb4
    add r6, sp, #4
    mov r2, r0
    str r4, [sp]
    mov r0, r5
    mov r1, r6
    mov r3, r4
    bl func_02010ffc
    ldr r0, [sp, #4]
    mov r1, r6
    add r6, r0, #0
    mov r3, #0x3a
    mov r0, r6, lsl #1
    strh r3, [r5, r0]
    add r0, r6, #1
    mov r0, r0, lsl #1
    mov r3, #0x2f
    strh r3, [r5, r0]
    add r0, r3, #0xe6
    add r6, r6, #2
    sub r0, r0, r6
    str r0, [sp, #4]
    mov r2, r7
    str r4, [sp]
    mov r3, r4
    add r0, r5, r6, lsl #1
    bl func_02010ffc
    ldr r0, [sp, #4]
    add r6, r6, r0
    cmp r6, #0
    ble _L21879b8
    sub r0, r6, #1
    mov r0, r0, lsl #1
    ldrh r0, [r5, r0]
    cmp r0, #0x5c
    cmpne r0, #0x2f
    subeq r6, r6, #1
_L21879b8:
    mov r1, r6, lsl #1
    mov r2, #0
    mov r0, r5
    strh r2, [r5, r1]
    add sp, sp, #8
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x02187d50 arm9i_02187d50
asm void arm9i_02187d50(void)
{
    stmfd sp!, {r4, lr}
    ldr r4, [r0, #0x808]
    ldr r0, [r0, #4]
    bl func_02187ca4
    mov r1, r0
    mov r0, r4
    bl func_020100b8
    ldmia sp!, {r4, pc}
}

// rom: 0x02188cf4 arm9i_02188cf4
asm void arm9i_02188cf4(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x258
    mov r8, r1
    add r0, sp, #8
    mov r1, #1
    ldr r7, [r8, #4]
    mov r6, r2
    mov r4, #0
    bl func_0200e42c
    add r5, sp, #0x28
    mov r0, r7
    mov r1, r5
    bl func_0200ee64
    cmp r0, #0
    beq _L2188e74
    ldr r0, [r8, #0xc]
    tst r0, #0x80
    mov r0, r5
    beq _L2188dd8
    bl func_0201d96c
    str r0, [r6, #0x54]
    mov r1, r5
    add r0, r6, #0x5c
    mov r2, #0x10
    bl STD_CopyLString
    mov r3, r4
    ldr r0, =0x103
    b _L2188d70
_L2188d64:
    add r1, r6, r3, lsl #1
    strh r2, [r1, #0x6c]
    add r3, r3, #1
_L2188d70:
    cmp r3, r0
    bge _L2188d88
    add r1, r5, r3, lsl #1
    ldrh r2, [r1, #0x10]
    cmp r2, #0
    bne _L2188d64
_L2188d88:
    add r0, r6, r3, lsl #1
    strh r4, [r0, #0x6c]
    str r3, [r6, #0x58]
    ldr r1, [sp, #0x254]
    str r1, [r6]
    ldr r0, [sp, #0x254]
    tst r0, #0x10
    orrne r0, r1, #0x100
    strne r0, [r6]
    ldr r1, [sp, #0x244]
    add r0, r6, #4
    str r1, [r6, #0x4c]
    ldr r1, [sp, #0x248]
    bl func_021879d4
    ldr r1, [sp, #0x24c]
    add r0, r6, #0x1c
    bl func_021879d4
    ldr r1, [sp, #0x250]
    add r0, r6, #0x34
    b _L2188e68
_L2188dd8:
    bl func_0201d96c
    mov r7, #0x10
    str r0, [r6, #0x10]
    mov r0, r6
    mov r1, r5
    mov r2, r7
    bl STD_CopyLString
    add r0, r7, #0xf3
    str r0, [sp, #4]
    add r1, sp, #4
    add r2, sp, #0x38
    mov r3, r4
    str r4, [sp]
    add r0, r6, #0x14
    bl func_02011010
    ldr r0, [sp, #4]
    add r0, r6, r0
    strb r4, [r0, #0x14]
    ldr r0, [sp, #4]
    str r0, [r6, #0x118]
    ldr r1, [sp, #0x254]
    str r1, [r6, #0x11c]
    ldr r0, [sp, #0x254]
    tst r0, #0x10
    orrne r0, r1, #0x100
    strne r0, [r6, #0x11c]
    ldr r1, [sp, #0x244]
    add r0, r6, #0x120
    str r1, [r6, #0x168]
    ldr r1, [sp, #0x248]
    bl func_021879d4
    ldr r1, [sp, #0x24c]
    add r0, r6, #0x138
    bl func_021879d4
    ldr r1, [sp, #0x250]
    add r0, r6, #0x150
_L2188e68:
    bl func_021879d4
    mov r4, #0
    b _L2188e80
_L2188e74:
    ldr r0, [sp, #0x14]
    bl func_02187ca4
    mov r4, r0
_L2188e80:
    add r0, sp, #8
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x258
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x2188198 arm9i_02188198
asm void arm9i_02188198(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    sub sp, sp, #0x20
    ldr r0, [r0, #0x20]
    mov r1, r2
    bl func_021878f8
    mov r5, r0
    add r0, sp, #0
    mov r1, #1
    bl func_0200e42c
    mov r0, r5
    bl func_02187b78
    cmp r0, #0
    movne r4, #6
    bne _L21881f0
    mov r0, r5
    bl func_0200eccc
    cmp r0, #0
    movne r4, #0
    bne _L21881f0
    ldr r0, [sp, #0xc]
    bl func_02187ca4
    mov r4, r0
_L21881f0:
    mov r0, r5
    bl func_02010fdc
    add r0, sp, #0
    mov r1, #0
    bl func_0200e42c
    mov r0, r4
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x2187d70 arm9i_02187d70
asm void arm9i_02187d70(void)
{
    mov r0, #1
    str r0, [r1]
    mov r0, #0
    bx lr
}

// rom: 0x2188e9c arm9i_02188e9c
asm void arm9i_02188e9c(void)
{
    ldr ip, [pc]
    bx ip
    dcd 0x200e608
}

// rom: 0x2188ea8 arm9i_02188ea8
asm void arm9i_02188ea8(void)
{
    ldr ip, [pc]
    bx ip
    dcd 0x200e644
}