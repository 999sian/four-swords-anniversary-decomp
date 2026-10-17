extern "C" void func_0200ce3c(...);
extern "C" void func_0200cb0c(...);
extern "C" void func_0200d7c4(...);
extern "C" void L_0200db5c(...);
extern "C" void a5_alloc(...);

typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef double f64;

extern "C" {
u64 _dadd(u32 aLo, u32 aHi, u32 bLo, u32 bHi);
u64 _dsub(u32 aLo, u32 aHi, u32 bLo, u32 bHi);
}
// rom: 0x0200cafc _dadd
asm u64 _dadd(u32 aLo, u32 aHi, u32 bLo, u32 bHi)
{
    stmfd sp!, {r4, lr}
    eors ip, r1, r3
    eormi r3, r3, #0x80000000
    bmi func_0200ce3c
    subs ip, r0, r2
    sbcs lr, r1, r3
    bhs _L200cb28
    adds r2, r2, ip
    adc r3, r3, lr
    subs r0, r0, ip
    sbc r1, r1, lr
_L200cb28:
    mov lr, #0x80000000
    mov ip, r1, lsr #0x14
    orr r1, lr, r1, lsl #11
    orr r1, r1, r0, lsr #21
    mov r0, r0, lsl #0xb
    movs r4, ip, lsl #0x15
    cmnne r4, #0x200000
    beq _L200cc24
    mov r4, r3, lsr #0x14
    orr r3, lr, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs lr, r4, lsl #0x15
    beq _L200cc6c
_L200cb60:
    subs r4, ip, r4
    beq _L200cbb8
    cmp r4, #0x20
    ble _L200cb9c
    cmp r4, #0x38
    movge r4, #0x3f
    sub r4, r4, #0x20
    rsb lr, r4, #0x20
    orrs lr, r2, r3, lsl lr
    mov r2, r3, lsr r4
    orrne r2, r2, #1
    adds r0, r0, r2
    adcs r1, r1, #0
    blo _L200cbe0
    b _L200cbc4
_L200cb9c:
    rsb lr, r4, #0x20
    movs lr, r2, lsl lr
    rsb lr, r4, #0x20
    mov r2, r2, lsr r4
    orr r2, r2, r3, lsl lr
    mov r3, r3, lsr r4
    orrne r2, r2, #1
_L200cbb8:
    adds r0, r0, r2
    adcs r1, r1, r3
    blo _L200cbe0
_L200cbc4:
    add ip, ip, #1
    and r4, r0, #1
    movs r1, r1, rrx
    orr r0, r4, r0, rrx
    mov lr, ip, lsl #0x15
    cmn lr, #0x200000
    beq _L200cdf0
_L200cbe0:
    movs r2, r0, lsl #0x15
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    mov r1, r1, lsr #0xc
    orr r1, r1, ip, lsl #20
    tst r2, #0x80000000
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    adds r0, r0, #1
    adc r1, r1, #0
    ldmia sp!, {r4, lr}
    bx lr
_L200cc24:
    cmp ip, #0x800
    movge lr, #0x80000000
    movlt lr, #0
    bics ip, ip, #0x800
    beq _L200cc90
    orrs r4, r0, r1, lsl #1
    bne _L200cdcc
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r4, r4, lsl #0x15
    beq _L200cdb8
    cmn r4, #0x200000
    bne _L200cdb8
    orrs r4, r2, r3, lsl #1
    beq _L200cdb8
    b _L200cdcc
_L200cc6c:
    cmp r4, #0x800
    movge lr, #0x80000000
    movlt lr, #0
    bic ip, ip, #0x800
    bics r4, r4, #0x800
    beq _L200ccfc
    orrs r4, r2, r3, lsl #1
    bne _L200cdcc
    b _L200cdb8
_L200cc90:
    orrs r4, r0, r1, lsl #1
    beq _L200ccd0
    mov ip, #1
    bic r1, r1, #0x80000000
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r4, r4, lsl #0x15
    cmnne r4, #0x200000
    mov r4, r4, lsr #0x15
    orr r4, r4, lr, lsr #20
    beq _L200cc6c
    orr r3, r3, #0x80000000
    orr ip, ip, lr, lsr #20
    b _L200cb60
_L200ccd0:
    mov ip, r3, lsr #0x14
    mov r1, r3, lsl #0xb
    orr r1, r1, r2, lsr #21
    mov r0, r2, lsl #0xb
    movs r4, ip, lsl #0x15
    beq _L200cd84
    cmn r4, #0x200000
    bne _L200cd84
    orrs r4, r0, r1, lsl #1
    beq _L200cdb8
    b _L200cdd0
_L200ccfc:
    orrs r4, r2, r3, lsl #1
    beq _L200cd94
    mov r4, #1
    bic r3, r3, #0x80000000
    cmp r1, #0
    bpl _L200cd20
    orr ip, ip, lr, lsr #20
    orr r4, r4, lr, lsr #20
    b _L200cb60
_L200cd20:
    adds r0, r0, r2
    adcs r1, r1, r3
    blo _L200cd40
    add ip, ip, #1
    and r4, r0, #1
    movs r1, r1, rrx
    mov r0, r0, rrx
    orr r0, r0, r4
_L200cd40:
    cmp r1, #0
    subges ip, ip, #1
    movs r2, r0, lsl #0x15
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, ip, lsl #20
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    tst r2, #0x80000000
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqfd sp!, {r4, lr}
    bxeq lr
_L200cd84:
    mov r1, r3
    mov r0, r2
    ldmia sp!, {r4, lr}
    bx lr
_L200cd94:
    cmp r1, #0
    subges ip, ip, #1
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, ip, lsl #20
    ldmia sp!, {r4, lr}
    bx lr
_L200cdb8:
    ldr r1, =0x7ff00000
    orr r1, lr, r1
    mov r0, #0
    ldmia sp!, {r4, lr}
    bx lr
_L200cdcc:
    mov r1, r3
_L200cdd0:
    mvn r0, #0
    bic r1, r0, #0x80000000
    ldmia sp!, {r4, lr}
    bx lr
    mvn r0, #0
    bic r1, r0, #0x80000000
    ldmia sp!, {r4, lr}
    bx lr
_L200cdf0:
    cmp ip, #0x800
    movge lr, #0x80000000
    movlt lr, #0
    ldr r1, =0x7ff00000
    orr r1, lr, r1
    mov r0, #0
    ldmia sp!, {r4, lr}
    bx lr
}
// rom: 0x0200ce14 func_0200ce14
asm void func_0200ce14(void)
{
    dcd 0xe0211003
    dcd 0xe0213003
    dcd 0xe0211003
    dcd 0xe0200002
    dcd 0xe0202002
    dcd 0xe0200002
}

// rom: 0x0200ce2c _dsub
asm u64 _dsub(u32 aLo, u32 aHi, u32 bLo, u32 bHi)
{
    stmfd sp!, {r4, lr}
    eors ip, r1, r3
    eormi r3, r3, #0x80000000
    bmi func_0200cb0c
    subs ip, r0, r2
    sbcs lr, r1, r3
    bhs _L200ce5c
    eor lr, lr, #0x80000000
    adds r2, r2, ip
    adc r3, r3, lr
    subs r0, r0, ip
    sbc r1, r1, lr
_L200ce5c:
    mov lr, #0x80000000
    mov ip, r1, lsr #0x14
    orr r1, lr, r1, lsl #11
    orr r1, r1, r0, lsr #21
    mov r0, r0, lsl #0xb
    movs r4, ip, lsl #0x15
    cmnne r4, #0x200000
    beq _L200d060
    mov r4, r3, lsr #0x14
    orr r3, lr, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs lr, r4, lsl #0x15
    beq _L200d0a8
_L200ce94:
    subs r4, ip, r4
    beq _L200cf3c
    cmp r4, #0x20
    ble _L200ced0
    cmp r4, #0x38
    movge r4, #0x3f
    sub r4, r4, #0x20
    rsb lr, r4, #0x20
    orrs lr, r2, r3, lsl lr
    mov r2, r3, lsr r4
    orrne r2, r2, #1
    subs r0, r0, r2
    sbcs r1, r1, #0
    bmi _L200cef8
    b _L200cfe8
_L200ced0:
    rsb lr, r4, #0x20
    movs lr, r2, lsl lr
    rsb lr, r4, #0x20
    mov r2, r2, lsr r4
    orr r2, r2, r3, lsl lr
    mov r3, r3, lsr r4
    orrne r2, r2, #1
    subs r0, r0, r2
    sbcs r1, r1, r3
    bpl _L200cfe8
_L200cef8:
    movs r2, r0, lsl #0x15
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    mov r1, r1, lsr #0xc
    orr r1, r1, ip, lsl #20
    tst r2, #0x80000000
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    adds r0, r0, #1
    adc r1, r1, #0
    ldmia sp!, {r4, lr}
    bx lr
_L200cf3c:
    subs r0, r0, r2
    sbc r1, r1, r3
    orrs lr, r1, r0
    beq _L200d1cc
    mov lr, ip, lsl #0x14
    and lr, lr, #0x80000000
    bic ip, ip, #0x800
    cmp r1, #0
    bmi _L200cfc4
    bne _L200cf74
    sub ip, ip, #0x20
    movs r1, r0
    mov r0, #0
    bmi _L200cf90
_L200cf74:
    clz r4, r1
    movs r1, r1, lsl r4
    rsb r4, r4, #0x20
    orr r1, r1, r0, lsr r4
    rsb r4, r4, #0x20
    mov r0, r0, lsl r4
    sub ip, ip, r4
_L200cf90:
    cmp ip, #0
    bgt _L200cfcc
    rsb ip, ip, #0xc
    cmp ip, #0x20
    movge r0, r1
    movge r1, #0
    subge ip, ip, #0x20
    rsb r4, ip, #0x20
    mov r0, r0, lsr ip
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr ip
    ldmia sp!, {r4, lr}
    bx lr
_L200cfc4:
    cmp r1, #0
    subges ip, ip, #1
_L200cfcc:
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, ip, lsl #20
    ldmia sp!, {r4, lr}
    bx lr
_L200cfe8:
    mov lr, ip, lsl #0x14
    and lr, lr, #0x80000000
    bic ip, ip, #0x800
    cmp r1, #0
    bne _L200d00c
    sub ip, ip, #0x20
    movs r1, r0
    mov r0, #0
    bmi _L200d028
_L200d00c:
    clz r4, r1
    movs r1, r1, lsl r4
    rsb r4, r4, #0x20
    orr r1, r1, r0, lsr r4
    rsb r4, r4, #0x20
    mov r0, r0, lsl r4
    sub ip, ip, r4
_L200d028:
    cmp ip, #0
    orrgt ip, ip, lr, lsr #20
    bgt _L200cef8
    rsb ip, ip, #0xc
    cmp ip, #0x20
    movge r0, r1
    movge r1, #0
    subge ip, ip, #0x20
    rsb r4, ip, #0x20
    mov r0, r0, lsr ip
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr ip
    ldmia sp!, {r4, lr}
    bx lr
_L200d060:
    cmp ip, #0x800
    movge lr, #0x80000000
    movlt lr, #0
    bics ip, ip, #0x800
    beq _L200d0cc
    orrs r4, r0, r1, lsl #1
    bne _L200d1a8
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r4, r4, lsl #0x15
    beq _L200d194
    cmn r4, #0x200000
    bne _L200d194
    orrs r4, r2, r3, lsl #1
    beq _L200d1bc
    b _L200d1a8
_L200d0a8:
    cmp r4, #0x800
    movge lr, #0x80000000
    movlt lr, #0
    bic ip, ip, #0x800
    bics r4, r4, #0x800
    beq _L200d144
    orrs r4, r2, r3, lsl #1
    bne _L200d1a8
    b _L200d194
_L200d0cc:
    orrs r4, r0, r1, lsl #1
    beq _L200d10c
    mov ip, #1
    bic r1, r1, #0x80000000
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r4, r4, lsl #0x15
    cmnne r4, #0x200000
    mov r4, r4, lsr #0x15
    orr r4, r4, lr, lsr #20
    beq _L200d0a8
    orr r3, r3, #0x80000000
    orr ip, ip, lr, lsr #20
    b _L200ce94
_L200d10c:
    mov ip, r3, lsr #0x14
    mov r1, r3, lsl #0xb
    orr r1, r1, r2, lsr #21
    mov r0, r2, lsl #0xb
    movs r4, ip, lsl #0x15
    beq _L200d138
    cmn r4, #0x200000
    bne _L200d160
    orrs r4, r0, r1, lsl #1
    bne _L200d1ac
    b _L200d194
_L200d138:
    orrs r4, r0, r1, lsl #1
    beq _L200d1cc
    b _L200d160
_L200d144:
    orrs r4, r2, r3, lsl #1
    beq _L200d170
    mov r4, #1
    bic r3, r3, #0x80000000
    orr ip, ip, lr, lsr #20
    orr r4, r4, lr, lsr #20
    b _L200ce94
_L200d160:
    mov r1, r3
    mov r0, r2
    ldmia sp!, {r4, lr}
    bx lr
_L200d170:
    cmp r1, #0
    subges ip, ip, #1
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, ip, lsl #20
    ldmia sp!, {r4, lr}
    bx lr
_L200d194:
    ldr r1, =0x7ff00000
    orr r1, lr, r1
    mov r0, #0
    ldmia sp!, {r4, lr}
    bx lr
_L200d1a8:
    mov r1, r3
_L200d1ac:
    mvn r0, #0
    bic r1, r0, #0x80000000
    ldmia sp!, {r4, lr}
    bx lr
_L200d1bc:
    mvn r0, #0
    bic r1, r0, #0x80000000
    ldmia sp!, {r4, lr}
    bx lr
_L200d1cc:
    mov r1, #0
    mov r0, #0
    ldmia sp!, {r4, lr}
    bx lr
}
// rom: 0x200d1e0 _dmul
asm void _dmul(void)
{
    stmfd sp!, {r4, r5, r6, r7, lr}
    eor lr, r1, r3
    and lr, lr, #0x80000000
    mov ip, r1, lsr #0x14
    mov r1, r1, lsl #0xb
    orr r1, r1, r0, lsr #21
    mov r0, r0, lsl #0xb
    movs r6, ip, lsl #0x15
    cmnne r6, #0x200000
    beq _L200d2e8
    orr r1, r1, #0x80000000
    bic ip, ip, #0x800
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r5, r4, lsl #0x15
    cmnne r5, #0x200000
    beq _L200d330
    orr r3, r3, #0x80000000
    bic r4, r4, #0x800
_L200d234:
    add ip, r4, ip
    umull r5, r4, r0, r2
    umull r7, r6, r0, r3
    adds r4, r7, r4
    adc r6, r6, #0
    umull r7, r0, r1, r2
    adds r4, r7, r4
    adcs r0, r0, r6
    umull r7, r2, r1, r3
    adc r1, r2, #0
    adds r0, r0, r7
    adc r1, r1, #0
    orrs r4, r4, r5
    orrne r0, r0, #1
    cmp r1, #0
    blt _L200d280
    sub ip, ip, #1
    adds r0, r0, r0
    adc r1, r1, r1
_L200d280:
    add ip, ip, #2
    subs ip, ip, #0x400
    bmi _L200d41c
    beq _L200d41c
    mov r6, ip, lsl #0x14
    cmn r6, #0x100000
    bmi _L200d51c
    movs r2, r0, lsl #0x15
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, ip, lsl #20
    ldmeqfd sp!, {r4, r5, r6, r7, lr}
    bxeq lr
    tst r2, #0x80000000
    ldmeqfd sp!, {r4, r5, r6, r7, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqfd sp!, {r4, r5, r6, r7, lr}
    bxeq lr
    adds r0, r0, #1
    adc r1, r1, #0
    ldmia sp!, {r4, r5, r6, r7, lr}
    bx lr
_L200d2e8:
    bics ip, ip, #0x800
    beq _L200d344
    orrs r6, r0, r1, lsl #1
    bne _L200d4d0
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r5, r4, lsl #0x15
    beq _L200d324
    cmn r5, #0x200000
    bne _L200d4bc
    orrs r5, r2, r3, lsl #1
    beq _L200d4bc
    b _L200d4d0
_L200d324:
    orrs r5, r3, r2
    beq _L200d4e4
    b _L200d4bc
_L200d330:
    bics r4, r4, #0x800
    beq _L200d3d8
    orrs r6, r2, r3, lsl #1
    bne _L200d4d0
    b _L200d4bc
_L200d344:
    orrs r6, r0, r1, lsl #1
    beq _L200d3ac
    mov ip, #1
    cmp r1, #0
    bne _L200d368
    sub ip, ip, #0x20
    movs r1, r0
    mov r0, #0
    bmi _L200d384
_L200d368:
    clz r6, r1
    movs r1, r1, lsl r6
    rsb r6, r6, #0x20
    orr r1, r1, r0, lsr r6
    rsb r6, r6, #0x20
    mov r0, r0, lsl r6
    sub ip, ip, r6
_L200d384:
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r5, r4, lsl #0x15
    cmnne r5, #0x200000
    beq _L200d330
    orr r3, r3, #0x80000000
    bic r4, r4, #0x800
    b _L200d234
_L200d3ac:
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r5, r4, lsl #0x15
    beq _L200d530
    cmn r5, #0x200000
    bne _L200d530
    orrs r6, r2, r3, lsl #1
    beq _L200d4e4
    b _L200d4d0
_L200d3d8:
    orrs r5, r2, r3, lsl #1
    beq _L200d530
    mov r4, #1
    cmp r3, #0
    bne _L200d3fc
    sub r4, r4, #0x20
    movs r3, r2
    mov r2, #0
    bmi _L200d234
_L200d3fc:
    clz r6, r3
    movs r3, r3, lsl r6
    rsb r6, r6, #0x20
    orr r3, r3, r2, lsr r6
    rsb r6, r6, #0x20
    mov r2, r2, lsl r6
    sub r4, r4, r6
    b _L200d234
_L200d41c:
    cmn ip, #0x34
    beq _L200d4b4
    bmi _L200d50c
    mov r2, r1
    mov r3, r0
    add r4, ip, #0x34
    cmp r4, #0x20
    movge r2, r3
    movge r3, #0
    subge r4, r4, #0x20
    rsb r5, r4, #0x20
    mov r2, r2, lsl r4
    orr r2, r2, r3, lsr r5
    movs r3, r3, lsl r4
    orrne r2, r2, #1
    rsb ip, ip, #0xc
    cmp ip, #0x20
    movge r0, r1
    movge r1, #0
    subge ip, ip, #0x20
    rsb r4, ip, #0x20
    mov r0, r0, lsr ip
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr ip
    cmp r2, #0
    ldmeqfd sp!, {r4, r5, r6, r7, lr}
    bxeq lr
    tst r2, #0x80000000
    ldmeqfd sp!, {r4, r5, r6, r7, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqfd sp!, {r4, r5, r6, r7, lr}
    bxeq lr
    adds r0, r0, #1
    adc r1, r1, #0
    ldmia sp!, {r4, r5, r6, r7, lr}
    bx lr
_L200d4b4:
    orr r0, r0, r1, lsl #1
    b _L200d4f4
_L200d4bc:
    ldr r1, =0x7ff00000
    orr r1, lr, r1
    mov r0, #0
    ldmia sp!, {r4, r5, r6, r7, lr}
    bx lr
_L200d4d0:
    mov r1, r3
    mvn r0, #0
    bic r1, r0, #0x80000000
    ldmia sp!, {r4, r5, r6, r7, lr}
    bx lr
_L200d4e4:
    mvn r0, #0
    bic r1, r0, #0x80000000
    ldmia sp!, {r4, r5, r6, r7, lr}
    bx lr
_L200d4f4:
    movs r2, r0
    mov r1, lr
    mov r0, #0
    addne r0, r0, #1
    ldmia sp!, {r4, r5, r6, r7, lr}
    bx lr
_L200d50c:
    mov r1, lr
    mov r0, #0
    ldmia sp!, {r4, r5, r6, r7, lr}
    bx lr
_L200d51c:
    ldr r1, =0x7ff00000
    orr r1, lr, r1
    mov r0, #0
    ldmia sp!, {r4, r5, r6, r7, lr}
    bx lr
_L200d530:
    mov r1, lr
    mov r0, #0
    ldmia sp!, {r4, r5, r6, r7, lr}
    bx lr
}
extern "C" {

// 0x0200d544, 156 bytes.  a < b.  Returns 0/1 in r0 and the N flag in CPSR_f.
// rom: 0x0200d544 _dls
__declspec(noreturn) void _dls(f64 a, f64 b) {
    u32 t;
    __asm {
        mov   ip, #0x200000
        cmn   ip, r1, lsl #1
        bcs   L_a_special
        cmn   ip, r3, lsl #1
        bcs   L_b_special
    }
    for (;;) {
        __asm {
        L_both_pos:
            orrs  ip, r3, r1
            bmi   L_sign_split
            cmp   r1, r3
            cmpeq r0, r2
            movcc r0, #1
            movcs r0, #0
            bx    lr
        L_false:
            mov   r0, #0
            mrs   ip, CPSR
            orr   ip, ip, #0x20000000
            msr   CPSR_f, ip
            bx    lr
        L_sign_split:
            orr   ip, r0, ip, lsl #1
            orrs  ip, ip, r2
            moveq r0, #0
            bne   L_sign_split2
            mrs   ip, CPSR
            orr   ip, ip, #0x20000000
            msr   CPSR_f, ip
            bxeq  lr
        L_sign_split2:
            cmp   r3, r1
            cmpeq r2, r0
            movcc r0, #1
            movcs r0, #0
            bx    lr
        L_a_special:
            bne   L_false
            cmp   r0, #0
            bhi   L_false
            cmn   ip, r3, lsl #1
            bcc   L_both_pos
        L_b_special:
            bne   L_false
            cmp   r2, #0
            bhi   L_false
        }
    }
}

// 0x0200d5e0, 140 bytes.  a == b.  The same routine with the sense flipped: 0 where _dls
// has 1, `bic` where _dls has `orr`, and `moveq`/`movne` where _dls has `movcc`/`movcs`.
// The sign-split path is where the two stop being symmetric: equal signs fall out on the
// `moveq r0,#1 / bxeq lr` pair, and only a real sign difference reaches the second
// compare, which is why _deq is 16 bytes shorter than _dls.
// rom: 0x0200d5e0 _deq
__declspec(noreturn) void _deq(f64 a, f64 b) {
    u32 t;
    __asm {
        mov   ip, #0x200000
        cmn   ip, r1, lsl #1
        bcs   L_a_special
        cmn   ip, r3, lsl #1
        bcs   L_b_special
    }
    for (;;) {
        __asm {
        L_both_pos:
            orrs  ip, r3, r1
            bmi   L_sign_split
            cmp   r1, r3
            cmpeq r0, r2
            moveq r0, #1
            movne r0, #0
            bx    lr
        L_false:
            mov   r0, #0
            mrs   ip, CPSR
            bic   ip, ip, #0x40000000
            msr   CPSR_f, ip
            bx    lr
        L_sign_split:
            orr   ip, r0, ip, lsl #1
            orrs  ip, ip, r2
            moveq r0, #1
            bxeq  lr
        L_sign_split2:
            cmp   r3, r1
            cmpeq r2, r0
            moveq r0, #1
            movne r0, #0
            bx    lr
        L_a_special:
            bne   L_false
            cmp   r0, #0
            bhi   L_false
            cmn   ip, r3, lsl #1
            bcc   L_both_pos
        L_b_special:
            bne   L_false
            cmp   r2, #0
            bhi   L_false
        }
    }
}

// 0x0200d66c, 140 bytes.  a != b.  _deq with every result inverted, including the
// sign-split `moveq r0,#0 / bxeq lr` pair and the `mov r0,#1` in the false path.
// rom: 0x0200d66c _dneq
__declspec(noreturn) void _dneq(f64 a, f64 b) {
    u32 t;
    __asm {
        mov   ip, #0x200000
        cmn   ip, r1, lsl #1
        bcs   L_a_special
        cmn   ip, r3, lsl #1
        bcs   L_b_special
    }
    for (;;) {
        __asm {
        L_both_pos:
            orrs  ip, r3, r1
            bmi   L_sign_split
            cmp   r1, r3
            cmpeq r0, r2
            movne r0, #1
            moveq r0, #0
            bx    lr
        L_false:
            mov   r0, #1
            mrs   ip, CPSR
            bic   ip, ip, #0x40000000
            msr   CPSR_f, ip
            bx    lr
        L_sign_split:
            orr   ip, r0, ip, lsl #1
            orrs  ip, ip, r2
            moveq r0, #0
            bxeq  lr
        L_sign_split2:
            cmp   r3, r1
            cmpeq r2, r0
            movne r0, #1
            moveq r0, #0
            bx    lr
        L_a_special:
            bne   L_false
            cmp   r0, #0
            bhi   L_false
            cmn   ip, r3, lsl #1
            bcc   L_both_pos
        L_b_special:
            bne   L_false
            cmp   r2, #0
            bhi   L_false
        }
    }
}

}  // extern "C"
// rom: 0x200d6f8 _ffltu
//
// The `bmi` arm is dead for any non-negative input: it skips the clz normalisation and leaves the
// exponent at 158, which is not the exponent a normalised value of this shape carries.  The
// unsigned contract is what keeps that arm unreachable.
asm u32 _ffltu(u32 x)
{
    cmp r0, #0
    bxeq lr
    mov r3, #0x9e
    bmi _L200d714
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
_L200d714:
    ands r2, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bxeq lr
    tst r2, #0x80
    bxeq lr
    ands r1, r2, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
}
// rom: 0x0200d740 _ll_mod
asm u64 _ll_mod(u64 a, u64 d)
{
    stmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    mov r4, r1
    orr r4, r4, #1
    b _L200d760
    stmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    eor r4, r1, r3
    mov r4, r4, asr #1
    mov r4, r4, lsl #1
_L200d760:
    orrs r5, r3, r2
    bne _L200d770
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
_L200d770:
    mov r5, r0, lsr #0x1f
    add r5, r5, r1
    mov r6, r2, lsr #0x1f
    add r6, r6, r3
    orrs r6, r5, r6
    bne _L200d7a4
    mov r1, r2
    bl a5_alloc
    ands r4, r4, #1
    movne r0, r1
    mov r1, r0, asr #0x1f
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
_L200d7a4:
    cmp r1, #0
    bge _L200d7b4
    rsbs r0, r0, #0
    rsc r1, r1, #0
_L200d7b4:
    cmp r3, #0
    bge _L200d7c4
    rsbs r2, r2, #0
    rsc r3, r3, #0
_L200d7c4:
    orrs r5, r1, r0
    beq _L200d8e8
    mov r5, #0
    mov r6, #1
    cmp r3, #0
    bmi _L200d7f0
_L200d7dc:
    add r5, r5, #1
    adds r2, r2, r2
    adcs r3, r3, r3
    bpl _L200d7dc
    add r6, r6, r5
_L200d7f0:
    cmp r1, #0
    blt _L200d810
_L200d7f8:
    cmp r6, #1
    beq _L200d810
    sub r6, r6, #1
    adds r0, r0, r0
    adcs r1, r1, r1
    bpl _L200d7f8
_L200d810:
    mov r7, #0
    mov ip, #0
    mov r11, #0
    b _L200d838
_L200d820:
    orr ip, ip, #1
    subs r6, r6, #1
    beq _L200d890
    adds r0, r0, r0
    adcs r1, r1, r1
    adcs r7, r7, r7
_L200d838:
    subs r0, r0, r2
    sbcs r1, r1, r3
    sbcs r7, r7, #0
    adds ip, ip, ip
    adc r11, r11, r11
    cmp r7, #0
    bge _L200d820
_L200d854:
    subs r6, r6, #1
    beq _L200d888
    adds r0, r0, r0
    adcs r1, r1, r1
    adc r7, r7, r7
    adds r0, r0, r2
    adcs r1, r1, r3
    adc r7, r7, #0
    adds ip, ip, ip
    adc r11, r11, r11
    cmp r7, #0
    bge _L200d820
    b _L200d854
_L200d888:
    adds r0, r0, r2
    adc r1, r1, r3
_L200d890:
    ands r7, r4, #1
    moveq r0, ip
    moveq r1, r11
    beq _L200d8c8
    subs r7, r5, #0x20
    movge r0, r1, lsr r7
    bge _L200d8ec
    rsb r7, r5, #0x20
    mov r0, r0, lsr r5
    orr r0, r0, r1, lsl r7
    mov r1, r1, lsr r5
    b _L200d8c8
    mov r0, r1, lsr r7
    mov r1, #0
_L200d8c8:
    cmp r4, #0
    blt _L200d8d8
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
_L200d8d8:
    rsbs r0, r0, #0
    rsc r1, r1, #0
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
_L200d8e8:
    mov r0, #0
_L200d8ec:
    mov r1, #0
    cmp r4, #0
    blt _L200d8d8
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
}
// rom: 0x200d900 _ll_udiv
//
// The fast path fires when the dividend's low word is zero and the divisor fits in 32 bits; the
// whole quotient is then the 32-bit divider's high word, which is why the return is rebuilt from
// `q >> 32` and shifted back up (`movne r0, r1 / mov r1, #0`).
asm u64 _ll_udiv(u64 a, u64 d)
{
    stmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    mov r4, #0
    b _L200d914
    stmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    mov r4, #1
_L200d914:
    orrs r5, r3, r2
    bne _L200d924
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
_L200d924:
    orrs r5, r1, r3
    bne func_0200d7c4
    mov r1, r2
    bl L_0200db5c
    cmp r4, #0
    movne r0, r1
    mov r1, #0
    ldmia sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
}
// rom: 0x0200d948 _s32_div_f
asm u64 _s32_div_f(s32 n, s32 d)
{
    eor ip, r0, r1
    and ip, ip, #0x80000000
    cmp r0, #0
    rsblt r0, r0, #0
    addlt ip, ip, #1
    cmp r1, #0
    rsblt r1, r1, #0
    beq _L200db40
    cmp r0, r1
    movlo r1, r0
    movlo r0, #0
    blo _L200db40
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
_L200db40:
    ands r3, ip, #0x80000000
    rsbne r0, r0, #0
    ands r3, ip, #1
    rsbne r1, r1, #0
    bx lr
}
// rom: 0x0200db54 _u32_div_f
asm u64 _u32_div_f(u32 n, u32 d)
{
    cmp r1, #0
    bxeq lr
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
// rom: 0x200dd38 _ffixu
//
// The `goto` to one shared failure return is load-bearing: written as `if (sh < 0) return -1;`
// mwcc if-converts the guard into `submi r0,r2,#159` plus a predicated lslpl/orrpl/lsrpl triple,
// where the ROM branches once to a trailing `mvn r0,#0 / bx lr`.
asm s32 _ffixu(u32 x)
{
    tst r0, #0x80000000
    bne _L200dd5c
    mov r1, #0x9e
    subs r1, r1, r0, lsr #23
    blt _L200dd70
    mov r2, r0, lsl #8
    orr r0, r2, #0x80000000
    mov r0, r0, lsr r1
    bx lr
_L200dd5c:
    mov r2, #0xff000000
    cmp r2, r0, lsl #1
    movhs r0, #0
    mvnlo r0, #0
    bx lr
_L200dd70:
    mvn r0, #0
    bx lr
}
// rom: 0x200dd78 _ll_ufrom_d
//
// The argument arrives in r0:r1; taking it as the two words is what keeps them in registers.
// Declaring it `double`, or a two-word struct by value, forces mwcc to spill the halves to the
// stack before it can do the bit arithmetic - measured at 172 bytes against 148 for the word
// pair, with a `push {r0,r1,r2,r3}` and stack reloads the ROM does not have.
//
// e is 1086 - (hi >> 20): how far the significand still has to move to become a 64-bit fraction.
// e < 0 means the value is already past the window (saturate high), e >= 64 means it has not
// entered it yet (saturate low).
asm u64 _ll_ufrom_d(u32 lo, u32 hi)
{
    tst r1, #0x80000000
    bne _L200dddc
    ldr r2, =0x43e
    subs r2, r2, r1, lsr #20
    blt _L200ddf4
    cmp r2, #0x40
    bge _L200ddd0
    mov ip, r1, lsl #0xb
    orr ip, ip, #0x80000000
    orr ip, ip, r0, lsr #21
    cmp r2, #0x20
    ble _L200ddb8
    sub r2, r2, #0x20
    mov r1, #0
    mov r0, ip, lsr r2
    bx lr
_L200ddb8:
    mov r3, r0, lsl #0xb
    mov r1, ip, lsr r2
    mov r0, r3, lsr r2
    rsb r2, r2, #0x20
    orr r0, r0, ip, lsl r2
    bx lr
_L200ddd0:
    mov r1, #0
    mov r0, #0
    bx lr
_L200dddc:
    cmn r1, #0x100000
    cmpeq r0, #0
    bhi _L200ddf4
    mov r1, #0
    mov r0, #0
    bx lr
_L200ddf4:
    mvn r1, #0
    mvn r0, #0
    bx lr
}
