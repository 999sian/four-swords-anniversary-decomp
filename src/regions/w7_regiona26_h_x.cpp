#include "regiona26.h"

struct A26HNode {
 u8 pad00[0x14];
 u8 f14;
 u8 pad15[2];
 u8 f17;
 u8 pad19[3];
 u32 f1c;
 u8 pad20[0x0a];
 u8 f2a;
 u8 pad2b[3];
 u8 f2e;
 u8 pad2f[0x19];
 u32 f48;
};

#define A26H_CB_D020 0x020D0210u

extern "C" void a26h_hook(...);
extern "C" void Obj_Commit(...);
extern "C" void GetGlobalContext(...);
extern "C" void _Z11Game_IsBusyv(...);
extern "C" void WmManager_instance(...);
extern "C" void En_fxTable(...);
extern "C" void func_02050390(...);
extern "C" void En_flags(...);
extern "C" void L_02084a20(...);
extern "C" void func_02025d9c(...);
extern "C" void L_0208ae78(...);
extern "C" void Rand32(...);
extern "C" void Obj_SetTile(...);
// rom: 0x0202e970 Node_ArmDraw
void Node_ArmDraw(A26HNode* n)
{
    n->f1c = n->f1c & ~3u;
    n->f1c = n->f1c | 1u;
    n->f1c = n->f1c & ~0xc000u;
    n->f1c = n->f1c | 0x4000u;
    n->f2e = 2;
    n->f48 = A26H_CB_D020;
    n->f2a = 0;
    a26h_hook(n);
    n->f14 = n->f14 + 1;
    n->f17 = 0x3c;
}
// rom: 0x0202fe98 func_0202fe98
extern "C" asm void func_0202fe98(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r5, r0
    bl Obj_Commit
    ldrb r1, [r5, #0x29]
    mov r4, #0
    ldr r0, [r5, #0x58]
    and r1, r1, #3
    sub r1, r1, #1
    mov r1, r1, lsl #0x18
    mov r3, r1, asr #0x18
    mov r1, r5
    mov r2, r4
    mov r3, r3, lsl #0x10
    bl func_02050390
    ldrsh r0, [r5, #0x3a]
    sub r0, r0, #4
    strh r0, [r5, #0x3a]
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    bne _L202ff10
    bl WmManager_instance
    ldrb r2, [r0]
    mov r0, #0x94
    ldr r1, =En_fxTable
    smulbb r0, r2, r0
    ldr r2, [r5, #0x58]
    ldr r0, [r1, r0]
    cmp r2, r0
    strneh r4, [r5, #0x70]
_L202ff10:
    ldr r1, [r5, #0x58]
    mov r0, #0x94
    ldrb r3, [r1, #0xa]
    ldr r1, =0x212ceec
    smulbb r2, r3, r0
    ldrb r0, [r1, r2]
    cmp r0, #0
    beq _L202ff3c
    mov r0, r5
    bl L_02084a20
    ldmia sp!, {r3, r4, r5, pc}
_L202ff3c:
    ldr r0, =En_flags
    ldrh r0, [r0, r2]
    tst r0, #1
    ldmnefd sp!, {r3, r4, r5, pc}
    ldr r0, =0x212c58c
    mov r1, r3, lsl #1
    ldrh r0, [r0, r1]
    ldr r1, [r5, #0x58]
    mov r4, #0
    cmp r0, #0
    ldrneh r0, [r5, #0x70]
    subne r0, r0, #1
    strneh r0, [r5, #0x70]
    ldrb r0, [r1, #0x14]
    cmp r0, #3
    cmpne r0, #2
    beq _L202ffac
    ldrb r2, [r1, #0xa]
    mov r0, #0x94
    ldr r1, =0x212ced6
    smulbb r2, r2, r0
    ldrb r0, [r1, r2]
    cmp r0, #0
    bne _L202ffac
    ldr r0, =En_flags
    ldrh r0, [r0, r2]
    tst r0, #0xc80
    beq _L202ffb8
_L202ffac:
    mov r0, #0
    strh r0, [r5, #0x70]
    mov r4, #1
_L202ffb8:
    ldrh r0, [r5, #0x70]
    cmp r0, #0
    beq _L203000c
    ldrh r0, [r5, #0x72]
    sub r0, r0, #1
    strh r0, [r5, #0x72]
    ldrh r0, [r5, #0x72]
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    mov r2, #0x78
    ldr r0, [r5, #0x58]
    sub r1, r2, #0x7c
    strh r2, [r5, #0x72]
    bl func_02025d9c
    ldr r0, [r5, #0x58]
    mov r1, #0x10
    strb r1, [r0, #0x3d]
    ldr r0, [r5, #0x58]
    mov r1, #0xa4
    strb r1, [r0, #0x41]
    ldmia sp!, {r3, r4, r5, pc}
_L203000c:
    ldrh r0, [r5, #0x50]
    ldr r2, =0x21ff
    mov lr, #3
    orr r1, r0, #0xc000
    mov ip, #0x2d
    mov r3, #0x60
    mov r0, r5
    strb lr, [r5, #0x14]
    strb ip, [r5, #0x18]
    str r3, [r5, #0xc]
    strh r2, [r5, #0x5c]
    strh r1, [r5, #0x50]
    bl L_0208ae78
    bl Rand32
    and r0, r0, #0x1f
    eor r2, r0, #0x10
    and r0, r2, #0xff
    mov r1, r0, asr #4
    strb r2, [r5, #0x3e]
    strb r0, [r5, #0x2b]
    strb r1, [r5, #0x2a]
    cmp r4, #0
    beq _L2030078
    mov r0, r5
    and r1, r1, #0xff
    bl Obj_SetTile
    ldmia sp!, {r3, r4, r5, pc}
_L2030078:
    add r1, r1, #4
    mov r3, #0xf4
    mov r2, #0x10
    mov r0, r5
    and r1, r1, #0xff
    strb r3, [r5, #0x3d]
    strb r2, [r5, #0x42]
    bl Obj_SetTile
    ldmia sp!, {r3, r4, r5, pc}
}
