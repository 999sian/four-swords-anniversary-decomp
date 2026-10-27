struct LayerRecord { unsigned char payload[0x58]; };
struct SceneLayerOwner {
 unsigned char prefix[0x43c];
 LayerRecord layers[96];
 unsigned char layerCount;
 unsigned char selection;
};
#define EXTERN_C_DECL extern "C"

#include "region.h"
#include "scene_canvas.h"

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
extern "C" unsigned char data_020de964[], data_02124b40[], data_02124b88[], data_02124bb0[];
extern "C" unsigned char g_0217e684[], data_0217e604[], g_sub[], g_0217a2b8[], g_0217a258[], g_objB[], g_claim[], g_subTail[];
#pragma push
#pragma scheduling off
extern "C" unsigned char g_0217e684[];
#pragma scheduling off
extern "C" void Cls_02124b38__vptr_user4(void)
{
    unsigned char* me;
    unsigned char ids[52];
    unsigned int i;
    unsigned char* d;
    unsigned char* s;
    unsigned char* work;
    unsigned int flags;
    int n;
    int a;
    int b;
    unsigned int c;
    SceneCanvasRef* canvas;

    me = receiver;
    s = data_020de964;
    d = ids;
    for (i = 0x19; i != 0; i--) {
        unsigned char hi = s[1];
        unsigned char lo = s[0];
        d[1] = hi;
        d[0] = lo;
        d += 2;
        s += 2;
    }
    *d = *s;

    flags = *(unsigned int*)(data_0217e604 + 0x14);
    if (!(flags & 1)) {
        *(void**)(data_0217e604 + 0x18) = (void*)data_02124b40;
        *(unsigned int*)(data_0217e604 + 0x14) = flags | 1;
    }
    flags = *(unsigned int*)data_0217e604;
    if (!(flags & 1)) {
        *(void**)g_0217e684 = (void*)data_02124b88;
        *(void**)(g_0217e684 + 0x30) = (void*)data_02124bb0;
        *(unsigned int*)data_0217e604 = flags | 1;
    }

    ((void (*)(void*))Node_Reset)((void*)me);
    *(unsigned char*)(me + 0x253e) = 0;
    *(void**)(me + 0x2544) = ((void* (*)(unsigned int, int))_Z15Main_AllocAlignji)(0x200, 4);
    *(void**)(me + 0x26b4) = ((void* (*)(unsigned int, int))_Z15Main_AllocAlignji)(0x8000, 0x20);
    func_020ad020((SceneLayerOwner*)me);
    MI_CpuFill8(g_0217a2b8, 0, 0x80);
    MI_CpuFill8(me + 0x25ac, 0, 0x80);
    MI_CpuFill8(me + 0x262c, 0, 0x80);
    ((void (*)(void*))func_020ad528)((void*)me);

    work = g_sub;
    *(void**)(me + 0x2540) = (void*)work;
    func_020ac428((void*)(*(unsigned int*)(me + 0x2540) + 0x9c), 1, 0x12, 0x13, -1, 0);
    func_020ac594(me + 0x264c, 1, 0x80000000, 0x2000, 0);
    func_020ac428((void*)(*(unsigned int*)(me + 0x2540) + 0xbc), 2, -1, -1, -1, 0);
    func_020ac64c((void*)(*(unsigned int*)(me + 0x2540) + 0x9c), 1, 0x21);
    func_020ac64c((void*)(*(unsigned int*)(me + 0x2540) + 0xbc), 2, 0x22);
    *(void**)(me + 0x26ac) = ((void* (*)(unsigned int, int))_Z15Main_AllocAlignji)(
        *(unsigned int*)(*(unsigned int*)(work + 0xb0) + 8), 4);
    *(void**)(me + 0x26b0) = ((void* (*)(unsigned int, int))_Z15Main_AllocAlignji)(
        *(unsigned int*)(*(unsigned int*)(work + 0xd0) + 8), 4);
    func_020ac64c(me + 0x25cc, 1, 0x80000005);
    func_020ac64c(me + 0x25ec, 2, 0x29);

    *(unsigned int*)0x4001000 = *(unsigned int*)0x4001000 & 0xffcfffef;
    func_020ac6b0((void*)SceneCanvas(), 0x80000002, -1, 0x1f, 0x1f4);
    func_020ac7dc((void*)SceneCanvas(), 0x1d, 0x1e);
    func_020ac6b0(me + 0x2548, 0x17, 0x2000, -1, 0);
    func_020ac7dc(me + 0x2548, 0x1b, 0x1c);
    *(unsigned int*)0x4001000 = (*(unsigned int*)0x4001000 & ~0x1f00) | 0x1900;
    NNSi_G2dInitPlttRefs((void*)(0x28 + (unsigned int)SceneCanvas()));
    NNSi_G2dInitPlttRefs2((void*)(0x4c + (unsigned int)SceneCanvas()));
    canvas = SceneCanvas();
    _Z21Subtask_ClearSlotUsedv();

    n = 0;
    for (a = 0; a < 3; a++) {
        unsigned char* p = me + 0x43c + (unsigned char)n * 0x58;
        *(unsigned short*)(p + 0x48) = 0;
        *(unsigned int*)(p + 0x50) = 0x1000;
        *(void**)(p + 0x54) = ((void* (*)(int*))_Z17Subtask_AllocSlotPi)((int*)(p + 0x4c));
        NNS_G2dInitCellAnimation(*(void**)(p + 0x54),
            ((void* (*)(void*, unsigned int))NNSi_G2dGetAnimSequenceByIdx)(*(void**)(me + 0x256c), *(unsigned short*)(p + 0x48)),
            *(void**)(me + 0x2564));
        n++;
        (*(volatile unsigned char*)(me + 0x253c))++;
    }

    for (b = 0; b < 0x33; b++) {
        unsigned char* p = me + 0x43c + (unsigned char)n * 0x58;
        *(unsigned short*)(p + 0x48) = ids[b];
        *(unsigned int*)(p + 0x50) = 0x1000;
        *(void**)(p + 0x54) = ((void* (*)(int*))_Z17Subtask_AllocSlotPi)((int*)(p + 0x4c));
        NNS_G2dInitCellAnimation(*(void**)(p + 0x54),
            ((void* (*)(void*, unsigned int))NNSi_G2dGetAnimSequenceByIdx)(
                canvas->animBank, *(unsigned short*)(p + 0x48)),
            canvas->cellData);
        n++;
        (*(volatile unsigned char*)(me + 0x253c))++;
    }

    for (c = 0; c < 4; c++) {
        *(unsigned char*)((unsigned char)(c + 0x36) * 0x58 + (unsigned int)me + 0x43e) = (unsigned char)c + 1;
        (*(unsigned char*)(me + 0x253c))++;
    }

    *(unsigned int*)(g_objB + 0x808) = 0x40000;
    func_020a3778(0xde);
    {
        unsigned char* ctx = (unsigned char*)((void* (*)(void))GetGlobalContext)();
        *(unsigned int*)(ctx + 0x10) = 0;
        *(unsigned int*)(ctx + 0x14) = 0;
    }
    *(void**)(me + 0x434) = (void*)REGW(0x217e61c, 0x217e5fc, 0x217e6dc);
    *(void**)(me + 0x438) = (void*)g_0217e684;
    if (g_subTail[0xd0] == 0 ||
        ((signed char)g_subTail[0xd1] != 3 && (signed char)g_subTail[0xd1] != 2 && (signed char)g_subTail[0xd1] != 4)) {
        void* child = *(void**)(me + 0x434);
        ((void (*)(void*))**(void***)child)(child);
        child = *(void**)(me + 0x438);
        ((void (*)(void*))**(void***)child)(child);
    }
    ((void (*)(void*, void*))Node_ClearChild)((void*)me, *(void**)(me + 0x438));
    *(void**)(me + 0x430) = (void*)(me + 0x2d);
    *(unsigned int*)g_claim = 0;
}
#pragma scheduling reset
static inline void SetBgPriority(unsigned int addr, int priority)
{
    *(volatile unsigned short*)addr = (*(volatile unsigned short*)addr & ~3) | priority;
}
extern "C" unsigned int g_0217d23c[];
#pragma opt_propagation off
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

