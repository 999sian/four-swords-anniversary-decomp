// Cluster 0x0202604c-0x0202809c - the message-window / letterbox subsystem.
//
// A 0x30-byte HUD state record at 0x0212C618 drives everything here: a double-buffered
// 8-bank tile map at 0x021361A0, an HP record at 0x0212C7C8, a 0x94-stride entity array at
// 0x0212CEB0, a display-control shadow at 0x0212C4A0 and a frame timer at 0x0217D36C.
#define EXTERN_C_DECL extern "C"

#define g_0212c4a0 data_0212c4a0
#define g_0217d36c g_0217D36C
#define g_0212c530 data_0212c530
#define g_0212c544 data_0212c544
#define g_0212c594 g_frameCounter
#define g_0212c5bc g_entTick
#define g_020cf81c data_020cf81c
#define func_02093b5c WmManager_instance
#define func_0209e26c Cls_0211c6e0_setup
#include "regiona23.h"
#include "../region.h"
extern "C" void func_02027778(void);
extern "C" int func_02026d6c(void);
extern "C" void func_020272a8(void);
extern "C" int func_020867cc(void);
extern "C" int Mode2_PickPalette(...);
extern "C" u32 Msg_ClearBank(u8);

extern "C" void data_020dd8ec(...);
extern "C" void L_020845b0(void* dst, const void* src, s32 n);

extern "C" void func_02015ae4(...);
extern "C" void* WmManager_instance(void);
extern "C" void data_020cf8d4(...);

extern "C" const u16 data_020ce4d0[];
extern "C" void _Z11Game_IsBusyv(...);
extern "C" const u16 data_020cf85a[6];
extern "C" void data_020f253c(...);
extern "C" void Cls_0211c6e0_takeFrame(...);
extern "C" void _ZN11GameContext7getDataEj(...);

extern "C" void Cls_0211c6e0_config(...);
extern "C" Ent En_table[];
extern "C" void EntA_Sweep(...);
extern "C" void func_02015b10(...);
extern "C" void data_020cf810(...);
extern "C" const u16 data_020cf842[][6];
extern "C" const u8 data_020cf82d[];
extern "C" const u16 data_020cf868[9][6];
extern "C" void a5_2029c60(...);

extern "C" {
EXTERN_C_DECL void a5_sound(...);
extern "C" void* F_02076858(s32, s32, s32);
extern "C" void MIi_CpuCopyFast(const void*, void*, u32);
extern "C" void func_020280ac(s32);
extern const u32 data_020f2524[3];
extern const u32 data_020f2530[3];

#define TILE(slot) (g_tiles + (slot) * 0x800)

void Msg_TilesReset(void);
void Msg_SetMode(int v);
void Msg_DrawBox(int x0, int y0, int w, int h);
void Msg_DrawFrame(void);
void Msg_DrawDigits(void);
void Msg_DrawBarIcons(void);
void Msg_SetTile(u16* p, u8 v, u16 attr);
void Msg_Refresh(void);
void Msg_UpdateLive(void);
void Msg_SyncPalette(void);
void Msg_TweenHp(void);
void Msg_SetIndex(u8 v);
void Msg_Swap(void);
void Msg_PlayCursor(void);
void Msg_Update(void);
void Msg_WindowStep(void);
void Msg_ShakeHp(void* actor, int delta);
void Msg_DrawNumber(void);
void Msg_DrawGauge(void);
void Msg_DrawBars(void);
void Msg_BlitIcon(const u8* idx);
void Msg_SetPalA(void);
void Msg_DrawIconA(void);
void Msg_SetPalB(void);
void Msg_DrawIconB(void);
void Msg_Collect(void);
void Msg_PushIndex(u8 v);
u16  Msg_Lookup(int id, u8* t, int n);
void Msg_PushRow(u8* p, u8 a, u8 b);
s32  Msg_Select(u8 id);

// ---------------------------------------------------------------- 0x0202604c
// rom: 0x0202604c Msg_AddHp
void Msg_AddHp(int i, int n)
{
    g_0212c82c[i] += (u8)n;
    if (g_0212c82c[i] > 20)
        g_0212c82c[i] = 20;
    if (g_0212c82c[i] < 6)
        g_0212c82c[i] = 3;
    if (!((int (*)(void*))_Z11Game_IsBusyv)(GetGlobalContext()))
        g_0212c82c[i ^ 1] = g_0212c82c[i];
}
extern "C" int func_020260ac(int r0, int r1, int r2)
{
    r0 = r0 + r1;
    if (r0 < 0) {
        r0 = 0;
        return r0;
    }
    if (r0 <= r2) {
        r2 = r0;
    }
    r0 = r2;
    return r0;
}

// Player_AddRupees: gives the player `actor` `amount` rupees, or takes them if it's negative, and shows the change
// above the HUD's total. Gains count twice while the rupee doubler is on. When a player can't pay the whole amount,
// the others pay the rest, one rupee each in turn.
void Msg_ShakeHp(void* actor, int amount)
{
    int shown;
    u8 doubler;
    u8 player;
    u8 tries;
    u16 owed;
    shown = (amount < 0 && (int)(gGameState.totalRupees + amount) < 0) ? -gGameState.totalRupees : amount;
    doubler = gGameState.rupeeDoubler;
    if (doubler != 0 && !(doubler & RUPEE_DOUBLER_OFF) && amount > 0) {
        amount = (s16)(amount * 2);
        shown = amount;
        a5_sound(SFX_RUPEES_DOUBLED);
    } else {
        a5_sound(SFX_RUPEES);
    }

    gHud.dirty = 1;
    if (shown >= 0) {
        gHud.rupeesGained += shown;
        gHud.gainTimer = RUPEE_GAIN_FRAMES;
        if ((int)gHud.rupeesGained > RUPEE_CHANGE_MAX) gHud.rupeesGained = RUPEE_CHANGE_MAX;
        if (gHud.lossTimer == 0) gHud.rupeeChange = gHud.rupeesGained;
    } else {
        gHud.gainTimer = 0;
        gHud.rupeesGained = 0;
        gHud.rupeesLost += shown;
        gHud.lossTimer = RUPEE_LOSS_FRAMES;
        if ((int)gHud.rupeesLost < -RUPEE_CHANGE_MAX) gHud.rupeesLost = -RUPEE_CHANGE_MAX;
        gHud.rupeeChange = gHud.rupeesLost;
    }

    if (amount < 0 && gGameState.totalRupees == 0) return;
    player = ((Actor*)actor)->player;
    if (gPlayerRupees[player] + amount < 0) {
        owed = Math_Abs(amount) - gPlayerRupees[player];
        gPlayerRupees[player] = 0;
        do {
            tries = PLAYER_SLOTS;
            do {
                gGameState.lastPayer = (gGameState.lastPayer + 1) & (PLAYER_SLOTS - 1);
                if (gGameState.rupees[gGameState.lastPayer] != 0) {
                    gGameState.rupees[gGameState.lastPayer]--;
                    break;
                }
            } while (--tries);
        } while (--owed);
    } else {
        gPlayerRupees[((Actor*)actor)->player] = Math_AddClamped(gPlayerRupees[player], amount, RUPEES_MAX);
    }

    {
        u8 i;
        gGameState.totalRupees = 0;
        for (i = 0; i < gGameState.playerCount; i++) gGameState.totalRupees += gGameState.rupees[i];
    }
    Players_CheckLowHealth();
}

// ---------------------------------------------------------------- 0x020262b4
// rom: 0x020262b4 Msg_Attach
void Msg_Attach(void* actor)
{
    void* p = F_02076858(0x4B, 0, 0);
    if (p != 0)
        *(void**)((u8*)p + 0x4C) = actor;
    g_0212c824[((u8*)actor)[0x0A]]++;
    g_0212c618.dirty = 1;
    a5_sound(9);
}

// ---------------------------------------------------------------- 0x02026308
// rom: 0x02026308 Msg_Detach
int Msg_Detach(void* actor)
{
    u8 i = ((u8*)actor)[0x0A];
    if (g_0212c824[i] != 0) {
        g_0212c824[i]--;
        g_0212c618.dirty = 1;
        return 1;
    }
    if (((int (*)(void*))_Z11Game_IsBusyv)(GetGlobalContext()) == 0 &&
        ((u8*)actor)[0x0A] == 0 &&
        ((u8*)func_02093b5c())[1] != 0) {
        u8 v = g_0212c7c8.f5D;
        if (v != 0) {
            g_0212c7c8.f5D = v - 1;
            g_0212c618.dirty = 1;
            return 1;
        }
    }
    return 0;
}

// ---------------------------------------------------------------- 0x0202639c
// rom: 0x0202639c Msg_PlayerStep
void Msg_PlayerStep(void* actor)
{
    Actor* a = (Actor*)actor;
    g_0212c830[a->f0A]++;
    a5_sound(0x8f);
    switch (g_0212c830[a->f0A]) {
    case 1:
        func_02049f38(0x515);
        g_0217d36c.f08 = (u16)(a->f0A + 1);
        g_0217d36c.f10 = 500;
        return;
    case 2:
    case 3:
        func_02049f38(0x516);
        g_0217d36c.f08 = (u16)(a->f0A + 1);
        *(u32*)&g_0217d36c.f0C = (u16)(4 - g_0212c830[a->f0A]);
        return;
    case 4:
        g_0212c63c[a->f0A] = 0xf;
        return;
    default:
    case 0:
        return;
    }
}

// ---------------------------------------------------------------- 0x02026474
// rom: 0x02026474 Msg_PlayerRelease
// 0x0212C830 is the HP record's per-player byte row at +0x68: reached through g_0212c7c8 so the
// f24 read stays after the store (same object), as in the ROM.
extern "C" void Msg_PlayerRelease(Actor* a)
{
    if ((&g_0212c7c8.f68)[a->f0A] < 4)
        return;
    (&g_0212c7c8.f68)[a->f0A] -= 4;
    Msg_ShakeHp(a, (s16)(g_0212c7c8.f24 != 0 ? 250 : 500));
    a5_sound(0xf);
    if ((&g_0212c7c8.f68)[a->f0A] >= 4)
        g_0212c63c[a->f0A] = 0x1e;
}

// ---------------------------------------------------------------- 0x020264f4
// rom: 0x020264f4 Msg_Init
// Zero the HUD record, show the window on bank 0, set up the two corner OBJs (attr0/1 and attr2
// of OAM entries 1 and 2 in the 0x0212C4A0 shadow) and draw the first frame.
void Msg_Init(void)
{
    void* ctx;
    func_02015ae4(0, &g_0212c618, 0x30);
    g_0212c618.f00 = 1;
    g_0212c618.f03 = 0;
    g_0212c618.dirty = 1;
    *(u16*)&g_0212c75c.f08 = data_020ce4d0[0x12];
    ctx = GetGlobalContext();
    Msg_TilesReset();
    func_0209e0ac((u8*)ctx + 0x1f8);
    func_0209ecc8((u8*)ctx + 0x1f8);
    Cls_0211c6e0_config((u8*)ctx + 0x1f8, 0xff);
    func_02029a50(&g_0212c4a0.w08, 0x10);
    g_0212c4a0.w08.raw = (((((g_0212c4a0.w08.raw & 0xfe00ffff) | (0xd4 << 16)) & ~0xff) | 10) & ~0xc0000000) | (1 << 30);
    g_0212c4a0.w0C.raw = (g_0212c4a0.w0C.raw & ~0x3ff) | 0x2e8;
    g_0212c4a0.w0C.raw = (g_0212c4a0.w0C.raw & ~0xf000) | (4 << 12);
    g_0212c4a0.w10.raw = (((((g_0212c4a0.w10.raw & 0xfe00ffff) | (0xec << 16)) & ~0xff) | 10) & ~0xc0000000) | (1 << 30);
    g_0212c4a0.w14.raw = (g_0212c4a0.w14.raw & ~0x3ff) | 0x2ec;
    g_0212c4a0.w14.raw = (g_0212c4a0.w14.raw & ~0xf000) | (4 << 12);
    g_0212c618.f2C = 0xff;
    g_0212c618.f0C = 0xff;
    g_0212c618.f07 = 0xff;
    Msg_Refresh();
}

// ---------------------------------------------------------------- 0x02026628
// rom: 0x02026628 Msg_Refresh
void Msg_Refresh(void)
{
    void* ctx;
    g_0212c618.f10 = g_0212c7c8.cur;
    g_0212c618.f0E = g_0212c53c->f0F & 2;
    ctx = GetGlobalContext();
    if (((int (*)(void*))_Z11Game_IsBusyv)(ctx) || (En_table[0].body->f45 != 0 && En_table[1].body->f45 != 0))
        g_0212c618.f08 = g_0212c53c->body->f45;
    else
        g_0212c618.f08 = 0;
    g_0212c618.f09 = g_0212c82c[g_0212c53c->body->f0A];
    if (((int (*)(void*))_Z11Game_IsBusyv)(ctx) == 0)
        g_0212c618.f2D = ((EntHead*)En_table)->fA3 & 2;
    g_0212c618.dirty = 1;
}
extern "C" int func_020266f8()
{
    int r0, r1, r2;
    r0 = (REGW(0x0212c618, 0x0212c5f8, 0x0212c6d8));
    r2 = 0;
    ((u8*)r0)[0] = r2;
    r1 = 1;
    ((u8*)r0)[2] = r1;
    ((u8*)r0)[1] = r2;
    r1 = 3;
    ((u8*)r0)[4] = r1;
    return r0;
}

// ---------------------------------------------------------------- 0x02026720
// rom: 0x02026720 Msg_StartBank
void Msg_StartBank(void)
{
    g_0212c618.f00 = 1;
    Msg_SetMode(0);
    func_02027778();
    func_020272a8();
    g_0212c618.f0B = 1 << g_0212c618.f03;
    MIi_CpuCopyFast(TILE(g_0212c618.f03), TILE(g_0212c618.f03 ^ 1), 0x140);
    Msg_Refresh();
}
// Leaves the record pointer in r0: the caller 0x020267d8 returns it.
extern "C" int Tiny_14_02026774(void)
{
    g_0212c618.dirty = 1;
    return (int)&g_0212c618;
}

// ---------------------------------------------------------------- 0x02026788
// rom: 0x02026788 Msg_FlushBank
void Msg_FlushBank(void)
{
    if (g_0212c618.dirty == 0)
        return;
    g_0212c618.dirty = 0;
    g_0212c75c.f0E = 1;
    g_0212c75c.f10 = (u32)&g_tiles[g_0212c618.f03 << 11];
    g_0212c618.f03 ^= 1;
}
extern "C" int func_020267d8(int a, int b)
{
    if (g_0212c618.f00 == 0)
        return a;
    if ((u32)a < 4) {
        func_02027778();
        Msg_DrawBars();
        return Tiny_14_02026774();
    }
    a += b;
    if (a < 16)
        return a;
    Msg_DrawNumber();
    Msg_DrawGauge();
    return Tiny_14_02026774();
}

// ---------------------------------------------------------------- 0x02026824
// rom: 0x02026824 Msg_TilesReset
void Msg_TilesReset(void)
{
    func_02029fe8(1);
    func_02027778();
    MIi_CpuCopyFast(g_tiles, g_tiles + 0x800, 0x800);
}

// ---------------------------------------------------------------- 0x02026850
// rom: 0x02026850 Msg_SetMode
void Msg_SetMode(int v)
{
    g_0212c4a0.w10.b.mode = v;
    g_0212c4a0.w08.b.mode = g_0212c4a0.w10.b.mode;
}

// ---------------------------------------------------------------- 0x0202688c
// rom: 0x0202688c Msg_DrawBox
// Draws a filled box of w x h tiles at (x0, y0) into the HUD's tile map. The border goes around it, one tile
// outside; its right and bottom sides are the left and top tiles flipped.
void Msg_DrawBox(int x0, int y0, int w, int h)
{
    struct Box {
        static void fill(int x0, int y0, int w, int h)
        {
            int endY = y0 + h;
            int row;
            int endX;
            int y;
            y = y0;
            row = y0;
            if (y < endY) {
                endX = x0 + w;
                do {
                    u16* rowTiles = (u16*)TILE(gHud.drawBank) + row * HUD_MAP_WIDTH;
                    int x = x0;
                    if (x < endX) {
                        do {
                            rowTiles[x] = BOX_TILE_FILL;
                            x = (u16)(x + 1);
                        } while (x < endX);
                    }
                    y = (u16)(y + 1);
                    row = y;
                } while (y < endY);
            }
        }
        // Moves x0 to the box's end and returns where it was.
        static int drawTopAndBottom(int& x0, int y0, int w, int h)
        {
            int startX = x0;
            int endX = x0 + w;
            u16* top = (u16*)TILE(gHud.drawBank) + (y0 - 1) * HUD_MAP_WIDTH + x0;
            u16* bottom = top + ((h + 1) << 5);
            if (x0 < endX && x0 < endX) {
                do {
                    *top = BOX_TILE_TOP;
                    top++;
                    *bottom = BOX_TILE_TOP | TILE_FLIP_Y;
                    bottom++;
                    x0 = (u16)(x0 + 1);
                } while (x0 < endX);
            }
            return startX;
        }
        static void drawSides(int& x0, int y0, int w, int endY)
        {
            u16* right;
            u16* left;
            int y;
            y = y0;
            left = (u16*)TILE(gHud.drawBank) + y0 * HUD_MAP_WIDTH + (x0 - 1);
            right = left + w + 1;
            if (y < endY)
                do {
                    *left = BOX_TILE_LEFT;
                    left += HUD_MAP_WIDTH;
                    *right = BOX_TILE_LEFT | TILE_FLIP_X;
                    right += HUD_MAP_WIDTH;
                    y = (u16)(y + 1);
                } while (y < endY);
        }
        static void putTile(int x, int y, u16 tile)
        {
            ((u16*)TILE(gHud.drawBank) + x)[(y * 256) / 8] = tile;
        }
    };
    int endY;
    int startX;
    Box::fill(x0, y0, w, h);
    endY = y0 + h;
    startX = Box::drawTopAndBottom(x0, y0, w, h);
    Box::drawSides(startX, y0, w, endY);
    Box::putTile(startX - 1, y0 - 1, BOX_TILE_CORNER);
    Box::putTile(startX + w, y0 - 1, BOX_TILE_CORNER | TILE_FLIP_X);
    Box::putTile(startX - 1, (int)((u32)y0 + (u32)h), BOX_TILE_CORNER | TILE_FLIP_Y);
    Box::putTile(startX + w, (int)((u32)y0 + (u32)h), BOX_TILE_CORNER | TILE_FLIP_X | TILE_FLIP_Y);
}

// ---------------------------------------------------------------- 0x02026a34
// rom: 0x02026a34 Msg_WindowStep
void Msg_WindowStep(void)
{
    if (!((g_0212c584[g_0212c504] & 0x400) && (u8)(g_0217d384 & 0x7f) == 0 && g_0212c5bc.f11 == 0 &&
          g_0212c7c8.f6E < 2 && g_0212c618.f00 == 1)) {
        g_0212c618.f05 = 0;
        g_0212c618.f04 = 1 << (g_0212c618.f03 ^ 1);
        g_0212c75c.f66 = 0;
        g_0212c75c.f00 &= 0xbfff;
        func_02015b10(0, TILE(g_0212c618.f03) + 0x140, 0x280);
        Tiny_14_02026774();
        return;
    }
    Main* g = &g_0212c618;
    u8 s = g->f05;
    switch (s) {
    case 1:
    case 2:
        g->f05 = s + 1;
        break;
    case 3:
    case 4:
        Msg_DrawBox(0xb, 6, 8, 8);
        Msg_DrawFrame();
        Msg_DrawDigits();
        Tiny_14_02026774();
        g->f05++;
        break;
    case 5:
        EntA_Sweep();
        g->f05++;
        break;
    }
    u8 v = g_0212c830[g_0212c504];
    if (g_0212c618.f0A != v) {
        g_0212c618.f0A = v;
        g_0212c618.dirty = 1;
    }
}

// ---------------------------------------------------------------- 0x02026b98
// rom: 0x02026b98 Msg_Update
#pragma push
#pragma opt_dead_assignments off
#pragma opt_lifetimes off
#pragma opt_common_subs off
void Msg_Update(void)
{
    int idle;
    if (g_0212c618.f00 == 0) {
        if (g_0212c618.f05 != 0) {
            Msg_WindowStep();
        } else if (g_0212c618.f04 != 0 && (g_0212c618.f04 & (1 << g_0212c618.f03))) {
            Msg_SetMode(2);
            func_02015b10(0, TILE(g_0212c618.f03), 0x800);
            g_0212c618.f04 &= (u8)~(1 << g_0212c618.f03);
            g_0212c618.dirty = 1;
        }
    } else {
        Msg_UpdateLive();
        if (g_0212c618.f05 == 0) {
            if (g_0212c618.f04 != 0) {
                if (g_0212c618.f04 & (1 << g_0212c618.f03)) {
                    func_02015b10(0, TILE(g_0212c618.f03) + 0x140, 0x280);
                    g_0212c618.f04 = 0;
                    g_0212c618.dirty = 1;
                }
            } else {
                // Never read; the ROM keeps the first half of the test
                if ((u8)(g_0217d384 & 0x7f) == 0 && g_0212c5bc.f11 == 0)
                    idle = 1;
            }
        } else {
            Msg_WindowStep();
        }
        Msg_Swap();
    }
    Msg_PushIndex(*(u8*)REGW(0x0212c4c8, 0x0212c4a8, 0x0212c588));
}
#pragma pop
// ---------------------------------------------------------------- 0x02026cac
// rom: 0x02026cac Msg_PlayCursor
void Msg_PlayCursor(void)
{
    if ((g_0212c594 & 0x3F) == 0 && g_0212c5bc.f11 == 0) {
        if (g_0212c618.f08 <= 16)
        a5_sound(0x25);
    }
}

// ---------------------------------------------------------------- 0x02026cf4
// rom: 0x02026cf4 Msg_HasActive
u32 Msg_HasActive(void)
{
    u8 i;
    u32 r = 0;
    for (i = 0; i < g_0212c7c8.cnt; i++) {
        u8 v = En_table[i].body->f45;
        if (v != 0 && v <= 0x10) {
            if ((u32)func_020867cc() > g_0212c7c8.cur)
                r = 1;
        }
    }
    return r;
}
// rom: 0x02026d6c func_02026d6c
extern "C" int func_02026d6c(void)
{
    if (Msg_HasActive()) {
        if (((u8*)&g_0212c7c8)[0x51] == 0) {
            ((u8*)&g_0212c7c8)[0x51] = 1;
            func_02049f38(0x4b4);
            g_0217d36c.f10 = (u16)func_020867cc();
        }
    } else {
        ((u8*)&g_0212c7c8)[0x51] = 0;
    }
    return Mode2_PickPalette();
}

// ---------------------------------------------------------------- 0x02026dd4
// rom: 0x02026dd4 Msg_SyncPalette
void Msg_SyncPalette(void)
{
    u32 v = (u32)(g_0212c53c->f3E << 28) >> 30;
    void* d;
    if (g_0212c618.f07 == v)
        return;
    g_0212c618.f07 = v;
    d = ((void* (*)(void*, u32))_ZN11GameContext7getDataEj)(GetGlobalContext(), data_020f2530[g_0212c618.f07]);
    L_020845b0((void*)0x06014200, (u8*)d + data_020f2524[g_0212c618.f07], 0x180);
}

// ---------------------------------------------------------------- 0x02026e4c
// rom: 0x02026e4c Msg_UpdateLive
// Updates the HUD for this frame: the rupee gain or loss shown above the total, the total itself, the hearts
// and the item icons (the second character's too when playing alone). Also gives each player who has four
// rupee shards the message and effect for them, once their shardTimer runs out.
void Msg_UpdateLive(void)
{
    u16 timer;

    g_0212c618.dirty = 1;
    // A loss is shown first; a gain made meanwhile takes its place when it ends.
    timer = g_0212c618.lossTimer;
    if (timer != 0) {
        if (timer == 1) {
            g_0212c618.lossTimer = 0;
            g_0212c618.rupeeChange = 0;
            g_0212c618.rupeesLost = 0;
            if (g_0212c618.gainTimer != 0)
                g_0212c618.rupeeChange = g_0212c618.rupeesGained;
            g_0212c618.dirty = 1;
        } else if (g_0212c5bc.paused == 0) {
            g_0212c618.lossTimer = timer - 1;
        }
    } else {
        timer = g_0212c618.gainTimer;
        if (timer != 0) {
            if (timer == 1) {
                g_0212c618.gainTimer = 0;
                g_0212c618.rupeeChange = 0;
                g_0212c618.rupeesGained = 0;
                g_0212c618.dirty = 1;
            } else if (g_0212c5bc.paused == 0) {
                g_0212c618.gainTimer = timer - 1;
            }
        }
    }

    Msg_SyncPalette();
    Msg_TweenHp();                            // counts the rupee total up or down
    Msg_SetIndex(g_0212c82c[g_0212c504]);     // heart containers, and health moving by one
    {
        u8 item = ((u8*)g_0212c53c)[0x1c];
        if (g_0212c618.item != item) {
            g_0212c618.item = item;
            g_0212c618.itemFlag = ((u8*)g_0212c53c)[0x0f] & PLAYER_ITEM_FLAG;
            Msg_SetPalA();
            Msg_DrawIconA();
            g_0212c618.dirty = 1;
        }
    }
    {
        u8 flag = ((u8*)g_0212c53c)[0x0f] & PLAYER_ITEM_FLAG;
        if (flag != g_0212c618.itemFlag) {
            g_0212c618.itemFlag = flag;
            Msg_SetPalA();
        }
    }

    if (((int (*)(void*))_Z11Game_IsBusyv)(GetGlobalContext()) == 0) {
        Cf44* second = (Cf44*)&En_table[1];   // 0x0212CF44: the second player record
        u8 value = second->f1C;
        if (g_0212c618.secondItem != value) {
            g_0212c618.secondItem = value;
            g_0212c618.secondItemFlag = second->f0F & PLAYER_ITEM_FLAG;
            Msg_SetPalB();
            Msg_DrawIconB();
            g_0212c618.dirty = 1;
        }
        value = second->f0F & PLAYER_ITEM_FLAG;
        if (value != g_0212c618.secondItemFlag) {
            g_0212c618.secondItemFlag = value;
            Msg_SetPalB();
        }
    }

    Msg_PlayCursor();                         // low health beep
    if (((int (*)(void*))_Z11Game_IsBusyv)(GetGlobalContext())) {
        s8 i;
        for (i = 0; i < g_0212c7c8.cnt; i++) {
            // 0x68: rupeeShards
            if (g_0212c618.shardTimer[i] == 0 && ((u8*)&g_0212c7c8)[i + 0x68] >= RUPEE_SHARDS_PER_REWARD) {
                Actor* body = En_table[i].body;
                func_02076a20(body, EFFECT_RUPEE_SHARDS_COMPLETE, 0);
                func_02049f38(MSG_RUPEE_SHARDS_COMPLETE);
                g_0217d36c.player = (u16)(body->f0A + 1);
                g_0217d36c.amount = RUPEE_SHARD_REWARD;
            }
            g_0212c618.shardTimer[i]--;
        }
    } else {
        // Playing alone, both characters share the first player's shards.
        if (g_0212c618.shardTimer[0] == 0 && g_0212c7c8.rupeeShards >= RUPEE_SHARDS_PER_REWARD) {
            Actor* first = En_table[0].body;
            Actor* second = En_table[1].body;
            func_02076a20(first, EFFECT_RUPEE_SHARDS_COMPLETE, 0);
            func_02076a20(second, EFFECT_RUPEE_SHARDS_COMPLETE, 0);
            func_02049f38(MSG_RUPEE_SHARDS_COMPLETE);
            g_0217d36c.player = (u16)(first->f0A + 1);
            g_0217d36c.amount = RUPEE_SHARD_REWARD;
        }
        g_0212c618.shardTimer[0]--;
    }
}

// ---------------------------------------------------------------- 0x0202712c
// rom: 0x0202712c Msg_TweenHp
void Msg_TweenHp(void)
{
    u8 r = g_0212c7c8.f24 & 0x7f;
    if (g_0212c618.f0D != r) {
        g_0212c618.f0D = r;
        g_0212c618.dirty = 1;
    }
    u32 cur = g_0212c7c8.cur;
    s32 d = func_02029a44(cur - g_0212c618.f10);
    if (d == 0)
        return;
    if (d > 1000) {
        if (g_0212c618.f10 < cur) g_0212c618.f10 += 1000;
        else g_0212c618.f10 -= 1000;
    } else if (d > 100) {
        if (g_0212c618.f10 < cur) g_0212c618.f10 += 100;
        else g_0212c618.f10 -= 100;
    } else if (d > 10) {
        if (g_0212c618.f10 < cur) g_0212c618.f10 += 10;
        else g_0212c618.f10 -= 10;
    } else {
        g_0212c618.f10 = cur;
    }
    g_0212c618.dirty = 1;
}

// ---------------------------------------------------------------- 0x020271f4
// rom: 0x020271f4 Msg_SetIndex
void Msg_SetIndex(u8 v)
{
    if (g_0212c5bc.f00 & 3)
        return;
    g_0212c618.f09 = v;
    int t;
    if (((int (*)(void*))_Z11Game_IsBusyv)(GetGlobalContext()) || (En_table[0].f3C == 0 && En_table[1].f3C == 0))
        t = g_0212c53c->body->f45;
    else
        t = 0;
    int cur = g_0212c618.f08;
    if (cur == t)
        return;
    g_0212c618.dirty = 1;
    if (cur < t) {
        g_0212c618.f08 = cur + 1;
        if ((g_0212c618.f08 & 7) == 0)
            a5_sound(7);
    } else {
        g_0212c618.f08 = cur - 1;
    }
}
extern "C" void func_020272a8(void)
{
    Msg_DrawNumber();
    Msg_DrawGauge();
    Msg_DrawBars();
    if (g_0212c618.f05 == 0)
        return;
    Msg_DrawFrame();
    Msg_DrawBarIcons();
}

// ---------------------------------------------------------------- 0x020272d8
// rom: 0x020272d8 Msg_Swap
void Msg_Swap(void)
{
    if (g_0212c618.dirty) {
        func_020272a8();
        g_0212c618.f0B = 1 << g_0212c618.f03;
        return;
    }
    u8 b = g_0212c618.f0B;
    switch (b & 3) {
    default:
    case 0:
    case 3:
        return;
    case 1:
    case 2:
        if (b & (1 << g_0212c618.f03))
            return;
        func_020272a8();
        g_0212c618.f0B |= (u8)(1 << g_0212c618.f03);
        return;
    }
}

// ---------------------------------------------------------------- 0x02027360
// rom: 0x02027360 Msg_DrawColumn
void Msg_DrawColumn(u16* p, u32 n, u8 count, u16 attr)
{
    while (count != 0) {
        u32 d = n % 10;
        n = n / 10;
        p[0] = (d + 0x20) | attr;
        p[0x20] = (d + 0x40) | attr;
        count--;
        p--;
    }
}

// ---------------------------------------------------------------- 0x020273c0
// rom: 0x020273c0 Msg_DrawNumber
void Msg_DrawNumber(void)
{
    u32 n = g_0212c618.f10;
    if (n >= 99999)
        n = 99999;
    u8 digits;
    if (n < 1000)
        digits = 3;
    else {
        digits = 4;
        if (n >= 10000)
            digits = 5;
    }
    u16* q = (u16*)TILE(g_0212c618.f03) + 0x2d8;
    q[0] = 0;
    q[0x20] = 0;
    q[1] = 0;
    q[0x21] = 0;
    u16* p = (u16*)TILE(g_0212c618.f03) + (0x1d - digits) + 0x2c0;
    u16 c = g_0212c618.f0D == 0 ? 0x201c : ((u16*)data_020cf810)[(int)g_0212c4a0.f04 / 8];
    p[0] = c++;
    p[1] = c++;
    p[0x20] = c++;
    p[0x21] = c;
    Msg_DrawColumn((u16*)(TILE(g_0212c618.f03) + 0x5bc), n, digits, 0x3000);
}

// ---------------------------------------------------------------- 0x020274d0
// rom: 0x020274d0 Msg_DrawGauge
void Msg_DrawGauge(void)
{
    u8 b = g_0212c5bc.f11;
    if (b != 0 && (b & 3) == g_0212c504) {
        void* m = &g_02171c84;
        if (func_020a1d08(m)) {
            s32 x0, y0, x1, y1;
            func_020a1c60(m, &x0, &y0, &x1, &y1);
            if (y0 + y1 >= 20)
                return;
        }
    }
    u16* p = (u16*)(TILE(g_0212c618.f03) + 0x534);
    int z = 0;
    for (u16 i = 0; i < 6; i++, p++) {
        p[0] = z;
        p[0x20] = z;
    }
    s32 v = g_0212c618.f14;
    if (v == 0)
        return;
    u16 attr = v >= 0 ? 0x1000 : z;
    if (v < 0)
        v = -v;
    if (v > 9999)
        v = 9999;
    int d;
    if (v < 10)
        d = 1;
    else if (v < 100)
        d = 2;
    else {
        d = 3;
        if (v >= 1000)
            d = 4;
    }
    Msg_DrawColumn((u16*)(TILE(g_0212c618.f03) + 0x53c), v, d, attr);
    u16* q = (u16*)TILE(g_0212c618.f03) + (0x1e - d) + 0x280;
    if ((s32)g_0212c618.f14 > 0) {
        q[0] = 0x1030;
        q[0x20] = 0x1050;
    } else {
        q[0] = 0x31;
        q[0x20] = 0x51;
    }
}

// ---------------------------------------------------------------- 0x0202765c
// rom: 0x0202765c Msg_DrawBars
void Msg_DrawBars(void)
{
    u8* base = TILE(g_0212c618.f03);
    u16 i;
    u16* row = (u16*)(base + 0x42);
    s16 level = g_0212c618.f08;
    for (i = 0; i < g_0212c618.f09; i++) {
        u16 col = i % 10;
        if (level > 8) {
            row[col] = 0x10;
            row[col + 0x20] = 0x16;
        } else if (level > 0) {
            row[col] = (level == 1) ? 0x13 : 0x14 - level / 2;
            row[col + 0x20] = 0x16;
        } else {
            row[col] = 0x14;
            row[col + 0x20] = 0x16;
        }
        level = level - 8;
        if (level < 0) level = 0;
        if (i == 9) row = (u16*)(base + 0x82);
    }
    u8* t = TILE(g_0212c618.f03);
    *(u16*)(t + 0x40) = 0x15;
    if (g_0212c618.f09 > 10) *(u16*)(t + 0x80) = 0x15;
}
// rom: 0x02027778 func_02027778
extern "C" void func_02027778(void)
{
}

// ---------------------------------------------------------------- 0x0202777c
// rom: 0x0202777c Msg_BlitIcon
void Msg_BlitIcon(const u8* idx)
{
    u16* p = (u16*)(TILE(g_0212c618.f03) + 0x1a8);
    u8 n = 4;
    do {
        const u16* s = &data_020cf842[0][0] + *idx++ * 6;
        p[0] = s[0];
        p[1] = s[1];
        p[2] = s[2];
        p[0x20] = s[3];
        p[0x21] = s[4];
        p[0x22] = s[5];
        p += 0x40;
    } while (--n);
}

// ---------------------------------------------------------------- 0x02027800
// rom: 0x02027800 Msg_DrawFrame
#pragma opt_propagation off
void Msg_DrawFrame(void)
{
    u8* base = TILE(g_0212c618.f03);
    const u16* t = data_020cf85a;
    u16* p = (u16*)(base + 0x168);
    p[0] = t[0];
    p[1] = t[1];
    p[2] = t[2];
    p = (u16*)(base + 0x3a8);
    p[0] = t[3];
    p[1] = t[4];
    p[2] = t[5];
    u8 v = g_0212c618.f0A;
    Msg_BlitIcon(data_020cf82d + (v <= 4 ? v * 4 : 0x10));
    g_0212c618.dirty = 1;
}
#pragma opt_propagation reset

// ---------------------------------------------------------------- 0x02027894
// rom: 0x02027894 Msg_DrawDigits
void Msg_DrawDigits(void)
{
    u16* base = (u16*)(TILE(g_0212c618.f03) + 8);
    const u16* t = &data_020cf868[0][0];
    for (u8 i = 0; i < 9; i++) {
        u16* p = base + ((i + 5) << 8) / 8;
        p[0] = t[0];
        p[1] = t[1];
        p[2] = t[2];
        p[3] = t[3];
        p[4] = t[4];
        p[5] = t[5];
        t += 6;
    }
    g_0212c618.dirty = 1;
}

// ---------------------------------------------------------------- 0x02027930
// rom: 0x02027930 Msg_DrawBarIcons
struct F3EBits { u8 a : 2; u8 b : 2; u8 c : 2; u8 d : 2; };
void Msg_DrawBarIcons(void)
{
    Msg_SetTile((u16*)(TILE(g_0212c618.f03) + 0x18e), ((F3EBits*)&g_0212c53c->f3E)->a, 0x2e);
    Msg_SetTile((u16*)(TILE(g_0212c618.f03) + 0x24e), ((F3EBits*)&g_0212c53c->f3E)->b, 0x102d);
    Msg_SetTile((u16*)(TILE(g_0212c618.f03) + 0x30e), ((F3EBits*)&g_0212c53c->f3E)->c, 0x202c);
}

// The 4-byte message slot at 0x02134AA8 (and the four-slot run at 0x02134AD4).  Typed rather
// than reached as u8* arithmetic: on the byte-pointer spelling both loops are a pure register tie
// against the ROM, and on the struct pointer they are byte-exact.
struct MsgSlot {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad3;
};

// 0x0212C9A8.  The two words at +4 and +8 have to be words: stored as bytes they do not fuse
// into the ROM's stmib, which costs one word.
struct MsgBank {
    u8  b0;
    u8  b1;
    u8  pad2[2];
    u32 w4;
    u32 w8;
    u16 wC;
    u8  padE[2];
};

// rom: 0x020279d0 Msg_SetTile
void Msg_SetTile(u16* p, u8 v, u16 attr)
{
    switch (v) {
    case 0: p[0] = 0x0C; p[1] = 0x0C; break;
    case 1: p[0] = attr;  p[1] = 0x0C; break;
    default: p[0] = attr; p[1] = attr; break;
    }
}

// ---------------------------------------------------------------- 0x02027a10
// rom: 0x02027a10 Msg_SetPalA
void Msg_SetPalA(void)
{
    Main* g = &g_0212c618;
    u8 i = g->f0C;
    if (i == 7)
        i = (g->f0E == 2) ? 4 : 7;
    g_0212c4a0.w0C.b.pal = g_020cf81c[i];
}

// ---------------------------------------------------------------- 0x02027a64
// rom: 0x02027a64 Msg_SetPalB
void Msg_SetPalB(void)
{
    Main* g = &g_0212c618;
    u8 i = g->f2C;
    if (i == 7)
        i = (g->f2D == 2) ? 4 : 7;
    g_0212c4a0.w14.b.pal = g_020cf81c[i];
}

// ---------------------------------------------------------------- 0x02027ab8
// rom: 0x02027ab8 Msg_DrawIconA
void Msg_DrawIconA(void)
{
    if (g_0212c618.f0C == 0)
        return;
    int f = g_0212c7c8.f8E == 1 || g_0212c7c8.f8E == 4;
    void* d;
    if (f)
        d = ((void* (*)(void*, u32))_ZN11GameContext7getDataEj)(GetGlobalContext(), 0x287);
    else
        d = ((void* (*)(void*, u32))_ZN11GameContext7getDataEj)(GetGlobalContext(), 0xa1);
    L_020845b0((void*)0x06405d00, (u8*)d + *((u32**)data_020f253c)[g_0212c618.f0C], 0x80);
}

// ---------------------------------------------------------------- 0x02027b44
// rom: 0x02027b44 Msg_DrawIconB
void Msg_DrawIconB(void)
{
    if (g_0212c618.f2C == 0)
        return;
    int f = g_0212c7c8.f8E == 1 || g_0212c7c8.f8E == 4;
    void* d;
    if (f)
        d = ((void* (*)(void*, u32))_ZN11GameContext7getDataEj)(GetGlobalContext(), 0x287);
    else
        d = ((void* (*)(void*, u32))_ZN11GameContext7getDataEj)(GetGlobalContext(), 0xa1);
    L_020845b0((void*)0x06405d80, (u8*)d + *((u32**)data_020f253c)[g_0212c618.f2C], 0x80);
}

// ---------------------------------------------------------------- 0x02027bd0
// rom: 0x02027bd0 Msg_Collect
void Msg_Collect(void)
{
    u8* ctx = (u8*)GetGlobalContext();
    u8* wm = (u8*)WmManager_instance();
    if (((int (*)(void*))_Z11Game_IsBusyv)(ctx) == 0) {
        if (wm[1] == 0)
            ((void (*)(void*, int))Cls_0211c6e0_config)(ctx + 0x1f8, wm[0]);
        else
            ((void (*)(void*, int))Cls_0211c6e0_config)(ctx + 0x1f8, -1);
        if (!(g_0212c58c[0] & 0x400))
            return;
        if ((u8)(g_0217d384 & 0x7f) == 0 && g_0212c5bc.f14 == 0 && g_0212c5bc.f11 == 0 &&
            g_0212ceec[wm[0] * 0x94] == 0) {
            if (((int (*)(void*, int))Cls_0211c6e0_takeFrame)(ctx + 0x1f8, wm[0]))
                a5_sound(0x232);
        }
        return;
    }
    for (int i = 0; i < g_0212c7c8.cnt; i++) {
        if ((g_0212c58c[i] & 0x400) && !(g_0212c584[i] & 0x1000) && g_0212c5bc.f14 == 0 &&
            g_0212c5bc.f11 == 0 && En_table[i].f3C == 0) {
            if (((int (*)(void*, int))Cls_0211c6e0_takeFrame)(ctx + 0x1f8, i))
                a5_sound(0x232);
        }
    }
    ((void (*)(void*, int))Cls_0211c6e0_config)(ctx + 0x1f8, 0);
}

// ---------------------------------------------------------------- 0x02027d44
// rom: 0x02027d44 Msg_PushIndex
void Msg_PushIndex(u8 v)
{
    void* ctx = GetGlobalContext();
    func_02093b5c();
    Msg_Collect();
    g_0212c4a0.f04 = (g_0212c4a0.f04 + 1) % 48;
    func_0209e788((u8*)ctx + 0x1F8, 0, g_0212c618.f0C);
    func_0209e788((u8*)ctx + 0x1F8, 1, g_0212c618.f2C);
    func_0209e26c((u8*)ctx + 0x1F8, v);
}

// ---------------------------------------------------------------- 0x02027dc4
// rom: 0x02027dc4 Msg_ClearCounters
void Msg_ClearCounters(void)
{
    MsgSlot* p = (MsgSlot*)g_02134aa8;
    do {
        p->b0 = 0xFF;
        p->b1 = 0xFF;
        p->b2 = 0;
        p++;
    } while (p < (MsgSlot*)g_02134ae8);
    MsgSlot* q = (MsgSlot*)g_02134ad4;
    do {
        q->b1 = 0;
        q->b0 = 0;
        q++;
    } while (q < (MsgSlot*)g_02134ae4);
}

// ---------------------------------------------------------------- 0x02027e1c
// rom: 0x02027e1c Msg_Lookup
u16 Msg_Lookup(int id, u8* t, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        s16* e = (s16*)(t + i * 12);
        if (id == e[0]) {
            u8 m = g_0212c7c8.f8E;
            if (m == 1)
                return e[1];
            if (m == 2)
                return e[2];
            if (m == 3)
                return e[3];
            if (m == 4)
                return e[4];
            if (m == 5)
                return e[5];
            return;
        }
    }
}

// ---------------------------------------------------------------- 0x02027e9c
// rom: 0x02027e9c Msg_PushRow
void Msg_PushRow(u8* p, u8 a, u8 n)
{
    do {
        p[0]++;
        p[1] = a;
        p[2] = n;
        p += 4;
    } while (--n);
}

// ---------------------------------------------------------------- 0x02027ec4
// rom: 0x02027ec4 Msg_Select
// Reuse the slot run already showing message `id` (Msg_PushRow bumps its use counts) and return
// its index.  Otherwise claim the first run of `count` free slots, upload the message's tiles from
// row `row` of its text graphic and return the slot index (text 0x74 always lands in slot 12).
// The table word packs text id (low 24 bits), slot count (bits 24-27) and source row (28-31).
// `row` must be a word: as a byte the two field extractions get interleaved.
s32 Msg_Select(u8 id)
{
    u8 count;
    u32 row;
    u32 info;
    u16 text;
    u8 slot;
    void* data;
    MsgSlot* p = (MsgSlot*)g_02134aa8;
    u8 i = 0;
    do {
        if (p->b1 == id) {
            Msg_PushRow((u8*)p, id, p->b2);
            return i;
        }
        i++;
        p++;
    } while (p < (MsgSlot*)g_02134ae8);

    info = ((u32*)data_020dd8ec)[id];
    count = (info >> 24) & 0xf;
    row = (info >> 28) & 0xf;
    slot = 0;
    p = (MsgSlot*)g_02134aa8;
    do {
        if (p->b0 == 0) {
            u8 j;
            for (j = 0; j < count; j++) {
                if (p[j].b0 != 0)
                    break;
            }
            if (j == count) {
                Msg_PushRow((u8*)p, id, count);
                text = Msg_Lookup((u16)(info & 0xffffff), (u8*)data_020cf8d4, 6);
                data = ((void* (*)(void*, u32))_ZN11GameContext7getDataEj)(GetGlobalContext(), text);
                if (text == 0x74)
                    slot = 12;
                a5_2029c60((u8*)data + row * 32, slot + 0x10, count);
                return slot;
            }
        }
        slot++;
        p++;
    } while (p < (MsgSlot*)g_02134ae8);
    return 0;
}

// ---------------------------------------------------------------- 0x02027fe8
// rom: 0x02027fe8 Msg_AgeAll
void Msg_AgeAll(u8 id)
{
    MsgSlot* p = (MsgSlot*)g_02134aa8;
    do {
        if (p->b1 == id) {
            if (p->b0 != 0)
                p->b0 = p->b0 - 1;
        }
        p++;
    } while (p < (MsgSlot*)g_02134ae8);
}

// ---------------------------------------------------------------- 0x02028024
// rom: 0x02028024 Msg_ResetAll
void Msg_ResetAll(void)
{
    MIi_CpuClear16(0, (u16*)REGW(0x0212c9a8, 0x0212c988, 0x0212ca68), 0x148);
    func_020280ac(0);
    func_0204ed00();
    g_0212c544 = 0;
    g_0212c530 = 0;
}
extern "C" void Calls_fn_02028068(u8 bank)
{
    Msg_ClearBank(bank);
    func_0204edc4();
}

// ---------------------------------------------------------------- 0x02028078
// rom: 0x02028078 Msg_ClearBank
u32 Msg_ClearBank(u8 v)
{
    g_0212c9a8[0] = v;
    g_0212c9a8[1] = 0;
    *(u32*)(g_0212c9a8 + 4) = 1;
    *(u32*)(g_0212c9a8 + 8) = 0;
    *(u16*)(g_0212c9a8 + 0xc) = 0;
    return 1;
}
}
