// Cluster 0x020A8198..0x020AB4C4 -- the Cls_02124b38 node family (see the header for the
// vtable map).  The 5 instances of the 80-byte dispatch table at 0x020DE7E4 select how one
// of the three pages of a 0x021350B0 slot record is blitted into VRAM; vf01 is the state
// machine that drives them, everything else is one of the three page painters or the
// save-stream (de)serialiser.
#define EXTERN_C_DECL extern "C"

#include "a3_class_02124b80.h"
#include "../region.h"
#include "mode_menu.h"
#include "a3_choice.h"
#include "a3_scroll.h"
#include "a3_file_menu.h"

#define REGW_DATA(addr) (REGW(addr, (addr) - 0x20, (addr) + 0xc0))

// const (x, y) tables: being const lets mwcc schedule their loads above the TileBlock stores.
struct W7Pair { s32 x, y; };
struct W7Idx6 { u8 v[3][2]; };

extern "C" u8 data_020de780[];

extern "C" void GetWirelessSession(...);

extern "C" void Game_MgrCheck(...);
extern "C" u32 L_02084600(u32);    // Rand_Spread (Thumb; odd lcf alias so the call links as blx)
struct A3Menu { u8 v[2][2]; };     // two menu entries: {highlighted, normal} scene ids
typedef volatile u32 vu32;

extern "C" const W7Idx6 data_020de7d0;
extern "C" void wifi_Enable(...);

extern "C" void func_020a8138(...);

extern "C" void func_020a8148(...);
extern "C" const W7Pair data_020de88c[];

extern "C" void func_020a8168(...);
extern "C" void data_020de890(...);

extern "C" const W7Pair data_020de854[];
extern "C" unsigned char _ZTV9LayerNode[];

extern "C" void Field_LeaveField(...);

extern "C" char data_02124af8[];
extern "C" void Node_ClearChild(...);
extern "C" void Field_IsBusy(...);

extern "C" const W7Idx6 data_020de798;
extern "C" const A3Menu data_020de784;

extern "C" const W7Idx6 data_020de7a0;
extern "C" const W7Idx6 data_020de7b0;

struct A3Pick4 { s8 v[12]; };                      // per cursor: the targets for up/down/left/right
extern "C" const A3Pick4 Picker4Table;
extern "C" void data_020de7a8(...);
extern "C" const W7Pair data_020de8bc[];

extern "C" const W7Pair data_020de864[];
extern "C" const u32 data_020de83c[];

extern "C" const W7Idx6 data_020de788;
extern "C" void func_020a8158(...);
extern "C" const s32 data_020de834[];

extern "C" void func_02015d0c(...);
extern "C" const W7Idx6 data_020de7c0;
extern "C" void Node_Scroll(...);

extern "C" void MI_CpuFill8(...);
extern "C" void Node_Sync2(...);
extern "C" void a5_sound(...);

extern "C" void func_0209b3d8(...);
extern "C" const W7Pair data_020de85c;
extern "C" const W7Pair data_020de84c[];
extern "C" void MIi_CpuCopyFast(...);
extern "C" const W7Pair data_020de914[];
extern "C" const W7Pair data_020de86c[];

extern "C" void Slot50_table(...);
extern "C" const W7Pair data_020de8fc[3];
extern "C" void data_020de8e8(...);
extern "C" const W7Pair data_020de8e4[];
extern "C" void func_0209b394(...);
struct Rec34 { u32 id; u32 f04; u32 dst; u32 f0c; s32 f10; u32 f14; u32 f18; u8 pad1c[8]; s16 f24; s16 f26; u8 pad28[0xc]; };
extern "C" Rec34 data_02124bb4[];
extern "C" void data_020de918(...);
extern "C" void data_020de870(...);

extern "C" void func_0209b508(...);
extern "C" const W7Pair data_020de92c[3];
extern "C" void data_020de790(...);
extern "C" void func_020ac308(...);
extern "C" u8 data_02124c50[];
extern "C" u8 g_namebase[0x800];
extern "C" const W7Pair data_020de87c[];

extern "C" void _Z11Panel_Reseti(...);
extern "C" void Vram_LayerFree(...);
extern "C" const W7Pair data_020de8cc[3];
extern "C" void func_020a8178(...);
extern "C" void func_0209b4c0(...);
extern "C" void _ZN11GameContext11getLanguageEv(...);
extern "C" const u32 data_020de844[];

extern "C" void DC_FlushRange(...);
extern "C" void _Z15Scene7_AddEntryP9SceneWorki(...);
extern "C" void data_020de848(...);
extern "C" void Node_Attach(...);
extern "C" const s32 data_020de840[];
extern "C" const u32 data_020de838[];
// The scene block at g_0217e6f0 holds g_layers at +0x43c; the ROM addresses layer fields from
// the scene base, so they are reached through A3Scene.
extern "C" char data_0217f1b4[];
struct A3Scene { u8 pad[0x43c]; TileBlock layer[24]; };
#define A3_SCENE (*(A3Scene*)g_0217e6f0)

// the picker node: +0x08 its page (whose +0x48 is the history stack), +0x54 the next node,
// +0x5b the cursor, +0x5d the state
extern "C" char data_0217f314[];
struct A3Stack { int n; int v[32]; };
struct A3Hist { u8 pad[0x48]; A3Stack hist; };
static inline void A3_Push(A3Stack* s, int v) { s->v[s->n++] = v; }
struct A3Sel { u8 pad00[8]; A3Hist* lay; u8 pad0c[0x48]; void* f54; u8 pad58[3]; s8 cur; u8 pad5c; u8 state; };
static inline void A3_BlitPicked(void)
{
    u32 k = data_020de844[0];
    Vram_Blit(&g_layers[4], data_020de864[0].x << 12, (data_020de864[0].y + data_020de834[0]) << 12, k, 1);
    Vram_Blit(data_0217f314, data_020de84c[0].x << 12, (data_020de84c[0].y + data_020de840[0]) << 12, k, 1);
}
extern "C" char data_0217fe14[], data_0217fe6c[];
#define M(t, o) (*(t*)((u8*)this + (o)))
#define CHILD ((LayerNode*)child[childCount])
#define ADD_ENTRY(n) ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, n)

// rom: 0x020a8198 Cls_02124b80::vf01
void Cls_02124b80::vf01()
{
    W7Idx6 idx = data_020de7d0;
    u32 i;
    s32 off;
    s8 prev;
    CHILD->vf01();
    switch (M(u8, 0x41)) {
    case 0:
        func_020a8138(this);
        M(u8, 0x41) = 5;
        func_02053258(0x834);
        break;
    case 1:
        func_020a8148(this);
        M(u8, 0x41) = 5;
        if (CHILD->kind != 1)
            func_02053258(0x834);
        break;
    case 5:
        *(vu32*)0x04001000 = (*(vu32*)0x04001000 & ~0x1f00) | 0x1f00;
        if (((int (*)(void*))Vram_LayerFree)(data_0217fe14) == 0x1000) {
            u32 k = data_020de83c[0];
            Vram_Blit(&g_layers[4], data_020de864[0].x << 12, data_020de864[0].y << 12, k, 2);
            Vram_Blit(data_0217f314, data_020de84c[0].x << 12, data_020de84c[0].y << 12, k, 2);
            M(u8, 0x41) = 6;
        }
        break;
    case 6:
        if (((int (*)(void*))Vram_LayerFree)(&g_layers[4]) == 0x1000) {
            M(u8, 0x41) = 10;
            if (func_020a76d0((int)this)) {
                M(u8, 0x41) = 0x1e;
                M(u8, 0x45) = 0xb4;
            }
        }
        break;
    case 10:
        if (CHILD->kind == 1)
            break;
        prev = M(s8, 0x40);
        switch (*(u16*)REGW_DATA(0x212c510)) {
        case 0x40:
            M(u8, 0x43) = 1;
            M(s8, 0x40) = prev - 1;
            break;
        case 0x80:
            M(u8, 0x43) = 1;
            M(s8, 0x40) = prev + 1;
            break;
        case 2:
            func_020a8168(this);
            a5_sound(0x44);
            M(u8, 0x41) = 0xf;
            break;
        case 1:
            a5_sound(0x3e);
            g_namebase[0x53d] = M(u8, 0x40);
            g_02171df8[4] = M(u8, 0x40);
            if (((int (*)(u8))func_020a7324)(M(u8, 0x40))) {
                off = M(s8, 0x40) * 0x30;
                M(u8, 0x43) = 1;
                Vram_Blit(data_0217fe14, 0, off << 12, data_020de838[0], 2);
                Vram_Blit(data_0217fe6c, 0, off << 12, data_020de838[0], 2);
                Vram_Blit(&g_layers[3], data_020de914[M(s8, 0x40)].x << 12, (data_020de914[M(s8, 0x40)].y - off) << 12, data_020de838[0], 2);
                for (i = 0; i < 3; i++) {
                    s32 y, x;
                    Vram_Blit(&g_layers[(u8)i], data_020de8fc[i].x << 12, (data_020de8fc[i].y - off) << 12, data_020de838[0], 2);
                    y = (data_020de92c[i].y - off) << 12;
                    x = data_020de92c[i].x << 12;
                    Vram_Blit(&g_layers[idx.v[i][0]], x, y, data_020de838[0], 2);
                    Vram_Blit(&g_layers[idx.v[i][1]], x, y, data_020de838[0], 2);
                }
                for (i = 0; i < 3; i++) {
                    if (i != M(s8, 0x40)) {
                        g_layers[(u8)i].visible = 0;
                        g_layers[idx.v[i][0]].visible = 0;
                        g_layers[idx.v[i][1]].visible = 0;
                    }
                }
                Node_Attach(this, f38);
            } else {
                M(u8, 0x41) = 0x10;
                func_020a8158(this);
                A3_BlitPicked();
            }
            break;
        }
        Node_Sync2(&M(s8, 0x40), 0, 2);
        if (prev != M(s8, 0x40))
            a5_sound(0x3d);
        A3_SCENE.layer[3].src = 0;
        A3_SCENE.layer[3].bankA = data_020de914[M(s8, 0x40)].x << 12;
        A3_SCENE.layer[3].bankB = data_020de914[M(s8, 0x40)].y << 12;
        ADD_ENTRY(3);
        break;
    case 0xf:
        if (((int (*)(void*))func_020a8178)(this)) {
            g_0217d23c[0xd0] = 1;
            g_0217d23c[0xd1] = 1;
            g_namebase[0x53e] = 0x83;
            func_02053340();
        }
        break;
    case 0x10:
        if (((int (*)(void*))func_020a8178)(this)) {
            A3_Push(&M(A3Stack, 0x48), 1);
            Node_Attach(g_0217e6f0, f3c);
        }
        break;
    case 0x1e:
        A3_SCENE.layer[53].src = 0;
        A3_SCENE.layer[53].bankA = data_020de854[0].x << 12;
        A3_SCENE.layer[53].bankB = data_020de854[0].y << 12;
        if (M(u8, 0x45) == 0) {
            ADD_ENTRY(0x35);
            if (*(u16*)REGW_DATA(0x212c510) & 1) {
                func_020ac308();
                Node_Scroll(0xf, 0, 0, 0);
                M(u8, 0x45) = 0x3c;
                M(u8, 0x41) = 0x1f;
            }
        } else {
            M(u8, 0x45)--;
        }
        break;
    case 0x1f:
        if (M(u8, 0x45) == 0xf)
            ((void (*)(void*))func_020a88a8)(this);
        if (M(u8, 0x45) != 0) {
            M(u8, 0x45)--;
        } else {
            M(u8, 0x41) = 6;
            func_020ac308();
        }
        break;
    }
    ADD_ENTRY(4);
    if (M(u8, 0x42) != 0)
        return;
    func_020a8904(this);
    for (int i = 0; i < 3; i++) {
        if (M(s8, 0x40) == i)
            ADD_ENTRY(idx.v[i][0]);
        else
            ADD_ENTRY(idx.v[i][1]);
    }
    ADD_ENTRY(0x17);
}
#undef M
#undef CHILD
#undef ADD_ENTRY

// rom: 0x020a88a8 func_020a88a8
void func_020a88a8(void) {
    for (u32 i = 0; i < 3; i++) {
        switch (g_021350b0[i].state) {
        case 6:  func_02056998(i);   // fall through
        case 8:  func_020a72b0((u8)i);
                 g_021350b0[i].state = 0;
                 break;
        }
    }
    func_02056738();
}

// ---- one of the three page painters ---------------------------------------------------
struct DrawRec { u8 a; u8 b; u16 pad; void (*fn)(u8, int, int, void*); };
struct DrawTbl { DrawRec r[10]; };
extern "C" DrawTbl PageDrawTable;                 // 0x020DE7E4

// the layer a node paints into (LayerNode::lay, +0x08), typed as the page class
static inline Cls_02124b80* L8(LayerNode* n) { return (Cls_02124b80*)n->lay; }

// the painter's view of its node: +0x40 the selected page, +0x43 "repaint" flag
struct A3Page { u8 pad00[0xc]; LayerNode* child[7]; u8 pad28[4]; s8 childCount; u8 pad2d[0x13]; s8 sel; u8 pad41[2]; u8 dirty; };
struct A3Gfx { u8 pad[0x934]; void* scr; };
extern "C" u8 g_sub[];
// 0x0217D348 = g_sub + 0x310C (state.h); the offset is too large to fold, so every use reloads it
#define A3GFX (*(A3Gfx**)(g_sub + 0x310c))

// Draws the save slot page: three rows of six tiles each, one per slot of g_021350b0. A used slot shows
// its numbers, medals and the best key it holds for each stage; an empty one shows dashes. The tilemaps
// are only redrawn when the page is dirty, the slots' sprites are added every frame.
void func_020a8904(LayerNode* p_)
{
    enum { SLOTS = 3, SLOT_ROWS = 6, VALUES = 10, SCREEN_SIZE = 0x600, NAME_TILES = 0x6400, NAME_TILES_SIZE = 0xa80 };
    enum { PAL_UNSELECTED = 3, PAL_SELECTED = 4 };
    A3Page* page = (A3Page*)p_;
    DrawTbl painters = PageDrawTable;
    u32 values[VALUES];                 // what each painter of PageDrawTable draws
    u32 entry;
    void* backScreen; u32 slot; u32 col; int row; void* frontScreen; u32 k; int top;
    for (entry = 0; entry < SLOTS; entry++) {
        if (((int (*)(u8))func_020a7324)(entry)) ((void (*)(void*, u8))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, entry);
    }
    if (page->dirty == 0) return;
    u8* sub = g_sub;
    page->dirty = 0;
    // Start from the clean tilemaps: BG1 in front (A3GFX->scr), BG2 behind it.
    func_02015d0c(*(u8**)(sub + 0xb0) + 0xc, *(void**)g_02180d9c, SCREEN_SIZE);
    func_02015d0c(*(u8**)(sub + 0xd0) + 0xc, *(void**)g_02180da0, SCREEN_SIZE);
    A3GFX->scr = *(void**)g_02180d9c;
    backScreen = *(void**)g_02180da0;
    for (slot = 0; slot < SLOTS; slot++) {
        MI_CpuFill8(values, 0, sizeof(values));
        // func_020a7324: is this slot in use?
        if (((int (*)(u8))func_020a7324)(slot)) {
            data_02124bb4[slot].id = slot + 0x2328;     // vf07 turns this id into the slot's name
            row = slot * SLOT_ROWS;
            top = row + 4;
            func_0209b3d8(A3GFX->scr, 0x13, top, 3, 0x78);
            func_0209b394(A3GFX->scr, 0x15, row + 5, 1, 0x55);
            Slot50* save = &g_021350b0[slot];
            values[0] = save->a;
            values[1] = *(u16*)&save->xlo;
            if (save->flags & 2) values[2] = 1;
            if (save->flags & 1) values[3] = 1;
            if (save->flags & 0x200) values[4] = 1;
            if (save->flags & 0x400) values[5] = 1;
            if (save->flags & 0x1000) values[6] = 1;
            // attr: two bits per stage, the best key held for it (see Mode2_ApplyFaceDir).
            if ((save->attr >> 2) & 3) values[7] = (save->attr >> 2) & 3;
            if (save->attr & 3) values[8] = save->attr & 3;
            if ((save->attr >> 4) & 3) values[9] = (save->attr >> 4) & 3;
            frontScreen = A3GFX->scr;
            for (k = 0; k < VALUES; k++) {
                DrawRec* painter = &painters.r[k];
                painter->fn(painter->a, painter->b + row, values[k], frontScreen);
            }
        } else {
            row = slot * SLOT_ROWS;
            for (col = 0; col < 10; col++) {
                func_0209b394(backScreen, col + 8, row + 6, 4, 0x22);
                func_0209b394(backScreen, col + 8, row + 7, 4, 0x42);
            }
            top = row + 4;
            for (k = 0; k < 3; k++) {
                func_0209b394(backScreen, k + 0x1a, top, 4, 2);
                func_0209b394(backScreen, k + 0x1a, row + 5, 4, 0x22);
            }
        }
        // Highlight the selected row. While the node of kind 1 is open, the other rows are blanked.
        if (page->sel == slot) {
            func_0209b508(backScreen, 2, top, 0x1c, 4, PAL_SELECTED);
        } else if (page->child[page->childCount]->kind == 1) {
            func_0209b4c0(backScreen, 2, slot * SLOT_ROWS + 4, 0x1c, 4);
            func_0209b4c0(A3GFX->scr, 2, slot * SLOT_ROWS + 4, 0x1c, 4);
        } else {
            func_0209b508(backScreen, 2, top, 0x1c, 4, PAL_UNSELECTED);
        }
        if (page->sel == slot || page->child[page->childCount]->kind != 1) _Z11Panel_Reseti(slot);
    }
    DC_FlushRange(A3GFX->scr, SCREEN_SIZE);
    DC_FlushRange(backScreen, SCREEN_SIZE);
    Vram_LoadScr(1, A3GFX->scr, 0, SCREEN_SIZE);
    Vram_LoadScr(2, backScreen, 0, SCREEN_SIZE);
    u8** tiles = (u8**)g_02180da4;
    DC_FlushRange(*tiles + NAME_TILES, NAME_TILES_SIZE);
    Vram_LoadChr(1, *tiles + NAME_TILES, NAME_TILES, NAME_TILES_SIZE);
}

// rom: 0x020a8d78 Cls_02124b80::vf07
int Cls_02124b80::vf07(Vf07Out* out, int idx) {
    out->a = func_0208fc6c(this);
    out->b = (void*)&g_021350b0[idx - 0x2328].sub;
    out->c = 16;
    return 1;
}

// rom: 0x020a8dbc Cls_02124b80::vf05
void Cls_02124b80::vf05(u32* cur) {
    ((LayerNode*)f34)->vf05(cur);
    ((LayerNode*)f38)->vf05(cur);
    ((LayerNode*)f3c)->vf05(cur);
    Mem_Copy1(&f40, (void*)*cur, 1); (*cur)++;
    Mem_Copy1(&f41, (void*)*cur, 1); (*cur)++;
    Mem_Copy1(&f42, (void*)*cur, 1); (*cur)++;
    Mem_Copy1(&f43, (void*)*cur, 1); (*cur)++;
    Mem_Copy1(&history.count, (void*)*cur, 4); (*cur) += 4;
    Mem_Copy1(&history.values, (void*)*cur, 32); (*cur) += 32;
}

// rom: 0x020a8e9c Cls_02124b80::vf06
void Cls_02124b80::vf06(u32* cur) {
    ((LayerNode*)f34)->vf06(cur);
    ((LayerNode*)f38)->vf06(cur);
    ((LayerNode*)f3c)->vf06(cur);
    Mem_Copy1((void*)*cur, &f40, 1); (*cur)++;
    Mem_Copy1((void*)*cur, &f41, 1); (*cur)++;
    Mem_Copy1((void*)*cur, &f42, 1); (*cur)++;
    Mem_Copy1((void*)*cur, &f43, 1); (*cur)++;
    Mem_Copy1((void*)*cur, &history.count, 4); (*cur) += 4;
    Mem_Copy1((void*)*cur, &history.values, 32); (*cur) += 32;
}

// rom: 0x020a8f7c Cls_02124b80::vf02
void Cls_02124b80::vf02() {}

// Cls_02124b5c::vf00 under its Itanium name: as a member definition it is the class's key
// function and would emit a vtable here; the ROM vtable (0x02124B5C) lives in the gap.
// The guarded block is the inlined construction of a function-local `static Cls_02124af0`
// (guard word g_0217e2d4[3]): the dead base-vptr store first, then the derived one.
// rom: 0x020a8f80 Cls_02124b5c::vf00
extern "C" void _ZN12Cls_02124b5c4vf00Ev(LayerNode* self)
{
    if ((g_0217e2d4[3] & 1) == 0) {
        *(void**)&g_0217e3d4 = (_ZTV9LayerNode + 8);
        *(void**)&g_0217e3d4 = data_02124af8;
        g_0217e2d4[3] |= 1;
    }
    self->LayerNode::vf00();
    Cls_02124b5c* p = (Cls_02124b5c*)self;
    p->f54 = &g_0217e3d4;
    p->f5b = 0;
    p->f5c = 0;
    p->f5f = 0;
    p->kind = 1;
    ((LayerNode*)&g_0217e3d4)->vf00();
    p->f30 = 0;
}

// rom: 0x020a8ff0 Cls_02124b5c::vf03
void Cls_02124b5c::vf03() {
    if (g_0217d23c[0xd0] != 0) {
        Node_PushChild(g_0217e6f0, f54);
        return;
    }
    f5c = 1;
    f5d = 0;
    f5b = 0;
    f60 = 0;
    func_02053258(0x835);
}

// rom: 0x020a9048 Cls_02124b5c::vf04
void Cls_02124b5c::vf04() { func_02053340(); }

// rom: 0x020a9054 func_020a9054
int func_020a9054(LayerNode* p) {
    func_020a9494(p);
    return 2;
}

// rom: 0x020a9064 func_020a9064
// The pick screen: state 0 blits the frame and every character pair, state 1 waits for the
// layer to drain and shows them; then the three selector entries are re-added.
extern "C" char data_0217fe14[], data_0217fe6c[], data_0217eef4[];
struct A3Pick { u8 pad00[8]; u8* lay; u8 pad0c[0x4f]; s8 cur; u8 pad5c; u8 state; };
// Leaves a file's menu for the list of files: slides the menu out and the list back in, then shows all three
// files again and takes the menu off its page. Draws the menu's entries meanwhile. Always returns 0 (stay on
// this screen).
int func_020a9064(LayerNode* node)
{
    A3Pick* menu = (A3Pick*)node;
    W7Idx6 entryLayers = data_020de788;    // each menu entry's layers: {highlighted, normal}
    W7Idx6 fileLayers = data_020de7c0;     // the two layers each file has besides its own (0-2)
    u32 i;
    switch (menu->state) {
    case 0: {
        func_020a94a4(node);    // slides the menu's entries out
        s32 fileY, fileX;
        u32 frames = *(u32*)data_020de848;
        s32 y = data_020de85c.y << 12;
        s32 x = data_020de85c.x << 12;
        Vram_Blit(data_0217fe14, x, y, frames, LAYER_MOVE_TABLE_SUB);
        Vram_Blit(data_0217fe6c, x, y, frames, LAYER_MOVE_TABLE_SUB);
        for (i = 0; i < FILE_COUNT; i++) {
            Vram_Blit(&g_layers[(u8)i], data_020de8fc[i].x << 12, data_020de8fc[i].y << 12, frames, LAYER_MOVE_TABLE_SUB);
            fileY = data_020de92c[i].y << 12;
            fileX = data_020de92c[i].x << 12;
            Vram_Blit(&g_layers[fileLayers.v[i][0]], fileX, fileY, frames, LAYER_MOVE_TABLE_SUB);
            Vram_Blit(&g_layers[fileLayers.v[i][1]], fileX, fileY, frames, LAYER_MOVE_TABLE_SUB);
        }
        menu->state++;
        break;
    }
    case 1:
        // data_0217eef4 is g_layers[11], the first menu entry
        if (((int (*)(void*))Vram_LayerFree)(data_0217eef4) == LAYER_MOVE_DONE) {
            for (i = 0; i < FILE_COUNT; i++) {
                g_layers[(u8)i].visible = 1;
                g_layers[fileLayers.v[i][0]].visible = 1;
                g_layers[fileLayers.v[i][1]].visible = 1;
            }
            menu->lay[0x43] = 1;    // as when the page's cursor moves
            func_020ace40(menu->lay);
            func_02053258(0x834);
        }
        break;
    }
    for (int entry = 0; entry < FILE_MENU_ENTRIES; entry++) {
        if (menu->cur == entry) ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, entryLayers.v[entry][0]);
        else ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, entryLayers.v[entry][1]);
    }
    return 0;
}

// Slides the three file-action menu buttons (Start, Copy, Erase) vertically in from
// or out to below the screen. Each button has a {selected, normal} layer pair in
// g_layers; FILE_MENU_SLIDE_IN (mode 0) shows both layers FILE_MENU_OFFSCREEN_DY px
// below their resting positions and eases them up, while FILE_MENU_SLIDE_OUT (mode 1)
// eases them back down off-screen.
void func_020a92e0(LayerNode* unused, int mode)
{
    W7Idx6 entryLayers = gFileMenuEntryLayers;
    u32 i;
    switch (mode) {
    case FILE_MENU_SLIDE_IN: {
        u32 frames = gFileMenuSlideInFrames;
        for (i = 0; i < FILE_MENU_ENTRIES; i++) {
            TileBlock* selectedLayer = &g_layers[entryLayers.v[i][ENTRY_LAYER_SELECTED]];
            TileBlock* normalLayer = &g_layers[entryLayers.v[i][ENTRY_LAYER_NORMAL]];
            s32 x, targetY, offscreenY;
            selectedLayer->visible = 1;
            normalLayer->visible = 1;
            selectedLayer->src = 0;
            selectedLayer->bankA = x = gFileMenuEntryPos[i].x << FX_BITS;
            selectedLayer->bankB = offscreenY = (gFileMenuEntryPos[i].y + FILE_MENU_OFFSCREEN_DY) << FX_BITS;
            targetY = gFileMenuEntryPos[i].y << FX_BITS;
            normalLayer->src = 0;
            normalLayer->bankA = x;
            normalLayer->bankB = offscreenY;
            Layer_StartMove(selectedLayer, x, targetY, frames, LAYER_MOVE_TABLE_ADD);
            Layer_StartMove(normalLayer, x, targetY, frames, LAYER_MOVE_TABLE_ADD);
        }
        break;
    }
    case FILE_MENU_SLIDE_OUT: {
        u32 slot;
        u32 frames = gFileMenuSlideOutFrames;
        for (slot = 0; slot < FILE_MENU_ENTRIES; slot++) {
            // Second counter preserves mwcc's register choice (i in r7, frames in r8).
            i = slot;
            s32 offscreenY = (gFileMenuEntryPos[i].y + FILE_MENU_OFFSCREEN_DY) << FX_BITS;
            s32 x = gFileMenuEntryPos[i].x << FX_BITS;
            Layer_StartMove(&g_layers[entryLayers.v[i][ENTRY_LAYER_SELECTED]], x, offscreenY, frames, LAYER_MOVE_TABLE_SUB);
            Layer_StartMove(&g_layers[entryLayers.v[i][ENTRY_LAYER_NORMAL]], x, offscreenY, frames, LAYER_MOVE_TABLE_SUB);
        }
        break;
    }
    }
}

// rom: 0x020a9494 func_020a9494
void func_020a9494(LayerNode* p) { func_020a92e0(p, 0); }

// rom: 0x020a94a4 func_020a94a4
void func_020a94a4(LayerNode* p) { func_020a92e0(p, 1); }


// rom: 0x020a94b4 func_020a94b4
// Character-select screen state machine. State 0 shows the three character slots and lets the
// player move/confirm the cursor (the cursor tables come from the two 6-entry tables and the
// per-slot pick table); the other states wait for the scroll to finish before moving to the
// next screen. Returns the next scene id (0 keeps the current screen).
int func_020a94b4(LayerNode* p_)
{
    A3Sel* p = (A3Sel*)p_;
    W7Idx6 b = data_020de798;
    W7Idx6 a = data_020de7a0;
    A3Pick4 pick = Picker4Table;
    int ret = 0;
    u32 i;
    s8 v;
    switch (p->state) {
    case 0: {
        // the save block's selected character; volatile keeps the per-iteration reload
        volatile u8* sel = &g_namebase[0x53d];
        for (i = 0; i < 3; i++) {
            if (i == *sel) {
                g_layers[a.v[i][0]].visible = 1;
                g_layers[a.v[i][1]].visible = 1;
                g_layers[(u8)i].visible = 1;
            } else {
                g_layers[a.v[i][0]].visible = 0;
                g_layers[a.v[i][1]].visible = 0;
                g_layers[(u8)i].visible = 0;
            }
        }
        if (((int (*)(void*))Vram_LayerFree)(data_0217eef4) != 0x1000) {
            ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, b.v[0][1]);
            ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, b.v[1][1]);
            ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, b.v[2][1]);
            return 0;
        }
        switch (*(u16*)REGW_DATA(0x212c510)) {
        case 0x40:
            v = pick.v[p->cur * 4];
            if (v != -1) { p->cur = v; a5_sound(0x3d); }
            break;
        case 0x80:
            v = pick.v[p->cur * 4 + 1];
            if (v != -1) { p->cur = v; a5_sound(0x3d); }
            break;
        case 0x20:
            v = pick.v[p->cur * 4 + 2];
            if (v != -1) { p->cur = v; a5_sound(0x3d); }
            break;
        case 0x10:
            v = pick.v[p->cur * 4 + 3];
            if (v != -1) { p->cur = v; a5_sound(0x3d); }
            break;
        case 2:
            a5_sound(0x44);
            ret = 3;
            break;
        case 1:
            a5_sound(0x3e);
            if (p->cur == 0) {
                func_020a94a4(p_);
                A3_BlitPicked();
                func_020a8158(p->lay);
                A3_Push(&p->lay->hist, 1);
                p->state = 0x19;
            } else if (p->cur == 1) {
                switch (func_020a72f0()) {
                case 0:
                    Node_Scroll(0, 0, 0, 0);
                    p->state = 5;
                    break;
                case 3:
                    Node_Scroll(1, 0, 0, 0);
                    p->state = 5;
                    break;
                default:
                    func_020a94a4(p_);
                    A3_BlitPicked();
                    p->state = 0x14;
                    break;
                }
            } else if (p->cur == 2) {
                if (func_020a72f0() != 0) {
                    func_020a94a4(p_);
                    A3_BlitPicked();
                    p->state = 10;
                } else {
                    Node_Scroll(2, 0, 0, 0);
                }
            }
            break;
        }
        Node_Sync2(&p->cur, 0, 2);
        A3_SCENE.layer[3].src = 0;
        A3_SCENE.layer[3].bankA = data_020de8e4[p->cur].x << 12;
        A3_SCENE.layer[3].bankB = data_020de8e4[p->cur].y << 12;
        ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, 3);
        break;
    }
    case 5:
        A3_SCENE.layer[23].visible = 0;
        if (*(u16*)REGW_DATA(0x212c510) == 1) {
            A3_SCENE.layer[23].visible = 1;
            func_020ac308();
            p->state = 0;
        }
        break;
    case 10:
        if (((int (*)(void*))Vram_LayerFree)(data_0217eef4) == 0x1000) ret = 5;
        break;
    case 0x14:
        if (((int (*)(void*))Vram_LayerFree)(data_0217eef4) == 0x1000) ret = 4;
        break;
    case 0x19:
        if (((int (*)(void*))func_020a8178)(p->lay)) Node_Attach(g_0217e6f0, p->f54);
        break;
    }
    for (int j = 0; j < 3; j++) {
        if (p->cur == j) ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, b.v[j][0]);
        else ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, b.v[j][1]);
    }
    return ret;
}

// the panel strip: +0x5a panels in use, +0x5b the selected one, +0x5f "repaint" flag
struct A3Pan { u8 pad[0x5a]; u8 count; s8 cur; u8 pad5c[3]; u8 dirty; };

// rom: 0x020a9aa0 func_020a9aa0
// Draws the panels of the list of empty files that a file can be copied to, with the selected one highlighted
// and the places left over blank. Does nothing unless the list is marked dirty.
void func_020a9aa0(LayerNode* node)
{
    A3ChoiceNode* list = A3_CHOICE(node);
    void* backScreen; u32 i; u32 col; u32 row; u32 panel;
    if (list->dirty == 0) return;
    u8* sub = g_sub;
    panel = 0;
    list->dirty = 0;
    // Start from the clean tilemaps: BG1 in front (A3GFX->scr), BG2 behind it
    void** frontScreen = (void**)gFrontScreenBuf;
    MIi_CpuCopyFast(*(u8**)(sub + 0xb0) + SCREEN_FILE_HEADER, *frontScreen, FILE_SCREEN_SIZE);
    MIi_CpuCopyFast(*(u8**)(sub + 0xd0) + SCREEN_FILE_HEADER, *(void**)gBackScreenBuf, FILE_SCREEN_SIZE);
    A3GFX->scr = *frontScreen;
    backScreen = *(void**)gBackScreenBuf;
    for (i = 0; i < list->count; i++) {
        row = i * FILE_PANEL_STEP;
        // An empty file has no numbers or medals: plain tiles go where they would be
        for (col = 0; col < 10; col++) {
            Screen_SetTile(backScreen, col + 8, row + 6, 0xd, 0x22);
            Screen_SetTile(backScreen, col + 8, row + 7, 0xd, 0x42);
        }
        for (col = 0; col < 3; col++) {
            Screen_SetTile(backScreen, col + 0x1a, row + 4, 4, 2);
            Screen_SetTile(backScreen, col + 0x1a, row + 5, 4, 0x22);
        }
        if (list->cur == i)
            Screen_SetPalette(backScreen, FILE_PANEL_X, row + FILE_PANEL_TOP, FILE_PANEL_WIDTH, FILE_PANEL_HEIGHT,
                              FILE_PANEL_PAL_SELECTED);
        else
            Screen_SetPalette(backScreen, FILE_PANEL_X, row + FILE_PANEL_TOP, FILE_PANEL_WIDTH, FILE_PANEL_HEIGHT,
                              FILE_PANEL_PAL);
        Panel_Restart(panel);
        panel++;
    }
    for (i = list->count; i < FILE_COUNT; i++)
        Screen_ClearRect(backScreen, FILE_PANEL_X, i * FILE_PANEL_STEP + FILE_PANEL_TOP, FILE_PANEL_WIDTH,
                         FILE_PANEL_HEIGHT);
    DC_FlushRange(A3GFX->scr, FILE_SCREEN_SIZE);
    Vram_LoadScr(1, A3GFX->scr, 0, FILE_SCREEN_SIZE);
    DC_FlushRange(backScreen, FILE_SCREEN_SIZE);
    Vram_LoadScr(2, backScreen, 0, FILE_SCREEN_SIZE);
}

// rom: 0x020a9ce0 func_020a9ce0
extern "C" void func_020a9ce0(void* self)
{
    u8* gc;
    s32 v;
    s32 q;
    s32 r;
    u32* pv;
    u32 i;
    void* p;
    func_020a2d30(self);
    gc = (u8*)GetGlobalContext();
    v = (0x100 - (s32)func_0204c2e0(0x84f, 0, gc + 0x1bc)) / 2;
    pv = (u32*)g_02180da4;
    q = v / 8; r = v % 8;
    for (i = 0; i < 2; i++) {
        data_02124bb4[i].id = 0x84f;
        data_02124bb4[i].f10 = q;
        data_02124bb4[i].f24 = r;
        data_02124bb4[i].f14 = i * 6 + 5;
        data_02124bb4[i].f26 = 2;
        data_02124bb4[i].f18 = 0xe;
        data_02124bb4[i].dst = *pv + (data_02124bb4[i].f0c << 5);
    }
    *(u32*)(data_02124c50 + 0x38) = *(u32*)(g_namebase + 0x6ac);
    p = ((LayerNode*)self)->lay;
    if (p != 0)
        p = (u8*)p + 0x30;
    GetGlobalContext();
    func_020a2b14(data_02124c50, ((int (*)(void))_ZN11GameContext11getLanguageEv)(), (int)p);
    DC_FlushRange((void*)(*pv + 0x6400), 0xa80);
    Vram_LoadChr(1, (void*)(*pv + 0x6400), 0x6400, 0xa80);
}

// rom: 0x020a9e0c func_020a9e0c
extern "C" void g_objB(...);
int func_020a9e0c(LayerNode* p_)
{
    W7Idx6 idx = *(const W7Idx6*)data_020de7a8;
    A3ChoiceNode* p = A3_CHOICE(p_);
    int result = 0;
    s8 old = p->cur;
    int i;
    int n;
    switch (p->state) {
    case 0: {
        const volatile W7Pair* home = &data_020de85c;
        volatile s32* scrollY = (volatile s32*)&a3scroll::data_0217fe14.bankB;
        s32* scrollY2 = (s32*)REGW_DATA(0x217fea0);
        s32 homeX, homeY, titleX;
        ((Cls_02124b80*)p_->lay)->f42 = 1;
        p->push(*scrollY);
        p->push(*scrollY2);
        A3_SCENE.layer[30].visible = 1;
        i = 0;
        ((A3ChoiceWork*)g_objB)->src = i;
        homeX = home->x << 12;
        ((A3ChoiceWork*)g_objB)->x = homeX;
        homeY = home->y << 12;
        titleX = data_020de864[0].x;
        *scrollY = homeY;
        ((A3ChoiceWork*)g_objB)->src2 = i;
        ((A3ChoiceWork*)g_objB)->x2 = homeX;
        *scrollY2 = homeY;
        A3_SCENE.layer[30].src = i;
        A3_SCENE.layer[30].bankA = titleX << 12;
        A3_SCENE.layer[30].bankB = (data_020de864[0].y + data_020de834[0]) << 12;
        u32 k = data_020de83c[0];
        Vram_Blit(&g_layers[30], data_020de864[0].x << 12, data_020de864[0].y << 12, k, 2);
        Vram_Blit(data_0217f314, data_020de84c[0].x << 12, data_020de84c[0].y << 12, k, 2);
        p->cur = i;
        p->count = FILE_COUNT - func_020a72f0();
        for (n = i; i < FILE_COUNT; i++) {
            if (((int (*)(u8))func_020a7324)(i) == 0) {
                TileBlock* a = &g_layers[idx.v[i][0]];
                p->choice[n] = i;
                s32 px = data_020de92c[n].x << 12;
                s32 py = data_020de92c[n].y << 12;
                a->src = result;
                a->bankA = px;
                a->bankB = py;
                TileBlock* b = &g_layers[idx.v[i][1]];
                b->src = result;
                b->bankA = px;
                b->bankB = py;
                a->visible = 1;
                b->visible = 1;
                n++;
            }
        }
        p->state = 5;
        func_02053258(0x836);
        func_020a9ce0(p_);
        p->dirty = 1;
        break;
    }
    case 5:
        if (((int (*)(void*))Vram_LayerFree)(&g_layers[30]) == LAYER_MOVE_DONE) {
            switch (*(u16*)REGW_DATA(0x212c510)) {
            case 0x80: p->cur++; break;
            case 0x40: p->cur--; break;
            case 2: {
                a5_sound(0x44);
                u32 k = data_020de844[0];
                Vram_Blit(&g_layers[30], data_020de864[0].x << 12, (data_020de864[0].y + data_020de834[0]) << 12, k, 1);
                Vram_Blit(data_0217f314, data_020de84c[0].x << 12, (data_020de84c[0].y + data_020de840[0]) << 12, k, 1);
                for (i = result; i < FILE_COUNT; i++) {
                    g_layers[idx.v[i][0]].visible = 0;
                    g_layers[idx.v[i][1]].visible = 0;
                }
                p->state = 0xf;
                break;
            }
            case 1:
                i = result;
                p->state = 10;
                p->timer = 0x3c;
                Node_Scroll(3, i, i, i);
                *(vu32*)0x04001000 = (*(vu32*)0x04001000 & ~0x1f00) | 0x1900;
                A3_SCENE.layer[30].visible = i;
                for (; i < FILE_COUNT; i++) {
                    g_layers[idx.v[i][0]].visible = 0;
                    g_layers[idx.v[i][1]].visible = 0;
                }
                break;
            }
            Node_Sync2(&p->cur, 0, (s8)(p->count - 1));
            if (p->cur != old) {
                p->dirty = 1;
                a5_sound(0x3d);
            }
            A3_SCENE.layer[3].src = 0;
            A3_SCENE.layer[3].bankA = data_020de914[p->cur].x << 12;
            A3_SCENE.layer[3].bankB = data_020de914[p->cur].y << 12;
            A3_AddEntry(3);
        }
        break;
    case 10:
        A3_SCENE.layer[23].visible = 0;
        if (p->timer == 0x1e)
            func_020a7370(((A3ChoiceSettings*)g_namebase)->slot, p->choice[old]);
        if (--p->timer == 0) {
            const volatile W7Pair* home = &data_020de85c;
            s32 homeY, homeX;
            p->pop();
            p->pop();
            A3_SCENE.layer[23].visible = 1;
            ((A3ChoiceWork*)g_objB)->src = 0;
            homeX = home->x << 12;
            ((A3ChoiceWork*)g_objB)->x = homeX;
            homeY = home->y << 12;
            ((A3ChoiceWork*)g_objB)->y = homeY;
            ((A3ChoiceWork*)g_objB)->src2 = 0;
            ((A3ChoiceWork*)g_objB)->x2 = homeX;
            ((A3ChoiceWork*)g_objB)->y2 = homeY;
            Cls_02124b80* page = (Cls_02124b80*)p_->lay;
            func_020ace40(page);
            page->f42 = 0;
            page->f43 = 1;
            page->f40 = 0;
            ((LayerNode*)page)->vf03();
            p->cur = 0;
            func_020ac308();
            return result;
        }
        break;
    case 0xf:
        if (((int (*)(void*))Vram_LayerFree)(&g_layers[30]) == LAYER_MOVE_DONE) {
            Vram_Blit(data_0217f314, data_020de84c[0].x << 12, data_020de84c[0].y << 12, data_020de83c[0], 2);
            s32 saved;
            int top = p->n - 1;
            s32* scrollY2 = (s32*)REGW_DATA(0x217fea0);
            p->n = top;
            saved = p->v[top--];
            *scrollY2 = saved;
            p->n = top;
            saved = p->v[top];
            ((A3ChoiceWork*)g_objB)->y = saved;
            s32 scroll = -*scrollY2;
            ((Cls_02124b80*)p_->lay)->f42 = 0;
            scroll >>= 12;
            func_020a7918(p_->lay, 0, scroll);
            func_020a79d8(p_->lay, 0, scroll);
            ((Cls_02124b80*)p_->lay)->f43 = 1;
            func_020a777c(p_->lay);
            func_020a9494(p_);
            p->sound = 0x835;
            return 2;
        }
        break;
    case 0x14:
        break;
    }
    func_020a9aa0(p_);
    for (i = 0; i < p->count; i++) {
        s8 cur = p->cur;
        u8 pick = p->choice[i];
        if (cur == i)
            A3_AddEntry(idx.v[pick][0]);
        else
            A3_AddEntry(idx.v[pick][1]);
    }
    A3_AddEntry(30);
    A3_AddEntry(23);
    return 0;
}

// rom: 0x020aa4ac func_020aa4ac
#pragma opt_common_subs off
int func_020aa4ac(LayerNode* p_)
{
    struct A3Tail { u8 pad00[0x5b]; s8 cur; u8 pad5c; u8 state; u8 timer; u8 pad5f; u16 id; };
    A3Tail* p = (A3Tail*)p_;
    A3Menu menu = data_020de784;
    W7Idx6 hidden = data_020de7b0;
    int result;
    s8 old = p->cur;
    u32 i;
    result = 0;

    switch (p->state) {
    case 0: {
        u32 k = data_020de83c[0];
        for (i = result; i < 2; i++) {
            TileBlock* t = &g_layers[menu.v[i][0]];
            s32 y, x, y2;
            t->visible = 1;
            t->src = 0;
            t->bankA = x = data_020de8bc[i].x << 12;
            y = data_020de8bc[i].y;
            t->bankB = y2 = (y + 0x40) << 12;
            y <<= 12;
            Vram_Blit(t, x, y, k, 2);
            t = &g_layers[menu.v[i][1]];
            t->visible = 1;
            t->src = 0;
            t->bankA = x;
            t->bankB = y2;
            Vram_Blit(t, x, y, k, 2);
        }
        A3_SCENE.layer[31].visible = 1;
        A3_SCENE.layer[31].src = 0;
        A3_SCENE.layer[31].bankA = data_020de864[0].x << 12;
        A3_SCENE.layer[31].bankB = (data_020de864[0].y + data_020de834[0]) << 12;
        Vram_Blit(&g_layers[31], data_020de864[0].x << 12, data_020de864[0].y << 12, k, 2);
        Vram_Blit(data_0217f314, data_020de84c[0].x << 12, data_020de84c[0].y << 12, k, 2);
        func_02053258(0x838);
        p->state = 5;
        p->cur = 0;
        break;
    }
    case 5: {
        TileBlock* lay = g_layers;
        if (((int (*)(void*))Vram_LayerFree)(&lay[menu.v[0][0]]) != 0x1000)
            break;
        switch (*(u16*)REGW_DATA(0x212c510)) {
        case 2:
            p->state = 0x14;
            break;
        case 0x20:
            p->cur--;
            break;
        case 0x10:
            p->cur++;
            break;
        case 1:
            if (p->cur == 0) {
                p->state = 0x14;
            } else if (p->cur == 1) {
                int j;
                *(vu32*)0x04001000 = (*(vu32*)0x04001000 & ~0x1f00) | 0x1900;
                p->state = 0xf;
                p->timer = 0x3c;
                Node_Scroll(7, result, result, result);
                for (j = result; j < 2; j++) {
                    lay[menu.v[j][0]].visible = 0;
                    lay[menu.v[j][1]].visible = 0;
                }
                for (j = 0; j < 3; j++) {
                    g_layers[hidden.v[j][0]].visible = 0;
                    g_layers[hidden.v[j][1]].visible = 0;
                    g_layers[(u8)j].visible = 0;
                }
                A3_SCENE.layer[31].visible = 0;
                A3_SCENE.layer[23].visible = 0;
            }
            break;
        }
        Node_Sync2(&p->cur, 0, 1);
        if (old != p->cur)
            a5_sound(0x3d);
        A3_SCENE.layer[3].src = 0;
        {
            s8 c = p->cur;
            s32 cx = data_020de86c[c].x;
            s32 cy = data_020de86c[c].y;
            A3_SCENE.layer[3].bankA = cx << 12;
            A3_SCENE.layer[3].bankB = cy << 12;
        }
        ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, 3);
        break;
    }
    case 0xf:
        if (p->timer == 0x1e)
            func_020a73ec(g_namebase[0x53d]);
        if (--p->timer == 0) {
            p->timer = 2;
            p->state = 0x10;
            func_020ac308();
        }
        break;
    case 0x10:
        if (--p->timer == 0) {
            Cls_02124b80* page = (Cls_02124b80*)p_->lay;
            func_020ace40(page);
            page->f42 = result;
            page->f43 = 1;
            page->f40 = result;
            page->vf03();
            p->cur = result;
        }
        break;
    case 0x14: {
        u32 j;
        s32 y, x;
        u32 k;
        k = data_020de844[0];
        for (j = result; j < 2; j++) {
            y = (data_020de8bc[j].y + 0x40) << 12;
            x = data_020de8bc[j].x << 12;
            Vram_Blit(&g_layers[menu.v[j][0]], x, y, k, 1);
            Vram_Blit(&g_layers[menu.v[j][1]], x, y, k, 1);
        }
        Vram_Blit(&g_layers[31], data_020de864[0].x << 12, (data_020de864[0].y + data_020de834[0]) << 12, k, 1);
        Vram_Blit(data_0217f314, data_020de84c[0].x << 12, (data_020de84c[0].y + data_020de840[0]) << 12, k, 1);
        a5_sound(0x44);
        p->state = 0x19;
        break;
    }
    case 0x19:
        if (((int (*)(void*))Vram_LayerFree)(&g_layers[menu.v[0][0]]) == 0x1000) {
            p->id = 0x835;
            result = 1;
            Vram_Blit(data_0217f314, data_020de84c[0].x << 12, data_020de84c[0].y << 12, data_020de83c[0], 2);
        }
        break;
    }
    for (int j = 0; j < 2; j++) {
        if (p->cur == j) ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, menu.v[j][0]);
        else ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, menu.v[j][1]);
    }
    ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, 0x1f);
    return result;
}
#pragma opt_common_subs reset
// rom: 0x020aaaf8 Cls_02124b5c::vf01
void Cls_02124b5c::vf01()
{
    int r;
    switch ((u8)f5c) {
    case 1: r = func_020a9054(this); break;
    case 2: r = func_020a94b4(this); break;
    case 3: r = func_020a9064(this); break;
    case 4: r = func_020a9e0c(this); break;
    case 5: r = func_020aa4ac(this); break;
    }
    if (f60 != 0) {
        func_02053258(f60);
        f60 = 0;
    }
    if (r != 0) {
        f5d = 0;
        f5c = r;
    }
}

// rom: 0x020aab7c Cls_02124b5c::vf02
void Cls_02124b5c::vf02() {}

// 0x02124B1C: the seven slots of Cls_02124b14's vtable (its two zero header words belong to
// the preceding gap); vf00 below installs this address point into g_0217e498.
extern "C" void Cls_02124b14_vf00(), Cls_02124b14_vf01(), Cls_02124b14_vf02(), Cls_02124b14_vf03(),
    Cls_02124b14_vf04(), _ZN9LayerNode4vf05EPj(), _ZN9LayerNode4vf06EPj();
extern "C" void (*data_02124b1c[7])() = {
    Cls_02124b14_vf00, Cls_02124b14_vf01, Cls_02124b14_vf02, Cls_02124b14_vf03,
    Cls_02124b14_vf04, _ZN9LayerNode4vf05EPj, _ZN9LayerNode4vf06EPj,
};

// Itanium name for the same reason as Cls_02124b5c::vf00: keeps the vtable in the gap.
// Two function-local statics: a base node at g_0217e2d4+0x80 (guard word [2]) and a
// Cls_02124b14 at g_0217e498 (guard word [4], dead base-vptr store first).
// rom: 0x020aab80 Cls_02124af0::vf00
extern "C" void _ZN12Cls_02124af04vf00Ev(LayerNode* self)
{
    if ((g_0217e2d4[2] & 1) == 0) {
        g_0217e2d4[32] = (u32)(_ZTV9LayerNode + 8);
        g_0217e2d4[2] |= 1;
    }
    if ((g_0217e2d4[4] & 1) == 0) {
        *(void**)g_0217e498 = (_ZTV9LayerNode + 8);
        *(void**)g_0217e498 = data_02124b1c;
        g_0217e2d4[4] |= 1;
    }
    self->LayerNode::vf00();
    Cls_02124af0* p = (Cls_02124af0*)self;
    p->kind = 2;
    p->f30 = g_0217e354;
    p->f34 = g_0217e498;
    ((LayerNode*)p->f30)->vf00();
    ((LayerNode*)p->f34)->vf00();
    ((void (*)(LayerNode*, void*))Node_ClearChild)(self, p->f30);
    p->f38 = 0;
    *((s8*)self + 0x5d) = 0;
}

// Cls_02124af0 fields by raw offset (the header's af0 member layout does not match the ROM).
#define AF(t, o) (*(t*)((u8*)this + (o)))
static inline int AF_UndoEmpty(Cls_02124af0* p) { return *(int*)((u8*)p + 0x38) == 0 ? 1 : 0; }

// rom: 0x020aac30 Cls_02124af0::vf03
void Cls_02124af0::vf03()
{
    u8* busy = (u8*)REGW_DATA(0x217d30c);
    if (*busy != 0) {
        if ((u8)(s8)(((s8*)g_0217d23c)[0xd1] - 3) <= 1) {
            Node_Attach(g_0217e6f0, f34);
            return;
        }
        *busy = 0;
    }
    if (AF_UndoEmpty(this)) {
        AF(s8, 0x5e) = 0;
    } else {
        AF(s8, 0x5e) = 1;
        AF(int, 0x38)--;
        AF(s8, 0x5d) = ((int*)((u8*)this + 0x3c))[AF(int, 0x38)];
    }
    if (((int (*)())Vram_TryLock)() == 0) {
        AF(s8, 0x5d) = 1;
        func_02053258(0x7ef);
        return;
    }
    func_02053258(0x83b);
}

// rom: 0x020aacfc Cls_02124af0::vf04
void Cls_02124af0::vf04() { func_02053340(); }

// the menu's five layers (19..23): two entry pairs at data_020de87c[0]/[1], shifted 0x100 px
// off-screen (left in 0x020AAF4C/0x020AAE54, right in 0x020AAD08/0x020AB098), plus the cursor
extern "C" char data_0217f20c[], data_0217f264[], data_0217f2bc[];

// rom: 0x020aad08 func_020aad08
void func_020aad08(void)
{
    A3_SCENE.layer[19].src = 0;
    A3_SCENE.layer[19].bankA = (data_020de87c[0].x + 0x100) << 12;
    A3_SCENE.layer[19].bankB = data_020de87c[0].y << 12;
    A3_SCENE.layer[20].src = 0;
    A3_SCENE.layer[20].bankA = (data_020de87c[0].x + 0x100) << 12;
    A3_SCENE.layer[20].bankB = data_020de87c[0].y << 12;
    A3_SCENE.layer[21].src = 0;
    A3_SCENE.layer[21].bankA = (data_020de87c[1].x + 0x100) << 12;
    A3_SCENE.layer[21].bankB = data_020de87c[1].y << 12;
    A3_SCENE.layer[22].src = 0;
    A3_SCENE.layer[22].bankA = (data_020de87c[1].x + 0x100) << 12;
    A3_SCENE.layer[22].bankB = data_020de87c[1].y << 12;
    A3_SCENE.layer[23].src = 0;
    A3_SCENE.layer[23].bankA = data_020de84c[0].x << 12;
    A3_SCENE.layer[23].bankB = (data_020de84c[0].y + data_020de840[0]) << 12;
    Vram_Blit(data_0217f1b4, data_020de87c[0].x << 12, data_020de87c[0].y << 12, data_020de838[0], 2);
    Vram_Blit(data_0217f20c, data_020de87c[0].x << 12, data_020de87c[0].y << 12, data_020de838[0], 2);
    Vram_Blit(data_0217f264, data_020de87c[1].x << 12, data_020de87c[1].y << 12, data_020de838[0], 2);
    Vram_Blit(data_0217f2bc, data_020de87c[1].x << 12, data_020de87c[1].y << 12, data_020de838[0], 2);
    Vram_Blit(data_0217f314, data_020de84c[0].x << 12, data_020de84c[0].y << 12, data_020de838[0], 2);
}

// rom: 0x020aae54 func_020aae54
void func_020aae54(void)
{
    u32 k = data_020de838[0];
    s32 y = data_020de87c[0].y << 12;
    s32 x = (data_020de87c[0].x - 0x100) << 12;
    Vram_Blit(data_0217f1b4, x, y, k, 1);
    Vram_Blit(data_0217f20c, x, y, k, 1);
    y = data_020de87c[1].y << 12;
    x = (data_020de87c[1].x - 0x100) << 12;
    Vram_Blit(data_0217f264, x, y, k, 1);
    Vram_Blit(data_0217f2bc, x, y, k, 1);
    Vram_Blit(data_0217f314, data_020de84c[0].x << 12, (data_020de84c[0].y + data_020de840[0]) << 12, k, 1);
}

// rom: 0x020aaf4c func_020aaf4c
void func_020aaf4c(void)
{
    A3_SCENE.layer[19].src = 0;
    A3_SCENE.layer[19].bankA = (data_020de87c[0].x - 0x100) << 12;
    A3_SCENE.layer[19].bankB = data_020de87c[0].y << 12;
    A3_SCENE.layer[20].src = 0;
    A3_SCENE.layer[20].bankA = (data_020de87c[0].x - 0x100) << 12;
    A3_SCENE.layer[20].bankB = data_020de87c[0].y << 12;
    A3_SCENE.layer[21].src = 0;
    A3_SCENE.layer[21].bankA = (data_020de87c[1].x - 0x100) << 12;
    A3_SCENE.layer[21].bankB = data_020de87c[1].y << 12;
    A3_SCENE.layer[22].src = 0;
    A3_SCENE.layer[22].bankA = (data_020de87c[1].x - 0x100) << 12;
    A3_SCENE.layer[22].bankB = data_020de87c[1].y << 12;
    A3_SCENE.layer[23].src = 0;
    A3_SCENE.layer[23].bankA = data_020de84c[0].x << 12;
    A3_SCENE.layer[23].bankB = (data_020de84c[0].y + data_020de840[0]) << 12;
    Vram_Blit(data_0217f1b4, data_020de87c[0].x << 12, data_020de87c[0].y << 12, data_020de838[0], 2);
    Vram_Blit(data_0217f20c, data_020de87c[0].x << 12, data_020de87c[0].y << 12, data_020de838[0], 2);
    Vram_Blit(data_0217f264, data_020de87c[1].x << 12, data_020de87c[1].y << 12, data_020de838[0], 2);
    Vram_Blit(data_0217f2bc, data_020de87c[1].x << 12, data_020de87c[1].y << 12, data_020de838[0], 2);
    Vram_Blit(data_0217f314, data_020de84c[0].x << 12, data_020de84c[0].y << 12, data_020de838[0], 2);
}

// rom: 0x020ab098 func_020ab098
void func_020ab098(void)
{
    u32 k = data_020de838[0];
    s32 y = data_020de87c[0].y << 12;
    s32 x = (data_020de87c[0].x + 0x100) << 12;
    Vram_Blit(data_0217f1b4, x, y, k, 1);
    Vram_Blit(data_0217f20c, x, y, k, 1);
    y = data_020de87c[1].y << 12;
    x = (data_020de87c[1].x + 0x100) << 12;
    Vram_Blit(data_0217f264, x, y, k, 1);
    Vram_Blit(data_0217f2bc, x, y, k, 1);
    Vram_Blit(data_0217f314, data_020de84c[0].x << 12, (data_020de84c[0].y + data_020de840[0]) << 12, k, 1);
}

// Runs the mode menu for one frame: moves the cursor between wireless and local play and acts on
// A and B, waiting for the items to slide in or out around that. Wireless play turns the radio on
// and opens the wireless menu; local play opens a lobby and starts the game once it is ready.
void Cls_02124af0::vf01()
{
    A3Menu itemLayers = *(const A3Menu*)gModeMenuLayers;
    int session = ((int (*)(void))GetWirelessSession)();
    int wireless = ((int (*)(void))Wireless_GetState)();
    switch (MODE_MENU(this)->state) {
    case MODE_ENTER_FROM_RIGHT:
        Menu_ClearBackgrounds(this);
        ((void (*)(void*))ModeMenu_SlideInFromRight)(this);
        MODE_MENU(this)->state = MODE_CHOOSE;
        break;
    case MODE_ENTER_FROM_LEFT:
        ((void (*)(void*))ModeMenu_SlideInFromLeft)(this);
        MODE_MENU(this)->state = MODE_CHOOSE;
        break;
    case MODE_CHOOSE: {
        REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~DISPCNT_PLANES) | DISPCNT_BG0_BG3_OBJ;
        if (((int (*)(void*))Layer_GetProgress)(gModeItemLayer) != FX_ONE)
            break;
        s8 item = MODE_MENU(this)->cursor;
        switch (*(u16*)REGW_DATA(0x212c510)) {
        case INPUT_DOWN:
            MODE_MENU(this)->cursor = item + 1;
            break;
        case INPUT_UP:
            MODE_MENU(this)->cursor = item - 1;
            break;
        case INPUT_B:
            MODE_MENU(this)->state = MODE_CANCEL;
            ((void (*)(void*))ModeMenu_SlideOutRight)(this);
            a5_sound(MENU_SFX_CANCEL);
            break;
        case INPUT_A:
            if (item == MODE_ITEM_WIRELESS) {
                if (wireless == WIRELESS_OFF) {
                    wifi_Enable(session, 0);
                    MODE_MENU(this)->state = MODE_OPEN_WIRELESS;
                    { s8 cursor = MODE_MENU(this)->cursor; int n = MODE_MENU(this)->historyCount++; MODE_MENU(this)->history[n] = cursor; }
                    ((void (*)(void*))ModeMenu_SlideOutLeft)(this);
                    a5_sound(MENU_SFX_CONFIRM);
                }
            } else if (item == MODE_ITEM_LOCAL) {
                MODE_MENU(this)->state = MODE_LOCAL_WAIT;
                Lobby_Open(5);
                { s8 cursor = MODE_MENU(this)->cursor; int n = MODE_MENU(this)->historyCount++; MODE_MENU(this)->history[n] = cursor; }
                ((void (*)(void*))ModeMenu_SlideOutLeft)(this);
                a5_sound(MENU_SFX_CONFIRM);
            }
            break;
        }
        // Without wireless the cursor can't leave the local item.
        if (((int (*)(void))Wireless_IsAvailable)())
            ClampS8(&MODE_MENU(this)->cursor, MODE_ITEM_WIRELESS, MODE_ITEM_LOCAL);
        else
            ClampS8(&MODE_MENU(this)->cursor, MODE_ITEM_LOCAL, MODE_ITEM_LOCAL);
        if (item != MODE_MENU(this)->cursor)
            a5_sound(MENU_SFX_CURSOR);
        A3_SCENE.layer[LAYER_CURSOR].src = 0;
        A3_SCENE.layer[LAYER_CURSOR].bankA = gModeCursorPos[MODE_MENU(this)->cursor].x << FX_BITS;
        A3_SCENE.layer[LAYER_CURSOR].bankB = gModeCursorPos[MODE_MENU(this)->cursor].y << FX_BITS;
        ((void (*)(void*, int))Scene_DrawEntry)(g_0217e6f0, LAYER_CURSOR);
        break;
    }
    case MODE_CANCEL:
        if (((int (*)(void*))Layer_GetProgress)(gModeItemLayer) == FX_ONE)
            Node_DetachTop(g_0217e6f0);
        break;
    case MODE_OPEN_WIRELESS:
        if (((int (*)(void*))Layer_GetProgress)(gModeItemLayer) == FX_ONE && wireless == WIRELESS_IDLE)
            Node_Attach(g_0217e6f0, MODE_MENU(this)->wirelessMenu);
        break;
    case MODE_LOCAL_WAIT:
        if (Lobby_GetStatus() & LOBBY_IS_READY) {
            gPlayerCount = CountPlayers(Lobby_GetStatus() & LOBBY_PLAYERS);
            Field_LeaveField();
            MODE_MENU(this)->state = MODE_LOCAL_LEAVE;
        }
        break;
    case MODE_LOCAL_LEAVE:
        if (((int (*)(void))Field_IsBusy)()) {
            Lobby_Reset();
            MODE_MENU(this)->leaveTimer = 1;
            MODE_MENU(this)->state = MODE_LOCAL_START;
        }
        break;
    case MODE_LOCAL_START:
        if (--MODE_MENU(this)->leaveTimer == 0)
            gNextScreen = SCREEN_GAME;
        break;
    }
    for (int i = 0; i < MODE_ITEMS; i++) {
        if (MODE_MENU(this)->cursor == i)
            ((void (*)(void*, int))Scene_DrawEntry)(g_0217e6f0, itemLayers.v[i][0]);
        else
            ((void (*)(void*, int))Scene_DrawEntry)(g_0217e6f0, itemLayers.v[i][1]);
    }
    ((void (*)(void*, int))Scene_DrawEntry)(g_0217e6f0, LAYER_BACK_BUTTON);
}
