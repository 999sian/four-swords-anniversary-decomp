#define EXTERN_C_DECL extern "C"

#include "../region.h"
#include "g_0201612c_decls.h"

extern "C" void Mem_Copy1(...);


// rom: 0x201612c func_0201612c
asm void func_0201612c(void)
{
    cmp r2, #0
    subnes r3, r0, r1
    bxeq lr
    bgt Mem_Copy1
    add r1, r1, r2
    add r0, r0, r2
    cmp r2, #8
    bgt _L201619c
    rsb r3, r2, #8
    add pc, pc, r3, lsl #3
    mov r0, r0
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    ldrb r3, [r0, #-1]!
    strb r3, [r1, #-1]!
    bx lr
_L201619c:
    tst r0, #2
    subne r2, r2, #2
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    tst r0, #1
    subne r2, r2, #1
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    and r3, r1, #3
    bic r1, r1, #3
    cmp r3, #0
    beq _L20161e8
    cmp r3, #1
    beq _L2016224
    cmp r3, #2
    beq _L20162c0
    b _L201635c
_L20161e8:
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #0x20
_L20161f0:
    ldmgedb r0!, {r4, r5, r6, r7, r8, sb, r10, lr}
    stmgedb r1!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subges r2, r2, #0x20
    bge _L20161f0
    add r2, r2, #0x20
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #4
_L201620c:
    ldrge r3, [r0, #-4]!
    strge r3, [r1, #-4]!
    subges r2, r2, #4
    bge _L201620c
    add r2, r2, #4
    b _L20163f8
_L2016224:
    ldr ip, [r1]
    mov ip, ip, lsr #8
    mov ip, ip, lsl #8
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #0x20
_L2016238:
    ldmgedb r0!, {r4, r5, r6, r7, r8, sb, r10, lr}
    movge r3, lr, lsl #8
    orrge lr, ip, lr, lsr #24
    movge ip, r10, lsl #8
    orrge r10, r3, r10, lsr #24
    movge r3, sb, lsl #8
    orrge sb, ip, sb, lsr #24
    movge ip, r8, lsl #8
    orrge r8, r3, r8, lsr #24
    movge r3, r7, lsl #8
    orrge r7, ip, r7, lsr #24
    movge ip, r6, lsl #8
    orrge r6, r3, r6, lsr #24
    movge r3, r5, lsl #8
    orrge r5, ip, r5, lsr #24
    movge ip, r4, lsl #8
    orrge r4, r3, r4, lsr #24
    stmgeda r1!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subges r2, r2, #0x20
    bge _L2016238
    add r2, r2, #0x20
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #4
_L2016294:
    ldrge r3, [r0, #-4]!
    orrge ip, ip, r3, lsr #24
    strge ip, [r1], #-4
    movge ip, r3, lsl #8
    subges r2, r2, #4
    bge _L2016294
    add r2, r2, #4
    add r1, r1, #4
    add r0, r0, #3
    add r2, r2, #3
    b _L20163f8
_L20162c0:
    ldr ip, [r1]
    mov ip, ip, lsr #0x10
    mov ip, ip, lsl #0x10
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #0x20
_L20162d4:
    ldmgedb r0!, {r4, r5, r6, r7, r8, sb, r10, lr}
    movge r3, lr, lsl #0x10
    orrge lr, ip, lr, lsr #16
    movge ip, r10, lsl #0x10
    orrge r10, r3, r10, lsr #16
    movge r3, sb, lsl #0x10
    orrge sb, ip, sb, lsr #16
    movge ip, r8, lsl #0x10
    orrge r8, r3, r8, lsr #16
    movge r3, r7, lsl #0x10
    orrge r7, ip, r7, lsr #16
    movge ip, r6, lsl #0x10
    orrge r6, r3, r6, lsr #16
    movge r3, r5, lsl #0x10
    orrge r5, ip, r5, lsr #16
    movge ip, r4, lsl #0x10
    orrge r4, r3, r4, lsr #16
    stmgeda r1!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subges r2, r2, #0x20
    bge _L20162d4
    add r2, r2, #0x20
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #4
_L2016330:
    ldrge r3, [r0, #-4]!
    orrge ip, ip, r3, lsr #16
    strge ip, [r1], #-4
    movge ip, r3, lsl #0x10
    subges r2, r2, #4
    bge _L2016330
    add r2, r2, #4
    add r1, r1, #4
    add r0, r0, #2
    add r2, r2, #2
    b _L20163f8
_L201635c:
    ldr ip, [r1]
    mov ip, ip, lsr #0x18
    mov ip, ip, lsl #0x18
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #0x20
_L2016370:
    ldmgedb r0!, {r4, r5, r6, r7, r8, sb, r10, lr}
    movge r3, lr, lsl #0x18
    orrge lr, ip, lr, lsr #8
    movge ip, r10, lsl #0x18
    orrge r10, r3, r10, lsr #8
    movge r3, sb, lsl #0x18
    orrge sb, ip, sb, lsr #8
    movge ip, r8, lsl #0x18
    orrge r8, r3, r8, lsr #8
    movge r3, r7, lsl #0x18
    orrge r7, ip, r7, lsr #8
    movge ip, r6, lsl #0x18
    orrge r6, r3, r6, lsr #8
    movge r3, r5, lsl #0x18
    orrge r5, ip, r5, lsr #8
    movge ip, r4, lsl #0x18
    orrge r4, r3, r4, lsr #8
    stmgeda r1!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subges r2, r2, #0x20
    bge _L2016370
    add r2, r2, #0x20
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    subs r2, r2, #4
_L20163cc:
    ldrge r3, [r0, #-4]!
    orrge ip, ip, r3, lsr #8
    strge ip, [r1], #-4
    movge ip, r3, lsl #0x18
    subges r2, r2, #4
    bge _L20163cc
    add r2, r2, #4
    add r1, r1, #4
    add r0, r0, #1
    add r2, r2, #1
    b _L20163f8
_L20163f8:
    tst r2, #4
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    tst r2, #2
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    tst r2, #1
    ldrneb r3, [r0, #-1]!
    strneb r3, [r1, #-1]!
    bx lr
}
