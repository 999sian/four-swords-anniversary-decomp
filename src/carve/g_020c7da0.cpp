#define EXTERN_C_DECL extern "C"

#include "region.h"

extern "C" void _Z11Sound_Resetv(...);

extern "C" void MI_CpuFill8(...);

extern "C" void func_02012c40(...);

extern "C" void func_02012e68(...);

extern "C" void func_0201500c(...);

extern "C" void func_02015448(...);

extern "C" void func_020148f0(...);

extern "C" void func_02014af4(...);

extern "C" void func_02012eec(...);

extern "C" void GX_SetBankForSubBG(...);

extern "C" void func_02015120(...);

extern "C" void func_0201c0e0(...);
extern "C" void func_02080e58(...);

extern "C" int func_0201c154(void*);
extern "C" void Msg_ClearCounters(...);

extern "C" void func_02019dd4(...);
extern "C" void func_02015b10(...);

extern "C" void func_0201c1e8(...);
extern "C" void func_02029b38(...);

extern "C" void func_0209a674(...);
extern "C" void _Z17Subtask_InitBgSubi(...);
extern "C" void func_02029fe8(...);

extern "C" void func_02049a28(...);
extern "C" void func_0209b90c(...);
extern "C" void func_02029d0c(...);

extern "C" void func_0202a60c(...);
extern "C" void _Z12Sound_Reset2v(...);
extern "C" void data_020ce4d0(...);

extern "C" void func_0204bb9c(...);
extern "C" int func_0201d550(void);
extern "C" void Tiny_14_02026774(...);
extern "C" void _ZN11GameContext7getDataEj(...);

extern "C" void func_0204bbb8(...);
extern "C" int func_02012e58(void);
extern "C" void func_02056ee0(...);
extern "C" void a5_2029c60(...);
extern "C" unsigned char* GetGlobalContext(void);
extern "C" void func_0209ecbc(...);

extern "C" void Heap_Commit(...);
extern "C" int func_0201d514(int enabled);
extern "C" void MIi_CpuClear16(...);
extern "C" void _ZN12Cls_0211c6e05setupEi(...);

extern "C" void func_0204a0b4(...);
extern "C" void* GetWirelessSession(void);
extern "C" void data_021271d4(...);
extern "C" void Save_InitDefaultImage(...);
extern "C" void data_02127214(...);
extern "C" void a5_sound(...);

extern "C" struct ManualAssetName data_020df1e8;
extern "C" void Msg_ResetAll(...);
extern "C" int Game_MgrCheck(void* session);
extern "C" void func_0204c4bc(...);
extern "C" void func_0209b880(...);
extern "C" void func_0209eb70(...);
extern "C" void func_0209b9cc(...);

extern "C" void data_021271ac(...);
extern "C" void _Z19Screen3_SetVariant2v(...);
extern "C" void func_0200eec8(...);
extern "C" void func_0201d038(...);
extern "C" void Pad_SetBlend(...);
extern "C" void func_02082ee0(...);

extern "C" void func_020befd0(...);
extern "C" void func_020bf05c(...);
extern "C" void func_020bf06c(...);
extern "C" void func_020827a8(...);
extern "C" void* NNS_FndAllocFromAllocator(void* allocator, int size);
extern "C" void NNS_FndFreeToAllocator(void* allocator, void* p);
extern "C" void func_0200ef08(...);
extern "C" void func_0200c574(...);
extern "C" void func_02012ea8(...);
extern "C" void data_021271c4(...);
extern "C" void _ZdaPv(void* p);
extern "C" void (* const data_021271cc[2])();
extern "C" const unsigned int data_020df200[];
extern "C" unsigned char g_mode500[0x5c];
extern "C" void (* const data_0212720c[2])();
#define REGW_DATA(addr) (REGW(addr, (addr) - 0x20, (addr) + 0xc0))

struct ManualState {
    void* vtable;
    unsigned char enabled;
    int locks;
    unsigned char restoreDisplay, displayWasEnabled, active, pressed, released;
};

extern "C" void ManpagesNarc_Load(void);
extern "C" void func_020c7e28(void);
extern "C" void func_020c7e3c(void);
extern "C" void func_020c7e58(void);
extern "C" void func_020c7ed4(void);
extern "C" void* func_020c806c(int size);
extern "C" void func_020c8094(void* p);
extern "C" void func_020c80b0(void);
extern "C" void func_020c8100(void);
extern "C" ManualState* func_020c8104(void);
extern "C" void func_020c8158(ManualState* self);
extern "C" void func_020c8170(ManualState* self);
extern "C" unsigned int func_020c8198(const void* self);
extern "C" void func_020c81a0(ManualState* self);
extern "C" unsigned int func_020c8314(ManualState* self);
extern "C" unsigned int func_020c8340(ManualState* self);
extern "C" void Cls_021271bc__ct(ManualState* self);
extern "C" void Cls_021271bc_vf00(void);
extern "C" void* Cls_021271bc_vf01(void* self);
extern "C" void _Z10MainMode11v(void);
extern "C" void func_020c83dc(int x, int y);
extern "C" void Cls_021271bc_vf02(void);
extern "C" void Cls_021271bc_vf03(void);
extern "C" void _Z10MainMode12v(void);
extern "C" void Cls_02127204_vf00(void);
extern "C" void Cls_02127204_vf01(void);


struct ManualAssetState { unsigned char pad[20]; void* common; void* pages[3]; unsigned char reserved[28]; };
struct ManualAssetEntry { unsigned int a, b; };
struct ManualAssetName { unsigned char bytes[21]; };
extern "C" ManualAssetState g_manualAssetState;
extern "C" unsigned char g_manualAssetAllocator[];
extern "C" ManualAssetEntry g_manualAssetEntries[];

struct ManualDestructorChain { ManualDestructorChain* next; void (*destructor)(void*, int); void* object; };
extern "C" unsigned int g_manualLocalGuard[1];
extern "C" ManualDestructorChain g_manualLocalDestructor;
extern "C" unsigned int g_manualIrqBase[];

extern "C" unsigned int g_mainInitState;
extern "C" unsigned char g_0212c4dc;
extern "C" unsigned char g_0212c5ac;
extern "C" unsigned short data_0212c510;
extern "C" unsigned char data_0212c4c8;
extern "C" unsigned int data_021870b0;
extern "C" unsigned char g_0212dd90[];
extern "C" void* (*g_0212c564)(void);
extern "C" void func_020830ec(void*);
struct GState49c0 { unsigned char pad[4]; unsigned short t; };
extern "C" GState49c0 g_021349c0;

// rom: 0x020c7da0 ManpagesNarc_Load
extern "C" void ManpagesNarc_Load(void)
{
    void* list[3];
    ManualAssetName name = data_020df1e8;
    for (int i = 0; i < 3; ++i) list[i] = &g_manualAssetEntries[i];
    func_020befd0(&g_manualAssetState, g_manualAssetAllocator, &name, (void*)data_021271ac, list);
}

// rom: 0x020c7e28 func_020c7e28
extern "C" void func_020c7e28(void)
{
    func_020bf05c((void*)(REGW_DATA(0x0218704c)));
}

// rom: 0x020c7e3c func_020c7e3c
extern "C" void func_020c7e3c(void)
{
    func_020bf06c(&g_manualAssetState, g_manualAssetAllocator);
}

// rom: 0x020c7e58 func_020c7e58
extern "C" void func_020c7e58(void)
{
    for (int i = 0; i < 3; ++i) {
        if (g_manualAssetState.pages[i]) {
            func_020c8094(g_manualAssetState.pages[i]);
            g_manualAssetState.pages[i] = 0;
        }
    }
    if (g_manualAssetState.common) {
        func_020c8094(g_manualAssetState.common);
        g_manualAssetState.common = 0;
    }
    _Z11Sound_Resetv();
    func_020c7ed4();
    MI_CpuFill8(&g_manualAssetState, 0, 64);
    func_020c8340(func_020c8104());
}

// rom: 0x020c7ed4 func_020c7ed4
extern "C" void func_020c7ed4(void)
{
    func_02012c40();
    func_02012e68();
    *(volatile unsigned int*)0x04001000 &= ~0x10000u;
    func_0201500c(0x1ff);
    func_02015b10(0, 0x06800000, 0xa4000);
    func_02015448();
    func_02015b10(0xc0, 0x07000000, 0x400);
    func_02015b10(0, 0x05000000, 0x400);
    func_02015b10(0xc0, 0x07000400, 0x400);
    func_02015b10(0, 0x05000400, 0x400);
    func_020148f0(1);
    func_02014af4(2);
    func_02012eec(1, 0, 0);
    *(volatile unsigned int*)0x04000000 = (*(volatile unsigned int*)0x04000000 & 0xffcfffefu) | 0x10;
    GX_SetBankForSubBG(4);
    func_02015120(8);
    func_0201c0e0();
    if (!func_0201c154((void*)(REGW_DATA(0x0212c57c)))) func_02019dd4();
    func_0201c1e8((void*)(REGW_DATA(0x0212c57c)));
    unsigned char* ctx = GetGlobalContext();
    func_0209a674(ctx + 4, 1, 15);
    ctx[24] = 1;
    *(int*)(ctx + 16) = 0;
    *(int*)(ctx + 20) = 0;
    func_02049a28();
    g_mainInitState = 0;
    func_0202a60c();
    *(volatile unsigned short*)0x05000000 = 0x6739;
    *(unsigned short*)(REGW_DATA(0x021355a0)) = 0x6739;
    func_0204bb9c();
    func_0204bbb8();
    Heap_Commit();
    func_0204a0b4();
    Msg_ResetAll();
    func_02082ee0(7);
    _Z19Screen3_SetVariant2v();
    func_020827a8(3);
    g_0212c4dc = 1;
}

// rom: 0x020c806c func_020c806c
extern "C" void* func_020c806c(int size)
{
    if (size <= 0) size = 1;
    void* result = NNS_FndAllocFromAllocator((void*)(REGW_DATA(0x02187050)), size);
    if (!result) return 0;
    return result;
}

// rom: 0x020c8094 func_020c8094
extern "C" void func_020c8094(void* p)
{
    if (p) NNS_FndFreeToAllocator((void*)(REGW_DATA(0x02187050)), p);
}

// rom: 0x020c80b0 func_020c80b0
extern "C" void func_020c80b0(void)
{
    unsigned char context[28];
    func_0200eec8(context);
    volatile unsigned int* irq = (volatile unsigned int*)&g_manualIrqBase + 0xc00;
    irq[0x3fe] |= 1;
    func_0200ef08(context);
    while (*(volatile unsigned short*)0x04000280 & 0x8000) {}
}

// rom: 0x020c8100 func_020c8100
extern "C" void func_020c8100(void)
{ }

// rom: 0x020c8104 func_020c8104
extern "C" ManualState* func_020c8104(void)
{
    if ((g_manualLocalGuard[0] & 1) == 0) {
        ManualState* state = (ManualState*)(REGW_DATA(0x0218709c));
        Cls_021271bc__ct(state);
        func_0200c574(state, Cls_021271bc_vf00, &g_manualLocalDestructor);
        g_manualLocalGuard[0] |= 1;
    }
    return (ManualState*)(REGW_DATA(0x0218709c));
}

// rom: 0x020c8158 func_020c8158
extern "C" void func_020c8158(ManualState* self)
{
    func_020c8170(self);
    self->enabled = 1;
}

// rom: 0x020c8170 func_020c8170
extern "C" void func_020c8170(ManualState* self)
{
    self->enabled = 0;
    self->locks = 0;
    self->restoreDisplay = 1;
    self->displayWasEnabled = 0;
    self->active = 0;
    self->pressed = 0;
    self->released = 0;
}

// rom: 0x020c8198 func_020c8198
extern "C" unsigned int func_020c8198(const void* self)
{ return *(const unsigned char*)((const char*)self + 4); }

// rom: 0x020c81a0 func_020c81a0
extern "C" void func_020c81a0(ManualState* self)
{
    if (!func_020c8198(self)) return;
    bool active = (int)(*(volatile unsigned short*)0x02ffffa8 & 0x8000) >> 15 != 0;
    self->pressed = !self->active && active;
    self->released = self->active && !active;
    self->active = active;
    if (self->pressed) {
        _Z12Sound_Reset2v();
        if (func_0201d550() == 1) {
            self->displayWasEnabled = func_02012e58() != 0;
            func_0201d514(0);
        }
    }
    if (self->active) {
        void* session = GetWirelessSession();
        int pending = Game_MgrCheck(session);
        if (self->locks == 0 && pending == 0)
            func_0201d038(12, 0x8000, 0);
    }
    if (self->released) _Z12Sound_Reset2v();
    if (self->active) return;
    if (self->restoreDisplay) {
        if (func_0201d550() == 0) {
            if (func_0201d514(1) && self->displayWasEnabled) {
                func_02012ea8();
                *(volatile unsigned int*)0x04001000 |= 0x10000;
            }
        }
    } else {
        if (func_0201d550() == 1) {
            self->displayWasEnabled = func_02012e58() != 0;
            func_0201d514(0);
        }
    }
}

// rom: 0x020c8314 func_020c8314
extern "C" unsigned int func_020c8314(ManualState* self)
{
    volatile unsigned short* ime = (volatile unsigned short*)0x04000208;
    unsigned int saved = *ime;
    *ime = 0;
    ++self->locks;
    unsigned int result = *ime;
    *ime = saved;
    return result;
}

// rom: 0x020c8340 func_020c8340
extern "C" unsigned int func_020c8340(ManualState* self)
{
    volatile unsigned short* ime = (volatile unsigned short*)0x04000208;
    unsigned int saved = *ime;
    *ime = 0;
    --self->locks;
    unsigned int result = *ime;
    *ime = saved;
    return result;
}

// rom: 0x020c836c Cls_021271bc__ct
extern "C" void Cls_021271bc__ct(ManualState* self)
{
    self->vtable = (void*)data_021271c4;
    self->enabled = 0;
    self->locks = 0;
    self->restoreDisplay = 1;
    self->displayWasEnabled = 0;
    self->active = 0;
    self->pressed = 0;
    self->released = 0;
}

// rom: 0x020c83a0 Cls_021271bc_vf00
extern "C" void Cls_021271bc_vf00(void)
{ }

// rom: 0x020c83a4 Cls_021271bc_vf01
extern "C" void* Cls_021271bc_vf01(void* self)
{
    _ZdaPv(self);
    return self;
}

// rom: 0x020c83b8 _Z10MainMode11v
extern "C" void _Z10MainMode11v(void) { data_021271cc[g_mode500[0]](); }

// rom: 0x020c83dc func_020c83dc
extern "C" void func_020c83dc(int x, int y)
{
    unsigned char* oam = g_0212dd90 + data_0212c4c8 * 0x400;
    unsigned int c = data_021870b0;
    // x term evaluated first so (y & 0xff) | 0x40000000 can reuse x's register (post-RA schedule)
    *(unsigned int*)(oam + 0x80) = (((unsigned int)x << 23) >> 7) | ((y & 0xff) | 0x40000000);
    *(unsigned short*)(oam + 0x84) = 0x5600;
    *(unsigned int*)(oam + 0x88) = ((y + data_020df200[c / 15]) & 0xff) | 0x4000 | 0x80000000 | (((unsigned int)(x - 1) << 23) >> 7);
    *(unsigned short*)(oam + 0x8c) = 0x5604;
    *(unsigned int*)(oam + 0x90) = ((y + 0x1f) & 0xff) | 0x40004000 | (((unsigned int)(x - 1) << 23) >> 7);
    *(unsigned short*)(oam + 0x94) = 0x560c;
    data_021870b0 = (c + 1) % 30;
}

// rom: 0x020c84ac Cls_021271bc_vf02
extern "C" asm void Cls_021271bc_vf02(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    bl GetWirelessSession
    ldr r0, =REGW_DATA(0x21870b0)
    mov r7, #0
    str r7, [r0]
    bl func_0202a60c
    bl func_0204bb9c
    bl func_0204bbb8
    bl func_02080e58
    bl Msg_ClearCounters
    bl Heap_Commit
    bl func_0204a0b4
    ldr r4, =0x6014000
    mov r0, r7
    mov r2, #0x4000
    mov r1, r4
    bl func_02015b10
    mov r6, #0x800
    sub r1, r4, #0x13000
    mov r0, r7
    mov r2, r6
    bl func_02015b10
    mov r0, #0x15
    bl func_02029b38
    mov r0, #0x1b
    bl func_02029fe8
    bl GetGlobalContext
    mov r1, #0x36
    bl _ZN11GameContext7getDataEj
    mov r5, #1
    mov r1, #0x10
    mov r2, r5
    bl a5_2029c60
    mov r0, r7
    mov r1, r7
    bl func_02029d0c
    mov r4, #0x5000000
    ldr r8, =REGW_DATA(0x21355a0)
    strh r7, [r4]
    mov r0, r5
    strh r7, [r8]
    bl _Z17Subtask_InitBgSubi
    add r1, r4, #0x400
    ldr r4, =0x4001000
    add r0, r6, #0x88
    ldr r2, [r4]
    bic r2, r2, #0x1f00
    str r2, [r4]
    strh r7, [r1]
    strh r7, [r8]
    bl func_0209b90c
    ldr r1, =data_020ce4d0
    ldr r0, =REGW_DATA(0x212c75c)
    ldrh r2, [r1, #0x24]
    ldrh r1, [r1, #0x2a]
    strh r2, [r0, #8]
    strh r7, [r0, #0xc]
    strh r7, [r0, #0xa]
    mov r2, #0x1340
    strh r2, [r0]
    strh r1, [r0, #0x14]
    strh r7, [r0, #0x18]
    strh r7, [r0, #0x16]
    ldrh r1, [r0]
    orr r1, r1, #0x1b40
    strh r1, [r0]
    bl Tiny_14_02026774
    bl func_02012ea8
    ldr r0, [r4]
    orr r0, r0, #0x10000
    str r0, [r4]
    bl GetGlobalContext
    ldr r8, =data_021271cc
    add r0, r0, #0x1bc
    str r0, [r8, #0x3c]
    bl func_02056ee0
    cmp r0, #4
    addls pc, pc, r0, lsl #2
    b _L20c86d4
    b _L20c85fc
    b _L20c86a4
    b _L20c86d4
    b _L20c8628
    b _L20c8660
_L20c85fc:
    ldr r1, [r8, #8]
    mov r0, #5
    mov r2, #0x600
    bl MIi_CpuClear16
    ldr r1, =REGW_DATA(0x212c4dc)
    mov r3, #0x14
    ldr r0, =REGW_DATA(0x21349c0)
    mov r2, #8
    strb r3, [r1]
    strh r2, [r0, #4]
    b _L20c86d4
_L20c8628:
    ldr r1, [r8, #8]
    mov r0, #5
    mov r2, #0x600
    bl MIi_CpuClear16
    ldr r1, =data_021271d4
    sub r0, r6, #0xd
    bl func_0204c4bc
    ldr r1, =REGW_DATA(0x21349c0)
    mov r3, #0xb4
    ldr r0, =REGW_DATA(0x212c4dc)
    mov r2, #0xa
    strh r3, [r1, #4]
_L20c8658:
    strb r2, [r0]
    b _L20c86d4
_L20c8660:
    ldr r1, [r8, #8]
    mov r0, #5
    mov r2, #0x600
    bl MIi_CpuClear16
    ldr r1, =data_021271d4
    add r0, r5, #0x7f0
    bl func_0204c4bc
    ldr r1, [r4]
    mov r0, r7
    bic r1, r1, #0x10000
    str r1, [r4]
    bl func_020827a8
    ldr r1, =REGW_DATA(0x212c508)
    ldr r0, =REGW_DATA(0x212c4dc)
    mov r2, #0xff
    strb r7, [r1]
    b _L20c8658
_L20c86a4:
    ldr r1, [r8, #8]
    mov r0, #5
    mov r2, #0x600
    bl MIi_CpuClear16
    ldr r1, =data_021271d4
    sub r0, r6, #0xd
    bl func_0204c4bc
    ldr r0, =REGW_DATA(0x212c4dc)
    ldr r1, =REGW_DATA(0x21349c0)
    mov r2, #0xb4
    strh r2, [r1, #4]
    strb r7, [r0]
_L20c86d4:
    mov r0, #0
    mov r1, #8
    bl Pad_SetBlend
    ldr r0, =g_mode500
    ldrb r1, [r0]
    add r1, r1, #1
    strb r1, [r0]
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x020c8724 Cls_021271bc_vf03
extern "C" asm void Cls_021271bc_vf03(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    ldr r5, =REGW_DATA(0x212c5ac)
    ldr r4, =REGW_DATA(0x21349c0)
    bl GetGlobalContext
    mov r1, #0x5f
    bl _ZN11GameContext7getDataEj
    mov r1, #0x15
    mov r2, #1
    bl a5_2029c60
    ldr r6, =REGW_DATA(0x212c4dc)
    ldrb r0, [r6]
    cmp r0, #0xb
    bgt _L20c8790
    bge _L20c8904
    cmp r0, #2
    bgt _L20c8784
    cmp r0, #0
    blt _L20c8964
    beq _L20c87b4
    cmp r0, #1
    beq _L20c8844
    cmp r0, #2
    beq _L20c88a4
    b _L20c8964
_L20c8784:
    cmp r0, #0xa
    beq _L20c88c4
    b _L20c8964
_L20c8790:
    cmp r0, #0x14
    bgt _L20c87a8
    bge _L20c8954
    cmp r0, #0xc
    beq _L20c8944
    b _L20c8964
_L20c87a8:
    cmp r0, #0xff
    beq _L20c8958
    b _L20c8964
_L20c87b4:
    ldrb r0, [r5]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
    ldrh r0, [r4, #4]
    cmp r0, #0
    bne _L20c8838
    mov r5, #0x94
    mov r1, r5
    mov r0, #0xe0
    bl func_020c83dc
    ldr r0, =REGW_DATA(0x212c510)
    ldrh r0, [r0]
    tst r0, #1
    beq _L20c8964
_L20c87ec:
    mov r0, #0x3e
    bl a5_sound
    mov r1, r5
    mov r0, #0x140
    bl func_020c83dc
    ldr r1, =data_021271cc
    mov r0, #5
    ldr r1, [r1, #8]
    mov r2, #0x600
    bl MIi_CpuClear16
    ldr r0, =0x7f7
    ldr r1, =data_021271d4
    bl func_0204c4bc
    ldrb r0, [r6]
    mov r1, #0x78
    strh r1, [r4, #4]
    add r0, r0, #1
    strb r0, [r6]
    b _L20c8964
_L20c8838:
    sub r0, r0, #1
    strh r0, [r4, #4]
    b _L20c8964
_L20c8844:
    mov r0, #0x140
    mov r1, #0x94
    bl func_020c83dc
    ldrh r0, [r4, #4]
    cmp r0, #0x3c
    bne _L20c8860
    bl Save_InitDefaultImage
_L20c8860:
    ldrh r0, [r4, #4]
    sub r0, r0, #1
    strh r0, [r4, #4]
    ldrh r0, [r4, #4]
    cmp r0, #0
    bne _L20c8964
_L20c8878:
    mov r4, #8
    mov r1, r4
    mov r0, #1
    bl Pad_SetBlend
    add r0, r4, #0x880
    bl func_0209b880
    ldr r0, =REGW_DATA(0x212c4dc)
    ldrb r1, [r0]
    add r1, r1, #1
    strb r1, [r0]
    b _L20c8964
_L20c88a4:
    ldrb r0, [r5]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
_L20c88b0:
    mov r0, #0
    bl func_02082ee0
    mov r0, #2
    bl func_020827a8
    b _L20c8964
_L20c88c4:
    ldrb r0, [r5]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
    ldrh r0, [r4, #4]
    cmp r0, #0
    bne _L20c8900
    mov r5, #0x94
    mov r1, r5
    mov r0, #0xe0
    bl func_020c83dc
    ldr r0, =REGW_DATA(0x212c510)
    ldrh r0, [r0]
    tst r0, #1
    beq _L20c8964
    b _L20c87ec
_L20c8900:
    b _L20c8838
_L20c8904:
    mov r0, #0x140
    mov r1, #0x94
    bl func_020c83dc
    ldrh r0, [r4, #4]
    cmp r0, #0x3c
    bne _L20c8928
    mov r0, #0
 dcd REGW(0xfa02f9ee, 0xfa02f9ee, 0xfa02fa17) // blx arm9i_021870e0
    bl Save_InitDefaultImage
_L20c8928:
    ldrh r0, [r4, #4]
    sub r0, r0, #1
    strh r0, [r4, #4]
    ldrh r0, [r4, #4]
    cmp r0, #0
    bne _L20c8964
    b _L20c8878
_L20c8944:
    ldrb r0, [r5]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
    b _L20c88b0
_L20c8954:
    b _L20c88b0
_L20c8958:
    ldrb r0, [r5]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
_L20c8964:
    ldr r0, =REGW_DATA(0x212c564)
    ldr r0, [r0]
    blx r0
 dcd REGW(0xfafee9dd, 0xfafee9dd, 0xfafee9bd) // blx func_020830ec
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x020c8998 _Z10MainMode12v
extern "C" void _Z10MainMode12v(void) { data_0212720c[g_mode500[0]](); }

// rom: 0x020c89bc Cls_02127204_vf00
extern "C" asm void Cls_02127204_vf00(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    bl GetWirelessSession
    bl func_0202a60c
    bl func_0204bb9c
    bl func_0204bbb8
    bl func_02080e58
    bl Msg_ClearCounters
    bl Heap_Commit
    bl func_0204a0b4
    ldr r4, =0x6014000
    mov r6, #0
    mov r0, r6
    mov r2, #0x4000
    mov r1, r4
    bl func_02015b10
    sub r1, r4, #0x13000
    mov r0, r6
    mov r2, #0x800
    bl func_02015b10
    mov r0, #0x15
    bl func_02029b38
    mov r0, #0x1b
    bl func_02029fe8
    mov r0, r6
    mov r1, r6
    bl func_02029d0c
    mov r0, #0x5000000
    strh r6, [r0]
    ldr r0, =REGW_DATA(0x21355a0)
    ldr r5, =0x4001000
    strh r6, [r0]
    ldr r0, [r5]
    mov r4, #8
    bic r0, r0, #0x1f00
    str r0, [r5]
    mov r0, r4
    bl func_020827a8
    ldr r1, =data_020ce4d0
    ldr r0, =REGW_DATA(0x212c75c)
    ldrh r2, [r1, #0x24]
    ldrh r1, [r1, #0x2a]
    strh r2, [r0, #8]
    strh r6, [r0, #0xc]
    strh r6, [r0, #0xa]
    mov r2, #0x1340
    strh r2, [r0]
    strh r1, [r0, #0x14]
    strh r6, [r0, #0x18]
    strh r6, [r0, #0x16]
    bl Tiny_14_02026774
    bl func_02012ea8
    ldr r0, [r5]
    orr r0, r0, #0x10000
    str r0, [r5]
    bl GetGlobalContext
    add r2, r0, #0x1bc
    ldr r1, =data_0212720c
    mov r5, #0x600
    str r2, [r1, #0x3c]
    ldr r1, [r1, #8]
    mov r0, #5
    mov r2, r5
    bl MIi_CpuClear16
    ldr r1, =data_02127214
    add r0, r5, #0x1f4
    bl func_0204c4bc
    bl GetGlobalContext
    add r0, r0, #0x1f8
    bl func_0209eb70
    ldr r2, =REGW_DATA(0x21349c0)
    mov r3, #0xb4
    mov r1, r4
    mov r0, r6
    strh r3, [r2, #4]
    bl Pad_SetBlend
    ldr r1, =g_mode500
    ldr r0, =REGW_DATA(0x212c4dc)
    ldrb r2, [r1]
    strb r6, [r0]
    add r0, r2, #1
    strb r0, [r1]
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x020c8b2c Cls_02127204_vf01
extern "C" void Cls_02127204_vf01(void)
{
    unsigned char* ctx = GetGlobalContext();
    switch (g_0212c4dc) {
    case 0:
        if (g_0212c5ac) return;
        if (g_021349c0.t != 0) {
            g_021349c0.t--;
            if (g_021349c0.t == 0) func_0209ecbc(ctx + 0x1f8);
        } else {
            _ZN12Cls_0211c6e05setupEi(ctx + 0x1f8, data_0212c4c8);
            if (data_0212c510 & 1) {
                a5_sound(0x3e);
                Pad_SetBlend(3, 8);
                func_0209b9cc(0x888);
                unsigned char s = *(volatile unsigned char*)&g_0212c4dc;
                g_021349c0.t = 4;
                g_0212c4dc = s + 1;
            }
        }
        break;
    case 1:
        if (g_0212c5ac) return;
        if (g_021349c0.t != 0) {
            g_021349c0.t--;
            if (g_021349c0.t == 0) {
                func_02082ee0(7);
                _Z19Screen3_SetVariant2v();
                func_020827a8(3);
                g_0212c4dc = 1;
            }
        }
        break;
    }
    func_020830ec(g_0212c564());
}
