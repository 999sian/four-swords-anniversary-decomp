// Cluster 0x02099fd8..0x0209a2e0 - the Four Swords path "solver" record set.
//
// See src/regions/s14_solver.h for the object map.

// rom: 0x02099fd8 Rec_Set
// rom: 0x0209a008 Rec_Same
// rom: 0x0209a02c Solver_ClearAll
// rom: 0x0209a084 Solver_Step
// rom: 0x0209a2e0 Solver_Step1
// rom: 0x0209a330 Solver_Query0
// rom: 0x0209a358 Solver_Query1
// rom: 0x0209a39c Solver_Query3
// rom: 0x0209a3c4 Solver_Dist
// rom: 0x0209a480 Solver_Walk
// rom: 0x0209a598 Solver_Adj
#define EXTERN_C_DECL extern "C"

#include "s14_solver.h"

extern "C" void func_0209a008(...);

extern "C" void func_0209a598(...);
extern "C" void func_02099fd8(...);

void Rec_Set(SolverRec* p, const u32* a, const u32* b, s32 v, s32 w, s32 x, s32 y)
{
    p->f04 = *a;
    p->f08 = *b;
    p->f00 = v;
    p->f0c = w;
    p->f10 = x;
    p->f14 = y;
}

s32 Rec_Same(SolverRec* p, u32* a, u32* b) {
    return !(p->f04 == *a && p->f08 == *b);
}

Solver* Solver_ClearAll(Solver* s) {
    SolverRec* e = (SolverRec*)((u8*)s->recs + 0xC00);
    SolverRec* r = s->recs;
    do {
        func_02099fa4(r);
        r = (SolverRec*)((u8*)r + 24);
    } while (r < e);
    func_0209a060(s);
    return s;
}

Vec2 Solver_Query0(Solver* s) {
    return Solver_Dist(s, s->f00);
}

Vec2 Solver_Query1(Solver* s) {
    s32 i = s->f00;
    if (s->f01 != s->f00) {
        i = ((i + 1) % 128) & 0xFF;
    }
    return Solver_Dist(s, i);
}

Vec2 Solver_Query3(Solver* s) {
    return Solver_Dist(s, s->f03);
}

Vec2 Solver_Dist(Solver* s, s32 i) {
    RecW* r = (RecW*)((u8*)s + 24 * i);
    Vec2 v;
    v.x = r->x;
    v.y = r->y;
    s32 ax = s->f08;
    s32 ay = s->f0c;
    if (s->f01 != i) {
        s32 j = ((i + 1) % 128) & 0xFF;
        for (;;) {
            r = (RecW*)((u8*)s + 24 * j);
            ax += r->ax;
            ay += r->ay;
            if (j == s->f01) {
                break;
            }
            j = ((j + 1) % 128) & 0xFF;
        }
    }
    v.x = (s16)(v.x + (s16)(ax / 256));
    v.y = (s16)(v.y + (s16)(ay / 256));
    return v;
}

asm void Solver_Walk(Solver* s, s32 limit)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x18
    mov r10, r0
    ldrb r2, [r10]
    ldrb r8, [r10, #1]
    mov sb, r1
    strb r2, [r10, #3]
    cmp r8, r2
    bne _L209a4b0
    bl func_0209a598
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L209a4b0:
    mov r0, #0
    mov r11, #0x18
    str r0, [r10, #0xc04]
    add r7, sp, #0xc
    mov r6, r0
    add r5, sp, #0
    mov r4, r11
_L209a4cc:
    mla lr, r8, r11, r10
    ldr ip, [lr, #0x14]
    ldr r3, [lr, #0x18]
    add r8, r8, #0x7f
    str r6, [r7]
    str r6, [r7, #4]
    str r6, [r7, #8]
    ldr r2, [lr, #8]
    mov r0, r8, lsr #0x1f
    mov r1, r2, asr #3
    add r1, r2, r1, lsr #28
    mov r1, r1, asr #4
    rsb r2, r0, r8, lsl #25
    sub r1, r1, ip, lsl #4
    str r1, [sp, #0xc]
    ldr r1, [lr, #0xc]
    add r0, r0, r2, ror #25
    and r8, r0, #0xff
    mov r0, r1, asr #3
    add r0, r1, r0, lsr #28
    mov r0, r0, asr #4
    sub r0, r0, r3, lsl #4
    mla r1, r8, r4, r10
    str r0, [sp, #0x10]
    str r6, [r5]
    str r6, [r5, #4]
    str r6, [r5, #8]
    ldr r3, [r1, #8]
    mov r0, r7
    mov r2, r3, asr #3
    add r2, r3, r2, lsr #28
    mov r2, r2, asr #4
    str r2, [sp]
    ldr r3, [r1, #0xc]
    mov r1, r5
    mov r2, r3, asr #3
    add r2, r3, r2, lsr #28
    mov r2, r2, asr #4
    str r2, [sp, #4]
    bl func_02012bc0
    ldr r1, [r10, #0xc04]
    add r0, r1, r0
    str r0, [r10, #0xc04]
    cmp r0, sb, lsl #12
    bge _L209a58c
    ldrb r0, [r10]
    cmp r8, r0
    bne _L209a4cc
_L209a58c:
    strb r8, [r10]
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

void Solver_Adj(Solver* s) {
    Pt b = {0, 0, 0};
    RecV* p = (RecV*)((u8*)s + 24 * s->f00);
    b.x = p->x / 16;
    b.y = p->y / 16;
    Pt a = {0, 0, 0};
    p = (RecV*)((u8*)s + 24 * s->f01);
    a.x = p->x / 16;
    a.y = p->y / 16;
    s->f04 = func_02012bc0(&b, &a);
}

asm s32 Solver_Step(Solver* s, u32* a, u32* b, u32 c, s32 d, s32 e, s16 f, s16 g)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, lr}
    sub sp, sp, #0x2c
    mov sb, r0
    ldrb r0, [sb, #2]
    mov r8, r1
    mov r7, r2
    mov r6, r3
    cmp r0, #0
    beq _L209a29c
    ldrb r3, [sb, #1]
    add r0, sb, #4
    mov r4, #0x18
    mla r0, r3, r4, r0
    bl func_0209a008
    cmp r0, #0
    beq _L209a290
    ldr r1, [r8]
    ldr r0, [r7]
    str r1, [sp, #0x10]
    str r0, [sp, #0xc]
    ldrsh r2, [sp, #0x50]
    ldr r3, [sb, #0xc08]
    ldrsh r0, [sp, #0x54]
    add r3, r3, r2
    ldr r1, [sb, #0xc0c]
    str r3, [sb, #0xc08]
    add r2, r1, r0
    str r2, [sb, #0xc0c]
    ldr r1, [sp, #0x10]
    ldr r0, [sp, #0xc]
    sub r1, r1, r3, lsl #8
    sub r0, r0, r2, lsl #8
    str r1, [sp, #0x10]
    str r0, [sp, #0xc]
    ldrb r2, [sb, #1]
    add r0, sb, #4
    add r1, sp, #0x10
    mla r0, r2, r4, r0
    add r2, sp, #0xc
    bl func_0209a008
    cmp r0, #0
    beq _L209a284
    ldrb r5, [sb, #1]
    ldr r2, [sp, #0x48]
    add lr, sb, #4
    add r0, r5, #1
    and r0, r0, #0xff
    mov r1, r0, lsr #0x1f
    rsb r0, r1, r0, lsl #25
    add r0, r1, r0, ror #25
    strb r0, [sb, #1]
    str r2, [sp]
    ldr r0, [sb, #0xc08]
    mov r1, r8
    str r0, [sp, #4]
    ldr r0, [sb, #0xc0c]
    mov r2, r7
    str r0, [sp, #8]
    ldrb ip, [sb, #1]
    mov r3, r6
    mla r0, ip, r4, lr
    bl func_02099fd8
    ldrsh r0, [sp, #0x4c]
    ldr r1, [sb, #0xc04]
    cmp r1, r0, lsl #12
    bge _L209a224
    add r0, sp, #0x20
    mov r2, #0
    ldr r6, [r8]
    str r2, [r0]
    mov r1, r6, asr #3
    str r2, [r0, #4]
    str r2, [r0, #8]
    ldr r3, [sb, #0xc08]
    add r1, r6, r1, lsr #28
    mov r3, r3, lsl #4
    rsb r1, r3, r1, asr #4
    str r1, [sp, #0x20]
    ldr r7, [r7]
    mla r4, r5, r4, sb
    ldr r6, [sb, #0xc0c]
    add r1, sp, #0x14
    mov r3, r7, asr #3
    add r3, r7, r3, lsr #28
    mov r5, r6, lsl #4
    rsb r3, r5, r3, asr #4
    str r2, [r1]
    str r2, [r1, #4]
    str r2, [r1, #8]
    str r3, [sp, #0x24]
    ldr r3, [r4, #8]
    mov r2, r3, asr #3
    add r2, r3, r2, lsr #28
    mov r2, r2, asr #4
    str r2, [sp, #0x14]
    ldr r3, [r4, #0xc]
    mov r2, r3, asr #3
    add r2, r3, r2, lsr #28
    mov r2, r2, asr #4
    str r2, [sp, #0x18]
    bl func_02012bc0
    ldr r1, [sb, #0xc04]
    add r0, r1, r0
    str r0, [sb, #0xc04]
_L209a224:
    ldrb r0, [sb, #2]
    add r1, r0, #1
    and r0, r1, #0xff
    strb r1, [sb, #2]
    cmp r0, #0x80
    blo _L209a274
    ldrb r1, [sb, #1]
    ldrb r0, [sb]
    cmp r1, r0
    bne _L209a26c
    add r0, r0, #1
    and r0, r0, #0xff
    mov r1, r0, lsr #0x1f
    rsb r0, r1, r0, lsl #25
    add r1, r1, r0, ror #25
    and r0, r1, #0xff
    strb r1, [sb]
    strb r0, [sb, #3]
_L209a26c:
    mov r0, #0x80
    strb r0, [sb, #2]
_L209a274:
    mov r0, #0
    str r0, [sb, #0xc0c]
    str r0, [sb, #0xc08]
    b _L209a2d4
_L209a284:
    add sp, sp, #0x2c
    mov r0, #0
    ldmia sp!, {r4, r5, r6, r7, r8, sb, pc}
_L209a290:
    add sp, sp, #0x2c
    mov r0, #0
    ldmia sp!, {r4, r5, r6, r7, r8, sb, pc}
_L209a29c:
    ldr r0, [sp, #0x48]
    ldrsh r4, [sp, #0x50]
    str r0, [sp]
    ldrsh r0, [sp, #0x54]
    str r4, [sp, #4]
    add r5, sb, #4
    str r0, [sp, #8]
    ldrb r4, [sb, #1]
    mov r0, #0x18
    mla r0, r4, r0, r5
    bl func_02099fd8
    ldrb r0, [sb, #2]
    add r0, r0, #1
    strb r0, [sb, #2]
_L209a2d4:
    mov r0, #1
    add sp, sp, #0x2c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, pc}
}

s32 Solver_Step1(Solver* s, void* p, s32 a, s32 pad, s16 w2, s16 w3, s16 w4) {
    return Solver_Step(s, (u32*)((u8*)p + 48), (u32*)((u8*)p + 52), a, pad, w2, w3, w4);
}
