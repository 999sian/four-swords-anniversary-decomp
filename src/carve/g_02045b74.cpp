struct FadeStepState { unsigned char active; unsigned char pad01[2]; unsigned char step; unsigned char paletteMode; unsigned char pad05[3]; short level; };
struct StartupFadeOutput { unsigned char prefix[0x6a]; short brightness; };
extern "C" StartupFadeOutput g_mainStartupWork;
#define EXTERN_C_DECL extern "C"

#include "region.h"

extern "C" void data_020d4408(...);
extern "C" void func_02029650(...);

extern "C" void data_020d4405(...);
extern "C" void func_020296e8(...);

extern "C" void data_020d43f0(...);
extern "C" void func_02053980(...);

extern "C" void data_020d43ed(...);
extern "C" void MM06_SlotInit(...);

extern "C" void data_020d43e4(...);
extern "C" void En_fxTable(...);

extern "C" void data_020d4414(...);
extern "C" void func_0204bb9c(...);
extern "C" void func_02029a44(...);

extern "C" void data_020d43ea(...);
extern "C" void func_02021a10(...);
extern "C" void g_0212c618(...);

extern "C" void data_020d4402(...);
extern "C" void data_020d4421(...);
extern "C" void _Z10ClearCachev(...);
extern "C" void func_0204bbb8(...);
extern "C" void func_02028fe8(...);
extern "C" void func_0207c26c(...);

extern "C" void data_020d4306(...);
extern "C" void data_020d43f6(...);
extern "C" void data_020d4435(...);
extern "C" void func_0202a5f4(...);
extern "C" void func_020247b8(...);
extern "C" void _Z14MapScreen_Initv(...);
extern "C" void Mode2_PickPalette(...);
extern "C" void func_02043728(...);

extern "C" void data_020d430d(...);
extern "C" void data_020d43a3(...);
extern "C" void data_020d43f3(...);
extern "C" void data_020d442a(...);
extern "C" const unsigned short data_020fe32a[];
extern "C" void func_02053924(...);
extern "C" void Pool_Reset(...);
extern "C" void func_020499c8(...);
extern "C" void func_0202b598(...);
extern "C" void func_02021fb0(...);

extern "C" void data_020d42f1(...);
extern "C" void data_020d436f(...);
extern "C" void data_020d4411(...);
extern "C" void data_020d4418(...);
extern "C" const unsigned short data_020fc0fe[];
extern "C" const unsigned short data_020fe334[];
extern "C" void Heap_Commit(...);
extern "C" void func_02080e58(...);
extern "C" void Layout_EmitFrames(...);
extern "C" unsigned short g_frameCounter;
extern "C" void _Z15UpdateLiveTilesv(...);

extern "C" void data_020d42ea(...);
extern "C" void data_020d4325(...);
extern "C" void data_020d437c(...);
extern "C" void data_020d440e(...);
extern "C" void data_020f9349(...);
extern "C" const unsigned short data_020fc102[];
extern "C" const unsigned short data_020fe2f8[];
extern "C" void func_0202a60c(...);
extern "C" void g_tiles(...);
extern "C" void Msg_ClearCounters(...);
extern "C" void _Z13SelectPalettev(...);
extern "C" void func_0204370c(...);
extern "C" void func_0204a0b4(...);
extern "C" void Ctx_SweepActors(...);

extern "C" void data_020d42dd(...);
extern "C" void data_020f3a9e(...);
extern "C" void data_020d42ff(...);
extern "C" void data_020d431c(...);
extern "C" void data_020d433b(...);
extern "C" void data_020d4389(...);
extern "C" void data_020d43e7(...);
extern "C" void data_020f9364(...);
extern "C" void data_020f9c7c(...);
extern "C" const unsigned short data_020fc106[];
extern "C" const unsigned short data_020fe302[];
extern "C" void Mode2_StageSetup(...);
extern "C" void func_02015b10(...);
extern "C" void func_02029b38(...);
extern "C" void Msg_Init(...);
extern "C" void func_0202b5d4(...);
extern "C" void func_02056f0c(...);
extern "C" void func_0202809c(...);

extern "C" void data_020d42d7(...);
extern "C" void data_020f3a94(...);
extern "C" void data_020d4314(...);
extern "C" void data_020d4322(...);
extern "C" void data_020d4341(...);
extern "C" void data_020d4348(...);
extern "C" void data_020d4354(...);
extern "C" void data_020d43bd(...);
extern "C" void data_020d43ff(...);
extern "C" void data_020f935b(...);
extern "C" void data_020f9c85(...);
extern "C" void data_020fb69e(...);
extern "C" const unsigned short data_020fc10a[];
extern "C" void data_020d445d(...);
extern "C" const unsigned short data_020fe320[];
extern "C" void data_020ff23a(...);
struct SubModeVal { unsigned int kind : 2; unsigned int rest : 30; unsigned char pad04[0x30]; };
extern "C" SubModeVal SubModeValueTable[];
extern "C" void func_0207c334(...);
extern "C" void func_02029fe8(...);
extern "C" void func_02024880(...);
extern "C" void func_0202b828(...);
extern "C" void Ring_Update(...);
extern "C" void func_02076f40(...);
extern "C" const unsigned short* const data_021037d8[];

extern "C" const unsigned char data_020d41b0[];
extern "C" void data_020d42e0(...);
extern "C" void data_020f3a99(...);
extern "C" void data_020d42f8(...);
extern "C" void data_020d431f(...);
extern "C" void data_020d4344(...);
extern "C" void data_020d4351(...);
extern "C" void data_020f6f52(...);
extern "C" void data_020d435d(...);
extern "C" void data_020d43ca(...);
extern "C" void data_020d440b(...);
extern "C" void data_020f9352(...);
extern "C" void data_020f9c82(...);
extern "C" void data_020d444e(...);
extern "C" void data_020fb6a3(...);
extern "C" const unsigned short data_020fc10e[];
extern "C" void data_020d4458(...);
extern "C" const unsigned short data_020fe33e[];
extern "C" void data_020ff243(...);
extern "C" void data_020ff7c9(...);
extern "C" void data_020ffb76(...);
extern "C" void MM06_BlitVram(...);
extern "C" void _Z14ClearLiveTilesv(...);
extern "C" void func_0202a754(...);
extern "C" void _Z9LoadStagev(...);
extern "C" void Func_02076898(...);
extern "C" void Msg_Update(...);
extern "C" void func_02049a00(...);
extern "C" void GetGlobalContext(...);
extern "C" const unsigned short data_021037c8[];

extern "C" void Ent_RecalcBox(...);
extern "C" unsigned char g_0212c7c8[];
extern "C" void func_0200db54(...);
extern "C" unsigned char* F_02076858(...);
extern "C" int _Z11AddLiveTilePti(...);
extern "C" void data_020d42da(...);
extern "C" void data_020f3a8e(...);
extern "C" void data_020d42e7(...);
extern "C" void data_020d432f(...);
extern "C" void data_020d4338(...);
extern "C" void data_020d434e(...);
extern "C" void data_020f6f5c(...);
extern "C" void data_020d4396(...);
extern "C" void data_020d43d7(...);
extern "C" void data_020d43fc(...);
extern "C" void data_020f9340(...);
extern "C" void data_020f9c88(...);
extern "C" void data_020d4440(...);
extern "C" void data_020fb699(...);
extern "C" const unsigned short data_020fc112[];
extern "C" void data_020d4462(...);
extern "C" const unsigned short data_020fe316[];
extern "C" void data_020ff240(...);
extern "C" void data_020ff7cc(...);
extern "C" void _Z12BlitTileListPhj(...);
extern "C" unsigned short g_entTick[10];   // 0x0212C5BC. Size/type chosen to match codegen (u16 timers at +0/+2/+4 are used, byte at +0x12 is written); real extent unverified (dsd: data(any), no neighbour symbol below 0x0212C5E0).
extern "C" void MM06_ResetAll(...);
extern "C" void Msg_ClearBank(...);
extern "C" void WmManager_instance(...);
extern "C" void func_02029d0c(...);
extern "C" void a5_sound(...);
extern "C" void MM06_EntityTick(...);
extern "C" void MM06_SetAnim(...);
extern "C" int _Z11Game_IsBusyv(...);
extern "C" const unsigned short* const data_021037ec[];

extern "C" void func_0204c178(...);
extern "C" unsigned char Ent_InheritDir(unsigned char* a, unsigned char* b);
extern "C" unsigned char En_table[];
extern "C" void func_02050390(...);
extern "C" unsigned char* Func_0204bcc8(...);
extern "C" const unsigned int data_020d42b4[8];
extern "C" void* func_02025d2c(...);
extern "C" void func_02029a50(...);
extern "C" void (* const data_020f2b1c[])();
extern "C" void data_020d42d4(...);
extern "C" void data_020f3a91(...);
extern "C" void data_020d42e4(...);
extern "C" void data_020d4328(...);
extern "C" void data_020d433e(...);
extern "C" void data_020d434b(...);
extern "C" void data_020f6f57(...);
extern "C" void data_020d4366(...);
extern "C" void data_020d43b0(...);
extern "C" void data_020d43f9(...);
extern "C" void data_020f932e(...);
extern "C" void data_020f9c7f(...);
extern "C" void data_020d4447(...);
extern "C" void data_020fb694(...);
extern "C" void func_02021a94(...);
extern "C" const unsigned short data_020fc116[];
extern "C" void data_020d4467(...);
extern "C" const unsigned short data_020fe30c[];
extern "C" void data_020ff23d(...);
extern "C" void data_020ff7c6(...);
extern "C" void data_020d446c(...);
extern "C" void (* const data_02103678[12])();
extern "C" unsigned char g_mode500[0x5c];
extern "C" unsigned char data_0212c4dc;
extern "C" unsigned char g_0212c5ac[];
extern "C" unsigned char g_0212c75c[];
extern "C" int data_02134914;
extern "C" int data_02134910;
extern "C" unsigned int data_0212c550;
extern "C" unsigned int data_0212c554;
extern "C" unsigned int Rand32(void);
extern "C" unsigned char data_021348e8;
extern "C" unsigned char data_021348f8[];
extern "C" unsigned char data_02134934[];
extern "C" unsigned short g_021355a0[];
extern "C" unsigned short data_02135da0[];
extern "C" void L_020845b0(void* dst, const void* src, unsigned int size);
extern "C" int L_02085024(unsigned char* e, const unsigned short* tile, unsigned char layer);
extern "C" unsigned char data_0212c648[];
extern "C" unsigned char data_021349c0[];
extern "C" int L_02083d18(unsigned char* e, int dy, int z);
extern "C" void func_020827a8(...);
extern "C" void (* const data_02103668[])();
extern "C" void Actor_Actor(...);
extern "C" int func_020280d0(...);
extern "C" void func_02080ed4(...);
extern "C" void func_0202903c(...);
extern "C" void func_02053958(...);
extern "C" unsigned int func_020280e0(...);
extern "C" void func_02049f38(...);
extern "C" const unsigned short data_02103758[];

// ROM transcription for contiguous dsd range 0x02045b74-0x020483f8.
extern "C" void func_02045b74(unsigned char* src, unsigned char* dst);
extern "C" unsigned char* func_02045bd4(void* owner, unsigned char a, unsigned char b);
extern "C" void Pad_Feedback_Move(unsigned char* src, unsigned char* a, unsigned char* b);
extern "C" unsigned char Layout_ResolveHits(unsigned char* actor, int mode);
extern "C" unsigned char* Layout_FindNext(void);
extern "C" void Pad_SpawnRow(unsigned char* e, unsigned int row, int x, int y);
extern "C" void Pad_ScanList(const unsigned short* list, int unused1, int unused2, unsigned char layer);
extern "C" unsigned int Pad_BitMask(unsigned int v);
extern "C" unsigned char Pad_AllocSound(unsigned char id);
extern "C" void func_020461e0(void);
extern "C" void Pad_BlendHelper(void);
extern "C" void Pad_SetBlend(unsigned char mode, unsigned char arg);
extern "C" void Cls_020f2b14__vptr_user1(void);
extern "C" void Cls_020f2b14_vf00(FadeStepState*);
extern "C" void Cls_020f2b14_vf01(FadeStepState*);
extern "C" void Cls_020463f0(int);
extern "C" void Key_Feedback_020464c0(void);
extern "C" void Key_Feedback_02046538(unsigned int arg);
extern "C" void Key_Feedback_020465ec(void);
extern "C" void Key_Feedback_020466cc(unsigned int arg);
extern "C" void Key_Feedback_02046758(void);
extern "C" void Key_Feedback_020467d0(unsigned int arg);
extern "C" void Key_Feedback_020468d4(unsigned int arg);
extern "C" void Key_Feedback_02046974(void);
extern "C" void Key_Feedback_02046a70(void);
extern "C" void Key_Feedback_02046b48(unsigned int arg);
extern "C" void Key_Feedback_02046cec(unsigned int arg);
extern "C" void Key_Feedback_02046dd0(unsigned int arg);
extern "C" void Key_Feedback_02046f8c(unsigned int arg);
extern "C" void Key_Feedback_0204700c(unsigned int arg);
extern "C" void func_020470e8(const unsigned short* xy, int a, int b);
extern "C" void Key_Feedback_0204711c(void);
extern "C" void Key_Feedback_020471f8(unsigned int arg);
extern "C" void Key_Feedback_0204725c(unsigned char layer);
extern "C" void Key_Feedback_02047334(unsigned int arg);
extern "C" void Key_Feedback_02047398(unsigned int arg);
extern "C" void func_02047414(unsigned int arg);
extern "C" void MainMode01(void);
extern "C" void MainMode02(void);
extern "C" void func_02047478(void);
extern "C" void Mode2_Stage0Arm(void);
extern "C" void Mode2_StageRecordLoad(void);
extern "C" void Mode2_Phase2(void);
extern "C" void Mode2_SubTableDispatch(void);
extern "C" void Mode2_Screen2Init(void);
extern "C" void Mode2_Phase3(void);
extern "C" void func_020479d4(void);
extern "C" void Mode2_StageClear(void);
extern "C" void Mode2_StageLoad(void);
extern "C" void Mode2_TileScrollAdvance(void);
extern "C" void Mode2_ActorUpdate(void);
extern "C" int Mode2_AllReady(void);
extern "C" void Mode2_UpdateTimer(void);
extern "C" unsigned short Mode2_TimerDigits(void);

// rom: 0x02045b74 func_02045b74
extern "C" void func_02045b74(unsigned char* src, unsigned char* dst)
{
    dst[0x19] = src[0x19] & 0xfe;
    *(unsigned int*)(dst + 0x30) = *(unsigned int*)(src + 0x30);
    *(unsigned int*)(dst + 0x34) = *(unsigned int*)(src + 0x34);
    *(unsigned int*)(dst + 0x38) = *(unsigned int*)(src + 0x38);
    *(unsigned short*)(dst + 0x50) = *(unsigned short*)(src + 0x50);
    dst[0x52] = src[0x52];
    *(unsigned int*)(dst + 0x60) = *(unsigned int*)(src + 0x60);
    dst[0x68] = src[0x68];
    dst[0x69] = src[0x69];
    dst[0x6b] = src[0x6b];
    *(unsigned short*)(dst + 0x6c) = *(unsigned short*)(src + 0x6c);
}

// rom: 0x02045bd4 func_02045bd4
extern "C" unsigned char* func_02045bd4(void* owner, unsigned char a, unsigned char b)
{
    unsigned char* e = Func_0204bcc8();
    if (e) {
        e[8] = 4;
        e[9] = a;
        e[0xa] = b;
        Ent_RecalcBox(owner, e);
        func_0204c178(5, e);
    }
    return e;
}

// rom: 0x02045c20 Pad_Feedback_Move
extern "C" void Pad_Feedback_Move(unsigned char* src, unsigned char* a, unsigned char* b)
{
    if (a) {
        func_02045b74(src, a);
        if (L_02083d18(a, 6, 0) == 0) {
            int y = *(short*)(a + 0x32) + 6;
            if (y < *(unsigned short*)(data_0212c648 + 0x28))
                *(short*)(a + 0x32) = y;
        }
    }
    if (!b)
        return;
    func_02045b74(src, b);
    if (L_02083d18(b, -6, 0) != 0)
        return;
    if (*(short*)(a + 0x32) - 6 >= 0)
        *(short*)(b + 0x32) -= 6;
}

extern "C" void Func_020852f8(unsigned char* actor, int mode, int dir);
#define HIT_OBJ(e) (*(unsigned char**)((e) + 0x28))

// rom: 0x02045cb0 Layout_ResolveHits
extern "C" unsigned char Layout_ResolveHits(unsigned char* actor, int mode)
{
    unsigned char* e;
    unsigned char dirs[4];
    unsigned char n;
    unsigned char i;
    unsigned char d;
    unsigned char m;
    unsigned char k;
    unsigned char j;

    dirs[3] = 0xff;
    dirs[2] = 0xff;
    dirs[1] = 0xff;
    dirs[0] = 0xff;
    i = 0;
    n = 0;
    do {
        e = En_table + i * 0x94;
        if ((e[0xf] & ~0xd2) == 0)
            continue;
        if (((*(unsigned short*)(actor + 0x50) & *(unsigned short*)(HIT_OBJ(e) + 0x50)) >> 14) == 0)
            continue;
        if ((unsigned short)(*(short*)(HIT_OBJ(e) + 0x32) - *(short*)(actor + 0x32) + 0xc) <= 0x18
            || (unsigned short)(*(short*)(HIT_OBJ(e) + 0x36) - *(short*)(actor + 0x36) + 0xc) <= 0x18) {
            d = Ent_InheritDir(actor, HIT_OBJ(e));
            if ((((d + 0x14) & 0x18) >> 2) == HIT_OBJ(e)[0x2a]) {
                dirs[n] = d;
                n++;
            }
        }
    } while (++i < g_0212c7c8[0]);

    if (n != 0) {
        // drop pairs of opposite directions
        for (j = 0; j < n - 1; j++) {
            for (k = j + 1; k < n; k++) {
                if (((dirs[j] + 0x14) & 0x18) == ((dirs[k] + 4) & 0x18)) {
                    dirs[j] = 0xff;
                    dirs[k] = 0xff;
                    n -= 2;
                }
            }
        }
        for (m = 0; m < *(volatile unsigned char*)g_0212c7c8; m++) {
            if (dirs[m] == 0xff)
                continue;
            d = (dirs[m] + 4) & 0x18;
            Func_020852f8(actor, mode, d);
            if (dirs[m] & 7) {
                if (((dirs[m] - d) & 0x1f) < 0x10)
                    Func_020852f8(actor, 0x80, (unsigned char)((d + 8) & 0x18));
                else
                    Func_020852f8(actor, 0x80, (unsigned char)((d - 8) & 0x18));
            }
        }
    }
    return n;
}

// rom: 0x02045eb4 Layout_FindNext
extern "C" unsigned short data_0212c584[];
extern "C" unsigned char* Layout_FindNext(void)
{
    signed char cur = Rand32() % g_0212c7c8[0];
    signed char step = (Rand32() & 1) ? 1 : -1;
    signed char n;
    unsigned char cnt = g_0212c7c8[0];
    for (n = 0; n < cnt; n++) {
        unsigned char* e = En_table + cur * 0x94;
        if (!(data_0212c584[cur] & 0x1000)) {
            unsigned char* r = *(unsigned char**)(e + 0x28);
            if (r && r[0x45]) return r;
        }
        cur = cur + step;
        if (cur == cnt) cur = 0;
        if (cur == -1) cur = cnt - 1;
    }
    return *(unsigned char**)(En_table + 0x28);
}

// rom: 0x02045f8c Pad_SpawnRow
extern "C" void Pad_SpawnRow(unsigned char* e, unsigned int row, int x, int y)
{
    const unsigned char* tbl;
    unsigned char i;
    unsigned char k;
    unsigned char dir;
    if (row > 7)
        row = 7;
    tbl = data_020d41b0 + row * 4;
    k = Rand32() & 3;
    dir = ((e[0x3e] ^ 0x10) - 3) & 0x1f;
    for (i = 0; i < 4; i++) {
        unsigned char* s = F_02076858(0, tbl[k], 1);
        if (s) {
            s[0x2b] = dir | 0x80;
            func_02050390(e, s, x << 16, y << 16);
        }
        k = (k + 1) & 3;
        dir = (dir + 2) & 0x1f;
    }
}

// rom: 0x0204602c Pad_ScanList
extern "C" void Pad_ScanList(const unsigned short* list, int unused1, int unused2, unsigned char layer)
{
    while (*list != 0xffff) {
        if (_Z11AddLiveTilePti(list, layer)) {
            unsigned char* e = Func_0204bcc8();
            if (e && L_02085024(e, list, layer)) {
                e[0x52] = layer;
                if (e[8] == 6) {
                    switch (e[9]) {
                    case 0x21:
                        e[0x20] = Pad_AllocSound(e[0xa]);
                        data_021348f8[e[0x17] & 3] = e[0xa];
                        break;
                    case 0x2d:
                        data_021348f8[e[0x17] & 3] = e[0xb];
                        break;
                    }
                }
            }
        }
        list += 4;
    }
}

// rom: 0x020460e8 Pad_BitMask
extern "C" unsigned int Pad_BitMask(unsigned int v)
{
    struct Masks { unsigned int w[8]; } masks = *(const Masks*)data_020d42b4;
    return masks.w[(int)(v & 0xe0) >> 5] << (v & 0x1f);
}

// rom: 0x02046130 Pad_AllocSound
extern "C" unsigned char Pad_AllocSound(unsigned char id)
{
    unsigned char i;
    unsigned char c;
    unsigned char* p;
    unsigned char n = data_021348e8;
    if (n == 8)
        return 0;
    for (i = 0; i < n; i++) {
        if (data_02134934[i] == id)
            break;
    }
    if (i != n)
        return i * 4 + 0xc0;
    // new slot: upload the sound's 0x80-byte block, then record its id
    L_020845b0((void*)(0x06405800 + data_021348e8 * 0x80), func_02025d2c(id), 0x80);
    c = data_021348e8;
    p = &data_02134934[c];
    i = c * 4 + 0xc0;
    data_021348e8++;
    *p = id;
    return i;
}
// rom: 0x020461e0 func_020461e0
extern "C" void func_020461e0(void)
{
    unsigned char* p = g_0212c5ac;
    func_02029a50(p, 0x10);
    Pad_BlendHelper();
    *(int*)(p + 0xc) = -1;
    p[4] = 1;
}

// rom: 0x02046214 Pad_BlendHelper
extern "C" void Pad_BlendHelper(void)
{
    if (g_0212c5ac[4] == 0) {
        *(short*)(g_0212c75c + 0x66) = 0;
        return;
    }
    data_02134914 = -1;
    data_02134910 = 0;
}

// rom: 0x0204625c Pad_SetBlend
extern "C" void Pad_SetBlend(unsigned char mode, unsigned char arg)
{
    unsigned char* p = g_0212c5ac;
    unsigned char v;
    p[1] = mode;
    p[3] = arg;
    p[0] = 1;
    p[2] = 0;
    if (mode > 3)
        *(short*)(p + 8) = 0x100 - *(short*)(p + 8);
    else
        *(short*)(p + 8) = 0x100;
    if (p[4] == 0)
        return;
    v = 0;
    if (mode >= 2)
        v = 0x19;
    g_0212c5ac[7] = v;
    data_02134914 = 0;
}

// rom: 0x020462c4 Cls_020f2b14__vptr_user1
extern "C" void Cls_020f2b14__vptr_user1(void)
{
    unsigned char* p = g_0212c5ac;
    if (p[0] != 0)
        ((void (* const*)(unsigned char*))data_020f2b1c)[p[1]](p);
}

// rom: 0x020462f4 Cls_020f2b14_vf00
extern "C" void Cls_020f2b14_vf00(FadeStepState* self)
{
    if (self->paletteMode) {
        self->level -= self->step;
        if (self->level <= 0) {
            self->level = 0;
            self->active = 0;
        }
        Cls_020463f0(self->level);
    } else {
        self->level -= self->step;
        g_mainStartupWork.brightness = self->level >> 4;
        if (self->level <= 0) {
            self->active = 0;
            g_mainStartupWork.brightness = 0;
        }
    }
}

// rom: 0x0204636c Cls_020f2b14_vf01
extern "C" void Cls_020f2b14_vf01(FadeStepState* self)
{
    if (self->paletteMode) {
        self->level -= self->step;
        if (self->level <= 0) {
            self->level = 0;
            self->active = 0;
        }
        Cls_020463f0(0x100 - self->level);
    } else {
        self->level -= self->step;
        g_mainStartupWork.brightness = 0x10 - (self->level >> 4);
        if (self->level <= 0) {
            self->active = 0;
            g_mainStartupWork.brightness = 0x10;
        }
    }
}

// rom: 0x020463f0 Cls_020463f0
extern "C" asm void Cls_020463f0(int)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    ldr r2, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    ldr r1, =REGW(0x21355a0, 0x2135580, 0x2135660)
    ldrb r3, [r2, #7]
    ldr r2, =REGW(0x2135da0, 0x2135d80, 0x2135e60)
    rsb lr, r0, #0x100
    mov r3, r3, lsl #3
    mul ip, r3, r0
    mov r0, #0
_L2046414:
    ldr r3, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    mov r6, #1
    ldr r3, [r3, #0xc]
    tst r3, r6, lsl r0
    beq _L2046494
    ldr r4, =REGW(0x2134910, 0x21348f0, 0x21349d0)
    mov r3, #0x10
    ldr r5, [r4]
    orr r5, r5, r6, lsl r0
    str r5, [r4]
_L204643c:
    ldrh r5, [r1], #2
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
    bne _L204643c
    b _L204649c
_L2046494:
    add r1, r1, #0x20
    add r2, r2, #0x20
_L204649c:
    add r0, r0, #1
    and r0, r0, #0xff
    cmp r0, #0x20
    blo _L2046414
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x020464c0 Key_Feedback_020464c0
extern "C" void Key_Feedback_020464c0(void)
{
    unsigned char r = Rand32();
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d42dd, 0);
    else
        _Z12BlitTileListPhj(data_020d42d7, 0);
    if (r < 0x55)
        _Z12BlitTileListPhj(data_020d42e0, 0);
    else if (r < 0xaa)
        _Z12BlitTileListPhj(data_020d42da, 0);
    else
        _Z12BlitTileListPhj(data_020d42d4, 0);
}

// rom: 0x02046538 Key_Feedback_02046538
extern "C" void Key_Feedback_02046538(unsigned int arg)
{
    switch (Rand32() % 3) {
    case 0:
        _Z12BlitTileListPhj(data_020f3a9e, arg);
        _Z12BlitTileListPhj(data_020f3a94, arg);
        break;
    case 1:
        _Z12BlitTileListPhj(data_020f3a9e, arg);
        _Z12BlitTileListPhj(data_020f3a99, arg);
        break;
    case 2:
        _Z12BlitTileListPhj(data_020f3a94, arg);
        _Z12BlitTileListPhj(data_020f3a99, arg);
        break;
    }
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020f3a8e, arg);
    else
        _Z12BlitTileListPhj(data_020f3a91, arg);
}

// rom: 0x020465ec Key_Feedback_020465ec
extern "C" void Key_Feedback_020465ec(void)
{
    unsigned char r = Rand32();
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d4306, 0);
    else
        _Z12BlitTileListPhj(data_020d430d, 0);
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d42f1, 0);
    else
        _Z12BlitTileListPhj(data_020d42ea, 0);
    if (r < 0x55) {
        _Z12BlitTileListPhj(data_020d42ff, 0);
        _Z12BlitTileListPhj(data_020d4314, 0);
    } else if (r < 0xaa) {
        _Z12BlitTileListPhj(data_020d42ff, 0);
        _Z12BlitTileListPhj(data_020d42f8, 0);
    } else {
        _Z12BlitTileListPhj(data_020d4314, 0);
        _Z12BlitTileListPhj(data_020d42f8, 0);
    }
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d42e7, 0);
    else
        _Z12BlitTileListPhj(data_020d42e4, 0);
}

// rom: 0x020466cc Key_Feedback_020466cc
extern "C" void Key_Feedback_020466cc(unsigned int arg)
{
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d4325, arg);
    else
        _Z12BlitTileListPhj(data_020d431c, arg);
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d4322, arg);
    else
        _Z12BlitTileListPhj(data_020d431f, arg);
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d432f, arg);
    else
        _Z12BlitTileListPhj(data_020d4328, arg);
}

// rom: 0x02046758 Key_Feedback_02046758
extern "C" void Key_Feedback_02046758(void)
{
    unsigned char r = Rand32();
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d433b, 0);
    else
        _Z12BlitTileListPhj(data_020d4341, 0);
    if (r < 0x55)
        _Z12BlitTileListPhj(data_020d4344, 0);
    else if (r < 0xaa)
        _Z12BlitTileListPhj(data_020d4338, 0);
    else
        _Z12BlitTileListPhj(data_020d433e, 0);
}

// rom: 0x020467d0 Key_Feedback_020467d0
extern "C" void Key_Feedback_020467d0(unsigned int arg)
{
    switch (Rand32() % 6) {
    case 0:
        _Z12BlitTileListPhj(data_020d4348, arg);
        _Z12BlitTileListPhj(data_020d4351, arg);
        break;
    case 1:
        _Z12BlitTileListPhj(data_020d4348, arg);
        _Z12BlitTileListPhj(data_020d434e, arg);
        break;
    case 2:
        _Z12BlitTileListPhj(data_020d4348, arg);
        _Z12BlitTileListPhj(data_020d434b, arg);
        break;
    case 3:
        _Z12BlitTileListPhj(data_020d4351, arg);
        _Z12BlitTileListPhj(data_020d434e, arg);
        break;
    case 4:
        _Z12BlitTileListPhj(data_020d4351, arg);
        _Z12BlitTileListPhj(data_020d434b, arg);
        break;
    case 5:
        _Z12BlitTileListPhj(data_020d434e, arg);
        _Z12BlitTileListPhj(data_020d434b, arg);
        break;
    }
}

// rom: 0x020468d4 Key_Feedback_020468d4
extern "C" void Key_Feedback_020468d4(unsigned int arg)
{
    switch (Rand32() % 3) {
    case 0:
        _Z12BlitTileListPhj(data_020f6f52, arg);
        _Z12BlitTileListPhj(data_020f6f5c, arg);
        break;
    case 1:
        _Z12BlitTileListPhj(data_020f6f52, arg);
        _Z12BlitTileListPhj(data_020f6f57, arg);
        break;
    case 2:
        _Z12BlitTileListPhj(data_020f6f5c, arg);
        _Z12BlitTileListPhj(data_020f6f57, arg);
        break;
    }
}

// rom: 0x02046974 Key_Feedback_02046974
extern "C" void Key_Feedback_02046974(void)
{
    unsigned char r;
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d43a3, 0);
    else
        _Z12BlitTileListPhj(data_020d436f, 0);
    r = Rand32();
    if (r < 0x55) {
        _Z12BlitTileListPhj(data_020d437c, 0);
        _Z12BlitTileListPhj(data_020d4389, 0);
        _Z12BlitTileListPhj(data_020d4354, 0);
        _Z12BlitTileListPhj(data_020d435d, 0);
    } else if (r < 0xaa) {
        _Z12BlitTileListPhj(data_020d437c, 0);
        _Z12BlitTileListPhj(data_020d4396, 0);
        _Z12BlitTileListPhj(data_020d4354, 0);
        _Z12BlitTileListPhj(data_020d4366, 0);
    } else {
        _Z12BlitTileListPhj(data_020d4389, 0);
        _Z12BlitTileListPhj(data_020d4396, 0);
        _Z12BlitTileListPhj(data_020d435d, 0);
        _Z12BlitTileListPhj(data_020d4366, 0);
    }
}

// rom: 0x02046a70 Key_Feedback_02046a70
extern "C" void Key_Feedback_02046a70(void)
{
    unsigned char r = Rand32();
    if (r < 0x40) {
        _Z12BlitTileListPhj(data_020d43bd, 0);
        _Z12BlitTileListPhj(data_020d43ca, 0);
        _Z12BlitTileListPhj(data_020d43d7, 0);
    } else if (r < 0x80) {
        _Z12BlitTileListPhj(data_020d43bd, 0);
        _Z12BlitTileListPhj(data_020d43ca, 0);
        _Z12BlitTileListPhj(data_020d43b0, 0);
    } else if (r < 0xc0) {
        _Z12BlitTileListPhj(data_020d43bd, 0);
        _Z12BlitTileListPhj(data_020d43d7, 0);
        _Z12BlitTileListPhj(data_020d43b0, 0);
    } else {
        _Z12BlitTileListPhj(data_020d43ca, 0);
        _Z12BlitTileListPhj(data_020d43d7, 0);
        _Z12BlitTileListPhj(data_020d43b0, 0);
    }
}

// rom: 0x02046b48 Key_Feedback_02046b48
extern "C" void Key_Feedback_02046b48(unsigned int arg)
{
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d4408, arg);
    else
        _Z12BlitTileListPhj(data_020d4405, arg);
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d43f0, arg);
    else
        _Z12BlitTileListPhj(data_020d43ed, arg);
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d43e4, arg);
    else
        _Z12BlitTileListPhj(data_020d4414, arg);
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d43ea, arg);
    else
        _Z12BlitTileListPhj(data_020d4402, arg);
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d43f6, arg);
    else
        _Z12BlitTileListPhj(data_020d43f3, arg);
    switch (Rand32() % 3) {
    case 0:
        _Z12BlitTileListPhj(data_020d4411, arg);
        break;
    case 1:
        _Z12BlitTileListPhj(data_020d440e, arg);
        break;
    case 2:
        _Z12BlitTileListPhj(data_020d43e7, arg);
        break;
    }
    switch (Rand32() & 3) {
    case 0:
        _Z12BlitTileListPhj(data_020d43ff, arg);
        break;
    case 1:
        _Z12BlitTileListPhj(data_020d440b, arg);
        break;
    case 2:
        _Z12BlitTileListPhj(data_020d43fc, arg);
        break;
    case 3:
        _Z12BlitTileListPhj(data_020d43f9, arg);
        break;
    }
}

// rom: 0x02046cec Key_Feedback_02046cec
extern "C" void Key_Feedback_02046cec(unsigned int arg)
{
    switch (Rand32() & 3) {
    case 0:
        _Z12BlitTileListPhj(data_020d4421, arg);
        break;
    case 1:
        _Z12BlitTileListPhj(data_020d4435, arg);
        break;
    case 2:
        _Z12BlitTileListPhj(data_020d442a, arg);
        break;
    case 3:
        _Z12BlitTileListPhj(data_020d4418, arg);
        break;
    }
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020f9349, arg);
    else
        _Z12BlitTileListPhj(data_020f9364, arg);
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020f935b, arg);
    else
        _Z12BlitTileListPhj(data_020f9352, arg);
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020f9340, arg);
    else
        _Z12BlitTileListPhj(data_020f932e, arg);
}

// rom: 0x02046dd0 Key_Feedback_02046dd0
extern "C" void Key_Feedback_02046dd0(unsigned int arg)
{
    switch (Rand32() & 7) {
    case 0:
        _Z12BlitTileListPhj(data_020f9c7c, arg);
        _Z12BlitTileListPhj(data_020f9c85, arg);
        _Z12BlitTileListPhj(data_020f9c82, arg);
        break;
    case 1:
        _Z12BlitTileListPhj(data_020f9c7c, arg);
        _Z12BlitTileListPhj(data_020f9c85, arg);
        _Z12BlitTileListPhj(data_020f9c88, arg);
        break;
    case 2:
        _Z12BlitTileListPhj(data_020f9c7c, arg);
        _Z12BlitTileListPhj(data_020f9c85, arg);
        _Z12BlitTileListPhj(data_020f9c7f, arg);
        break;
    case 3:
        _Z12BlitTileListPhj(data_020f9c7c, arg);
        _Z12BlitTileListPhj(data_020f9c82, arg);
        _Z12BlitTileListPhj(data_020f9c88, arg);
        break;
    case 4:
        _Z12BlitTileListPhj(data_020f9c7c, arg);
        _Z12BlitTileListPhj(data_020f9c82, arg);
        _Z12BlitTileListPhj(data_020f9c7f, arg);
        break;
    case 5:
        _Z12BlitTileListPhj(data_020f9c7c, arg);
        _Z12BlitTileListPhj(data_020f9c88, arg);
        _Z12BlitTileListPhj(data_020f9c7f, arg);
        break;
    case 6:
        _Z12BlitTileListPhj(data_020f9c85, arg);
        _Z12BlitTileListPhj(data_020f9c82, arg);
        _Z12BlitTileListPhj(data_020f9c7f, arg);
        break;
    case 7:
        _Z12BlitTileListPhj(data_020f9c85, arg);
        _Z12BlitTileListPhj(data_020f9c88, arg);
        _Z12BlitTileListPhj(data_020f9c7f, arg);
        break;
    case 8:
        _Z12BlitTileListPhj(data_020f9c82, arg);
        _Z12BlitTileListPhj(data_020f9c88, arg);
        _Z12BlitTileListPhj(data_020f9c7f, arg);
        break;
    }
}

// rom: 0x02046f8c Key_Feedback_02046f8c
extern "C" void Key_Feedback_02046f8c(unsigned int arg)
{
    unsigned char r = Rand32();
    if (r < 0x55) {
        _Z12BlitTileListPhj(data_020d444e, arg);
        _Z12BlitTileListPhj(data_020d4440, arg);
    } else if (r < 0xaa) {
        _Z12BlitTileListPhj(data_020d444e, arg);
        _Z12BlitTileListPhj(data_020d4447, arg);
    } else {
        _Z12BlitTileListPhj(data_020d4440, arg);
        _Z12BlitTileListPhj(data_020d4447, arg);
    }
}

// rom: 0x0204700c Key_Feedback_0204700c
extern "C" void Key_Feedback_0204700c(unsigned int arg)
{
    switch (Rand32() & 3) {
    case 0:
        _Z12BlitTileListPhj(data_020fb69e, arg);
        _Z12BlitTileListPhj(data_020fb6a3, arg);
        _Z12BlitTileListPhj(data_020fb699, arg);
        break;
    case 1:
        _Z12BlitTileListPhj(data_020fb69e, arg);
        _Z12BlitTileListPhj(data_020fb6a3, arg);
        _Z12BlitTileListPhj(data_020fb694, arg);
        break;
    case 2:
        _Z12BlitTileListPhj(data_020fb69e, arg);
        _Z12BlitTileListPhj(data_020fb699, arg);
        _Z12BlitTileListPhj(data_020fb694, arg);
        break;
    case 3:
        _Z12BlitTileListPhj(data_020fb6a3, arg);
        _Z12BlitTileListPhj(data_020fb699, arg);
        _Z12BlitTileListPhj(data_020fb694, arg);
        break;
    }
}

// rom: 0x020470e8 func_020470e8
extern "C" void func_020470e8(const unsigned short* xy, int a, int b)
{
    func_02021a94(a, xy[0], 0x4000);
    func_02021a94(b, xy[1], 0x4000);
}

// rom: 0x0204711c Key_Feedback_0204711c
extern "C" void Key_Feedback_0204711c(void)
{
    if (Rand32() & 1)
        func_020470e8(data_020fc0fe, 0x447, 0x43e);
    else
        func_020470e8(data_020fc102, 0x447, 0x43e);
    switch (Rand32() % 3) {
    case 0:
        func_020470e8(data_020fc106, 0x447, 0x43e);
        break;
    case 1:
        func_020470e8(data_020fc10a, 0x447, 0x43e);
        break;
    case 2:
        func_020470e8(data_020fc10e, 0x447, 0x43e);
        break;
    }
    if (Rand32() & 1)
        func_020470e8(data_020fc112, 0x460, 0x455);
    else
        func_020470e8(data_020fc116, 0x447, 0x43e);
}

// rom: 0x020471f8 Key_Feedback_020471f8
extern "C" void Key_Feedback_020471f8(unsigned int arg)
{
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d445d, arg);
    else
        _Z12BlitTileListPhj(data_020d4458, arg);
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020d4462, arg);
    else
        _Z12BlitTileListPhj(data_020d4467, arg);
}

// rom: 0x0204725c Key_Feedback_0204725c
extern "C" void Key_Feedback_0204725c(unsigned char layer)
{
    if (Rand32() & 1)
        Pad_ScanList(data_020fe32a, 0, 0, layer);
    else
        Pad_ScanList(data_020fe334, 0, 0, layer);
    if (Rand32() & 1)
        Pad_ScanList(data_020fe2f8, 0, 0, layer);
    else
        Pad_ScanList(data_020fe302, 0, 0, layer);
    if (Rand32() & 1)
        Pad_ScanList(data_020fe320, 0, 0, layer);
    else
        Pad_ScanList(data_020fe33e, 0, 0, layer);
    if (Rand32() & 1)
        Pad_ScanList(data_020fe316, 0, 0, layer);
    else
        Pad_ScanList(data_020fe30c, 0, 0, layer);
}

// rom: 0x02047334 Key_Feedback_02047334
extern "C" void Key_Feedback_02047334(unsigned int arg)
{
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020ff23a, arg);
    else
        _Z12BlitTileListPhj(data_020ff243, arg);
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020ff240, arg);
    else
        _Z12BlitTileListPhj(data_020ff23d, arg);
}

// rom: 0x02047398 Key_Feedback_02047398
extern "C" void Key_Feedback_02047398(unsigned int arg)
{
    switch (Rand32() % 3) {
    case 0:
        _Z12BlitTileListPhj(data_020ff7c9, arg);
        break;
    case 1:
        _Z12BlitTileListPhj(data_020ff7cc, arg);
        break;
    case 2:
        _Z12BlitTileListPhj(data_020ff7c6, arg);
        break;
    }
}

// rom: 0x02047414 func_02047414
extern "C" void func_02047414(unsigned int arg)
{
    if (Rand32() & 1)
        _Z12BlitTileListPhj(data_020ffb76, arg);
    else
        _Z12BlitTileListPhj(data_020d446c, arg);
}

// rom: 0x02047450 MainMode01
extern "C" void MainMode01(void)
{ }

// rom: 0x02047454 MainMode02
extern "C" void MainMode02(void) { data_02103678[g_mode500[0]](); }

// rom: 0x02047478 func_02047478
extern "C" void func_02047478(void)
{
    g_mode500[0]++;
}

struct EnB8b { unsigned char lo : 2; unsigned char kind : 2; unsigned char hi : 4; };
extern "C" unsigned char g_mainCurrentPlayer;   // 0x0212C504
extern "C" unsigned char* g_0212c53c;           // 0x0212C53C  current player's En_table record
// The +0x12 byte is written through a char view of the u16 timer block; that keeps the store
// ahead of the g_mainCurrentPlayer / g_mode500 loads below (a u8[] view lets mwcc hoist them).
// rom: 0x02047490 Mode2_Stage0Arm
extern "C" void Mode2_Stage0Arm(void)
{
    int i;
    if (g_0212c5ac[0] != 0)
        return;
    func_0202a60c();
    i = 0;
    *(volatile unsigned short*)0x05000000 = i;
    g_021355a0[0] = i;
    Mode2_StageSetup();
    for (; i < 4; i++) {
        unsigned char* e = En_table + i * 0x94;
        ((EnB8b*)(e + 0x8b))->kind = (unsigned char)SubModeValueTable[i].kind;
    }
    MM06_BlitVram();
    ((unsigned char*)g_entTick)[0x12] = 0;
    g_0212c53c = En_table + g_mainCurrentPlayer * 0x94;
    g_mode500[0]++;
}
// rom: 0x02047564 Mode2_StageRecordLoad
extern "C" asm void Mode2_StageRecordLoad(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    ldr r0, =g_0212c7c8
    mov r2, #0
    strb r2, [r0, #0x5f]
    strb r2, [r0, #0x5e]
    strb r2, [r0, #0x5d]
    strb r2, [r0, #0x5c]
    strh r2, [r0, #0x82]
    mov r1, #1
    strh r2, [r0, #0x80]
    strb r1, [r0, #0x6e]
    ldrb r3, [r0, #0x6d]
    rsb r1, r1, #0x10000
    and r3, r3, #1
    strb r3, [r0, #0x6d]
    str r2, [r0, #0x1c]
    strb r2, [r0, #0x52]
    strh r1, [r0, #0x26]
    ldrb r1, [r0, #0x8c]
    cmp r1, #0
    beq _L2047674
    ldr r1, =REGW(0x212c5ec, 0x212c5cc, 0x212c6ac)
    ldr r8, =En_table
    mov r3, #0x94
_L20475c4:
    mla sb, r2, r3, r8
    add r10, r1, r2
    ldrb lr, [r10, #0x24]
    ldrb r7, [sb, #0x3e]
    add ip, r1, r2, lsl #2
    and r6, lr, #3
    mov r4, lr, asr #2
    and r5, r4, #3
    mov r4, lr, asr #4
    bic r7, r7, #3
    and r6, r6, #3
    orr r6, r7, r6
    and lr, r6, #0xff
    and r4, r4, #3
    ldr ip, [ip, #4]
    add r6, r0, r2, lsl #2
    str ip, [r6, #0xc]
    bic ip, lr, #0xc
    mov r5, r5, lsl #0x1e
    orr r5, ip, r5, lsr #28
    add r7, r0, r2
    ldrb r6, [r10, #0x14]
    and r5, r5, #0xff
    add r2, r2, #1
    strb r6, [r7, #0x68]
    ldrb lr, [r10, #0x18]
    ldrb ip, [r10, #0x1c]
    ldrb r6, [r10, #0x20]
    strb lr, [r7, #0x58]
    strb ip, [r7, #0x60]
    bic r5, r5, #0x30
    mov r4, r4, lsl #0x1e
    orr r4, r5, r4, lsr #26
    strb r6, [r7, #0x64]
    strb r4, [sb, #0x3e]
    cmp r2, #4
    blt _L20475c4
    ldr r1, =REGW(0x212c5ec, 0x212c5cc, 0x212c6ac)
    ldr r0, =g_0212c7c8
    ldr r2, [r1]
    str r2, [r0, #8]
    ldrb r1, [r1, #0x28]
    strb r1, [r0, #0x50]
    b _L2047708
_L2047674:
    ldr sb, =REGW(0x212c5ec, 0x212c5cc, 0x212c6ac)
    ldr r4, =En_table
    mov r1, #0x94
_L2047680:
    mla r3, r2, r1, r4
    add r7, r0, r2
    ldrb ip, [r3, #0x3e]
    add r3, r0, r2, lsl #2
    ldr r10, [r3, #0xc]
    add r8, sb, r2, lsl #2
    add r6, sb, r2
    mov r3, ip, lsl #0x1c
    mov r3, r3, lsr #0x1e
    mov lr, ip, lsl #0x1a
    add r2, r2, #1
    ldrb r5, [r7, #0x68]
    str r10, [r8, #4]
    ldrb r10, [r7, #0x58]
    strb r5, [r6, #0x14]
    ldrb r8, [r7, #0x60]
    strb r10, [r6, #0x18]
    ldrb r5, [r7, #0x64]
    strb r8, [r6, #0x1c]
    mov r7, ip, lsl #0x1e
    mov r3, r3, lsl #2
    mov r8, lr, lsr #0x1e
    orr r3, r3, r7, lsr #30
    strb r5, [r6, #0x20]
    orr r3, r3, r8, lsl #4
    strb r3, [r6, #0x24]
    cmp r2, #4
    blt _L2047680
    ldr r1, =g_0212c7c8
    ldr r0, =REGW(0x212c5ec, 0x212c5cc, 0x212c6ac)
    ldr r2, [r1, #8]
    str r2, [r0]
    ldrb r1, [r1, #0x50]
    strb r1, [r0, #0x28]
_L2047708:
    ldr r2, =REGW(0x212c540, 0x212c520, 0x212c600)
    mov r4, #0
    ldr r0, =REGW(0x212c54c, 0x212c52c, 0x212c60c)
    ldr r1, =REGW(0x212c558, 0x212c538, 0x212c618)
    strh r4, [r2]
    str r4, [r1]
    str r4, [r0]
    bl func_0202a60c
    bl _Z10ClearCachev
    bl func_0202a5f4
    bl func_02053924
    bl Heap_Commit
    bl func_0204a0b4
    ldr r1, =g_tiles
    mov r0, r4
    mov r2, #0x1000
    bl func_02015b10
    bl func_0207c334
    bl _Z14ClearLiveTilesv
    bl MM06_ResetAll
    ldr r1, =g_mode500
    mov r0, #6
    ldrb r2, [r1]
    add r2, r2, #1
    strb r2, [r1]
    bl func_020827a8
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x02047794 Mode2_Phase2
extern "C" void Mode2_Phase2(void)
{
    unsigned char* s = &data_0212c4dc;
    switch (*s) {
    case 0:
        Msg_ClearBank(4);
        (*s)++;
        break;
    case 1:
        if (func_020280d0() == 1) {
            data_0212c554 = data_0212c550;
            g_mode500[0]++;
            *s = 0;
        }
        break;
    }
}

// rom: 0x02047814 Mode2_SubTableDispatch
extern "C" void Mode2_SubTableDispatch(void)
{
    data_02103668[data_0212c4dc]();
}

// rom: 0x02047838 Mode2_Screen2Init
extern "C" unsigned char data_0212caf0[];
extern "C" unsigned char data_0216efa8;
extern "C" void Mode2_Screen2Init(void)
{
    func_0204bb9c();
    func_02021a10();
    func_0204bbb8();
    func_020247b8();
    Pool_Reset();
    func_02080e58();
    Msg_ClearCounters();
    func_02029a50(data_0212caf0, 0x1c0);
    MM06_ResetAll();
    for (unsigned char i = 0; i < 4; i++)
        En_table[i * 0x94 + 0x1c] = g_0212c7c8[0x58 + i];
    g_0212c7c8[0x8e] = 0;
    func_02029b38(2);
    func_02029fe8(0x10);
    *(volatile unsigned short*)0x05000000 = 0;
    g_021355a0[0] = 0;
    data_0212c4dc++;
    data_0216efa8 = 0;
    g_entTick[1] = 10;
    func_02029d0c(0, 0);
    func_02029d0c(0xe, 0xffff);
    *(unsigned short*)g_0212c75c = 0;
    *(volatile unsigned int*)0x04000000 = ((unsigned int (*)(int, unsigned int))func_0202a754)(0, *(volatile unsigned int*)0x04000000);
    WmManager_instance();
    Actor_Actor();
}

// rom: 0x0204794c Mode2_Phase3
extern "C" void Mode2_Phase3(void)
{
    unsigned char* s = &data_0216efa8;
    switch (*s) {
    case 0:
        Msg_ClearBank(4);
        (*s)++;
        break;
    case 1:
        if (func_020280d0() == 1)
            (*s)++;
        break;
    case 2:
        data_0212c4dc += 2;
        *s = 0;
        data_021349c0[3] = 0;
        break;
    }
}

// rom: 0x020479d4 func_020479d4
extern "C" void func_020479d4(void)
{ }

// rom: 0x020479d8 Mode2_StageClear
extern "C" asm void Mode2_StageClear(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    mov r4, #0x4000000
    mov r5, #0
    ldr r1, [r4]
    mov r0, r5
    bl func_0202a754
    ldr r1, =REGW(0x212c554, 0x212c534, 0x212c614)
    str r0, [r4]
    ldr r2, =REGW(0x212c75c, 0x212c73c, 0x212c81c)
    ldr r1, [r1]
    ldr r0, =REGW(0x212c550, 0x212c530, 0x212c610)
    strh r5, [r2]
    str r1, [r0]
    bl _Z14MapScreen_Initv
    ldr r0, =g_0212c7c8
    ldrb r0, [r0, #1]
    cmp r0, #5
    bne _L2047a24
    bl func_020499c8
_L2047a24:
    bl Layout_EmitFrames
    bl _Z13SelectPalettev
    bl Msg_Init
    bl func_02024880
    bl _Z9LoadStagev
    ldr r0, =REGW(0x212c514, 0x212c4f4, 0x212c5d4)
    mov r4, #0
    ldr r1, =REGW(0x212c510, 0x212c4f0, 0x212c5d0)
    strh r4, [r0]
    strh r4, [r1]
    ldr r0, =REGW(0x212c584, 0x212c564, 0x212c644)
    ldr r1, =g_entTick
    strh r4, [r0, #6]
    strh r4, [r0, #4]
    strh r4, [r0, #2]
    strh r4, [r0]
    ldr r0, =REGW(0x212c58c, 0x212c56c, 0x212c64c)
    mov r2, #0x1e
    strh r4, [r0, #6]
    strh r4, [r0, #4]
    strh r4, [r0, #2]
    strh r2, [r1, #2]
    strh r4, [r0]
    ldr r0, =REGW(0x212c4f8, 0x212c4d8, 0x212c5b8)
    ldr r1, =REGW(0x212c4b8, 0x212c498, 0x212c578)
    mov r2, #1
    strb r2, [r1]
    ldr r1, =REGW(0x212c520, 0x212c500, 0x212c5e0)
    strb r4, [r0]
    strh r2, [r1]
    mov r0, r4
    mov r1, r4
    bl func_02029d0c
    ldr r2, =REGW(0x212c75c, 0x212c73c, 0x212c81c)
    ldr r1, =g_mode500
    ldrh ip, [r2]
    ldr r0, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    ldrb r3, [r1]
    strh ip, [r2, #4]
    strh r4, [r2]
    strb r4, [r0]
    add r2, r3, #1
    ldr r0, =g_0212c7c8
    strb r2, [r1]
    strb r4, [r0, #0x8c]
    ldmia sp!, {r3, r4, r5, pc}
}

// rom: 0x02047b14 Mode2_StageLoad
extern "C" unsigned char data_0212c4b8;
extern "C" unsigned short data_0212c520;
extern "C" unsigned char data_0212c9ec[];
extern "C" void Mode2_StageLoad(void)
{
    unsigned char* s = &data_0212c4dc;
    switch (*s) {
    case 0:
        Msg_ClearBank(4);
        (*s)++;
        break;
    case 1:
        if (func_020280d0() == 1) {
            g_mode500[0]++;
            *s = 0;
            data_0212c4b8 = 0;
            data_0212c520 = 0;
            g_entTick[0] = 0;
            g_entTick[2] = 0;
            g_frameCounter = 0;
            g_entTick[1] = 0x78;
            data_0212c550 = data_0212c554;
            Msg_ClearBank(5);
            if (g_0212c7c8[5] == 0)
                func_0204370c();
            *(unsigned short*)g_0212c75c = *(unsigned short*)(g_0212c75c + 4) | 0x1740;
            func_0202b5d4(0x1f, 0);
            func_0202b828(0x80, 0x60, 1, 0);
            Pad_BlendHelper();
            F_02076858(0x10, 0, 0);
            if (g_0212c7c8[0x6d] & 1) {
                g_0212c7c8[0x6d] |= 2;
                Func_02076898(0x2e, 0, 0xf0);
            } else {
                Func_02076898(0x2e, 0, 0);
            }
            func_02029a50(data_0212c9ec, 0x34);
            a5_sound(0x80010000);
            a5_sound(0x58);
        }
        break;
    }
    func_02080ed4();
}

// rom: 0x02047c9c Mode2_TileScrollAdvance
extern "C" asm void Mode2_TileScrollAdvance(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    bl func_02028fe8
    cmp r0, #0
    ldmeqfd sp!, {r4, r5, r6, r7, r8, pc}
    mov r0, #0
    ldr r3, =REGW(0x212c58c, 0x212c56c, 0x212c64c)
    ldr r1, =REGW(0x212c584, 0x212c564, 0x212c644)
    mov r4, r0
_L2047cbc:
    mov r5, r0, lsl #1
    strh r4, [r3, r5]
    ldrh r2, [r3, r5]
    add r0, r0, #1
    and r0, r0, #0xff
    strh r2, [r1, r5]
    cmp r0, #4
    blo _L2047cbc
    ldr r1, =REGW(0x212c504, 0x212c4e4, 0x212c5c4)
    ldr r0, =REGW(0x212c538, 0x212c518, 0x212c5f8)
    ldr r6, =g_entTick
    ldr r2, [r0]
    ldr r0, =REGW(0x212c554, 0x212c534, 0x212c614)
    ldrh r5, [r6, #4]
    mov ip, r2, lsl #0x1c
    ldr r3, =REGW(0x212c510, 0x212c4f0, 0x212c5d0)
    ldr r2, =REGW(0x212c514, 0x212c4f4, 0x212c5d4)
    ldrb r8, [r1]
    ldr r7, =REGW(0x2134cb0, 0x2134c90, 0x2134d70)
    ldr r1, [r0]
    ldr r0, =REGW(0x212c550, 0x212c530, 0x212c610)
    mov lr, ip, lsr #0x1b
    add ip, r7, r8, lsl #5
    strh r4, [r3]
    strh r4, [r2]
    strh r4, [lr, ip]
    str r1, [r0]
    cmp r5, #0x118
    bhs _L2047d78
    ldrh r1, [r6]
    mov r0, r5, lsl #0x10
    mov r2, r0, asr #0x10
    add r0, r1, r1, lsl #2
    and r3, r0, #0xff
    mov r0, #0x80
    mov r1, #0x60
    bl func_0202b828
    ldrh r0, [r6, #4]
    cmp r0, #0x8c
    addlo r0, r0, #3
    addhs r0, r0, #4
    strh r0, [r6, #4]
    ldr r0, =g_entTick
    ldrh r1, [r0]
    add r1, r1, #1
    strh r1, [r0]
    b _L2047dc8
_L2047d78:
    ldr r5, =g_0212c7c8
    strb r4, [r5, #0x51]
    bl Mode2_PickPalette
    bl func_0202b598
    ldr r2, =g_mode500
    ldrb r3, [r5, #5]
    ldrb ip, [r2]
    ldr r0, =REGW(0x212c9a8, 0x212c988, 0x212ca68)
    ldr r1, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    add lr, ip, #1
    and ip, r3, #0x7f
    strb r4, [r0, #0x44]
    and r3, r4, #0xff
    strb lr, [r2]
    strb r4, [r1]
    strh r4, [r6]
    strb ip, [r5, #5]
    strb r3, [r0, #0x10]
    bl Heap_Commit
    bl func_0204a0b4
_L2047dc8:
    ldr r0, =REGW(0x212c564, 0x212c544, 0x212c624)
    ldr r0, [r0]
    blx r0
    bl func_02056f0c
    bl Ring_Update
    dcd REGW(0xfa00ecae, 0xfa00eca6, 0xfa00ec95) // blx func_0208309c
    bl Msg_Update
    bl MM06_EntityTick
    dcd REGW(0xfa00ecbf, 0xfa00ecb7, 0xfa00eca6) // blx func_020830ec
    bl func_02080ed4
    bl func_0202903c
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// rom: 0x02047e34 Mode2_ActorUpdate
extern "C" asm void Mode2_ActorUpdate(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, lr}
    ldr r7, =g_entTick
    ldr sb, =REGW(0x212c584, 0x212c564, 0x212c644)
    ldr r8, =En_table
    bl func_02028fe8
    cmp r0, #0
    beq _L2048200
    bl func_02029650
    ldrb r0, [r7, #0x11]
    cmp r0, #0
    bne _L2047e70
    mov r0, #8
    bl func_020296e8
    cmp r0, #0
    beq _L2047e80
_L2047e70:
    bl func_02053980
    bl Msg_Update
    bl func_0202903c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L2047e80:
    ldrh r0, [sb]
    tst r0, #0x1000
    beq _L2047ea8
    mov r0, #0
    bl MM06_SlotInit
    ldrb r0, [r8, #0x8b]
    mov r0, r0, lsl #0x19
    movs r0, r0, lsr #0x1d
    moveq r0, #0x2d
    streqb r0, [r8, #0x30]
_L2047ea8:
    ldrh r0, [sb, #2]
    tst r0, #0x1000
    beq _L2047ed0
    mov r0, #1
    bl MM06_SlotInit
    ldrb r0, [r8, #0x11f]
    mov r0, r0, lsl #0x19
    movs r0, r0, lsr #0x1d
    moveq r0, #0x2d
    streqb r0, [r8, #0xc4]
_L2047ed0:
    ldrh r0, [sb, #4]
    tst r0, #0x1000
    beq _L2047ef8
    mov r0, #2
    bl MM06_SlotInit
    ldrb r0, [r8, #0x1b3]
    mov r0, r0, lsl #0x19
    movs r0, r0, lsr #0x1d
    moveq r0, #0x2d
    streqb r0, [r8, #0x158]
_L2047ef8:
    ldrh r0, [sb, #6]
    tst r0, #0x1000
    beq _L2047f20
    mov r0, #3
    bl MM06_SlotInit
    ldrb r0, [r8, #0x247]
    mov r0, r0, lsl #0x19
    movs r0, r0, lsr #0x1d
    moveq r0, #0x2d
    streqb r0, [r8, #0x1ec]
_L2047f20:
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    ldreqb r0, [r7, #0x14]
    cmpeq r0, #0
    ldreqb r0, [r7, #0x13]
    cmpeq r0, #0
    bne _L2048090
    ldrb r0, [r8, #0x8b]
    bic r0, r0, #0x80
    strb r0, [r8, #0x8b]
    ldrb r0, [r8, #0x11f]
    bic r0, r0, #0x80
    strb r0, [r8, #0x11f]
    bl WmManager_instance
    ldrb r4, [r0]
    mov r0, #0x94
    ldr r6, =REGW(0x212c648, 0x212c628, 0x212c708)
    smulbb r5, r4, r0
    ldr r10, =En_fxTable
    ldr r0, [r6]
    ldr r1, [r10, r5]
    cmp r0, r1
    bne _L2048014
    ldrsh r1, [r1, #0x32]
    ldrsh r0, [r6, #0x20]
    sub r0, r1, r0
    sub r0, r0, #0x80
    bl func_02029a44
    ldr r1, [r10, r5]
    mov r0, r0, lsl #0x10
    ldrsh r2, [r1, #0x36]
    mov r0, r0, asr #0x10
    ldrsh r1, [r6, #0x22]
    mov r0, r0, lsl #0x11
    mov r6, r0, asr #0x10
    sub r0, r2, r1
    sub r0, r0, #0x60
    bl func_02029a44
    mov r0, r0, lsl #0x10
    mov r0, r0, asr #0x10
    mov r0, r0, lsl #0x11
    mov r0, r0, asr #0x10
    cmp r6, #0x120
    cmplt r0, #0xe0
    blt _L2048014
    mov r2, r4, lsl #1
    ldrh r1, [sb, r2]
    mov r0, r4
    orr r1, r1, #0x1000
    strh r1, [sb, r2]
    bl MM06_SlotInit
    add r2, r8, r5
    ldrb r1, [r2, #0x8b]
    mov r0, r1, lsl #0x19
    mov r0, r0, lsr #0x1d
    orr r0, r0, #1
    bic r1, r1, #0x70
    mov r0, r0, lsl #0x1d
    orr r0, r1, r0, lsr #25
    strb r0, [r2, #0x8b]
_L2048014:
    bl WmManager_instance
    ldrb r0, [r0, #1]
    cmp r0, #0
    beq _L204806c
    bl WmManager_instance
    ldrb r1, [r0]
    mov r0, #0x94
    eor r1, r1, #1
    and r2, r1, #0xff
    mov r3, r2, lsl #1
    ldrh r1, [sb, r3]
    smulbb r2, r2, r0
    ldr r0, =En_fxTable
    orr r1, r1, #0x1000
    strh r1, [sb, r3]
    ldr r0, [r0, r2]
    mov r1, #0xfe
    strb r1, [r0, #0x3d]
    add r1, r8, r2
    ldrb r0, [r1, #0x8b]
    orr r0, r0, #0x80
    strb r0, [r1, #0x8b]
_L204806c:
    ldrb r0, [r8, #0x8b]
    mov r0, r0, lsl #0x19
    movs r0, r0, lsr #0x1d
    beq _L2048090
    ldrh r1, [sb]
    tst r1, #0x1000
    ldrne r0, =0x170c
    andne r0, r1, r0
    strneh r0, [sb]
_L2048090:
    ldr r0, =g_0212c618
    ldrb r0, [r0, #0xc]
    cmp r0, #0xff
    beq _L20480cc
    ldrb r0, [r7, #0x14]
    cmp r0, #0
    ldreqb r0, [r7, #0x11]
    cmpeq r0, #0
    bne _L20480cc
    ldr r1, =g_0212c7c8
    ldr r0, =0x57e04
    ldr r2, [r1, #0x1c]
    cmp r2, r0
    addlo r0, r2, #1
    strlo r0, [r1, #0x1c]
_L20480cc:
    ldrh r0, [r7]
    tst r0, #0xff
    bne _L20480dc
    bl func_0207c26c
_L20480dc:
    ldr r5, =g_0212c7c8
    mov r4, #0
    strb r4, [r5, #0x6f]
    ldrh r0, [r7]
    add r0, r0, #1
    strh r0, [r7]
    bl func_02043728
    ldr r0, =REGW(0x212c564, 0x212c544, 0x212c624)
    ldr r0, [r0]
    blx r0
    bl func_02021fb0
    bl func_02056f0c
    bl Ring_Update
    bl _Z15UpdateLiveTilesv
    dcd REGW(0xfa00ebe0, 0xfa00ebd8, 0xfa00ebc7) // blx func_0208309c
    bl Msg_Update
    dcd REGW(0xfa00efa5, 0xfa00ef9d, 0xfa00ef8c) // blx func_02083fb8
    bl MM06_EntityTick
    bl Ctx_SweepActors
    dcd REGW(0xfa00ebef, 0xfa00ebe7, 0xfa00ebd6) // blx func_020830ec
    bl func_02080ed4
    ldrb r0, [r7, #0x12]
    cmp r0, #0
    beq _L204818c
    bl func_0202809c
    ldr r0, =0x80040000
    bl a5_sound
    bl func_02076f40
    ldrb r3, [r5, #1]
    ldr r2, =g_mode500
    ldr r1, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    ldrb r0, [r2]
    mov r5, #0xb4
    mov r6, #1
    add r8, r0, #2
    ldr r0, =REGW(0x212c4b8, 0x212c498, 0x212c578)
    strb r8, [r2]
    strb r4, [r1]
    strb r6, [r0]
    strh r5, [r7, #2]
    cmp r3, #5
    ldmnefd sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
    bl func_02049a00
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L204818c:
    bl Mode2_AllReady
    cmp r0, #0
    beq _L20481e4
    bl func_0202809c
    bl MM06_SetAnim
    bl func_02053958
    ldr r0, =0x80040000
    bl a5_sound
    bl func_02076f40
    ldr r0, =g_0212c618
    mov r2, #2
    strb r2, [r0]
    ldr r1, =g_mode500
    strb r2, [r5, #0x6e]
    ldrb r3, [r1]
    ldr r0, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    ldr r2, =REGW(0x212c520, 0x212c500, 0x212c5e0)
    add r3, r3, #1
    mov r5, #1
    strh r5, [r2]
    strb r3, [r1]
    strb r4, [r0]
_L20481e4:
    dcd REGW(0xfa00f0dc, 0xfa00f0d4, 0xfa00f0c3) // blx Rand32
    ldr r1, =REGW(0x212c550, 0x212c530, 0x212c610)
    ldr r0, =REGW(0x212c554, 0x212c534, 0x212c614)
    ldr r1, [r1]
    str r1, [r0]
    bl func_0202903c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
_L2048200:
    ldr r0, =REGW(0x212c58c, 0x212c56c, 0x212c64c)
    mov r1, #0
    strh r1, [r0, #6]
    strh r1, [r0, #4]
    strh r1, [r0, #2]
    strh r1, [r0]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, pc}
}

// rom: 0x02048264 Mode2_AllReady
extern "C" int Mode2_AllReady(void)
{
    unsigned char i;
    unsigned char n = g_0212c7c8[0];
    for (i = 0; i < n; i++) {
        unsigned char* e = En_table + i * 0x94;
        if ((*(unsigned short*)(e + 0x36) & 1) || (*(unsigned char**)(e + 0x28))[0x45] == 0)
            return 0;
    }
    return g_0212c7c8[0x6f] == (func_020280e0() & 0xf) ? 1 : 0;
}

// rom: 0x020482e4 Mode2_UpdateTimer
extern "C" void Mode2_UpdateTimer(void)
{
    unsigned int t = *(unsigned int*)(g_0212c7c8 + 0x1c) / 60;
    unsigned int n = g_0212c7c8[0];
    unsigned int* out;
    GetGlobalContext();
    if (!_Z11Game_IsBusyv())
        n = 1;
    func_02049f38(0x3ea);
    out = (unsigned int*)REGW(0x217d36c, 0x217d34c, 0x217d42c);
    out[2] = (unsigned short)(t / 60);
    out[3] = (unsigned short)(t % 60);
    out[4] = Mode2_TimerDigits();
    out[5] = (unsigned short)n;
}

// rom: 0x02048378 Mode2_TimerDigits
extern "C" unsigned short Mode2_TimerDigits(void)
{
    unsigned char i;
    unsigned int t = *(unsigned int*)(g_0212c7c8 + 0x1c) / 60;
    const unsigned short* const* tbl = data_021037d8;
    const unsigned short* thr = data_021037c8;
    if (g_0212c7c8[7] == 6) {
        tbl = data_021037ec;
        thr = data_02103758;
    }
    for (i = 0; i < 7; i++) {
        if (t < thr[i])
            break;
    }
    return tbl[g_0212c7c8[0]][i];
}

