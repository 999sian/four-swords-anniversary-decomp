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
#include "regiona7_wireless.h"
#include "wireless_slot.h"
#include "regiona7_wireless_alias.h"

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

// rom: 0x02050880 Palette_Blend
extern "C++" void Palette_Blend(int a, int b)
{
    u32 scaled = a * 8;
    u32 blend = scaled * b;
    int inverse = 256 - b;
    u16* src = (u16*)g_0216fd04;
    u16* dst = (u16*)g_02170104;
    u8 bank = 0;
    do {
        u8 count = 16;
        do {
            u32 color = *src++;
            --count;
            u32 upper = color >> 5;
            u32 red = (color & 31) << 3;
            u32 green = (upper & 31) << 3;
            u32 blue = ((upper >> 5) & 31) << 3;
            red = red * inverse + blend;
            green = green * inverse + blend;
            blue = blue * inverse + blend;
            *dst++ = ((green >> 11) << 5) | (red >> 11) | ((blue >> 11) << 10);
        } while (count != 0);
        ++bank;
    } while (bank < 32);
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

// rom: 0x02051508 StateMachine_B
extern "C" void Calls_fn_02015af8(int);
#pragma push
#pragma opt_strength_reduction off
extern "C" void StateMachine_B(void)
{
u8 s=G_VID->state;
switch(s){
case 0:{
 if(*(u16*)g_frameCounter&31)break;
 u8 c=G_VID->phaseCount;
 if(c<7){G_VID->phaseCount=c+1;break;}
 g_021349c0[0]=s+1; G_VID->timer=120; a5_sound(0x203);break;
}
case 1:{
 if(!(*(u16*)g_frameCounter&15)){
 ((Cam*)((Cam*)g_02134d30)->objptr)->mode=(Rand32()&3)*2;
 ((Cam*)NODE(En_table))->mode=(Rand32()&3)*2;
 }
 G_VID->timer=(u16)(G_VID->timer-1);
 if(G_VID->timer)break;
 g_021349c0[0]++;
 a5_sound(0x1ae);
 Cam* o=(Cam*)((void*(*)(int,int,int))F_02076858)(0x62,0,0);
 o->posX=0xa0;o->posY=4;break;
}
case 2:{
 if(((Cam*)g_02134d30)->objptr && !(*(u16*)g_frameCounter&15)){
 ((Cam*)((Cam*)g_02134d30)->objptr)->mode=(Rand32()&3)*2;
 ((Cam*)NODE(En_table))->mode=(Rand32()&3)*2;
 }
 u8 ev=G_VID->event;
 if(ev==1){func_0204fa20(0);G_VID->event=0;break;}
 if(ev!=2)break;
 Cam* o=(Cam*)((void*(*)(int,int,int))F_02076858)(0x5a,1,0x14);
 o->posX=((Cam*)NODE(En_table))->posX-8;
 o->posY=((Cam*)NODE(En_table))->posY-16;
 g_021349c0[0]++;G_VID->timer=60;
 En_setKindFlags(0,16,16);
 ((Cam*)NODE(En_table))->mode=0;break;
}
case 3:
 G_VID->timer=(u16)(G_VID->timer-1);
 if(!G_VID->timer)g_021349c0[0]=s+1;break;
case 4:{
 Cam* cam = reinterpret_cast<Cam*>(REGW(0x0212c648,0x0212c628,0x0212c708));
 if(cam->scrollY>16){
 cam->scrollY=cam->scrollY-8;
 ((Cam*)g_0212c75c)->width=cam->scrollY;
 ((Cam*)g_0212c75c)->scrollCopy=((Cam*)g_0212c75c)->width;
 break;
 }
 cam->scrollY=16;
 ((Cam*)g_0212c75c)->width=16;
 g_021349c0[0]=s+1;
 ((Cam*)g_0212c75c)->scrollCopy=16;
 G_VID->timer=40;a5_sound(0x1af);break;
}
case 5:
 G_VID->timer=(u16)(G_VID->timer-1);
 if(G_VID->timer)break;
 StateMachine_ResetPhase();break;
case 6:
 G_VID->timer=(u16)(G_VID->timer-1);
 if(G_VID->timer)break;
 StateMachine_ResetPhase();break;
case 7:
 G_VID->timer=(u16)(G_VID->timer-1);
 if(G_VID->timer)break;
 StateMachine_ResetPhase();break;
case 8:{
 if(G_CAM->state)break;
 G_CAM->counterHi=0;G_CAM->objptr=0x20fff0;
 func_02050910();
 if(*(u16*)g_frameCounter&7)break;
 u8 c=G_VID->phaseCount;
 if(c<7){G_VID->phaseCount=c+1;break;}
 g_021349c0[0]++;func_02049f0c(4);
 data_0217d384[3]=(data_0217d384[3]&~31u)|1;
 data_0217d384[4]=(data_0217d384[4]&~31u)|16;break;
}
case 9:
 if((data_0217d384[0]&127)!=6)break;
 func_02049eb8();g_021349c0[0]++;G_VID->phaseFlag=1;a5_sound(0x1fa);break;
case 10:Scroll_EaseStep();break;
case 11:{
 if(!(*(u16*)g_frameCounter&1))break;
 Cam* cam = reinterpret_cast<Cam*>(REGW(0x0212c648,0x0212c628,0x0212c708));
 if(cam->scrollY<0x88){
 cam->scrollY=cam->scrollY+1;
 ((Cam*)g_0212c75c)->width=cam->scrollY;
 ((Cam*)g_0212c75c)->scrollCopy=((Cam*)g_0212c75c)->width;break;
 }
 cam->scrollY=0x88;
 u8 phase=*(vu8*)g_0212c4dc;
 G_VID->state=4;*(vu8*)g_0212c4dc=phase+1;G_VID->timer=40;break;
}
default:break;
}
}
#pragma pop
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

// rom: 0x02052244 StateMachine_F
#include "regiona7_f.h"
extern "C" u16 data_0212c510;
extern "C" void StateMachine_F(void) {
 u8 s=G_VID->state;
 switch(s) {
 case 0:
  G_VID->timer--;
  if(G_VID->timer) return;
  ((volatile Cam*)G_VID)->state=s+1;
  En_spawnKind86(1); En_spawnKind86(2); En_spawnKind86(3);
  ((Cam*)(En_table+0x94))->phaseCount=11;
  ((Cam*)(En_table+0x128))->phaseCount=11;
  ((Cam*)(En_table+0x1bc))->phaseCount=11;
  return;
 case 1: {
  u32 mask=0xf877ffff;
  enum FadeLimit { FadeMax=0x1c };
  FadeLimit hi=FadeMax;
  Cam* c=(Cam*)REGW(0x0212c5ac,0x0212c58c,0x0212c66c);
  c->objptr=mask;
  ((volatile Cam*)c)->counterHi=hi;
  ((volatile Cam*)G_VID)->state=s+1;
  a5_sound(0x1fe);return;
 }
 case 2: {
  u8 n=G_VID->phaseCount;
  if(n<16) {if(!(*(u16*)g_frameCounter&7)) G_VID->phaseCount=n+1;return;}
  ((volatile Cam*)G_VID)->state=s+1;G_VID->timer=60;return;
 }
 case 3:
  G_VID->timer--;
  if(G_VID->timer)return;
  ((volatile Cam*)G_VID)->state=s+1;
  G_VID->timer=240;Sprite_InitScrollTargets();return;
 case 4:
  if(G_VID->timer==120)a5_sound(0x208);
  *(u16*)&((Cam*)g_021349c0)->timer = *(u16*)&((Cam*)g_021349c0)->timer - 1;
  if(*(u16*)&((Cam*)g_021349c0)->timer)return;
  g_021349c0[0]++;
  a5_sound(0x1ff);return;
 case 5: {
  u8 n=G_VID->phaseCount;
  if(n) {if(!(*(u16*)g_frameCounter&7))G_VID->phaseCount=n-1;return;}
  ((volatile Cam*)G_VID)->state=s+1;G_VID->timer=120;a5_sound(0x1fd);return;
 }
 case 6:
  G_VID->timer--;
  if(G_VID->timer)return;
  ((volatile Cam*)G_VID)->state=s+1;G_VID->timer=60;
  En_sharedState[0]|=16;
  a5_sound(0x222);a5_sound(0x800b01b0);return;
 case 7:
  G_VID->timer--;
  if(G_VID->timer)return;
  ((volatile Cam*)G_VID)->state=s+1;G_VID->timer=30;
  Sprite_SetMode(0,14);return;
 case 8:StateMachine_Advance(1,15);return;
 case 9:StateMachine_Advance(2,16);return;
 case 10:StateMachine_Advance(0,17);return;
 case 11:StateMachine_Advance(1,18);return;
 case 12:
  if((g_0217d384[0]&127)!=6)return;
  func_02049eb8();G_VID->unk0f=255;
  G_VID->state++;G_VID->timer=120;En_sharedState[0]|=32;
  a5_sound(0x80040000);return;
 case 13: {
  if(!(*(u16*)g_frameCounter&1))return;
  s16 y=((Cam*)g_0212c648)->scrollY;
  if(y>91) {
   ((Cam*)g_0212c648)->scrollY=y-1;
   ((Cam*)g_0212c75c)->width=((Cam*)g_0212c648)->scrollY;
   ((Cam*)g_0212c75c)->scrollCopy=((Cam*)g_0212c75c)->width;
   return;
  }
  a5_sound(0x1b1);G_VID->state++;G_VID->timer=420;return;
 }
 case 14:
  if(G_VID->timer==60) {
   a5_sound(0x201);u32 d=40;
   Sprite_SetScrollTarget(0,6,d);Sprite_SetScrollTarget(1,7,d);Sprite_SetScrollTarget(2,8,d);
  }
  G_VID->timer--;
  if(G_VID->timer)return;
  StateMachineSetObject((Cam*)REGW(0x0212c5ac,0x0212c58c,0x0212c66c), (u32)-1);func_02050910();func_02029d0c(0,0x6739);
  G_VID->delay=0;G_VID->pal=255;g_mode500[0]=2;g_0212c4dc[0]=0;
  data_0212c510&=0xfff7;return;
 }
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

// rom: 0x020527f0 Video_InitVRAM
#include "regiona7_vram_proto.h"
extern "C" u8 a26_ccb0[];
extern "C" u8 a26_dd90[];
extern "C" void Video_InitVRAM(void)
{
    if (g_0212c5ac[0] != 0) return;
    func_02012e68();
    volatile VideoDisplayRegs* regs = (volatile VideoDisplayRegs*)0x04000000;
    regs->control = ((u32 (*)(u32, u32))func_0202a754)(0, regs->control);
    ((volatile VideoBgInit*)g_0212c75c)->unk00 = 0x40;
    func_02015b10(0xc0, (void*)0x07000000, 0x400);
    func_02015b10(0xc0, a26_dd90, 0x800);
    func_02015b10(0, a26_ccb0, 0x200);
    data_0212c4e0[0] = 0;
    data_0212c4c8[0] = 0;
    ((VideoPointerSlot*)data_0212c56c)->value = a26_ccb0;
    ((VideoPointerSlot*)a26_c570)->value = (u8*)REGW(0x0212cdb0,0x0212cd90,0x0212ce70);
    ((VideoPointerSlot*)a26_c528)->value = a26_dd90;
    func_0204a048();
    func_0204bb9c();
    func_0204bbb8();
    func_02015b10(0, (void*)0x0601c000, 0x200);
    func_02015b10(0, (void*)0x06000800, 0x800);
    func_02029b38(5);
    func_02029fe8(3);
    ((VideoWordSlot*)g_02134914)->value = 0;
    func_02029d0c(0, 0x6739);
    ((volatile VideoBgInit*)g_0212c75c)->unk66 = 0x3c64;
    ((volatile VideoBgInit*)g_0212c75c)->unk0c = 0;
    ((volatile VideoBgInit*)g_0212c75c)->unk08 = 0x114;
    ((volatile VideoBgInit*)g_0212c75c)->tiles = REGW(0x021361a0,0x02136180,0x02136260);
    ((volatile VideoBgInit*)g_0212c75c)->unk16 = 0xfff8;
    ((volatile VideoBgInit*)g_0212c75c)->unk18 = 0xfff0;
    ((volatile VideoBgInit*)g_0212c75c)->unk14 = 0x21d;
    ((volatile VideoBgInit*)g_0212c75c)->unk22 = 0;
    ((volatile VideoBgInit*)g_0212c75c)->unk24 = 0x5b;
    ((volatile VideoBgInit*)g_0212c75c)->unk2e = 0;
    ((volatile VideoBgInit*)g_0212c75c)->unk30 = 0x5b;
    VideoCursorInit* cursor = (VideoCursorInit*)REGW(0x0212c648,0x0212c628,0x0212c708);
    cursor->unk20 = 0;
    cursor->unk22 = 0x5b;
    f2076804(&data_020d80d8);
    data_02104a20[0] = regs->control & 0x300010;
    Display_SetObjVRamMode((GxObjVRamMode)0x100010);
    volatile u8* const phase = g_0212c4dc;
    G_VID->counter = 0;
    ++phase[0];
    G_VID->timer = 4;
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
#pragma push
#pragma opt_lifetimes off
void CameraUpdate(void)
{
    Sel* selected = (Sel*)REGW(0x2171df8,0x2171dd8,0x2171eb8);
    Cam* v;
    void* session;
    int state;
    int count;
    int i;
    void* entry;
    int stride = 80;
    count = 0;
    session = GetWirelessSession();
    void* ctx = GetGlobalContext();
    v = G_VID;
    WirelessAdvert advert;
    if (v->timer) v->timer--;
    if (*(u16*)data_0212c514 & 9) v->timer = 4;
    if (!_Z11Game_IsBusyv(ctx)) {
        if (!v->timer && (*(u16*)g_0212c510 & 2)) {
            ((Cam*)g_0212c4dc)->state = ((Cam*)g_0212c4dc)->state - 1;
            func_0202811c();
            Cls_020463f0(count);
            Palette_Blend(((u8*)&G_CAM->counter)[1], count);
            G_CAM->objptr = count - 1;
            func_02050910();
            v->counter = count;
            return;
        }
        if (func_020280e0() & 64) {
            if (++((WirelessVideoView*)v)->heldFrames <= 120) return;
            v->flags |= 128;
            Wireless_UpdateFlags();
            if (!(*(u16*)g_0212c58c & 9)) {
            } else {
                v->state = count;
                ((Cam*)g_0212c4dc)->state = ((Cam*)g_0212c4dc)->state + 1;
                g_0212c7c8 = ((u32 (*)(u32))Rand_Spread)(func_020280e0() & 15);
                func_0202809c();
                G_CAM->objptr = count - 1;
                func_02050910();
                Pad_SetBlend(3,8);
                a5_sound(0x80040000);
            }
            *(u16*)g_0212c58c = count;
            return;
        }
        *(volatile u8*)&v->flags &= 127;
        *(volatile u32*)&((WirelessVideoView*)v)->heldFrames = count;
        return;
    }
    state = Game_MgrCheck(session);
    if (func_02090ecc(session)) return;
    if (state == 2) {
        wifi_PowerOffReset(session);
        if (state) {
            do {
                OS_WaitVBlankIntr();
                Cls_0211b0cc__vptr_user1(session);
            } while (Game_MgrCheck(session));
        }
        ((Cam*)g_0212c4dc)->state = ((Cam*)g_0212c4dc)->state - 1;
        func_0202811c();
        Cls_020463f0(count);
        Palette_Blend(((u8*)&G_CAM->counter)[1],count);
        G_CAM->objptr = count - 1;
        func_02050910();
        v->counter = count;
        return;
    }
    if ((u32)(state-14) <= 1) {
        wifi_Reset(session);
        return;
    }
    if (state == 5) {
        count = func_02091d38(session);
        for (i=0; i<count; i++) {
            entry = (void*)func_02091d40(session,i);
            if (entry) {
                wifi_Reset(session);
                if (state != 2) {
                    do {
                        OS_WaitVBlankIntr();
                        Cls_0211b0cc__vptr_user1(session);
                    } while (Game_MgrCheck(session) != 2);
                }
                ((void (*)(u16*, const void*))wcscpy)(advert.name, ((SrcB*)g_021350b0)[selected->idx].pad8);
                u32 nextFlag = (((SrcB*)g_021350b0)[selected->idx].flags & 2) != 0;
                ((volatile WirelessAdvert*)&advert)->kind = 0;
                u32 flag0 = (((SrcB*)g_021350b0)[selected->idx].flags & 1) != 0;
                advert.flag2 = nextFlag;
                u32 flag1 = (((SrcB*)g_021350b0)[selected->idx].flags & 0x200) != 0;
                advert.flag1 = flag0;
                u32 flag2 = (((SrcB*)g_021350b0)[selected->idx].flags & 0x400) != 0;
                advert.flag200 = flag1;
                u32 flag3 = (((SrcB*)g_021350b0)[selected->idx].flags & 0x1000) != 0;
                advert.flag400 = flag2;
                u32 offset = selected->idx * sizeof(SrcB);
                advert.flag1000 = flag3;
                short attributes = *((u8*)(g_021350b5 + offset));
                advert.attr2 = attributes >> 2;
                u16 value = *((u16*)(g_021350b6 + offset));
                advert.attr0 = attributes;
                u8 mode = *((u8*)(g_021350f8 + offset));
                unsigned long extra = *((u32*)(g_021350c8 + offset));
                advert.attr4 = attributes >> 4;
                advert.value = value;
                advert.reserved = 0;
                advert.mode = mode;
                advert.extra = extra;
                advert.packed = (advert.packed & ~0x3f800000u) | ((mode & 127) << 23);
                if (!((int (*)(void*,void*,int,WirelessAdvert*))wifi_StartConnect)(session,entry,0x34,&advert)) {
                    a5_sound(64);
                    return;
                }
                a5_sound(62);
                return;
            }
        }
        if (v->timer) return;
        if (!(*(u16*)g_0212c510 & 2)) return;
        wifi_Reset(session);
        return;
    }
    if (state != 8 && state != 11) return;
    if (!v->timer && (*(u16*)g_0212c510 & 2)) {
        wifi_Reset(session);
        return;
    }
    if (func_020280e0() & 64) {
        if (++((WirelessVideoView*)v)->heldFrames <= 120) return;
        v->flags |= 128;
        Wireless_UpdateFlags();
        if (!(*(u16*)g_0212c58c & 9)) {
        } else {
            v->state = 0;
            ((Cam*)g_0212c4dc)->state = ((Cam*)g_0212c4dc)->state + 1;
            if (state == 8) wifi_SetEntry(session);
            g_0212c7c8 = ((u32 (*)(u32))Rand_Spread)(func_020280e0() & 15);
            func_0202809c();
            G_CAM->objptr = -1;
            func_02050910();
            Pad_SetBlend(3,8);
            a5_sound(0x80040000);
        }
        *(u16*)g_0212c58c = count;
    } else {
        *(volatile u8*)&v->flags &= 127;
        *(volatile u32*)&((WirelessVideoView*)v)->heldFrames = count;
    }
}
#pragma pop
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
