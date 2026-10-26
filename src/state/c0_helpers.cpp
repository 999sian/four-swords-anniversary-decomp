// Shared screen-object / display-list helpers of the state machine (cluster 0x0209CA38..0x0209CEE4).
// These build the per-screen tilemaps: each one loads a tile set into the display-list arena and
// then maps two character ranges into it. The first parameter of every helper is the destination
// object slot id (the value passed to Gfx2_0).
// rom: 0x0209ca38 Gfx_LoadTileSet
// rom: 0x0209cab0 Gfx_LoadTileSetB
// rom: 0x0209caf0 MapRange6E
// rom: 0x0209cb40 MapRange70
// rom: 0x0209cb90 MapRange72
// rom: 0x0209cbe0 MapRange74
// rom: 0x0209cc30 MapRange76
// rom: 0x0209cc80 MapMode7B
// rom: 0x0209cd18 MapMode7C
// rom: 0x0209cdb0 MapMode7D
// rom: 0x0209cee4 Gfx_BuildText
// rom: 0x0209cf68 Panel_Reset
// rom: 0x0209cf78 Panel_Set
// rom: 0x0209cf88 Panel_Get
// rom: 0x0209cf98 Panel_Build
// rom: 0x0209d128 func_0209d128
// rom: 0x0209d690 Obj_Free
// rom: 0x0209d714 Obj_FreeGfx
// rom: 0x0209ce48 Dl_MakeCmd
// rom: 0x0209ce7c Dl_MakeCmdEx
// rom: 0x0209ceb8 Dl_MakeCmd80
#define EXTERN_C_DECL extern "C"

#include "state.h"
#include "../region.h"
#include "c0_oam.h"
extern "C" signed char gPanelValues[];

extern "C" void _Z9Main_FreePv(...);

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void _Z11Panel_Reseti(...);

extern "C" void _Z11Panel_BuildiiP8PanelCfgit(...);

extern "C" void NNS_G2dEntryOamManagerOam(...);


extern "C" void DC_FlushRange(...);

// tile-set loaders (previous TU, 0x0209B000..)
extern "C" int func_0209b078(int dst, int x, int y, int kind, int size, int a, int b); // Gfx_LoadA
extern "C" int func_0209b1e0(int dst, int x, int y, int kind, int size, int a, int b); // Gfx_LoadB
extern "C" int func_0209b3d8(int dst, int x, int y, int a, int b); // Gfx_MapB
extern "C" int func_0209b570(int dst, int x, int y); // Gfx_MapA
extern "C" int func_0209b680(int dst, int x, int y, int a, int b); // Gfx_MapC

// 0x0209CA38: load tile set at (x,y) of `size` cells into object `dst`, then map the two runs
// that surround it (base x-2 and x+6-size, mode 5/0x7e).
void Gfx_LoadTileSet(int x, int y, int size, int dst) {
 int n = func_0209b078(dst, x, y, 4, size, 8, 1);
    func_0209b570(dst, x - 2, y);
    func_0209b3d8(dst, x + 6 - n, y, 5, 0x7e);
}

// 0x0209CAB0: same, but only one run (kind 1, mode 3/0).
void Gfx_LoadTileSetB(int x, int y, int size, int dst) {
 func_0209b1e0(dst, x, y, 1, size, 3, 0);
}

// 0x0209CAF0..0x0209CC30: map a run of text/graphics. `flag` selects between the plain run
// (Gfx_MapA) and the boxed run (Gfx_MapB with a mode and opcode). Same body, different constants.
// rom: 0x0209caf0 MapRange6E
void MapRange6E(int chr, int len, int flag, int dst) {
    if (flag == 0) {
        func_0209b570(dst, chr, len);
    } else {
        func_0209b3d8(dst, chr, len, 1, 0x6e);
    }
}

// rom: 0x0209cb40 MapRange70
void MapRange70(int chr, int len, int flag, int dst) {
    if (flag == 0) {
        func_0209b570(dst, chr, len);
    } else {
        func_0209b3d8(dst, chr, len, 1, 0x70);
    }
}

// rom: 0x0209cb90 MapRange72
void MapRange72(int chr, int len, int flag, int dst) {
    if (flag == 0) {
        func_0209b570(dst, chr, len);
    } else {
        func_0209b3d8(dst, chr, len, 3, 0x72);
    }
}

// rom: 0x0209cbe0 MapRange74
void MapRange74(int chr, int len, int flag, int dst) {
    if (flag == 0) {
        func_0209b570(dst, chr, len);
    } else {
        func_0209b3d8(dst, chr, len, 3, 0x74);
    }
}

// rom: 0x0209cc30 MapRange76
void MapRange76(int chr, int len, int flag, int dst) {
    if (flag == 0) {
        func_0209b570(dst, chr, len);
    } else {
        func_0209b3d8(dst, chr, len, 4, 0x76);
    }
}

// 0x0209CC80..0x0209CE48: three more run mappers selected by a 4-way `mode` argument; mode 0
// does nothing, modes 1..3 pick the run width. The opcode in the last argument differs per family.
// rom: 0x0209cc80 MapMode7B
void MapMode7B(int chr, int len, int mode, int dst) {
    switch (mode) {
        case 0: break;
        case 1: func_0209b680(dst, chr, len, 4, 0x7b); break;
        case 2: func_0209b680(dst, chr, len, 3, 0x7b); break;
        case 3: func_0209b680(dst, chr, len, 5, 0x7b); break;
    }
}

// rom: 0x0209cd18 MapMode7C
void MapMode7C(int chr, int len, int mode, int dst) {
    switch (mode) {
        case 0: break;
        case 1: func_0209b680(dst, chr, len, 4, 0x7c); break;
        case 2: func_0209b680(dst, chr, len, 3, 0x7c); break;
        case 3: func_0209b680(dst, chr, len, 7, 0x7c); break;
    }
}

// rom: 0x0209cdb0 MapMode7D
void MapMode7D(int chr, int len, int mode, int dst) {
    switch (mode) {
        case 0: break;
        case 1: func_0209b680(dst, chr, len, 4, 0x7d); break;
        case 2: func_0209b680(dst, chr, len, 3, 0x7d); break;
        case 3: func_0209b680(dst, chr, len, 6, 0x7d); break;
    }
}

// ---- "m2d"-style command word builders (used by the manual / text panes) -------------------

// 0x0209CE48: word0 = extra | (flags & 0xff) | ((value << 23) >> 7); word1 = (attr | 0x400) |
// (size << 12); writes them to `out` (a 6-byte command) and returns 1.
// rom: 0x0209ce48 Dl_MakeCmd
extern "C" int Dl_MakeCmd(u32 value, u32 flags, u32 attr, u32 size, u32 extra, u8* out) {
    u32* p = (u32*)out;
    p[0] = extra | (flags & 0xff) | ((value << 23) >> 7);
    ((u16*)p)[2] = (attr | 0x400) | (size << 12);
    return 1;
}

// 0x0209CE7C: same, but the second halfword of the command is ORed in as well.
extern "C" int Dl_MakeCmdEx(u32 value, u32 flags, u32 attr, u32 size, u32 extra, u8* out, u32 extra2) {
    u32* p = (u32*)out;
    p[0] = extra | (flags & 0xff) | ((value << 23) >> 7) | extra2;
    ((u16*)p)[2] = (attr | 0x400) | (size << 12);
    return 1;
}

// 0x0209CEB8: fixed-size command with value 320 and attribute word 0x80004000.
extern "C" int Dl_MakeCmd80(u32 value, u32 flags, u32 size, u8* out) {
    return Dl_MakeCmd(value, flags, 320, size, 0x80004000, out);
}
// 0x0209CEE4: draw the current cell of a cell animation. Converts it to up to 4 OAM records at
// `dst`, translated by the {a0,a1} pair (a caller local at sp+0xc, passed by address), ticks the
// animation by `cb`, then gives each emitted record OBJ priority 1 (attr2 bits 10-11).
// The maker takes 7 arguments; the pair is NOT two extra stack arguments.
struct TextSrc { u8 pad0[0x30]; void* cell; };   // cell animation (SDK NNSG2dCellAnimation, inferred); +0x30 = current cell
extern "C" int  NNSi_G2dMakeCellToOams(u8* dst, int max, void* cell, void* mtx, int* trans, u16 affine, int dbl);  // 0x020C40A4
extern "C" void NNS_G2dTickCellAnimation(TextSrc* anim, int frames);                                                  // 0x020C4064

extern "C" int func_0209cee4(int a0, int a1, TextSrc* src, u8* dst, int cb) {
    int i, n;   // `i` first: it takes r4 (shared with the zero arguments), `n` r5
    int pair[2];
    pair[0] = a0;
    pair[1] = a1;
    n = NNSi_G2dMakeCellToOams(dst, 4, src->cell, 0, pair, 0, 0);
    NNS_G2dTickCellAnimation(src, cb);
    for (i = 0; i < n; i++) {
        u16* w = (u16*)(dst + i * 8 + 4);
        *w = (*w & ~0xc00) | 0x400;
    }
    return n;
}

// 0x0209CF68..0x0209CF98: a small byte-keyed table at 0x0217D1B4 shared by the screens.
extern "C" void func_020a2df4(int a, int b); // 0x020A2DF4
void Panel_Reset(int a) { func_020a2df4(a, 0); }
// rom: 0x0209cf78 Panel_Set
void Panel_Set(int i, int v) { gPanelValues[i] = v; }

// rom: 0x0209cf88 Panel_Get
int Panel_Get(int i) { return gPanelValues[i]; }

// 0x0209CF98: build a whole screen panel from a packed layout word. `cfg->flags` bit n selects
// the run at slot n; the panel occupies three rows starting at `base`.
struct PanelCfg { u32 flags; u32 f4; u32 f8; u32 f0c; };
extern "C" int func_0209b394(int dst, int chr, int len, int a, int b); // Gfx_FillB
extern "C" int func_0209b508(int a, int b, int c, int d, int e, u16 f); // Panel_Commit

void Panel_Build(int slot, int a1, PanelCfg* cfg, int base, u16 extra) {
    Gfx_LoadTileSet(21, base + 6, cfg->f0c, slot);
    func_0209b3d8(slot, 19, base + 4, 3, 0x78);
 func_0209b394(slot, 21, base + 5, 1, 0x55);
    Gfx_LoadTileSetB(22, base + 5, cfg->f8, slot);

    MapRange6E(8, base + 6, (cfg->flags << 27) >> 31, slot);
    MapRange70(10, base + 6, (cfg->flags << 26) >> 31, slot);
    int two = 2;
    MapRange72(two, base + 5, (cfg->flags << 25) >> 31, slot);
    MapRange74(13, base + 6, (cfg->flags << 24) >> 31, slot);
    MapRange76(15, base + 6, (cfg->flags << 23) >> 31, slot);
    MapMode7B(26, base + 4, (cfg->flags << 21) >> 30, slot);
    MapMode7C(27, base + 4, (cfg->flags << 19) >> 30, slot);
    MapMode7D(28, base + 4, (cfg->flags << 17) >> 30, slot);
    func_0209b508(a1, two, base + 4, 28, 4, extra);
}


// ---- screen-5 pane animation and deferred VRAM submission -------------------------------
extern "C" int Game_IsBusy(void); // 0x0208DE54
extern "C" void func_020a31ac(int index, void* state); // 0x020A31AC
extern "C" int func_0209b4c0(int dst, int mode, int x, int y, int width); // 0x0209B4C0
extern "C" void func_020c36fc(void* sub, void* oam, u16 count); // 0x020C36FC
extern "C" void Cache_Flush(const void* p, u32 n); // 0x020184B8
extern "C" void Vram_LoadScr(int bank, const void* src, u32 off, u32 n); // 0x0209DA7C

struct C0Pane {
    s32 dst;
    s32 off;
    u32 unk8;
    u32 stateIndex;
    u32 frame;
    u32 pulse;
};
extern "C" C0Pane g_0217D0EC[]; // g_sub+0x2eb0, four 24-byte pane descriptors
extern "C" C0Pane g_0217D104[]; // second pane descriptor

struct C0PaneState {
    u32 active : 1;
    u32 pulse : 1;
    u32 kind : 2;
    u32 d : 1, e : 1, f : 1, g : 1, h : 1, i : 2, j : 2, k : 2;
    int pad;
    int f8;
    int f12;
    u32 f16;
};

struct C0ObjTick {
    u32 id;
    s32 slot;
    u32 size;
    void* anim;
};

// 0x0209D128: update four animated panes, flush both screen maps, and queue them.
#pragma opt_lifetimes off
extern "C" int func_0209d128(int mode, int screen)
{
    u8* map2;
    int count;
    int idle;
    C0Pane* pane;
    long i;
    s32* slide;
    u8** work = (u8**)&g_work;
    ((C0RenderWork*)*work)->map = ((C0RenderSub*)g_sub)->map + 0xc;
    count = 0;
    idle = 0;
    map2 = ((C0RenderSub*)g_sub)->map2;
    GetGlobalContext();
    if (((int(*)(void))_Z11Game_IsBusyv)() == 0) idle = 1;
    for (i = 0; i < 4; i++) {
        pane = &((C0Pane*)(g_dl + 0xeb0))[i];
        C0PaneState* st = (C0PaneState*)(*work + 0x464 + i * 0x14);
        C0ObjTick* tick = (C0ObjTick*)(g_sub + 0x1e0 + pane->stateIndex * 16);
        ((void(*)(long, void*))func_020a31ac)(i, st);
        GetGlobalContext();
        if (((int(*)(void))_Z11Game_IsBusyv)() == 0) {
            if (i > 0) st->active = 0;
        }
        if (!st->active) {
            if ((&((s32*)g_sub)[i])[0x2f2c / 4] == 0)
                (&((s32*)g_sub)[i])[0x2f3c / 4] = 0xf0;
            (&((s32*)g_sub)[i])[0x2f28 / 4] = st->active;
            func_0209b4c0((int)((C0RenderWork*)*work)->map, 2, (int)(i * 4 + 4), 0x1c, 4);
            func_0209b4c0((int)(map2 + 0xc), 2, (int)(i * 4 + 4), 0x1c, 4);
            continue;
        }
        pane->stateIndex = st->kind;
        count++;
        int row = i * 4;
        u8* ps = g_sub + row;
        slide = (s32*)(ps + 0x2f28);
        if (((s32*)(ps + 0x2f28))[0] == 0) Panel_Reset(i);
        *slide = st->active;
        slide = (s32*)(ps + 0x2f3c);
        {
            s32 v = *slide;
            if (v > 0) {
                if (v > 0x40) *slide = v - 8;
                else if (v > 0x20) *slide = v - 4;
                else if (v > 0x10) *slide = v - 2;
                else if (v > 0) *slide = v - 1;
            }
        }
        if (mode == 0 && st->active) {
            if (idle)
                Panel_Build((int)((C0RenderWork*)*work)->map, (int)(((C0RenderSub*)g_sub)->map2 + 0xc), (PanelCfg*)st, row, 3);
            else
                Panel_Build((int)((C0RenderWork*)*work)->map, (int)(((C0RenderSub*)g_sub)->map2 + 0xc), (PanelCfg*)st, row, (u16)(st->kind + 5));
        }
        if (st->pulse) {
            pane->frame++;
            if (pane->frame % 30 == 0) pane->pulse++;
            if (!(pane->pulse & 1)) {
                int x = (pane->dst >> 12) + *slide - 12;
                int y = *(volatile s32*)&pane->off >> 12;
                int size = *(u16*)tick + 7;
                if (mode != 0 && i != 0) x += 0x20;
                else if (screen != 2) {
                    x -= 2;
                    y -= 6;
                    if (i > 0) size = 0xb;
                }
                int n80 = Dl_MakeCmd80(x, y, size, *work + 0x3e0);
                C0_EmitOam(work, n80);
            }
        }
        if (!idle) {
            u16 size = *(u16*)tick;
            int x = *slide + 17;
            int y = i * 32 + 33;
            int icon = i * 2 + 260;
            int kind = size + 7;
            if (screen != 2 && i > 0) kind = 11;
            int nCmd = Dl_MakeCmd(x, y, icon, kind, 0x4000, *work + 0x3e0);
            C0_EmitOam(work, nCmd);
        }
        if (screen == 2) {
            int x = *slide;
            s32 d = pane->dst;
            s32 y = *(volatile s32*)&pane->off;
            if (idle) x -= 6;
            d += x << 12;
            int n;
            { n = func_0209cee4(d, y, (TextSrc*)tick->anim, *work + 0x3e0, 0); }
            C0_EmitOam(work, n);
            if (idle) {
                ((void(*)(long, void*))func_020a31ac)(1, st);
                #pragma opt_propagation off
                C0Pane* secondary = (C0Pane*)REGW(0x0217d104, 0x0217d0e4, 0x0217d1c4);
                secondary->stateIndex = st->kind;
                int n2 = func_0209cee4(pane->dst + 0xa000, 0x30000, (TextSrc*)((C0ObjTick*)g_sub)[secondary->stateIndex + 0x1e].anim, *work + 0x3e0, 0);
                #pragma opt_propagation reset
                C0_EmitOam(work, n2);
            }
        }
    }
    if (screen == 2) {
        C0ObjTick* ticks = (C0ObjTick*)(g_sub + 0x1e0);
        int j;
        for (j = 0; j < 4; j++) {
            C0ObjTick* t = &ticks[j];
            NNS_G2dTickCellAnimation((TextSrc*)t->anim, t->size);
        }
    }
    DC_FlushRange(((C0RenderWork*)*work)->map, 0x600);
    Vram_LoadScr(1, ((C0RenderWork*)*work)->map, 0, 0x600);
    DC_FlushRange(map2 + 0xc, 0x600);
    Vram_LoadScr(2, map2 + 0xc, 0, 0x600);
    return count;
}
#pragma opt_lifetimes on
// ---- per-object-slot teardown (shared by every screen; the two functions live in the
// 0x0209D6xx range of the ROM but are declared in state.h and called from all clusters) ------
extern void Main_Free(void* p); // 0x0208E188

// 0x0209D690: free the four buffers of object slot `i` (each pair {buffer, parsed view}).
// rom: 0x0209d690 Obj_Free
extern "C" void* g_0217a2b8[][8];   // per-slot object buffers: four {ptr, size} pairs, 0x20 bytes

void Obj_Free(int i) {
    void** f = g_0217a2b8[i];
    if (f[0]) { Main_Free(f[0]); f[0] = 0; f[1] = 0; }
    if (f[2]) { Main_Free(f[2]); f[2] = 0; f[3] = 0; }
    if (f[4]) { Main_Free(f[4]); f[4] = 0; f[5] = 0; }
    if (f[6]) { Main_Free(f[6]); f[6] = 0; f[7] = 0; }
}

// 0x0209D714: the same for a raw gfx block pointer (called with &g_sub.a, i.e. g_sub+0x1C).
void Obj_FreeGfx(void* p) {
    void** f = (void**)p;
    if (f[0]) { Main_Free(f[0]); f[0] = 0; }
    if (f[2]) { Main_Free(f[2]); f[2] = 0; }
    if (f[4]) { Main_Free(f[4]); f[4] = 0; }
    if (f[6]) { Main_Free(f[6]); f[6] = 0; f[7] = 0; }
    if (f[8]) { Main_Free(f[8]); f[8] = 0; }
}
