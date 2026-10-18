// Cluster 0x0205069c-0x020531c8 - display / scroll / camera init & state machines.
// Immediately after main() (0x02005084) and the early libc units: this is the video subsystem
// (display control, palettes, scroll/sprite objects) plus the wireless-camera state machines that
// main()'s frame loop drives.
//
// All the code here pokes three global blobs directly:
//   0x021349c0  "g_vid"  the video state record (state/timer bytes, u16 x/y at +0x32/+0x36)
//   0x0212c5ac  "g_cam"  the camera / sprite-state block (+7 .. +0xF bytes, +0xC u32 pointer)
//   0x0212c75c  "g_bg"   the background control block (+8 x/y, +0x24, +0x30, +0x66, +0x68)
#define EXTERN_C_DECL extern "C"

#include "regiona7.h"
#include "s3_Context.h"
#include "../region.h"

extern "C" void data_02104a40(...);

extern "C" void Video_ApplyPaletteFrame(...);
EXTERN_C_DECL void (*data_02104a90[])(void);

extern "C" void data_02104a24(...);

extern "C" void Video_FrameStart(...);

extern "C" void Actor_ClearSlotFlags(...);
extern "C" void Wireless_UpdateFlags(...);

extern "C" void Palette_InitFromGameContext(...);
extern "C" void Rand_Spread(...);

extern "C" void Msg_ClearCounters(...);
extern "C" void wifi_PowerOffReset(...);

extern "C" void MM06_BlitVram(...);
extern "C" void OS_WaitVBlankIntr(...);

extern "C" void MM06_BlitVramStep(...);
extern "C" void Cls_0211b0cc__vptr_user1(...);

extern "C" void Msg_Select(...);
extern "C" void wifi_Reset(...);

extern "C" void data_020ce4d0(...);
extern "C" void _ZN11GameContext7getDataEj(...);
extern "C" void Slot50_table(...);

extern "C" void Tiny_14_02026774(...);
extern "C" void a5_2029c60(...);
extern "C" void En_spawnKind86(...);
extern "C" void Sprite_InitScrollTargets(...);
extern "C" void func_02015b10(...);
extern "C" void wcscpy(...);

extern "C" void F_02076858(...);
extern "C" void Cls_020463f0(...);
extern "C" void En_setKindFlags(...);
extern "C" void StateMachine_ResetPhase(...);
extern "C" void StateMachine_Advance(...);
extern "C" void Sprite_SetScrollTarget(...);
extern "C" void data_020d80d8(...);
extern "C" void wifi_StartConnect(...);

extern "C" void MIi_CpuCopyFast(...);
extern "C" void Video_StartTransition(...);
extern "C" void data_02104a58(...);
extern "C" void Palette_Blend(...);
extern "C" void data_02104a74(...);
extern "C" void Scroll_EaseStep(...);
extern "C" void g_frameCounter(...);
EXTERN_C_DECL u8 g_mode500[];
extern "C" void f2076804(...);
extern "C" void wifi_SetEntry(...);
EXTERN_C_DECL u32 data_02104a20[];
EXTERN_C_DECL void Pad_SetBlend(u32 kind, u32 arg);
EXTERN_C_DECL void a5_sound(s32 id);
EXTERN_C_DECL s32 a5_alloc(s32 size, s32 align);
EXTERN_C_DECL void Ent_Free(void* node);
EXTERN_C_DECL u8 En_table[];
EXTERN_C_DECL u32 En_sharedState[];
EXTERN_C_DECL u8 data_02104a30[];
EXTERN_C_DECL u8 data_02104ab0[];
EXTERN_C_DECL int L_02085a88(Cam* self, void* node, int a, int b);
EXTERN_C_DECL void Scroll_SetTarget(Cam* c, const Point2* target, int total);
EXTERN_C_DECL void Sprite_SetMode(int a, int b);
EXTERN_C_DECL void* GetWirelessSession(void);
EXTERN_C_DECL int _Z11Game_IsBusyv(void* ctx);
EXTERN_C_DECL u8 data_02134d3c[];
EXTERN_C_DECL u8 data_0217d384[];
EXTERN_C_DECL u8 data_0212c514[];
EXTERN_C_DECL u8 data_0212c530[];

#define G_CAM  ((Cam*)g_0212c5ac)
#define G_VID  ((Cam*)g_021349c0)

// rom: 0x0205069c SetScrollTarget
void SetScrollTarget(Cam* c, const Point2* target, int total)
{
    if (total == 0)
        total = 1;
    c->step = 0;
    c->total = (u8)total;
    c->fromX = c->posX;
    c->fromY = c->posY;
    c->toX = target->x;
    c->toY = target->y;
}

// rom: 0x020506d8 ScrollUpdate
int Scroll_Update(Cam* c)
{
    if (c->step >= c->total) {
        c->posX = c->toX;
        c->posY = c->toY;
        return 1;
    }
    s16 fx = c->fromX;
    c->step++;
    int d = c->toX - fx;
    c->posX = fx + (s16)((d * c->step << 8) / c->total >> 8);
    s16 fy = c->fromY;
    int e = c->toY - fy;
    c->posY = fy + (s16)((e * c->step << 8) / c->total >> 8);
    return 0;
}

// rom: 0x0205076c FindNearestNode
int Scroll_FindNearest(Cam* self, int a, int b)
{
    u16 bestDist;
    u8 i;
    u8 best;
    best = 0xff;
    bestDist = 0xffff;
    for (i = 0; i < g_0212c7c8; i++) {
        Cam* rec = (Cam*)(En_table + i * 0x94);
        if (L_02085a88(self, (void*)NODE(rec), a, b)) {
            Cam* n = (Cam*)NODE(rec);
            s16 dy = n->posY - self->posY;
            s16 dx = n->posX - self->posX;
            u16 d = (s16)-dx + (s16)-dy;
            if (bestDist > d) {
                bestDist = d;
                best = i;
            }
        }
    }
    return best;
}

// rom: 0x02050840 ResetIfNoAnim
void Sprite_ResetAnimState(Cam* s)
{
    if (g_0212c5bc[0x12] != 0)
        s->f15 = 6;
    if (((u8(*)[0x94])g_0212ceb5)[s->ready][0] == 0)
        s->f15 = 6;
}

// rom: 0x02050880 PaletteFade
asm void PaletteFade(int a, int b)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    mov r0, r0, lsl #3
    mul ip, r0, r1
    rsb lr, r1, #0x100
    ldr r0, =REGW(0x216fd04, 0x216fce4, 0x216fdc4)
    ldr r2, =REGW(0x2170104, 0x21700e4, 0x21701c4)
    mov r1, #0
_L205089c:
    mov r3, #0x10
_L20508a0:
    ldrh r5, [r0], #2
    sub r3, r3, #1
    ands r3, r3, #0xff
    mov r4, r5, lsr #5
    mov r6, r5, lsl #0x1b
    mov r5, r4, lsl #0x1b
    mov r4, r4, lsr #5
    mov r8, r6, lsr #0x18
    mov r5, r5, lsr #0x18
    mov r4, r4, lsl #0x1b
    mov r6, r4, lsr #0x18
    mla r7, r8, lr, ip
    mla r4, r5, lr, ip
    mla r5, r6, lr, ip
    mov r6, r4, lsr #0xb
    mov r4, r7, lsr #0xb
    mov r5, r5, lsr #0xb
    orr r4, r4, r6, lsl #5
    orr r4, r4, r5, lsl #10
    strh r4, [r2], #2
    bne _L20508a0
    add r1, r1, #1
    and r1, r1, #0xff
    cmp r1, #0x20
    blo _L205089c
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x02050910 func_02050910
extern "C" void func_02050910(void)
{
    *(u32*)(g_0216fcf8 + 8) = 0;
}

// rom: 0x02050924 SetupDisplay
void SetupDisplay(Cam* self)
{
    u16 w = self->width;
    if (w > 0xc0)
        w = 0xc0;
    w &= 0xfff8;
    if (*(u16*)(g_0216fcf8 + 2) != w) {
        func_02049c7c(w << 8, w << 8, (0x100 - w) << 8);
        if (w != 0)
            func_02049c7c(0, 0x10000, w << 8);
        *(u16*)(g_0216fcf8 + 2) = w;
    }
    if (g_0212c5ac[0] != 0 || g_0216fcf8[0] != 0) {
        switch (g_0212c5ac[1]) {
        case 0:
        case 2:
        case 4:
        case 5:
            Palette_Blend(g_0212c5ac[7], *(s16*)(g_0212c5ac + 8));
            break;
        case 1:
        case 3:
            Palette_Blend(g_0212c5ac[7], 0x100 - *(s16*)(g_0212c5ac + 8));
            break;
        }
    }
    g_0216fcf8[0] = g_0212c5ac[0];
    func_020152c8();
    func_02015030(0x20);
    func_02015030(0x40);
    MIi_CpuCopyFast(*(u32*)(g_0216fcf8 + 8) ? g_0216fd04 : g_02170104, (void*)0x06896000, 0x400);
    func_02014c24(0x60);
}

// rom: 0x02050a50 InitVideoState
void InitVideoState(void)
{
    func_02082c54((void*)SetupDisplay);
    *(u16*)(g_0216fcf8 + 2) = 0xffff;
    func_020152ec();
    {
        u32 n;
        void* data = ((GameContext*)GetGlobalContext())->getDataSize(&n, 0x3b);
        Mem_Copy(data, g_0216fd04, n);
        Mem_Copy(data, g_02170104, n);
    }
    *(u32*)(g_0216fcf8 + 8) = 1;
    *(u8*)g_0216fcf8 = 0;
}

enum GxObjVRamMode { GX_OBJVRAMMODE_CHAR_2D = 0 };
static inline void Display_SetObjVRamMode(GxObjVRamMode mode)
{
    *(vu32*)0x04000000 = (*(vu32*)0x04000000 & 0xffcfffef) | mode;
}
// rom: 0x02050ac4 RestoreRegs
void RestoreRegs(void)
{
    Display_SetObjVRamMode((GxObjVRamMode)data_02104a20[0]);
    func_02082c54(0);
    func_020152c8();
    func_020152ec();
    func_02049c54();
}

// rom: 0x02050b08 MainMode07 (main mode 7: Rand32(); g_tab04A24[g_mode500](); VBlankHandler();)
void MainMode07(void)
{
    Rand32();
    ((void (**)(void))data_02104a24)[*(u8*)g_mode500]();
    Video_FrameStart();
}

// rom: 0x02050b34 AnyAnimDone
extern "C" int Anim_AllFinished(void)
{
    for (u8* p = g_0212c6b0; p < g_0212c6f0; p += 8) {
        for (u8* n = *(u8**)(p + 4); n != p; n = *(u8**)(n + 4))
            if (n[8] == 6 && n[9] == 0x28 && n[10] == 5)
                return 0;
    }
    return 1;
}

// rom: 0x02050b98 MarkPending
extern "C" void Anim_FreeFinished(void)
{
    for (u8* p = g_0212c6b0; p < g_0212c6f0; p += 8) {
        for (u8* n = *(u8**)(p + 4); n != p; n = *(u8**)(n + 4)) {
            if (n[8] == 6 && n[9] == 0x28 && n[10] == 0) {
                n[0x18] = 1;
                break;
            }
        }
    }
    for (u8* p = g_0212c6b0; p < g_0212c6f0; p += 8) {
        for (u8* n = *(u8**)(p + 4); n != p; n = *(u8**)(n + 4)) {
            if (n[8] == 6 && n[9] == 0x28 && n[10] == 5) {
                u8* prev = *(u8**)n;
                Ent_Free(n);
                n = prev;
            }
        }
    }
}

// Struct views of the video record (0x021349C0) and the background control block (0x0212C75C):
// field access through a named object keeps the ROM's per-access address loads and store order.
struct VidRec { u8 state, f1, f2, f3; u16 timer, counter; u8 flags, delay, pal, ready; u8 ctr, f0d, f0e; };
struct BgCtl { u16 cnt; u8 pad2[0x14]; u16 f16; u8 pad18[0xc]; s16 f24; u8 pad26[0x40]; u16 f66; u16 f68; };
extern "C" VidRec data_021349c0;
extern "C" BgCtl g_0212C75C;

// rom: 0x02050c5c InitAll
void InitAll(void)
{
    if (*(u8*)g_0212c5ac != 0)
        return;
    if (*(u8*)REGW(0x0212c4bc, 0x0212c49c, 0x0212c57c) != 0)
        func_02012e68();
    *(u8*)REGW(0x0212c4f8, 0x0212c4d8, 0x0212c5b8) = 0;
    a5_sound(0x80010000);
    a5_sound(0x800b01ad);
    func_0202a60c();
    Actor_ClearSlotFlags();
    (&g_0212c7c8)[0x8e] = 0;
    func_02049c34();
    Palette_InitFromGameContext();
    func_0204bbb8();
    func_0204bb9c();
    func_02080e58();
    Msg_ClearCounters();
    func_0202a92c();
    func_0204a048();
    func_0204f978();
    ((void (*)(u32, void*, u32))MIi_CpuClear16)(0, &data_021349c0, 0x28);
    MM06_BlitVram();
    MM06_BlitVramStep();
    func_02029b38(0x17);
    func_02029fe8(1);
    func_02029fe8(2);
    Msg_Select(0x12);
    En_sharedState[0] = 0;
    g_0212c504[0] = 0;
    g_0212c618[0] = 0;
    g_0212c618[3] = 0;
    *(u32*)(g_0212c75c + 0x10) = REGW(0x021361a0, 0x02136180, 0x02136260);
    *(u16*)(g_0212c75c + 0x08) = *(u16*)((u8*)data_020ce4d0 + 0x24);
    *(u16*)(g_0212c75c + 0x14) = 0x219;
    *(u16*)(g_0212c75c + 0x20) = 0x841a;
    *(u16*)(g_0212c75c + 0x2c) = 0x687;
    *(u16*)(g_0212c75c + 0x66) = 0x3e66;
    *(u16*)(g_0212c75c + 0x68) = 0xc0c;
    *(u16*)(g_0212c75c + 0x0a) = 0;
    *(u16*)(g_0212c75c + 0x0c) = 0xfff0;
    *(u16*)(g_0212c75c + 0x16) = 0;
    *(u16*)(g_0212c75c + 0x18) = 0xfff0;
    *(u16*)(g_0212c75c + 0x22) = 0;
    *(u16*)(g_0212c75c + 0x24) = 0;
    *(u16*)(g_0212c75c + 0x2e) = 0;
    *(u16*)(g_0212c75c + 0x30) = 0xb0;
    *(u16*)(g_0212c648 + 0x20) = 0;
    *(u16*)(g_0212c648 + 0x22) = 0xb0;
    *(u32*)g_02134914 = 0;
    *(u16*)g_0212c75c |= 0x1b00;
    Tiny_14_02026774();
    ((u8*)GetGlobalContext())[0xcb0] = 0;
    *(vu32*)0x04000000 = (*(vu32*)0x04000000 & 0xffcfffef) | 0x10;
    data_021349c0.delay = 0xb4;
    data_021349c0.pal = 0;
    data_021349c0.ready = 0;
    data_021349c0.ctr = 0;
    *(u32*)(g_0212c5ac + 0x0c) = 0xffffffff;
    func_02050910();
    Pad_SetBlend(2, 4);
    g_0212c5ac[7] = 0x19;
    Cls_020463f0(0x100);
    Palette_Blend(g_0212c5ac[7], 0x100);
    u8* o = (u8*)((void* (*)(int, int, int))F_02076858)(0x5a, 2, 0);
    *(u16*)(o + 0x32) = 0x80;
    *(u16*)(o + 0x36) = 0xf0;
    g_mode500[0]++;
    if (g_0212c4dc[0] != 0)
        Video_StartTransition();
    else
        func_02012ea8();
    *(vu32*)0x04001000 |= 0x10000;
}

// rom: 0x02050ef0 VBlankHandler
void VBlankHandler(void)
{
    if (data_021349c0.ready != 0)
        return;
    u16 fc = *(u16*)g_frameCounter;
    if ((fc & 3) == 0)
        g_0212C75C.f16++;
    if (data_021349c0.delay != 0) {
        data_021349c0.delay--;
        return;
    }
    if (fc & 7)
        return;
    u8 idx = data_021349c0.pal;
    u16 v = ((u16*)data_02104a58)[idx];
    if (v != 0xffff && idx != 0xff) {
        data_021349c0.pal = idx + 1;
        g_0212C75C.f68 = v;
        return;
    }
    g_0212C75C.cnt &= ~0x200;
    g_0212C75C.cnt |= 0x400;
    g_0212C75C.f66 = 0x3c64;
    g_0212C75C.f68 = 0x808;
    g_0212C75C.f24 = *(s16*)(g_0212c648 + 0x22);
    data_021349c0.ready = 1;
}

// rom: 0x02050fe0 DisplaySetup2
void DisplaySetup2(void)
{
    if (G_VID->ready == 0)
        return;
    if (*(u8*)REGW(0x212c5ac, 0x212c58c, 0x212c66c) != 0)
        return;
    if ((*(u16*)g_frameCounter & 3) == 0) {
        void* data = ((GameContext*)GetGlobalContext())->getData(0x3a);
        a5_2029c60((u8*)data + ((Rand32() << 30) >> 25), 0xf, 1);
    }
    Cam* video = G_VID;
    u8* camera = (u8*)REGW(0x212c5ac, 0x212c58c, 0x212c66c);
    Cls_020463f0(*(u8*)((u8*)video + 0xc) << 4);
    Palette_Blend(camera[7], *(u8*)((u8*)video + 0xc) << 4);
}

// rom: 0x02051070 StartTransition
void StartTransition(void)
{
    if (g_0212c500[0] != 1)
        return;
    func_02076fe0(0x80010000);
    *(u32*)(g_0212c5ac + 12) = 0xffffffff;
    func_02050910();
    G_VID->delay = 0;
    G_VID->pal = 0xff;
    g_0212c500[0] = 2;
    g_0212c4dc[0] = 0;
    func_02029d0c(0, 0x6739);
    func_0204625c(3, 32);
}

// rom: 0x020510f0 func_020510f0
extern "C" int func_020510f0(void)
{
    return *(u8*)g_mode500 == 2;
}

// rom: 0x0205110c VCountDispatch
extern "C" void Video_VCountDispatch(void)
{
    ((void (**)(void))data_02104a40)[g_0212c4dc[0]]();
    (*(void (**)(void))g_0212c564)();
    func_020830ec();
    func_02080ed4();
    Video_ApplyPaletteFrame();
}

void ResetState(void);
void ScrollStep(void);
int  SubState(int a, int b);
void InitSprites(void);
void SpriteSet(int a, int b, int c);
void SpriteSet2(int a, int b);
void NextState(void);
void UpdateFlags(void);
void CameraUpdate(void);

#define GV ((Cam*)g_021349c0)
#define WAKE (*(vu8*)g_0217d384)

// rom: 0x0205114c StateMachineA
void StateMachineA(void)
{
    switch (g_021349c0[0]) {
    case 0: {
        func_02012ea8();
        if (g_0212c5ac[0] != 0)
            return;
        u8* o = ((u8* (*)(int))En_spawnKind86)(0);
        *(u32*)(o + 0x1c) = *(u32*)(o + 0x1c) & ~3 | 1;
        *(u16*)(o + 0x32) = 0x70;
        *(u16*)(o + 0x36) = 0x1a0;
        o[0x2a] = 0;
        *(u32*)(o + 0x1c) = *(u32*)(o + 0x1c) & ~0xc0000000 | 0x80000000;
        o[0x2e] = 3;
        o[0x5e] = o[0x5e] & ~0xc | 4;
        ((void (*)(int, int, int))func_0204f994)(0x5d, 0, 0);
        u8* p = *(u8**)(g_02134d30 + 0xc);
        *(u16*)(p + 0x32) = 0x90;
        *(u16*)(p + 0x36) = 0x198;
        g_021349c0[0]++;
        break;
    }
    case 1:
        if (g_021349c0[9] != 0)
            return;
        En_setKindFlags(0, 0x68, 0);
        g_02134d30[4] = 2;
        g_02134d30[5] = 0xe0;
        g_02134d30[6] = 0;
        (*(u8**)(g_02134d30 + 0xc))[0x2a] = 0;
        *(u32*)(*(u8**)(g_02134d30 + 0xc) + 0xc) = 0x80;
        g_021349c0[0]++;
        break;
    case 2:
        if (g_02134d30[2] == 0) {
            *(u16*)(g_021349c0 + 4) = 0x3c;
            g_021349c0[0]++;
        }
        break;
    case 3:
        if (g_021349c0[0xb] == 0)
            return;
        if (*(u16*)(g_021349c0 + 4) == 8)
            (*(u8**)(g_02134d30 + 0xc))[0x2a] = 6;
        *(u16*)(g_021349c0 + 4) = (u16)(*(u16*)(g_021349c0 + 4) - 1);
        if (*(u16*)(g_021349c0 + 4) != 0)
            return;
        func_02049f0c(1);
        data_0217d384[3] = (data_0217d384[3] & ~0x1f) | 1;
        data_0217d384[4] = (data_0217d384[4] & ~0x1f) | 0x10;
        (*(u8**)(g_02134d30 + 0xc))[0x2a] = 4;
        g_021349c0[0]++;
        break;
    case 4:
        if ((data_0217d384[0] & 0x7f) != 6)
            return;
        func_02049eb8();
        g_021349c0[0]++;
        En_setKindFlags(0, 0x10, 0);
        *(u16*)(g_021349c0 + 4) = 0x10;
        break;
    case 5:
        *(u16*)(g_021349c0 + 4) = (u16)(*(u16*)(g_021349c0 + 4) - 1);
        if (*(u16*)(g_021349c0 + 4) == 0)
            g_021349c0[0]++;
        break;
    case 6:
        *(u16*)(g_021349c0 + 4) = 0x3c;
        g_021349c0[0]++;
        (*(u8**)(g_02134d30 + 0xc))[0x2a] = 6;
        (*(u8**)(En_table + 0x28))[0x2a] = 2;
        func_02049f0c(2);
        data_0217d384[3] = (data_0217d384[3] & ~0x1f) | 1;
        data_0217d384[4] = (data_0217d384[4] & ~0x1f) | 0x10;
        break;
    case 7:
        if ((data_0217d384[0] & 0x7f) != 6)
            return;
        func_02049eb8();
        g_021349c0[0]++;
        *(u16*)(g_021349c0 + 4) = 0x10;
        break;
    case 8:
        *(u16*)(g_021349c0 + 4) = (u16)(*(u16*)(g_021349c0 + 4) - 1);
        if (*(u16*)(g_021349c0 + 4) != 0)
            return;
        func_02049f0c(3);
        data_0217d384[3] = (data_0217d384[3] & ~0x1f) | 1;
        data_0217d384[4] = (data_0217d384[4] & ~0x1f) | 0x10;
        a5_sound(0x80040008);
        g_021349c0[0]++;
        break;
    case 9:
        if ((data_0217d384[0] & 0x7f) != 6)
            return;
        func_02049eb8();
        g_021349c0[0]++;
        En_setKindFlags(0, 0x10, 0);
        En_table[0xc] = 8;
        (*(u8**)(En_table + 0x28))[0x2a] = 0;
        ((void (*)(void*, void*))func_0204fa70)(g_02134d30, data_02104a74);
        break;
    case 10:
        if (func_0204fa78((Cam*)g_02134d30) == 0)
            return;
        g_021349c0[0] = 0;
        *(vu8*)g_0212c4dc = *(vu8*)g_0212c4dc + 1;
        *(vu8*)(g_0212c5ac + 7) = 0;
        *(vu32*)(g_0212c5ac + 0xc) = 0x20fff0;
        func_02050910();
        break;
    }
}

// rom: 0x02051508 StateMachineB
asm void StateMachineB(void)
{
    stmfd sp!, {r4, r5, r6, lr}
    ldr r4, =REGW(0x21349c0, 0x21349a0, 0x2134a80)
    ldr r5, =g_frameCounter
    ldrb r2, [r4]
    cmp r2, #0xb
    addls pc, pc, r2, lsl #2
    ldmia sp!, {r4, r5, r6, pc}
    b _L2051554
    b _L2051590
    b _L2051620
    b _L20516fc
    b _L205171c
    b _L205177c
    b _L205179c
    b _L20517bc
    b _L20517dc
    b _L205185c
    b _L2051894
    b _L205189c
_L2051554:
    ldrh r0, [r5]
    tst r0, #0x1f
    ldmnefd sp!, {r4, r5, r6, pc}
    ldrb r0, [r4, #0xc]
    cmp r0, #7
    addlo r0, r0, #1
    strlob r0, [r4, #0xc]
    ldmlofd sp!, {r4, r5, r6, pc}
    add r1, r2, #1
    strb r1, [r4]
    mov r1, #0x78
    ldr r0, =0x203
    strh r1, [r4, #4]
    bl a5_sound
    ldmia sp!, {r4, r5, r6, pc}
_L2051590:
    ldrh r0, [r5]
    tst r0, #0xf
    bne _L20515cc
    bl Rand32
    ldr r1, =REGW(0x2134d30, 0x2134d10, 0x2134df0)
    mov r2, r0, lsl #0x1e
    ldr r0, [r1, #0xc]
    mov r1, r2, lsr #0x1d
    strb r1, [r0, #0x2a]
    bl Rand32
    ldr r1, =En_table
    mov r2, r0, lsl #0x1e
    ldr r0, [r1, #0x28]
    mov r1, r2, lsr #0x1d
    strb r1, [r0, #0x2a]
_L20515cc:
    ldr r1, =REGW(0x21349c0, 0x21349a0, 0x2134a80)
    ldrh r0, [r1, #4]
    sub r0, r0, #1
    strh r0, [r1, #4]
    ldrh r0, [r1, #4]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
    ldrb r2, [r1]
    ldr r0, =0x1ae
    add r2, r2, #1
    strb r2, [r1]
    bl a5_sound
    mov r1, #0
    mov r2, r1
    mov r0, #0x62
    bl F_02076858
    mov r1, #0xa0
    strh r1, [r0, #0x32]
    mov r1, #4
    strh r1, [r0, #0x36]
    ldmia sp!, {r4, r5, r6, pc}
_L2051620:
    ldr r4, =REGW(0x2134d30, 0x2134d10, 0x2134df0)
    ldr r0, [r4, #0xc]
    cmp r0, #0
    beq _L2051668
    ldrh r0, [r5]
    tst r0, #0xf
    bne _L2051668
    bl Rand32
    mov r1, r0, lsl #0x1e
    ldr r0, [r4, #0xc]
    mov r1, r1, lsr #0x1d
    strb r1, [r0, #0x2a]
    bl Rand32
    ldr r1, =En_table
    mov r2, r0, lsl #0x1e
    ldr r0, [r1, #0x28]
    mov r1, r2, lsr #0x1d
    strb r1, [r0, #0x2a]
_L2051668:
    ldr r5, =REGW(0x21349c0, 0x21349a0, 0x2134a80)
    ldrb r0, [r5, #0xd]
    cmp r0, #1
    bne _L205168c
    mov r4, #0
    mov r0, r4
    bl func_0204fa20
    strb r4, [r5, #0xd]
    ldmia sp!, {r4, r5, r6, pc}
_L205168c:
    cmp r0, #2
    ldmnefd sp!, {r4, r5, r6, pc}
    mov r0, #0x5a
    mov r1, #1
    mov r2, #0x14
    bl F_02076858
    ldr r4, =En_table
    mov r1, #0x10
    ldr r2, [r4, #0x28]
    mov r6, #0
    ldrsh ip, [r2, #0x32]
    mov r2, r1
    mov r3, #0x3c
    sub ip, ip, #8
    strh ip, [r0, #0x32]
    ldr ip, [r4, #0x28]
    ldrsh ip, [ip, #0x36]
    sub ip, ip, #0x10
    strh ip, [r0, #0x36]
    ldrb ip, [r5]
    mov r0, r6
    add ip, ip, #1
    strb ip, [r5]
    strh r3, [r5, #4]
    bl En_setKindFlags
    ldr r0, [r4, #0x28]
    strb r6, [r0, #0x2a]
    ldmia sp!, {r4, r5, r6, pc}
_L20516fc:
    ldrh r0, [r4, #4]
    sub r0, r0, #1
    strh r0, [r4, #4]
    ldrh r0, [r4, #4]
    cmp r0, #0
    addeq r0, r2, #1
    streqb r0, [r4]
    ldmia sp!, {r4, r5, r6, pc}
_L205171c:
    ldr r0, =REGW(0x212c648, 0x212c628, 0x212c708)
    ldrsh r1, [r0, #0x22]
    cmp r1, #0x10
    ble _L205174c
    sub r1, r1, #8
    strh r1, [r0, #0x22]
    ldrsh r1, [r0, #0x22]
    ldr r0, =REGW(0x212c75c, 0x212c73c, 0x212c81c)
    strh r1, [r0, #0x30]
    ldrh r1, [r0, #0x30]
    strh r1, [r0, #0x24]
    ldmia sp!, {r4, r5, r6, pc}
_L205174c:
    mov r3, #0x10
    strh r3, [r0, #0x22]
    ldr r1, =REGW(0x212c75c, 0x212c73c, 0x212c81c)
    add r2, r2, #1
    strh r3, [r1, #0x30]
    strb r2, [r4]
    mov r2, #0x28
    ldr r0, =0x1af
    strh r3, [r1, #0x24]
    strh r2, [r4, #4]
    bl a5_sound
    ldmia sp!, {r4, r5, r6, pc}
_L205177c:
    ldrh r0, [r4, #4]
    sub r0, r0, #1
    strh r0, [r4, #4]
    ldrh r0, [r4, #4]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
    bl StateMachine_ResetPhase
    ldmia sp!, {r4, r5, r6, pc}
_L205179c:
    ldrh r0, [r4, #4]
    sub r0, r0, #1
    strh r0, [r4, #4]
    ldrh r0, [r4, #4]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
    bl StateMachine_ResetPhase
    ldmia sp!, {r4, r5, r6, pc}
_L20517bc:
    ldrh r0, [r4, #4]
    sub r0, r0, #1
    strh r0, [r4, #4]
    ldrh r0, [r4, #4]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, pc}
    bl StateMachine_ResetPhase
    ldmia sp!, {r4, r5, r6, pc}
_L20517dc:
    ldr r0, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    ldrb r1, [r0]
    cmp r1, #0
    ldmnefd sp!, {r4, r5, r6, pc}
    mov r2, #0
    ldr r1, =0x20fff0
    strb r2, [r0, #7]
    str r1, [r0, #0xc]
    bl func_02050910
    ldrh r0, [r5]
    tst r0, #7
    ldmnefd sp!, {r4, r5, r6, pc}
    ldrb r0, [r4, #0xc]
    cmp r0, #7
    addlo r0, r0, #1
    strlob r0, [r4, #0xc]
    ldmlofd sp!, {r4, r5, r6, pc}
    ldrb r1, [r4]
    mov r0, #4
    add r1, r1, #1
    strb r1, [r4]
    bl func_02049f0c
    ldr r0, =REGW(0x217d384, 0x217d364, 0x217d444)
    ldrb r1, [r0, #3]
    bic r1, r1, #0x1f
    orr r1, r1, #1
    strb r1, [r0, #3]
    ldrb r1, [r0, #4]
    bic r1, r1, #0x1f
    orr r1, r1, #0x10
    strb r1, [r0, #4]
    ldmia sp!, {r4, r5, r6, pc}
_L205185c:
    ldr r0, =REGW(0x217d384, 0x217d364, 0x217d444)
    ldrb r0, [r0]
    and r0, r0, #0x7f
    cmp r0, #6
    ldmnefd sp!, {r4, r5, r6, pc}
    bl func_02049eb8
    ldrb r2, [r4]
    ldr r0, =0x1fa
    mov r1, #1
    add r2, r2, #1
    strb r2, [r4]
    strb r1, [r4, #0xe]
    bl a5_sound
    ldmia sp!, {r4, r5, r6, pc}
_L2051894:
    bl Scroll_EaseStep
    ldmia sp!, {r4, r5, r6, pc}
_L205189c:
    ldrh r0, [r5]
    tst r0, #1
    ldmeqfd sp!, {r4, r5, r6, pc}
    ldr r1, =REGW(0x212c648, 0x212c628, 0x212c708)
    ldrsh r0, [r1, #0x22]
    cmp r0, #0x88
    bge _L20518d8
    add r0, r0, #1
    strh r0, [r1, #0x22]
    ldrsh r1, [r1, #0x22]
    ldr r0, =REGW(0x212c75c, 0x212c73c, 0x212c81c)
    strh r1, [r0, #0x30]
    ldrh r1, [r0, #0x30]
    strh r1, [r0, #0x24]
    ldmia sp!, {r4, r5, r6, pc}
_L20518d8:
    mov r2, #0x88
    ldr r0, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    strh r2, [r1, #0x22]
    ldrb r2, [r0]
    mov r1, #4
    strb r1, [r4]
    add r2, r2, #1
    mov r1, #0x28
    strb r2, [r0]
    strh r1, [r4, #4]
    ldmia sp!, {r4, r5, r6, pc}
}

// rom: 0x0205193c ResetState
void ResetState(void)
{
    data_021349c0.timer = 0x14;
    data_021349c0.state++;
    data_021349c0.ctr = 0;
    *(u32*)(g_0212c5ac + 0xc) = 0xffffffff;
    func_02050910();
    Pad_SetBlend(2, 8);
    a5_sound(0x1f9);
}

// rom: 0x02051994 StateMachineC
extern "C" void StateMachine_C(void)
{
    switch (GV->state) {
    case 4:
        GV->timer = (u16)(GV->timer - 1);
        if (GV->timer != 0)
            return;
        func_02049f0c(5);
        data_0217d384[3] = (data_0217d384[3] & ~0x1f) | 1;
        data_0217d384[4] = (data_0217d384[4] & ~0x1f) | 0x10;
        GV->state++;

        break;
    case 5:
        if ((data_0217d384[0] & 0x7f) != 6)
            return;
        func_02049eb8();
        GV->state++;
        GV->timer = 0x3c;
        g_021349c0[0xe] = 2;
        break;
    case 6:
        GV->timer = (u16)(GV->timer - 1);
        if (GV->timer != 0)
            return;
        func_02049f0c(6);
        data_0217d384[3] = (data_0217d384[3] & ~0x1f) | 1;
        data_0217d384[4] = (data_0217d384[4] & ~0x1f) | 0x10;
        GV->state++;

        break;
    case 7:
        if ((data_0217d384[0] & 0x7f) != 6)
            return;
        func_02049eb8();
        g_021349c0[0xe] = 3;
        GV->state++;
        a5_sound(0x203);
        break;
    case 8:
        if (g_021349c0[0xe] != 0)
            return;
        GV->state = 0;
        g_0212c4dc[0]++;
        GV->timer = 0x1e;
        break;
    }
}

// rom: 0x02051b24 StateMachineD
void StateMachineD(void)
{
    u8 s = data_021349c0.state;
    switch (s) {
    case 0:
        data_021349c0.timer = (u16)(data_021349c0.timer - 1);
        if (data_021349c0.timer == 0) {
            data_021349c0.state++;
            data_021349c0.f0e = 4;
        }
        break;
    case 1:
        *(u32*)g_0212c648 = *(u32*)(En_table + 0x28);
        data_021349c0.timer = 0x78;
        break;
    case 2: {
        Scroll_EaseStep();
        data_021349c0.timer = (u16)(data_021349c0.timer - 1);
        if (data_021349c0.timer != 0)
            return;
        data_021349c0.state++;
        data_021349c0.f0e = 5;
        u8* o = ((u8* (*)(int, int, int))F_02076858)(0x5a, 1, 0x14);
        *(s16*)(o + 0x32) = *(s16*)(*(u8**)(En_table + 0x28) + 0x32) - 8;
        *(s16*)(o + 0x36) = *(s16*)(*(u8**)(En_table + 0x28) + 0x36) - 8;
        En_setKindFlags(0, 8, 8);
        En_table[0xc] = 8;
        break;
    }
    case 3:
        Scroll_EaseStep();
        data_021349c0.timer = 0xb4;
        break;
    case 4:
        data_021349c0.timer = (u16)(data_021349c0.timer - 1);
        if (data_021349c0.timer == 0)
            data_021349c0.state++;
        break;
    case 5:
        if (*(u16*)g_0212c594 & 3)
            return;
        {
            u8 c = data_021349c0.ctr;
            if (c < 0x10) {
                *(vu32*)(g_0212c5ac + 0xc) = 0xffffffff;
                data_021349c0.ctr = c + 1;
                return;
            }
        }
        data_021349c0.state++;
        data_021349c0.timer = 0x5a;
        func_02049eb8();
        a5_sound(0x80040000);
        break;
    case 6:
        data_021349c0.timer = (u16)(data_021349c0.timer - 1);
        if (data_021349c0.timer != 0)
            return;
        g_0212c4dc[0]++;
        data_021349c0.state = 0;
        break;
    }
}

// rom: 0x02051cf0 SubState
int SubState(int a, int b)
{
    if ((data_0217d384[0] & 0x7f) == 6)
        func_02049eb8();
    if ((u8)(data_0217d384[0] & 0x7f) == 0) {
        g_021349c0[0xf] = 0xff;
        *(u16*)(g_021349c0 + 4) = (u16)(*(u16*)(g_021349c0 + 4) - 1);
        if (*(u16*)(g_021349c0 + 4) == 0) {
            g_021349c0[0]++;
            *(u16*)(g_021349c0 + 4) = 30;
            Sprite_SetMode(a, b);
            return 1;
        }
    }
    return 0;
}

// rom: 0x02051d84 StateMachineE
 void StateMachine_E(void)
 {
     u8 s = g_021349c0[0];
     switch (s) {
     case 0:
         *(vu16*)(g_0212c648 + 0x22) = 0x10;
         *(vu16*)(g_0212c75c + 0x30) = 0x10;
         *(vu16*)(g_0212c75c + 0x24) = 0x10;
         a5_sound(0x800b01ad);
         g_021349c0[0]++;
         break;
     case 1:
         if (*(u16*)g_frameCounter & 0x1f)
             return;
         if (--g_021349c0[0xc] != 0)
             return;
         g_021349c0[0] = s + 1;
         *(u16*)(g_021349c0 + 4) = 0x78;
         *(u32*)(g_02134d30 + 0xc) = ((u32 (*)(int, int, int))F_02076858)(0x5a, 0, 0);
         *(u32*)(g_02134d30 + 0x20) = ((u32 (*)(int, int, int))F_02076858)(0x5a, 0, 1);
         *(u32*)(g_02134d30 + 0x34) = ((u32 (*)(int, int, int))F_02076858)(0x5a, 0, 2);
         a5_sound(0x201);
         break;
     case 2:
         *(u16*)(g_021349c0 + 4) = (u16)(*(u16*)(g_021349c0 + 4) - 1);
         if (*(u16*)(g_021349c0 + 4) != 0)
             return;
         func_02049f0c(8);
         data_0217d384[3] = (data_0217d384[3] & ~0x1f) | 1;
         data_0217d384[4] = (data_0217d384[4] & ~0x1f) | 0x10;
         g_021349c0[0]++;
         break;
     case 3:
         if (!(*(u16*)g_frameCounter & 1))
             return;
         *(s16*)(g_0212c648 + 0x22) = *(s16*)(g_0212c648 + 0x22) + 1;
         *(u16*)(g_0212c75c + 0x30) = *(s16*)(g_0212c648 + 0x22);
         *(u16*)(g_0212c75c + 0x24) = *(u16*)(g_0212c75c + 0x30);
         if (*(s16*)(g_0212c648 + 0x22) < 0x88)
             return;
         func_02049f0c(9);
         data_0217d384[3] = (data_0217d384[3] & ~0x1f) | 1;
         data_0217d384[4] = (data_0217d384[4] & ~0x1f) | 0x10;
         g_021349c0[0]++;
         break;
     case 4:
         if (!(*(u16*)g_frameCounter & 1))
             return;
         *(s16*)(g_0212c648 + 0x22) = *(s16*)(g_0212c648 + 0x22) + 1;
         *(u16*)(g_0212c75c + 0x30) = *(s16*)(g_0212c648 + 0x22);
         *(u16*)(g_0212c75c + 0x24) = *(u16*)(g_0212c75c + 0x30);
         if (*(s16*)(g_0212c648 + 0x22) < 0xa0)
             return;
         g_021349c0[0] = s + 1;
         *(u16*)(g_021349c0 + 4) = 0x1e;
         Sprite_SetScrollTarget(1, 0, 0x78);
         break;
     case 5:
         *(u16*)(g_021349c0 + 4) = (u16)(*(u16*)(g_021349c0 + 4) - 1);
         if (*(u16*)(g_021349c0 + 4) != 0)
             return;
         g_021349c0[0] = s + 1;
         *(u16*)(g_021349c0 + 4) = 0x1e;
         Sprite_SetScrollTarget(0, 1, 0x78);
         break;
     case 6:
         *(u16*)(g_021349c0 + 4) = (u16)(*(u16*)(g_021349c0 + 4) - 1);
         if (*(u16*)(g_021349c0 + 4) != 0)
             return;
         g_021349c0[0] = s + 1;
         *(u16*)(g_021349c0 + 4) = 0xb4;
         Sprite_SetScrollTarget(2, 2, 0x78);
         break;
     case 7:
         if (*(u16*)(g_021349c0 + 4) == 0x3c)
             func_02049eb8();
         *(u16*)(g_021349c0 + 4) = (u16)(*(u16*)(g_021349c0 + 4) - 1);
         if (*(u16*)(g_021349c0 + 4) != 0)
             return;
         g_021349c0[0]++;
         *(u16*)(g_021349c0 + 4) = 0x3c;
         En_table[0xc] = 0xa;
         break;
     case 8:
         if (*(u16*)(g_021349c0 + 4) == 0x1e)
             (*(u8**)(En_table + 0x28))[0x2a] = 0;
         *(u16*)(g_021349c0 + 4) = (u16)(*(u16*)(g_021349c0 + 4) - 1);
         if (*(u16*)(g_021349c0 + 4) != 0)
             return;
         g_021349c0[0]++;
         *(u16*)(g_021349c0 + 4) = 0x1e;
         Sprite_SetMode(0, 0xa);
         break;
     case 9:
         StateMachine_Advance(1, 0xb);
         break;
     case 10:
         StateMachine_Advance(2, 0xc);
         break;
     case 11:
         StateMachine_Advance(0, 0xd);
         break;
     case 12:
         if ((data_0217d384[0] & 0x7f) != 6)
             return;
         func_02049eb8();
         g_021349c0[0xf] = 0xff;
         En_table[0xc] = 0xb;
         Sprite_SetScrollTarget(0, 3, 0x3c);
         Sprite_SetScrollTarget(1, 4, 0x3c);
         Sprite_SetScrollTarget(2, 5, 0x3c);
         a5_sound(0x201);
         g_021349c0[0]++;
         break;
     case 13:
         Scroll_EaseStep();
         if (!(En_sharedState[0] & 4))
             return;
         g_021349c0[0] = 0;
         *(u16*)(g_021349c0 + 4) = 0x78;
         g_0212c4dc[0]++;
         break;
     }
 }

// rom: 0x020521dc InitSprites
void InitSprites(void)
{
    En_sharedState[0] |= 8;
    for (u8 i = 0; i < 4; i++)
        Scroll_SetTarget(*(Cam**)(En_table + i * 0x94 + 0x28), &((Point2*)data_02104a30)[i], 0x78);
    a5_sound(0x205);
}

// rom: 0x02052244 StateMachineF
asm void StateMachineF(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    ldr r4, =REGW(0x21349c0, 0x21349a0, 0x2134a80)
    ldrb r1, [r4]
    cmp r1, #0xe
    addls pc, pc, r1, lsl #2
    ldmia sp!, {r3, r4, r5, pc}
    b _L2052298
    b _L20522e8
    b _L2052310
    b _L2052348
    b _L2052378
    b _L20523c0
    b _L2052400
    b _L205244c
    b _L2052484
    b _L2052494
    b _L20524a4
    b _L20524b4
    b _L20524c4
    b _L2052514
    b _L2052574
_L2052298:
    ldrh r0, [r4, #4]
    sub r0, r0, #1
    strh r0, [r4, #4]
    ldrh r0, [r4, #4]
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    add r1, r1, #1
    mov r0, #1
    strb r1, [r4]
    bl En_spawnKind86
    mov r0, #2
    bl En_spawnKind86
    mov r0, #3
    bl En_spawnKind86
    ldr r0, =En_table
    mov r1, #0xb
    strb r1, [r0, #0xa0]
    strb r1, [r0, #0x134]
    strb r1, [r0, #0x1c8]
    ldmia sp!, {r3, r4, r5, pc}
_L20522e8:
    ldr r0, =0xf877ffff
    ldr r2, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    mov r3, #0x1c
    str r0, [r2, #0xc]
    ldr r0, =0x1fe
    strb r3, [r2, #7]
    add r1, r1, #1
    strb r1, [r4]
    bl a5_sound
    ldmia sp!, {r3, r4, r5, pc}
_L2052310:
    ldrb r2, [r4, #0xc]
    cmp r2, #0x10
    bhs _L2052334
    ldr r0, =g_frameCounter
    ldrh r0, [r0]
    tst r0, #7
    addeq r0, r2, #1
    streqb r0, [r4, #0xc]
    ldmia sp!, {r3, r4, r5, pc}
_L2052334:
    add r0, r1, #1
    strb r0, [r4]
    mov r0, #0x3c
    strh r0, [r4, #4]
    ldmia sp!, {r3, r4, r5, pc}
_L2052348:
    ldrh r0, [r4, #4]
    sub r0, r0, #1
    strh r0, [r4, #4]
    ldrh r0, [r4, #4]
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    add r0, r1, #1
    strb r0, [r4]
    mov r0, #0xf0
    strh r0, [r4, #4]
    bl Sprite_InitScrollTargets
    ldmia sp!, {r3, r4, r5, pc}
_L2052378:
    ldrh r0, [r4, #4]
    cmp r0, #0x78
    bne _L205238c
    mov r0, #0x208
    bl a5_sound
_L205238c:
    ldr r1, =REGW(0x21349c0, 0x21349a0, 0x2134a80)
    ldrh r0, [r1, #4]
    sub r0, r0, #1
    strh r0, [r1, #4]
    ldrh r0, [r1, #4]
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    ldrb r2, [r1]
    ldr r0, =0x1ff
    add r2, r2, #1
    strb r2, [r1]
    bl a5_sound
    ldmia sp!, {r3, r4, r5, pc}
_L20523c0:
    ldrb r2, [r4, #0xc]
    cmp r2, #0
    beq _L20523e4
    ldr r0, =g_frameCounter
    ldrh r0, [r0]
    tst r0, #7
    subeq r0, r2, #1
    streqb r0, [r4, #0xc]
    ldmia sp!, {r3, r4, r5, pc}
_L20523e4:
    add r1, r1, #1
    strb r1, [r4]
    mov r1, #0x78
    ldr r0, =0x1fd
    strh r1, [r4, #4]
    bl a5_sound
    ldmia sp!, {r3, r4, r5, pc}
_L2052400:
    ldrh r0, [r4, #4]
    sub r0, r0, #1
    strh r0, [r4, #4]
    ldrh r0, [r4, #4]
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    ldr r2, =En_sharedState
    add r3, r1, #1
    ldr r1, [r2]
    ldr r0, =0x222
    orr r1, r1, #0x10
    strb r3, [r4]
    mov r3, #0x3c
    strh r3, [r4, #4]
    str r1, [r2]
    bl a5_sound
    ldr r0, =0x800b01b0
    bl a5_sound
    ldmia sp!, {r3, r4, r5, pc}
_L205244c:
    ldrh r0, [r4, #4]
    sub r0, r0, #1
    strh r0, [r4, #4]
    ldrh r0, [r4, #4]
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    add r0, r1, #1
    strb r0, [r4]
    mov r2, #0x1e
    mov r0, #0
    mov r1, #0xe
    strh r2, [r4, #4]
    bl Sprite_SetMode
    ldmia sp!, {r3, r4, r5, pc}
_L2052484:
    mov r0, #1
    mov r1, #0xf
    bl StateMachine_Advance
    ldmia sp!, {r3, r4, r5, pc}
_L2052494:
    mov r0, #2
    mov r1, #0x10
    bl StateMachine_Advance
    ldmia sp!, {r3, r4, r5, pc}
_L20524a4:
    mov r0, #0
    mov r1, #0x11
    bl StateMachine_Advance
    ldmia sp!, {r3, r4, r5, pc}
_L20524b4:
    mov r0, #1
    mov r1, #0x12
    bl StateMachine_Advance
    ldmia sp!, {r3, r4, r5, pc}
_L20524c4:
    ldr r0, =REGW(0x217d384, 0x217d364, 0x217d444)
    ldrb r0, [r0]
    and r0, r0, #0x7f
    cmp r0, #6
    ldmnefd sp!, {r3, r4, r5, pc}
    bl func_02049eb8
    mov r0, #0xff
    strb r0, [r4, #0xf]
    ldr r1, =En_sharedState
    ldrb r3, [r4]
    ldr r2, [r1]
    ldr r0, =0x80040000
    add r3, r3, #1
    orr r2, r2, #0x20
    strb r3, [r4]
    mov r3, #0x78
    str r2, [r1]
    strh r3, [r4, #4]
    bl a5_sound
    ldmia sp!, {r3, r4, r5, pc}
_L2052514:
    ldr r0, =g_frameCounter
    ldrh r0, [r0]
    tst r0, #1
    ldmeqfd sp!, {r3, r4, r5, pc}
    ldr r0, =REGW(0x212c648, 0x212c628, 0x212c708)
    ldrsh r1, [r0, #0x22]
    cmp r1, #0x5b
    ble _L2052554
    sub r1, r1, #1
    strh r1, [r0, #0x22]
    ldrsh r1, [r0, #0x22]
    ldr r0, =REGW(0x212c75c, 0x212c73c, 0x212c81c)
    strh r1, [r0, #0x30]
    ldrh r1, [r0, #0x30]
    strh r1, [r0, #0x24]
    ldmia sp!, {r3, r4, r5, pc}
_L2052554:
    ldr r0, =0x1b1
    bl a5_sound
    ldrb r1, [r4]
    mov r0, #0x1a4
    add r1, r1, #1
    strb r1, [r4]
    strh r0, [r4, #4]
    ldmia sp!, {r3, r4, r5, pc}
_L2052574:
    ldrh r0, [r4, #4]
    cmp r0, #0x3c
    bne _L20525bc
    ldr r0, =0x201
    bl a5_sound
    mov r4, #0x28
    mov r2, r4
    mov r0, #0
    mov r1, #6
    bl Sprite_SetScrollTarget
    mov r2, r4
    mov r0, #1
    mov r1, #7
    bl Sprite_SetScrollTarget
    mov r2, r4
    mov r0, #2
    mov r1, #8
    bl Sprite_SetScrollTarget
_L20525bc:
    ldr r5, =REGW(0x21349c0, 0x21349a0, 0x2134a80)
    ldrh r0, [r5, #4]
    sub r0, r0, #1
    strh r0, [r5, #4]
    ldrh r0, [r5, #4]
    cmp r0, #0
    ldmnefd sp!, {r3, r4, r5, pc}
    ldr r0, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    mvn r1, #0
    str r1, [r0, #0xc]
    bl func_02050910
    mov r4, #0
    ldr r1, =0x6739
    mov r0, r4
    bl func_02029d0c
    ldr r1, =REGW(0x212c510, 0x212c4f0, 0x212c5d0)
    ldr r2, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    ldrh ip, [r1]
    ldr r0, =0xfff7
    ldr r3, =g_mode500
    and r0, ip, r0
    mov ip, #2
    strb r4, [r5, #9]
    mov lr, #0xff
    strb lr, [r5, #0xa]
    strb ip, [r3]
    strb r4, [r2]
    strh r0, [r1]
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x02052688 SpriteSet
void SpriteSet(int a, int b, int c)
{
    Scroll_SetTarget(*(Cam**)(data_02134d3c + a * 0x14), &((Point2*)data_02104ab0)[b], c);
    (*(u8**)(data_02134d3c + a * 0x14))[0x14] = 1;
    a5_sound(0x201);
}

// rom: 0x020526c8 SpriteSet2
void SpriteSet2(int a, int b)
{
    func_02049f0c(b);
    data_0217d384[3] = (data_0217d384[3] & ~0x1f) | 1;
    data_0217d384[4] = (data_0217d384[4] & ~0x1f) | 0x10;
    g_021349c0[0xf] = a;
    (*(u8**)(data_02134d3c + a * 0x14))[0x14] = 3;
}

// rom: 0x0205272c ScrollStep
void ScrollStep(void)
{
    Cam* p = *(Cam**)g_0212c648;
    if (p == 0)
        return;
    s32 t = ((p->posY - 96) << 16) >> 16;
    if (t < 0)
        t = 0;
    if (t > 160)
        t = 160;
    if (*(s16*)(g_0212c648 + 0x22) != t) {
        if (*(s16*)(g_0212c648 + 0x22) < t)
            t = *(s16*)(g_0212c648 + 0x22) + 1;
        else
            t = *(s16*)(g_0212c648 + 0x22) - 1;
        *(vu16*)(g_0212c648 + 0x22) = (u16)t;
    }
    *(vu16*)(g_0212c75c + 48) = *(s16*)(g_0212c648 + 0x22);
    *(vu16*)(g_0212c75c + 36) = *(vu16*)(g_0212c75c + 48);
}

// rom: 0x0205279c VCountDispatch2
extern "C" void Video_ScanlineDispatch2(void)
{
    void (*f)(void) = data_02104a90[g_0212c4dc[0]];
    G_VID->flags = *(u32*)data_0212c530 & 0xf;
    f();
    (*(void (**)(void))g_0212c564)();
    func_020830ec();
}

// rom: 0x020527f0 InitSprites2
asm void InitSprites2(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    ldr r0, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    ldrb r0, [r0]
    cmp r0, #0
    ldmnefd sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
    bl func_02012e68
    mov sb, #0x4000000
    mov r10, #0
    ldr r1, [sb]
    mov r0, r10
    bl func_0202a754
    ldr r4, =REGW(0x212c75c, 0x212c73c, 0x212c81c)
    mov r5, #0xc0
    str r0, [sb]
    mov r3, #0x40
    mov r0, r5
    mov r1, #0x7000000
    mov r2, #0x400
    strh r3, [r4]
    bl func_02015b10
    ldr r8, =REGW(0x212dd90, 0x212dd70, 0x212de50)
    mov r0, r5
    mov r1, r8
    mov r7, #0x800
    mov r2, r7
    bl func_02015b10
    mov r0, r10
    ldr r6, =REGW(0x212ccb0, 0x212cc90, 0x212cd70)
    mov r5, #0x200
    mov r1, r6
    mov r2, r5
    bl func_02015b10
    ldr r1, =REGW(0x212c4e0, 0x212c4c0, 0x212c5a0)
    ldr r0, =REGW(0x212c4c8, 0x212c4a8, 0x212c588)
    strb r10, [r1]
    strb r10, [r0]
    ldr r0, =REGW(0x212c56c, 0x212c54c, 0x212c62c)
    ldr r2, =REGW(0x212cdb0, 0x212cd90, 0x212ce70)
    str r6, [r0]
    ldr r1, =REGW(0x212c570, 0x212c550, 0x212c630)
    ldr r0, =REGW(0x212c528, 0x212c508, 0x212c5e8)
    str r2, [r1]
    str r8, [r0]
    bl func_0204a048
    bl func_0204bb9c
    bl func_0204bbb8
    mov r2, r5
    mov r0, r10
    ldr r5, =0x601c000
    mov r1, r5
    bl func_02015b10
    sub r1, r5, #0x1b800
    mov r2, r7
    mov r0, r10
    bl func_02015b10
    mov r0, #5
    bl func_02029b38
    mov r5, #3
    mov r0, r5
    bl func_02029fe8
    ldr r1, =REGW(0x2134914, 0x21348f4, 0x21349d4)
    mov r0, r10
    str r10, [r1]
    ldr r1, =0x6739
    bl func_02029d0c
    rsb r0, r5, #0x220
    ldr r2, =0x3c64
    mov r1, #0x114
    strh r2, [r4, #0x66]
    strh r10, [r4, #0xc]
    strh r1, [r4, #8]
    ldr r2, =REGW(0x21361a0, 0x2136180, 0x2136260)
    ldr r1, =0xfff8
    str r2, [r4, #0x10]
    strh r1, [r4, #0x16]
    sub r1, r1, #8
    strh r1, [r4, #0x18]
    strh r0, [r4, #0x14]
    strh r10, [r4, #0x22]
    mov r2, #0x5b
    strh r2, [r4, #0x24]
    strh r10, [r4, #0x2e]
    strh r2, [r4, #0x30]
    ldr r1, =REGW(0x212c648, 0x212c628, 0x212c708)
    ldr r0, =data_020d80d8
    strh r10, [r1, #0x20]
    strh r2, [r1, #0x22]
    bl f2076804
    ldr r2, [sb]
    ldr r0, =0x300010
    ldr r1, =data_02104a20
    and r2, r2, r0
    str r2, [r1]
    sub r1, r0, #0x200000
    ldr r3, [sb]
    ldr r0, =0xffcfffef
    ldr r2, =REGW(0x21349c0, 0x21349a0, 0x2134a80)
    and r0, r3, r0
    orr r0, r0, r1
    str r0, [sb]
    strh r10, [r2, #6]
    ldr r0, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    mov r1, #4
    strh r1, [r2, #4]
    ldrb r1, [r0]
    add r1, r1, #1
    strb r1, [r0]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x020529fc NextState
extern "C" void StateMachine_NextPhase(void)
{
    GV->timer = (u16)(GV->timer - 1);
    if (GV->timer != 0)
        return;
    *(vu16*)g_0212c75c = 0x1f40;
    func_02012ea8();
    *(vu32*)(g_0212c5ac + 0x0c) = 0xffffffff;
    func_02050910();
    Pad_SetBlend(2, 8);
    *(vu8*)g_0212c4dc = *(vu8*)g_0212c4dc + 1;
}

// rom: 0x02052a6c func_02052a6c
extern "C" void func_02052a6c(void)
{ }

// rom: 0x02052a70 func_02052a70
extern "C" void func_02052a70(void)
{
    GetWirelessSession();
    GetGlobalContext();
}

// rom: 0x02052a80 UpdateFlags
void UpdateFlags(void)
{
    GetWirelessSession();
    void* ctx = GetGlobalContext();
    for (u16 i = 0; i < 4; i++) {
        u16 v = *(u16*)(g_0212c9a8 + i * 0x34 + 0x7a);
        if (v != 0xffff)
            ((u16*)g_0212c58c)[i] = v & ~((u16*)g_0212c584)[i];
        else
            ((u16*)g_0212c58c)[i] = 0;
        ((u16*)g_0212c584)[i] = v;
    }
    if (!_Z11Game_IsBusyv(ctx)) {
        u16 x = *(u16*)data_0212c514;
        *(u16*)g_0212c58c = x;
        *(u16*)(g_0212c9a8 + 0x7a) = x;
    }
    *(u16*)(g_0212c9a8 + 0x12) = *(u16*)data_0212c514;
}

// rom: 0x02052b3c CameraUpdate
asm void CameraUpdate(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x18
    ldr r4, =REGW(0x2171df8, 0x2171dd8, 0x2171eb8)
    mov r11, #0x50
    mov r8, #0
    bl GetWirelessSession
    mov r6, r0
    bl GetGlobalContext
    ldr r5, =REGW(0x21349c0, 0x21349a0, 0x2134a80)
    ldrh r1, [r5, #4]
    cmp r1, #0
    subne r1, r1, #1
    strneh r1, [r5, #4]
    ldr r1, =REGW(0x212c514, 0x212c4f4, 0x212c5d4)
    ldrh r1, [r1]
    tst r1, #9
    movne r1, #4
    strneh r1, [r5, #4]
    bl _Z11Game_IsBusyv
    cmp r0, #0
    bne _L2052cac
    ldrh r0, [r5, #4]
    cmp r0, #0
    bne _L2052bf0
    ldr r0, =REGW(0x212c510, 0x212c4f0, 0x212c5d0)
    ldrh r0, [r0]
    tst r0, #2
    beq _L2052bf0
    ldr r0, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    ldrb r1, [r0]
    sub r1, r1, #1
    strb r1, [r0]
    bl func_0202811c
    mov r0, r8
    bl Cls_020463f0
    ldr r4, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    mov r1, r8
    ldrb r0, [r4, #7]
    bl Palette_Blend
    sub r0, r8, #1
    str r0, [r4, #0xc]
    bl func_02050910
    add sp, sp, #0x18
    strh r8, [r5, #6]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2052bf0:
    bl func_020280e0
    tst r0, #0x40
    beq _L2052c94
    ldr r0, [r5, #0x24]
    add r0, r0, #1
    cmp r0, #0x78
    addls sp, sp, #0x18
    str r0, [r5, #0x24]
    ldmlsfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldrb r0, [r5, #8]
    orr r0, r0, #0x80
    strb r0, [r5, #8]
    bl Wireless_UpdateFlags
    ldr r0, =REGW(0x212c58c, 0x212c56c, 0x212c64c)
    ldrh r0, [r0]
    tst r0, #9
    beq _L2052c84
    ldr r0, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    strb r8, [r5]
    ldrb r1, [r0]
    add r1, r1, #1
    strb r1, [r0]
    bl func_020280e0
    and r0, r0, #0xf
    dcd REGW(0xfa00c66a, 0xfa00c66a - 8, 0xfa00c66a - 0x19) // blx Rand_Spread
    ldr r1, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    strb r0, [r1]
    bl func_0202809c
    ldr r0, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    sub r1, r8, #1
    str r1, [r0, #0xc]
    bl func_02050910
    mov r0, #3
    mov r1, #8
    bl Pad_SetBlend
    ldr r0, =0x80040000
    bl a5_sound
_L2052c84:
    ldr r0, =REGW(0x212c58c, 0x212c56c, 0x212c64c)
    add sp, sp, #0x18
    strh r8, [r0]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2052c94:
    ldrb r0, [r5, #8]
    add sp, sp, #0x18
    and r0, r0, #0x7f
    strb r0, [r5, #8]
    str r8, [r5, #0x24]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2052cac:
    mov r0, r6
    bl Game_MgrCheck
    mov r7, r0
    mov r0, r6
    bl func_02090ecc
    cmp r0, #0
    addne sp, sp, #0x18
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    cmp r7, #2
    bne _L2052d44
    mov r0, r6
    bl wifi_PowerOffReset
    cmp r7, #0
    beq _L2052d00
_L2052ce4:
    bl OS_WaitVBlankIntr
    mov r0, r6
    bl Cls_0211b0cc__vptr_user1
    mov r0, r6
    bl Game_MgrCheck
    cmp r0, #0
    bne _L2052ce4
_L2052d00:
    ldr r0, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    ldrb r1, [r0]
    sub r1, r1, #1
    strb r1, [r0]
    bl func_0202811c
    mov r0, r8
    bl Cls_020463f0
    ldr r4, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    mov r1, r8
    ldrb r0, [r4, #7]
    bl Palette_Blend
    sub r0, r8, #1
    str r0, [r4, #0xc]
    bl func_02050910
    add sp, sp, #0x18
    strh r8, [r5, #6]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2052d44:
    sub r0, r7, #0xe
    cmp r0, #1
    bhi _L2052d60
    mov r0, r6
    bl wifi_Reset
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2052d60:
    cmp r7, #5
    bne _L2052fc8
    mov r0, r6
    bl func_02091d38
    mov r8, r0
    cmp r8, #0
    mov sb, #0
    ble _L2052f94
_L2052d80:
    mov r0, r6
    mov r1, sb
    bl func_02091d40
    movs r10, r0
    beq _L2052f88
    mov r0, r6
    bl wifi_Reset
    cmp r7, #2
    beq _L2052dc0
_L2052da4:
    bl OS_WaitVBlankIntr
    mov r0, r6
    bl Cls_0211b0cc__vptr_user1
    mov r0, r6
    bl Game_MgrCheck
    cmp r0, #2
    bne _L2052da4
_L2052dc0:
    ldrb r1, [r4, #4]
    ldr r0, =Slot50_table
    mla r2, r1, r11, r0
    add r0, sp, #0
    add r1, r2, #8
    bl wcscpy
    ldrb r0, [r4, #4]
    ldr r2, [sp, #0x10]
    mul r1, r0, r11
    ldr r0, =Slot50_table
    ldr r0, [r0, r1]
    bic r1, r2, #3
    tst r0, #2
    str r1, [sp, #0x10]
    ldrb r0, [r4, #4]
    movne r3, #1
    ldr r2, [sp, #0x10]
    mul r1, r0, r11
    ldr r0, =Slot50_table
    moveq r3, #0
    ldr r0, [r0, r1]
    bic r2, r2, #4
    tst r0, #1
    mov r1, r3, lsl #0x1f
    orr r1, r2, r1, lsr #29
    str r1, [sp, #0x10]
    ldrb r0, [r4, #4]
    movne r3, #1
    ldr r2, [sp, #0x10]
    mul r1, r0, r11
    ldr r0, =Slot50_table
    moveq r3, #0
    ldr r0, [r0, r1]
    bic r2, r2, #8
    tst r0, #0x200
    mov r1, r3, lsl #0x1f
    orr r1, r2, r1, lsr #28
    str r1, [sp, #0x10]
    ldrb r0, [r4, #4]
    movne r3, #1
    ldr r2, [sp, #0x10]
    mul r1, r0, r11
    ldr r0, =Slot50_table
    moveq r3, #0
    ldr r0, [r0, r1]
    bic r2, r2, #0x10
    tst r0, #0x400
    mov r1, r3, lsl #0x1f
    orr r1, r2, r1, lsr #27
    str r1, [sp, #0x10]
    ldrb r0, [r4, #4]
    movne r3, #1
    ldr r2, [sp, #0x10]
    mul r1, r0, r11
    ldr r0, =Slot50_table
    moveq r3, #0
    ldr r0, [r0, r1]
    bic r2, r2, #0x20
    mov r1, r3, lsl #0x1f
    orr r1, r2, r1, lsr #26
    str r1, [sp, #0x10]
    tst r0, #0x1000
    ldrb r1, [r4, #4]
    movne r7, #1
    ldr r3, [sp, #0x10]
    mul r0, r1, r11
    ldr r2, =REGW(0x21350b5, 0x2135095, 0x2135175)
    moveq r7, #0
    ldrb r5, [r2, r0]
    bic r3, r3, #0x40
    mov r2, r7, lsl #0x1f
    orr r7, r3, r2, lsr #25
    mov r2, r5, asr #2
    ldr r1, =REGW(0x21350b6, 0x2135096, 0x2135176)
    mov r4, r5, asr #4
    ldrh r3, [r1, r0]
    ldr r1, =REGW(0x21350f8, 0x21350d8, 0x21351b8)
    bic r7, r7, #0x180
    mov r2, r2, lsl #0x1e
    orr r7, r7, r2, lsr #23
    ldr r2, =REGW(0x21350c8, 0x21350a8, 0x2135188)
    bic r7, r7, #0x600
    mov r5, r5, lsl #0x1e
    orr r7, r7, r5, lsr #21
    ldr r5, [r2, r0]
    ldrb r1, [r1, r0]
    bic r7, r7, #0x1800
    mov r2, r4, lsl #0x1e
    ldr r0, =0xff801fff
    orr r2, r7, r2, lsr #19
    and r2, r2, r0
    mov r0, r3, lsl #0x16
    orr r0, r2, r0, lsr #9
    bic r0, r0, #0xc0000000
    bic r2, r0, #0x3f800000
    mov r0, r1, lsl #0x19
    orr r4, r2, r0, lsr #2
    add r3, sp, #0
    mov r0, r6
    mov r1, r10
    mov r2, #0x34
    str r5, [sp, #0x14]
    str r4, [sp, #0x10]
    bl wifi_StartConnect
    cmp r0, #0
    bne _L2052f78
    mov r0, #0x40
    bl a5_sound
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2052f78:
    mov r0, #0x3e
    bl a5_sound
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2052f88:
    add sb, sb, #1
    cmp sb, r8
    blt _L2052d80
_L2052f94:
    ldrh r0, [r5, #4]
    cmp r0, #0
    addne sp, sp, #0x18
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r0, =REGW(0x212c510, 0x212c4f0, 0x212c5d0)
    ldrh r0, [r0]
    tst r0, #2
    addeq sp, sp, #0x18
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    mov r0, r6
    bl wifi_Reset
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2052fc8:
    cmp r7, #8
    beq _L2052fdc
    cmp r7, #0xb
    addne sp, sp, #0x18
    ldmnefd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2052fdc:
    ldrh r0, [r5, #4]
    cmp r0, #0
    bne _L2053008
    ldr r0, =REGW(0x212c510, 0x212c4f0, 0x212c5d0)
    ldrh r0, [r0]
    tst r0, #2
    beq _L2053008
    mov r0, r6
    bl wifi_Reset
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L2053008:
    bl func_020280e0
    tst r0, #0x40
    beq _L20530c0
    ldr r0, [r5, #0x24]
    add r0, r0, #1
    cmp r0, #0x78
    addls sp, sp, #0x18
    str r0, [r5, #0x24]
    ldmlsfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldrb r0, [r5, #8]
    orr r0, r0, #0x80
    strb r0, [r5, #8]
    bl Wireless_UpdateFlags
    ldr r0, =REGW(0x212c58c, 0x212c56c, 0x212c64c)
    ldrh r0, [r0]
    tst r0, #9
    beq _L20530b0
    ldr r0, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    mov r1, #0
    ldrb r2, [r0]
    strb r1, [r5]
    cmp r7, #8
    add r2, r2, #1
    strb r2, [r0]
    bne _L2053074
    mov r0, r6
    bl wifi_SetEntry
_L2053074:
    bl func_020280e0
    and r0, r0, #0xf
    dcd REGW(0xfa00c55f, 0xfa00c55f - 8, 0xfa00c55f - 0x19) // blx Rand_Spread
    ldr r1, =REGW(0x212c7c8, 0x212c7a8, 0x212c888)
    strb r0, [r1]
    bl func_0202809c
    ldr r0, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    mvn r1, #0
    str r1, [r0, #0xc]
    bl func_02050910
    mov r0, #3
    mov r1, #8
    bl Pad_SetBlend
    ldr r0, =0x80040000
    bl a5_sound
_L20530b0:
    ldr r0, =REGW(0x212c58c, 0x212c56c, 0x212c64c)
    add sp, sp, #0x18
    strh r8, [r0]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20530c0:
    ldrb r0, [r5, #8]
    and r0, r0, #0x7f
    strb r0, [r5, #8]
    str r8, [r5, #0x24]
    add sp, sp, #0x18
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x02053114 CheckPalettes
EXTERN_C_DECL void Display_RestoreCP15(void);
void Palette_CheckConsistency(void)
{
    if (*(vu8*)g_0212c5ac != 0)
        return;
    *(u16*)(g_0212c9a8 + 0x12) = 8;
    switch (g_021349c0[0]) {
    case 0:
    case 1:
        return;
    case 2:
        break;
    default:
        return;
    }
    func_0202a60c();
    Display_RestoreCP15();
    {
        u8* table = &g_0212c7c8;
        u8 a = table[0x2c] & 0xf0;
        if (a == 0xf0)
            return;
        for (u8 i = 1; i < table[0]; i++) {
            u32 b = table[i * 8 + 0x2c] & 0xf0;
            if (b != 0xf0 && a != b) {
                func_02082ee0(8);
                return;
            }
        }
    }
}
