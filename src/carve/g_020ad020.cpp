struct LayerRecord { unsigned char payload[0x58]; };
struct SceneLayerOwner {
 unsigned char prefix[0x43c];
 LayerRecord layers[96];
 unsigned char layerCount;
 unsigned char selection;
};
#define EXTERN_C_DECL extern "C"

#include "region.h"

extern "C" void Node_Reset(...);

extern "C" void _Z15Main_AllocAlignji(...);

extern "C" void func_020ac428(...);

extern "C" void func_020ac594(...);

extern "C" void func_020ac64c(...);

extern "C" void func_020ac6b0(...);

extern "C" void func_020ac7dc(...);

extern "C" void NNSi_G2dInitPlttRefs(...);

extern "C" void NNSi_G2dInitPlttRefs2(...);

extern "C" void _Z21Subtask_ClearSlotUsedv(...);

extern "C" void _Z17Subtask_AllocSlotPi(...);
extern "C" void func_02012f54(...);

extern "C" void NNSi_G2dGetAnimSequenceByIdx(...);
extern "C" void GX_SetBankForSubBG(...);

extern "C" void NNS_G2dInitCellAnimation(...);
extern "C" void GX_SetBankForSubBGExtPltt(...);

extern "C" void func_020a3778(...);
extern "C" void* func_02013198(void);

extern "C" void MI_CpuFill8(void*, int, unsigned int);
extern "C" void GetGlobalContext(...);
extern "C" void func_02015b10(...);
extern "C" void Cls_02124af0_vf05(void*, unsigned char**);
extern "C" void Cls_02124af0_vf06(void*, unsigned char**);

extern "C" void func_020acbf4(void*, unsigned char);
extern "C" void Node_ClearChild(...);
extern "C" void* func_0201323c(void);
extern "C" void Mem_Copy1(const void*, void*, unsigned int);

extern "C" void func_020ad020(SceneLayerOwner* self);
extern "C" void Cls_02124b38__vptr_user4(void);
extern "C" void func_020ad528(void);
extern "C" void func_020ad668(SceneLayerOwner* self, unsigned char** cursor);
extern "C" void func_020ad6bc(SceneLayerOwner* self, unsigned char** cursor);
// rom: 0x020ad020 func_020ad020
extern "C" void func_020ad020(SceneLayerOwner* self)
{
    self->layerCount = 0;
    MI_CpuFill8(self->layers, 0, sizeof(self->layers));
    for (unsigned int i = 0; i < 96; ++i) func_020acbf4(&self->layers[i], (unsigned char)i);
}

// rom: 0x020ad070 Cls_02124b38__vptr_user4
extern "C" asm void Cls_02124b38__vptr_user4(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x3c
    ldr r4, [pc, #0x46c]
    add r3, sp, #8
    mov r10, r0
    mov r2, #0x19
_L20ad088:
    ldrb r0, [r4, #1]
    ldrb r1, [r4], #2
    subs r2, r2, #1
    strb r0, [r3, #1]
    strb r1, [r3], #2
    bne _L20ad088
    ldr r0, [pc, #0x448]
    ldrb r2, [r4]
    ldr r1, [r0, #0x14]
    tst r1, #1
    strb r2, [r3]
    ldreq r2, [pc, #0x438]
    orreq r1, r1, #1
    streq r2, [r0, #0x18]
    streq r1, [r0, #0x14]
    ldr r1, [pc, #0x424]
    ldr r2, [r1]
    tst r2, #1
    bne _L20ad0f0
    ldr r0, [pc, #0x41c]
    ldr r4, [pc, #0x41c]
    orr r2, r2, #1
    ldr r3, [pc, #0x418]
    str r4, [r0]
    str r3, [r0, #0x30]
    str r2, [r1]
_L20ad0f0:
    mov r0, r10
    bl Node_Reset
    mov sb, #4
    mov r1, sb
    add r2, r10, #0x2000
    mov r6, #0
    mov r0, #0x200
    strb r6, [r2, #0x53e]
    bl _Z15Main_AllocAlignji
    add r1, r10, #0x2000
    str r0, [r1, #0x544]
    mov r0, #0x8000
    mov r1, #0x20
    bl _Z15Main_AllocAlignji
    add r1, r10, #0x2000
    str r0, [r1, #0x6b4]
    mov r0, r10
    bl func_020ad020
    ldr r0, [pc, #0x3c4]
    mov r1, r6
    mov r4, #0x80
    mov r2, r4
    bl MI_CpuFill8
    add r0, r10, #0x1ac
    add r0, r0, #0x2400
    mov r1, r6
    mov r2, r4
    bl MI_CpuFill8
    add r0, r10, #0x22c
    add r0, r0, #0x2400
    mov r1, r6
    mov r2, r4
    bl MI_CpuFill8
    mov r0, r10
    bl func_020ad528
    sub r7, r4, #0x81
    ldr r8, [pc, #0x380]
    add r0, r10, #0x2000
    str r8, [r0, #0x540]
    str r7, [sp]
    str r6, [sp, #4]
    ldr r0, [r0, #0x540]
    mov r5, #1
    add r0, r0, #0x9c
    mov r1, r5
    mov r2, #0x12
    mov r3, #0x13
    bl func_020ac428
    str r6, [sp]
    add r0, r10, #0x24c
    add r0, r0, #0x2400
    mov r1, r5
    mov r2, #0x80000000
    mov r11, #0x2000
    mov r3, r11
    bl func_020ac594
    str r7, [sp]
    str r6, [sp, #4]
    add r0, r10, #0x2000
    ldr r0, [r0, #0x540]
    mov r4, #2
    add r0, r0, #0xbc
    mov r1, r4
    mov r2, r7
    mov r3, r7
    bl func_020ac428
    add r0, r10, #0x2000
    ldr r0, [r0, #0x540]
    mov r1, r5
    add r0, r0, #0x9c
    mov r2, #0x21
    bl func_020ac64c
    add r0, r10, #0x2000
    ldr r0, [r0, #0x540]
    mov r1, r4
    add r0, r0, #0xbc
    mov r2, #0x22
    bl func_020ac64c
    ldr r0, [r8, #0xb0]
    mov r1, sb
    ldr r0, [r0, #8]
    bl _Z15Main_AllocAlignji
    add r1, r10, #0x2000
    str r0, [r1, #0x6ac]
    ldr r0, [r8, #0xd0]
    mov r1, sb
    ldr r0, [r0, #8]
    bl _Z15Main_AllocAlignji
    add r2, r10, #0x2000
    str r0, [r2, #0x6b0]
    add r0, r10, #0x1cc
    mov r1, r5
    add r0, r0, #0x2400
    mov r2, #0x80000005
    bl func_020ac64c
    add r0, r10, #0x1ec
    mov r1, r4
    add r0, r0, #0x2400
    mov r2, #0x29
    bl func_020ac64c
    ldr r4, [pc, #0x284]
    ldr r0, [pc, #0x284]
    ldr r2, [r4]
    mov r1, #0x1f4
    and r0, r2, r0
    str r0, [r4]
    str r1, [sp]
    ldr r0, [pc, #0x270]
    mov r1, #0x80000002
    mov r2, r7
    mov r3, #0x1f
    bl func_020ac6b0
    ldr r0, [pc, #0x25c]
    mov r1, #0x1d
    mov r2, #0x1e
    bl func_020ac7dc
    add r0, r10, #0x148
    mov r2, r11
    mov r3, r7
    add r0, r0, #0x2400
    mov r1, #0x17
    str r6, [sp]
    bl func_020ac6b0
    add r0, r10, #0x148
    add r0, r0, #0x2400
    mov r1, #0x1b
    mov r2, #0x1c
    bl func_020ac7dc
    ldr r1, [r4]
    ldr r0, [pc, #0x218]
    bic r1, r1, #0x1f00
    orr r1, r1, #0x1900
    add r0, r0, #0x28
    str r1, [r4]
    bl NNSi_G2dInitPlttRefs
    ldr r0, [pc, #0x200]
    add r0, r0, #0x4c
    bl NNSi_G2dInitPlttRefs2
    bl _Z21Subtask_ClearSlotUsedv
    add r0, r10, #0x3c
    add r1, r10, #0x13c
    mov r7, r6
    add r11, r0, #0x400
    add r5, r1, #0x2400
    add r4, r10, #0x2000
    mov r8, r6
_L20ad338:
    and r1, r6, #0xff
    mov r0, #0x58
    mla sb, r1, r0, r11
    strh r8, [sb, #0x48]
    mov r0, #0x1000
    str r0, [sb, #0x50]
    add r0, sb, #0x4c
    bl _Z17Subtask_AllocSlotPi
    str r0, [sb, #0x54]
    ldrh r1, [sb, #0x48]
    ldr r0, [r4, #0x56c]
    bl NNSi_G2dGetAnimSequenceByIdx
    mov r1, r0
    ldr r0, [sb, #0x54]
    ldr r2, [r4, #0x564]
    bl NNS_G2dInitCellAnimation
    ldrb r0, [r5]
    add r7, r7, #1
    add r6, r6, #1
    add r0, r0, #1
    cmp r7, #3
    strb r0, [r5]
    blt _L20ad338
    add r0, r10, #0x3c
    add r1, r10, #0x13c
    add r7, r0, #0x400
    add r4, r1, #0x2400
    add r5, sp, #8
    mov r11, #0x1000
_L20ad3ac:
    and r1, r6, #0xff
    mov r0, #0x58
    mla sb, r1, r0, r7
    ldrb r1, [r5, r8]
    add r0, sb, #0x4c
    strh r1, [sb, #0x48]
    str r11, [sb, #0x50]
    bl _Z17Subtask_AllocSlotPi
    str r0, [sb, #0x54]
    ldr r0, [pc, #0x13c]
    ldrh r1, [sb, #0x48]
    ldr r0, [r0, #0x24]
    bl NNSi_G2dGetAnimSequenceByIdx
    ldr r2, [pc, #0x12c]
    mov r1, r0
    ldr r0, [sb, #0x54]
    ldr r2, [r2, #0x1c]
    bl NNS_G2dInitCellAnimation
    ldrb r0, [r4]
    add r8, r8, #1
    add r6, r6, #1
    add r0, r0, #1
    cmp r8, #0x33
    strb r0, [r4]
    blt _L20ad3ac
    mov r4, #0
    add r0, r10, #0x13c
    add r2, r0, #0x2400
    mov r5, r4
    mov r0, #0x58
_L20ad424:
    add r1, r5, #0x36
    and r3, r1, #0xff
    mla r1, r3, r0, r10
    and r3, r5, #0xff
    add r3, r3, #1
    strb r3, [r1, #0x43e]
    ldrb r1, [r2]
    add r5, r5, #1
    cmp r5, #4
    add r1, r1, #1
    strb r1, [r2]
    blo _L20ad424
    ldr r1, [pc, #0xbc]
    mov r2, #0x40000
    mov r0, #0xde
    str r2, [r1, #0x808]
    bl func_020a3778
    bl GetGlobalContext
    str r4, [r0, #0x10]
    str r4, [r0, #0x14]
    ldr r2, [pc, #0xa0]
    ldr r1, [pc, #0x78]
    ldr r0, [pc, #0x9c]
    str r2, [r10, #0x434]
    str r1, [r10, #0x438]
    ldrb r1, [r0, #0xd0]
    cmp r1, #0
    beq _L20ad4a8
    ldrsb r0, [r0, #0xd1]
    cmp r0, #3
    cmpne r0, #2
    cmpne r0, #4
    beq _L20ad4c8
_L20ad4a8:
    ldr r0, [r10, #0x434]
    ldr r1, [r0]
    ldr r1, [r1]
    blx r1
    ldr r0, [r10, #0x438]
    ldr r1, [r0]
    ldr r1, [r1]
    blx r1
_L20ad4c8:
    ldr r1, [r10, #0x438]
    mov r0, r10
    bl Node_ClearChild
    add r1, r10, #0x2d
    ldr r0, [pc, #0x44]
    str r1, [r10, #0x430]
    str r4, [r0]
    add sp, sp, #0x3c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    dcd REGW(0x20de964, 0x20de944, 0x20de980)
    dcd REGW(0x217e604, 0x217e5e4, 0x217e6c4)
    dcd REGW(0x2124b40, 0x2124b20, 0x2124c00)
    dcd REGW(0x217e684, 0x217e664, 0x217e744)
    dcd REGW(0x2124b88, 0x2124b68, 0x2124c48)
    dcd REGW(0x2124bb0, 0x2124b90, 0x2124c70)
    dcd REGW(0x217a2b8, 0x217a298, 0x217a378)
    dcd REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    dcd 0x4001000
    dcd 0xffcfffef
    dcd REGW(0x217a258, 0x217a238, 0x217a318)
    dcd REGW(0x217f6f0, 0x217f6d0, 0x217f7b0)
    dcd REGW(0x217e61c, 0x217e5fc, 0x217e6dc)
    dcd REGW(0x217d23c, 0x217d21c, 0x217d2fc)
    dcd REGW(0x21348fc, 0x21348dc, 0x21349bc)
}

// rom: 0x020ad528 func_020ad528
extern "C" asm void func_020ad528(void)
{
 stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
 mov r10, #0
 mov r0, r10
 bl func_02012f54
 mov sb, #4
 mov r0, sb
 bl GX_SetBankForSubBG
 mov r0, #0x80
 bl GX_SetBankForSubBGExtPltt
 ldr r8, [pc, #0x10c]
 ldrh r0, [r8]
 sub r7, r8, #2
 sub r6, r8, #4
 and r0, r0, #0x43
 orr r0, r0, #0x90
 orr r0, r0, #0x1000
 strh r0, [r8]
 ldrh r0, [r7]
 sub r5, r8, #6
 and r0, r0, #0x43
 orr r0, r0, #0x5100
 strh r0, [r7]
 ldrh r0, [r6]
 and r0, r0, #0x43
 orr r0, r0, #0x5300
 strh r0, [r6]
 ldrh r0, [r5]
 and r0, r0, #0x43
 orr r0, r0, #0x10c
 orr r0, r0, #0x1400
 strh r0, [r5]
 bl func_02013198
 mov r4, #0x200
 add r1, r0, #0x600
 mov r0, r10
 mov r2, r4
 bl func_02015b10
 bl func_02013198
 mov r11, #0x800
 add r1, r0, #0x800
 mov r0, r10
 mov r2, r11
 bl func_02015b10
 bl func_0201323c
 add r1, r0, #0x600
 mov r2, r4
 mov r0, r10
 bl func_02015b10
 bl func_0201323c
 mov r1, r0
 mov r2, r11
 mov r0, r10
 add r1, r1, #0x800
 bl func_02015b10
 ldrh r0, [r5]
 bic r0, r0, #3
 strh r0, [r5]
 ldrh r0, [r6]
 bic r0, r0, #3
 orr r0, r0, #1
 strh r0, [r6]
 ldrh r0, [r7]
 bic r0, r0, #3
 orr r0, r0, #2
 strh r0, [r7]
 ldrh r2, [r8]
 ldr r0, [pc, #0x2c]
 mov r1, #8
 bic r2, r2, #3
 orr r2, r2, #3
 strh r2, [r8]
 str sb, [r0, #0xfc]
 str r1, [r0, #0x100]
 mov r1, #0xa
 str r1, [r0, #0x104]
 mov r1, #6
 str r1, [r0, #0x108]
 ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
 dcd 0x400100e
 dcd REGW(0x217d23c, 0x217d21c, 0x217d2fc)
}

// rom: 0x020ad668 func_020ad668
extern "C" void func_020ad668(SceneLayerOwner* self, unsigned char** cursor)
{
    Cls_02124af0_vf05(self, cursor);
    Mem_Copy1(&self->layerCount, *cursor, 1);
    ++*cursor;
    Mem_Copy1(&self->selection, *cursor, 1);
    ++*cursor;
}

// rom: 0x020ad6bc func_020ad6bc
extern "C" void func_020ad6bc(SceneLayerOwner* self, unsigned char** cursor)
{
    Cls_02124af0_vf06(self, cursor);
    Mem_Copy1(*cursor, &self->layerCount, 1);
    ++*cursor;
    Mem_Copy1(*cursor, &self->selection, 1);
    ++*cursor;
}

