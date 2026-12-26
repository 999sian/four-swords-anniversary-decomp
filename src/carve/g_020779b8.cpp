
#include "../region.h"
#include "w3_b2020_d.h"
#include "g_020779b8_state.h"
#include "g_02045b74_keys.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern "C" void func_02029650(...);

extern "C" void func_0209e788(...);

extern "C" void MM06_SlotInit(...);

extern "C" void _Z20Deck_Reseed_0207758ch(...);

extern "C" void _Z23Spawn_FromDeck_02077684j(...);

extern "C" u8* _Z18List_Find_0207752cjj(...);

extern "C" void Msg_Collect(...);

extern "C" void MM06_EntityTick(...);

extern "C" void _ZN12Cls_0211c6e05setupEi(...);

extern "C" void _Z16Screen9_SpinBackv(...);

extern "C" void a5_sound(...);

extern "C" int _Z16Screen9_IsActivev(...);

extern "C" void func_0203ab30(...);

extern "C" void func_0205d9c8(...);

extern "C" void func_02021a10(...);

extern "C" void _Z19ResetLayerTable_Hdrv(...);

extern "C" void func_0204e5d4(...);

extern "C" void Msg_Init(...);

extern "C" void func_02024880(...);
extern "C" int func_02028fe8(...);

extern "C" void func_02015b10(...);
extern "C" void func_0204a048(...);

extern "C" void func_02029b38(...);
extern "C" void func_0204a0b4(...);

extern "C" void func_02029fe8(...);
extern "C" void func_02029a50(...);

extern "C" void func_020827a8(...);
extern "C" int _Z11Game_IsBusyv(...);

extern "C" u16 g_entTick[2];
extern "C" void F_02076858(...);

extern "C" void func_02029d0c(...);
extern "C" void Func_02076898(...);

extern "C" u8 g_mode500;
extern "C" void func_02056f0c(...);

extern "C" void func_02077368(...);
extern "C" void Ring_Update(...);

extern "C" void func_020775c4(...);
extern "C" void func_0208309c(...);

extern "C" void Pad_SetBlend(...);
extern "C" void func_020830ec(...);

extern "C" u8* WmManager_instance(...);
extern "C" void func_02080ed4(...);

extern "C" void Actor_Actor(...);
extern "C" void func_0202903c(...);

#define F(T, p, o) (*(T *)((char *)(p) + (o)))


extern "C" void Mem_Copy1(const void*, void*, u32);
extern "C" void* GetGlobalContext(void);
extern "C" void func_0204c4bc(int, void*);
extern "C" void func_02076FE0(int);
extern "C" struct Gfx02116720 g_02116720;
extern "C" int func_0202a60c(int);
extern "C" int func_0204bb9c(int, int, int);
extern "C" int func_0204bbb8(void);
extern "C" int Calls_fn_02082ee0(void);
extern "C" int fn_02076FE0(int, int, int);
extern "C" int _Z20FileIcon_WriteBgCtrlii(int, int, int);

struct LoadDesc {
    u32 f00;
    u8 pad04[0x0C - 0x04];
    u32 f0C;
    u16 f10;
    u8 f12;
    u8 pad13[0x34 - 0x13];
    void* f34;
};
struct Gfx02116720 {
    u8 pad00[0x34];
    LoadDesc desc;
};
struct WlMsg { u16 pal; u16 gfx; u16 sfx; };
extern "C" const WlMsg data_020dc6bc[];
struct FrameTick {
    u16 elapsed, remaining;
    u8 pad[14];
    u8 selection;
};
extern "C" FrameTick g_0212c5bc;
extern "C" u32 data_0212c554;
extern "C" u32 data_0212c550;
extern "C" u8 data_0212c7c8[];
extern "C" u8 g_021361a0[];
extern "C" u16 data_0212c514;
extern "C" u16 data_0212c510;
extern "C" u16 data_0212c584[4];
extern "C" u16 data_0212c58c[4];
extern "C" u8 data_0212c4f8;
extern "C" u8 data_0212c4b8;
extern "C" u16 data_0212c520;
extern "C" u8 g_021349c0[];
struct DisplayShadow {
    u16 flags;
    u8 pad02[6];
    u16 bg;
    u8 pad0a[0x5e];
    u16 blend;
    u16 brightness;
};
extern "C" DisplayShadow g_mainStartupWork;
extern "C" u8 data_0212c4dc;

// rom: 0x020779b8 func_020779b8
extern "C" void func_020779b8(void)
{
    data_0212c7c8[7] = 2;
    data_0212c7c8[1] = 2;
    data_0212c7c8[5] = 1;
    data_0212c550 = data_0212c554;
    func_02021a10();
    _Z19ResetLayerTable_Hdrv();
    func_0204e5d4();
    Msg_Init();
    func_02024880();
    func_02015b10(0, g_021361a0, 0x1000);
    func_02029b38(2);
    func_02029b38(8);
    func_02029fe8(9);
    func_020827a8(9);
    data_0212c510 = 0;
    data_0212c514 = 0;
    data_0212c584[0] = data_0212c584[1] = data_0212c584[2] = data_0212c584[3] = 0;
    data_0212c58c[0] = data_0212c58c[1] = data_0212c58c[2] = data_0212c58c[3] = 0;
    g_0212c5bc.remaining = 0x1e;
    g_0212c5bc.elapsed = 0;
    data_0212c4f8 = 0;
    data_0212c4b8 = 1;
    data_0212c520 = 1;
    g_021349c0[2] = 0;
    func_02029d0c(0, 0);
    g_mainStartupWork.flags |= 0x1640;
    g_mainStartupWork.flags &= ~0x200;
    g_mainStartupWork.bg = 0x1f04;
    g_mainStartupWork.blend = 0x10;
    g_mode500++;
    data_0212c4dc = 0;
    func_02077368();
    func_020775c4();
    Pad_SetBlend(0, 8);
    WmManager_instance();
    Actor_Actor();
}
// rom: 0x02077b54 func_02077b54
struct St_02077ce8;
#pragma optimization_level 4
#pragma opt_propagation reset
extern "C" void Heap_Commit(void);
#pragma optimization_level 4
#pragma opt_propagation reset
extern "C" u16 g_0212c510;
extern "C" u16 g_0212c514;
extern "C" u8 g_0212c7c8[];
extern "C" u8 g_0212c4b8;
extern "C" u16 g_0212c520;
extern "C" struct St_02077ce8 data_021349c0;
#pragma push
#pragma opt_common_subs off
extern "C" void func_02077b54(void)
{
    extern u16 g_0212c58c[4];
    extern u16 g_0212c584[4];
    extern u8 data_0212c4dc;
    extern void (*g_0212c564)(void);
    u8 i;
    if (func_02028fe8() == 0) return;
    for (i = 0; i < 4; i++) {
        g_0212c58c[i] = 0;
        g_0212c584[i] = g_0212c58c[i];
    }
    g_0212c5bc.elapsed++;
    g_0212c5bc.remaining--;
    g_0212c510 = 0;
    g_0212c514 = 0;
    g_02134cb0[g_0212c504][g_0212c538 & 15] = 0;
    if (g_0212c5bc.remaining == 0) {
        Ctl* ctl = &g_0212c9a8;
        int flagAddress = (int)&g_0212c4b8;
        int fieldAddress = (int)&g_0212c520;
        ctl->a10 = 0;
        g_0212c5bc.elapsed = 0;
        *(u32*)(g_0212c7c8 + 0x1c) = 0;
        *(u8*)flagAddress = 0;
        *(u16*)fieldAddress = 0;
        ctl->a44 = 0;
        Heap_Commit();
        func_0204a0b4();
        func_02029a50(&data_021349c0, 0x28);
        g_mode500++;
        data_0212c4dc = 0;
        if (((int (*)(void*))_Z11Game_IsBusyv)(GetGlobalContext()) == 0) {
            g_0212c7c8[0x6d] |= 2;
            F_02076858(0x10, 0, 0);
            Func_02076898(0x2e, 0, 0xf0);
        }
    }
    g_0212c564();
    func_02056f0c();
    Ring_Update();
    func_0208309c();
    func_020830ec();
    func_02080ed4();
    func_0202903c();
}
#pragma pop
// R10 slice 0x02070000-0x02080000.
//
// 0x02077CE8 is the per-frame driver of the 0x0207xxxx mode: it walks the actor table, ticks the
// 300/600-frame spawn schedule, drives two intrusive lists and runs the spawn window.
//
// Shape notes, all measured against the rom bytes:
//  * the state byte block 0x021349C0 is named directly at every use (no local pointer): the rom loads
//    its address once for the actor walk and again after it, which a single `st` local cannot give.
//  * the two calls to r10_GlobalContext()/r10_ModeState() whose result is dropped are real calls in
//    the rom (func_02028fe8 opens with the same dropped-context pair before its busy test).
//  * 0x0212C7C8 is a block, not only the actor count: +0 count, +0x1C the mode frame counter.
//    r10_ent.h's R10Zone puts that counter at 0x0212C58C+0x1C, which is a different address.
// rom: 0x02077ce8 func_02077ce8 1280 bytes
struct St_02077ce8 { u8 f0; u8 f1; u8 f2; };
struct Cnt_02077ce8 { u8 n; u8 pad[0x1b]; u32 f1C; };
struct Node_02077ce8 { u32 pad00; Node_02077ce8* next; u8 kind; u8 id; u8 pad0A[0x3b]; u8 f45; };
struct List_02077ce8 { u32 pad00; Node_02077ce8* next; u8 pad08[8]; };
struct Win_02077ce8 { u16 f00; u8 pad02[0x64]; u16 f66; u16 f68; };
struct Rec_02077ce8 { u8 pad00[0x28]; Node_02077ce8* link; u8 pad2c[0x5f]; u8 f8B; u8 pad8c[8]; };
extern "C" St_02077ce8 data_021349c0;
extern "C" Cnt_02077ce8 g_count_0212c7c8;
extern "C" u16 g_0212c58c[4];
extern "C" u16 g_0212c584[4];
extern "C" Rec_02077ce8 En_table[];
struct Fx_02077ce8 { u8* actor; u8 pad[0x90]; };
extern "C" Fx_02077ce8 En_fxTable[];
extern "C" u32 g_02134954;
extern "C" void (*g_0212c564)(void);
extern "C" u8 data_0212c4c8;
extern "C" u8 g_0212c618[];
extern "C" Win_02077ce8 g_0212c75c;
extern "C" List_02077ce8 data_0212c6b0[];
extern "C" u8 data_0212c4dc;
extern "C" u32 Rand32(void);
extern "C" void func_02083fb8(void);
// Per-frame update of main mode 10: spawns items on a timer while the text list scrolls, runs the
// actors, then fades the screen out once the list has ended and moves on to the next sub-mode.
extern "C" void func_02077ce8(void)
{
    enum {
        KEY_READING = 0x1000,      // not a button: the player has a message box open and must stand still
        REMOTE_PLAYER = 0x80,      // Rec f8B: Mode2SlotBits.remote
        PHASE_KEYS_OFF = 2,        // data_021349c0.f1: players' keys are ignored from here on
        PHASE_FADE_OUT = 3,        // data_021349c0.f1: the list has ended
        STATE_DONE = 3,            // data_021349c0.f0: the fade is over
        SPAWN_END = 5400,          // frames
        FLAGS_START = SPAWN_END + 4080,
        FLAGS_END = SPAWN_END + 7680,
        DISPCNT_OBJ_OFF = 0xefff,
        BLEND_SPRITES = 0x3e50,    // BLDCNT: alpha blend, sprites on top
        BLEND_BG1_BG2 = 0x3e56,    // BLDCNT: the same with BG1 and BG2
        BLEND_FADED = 0x1000       // BLDALPHA: top layer 0/16, layers below 16/16
    };
    u8* ctx;
    u16 player;
    int i;

    ctx = (u8*)GetGlobalContext();
    WmManager_instance();
    if (func_02028fe8()) {
        func_02029650();
        for (player = 0; g_count_0212c7c8.n > player; player++) {
            En_table[player].link->f45 = 0x28;
            if (data_021349c0.f1 >= PHASE_KEYS_OFF) {
                g_0212c58c[player] = 0;
                g_0212c584[player] = g_0212c58c[player];
            }
        }
        func_0209e788(ctx + 0x1f8, 0, 0xff);
        func_0209e788(ctx + 0x1f8, 1, 0xff);
        g_entTick[0]++;
        GetGlobalContext();
        if (!_Z11Game_IsBusyv()) {
            if (g_0212c584[0] & KEY_READING) MM06_SlotInit(0);
            if (g_0212c584[1] & KEY_READING) MM06_SlotInit(1);
            En_table[0].f8B = En_table[0].f8B & ~REMOTE_PLAYER;
            En_table[1].f8B = En_table[1].f8B & ~REMOTE_PLAYER;
            if (WmManager_instance()[1] != 0) {
                u32 other = (u8)(WmManager_instance()[0] ^ 1);
                g_0212c584[other] |= KEY_READING;
                En_fxTable[other].actor[0x3d] = 0xfe;
                {
                    Rec_02077ce8* record = &En_table[other];
                    record->f8B |= REMOTE_PLAYER;
                }
            }
        }
        if (data_021349c0.f1 < PHASE_FADE_OUT) {
            u16 frame = g_entTick[0];
            if (frame < SPAWN_END) {
                if (frame % 300 == 0) {
                    _Z20Deck_Reseed_0207758ch((frame / 1800) & 0xff);
                    for (i = 0; i < g_count_0212c7c8.n; i++)
                        _Z23Spawn_FromDeck_02077684j(0);
                    _Z23Spawn_FromDeck_02077684j(Rand32() & 1);
                }
            } else if (frame < FLAGS_START) {
                if (frame == SPAWN_END + 600) {
                    u8* node = _Z18List_Find_0207752cjj(6, 0x6a);
                    if (node) node[0x14] = 1;
                }
            } else if (frame >= FLAGS_END) {
                g_02134954 = 0;
            } else {
                // One flag at a time, 600 frames each.
                g_02134954 = 1u << ((frame - FLAGS_START) / 600);
            }
        }
        Msg_Collect();
        g_0212c564();
        func_02056f0c();
        func_0208309c();
        MM06_EntityTick();
        _ZN12Cls_0211c6e05setupEi(ctx + 0x1f8, data_0212c4c8);
        func_02083fb8();
        func_020830ec();
        func_02080ed4();
        {
            u32 phase = *(volatile u8*)&data_021349c0.f1;
            g_0212c618[2] = 0;
            if (phase >= PHASE_FADE_OUT) {
                if (data_021349c0.f2 == 0) {
                    // Fade the sprites out first, one step every 4 frames.
                    u16 blend;
                    g_0212c75c.f66 = BLEND_SPRITES;
                    if (!(g_entTick[0] & 3)) {
                        blend = g_0212c75c.f68;
                        if (blend != BLEND_FADED) {
                            u16 alpha = (blend & 0xff) - 1;
                            g_0212c75c.f68 = alpha | ((0x10 - alpha) << 8);
                        } else {
                            g_0212c75c.f00 &= DISPCNT_OBJ_OFF;
                            g_0212c75c.f68 = 0x10;
                            g_0212c75c.f66 = BLEND_BG1_BG2;
                            data_021349c0.f2 = 1;
                        }
                    }
                } else {
                    // Then the backgrounds.
                    g_0212c75c.f00 &= DISPCNT_OBJ_OFF;
                    if (!(g_entTick[0] & 3)) {
                        if (g_0212c75c.f68 != BLEND_FADED) {
                            u16 alpha = (g_0212c75c.f68 & 0xff) - 1;
                            g_0212c75c.f68 = alpha | ((0x10 - alpha) << 8);
                        } else {
                            if (data_021349c0.f0 != STATE_DONE) {
                                _Z16Screen9_SpinBackv();
                                a5_sound(0x80040005);
                            }
                            data_021349c0.f0 = STATE_DONE;
                        }
                    }
                }
            } else {
                Node_02077ce8* node;
                if (!_Z16Screen9_IsActivev()) {
                    // The list has ended: clear away what was spawned and start the fade.
                    for (node = data_0212c6b0[2].next; node != (Node_02077ce8*)&data_0212c6b0[2]; node = node->next) {
                        if (node->kind == 3 && node->id == 9) {
                            func_0203ab30(node);
                            node->f45 = 0;
                        }
                    }
                    for (node = data_0212c6b0[3].next; node != (Node_02077ce8*)&data_0212c6b0[3]; node = node->next) {
                        if (node->kind == 6 && node->id == 0x3d)
                            func_0205d9c8(node);
                    }
                    data_021349c0.f1 = PHASE_FADE_OUT;
                }
            }
        }
        if (data_021349c0.f0 == STATE_DONE) {
            u32 doneFrames = g_count_0212c7c8.f1C + 1;
            g_count_0212c7c8.f1C = doneFrames;
            if (doneFrames > 60) {
                g_mode500++;
                data_0212c4dc = 0;
                Pad_SetBlend(1, 2);
                return;
            }
        }
        func_0202903c();
    } else {
        u16 none = 0;
        g_0212c58c[3] = none;
        none = g_0212c58c[3];
        g_0212c58c[2] = none;
        g_0212c58c[1] = none;
        g_0212c58c[0] = none;
    }
}
// rom: 0x020781e8 func_020781e8
extern "C" int func_020781e8()
{
    int r0, r1, r2;
    r0 = (REGW(0x0212c5ac, 0x0212c58c, 0x0212c66c));
    r0 = (F(u8, r0, 0));
    if ((r0) != 0) {
        return r0;
    }
    r0 = func_0202a60c(r0);
    r2 = 0;
    r1 = (0x5000000);
    r0 = (REGW(0x021355a0, 0x02135580, 0x02135660));
    F(u16, r1, 0) = r2;
    F(u16, r0, 0) = r2;
    r0 = func_0204bb9c(r0, r1, r2);
    r0 = func_0204bbb8();
    r0 = Calls_fn_02082ee0();
    return r0;
}
// rom: 0x0207822c func_0207822c
extern "C" void func_0207822c(int idx, int) {
    LoadDesc desc;
    volatile u16* pal = (volatile u16*)0x05000000; // BG palette RAM
    g_02116720.desc.f10 = 0x1001;
    g_02116720.desc.f00 = 0x06000000;
    g_02116720.desc.f34 = (u8*)GetGlobalContext() + 0x1BC;
    Mem_Copy1(&g_02116720.desc, &desc, sizeof(desc));
    desc.f12 = 0x17;
    desc.f0C = 0;
    switch (data_020dc6bc[idx].pal >> 4) {
    case 0:
        pal[0x11] = 0x0CD0;
        pal[0x12] = 0x0CD6;
        pal[0x13] = 0x0CFC;
        pal[0x14] = 0x0D1F;
        pal[0x15] = 0x2F1F;
        break;
    case 1:
        pal[0x11] = 0x4863;
        pal[0x12] = 0x6524;
        pal[0x13] = 0x7E44;
        pal[0x14] = 0x7F25;
        pal[0x15] = 0x7FB5;
        break;
    case 2:
        pal[0x11] = 0x0DC3;
        pal[0x12] = 0x0EC9;
        pal[0x13] = 0x0F6C;
        pal[0x14] = 0x0FAC;
        pal[0x15] = 0x4FF8;
        break;
    }
    pal[0x1E] = 0x7FFF;
    pal[0x1F] = 0x0C63;
    func_0204c4bc(data_020dc6bc[idx].gfx, &desc);
    func_02076FE0(data_020dc6bc[idx].sfx);
}
// rom: 0x02078394 func_02078394
extern "C" int func_02078394(int r0, int r1, int r2)
{
    r1 = (REGW(0x021349c0, 0x021349a0, 0x02134a80));
    r0 = F(u8, r1, 22);
    if (r0 == 0) goto L_20783b8;
    r0 = 0x80050000;
    r2 = (0);
    F(u8, r1, 22) = (r2);
    r0 = fn_02076FE0(r0, r1, r2);
L_20783b8:;
    r2 = (REGW(0x021349c0, 0x021349a0, 0x02134a80));
    r1 = (0);
    r0 = 448;
    F(u8, r2, 21) = (r1);
    r0 = _Z20FileIcon_WriteBgCtrlii(r0, r1, r2);
    return r0;
}
