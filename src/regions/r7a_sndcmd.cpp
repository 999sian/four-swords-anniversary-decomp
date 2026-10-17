// Slice R7A, sub-band 0x020c0130-0x020c05c4: NNS_Snd command wrappers, the player
// update/flush state machine, and the sound-archive initialiser.  See r7a_sndcmd.h for the
// record layouts, all of which are read off the ROM rather than assumed.
#define EXTERN_C_DECL extern "C"

#include "r7a_sndcmd.h"

extern "C" void func_020c1e88(...);
extern "C" void func_02018090(...);

extern "C" void func_020c1ea0(...);
extern "C" void func_020bf48c(...);
extern "C" void func_0201accc(...);

extern "C" void func_020c0350(...);
extern "C" void func_020bf45c(...);
extern "C" void func_0201b4b8(...);
extern "C" void func_02015ae4(...);

extern "C" void func_0201d678(...);
extern "C" void func_0201ba08(...);
extern "C" void func_020c1e54(...);
extern "C" void func_020bf4a8(...);
extern "C" void func_0201b2b0(...);
extern "C" void DC_FlushRange(...);

extern "C" void func_0201d698(...);
extern "C" void func_0201ad70(...);
extern "C" void func_0201ae84(...);
extern "C" void func_0201b44c(...);
extern "C" void func_0201aca4(...);
extern "C" void func_02015af8(...);

SND_PLAYER  g_0218485c;       // 0x0218485c
SND_VOL_TAB g_02184794[8];    // 0x02184794
u32         g_0218481c;       // 0x0218481c
u32         g_02184814;       // 0x02184814

// rom: 0x020c0130 r7a_020c0130
asm void r7a_020c0130(SND_SEQ* seq)
{
    stmfd sp!, {r4, lr}
    mov r4, r0
    ldr r0, [r4, #0x48]
    mov r2, #1
    mov r1, #0
    mov r2, r2, lsl r0
    ldr r0, [r4, #0x4c]
    mov r3, r1
    bl func_0201aca4
    ldr r0, [r4, #0x2c]
    mov r0, r0, lsl #0x1e
    movs r0, r0, asr #0x1f
    ldmnefd sp!, {r4, pc}
    add r0, r4, #8
    bl func_0201d678
    add r0, r4, #0x18
    bl func_0201d698
    ldr r0, [r4, #0x2c]
    orr r0, r0, #2
    str r0, [r4, #0x2c]
    ldmia sp!, {r4, pc}
}

// rom: 0x020c01a0 r7a_020c01a0
asm void r7a_020c01a0(SND_SEQ* seq, u32 bias)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r7, r0
    ldr r0, [r7, #0x50]
    mov r6, #0
    str r1, [r7, #0x44]
    cmp r0, #0
    ldmlefd sp!, {r4, r5, r6, r7, r8, pc}
    ldr r4, =0x2184794
    mov r8, #1
_L20c01c4:
    add r0, r7, r6
    ldrb r5, [r0, #0x54]
    ldr r1, [r7, #0x44]
    add r0, r4, r5, lsl #3
    ldr r0, [r0, #4]
    add r0, r1, r0
    bl func_0201ba08
    mov r2, r0
    mov r0, r8, lsl r5
    and r1, r2, #0xff
    mov r2, r2, asr #8
    bl func_0201ad70
    ldr r0, [r7, #0x50]
    add r6, r6, #1
    cmp r6, r0
    blt _L20c01c4
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x020c02b0
void r7a_020c02b0(void)
{
    g_02184814 = 0;
    g_0218485c.handle = 0;
}

// rom: 0x020c02d0 r7a_020c02d0
asm void r7a_020c02d0(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    ldr r4, =0x218485c
    ldr r0, [r4]
    cmp r0, #0
    ldmeqfd sp!, {r3, r4, r5, pc}
    ldr r0, [r4, #4]
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    add r0, r4, #0x3c
    bl func_020c1e88
    ldr r0, [r4, #0x4c]
    cmp r0, #0
    beq _L20c031c
    add r0, r4, #0x3c
    bl func_020c1ea0
    cmp r0, #0
    beq _L20c031c
    bl func_020c0350
    ldmia sp!, {r3, r4, r5, pc}
_L20c031c:
    add r0, r4, #0x3c
    bl func_020c1e54
    ldr r1, [r4, #0x50]
    mov r5, r0, asr #8
    cmp r5, r1
    ldmeqfd sp!, {r3, r4, r5, pc}
    ldr r0, [r4, #0x24]
    mov r1, r5
    mov r2, #0
    bl func_0201ad70
    str r5, [r4, #0x50]
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x020c0350 r7a_020c0350
asm void r7a_020c0350(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    ldr r6, =0x218485c
    mov r4, #0
    ldr r0, [r6]
    cmp r0, #0
    ldmeqfd sp!, {r3, r4, r5, r6, r7, pc}
    ldr r1, [r6, #0x2c]
    mov r7, #1
    cmp r1, #0
    movlt r7, r4
    cmp r7, #0
    movne r0, #1
    movne r2, r0, lsl r1
    ldr r0, [r6, #0x24]
    ldr r1, [r6, #0x28]
    moveq r2, #0
    mov r3, #0
    bl func_0201accc
    cmp r7, #0
    beq _L20c03d4
    bl func_0201b4b8
    mov r5, r0
    mov r0, #1
    bl func_0201b2b0
    mov r0, r5
    bl func_0201b44c
    ldr r5, =0x218481c
_L20c03bc:
    mov r0, r5
    mov r1, r4
    mov r2, r4
    bl func_02018090
    cmp r0, #0
    bne _L20c03bc
_L20c03d4:
    ldr r0, [r6, #0x28]
    cmp r0, #0
    beq _L20c03e4
    bl func_020bf48c
_L20c03e4:
    ldr r0, [r6, #0x20]
    cmp r0, #0
    beq _L20c03f4
    bl func_020bf45c
_L20c03f4:
    cmp r7, #0
    beq _L20c0404
    ldr r0, [r6, #0x2c]
    bl func_020bf4a8
_L20c0404:
    ldr r0, [r6, #4]
    cmp r0, #1
    bne _L20c0424
    mov r0, #0
    mov r1, r0
    mov r2, r0
    mov r3, r0
    bl func_0201ae84
_L20c0424:
    str r4, [r6]
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}

// rom: 0x020c0434 r7a_020c0434
asm void r7a_020c0434(void)
{
    stmfd sp!, {r4, lr}
    ldr r3, =0x218485c
    ldr r0, [r3]
    cmp r0, #0
    ldmeqfd sp!, {r4, pc}
    ldr r1, [r3, #0x2c]
    cmp r1, #0
    movge r0, #1
    movge r2, r0, lsl r1
    ldr r0, [r3, #0x24]
    ldr r1, [r3, #0x28]
    movlt r2, #0
    mov r3, #0
    bl func_0201accc
    bl func_0201b4b8
    mov r4, r0
    mov r0, #1
    bl func_0201b2b0
    mov r0, r4
    bl func_0201b44c
    ldmia sp!, {r4, pc}
}

// rom: 0x020c048c r7a_020c048c
asm void r7a_020c048c(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    ldr r4, =0x218485c
    ldr r0, [r4]
    cmp r0, #0
    ldmeqfd sp!, {r3, r4, r5, pc}
    mov r5, #0
    ldr r1, [r4, #0xc]
    ldr r2, [r4, #0x14]
    mov r0, r5
    str r5, [r4, #0x1c]
    bl func_02015ae4
    ldr r1, [r4, #0x10]
    ldr r2, [r4, #0x14]
    mov r0, r5
    bl func_02015ae4
    ldr r0, [r4, #0xc]
    ldr r1, [r4, #0x14]
    bl DC_FlushRange
    ldr r0, [r4, #0x10]
    ldr r1, [r4, #0x14]
    bl DC_FlushRange
    ldr r1, [r4, #0x2c]
    mov r3, #0
    cmp r1, #0
    movge r0, #1
    movge r5, r0, lsl r1
    ldr r0, [r4, #0x24]
    ldr r1, [r4, #0x28]
    mov r2, r5
    bl func_0201aca4
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x020c050c r7a_020c050c
asm void r7a_020c050c(SND_ARC* arc, u8* buf)
{
    stmfd sp!, {r4, r5, r6, lr}
    mov r5, r0
    mov r4, r1
    mov r0, r4
    mov r1, r5
    mov r2, #0x30
    mov r6, #0
    bl func_02015af8
    ldr r0, [r5, #0x18]
    mov r2, #0
    mov r1, r6
    cmp r0, #0
    addne r1, r4, r0
    ldr r0, [r5, #0x20]
    str r1, [r5, #0x98]
    mov r1, #0
    cmp r0, #0
    addne r1, r4, r0
    ldr r0, [r5, #0x10]
    str r1, [r5, #0x90]
    cmp r0, #0
    moveq r0, #0
    addne r0, r4, r0
    ldr r1, [r5, #0x90]
    str r2, [r5, #0x9c]
    str r0, [r5, #0x94]
    ldr r0, [r1, #8]
    cmp r0, #0
    bls _L20c05b0
_L20c0580:
    add r0, r1, #0xc
    add r1, r0, r2, lsl #4
    ldr r0, [r1]
    add r2, r2, #1
    cmp r0, #0
    moveq r0, r6
    addne r0, r4, r0
    str r0, [r1, #8]
    ldr r1, [r5, #0x90]
    ldr r0, [r1, #8]
    cmp r2, r0
    blo _L20c0580
_L20c05b0:
    ldr r0, =0x21848b0
    str r6, [r5, #0x30]
    str r5, [r0]
    ldmia sp!, {r4, r5, r6, pc}
}
