#define EXTERN_C_DECL extern "C"

#include "region.h"
#include "manual_asset.h"
#include "save_error_mode.h"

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
extern "C" void func_02015b10(unsigned int value, void* dst, unsigned int size);

extern "C" void func_0201c1e8(...);
extern "C" void func_02029b38(int n);

extern "C" void func_0209a674(...);
extern "C" void _Z17Subtask_InitBgSubi(int n);
extern "C" void func_02029fe8(int n);

extern "C" void func_02049a28(...);
extern "C" void func_0209b90c(int n);
extern "C" void func_02029d0c(int a, int b);

extern "C" void func_0202a60c(...);
extern "C" void _Z12Sound_Reset2v(...);
extern "C" const unsigned short data_020ce4d0[];

extern "C" void func_0204bb9c(...);
extern "C" int func_0201d550(void);
extern "C" void Tiny_14_02026774(...);
extern "C" unsigned char* _ZN11GameContext7getDataEj(void* ctx, unsigned int id);

extern "C" void func_0204bbb8(...);
extern "C" int func_02012e58(void);
extern "C" unsigned int func_02056ee0(void);
extern "C" void a5_2029c60(void* data, int a, int b);
extern "C" unsigned char* GetGlobalContext(void);
extern "C" void func_0209ecbc(...);

extern "C" void Heap_Commit(...);
extern "C" int func_0201d514(int enabled);
extern "C" void MIi_CpuClear16(unsigned short value, void* dst, int size);
extern "C" void _ZN12Cls_0211c6e05setupEi(...);

extern "C" void func_0204a0b4(...);
extern "C" void* GetWirelessSession(void);
struct MessageBox;
extern "C" MessageBox data_021271d4;
extern "C" void Save_InitDefaultImage(...);
extern "C" unsigned char data_02127214[];
extern "C" void a5_sound(int id);

extern "C" struct ManualAssetName data_020df1e8;
extern "C" void Msg_ResetAll(...);
extern "C" int Game_MgrCheck(void* session);
extern "C" unsigned int func_0204c4bc(void* id, MessageBox* p);
extern "C" void func_0209b880(int n);
extern "C" void func_0209eb70(void* p);
extern "C" void func_0209b9cc(...);

extern "C" const char data_021271ac[];
extern "C" void _Z19Screen3_SetVariant2v(...);
extern "C" void func_0200eec8(...);
extern "C" void func_0201d038(...);
extern "C" void Pad_SetBlend(unsigned char a, unsigned char b);
extern "C" void func_02082ee0(int n);

extern "C" void func_020827a8(int mode);
extern "C" void* NNS_FndAllocFromAllocator(SDKAllocator* allocator, unsigned int size);
extern "C" void NNS_FndFreeToAllocator(SDKAllocator* allocator, void* p);
extern "C" void func_0200ef08(...);
extern "C" void func_0200c574(...);
extern "C" void func_02012ea8(...);
extern "C" void data_021271c4(...);
extern "C" void _ZdaPv(void* p);
// The assembly data unit groups the two dispatch pointers and a 56-byte message
// descriptor; data_021271d4 labels the descriptor at data_021271cc + 8.
struct MessageBox {
    unsigned short* tilemap;
    unsigned char* glyphBuffer;
    unsigned char reserved[0x2c];
    void* interpreter;
};
struct Mode11Data { void (* const handlers[2])(); MessageBox box; };
extern "C" Mode11Data data_021271cc;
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


struct ManualAssetName { char bytes[21]; };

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
extern "C" unsigned short g_021355a0;
extern "C" unsigned char g_subModeReq;    // 0x0212C508
// The startup display block at 0x0212C75C: control word plus the two BG offset triples.
struct MainStartup {
    unsigned short ctrl, pad2[3];
    unsigned short f8, fa, fc, padE[3];
    unsigned short f14, f16, f18;
};
extern "C" MainStartup g_0212c75c;

// rom: 0x020c7da0 ManpagesNarc_Load
extern "C" void ManpagesNarc_Load(void)
{
    NNSG2dFont* list[3];
    ManualAssetName name = data_020df1e8;
    for (int i = 0; i < 3; ++i) list[i] = &g_manualAssetState.fonts[i];
    func_020befd0(&g_manualAssetState.viewer, &g_manualAssetState.allocator, name.bytes, data_021271ac, list);
}

// rom: 0x020c7e28 func_020c7e28
extern "C" void func_020c7e28(void)
{
    func_020bf05c(&g_manualAssetState.viewer);
}

// rom: 0x020c7e3c func_020c7e3c
extern "C" void func_020c7e3c(void)
{
    func_020bf06c(&g_manualAssetState.viewer, &g_manualAssetState.allocator);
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
    func_02015b10(0, (void*)0x06800000, 0xa4000);
    func_02015448();
    func_02015b10(0xc0, (void*)0x07000000, 0x400);
    func_02015b10(0, (void*)0x05000000, 0x400);
    func_02015b10(0xc0, (void*)0x07000400, 0x400);
    func_02015b10(0, (void*)0x05000400, 0x400);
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
    void* result = NNS_FndAllocFromAllocator(&g_manualAssetState.allocator, size);
    if (!result) return 0;
    return result;
}

// rom: 0x020c8094 func_020c8094
extern "C" void func_020c8094(void* p)
{
    if (p) NNS_FndFreeToAllocator(&g_manualAssetState.allocator, p);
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
extern "C" void _Z10MainMode11v(void) { data_021271cc.handlers[g_mode500[0]](); }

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
#pragma push
#pragma opt_propagation off
// Sets up main mode 11, the screen shown when the save file can't be used: clears both screens, then shows the
// message for what is wrong with the file and picks the phase Cls_021271bc_vf03 goes on from.
extern "C" void Cls_021271bc_vf02(void)
{
    // Clear what the previous mode left
    GetWirelessSession();
    data_021870b0 = 0;    // the A button prompt's animation
    func_0202a60c();
    func_0204bb9c();
    func_0204bbb8();
    func_02080e58();
    Msg_ClearCounters();
    Heap_Commit();
    func_0204a0b4();

    func_02015b10(0, (void*)0x6014000, 0x4000);
    func_02015b10(0, (void*)0x6001000, 0x800);
    func_02029b38(0x15);
    func_02029fe8(0x1b);
    a5_2029c60(_ZN11GameContext7getDataEj(GetGlobalContext(), 0x36), 0x10, 1);
    func_02029d0c(0, 0);

    // Black backdrops, and nothing shown on the lower screen yet
    *(volatile unsigned short*)0x05000000 = 0;
    g_021355a0 = 0;
    _Z17Subtask_InitBgSubi(1);
    *(volatile unsigned int*)0x04001000 &= ~0x1f00;
    *(volatile unsigned short*)0x05000400 = 0;
    g_021355a0 = 0;
    func_0209b90c(0x888);

    // The message's background
    int zero = 0;
    g_0212c75c.f8 = data_020ce4d0[0x24 / 2];
    g_0212c75c.fc = zero;
    int control = 0x1340;
    g_0212c75c.fa = zero;
    g_0212c75c.ctrl = control;
    g_0212c75c.f14 = data_020ce4d0[0x2a / 2];
    g_0212c75c.f18 = zero;
    g_0212c75c.f16 = zero;
    g_0212c75c.ctrl |= 0x1b40;
    Tiny_14_02026774();

    // Turn both screens on
    func_02012ea8();
    *(volatile unsigned int*)0x04001000 |= 0x10000;

    data_021271cc.box.interpreter = GetGlobalContext() + 0x1bc;
    unsigned char phase;
    switch (func_02056ee0()) {
    case SAVE_STATUS_OK:
        MIi_CpuClear16(MESSAGE_TILEMAP_BLANK, data_021271cc.box.tilemap, MESSAGE_TILEMAP_SIZE);
        {
            phase = SAVE_ERROR_PHASE_LEAVE;
            unsigned short frames = 8;
            unsigned char* phaseState = &g_0212c4dc;
            GState49c0* timer = &g_021349c0;
            *phaseState = phase;
            timer->t = frames;
        }
        break;
    case SAVE_STATUS_FATAL_3:
        MIi_CpuClear16(MESSAGE_TILEMAP_BLANK, data_021271cc.box.tilemap, MESSAGE_TILEMAP_SIZE);
        func_0204c4bc((void*)SAVE_ERROR_MSG_RENEW, &data_021271d4);
        {
            unsigned short frames = SAVE_ERROR_WAIT_FRAMES;
            phase = SAVE_ERROR_PHASE_FATAL_3;
            GState49c0* timer = &g_021349c0;
            timer->t = frames;
            g_0212c4dc = phase;
        }
        break;
    case SAVE_STATUS_FATAL_4:
        MIi_CpuClear16(MESSAGE_TILEMAP_BLANK, data_021271cc.box.tilemap, MESSAGE_TILEMAP_SIZE);
        func_0204c4bc((void*)SAVE_ERROR_MSG_STOPPED, &data_021271d4);
        *(volatile unsigned int*)0x04001000 &= ~0x10000;    // the lower screen stays off
        func_020827a8(0);
        phase = SAVE_ERROR_PHASE_STOPPED;
        g_subModeReq = 0;
        g_0212c4dc = phase;
        break;
    case SAVE_STATUS_UNREADABLE:
        MIi_CpuClear16(MESSAGE_TILEMAP_BLANK, data_021271cc.box.tilemap, MESSAGE_TILEMAP_SIZE);
        func_0204c4bc((void*)SAVE_ERROR_MSG_RENEW, &data_021271d4);
        {
            unsigned short frames = SAVE_ERROR_WAIT_FRAMES;
            GState49c0* timer = &g_021349c0;
            timer->t = frames;
            g_0212c4dc = SAVE_ERROR_PHASE_UNREADABLE;
        }
        break;
    }
    Pad_SetBlend(0, 8);    // fade in
    g_mode500[0]++;
}
#pragma pop

// rom: 0x020c8724 Cls_021271bc_vf03
#pragma thumb on
extern "C" void arm9i_021870e0(int);
#pragma thumb on
#pragma thumb off
extern "C" void Arm9i_021870e0(int);
#pragma push
#pragma opt_lifetimes off
// Runs main mode 11, the save error screen Cls_021271bc_vf02 set up, by its phase (g_0212c4dc): waits for A, makes a
// new save file while a message says so, fades out and goes to main mode 0. Some errors just stay on the screen.
extern "C" void Cls_021271bc_vf03(void)
{
    GState49c0* timer = &g_021349c0;
    a5_2029c60(_ZN11GameContext7getDataEj(GetGlobalContext(), 0x5f), 0x15, 1);
    // g_0212c5ac is set while the screen fades
    switch (*(volatile unsigned char*)&g_0212c4dc) {
    case SAVE_ERROR_PHASE_UNREADABLE:
        if (*(volatile unsigned char*)&g_0212c5ac) return;
        if (!timer->t) {
            func_020c83dc(A_PROMPT_X, A_PROMPT_Y);
            if (data_0212c510 & 1) {    // A
                a5_sound(0x3e);
                func_020c83dc(A_PROMPT_X_HIDDEN, A_PROMPT_Y);
                MIi_CpuClear16(MESSAGE_TILEMAP_BLANK, data_021271cc.box.tilemap, MESSAGE_TILEMAP_SIZE);
                func_0204c4bc((void*)SAVE_ERROR_MSG_WORKING, &data_021271d4);
                unsigned int phase = g_0212c4dc;
                timer->t = SAVE_ERROR_RENEW_FRAMES;
                g_0212c4dc = phase + 1;
            }
        } else { --timer->t; }
        break;
    case SAVE_ERROR_PHASE_RENEW:
        func_020c83dc(A_PROMPT_X_HIDDEN, A_PROMPT_Y);
        if (timer->t == SAVE_ERROR_RENEW_AT) Save_InitDefaultImage();
        --timer->t;
        if (!timer->t) {
            Pad_SetBlend(1, 8);    // fade out
            func_0209b880(0x888);
            ++g_0212c4dc;
        }
        break;
    case SAVE_ERROR_PHASE_FADE_OUT:
        if (*(volatile unsigned char*)&g_0212c5ac) return;
        func_02082ee0(0); func_020827a8(2); break;

    case SAVE_ERROR_PHASE_FATAL_3:
        if (*(volatile unsigned char*)&g_0212c5ac) return;
        if (!timer->t) {
            func_020c83dc(A_PROMPT_X, A_PROMPT_Y);
            if (data_0212c510 & 1) {    // A
                a5_sound(0x3e);
                func_020c83dc(A_PROMPT_X_HIDDEN, A_PROMPT_Y);
                MIi_CpuClear16(MESSAGE_TILEMAP_BLANK, data_021271cc.box.tilemap, MESSAGE_TILEMAP_SIZE);
                func_0204c4bc((void*)SAVE_ERROR_MSG_WORKING, &data_021271d4);
                unsigned int phase = g_0212c4dc;
                timer->t = SAVE_ERROR_RENEW_FRAMES;
                g_0212c4dc = phase + 1;
            }
        } else { --timer->t; }
        break;
    case SAVE_ERROR_PHASE_FATAL_3_RENEW:
        func_020c83dc(A_PROMPT_X_HIDDEN, A_PROMPT_Y);
        if (timer->t == SAVE_ERROR_RENEW_AT) {
            Arm9i_021870e0(0);    // 0: the dataPub archive, where the save file is
            Save_InitDefaultImage();
        }
        --timer->t;
        if (!timer->t) {
            Pad_SetBlend(1, 8);
            func_0209b880(0x888);
            ++g_0212c4dc;
        }
        break;
    case SAVE_ERROR_PHASE_FATAL_3_FADE_OUT:
        if (*(volatile unsigned char*)&g_0212c5ac) return;
        func_02082ee0(0); func_020827a8(2); break;

    case SAVE_ERROR_PHASE_LEAVE:
        func_02082ee0(0); func_020827a8(2); break;
    case SAVE_ERROR_PHASE_STOPPED:
        if (*(volatile unsigned char*)&g_0212c5ac) return;
        break;
    default: break;
    }
    void* current = g_0212c564();
    func_020830ec(current);
}
#pragma pop
// rom: 0x020c8998 _Z10MainMode12v
extern "C" void _Z10MainMode12v(void) { data_0212720c[g_mode500[0]](); }

// rom: 0x020c89bc Cls_02127204_vf00
#pragma push
#pragma opt_propagation off
extern "C" void Cls_02127204_vf00(void)
{
    GetWirelessSession();
    func_0202a60c();
    func_0204bb9c();
    func_0204bbb8();
    func_02080e58();
    Msg_ClearCounters();
    Heap_Commit();
    func_0204a0b4();

    func_02015b10(0, (void*)0x6014000, 0x4000);
    func_02015b10(0, (void*)0x6001000, 0x800);
    func_02029b38(0x15);
    func_02029fe8(0x1b);
    func_02029d0c(0, 0);

    *(volatile unsigned short*)0x05000000 = 0;
    g_021355a0 = 0;
    *(volatile unsigned int*)0x04001000 &= ~0x1f00;
    func_020827a8(8);

    int zero = 0;
    g_0212c75c.f8 = data_020ce4d0[0x24 / 2];
    g_0212c75c.fc = zero;
    int control = 0x1340;
    g_0212c75c.fa = zero;
    g_0212c75c.ctrl = control;
    g_0212c75c.f14 = data_020ce4d0[0x2a / 2];
    g_0212c75c.f18 = zero;
    g_0212c75c.f16 = zero;
    Tiny_14_02026774();
    func_02012ea8();
    *(volatile unsigned int*)0x04001000 |= 0x10000;

    ((Mode11Data*)data_0212720c)->box.interpreter = GetGlobalContext() + 0x1bc;
    MIi_CpuClear16(5, ((Mode11Data*)data_0212720c)->box.tilemap, 0x600);
    func_0204c4bc((void*)0x7f4, (MessageBox*)data_02127214);
    func_0209eb70(GetGlobalContext() + 0x1f8);
    g_021349c0.t = 0xb4;
    Pad_SetBlend(0, 8);
    unsigned char mode = *(volatile unsigned char*)g_mode500;
    g_0212c4dc = 0;
    g_mode500[0] = mode + 1;
}
#pragma pop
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
