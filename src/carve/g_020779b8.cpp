
#include "../region.h"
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
// rom: 0x020779b8 func_020779b8
extern "C" asm void func_020779b8(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, lr}
    ldr r0, =REGW(0x0212c554, 0x0212c534, 0x0212c614)
    ldr r1, =REGW(0x0212c7c8, 0x0212c7a8, 0x0212c888)
    mov r4, #2
    strb r4, [r1, #7]
    ldr r2, [r0]
    ldr r0, =REGW(0x0212c550, 0x0212c530, 0x0212c610)
    strb r4, [r1, #1]
    mov r6, #1
    strb r6, [r1, #5]
    str r2, [r0]
    bl func_02021a10
    bl _Z19ResetLayerTable_Hdrv
    bl func_0204e5d4
    bl Msg_Init
    bl func_02024880
    mov r5, #0
    ldr r1, =REGW(0x021361a0, 0x02136180, 0x02136260)
    mov r0, r5
    mov r2, #0x1000
    bl func_02015b10
    mov r0, r4
    bl func_02029b38
    mov r4, #8
    mov r0, r4
    bl func_02029b38
    mov r7, #9
    mov r0, r7
    bl func_02029fe8
    mov r0, r7
    bl func_020827a8
    ldr r0, =REGW(0x0212c514, 0x0212c4f4, 0x0212c5d4)
    ldr r1, =REGW(0x0212c510, 0x0212c4f0, 0x0212c5d0)
    strh r5, [r0]
    strh r5, [r1]
    ldr r0, =REGW(0x0212c584, 0x0212c564, 0x0212c644)
    ldr r1, =g_entTick
    strh r5, [r0, #6]
    strh r5, [r0, #4]
    strh r5, [r0, #2]
    strh r5, [r0]
    ldr r0, =REGW(0x0212c58c, 0x0212c56c, 0x0212c64c)
    mov r2, #0x1e
    strh r5, [r0, #6]
    strh r5, [r0, #4]
    strh r5, [r0, #2]
    strh r2, [r1, #2]
    strh r5, [r0]
    ldr r0, =REGW(0x0212c4f8, 0x0212c4d8, 0x0212c5b8)
    strh r5, [r1]
    ldr r1, =REGW(0x0212c4b8, 0x0212c498, 0x0212c578)
    strb r5, [r0]
    ldr r0, =REGW(0x0212c520, 0x0212c500, 0x0212c5e0)
    strb r6, [r1]
    ldr r1, =REGW(0x021349c0, 0x021349a0, 0x02134a80)
    strh r6, [r0]
    strb r5, [r1, #2]
    mov r0, r5
    mov r1, r5
    bl func_02029d0c
    ldr r3, =REGW(0x0212c75c, 0x0212c73c, 0x0212c81c)
    rsb r0, r6, #0xfe00
    ldrh r1, [r3]
    ldr ip, =0x1f04
    mov r6, #0x10
    orr r1, r1, #0x1640
    strh r1, [r3]
    ldrh lr, [r3]
    ldr r2, =g_mode500
    ldr r1, =REGW(0x0212c4dc, 0x0212c4bc, 0x0212c59c)
    and r0, lr, r0
    strh r0, [r3]
    strh ip, [r3, #8]
    strh r6, [r3, #0x68]
    ldrb r0, [r2]
    strb r5, [r1]
    add r0, r0, #1
    strb r0, [r2]
    bl func_02077368
    bl func_020775c4
    mov r0, r5
    mov r1, r4
    bl Pad_SetBlend
    bl WmManager_instance
    bl Actor_Actor
    ldmia sp!, {r3, r4, r5, r6, r7, pc}
}
// rom: 0x02077b54 func_02077b54
extern "C" asm void func_02077b54(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    bl func_02028fe8
    cmp r0, #0
    ldmeqfd sp!, {r3, r4, r5, pc}
    mov r0, #0
    ldr r3, =REGW(0x0212c58c, 0x0212c56c, 0x0212c64c)
    ldr r1, =REGW(0x0212c584, 0x0212c564, 0x0212c644)
    mov r4, r0
_L2077b74:
    mov r5, r0, lsl #1
    strh r4, [r3, r5]
    ldrh r2, [r3, r5]
    add r0, r0, #1
    and r0, r0, #0xff
    strh r2, [r1, r5]
    cmp r0, #4
    blo _L2077b74
    ldr r3, =g_entTick
    ldr r1, =REGW(0x0212c504, 0x0212c4e4, 0x0212c5c4)
    ldrh r5, [r3]
    ldr r0, =REGW(0x0212c538, 0x0212c518, 0x0212c5f8)
    ldr r2, =REGW(0x0212c510, 0x0212c4f0, 0x0212c5d0)
    add r5, r5, #1
    strh r5, [r3]
    ldrh r5, [r3, #2]
    ldr ip, [r0]
    ldr r0, =REGW(0x0212c514, 0x0212c4f4, 0x0212c5d4)
    sub r5, r5, #1
    strh r5, [r3, #2]
    ldrh r5, [r3, #2]
    mov ip, ip, lsl #0x1c
    ldrb lr, [r1]
    ldr r1, =REGW(0x02134cb0, 0x02134c90, 0x02134d70)
    mov ip, ip, lsr #0x1b
    add r1, r1, lr, lsl #5
    strh r4, [r2]
    strh r4, [r0]
    strh r4, [ip, r1]
    cmp r5, #0
    bne _L2077c80
    ldr r0, =REGW(0x0212c9a8, 0x0212c988, 0x0212ca68)
    ldr r5, =REGW(0x0212c7c8, 0x0212c7a8, 0x0212c888)
    ldr r2, =REGW(0x0212c4b8, 0x0212c498, 0x0212c578)
    ldr r1, =REGW(0x0212c520, 0x0212c500, 0x0212c5e0)
    strb r4, [r0, #0x10]
    strh r4, [r3]
    str r4, [r5, #0x1c]
    strb r4, [r2]
    strh r4, [r1]
    strb r4, [r0, #0x44]
    bl func_0204a048
    bl func_0204a0b4
    ldr r0, =REGW(0x021349c0, 0x021349a0, 0x02134a80)
    mov r1, #0x28
    bl func_02029a50
    ldr r1, =g_mode500
    ldr r0, =REGW(0x0212c4dc, 0x0212c4bc, 0x0212c59c)
    ldrb r2, [r1]
    strb r4, [r0]
    add r0, r2, #1
    strb r0, [r1]
    bl GetGlobalContext
    bl _Z11Game_IsBusyv
    cmp r0, #0
    bne _L2077c80
    ldrb r0, [r5, #0x6d]
    mov r1, r4
    mov r2, r4
    orr r3, r0, #2
    mov r0, #0x10
    strb r3, [r5, #0x6d]
    bl F_02076858
    mov r1, r4
    mov r0, #0x2e
    mov r2, #0xf0
    bl Func_02076898
_L2077c80:
    ldr r0, =REGW(0x0212c564, 0x0212c544, 0x0212c624)
    ldr r0, [r0]
    blx r0
    bl func_02056f0c
    bl Ring_Update
    dcd REGW(0xfa002d00, 0xfa002cf8, 0xfa002ce7) // blx func_0208309c
    dcd REGW(0xfa002d13, 0xfa002d0b, 0xfa002cfa) // blx func_020830ec
    bl func_02080ed4
    bl func_0202903c
    ldmia sp!, {r3, r4, r5, pc}
}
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
extern "C" u16 g_0212c584[2];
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
extern "C" void func_02077ce8(void)
{
    u8* ctx;
    u16 k;
    int i;

    ctx = (u8*)GetGlobalContext();
    WmManager_instance();
    if (func_02028fe8()) {
        func_02029650();
        for (k = 0; g_count_0212c7c8.n > k; k++) {
            En_table[k].link->f45 = 0x28;
            if (data_021349c0.f1 >= 2) {
                g_0212c58c[k] = 0;
                g_0212c584[k] = g_0212c58c[k];
            }
        }
        func_0209e788(ctx + 0x1f8, 0, 0xff);
        func_0209e788(ctx + 0x1f8, 1, 0xff);
        g_entTick[0]++;
        GetGlobalContext();
        if (!_Z11Game_IsBusyv()) {
            if (g_0212c584[0] & 0x1000) MM06_SlotInit(0);
            if (g_0212c584[1] & 0x1000) MM06_SlotInit(1);
            En_table[0].f8B = En_table[0].f8B & ~0x80;
            En_table[1].f8B = En_table[1].f8B & ~0x80;
            if (WmManager_instance()[1] != 0) {
                u32 idx = (u8)(WmManager_instance()[0] ^ 1);
                g_0212c584[idx] |= 0x1000;
                En_fxTable[idx].actor[0x3d] = 0xfe;
                {
                    Rec_02077ce8* e = &En_table[idx];
                    e->f8B |= 0x80;
                }
            }
        }
        if (data_021349c0.f1 < 3) {
            u16 t = g_entTick[0];
            if (t < 0x1518) {
                if (t % 300 == 0) {
                    _Z20Deck_Reseed_0207758ch((t / 1800) & 0xff);
                    for (i = 0; i < g_count_0212c7c8.n; i++)
                        _Z23Spawn_FromDeck_02077684j(0);
                    _Z23Spawn_FromDeck_02077684j(Rand32() & 1);
                }
            } else if (t < 0x1518 + 0xff0) {
                if (t == 0x1518 + 0x258) {
                    u8* f = _Z18List_Find_0207752cjj(6, 0x6a);
                    if (f) f[0x14] = 1;
                }
            } else if (t >= 0x1518 + 0x1e00) {
                g_02134954 = 0;
            } else {
                g_02134954 = 1u << ((t - (0x1518 + 0xff0)) / 600);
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
            if (phase >= 3) {
                if (data_021349c0.f2 == 0) {
                    u16 h;
                    g_0212c75c.f66 = 0x3e50;
                    if (!(g_entTick[0] & 3)) {
                        h = g_0212c75c.f68;
                        if (h != 0x1000) {
                            u16 v = (h & 0xff) - 1;
                            g_0212c75c.f68 = v | ((0x10 - v) << 8);
                        } else {
                            g_0212c75c.f00 &= 0xefff;
                            g_0212c75c.f68 = 0x10;
                            g_0212c75c.f66 = 0x3e56;
                            data_021349c0.f2 = 1;
                        }
                    }
                } else {
                    g_0212c75c.f00 &= 0xefff;
                    if (!(g_entTick[0] & 3)) {
                        if (g_0212c75c.f68 != 0x1000) {
                            u16 v = (g_0212c75c.f68 & 0xff) - 1;
                            g_0212c75c.f68 = v | ((0x10 - v) << 8);
                        } else {
                            if (data_021349c0.f0 != 3) {
                                _Z16Screen9_SpinBackv();
                                a5_sound(0x80040005);
                            }
                            data_021349c0.f0 = 3;
                        }
                    }
                }
            } else {
                Node_02077ce8* n;
                if (!_Z16Screen9_IsActivev()) {
                    for (n = data_0212c6b0[2].next; n != (Node_02077ce8*)&data_0212c6b0[2]; n = n->next) {
                        if (n->kind == 3 && n->id == 9) {
                            func_0203ab30(n);
                            n->f45 = 0;
                        }
                    }
                    for (n = data_0212c6b0[3].next; n != (Node_02077ce8*)&data_0212c6b0[3]; n = n->next) {
                        if (n->kind == 6 && n->id == 0x3d)
                            func_0205d9c8(n);
                    }
                    data_021349c0.f1 = 3;
                }
            }
        }
        if (data_021349c0.f0 == 3) {
            u32 n = g_count_0212c7c8.f1C + 1;
            g_count_0212c7c8.f1C = n;
            if (n > 0x3c) {
                g_mode500++;
                data_0212c4dc = 0;
                Pad_SetBlend(1, 2);
                return;
            }
        }
        func_0202903c();
    } else {
        u16 z = 0;
        g_0212c58c[3] = z;
        z = g_0212c58c[3];
        g_0212c58c[2] = z;
        g_0212c58c[1] = z;
        g_0212c58c[0] = z;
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
