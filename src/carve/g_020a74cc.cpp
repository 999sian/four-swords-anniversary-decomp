struct ScreenOffsetPair { int x, y; };
struct ScreenPositionRecord { int mode; int pad04; int x, y; unsigned char tail[0x48]; };
struct ScreenScenePositions { unsigned char prefix[0x464]; ScreenPositionRecord records[3]; };
extern "C" const ScreenOffsetPair data_020de8fc[];
extern "C" ScreenScenePositions g_scene;
struct ScreenCharacterData { unsigned char prefix[0x10]; unsigned int size; void* payload; };
struct ScreenSubAssets { unsigned char prefix[0xa8]; ScreenCharacterData* character; };
struct ScreenSubTail { unsigned char prefix[0xd0]; unsigned char immediateMode; };
extern "C" ScreenSubAssets g_sub;
extern "C" ScreenSubTail g_subTail;
class ScreenNode {
public:
 virtual void vf00();
 virtual void vf01();
 virtual void vf02();
 virtual void vf03();
 virtual void vf04();
};
struct ScreenNodeOwner {
 unsigned char pad00[12];
 ScreenNode* children[7];
 int vramSize;
 signed char childCount;
 unsigned char pad2d[7];
 ScreenNode* primaryChild;
 ScreenNode* immediateChild;
 ScreenNode* tertiaryChild;
 unsigned char selection;
 unsigned char queuedSelection;
 unsigned char pad42;
 unsigned char needsRefresh;
 unsigned int pad44;
 int queuedCount;
 int queuedIds[1];
};
#define EXTERN_C_DECL extern "C"

#include "region.h"

extern "C" unsigned char* GetGlobalContext(...);

extern "C" int func_0204c2e0(...);

extern "C" int func_020a7324(...);

extern "C" int _ZN11GameContext11getLanguageEv(...);

extern "C" void Node_Reset(...);
extern "C" void func_020a2b14(...);

extern "C" void a5_sound(...);
extern "C" void func_02082ee0(...);
extern "C" void DC_FlushRange(...);

extern "C" void func_020a723c(...);
extern "C" void Node_ClearChild(...);
extern "C" void Node_Scroll(...);
extern "C" void Vram_LoadChr(int, const void*, unsigned int, unsigned int);
extern "C" void func_020a2d30(...);
extern "C" void Vram_Blit(...);
extern "C" int Vram_LayerFree(...);

extern "C" void func_020a74cc(void);
extern "C" void func_020a74d0(void);
extern "C" void func_020a74d4(void);
extern "C" void Cls_02124b38__vptr_user1(void);
extern "C" void Cls_02124b80_vf03(ScreenNodeOwner*);
extern "C" int func_020a76d0(void);
extern "C" void func_020a777c(ScreenNodeOwner*);
extern "C" void Cls_02124b80_vf04(ScreenNodeOwner* self);
extern "C" void func_020a7918(void* self, int x, int y);
extern "C" void func_020a79d8(ScreenNodeOwner*, int, int);
extern "C" void func_020a7a60(void* self, int which);
extern "C" void func_020a8138(void* self);
extern "C" void func_020a8148(void* self);
extern "C" void func_020a8158(void* self);
extern "C" void func_020a8168(void* self);
extern "C" int func_020a8178(void);
// rom: 0x020a74cc func_020a74cc
extern "C" void func_020a74cc(void)
{ }

// rom: 0x020a74d0 func_020a74d0
extern "C" void func_020a74d0(void)
{ }

// rom: 0x020a74d4 func_020a74d4
extern "C" void func_020a74d4(void)
{
    func_020a74cc();
    func_020a723c(0);
    func_020a723c(1);
    func_020a723c(2);
    func_020a74d0();
}

// rom: 0x020a74fc Cls_02124b38__vptr_user1
extern "C" asm void Cls_02124b38__vptr_user1(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    ldr r1, [pc, #0xec]
    mov r4, r0
    ldr r5, [r1, #0x18]
    tst r5, #1
    bne _L20a7530
    ldr r0, [pc, #0xdc]
    ldr r3, [pc, #0xdc]
    ldr r2, [pc, #0xdc]
    str r3, [r0]
    str r2, [r0, #0x30]
    orr r0, r5, #1
    str r0, [r1, #0x18]
_L20a7530:
    ldr r0, [pc, #0xbc]
    ldr r1, [r0, #0x14]
    tst r1, #1
    ldreq r2, [pc, #0xc0]
    orreq r1, r1, #1
    streq r2, [r0, #0x50]
    streq r1, [r0, #0x14]
    ldr r1, [pc, #0xa0]
    ldr r2, [r1, #4]
    tst r2, #1
    orreq r2, r2, #1
    ldreq r0, [pc, #0xa4]
    ldreq r3, [pc, #0xa4]
    streq r2, [r1, #4]
    streq r3, [r0]
    mov r0, r4
    bl Node_Reset
    ldr r0, [pc, #0x94]
    ldr r2, [pc, #0x88]
    ldr r1, [pc, #0x74]
    mov r5, #0
    str r0, [r4, #0x34]
    str r2, [r4, #0x38]
    str r5, [r4, #4]
    str r1, [r4, #0x3c]
    ldr r1, [r0]
    ldr r1, [r1]
    blx r1
    ldr r0, [r4, #0x38]
    ldr r1, [r0]
    ldr r1, [r1]
    blx r1
    ldr r0, [r4, #0x3c]
    ldr r1, [r0]
    ldr r1, [r1]
    blx r1
    ldr r1, [pc, #0x4c]
    ldr r0, [pc, #0x4c]
    ldrb r1, [r1, #4]
    strb r1, [r4, #0x40]
    strb r5, [r4, #0x41]
    str r5, [r4, #0x48]
    strb r5, [r4, #0x43]
    bl a5_sound
    bl func_020a74d4
    ldr r1, [r4, #0x34]
    mov r0, r4
    bl Node_ClearChild
    ldmia sp!, {r3, r4, r5, pc}
    dcd REGW(0x217e2d4, 0x217e2b4, 0x217e394)
    dcd REGW(0x217e384, 0x217e364, 0x217e444)
    dcd REGW(0x21250e0, 0x21250c0, 0x21251a0)
    dcd REGW(0x2125108, 0x21250e8, 0x21251c8)
    dcd REGW(0x2124b40, 0x2124b20, 0x2124c00)
    dcd REGW(0x217e434, 0x217e414, 0x217e4f4)
    dcd REGW(0x2124b64, 0x2124b44, 0x2124c24)
    dcd REGW(0x217e324, 0x217e304, 0x217e3e4)
    dcd REGW(0x2171df8, 0x2171dd8, 0x2171eb8)
    dcd 0x193
}

// rom: 0x020a761c Cls_02124b80_vf03
extern "C" void Cls_02124b80_vf03(ScreenNodeOwner* self)
{
    if (g_subTail.immediateMode) {
        self->immediateChild->vf03();
        return;
    }
    int isEmpty = !self->queuedCount;
    if (isEmpty) {
        self->queuedSelection = 0;
    } else {
        --self->queuedCount;
        self->queuedSelection = self->queuedIds[self->queuedCount];
        Vram_LoadChr(1, g_sub.character->payload, 0, g_sub.character->size);
    }
    self->needsRefresh = 1;
    func_020a777c(self);
    self->children[self->childCount]->vf03();
}

struct ScreenSlot { unsigned char pad00[0x47]; signed char state; unsigned char pad48[8]; };
extern "C" ScreenSlot g_021350b0[];

// rom: 0x020a76d0 func_020a76d0
extern "C" int func_020a76d0(void)
{
    unsigned char i;
    int scroll = 0;
    for (i = 0; i < 3; i++) {
        switch (g_021350b0[i].state) {
        case 3:
        case 4:
            func_02082ee0(0xb);
            break;
        case 7:
            scroll = 5;
            break;
        case 6:
            scroll = 4;
            break;
        }
    }
    if (scroll == 0)
        return 0;
    Node_Scroll(scroll, (unsigned char)(i + 1), 0, 0);
    return 1;
}

// rom: 0x020a777c func_020a777c
struct ScreenTextRecord {
 unsigned int id;
 int pad04;
 unsigned char* dst;
 int slot;
 int width;
 int x;
 int y;
 unsigned char pad1c[8];
 short ofs;
 unsigned short lines;
 unsigned char pad28[0xc];
};
extern "C" ScreenTextRecord data_02124bb4[];
extern "C" unsigned char data_02124c50[];
extern "C" unsigned char* g_02180da4;
extern "C" unsigned char g_namebase[];
extern "C" void func_020a777c(ScreenNodeOwner* self)
{
    int w;
    short rem;
    ScreenTextRecord* tbl;
    unsigned int i;
    ScreenTextRecord* r;
    int cols;
    unsigned char** chr;
    func_020a2d30();
    w = (0x100 - func_0204c2e0(0x84f, 0, GetGlobalContext() + 0x1bc)) / 2;
    cols = w / 8;
    rem = w % 8;
    chr = &g_02180da4;
    tbl = data_02124bb4;
    for (i = 0; i < 3; i++) {
        r = &tbl[i];
        if (func_020a7324(i & 0xff)) {
            r->id = i + 0x2328;
            r->width = 8;
            r->ofs = 0;
            r->x = i * 6 + 4;
            r->lines = 3;
            r->y = 0xb;
        } else {
            r->id = 0x84f;
            r->width = cols;
            r->ofs = w % 8;
            r->x = i * 6 + 5;
            r->lines = 2;
            r->y = 0xe;
        }
        r->dst = *chr + r->slot * 32;
    }
    *(int*)(data_02124c50 + 0x38) = *(int*)(g_namebase + 0x6ac);
    if (self)
        self = (ScreenNodeOwner*)((char*)self + 0x30);
    func_020a2b14(data_02124c50, _ZN11GameContext11getLanguageEv(GetGlobalContext()), self);
    DC_FlushRange(*chr + 0x6400, 0xa80);
    Vram_LoadChr(1, *chr + 0x6400, 0x6400, 0xa80);
}

// rom: 0x020a78f4 Cls_02124b80_vf04
extern "C" void Cls_02124b80_vf04(ScreenNodeOwner* self)
{
    self->children[self->childCount]->vf04();
    func_020a2d30();
}

struct ScreenLayer { unsigned char pad00[0x28]; int mode; int pad2c; int x, y; unsigned char tail[0x20]; };
extern "C" ScreenLayer g_layers[];

// rom: 0x020a7918 func_020a7918
struct ScreenLayerPairs { unsigned char ids[3][2]; };
extern "C" const ScreenLayerPairs data_020de7c8;
extern "C" const ScreenOffsetPair data_020de92c[];
static inline void ScreenLayer_SetPos(ScreenLayer* l, int x, int y)
{
    l->mode = 0;
    l->x = x << 12;
    l->y = y << 12;
}
extern "C" void func_020a7918(void* self, int x, int y)
{
    ScreenLayerPairs p = data_020de7c8;
    unsigned int i;
    for (i = 0; i < 3; i++) {
        int px = x + data_020de92c[i].x;
        int py = y + data_020de92c[i].y;
        ScreenLayer_SetPos(&g_layers[p.ids[i][0]], px, py);
        ScreenLayer_SetPos(&g_layers[p.ids[i][1]], px, py);
    }
}

// rom: 0x020a79d8 func_020a79d8
extern "C" void func_020a79d8(ScreenNodeOwner* unused, int x, int y)
{
    int x0 = data_020de8fc[0].x + x;
    int y0 = data_020de8fc[0].y + y;
    int x1 = data_020de8fc[1].x + x;
    int y1 = data_020de8fc[1].y + y;
    int x2 = data_020de8fc[2].x + x;
    int y2 = data_020de8fc[2].y + y;
    g_scene.records[0].mode = 0;
    g_scene.records[0].x = x0 << 12;
    g_scene.records[0].y = y0 << 12;
    g_scene.records[1].mode = 0;
    g_scene.records[1].x = x1 << 12;
    g_scene.records[1].y = y1 << 12;
    g_scene.records[2].mode = 0;
    g_scene.records[2].x = x2 << 12;
    g_scene.records[2].y = y2 << 12;
}

// rom: 0x020a7a60 func_020a7a60
extern "C" asm void func_020a7a60(void* self, int which)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x10
    ldr r0, [pc, #0x680]
    cmp r1, #3
    ldrb r6, [r0]
    ldrb r5, [r0, #1]
    ldrb r4, [r0, #2]
    ldrb r3, [r0, #3]
    ldrb r2, [r0, #4]
    ldrb r0, [r0, #5]
    strb r6, [sp, #8]
    strb r5, [sp, #9]
    strb r4, [sp, #0xa]
    strb r3, [sp, #0xb]
    strb r2, [sp, #0xc]
    strb r0, [sp, #0xd]
    mov r6, #1
    mov r5, #0x58
    add r4, sp, #8
    addls pc, pc, r1, lsl #2
    b _L20a80e8
    b _L20a7ac4
    b _L20a7cb0
    b _L20a7ebc
    b _L20a7fa0
_L20a7ac4:
    ldr r7, [pc, #0x628]
    ldr r10, [pc, #0x628]
    strb r6, [r7, #0x59f]
    strb r6, [r7, #0xc27]
    ldr r2, [pc, #0x620]
    mov r6, #0
    ldr r0, [pc, #0x61c]
    str r6, [r2, #0x6f4]
    ldr r1, [r0]
    ldr r11, [r10]
    mov sb, r1, lsl #0xc
    str sb, [r2, #0x6fc]
    sub ip, r1, #0x100
    ldr r0, [r0, #4]
    mov ip, ip, lsl #0xc
    mov r8, r0, lsl #0xc
    str r8, [r2, #0x700]
    str r6, [r2, #0x74c]
    str ip, [r2, #0x754]
    ldr r5, [pc, #0x5ec]
    str r8, [r2, #0x758]
    str r6, [r2, #0x7a4]
    str ip, [r2, #0x7ac]
    ldr r1, [pc, #0x5e0]
    ldr r0, [pc, #0x5e0]
    ldr r3, [r1]
    str r8, [r2, #0x7b0]
    ldr r10, [r10, #4]
    ldr r5, [r5]
    mov r11, r11, lsl #0xc
    add r10, r10, r5
    str r6, [r7, #0x5c4]
    ldr lr, [pc, #0x5c4]
    str r11, [r7, #0x5cc]
    mov r2, r10, lsl #0xc
    str r2, [r7, #0x5d0]
    ldr r1, [r1, #4]
    ldr r0, [r0]
    mov r3, r3, lsl #0xc
    add r0, r1, r0
    str r6, [r7, #0xc4c]
    mov r10, r0, lsl #0xc
    str r3, [r7, #0xc54]
    ldr r5, [lr]
    str r10, [r7, #0xc58]
    mov r7, #2
    ldr r0, [pc, #0x590]
    mov r1, sb
    mov r2, r8
    mov r3, r5
    str r7, [sp]
    bl Vram_Blit
    ldr r0, [pc, #0x57c]
    mov r1, sb
    mov r2, r8
    mov r3, r5
    str r7, [sp]
    bl Vram_Blit
    ldr r11, [pc, #0x568]
_L20a7bb0:
    add r0, r4, r6, lsl #1
    ldrb r2, [r0, #1]
    ldrb r3, [r4, r6, lsl #1]
    and r1, r6, #0xff
    mov r0, #0x58
    mla r0, r1, r0, r11
    mov r1, #0x58
    mla r8, r2, r1, r11
    mla r7, r3, r1, r11
    mov r1, #1
    strb r1, [r0, #3]
    strb r1, [r7, #3]
    strb r1, [r8, #3]
    mov r1, #0
    str r1, [r0, #0x28]
    ldr r1, [pc, #0x52c]
    ldr r2, [pc, #0x528]
    ldr r1, [r1, r6, lsl #3]
    add r2, r2, r6, lsl #3
    add r3, r1, #0x100
    ldr r2, [r2, #4]
    mov r3, r3, lsl #0xc
    str r3, [r0, #0x30]
    mov r2, r2, lsl #0xc
    str r2, [r0, #0x34]
    mov r3, #0
    str r3, [r7, #0x28]
    ldr r3, [pc, #0x500]
    mov ip, #0
    add r3, r3, r6, lsl #3
    ldmia r3, {sb, r10}
    add r3, sb, #0x100
    mov r3, r3, lsl #0xc
    mov r10, r10, lsl #0xc
    str r3, [r7, #0x30]
    str r10, [r7, #0x34]
    str ip, [r8, #0x28]
    str r3, [r8, #0x30]
    str r10, [r8, #0x34]
    mov r3, #2
    str r3, [sp]
    mov r1, r1, lsl #0xc
    mov r3, r5
    bl Vram_Blit
    mov r1, #2
    mov sb, sb, lsl #0xc
    str r1, [sp]
    mov r0, r7
    mov r1, sb
    mov r2, r10
    mov r3, r5
    bl Vram_Blit
    mov r3, #2
    str r3, [sp]
    mov r0, r8
    mov r1, sb
    mov r2, r10
    mov r3, r5
    bl Vram_Blit
    add r6, r6, #1
    cmp r6, #3
    blo _L20a7bb0
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20a7cb0:
    ldr r0, [pc, #0x470]
    ldr r6, [pc, #0x43c]
    ldrb ip, [r0, #0x53d]
    ldr r8, [pc, #0x438]
    mov r5, #0
    ldr r1, [pc, #0x434]
    str r5, [r8, #0x6f4]
    ldr r11, [r1]
    ldr sb, [r6]
    mov r7, r11, lsl #0xc
    str r7, [r8, #0x6fc]
    ldr r10, [r1, #4]
    ldr r3, [pc, #0x41c]
    mov r1, r10, lsl #0xc
    str r1, [r8, #0x700]
    ldr r1, [pc, #0x400]
    ldr r0, [pc, #0x410]
    ldr r6, [r6, #4]
    ldr r3, [r3]
    ldr r2, [r0]
    add r3, r6, r3
    mov r6, #0x30
    smulbb r6, ip, r6
    str r6, [sp, #4]
    add r6, r10, r6
    ldr lr, [pc, #0x3f0]
    mov sb, sb, lsl #0xc
    str r5, [r1, #0x5c4]
    str sb, [r1, #0x5cc]
    mov r3, r3, lsl #0xc
    str r3, [r1, #0x5d0]
    ldr r3, [r0, #4]
    ldr r0, [lr]
    ldr r10, [pc, #0x3d4]
    add r0, r3, r0
    ldr sb, [r10]
    mov r2, r2, lsl #0xc
    str r5, [r1, #0xc4c]
    str r2, [r1, #0xc54]
    mov r0, r0, lsl #0xc
    str r0, [r1, #0xc58]
    add r11, r11, #0x100
    mov r6, r6, lsl #0xc
    str r5, [r8, #0x74c]
    mov r0, r11, lsl #0xc
    str r0, [r8, #0x754]
    str r6, [r8, #0x758]
    str r5, [r8, #0x7a4]
    str r0, [r8, #0x7ac]
    str r6, [r8, #0x7b0]
    mov r8, #2
    ldr r0, [pc, #0x390]
    mov r1, r7
    mov r2, r6
    mov r3, sb
    str r8, [sp]
    bl Vram_Blit
    ldr r0, [pc, #0x37c]
    mov r1, r7
    mov r2, r6
    mov r3, sb
    str r8, [sp]
    bl Vram_Blit
_L20a7dac:
    ldr r0, [pc, #0x368]
    and r2, r5, #0xff
    mov r1, #0x58
    mla r0, r2, r1, r0
    ldr r1, [pc, #0x35c]
    ldrb r7, [r4, r5, lsl #1]
    ldr r2, [r1, r5, lsl #3]
    mov r1, #0
    str r1, [r0, #0x28]
    sub r1, r2, #0x100
    mov r1, r1, lsl #0xc
    str r1, [r0, #0x30]
    mov r1, r2, lsl #0xc
    ldr r2, [pc, #0x338]
    mov r6, #0x58
    add r2, r2, r5, lsl #3
    ldr r3, [r2, #4]
    ldr r2, [sp, #4]
    mov r10, #0x58
    sub r2, r3, r2
    ldr r3, [pc, #0x318]
    mov r2, r2, lsl #0xc
    mla r11, r7, r6, r3
    str r2, [r0, #0x34]
    mov r3, #0
    str r3, [r11, #0x28]
    ldr r3, [pc, #0x308]
    ldr r7, [r3, r5, lsl #3]!
    ldr r6, [r3, #4]
    sub r3, r7, #0x100
    mov lr, r3, lsl #0xc
    ldr r3, [sp, #4]
    str lr, [r11, #0x30]
    sub r3, r6, r3
    mov r8, r3, lsl #0xc
    add r3, r4, r5, lsl #1
    ldrb ip, [r3, #1]
    ldr r6, [pc, #0x2d4]
    str r8, [r11, #0x34]
    mla r6, ip, r10, r6
    mov r10, #0
    str r10, [r6, #0x28]
    str lr, [r6, #0x30]
    mov r3, sb
    str r8, [r6, #0x34]
    mov r10, #2
    str r10, [sp]
    bl Vram_Blit
    mov r1, r10
    mov r7, r7, lsl #0xc
    str r1, [sp]
    mov r0, r11
    mov r1, r7
    mov r2, r8
    mov r3, sb
    bl Vram_Blit
    mov r3, r10
    str r3, [sp]
    mov r0, r6
    mov r1, r7
    mov r2, r8
    mov r3, sb
    bl Vram_Blit
    add r5, r5, #1
    cmp r5, #3
    blo _L20a7dac
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20a7ebc:
    ldr r0, [pc, #0x23c]
    ldr r1, [pc, #0x248]
    ldr r0, [r0]
    ldr r7, [pc, #0x22c]
    add r0, r0, #0x100
    ldr r10, [r1]
    mov r8, r0, lsl #0xc
    str r6, [sp]
    ldr r2, [r7, #0x758]
    ldr r0, [pc, #0x22c]
    mov r1, r8
    mov r3, r10
    bl Vram_Blit
    str r6, [sp]
    ldr r2, [r7, #0x7b0]
    ldr r0, [pc, #0x218]
    mov r1, r8
    mov r3, r10
    bl Vram_Blit
    ldr r7, [pc, #0x20c]
    ldr r11, [pc, #0x20c]
    mov r8, #0
_L20a7f14:
    and r1, r8, #0xff
    mov r0, #0x58
    mla r0, r1, r0, r7
    ldr r1, [r11, r8, lsl #3]
    str r6, [sp]
    sub r1, r1, #0x100
    ldr r2, [r0, #0x34]
    mov r3, r10
    mov r1, r1, lsl #0xc
    bl Vram_Blit
    ldr r0, [pc, #0x1e0]
    ldrb r2, [r4, r8, lsl #1]
    ldr r1, [r0, r8, lsl #3]
    mov r0, #0x58
    sub r1, r1, #0x100
    mov sb, r1, lsl #0xc
    mla r0, r2, r0, r7
    str r6, [sp]
    ldr r2, [r0, #0x34]
    mov r3, r10
    mov r1, sb
    bl Vram_Blit
    add r0, r4, r8, lsl #1
    ldrb r2, [r0, #1]
    str r6, [sp]
    mov r1, sb
    mla r0, r2, r5, r7
    ldr r2, [r0, #0x34]
    mov r3, r10
    bl Vram_Blit
    add r8, r8, #1
    cmp r8, #3
    blo _L20a7f14
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20a7fa0:
    ldr r0, [pc, #0x158]
    ldr r1, [pc, #0x164]
    ldr r0, [r0]
    ldr r7, [pc, #0x148]
    sub r0, r0, #0x100
    ldr r10, [r1]
    mov r8, r0, lsl #0xc
    str r6, [sp]
    ldr r2, [r7, #0x758]
    ldr r0, [pc, #0x148]
    mov r1, r8
    mov r3, r10
    bl Vram_Blit
    str r6, [sp]
    ldr r2, [r7, #0x7b0]
    ldr r0, [pc, #0x134]
    mov r1, r8
    mov r3, r10
    bl Vram_Blit
    ldr r1, [pc, #0x104]
    ldr r0, [pc, #0x10c]
    ldr r2, [pc, #0x130]
    ldr r3, [r0]
    ldr r7, [r2]
    ldr r2, [r1, #4]
    ldr r8, [r1]
    add r2, r2, r3
    ldr r0, [pc, #0x11c]
    mov r1, r8, lsl #0xc
    mov r2, r2, lsl #0xc
    mov r3, r7
    str r6, [sp]
    bl Vram_Blit
    ldr r2, [pc, #0xe0]
    ldr r1, [pc, #0xd8]
    str r6, [sp]
    mov r3, r7
    ldr r6, [r1, #4]
    ldr r2, [r2]
    ldr r7, [r1]
    add r2, r6, r2
    ldr r0, [pc, #0xe8]
    mov r1, r7, lsl #0xc
    mov r2, r2, lsl #0xc
    bl Vram_Blit
    ldr r7, [pc, #0xc0]
    ldr r11, [pc, #0xc0]
    mov r8, #0
    mov r6, #1
_L20a8064:
    and r1, r8, #0xff
    mov r0, #0x58
    mla r0, r1, r0, r7
    ldr r1, [r11, r8, lsl #3]
    str r6, [sp]
    add r1, r1, #0x100
    ldr r2, [r0, #0x34]
    mov r3, r10
    mov r1, r1, lsl #0xc
    bl Vram_Blit
    ldr r0, [pc, #0x90]
    ldrb r2, [r4, r8, lsl #1]
    ldr r1, [r0, r8, lsl #3]
    mov r0, #0x58
    add r1, r1, #0x100
    mov sb, r1, lsl #0xc
    mla r0, r2, r0, r7
    str r6, [sp]
    ldr r2, [r0, #0x34]
    mov r3, r10
    mov r1, sb
    bl Vram_Blit
    add r0, r4, r8, lsl #1
    ldrb r2, [r0, #1]
    str r6, [sp]
    mov r1, sb
    mla r0, r2, r5, r7
    ldr r2, [r0, #0x34]
    mov r3, r10
    bl Vram_Blit
    add r8, r8, #1
    cmp r8, #3
    blo _L20a8064
_L20a80e8:
    add sp, sp, #0x10
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    dcd REGW(0x20de7b8, 0x20de798, 0x20de7d4)
    dcd REGW(0x217e6f0, 0x217e6d0, 0x217e7b0)
    dcd REGW(0x20de864, 0x20de844, 0x20de880)
    dcd REGW(0x217f6f0, 0x217f6d0, 0x217f7b0)
    dcd REGW(0x20de85c, 0x20de83c, 0x20de878)
    dcd REGW(0x20de834, 0x20de814, 0x20de850)
    dcd REGW(0x20de84c, 0x20de82c, 0x20de868)
    dcd REGW(0x20de840, 0x20de820, 0x20de85c)
    dcd REGW(0x20de838, 0x20de818, 0x20de854)
    dcd REGW(0x217fe14, 0x217fdf4, 0x217fed4)
    dcd REGW(0x217fe6c, 0x217fe4c, 0x217ff2c)
    dcd REGW(0x217eb2c, 0x217eb0c, 0x217ebec)
    dcd REGW(0x20de8fc, 0x20de8dc, 0x20de918)
    dcd REGW(0x20de92c, 0x20de90c, 0x20de948)
    dcd REGW(0x21806f0, 0x21806d0, 0x21807b0)
    dcd REGW(0x20de844, 0x20de824, 0x20de860)
    dcd REGW(0x217ec8c, 0x217ec6c, 0x217ed4c)
    dcd REGW(0x217f314, 0x217f2f4, 0x217f3d4)
}

// rom: 0x020a8138 func_020a8138
extern "C" void func_020a8138(void* self)
{
    func_020a7a60(self, 0);
}

// rom: 0x020a8148 func_020a8148
extern "C" void func_020a8148(void* self)
{
    func_020a7a60(self, 1);
}

// rom: 0x020a8158 func_020a8158
extern "C" void func_020a8158(void* self)
{
    func_020a7a60(self, 2);
}

// rom: 0x020a8168 func_020a8168
extern "C" void func_020a8168(void* self)
{
    func_020a7a60(self, 3);
}

// rom: 0x020a8178 func_020a8178
extern "C" int func_020a8178(void)
{
    return Vram_LayerFree(g_layers) == 0x1000;
}
