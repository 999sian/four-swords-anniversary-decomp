// Cluster 0x020A8198..0x020AB4C4 -- the Cls_02124b38 node family (see the header for the
// vtable map).  The 5 instances of the 80-byte dispatch table at 0x020DE7E4 select how one
// of the three pages of a 0x021350B0 slot record is blitted into VRAM; vf01 is the state
// machine that drives them, everything else is one of the three page painters or the
// save-stream (de)serialiser.
#define EXTERN_C_DECL extern "C"

#include "a3_class_02124b80.h"
#include "../region.h"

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
extern "C" char data_02124b40[];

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

// rom: 0x020a8904 func_020a8904
void func_020a8904(LayerNode* p_)
{
    A3Page* p = (A3Page*)p_;
    DrawTbl tbl = PageDrawTable;
    u32 vals[10];
    u32 i0;
    void* scr; u32 i; u32 j; int row; void* dst; u32 k; int y;
    for (i0 = 0; i0 < 3; i0++) {
        if (((int (*)(u8))func_020a7324)(i0)) ((void (*)(void*, u8))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, i0);
    }
    if (p->dirty == 0) return;
    u8* w = g_sub;
    p->dirty = 0;
    func_02015d0c(*(u8**)(w + 0xb0) + 0xc, *(void**)g_02180d9c, 0x600);
    func_02015d0c(*(u8**)(w + 0xd0) + 0xc, *(void**)g_02180da0, 0x600);
    A3GFX->scr = *(void**)g_02180d9c;
    scr = *(void**)g_02180da0;
    for (i = 0; i < 3; i++) {
        MI_CpuFill8(vals, 0, sizeof(vals));
        if (((int (*)(u8))func_020a7324)(i)) {
            data_02124bb4[i].id = i + 0x2328;
            row = i * 6;
            y = row + 4;
            func_0209b3d8(A3GFX->scr, 0x13, y, 3, 0x78);
            func_0209b394(A3GFX->scr, 0x15, row + 5, 1, 0x55);
            Slot50* s = &g_021350b0[i];
            vals[0] = s->a;
            vals[1] = *(u16*)&s->xlo;
            if (s->flags & 2) vals[2] = 1;
            if (s->flags & 1) vals[3] = 1;
            if (s->flags & 0x200) vals[4] = 1;
            if (s->flags & 0x400) vals[5] = 1;
            if (s->flags & 0x1000) vals[6] = 1;
            if ((s->attr >> 2) & 3) vals[7] = (s->attr >> 2) & 3;
            if (s->attr & 3) vals[8] = s->attr & 3;
            if ((s->attr >> 4) & 3) vals[9] = (s->attr >> 4) & 3;
            dst = A3GFX->scr;
            for (k = 0; k < 10; k++) {
                DrawRec* r = &tbl.r[k];
                r->fn(r->a, r->b + row, vals[k], dst);
            }
        } else {
            row = i * 6;
            for (j = 0; j < 10; j++) {
                func_0209b394(scr, j + 8, row + 6, 4, 0x22);
                func_0209b394(scr, j + 8, row + 7, 4, 0x42);
            }
            y = row + 4;
            for (k = 0; k < 3; k++) {
                func_0209b394(scr, k + 0x1a, y, 4, 2);
                func_0209b394(scr, k + 0x1a, row + 5, 4, 0x22);
            }
        }
        if (p->sel == i) {
            func_0209b508(scr, 2, y, 0x1c, 4, 4);
        } else if (p->child[p->childCount]->kind == 1) {
            func_0209b4c0(scr, 2, i * 6 + 4, 0x1c, 4);
            func_0209b4c0(A3GFX->scr, 2, i * 6 + 4, 0x1c, 4);
        } else {
            func_0209b508(scr, 2, y, 0x1c, 4, 3);
        }
        if (p->sel == i || p->child[p->childCount]->kind != 1) _Z11Panel_Reseti(i);
    }
    DC_FlushRange(A3GFX->scr, 0x600);
    DC_FlushRange(scr, 0x600);
    Vram_LoadScr(1, A3GFX->scr, 0, 0x600);
    Vram_LoadScr(2, scr, 0, 0x600);
    u8** chr = (u8**)g_02180da4;
    DC_FlushRange(*chr + 0x6400, 0xa80);
    Vram_LoadChr(1, *chr + 0x6400, 0x6400, 0xa80);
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
    Mem_Copy1(&f48, (void*)*cur, 4); (*cur) += 4;
    Mem_Copy1(&f4c, (void*)*cur, 32); (*cur) += 32;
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
    Mem_Copy1((void*)*cur, &f48, 4); (*cur) += 4;
    Mem_Copy1((void*)*cur, &f4c, 32); (*cur) += 32;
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
        *(void**)&g_0217e3d4 = data_02124b40;
        *(void**)&g_0217e3d4 = data_02124af8;
        g_0217e2d4[3] |= 1;
    }
    ((void (*)(LayerNode*))Node_Reset)(self);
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
int func_020a9064(LayerNode* p_)
{
    A3Pick* p = (A3Pick*)p_;
    W7Idx6 sel = data_020de788;
    W7Idx6 chr = data_020de7c0;
    u32 i;
    switch (p->state) {
    case 0: {
        func_020a94a4(p_);
        s32 y2, x2;
        u32 k = *(u32*)data_020de848;
        s32 y = data_020de85c.y << 12;
        s32 x = data_020de85c.x << 12;
        Vram_Blit(data_0217fe14, x, y, k, 1);
        Vram_Blit(data_0217fe6c, x, y, k, 1);
        for (i = 0; i < 3; i++) {
            Vram_Blit(&g_layers[(u8)i], data_020de8fc[i].x << 12, data_020de8fc[i].y << 12, k, 1);
            y2 = data_020de92c[i].y << 12;
            x2 = data_020de92c[i].x << 12;
            Vram_Blit(&g_layers[chr.v[i][0]], x2, y2, k, 1);
            Vram_Blit(&g_layers[chr.v[i][1]], x2, y2, k, 1);
        }
        p->state++;
        break;
    }
    case 1:
        if (((int (*)(void*))Vram_LayerFree)(data_0217eef4) == 0x1000) {
            for (i = 0; i < 3; i++) {
                g_layers[(u8)i].visible = 1;
                g_layers[chr.v[i][0]].visible = 1;
                g_layers[chr.v[i][1]].visible = 1;
            }
            p->lay[0x43] = 1;
            func_020ace40(p->lay);
            func_02053258(0x834);
        }
        break;
    }
    for (int j = 0; j < 3; j++) {
        if (p->cur == j) ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, sel.v[j][0]);
        else ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, sel.v[j][1]);
    }
    return 0;
}

// rom: 0x020a92e0 func_020a92e0
void func_020a92e0(LayerNode* p_, int mode)
{
    W7Idx6 idx = *(W7Idx6*)data_020de790;
    u32 i;
    switch (mode) {
    case 0: {
        u32 k = *(u32*)data_020de838;
        for (i = 0; i < 3; i++) {
            TileBlock* a = &g_layers[idx.v[i][0]];
            TileBlock* b = &g_layers[idx.v[i][1]];
            s32 x, y, y2;
            a->visible = 1;
            b->visible = 1;
            a->src = 0;
            a->bankA = x = data_020de8cc[i].x << 12;
            a->bankB = y2 = (data_020de8cc[i].y + 0x90) << 12;
            y = data_020de8cc[i].y << 12;
            b->src = 0; b->bankA = x; b->bankB = y2;
            Vram_Blit(a, x, y, k, 2);
            Vram_Blit(b, x, y, k, 2);
        }
        break;
    }
    case 1: {
        u32 j;
        u32 k = *(u32*)data_020de848;
        for (j = 0; j < 3; j++) {
            i = j; // ponytail: second counter only for mwcc's register choice (i in r7, k in r8)
            s32 y = (data_020de8cc[i].y + 0x90) << 12;
            s32 x = data_020de8cc[i].x << 12;
            Vram_Blit(&g_layers[idx.v[i][0]], x, y, k, 1);
            Vram_Blit(&g_layers[idx.v[i][1]], x, y, k, 1);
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
void func_020a9aa0(LayerNode* p_)
{
    A3Pan* p = (A3Pan*)p_;
    void* scr; u32 i; u32 j; u32 row; u32 n;
    if (p->dirty == 0) return;
    u8* w = g_sub;
    n = 0;
    p->dirty = 0;
    void** bg0 = (void**)g_02180d9c;
    MIi_CpuCopyFast(*(u8**)(w + 0xb0) + 0xc, *bg0, 0x600);
    MIi_CpuCopyFast(*(u8**)(w + 0xd0) + 0xc, *(void**)g_02180da0, 0x600);
    A3GFX->scr = *bg0;
    scr = *(void**)g_02180da0;
    for (i = 0; i < p->count; i++) {
        row = i * 6;
        for (j = 0; j < 10; j++) {
            func_0209b394(scr, j + 8, row + 6, 0xd, 0x22);
            func_0209b394(scr, j + 8, row + 7, 0xd, 0x42);
        }
        for (j = 0; j < 3; j++) {
            func_0209b394(scr, j + 0x1a, row + 4, 4, 2);
            func_0209b394(scr, j + 0x1a, row + 5, 4, 0x22);
        }
        if (p->cur == i) func_0209b508(scr, 2, row + 4, 0x1c, 4, 4);
        else func_0209b508(scr, 2, row + 4, 0x1c, 4, 3);
        _Z11Panel_Reseti(n);
        n++;
    }
    for (i = p->count; i < 3; i++) func_0209b4c0(scr, 2, i * 6 + 4, 0x1c, 4);
    DC_FlushRange(A3GFX->scr, 0x600);
    Vram_LoadScr(1, A3GFX->scr, 0, 0x600);
    DC_FlushRange(scr, 0x600);
    Vram_LoadScr(2, scr, 0, 0x600);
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
asm int func_020a9e0c(LayerNode* p_)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0xc
    ldr r1, =data_020de7a8
    mov r10, r0
    ldrb r6, [r1]
    ldrb r5, [r1, #1]
    ldrb r4, [r1, #2]
    ldrb r3, [r1, #3]
    ldrb r2, [r1, #4]
    ldrb r1, [r1, #5]
    ldrb r0, [r10, #0x5d]
    strb r6, [sp, #4]
    strb r5, [sp, #5]
    strb r4, [sp, #6]
    strb r3, [sp, #7]
    strb r2, [sp, #8]
    strb r1, [sp, #9]
    cmp r0, #0xa
    ldrsb sb, [r10, #0x5b]
    mov r4, #0x58
    mov r8, #1
    ldr r6, =REGW_DATA(0x217e6f0)
    mov r5, #0
    add r7, sp, #4
    bgt _L20a9e94
    cmp r0, #0xa
    bge _L20aa248
    cmp r0, #0
    bgt _L20a9e88
    beq _L20a9ea4
    b _L20aa3d0
_L20a9e88:
    cmp r0, #5
    beq _L20aa048
    b _L20aa3d0
_L20a9e94:
    cmp r0, #0xf
    bgt _L20aa3d0
    beq _L20aa300
    b _L20aa3d0
_L20a9ea4:
    ldr r0, [r10, #8]
    ldr sb, =REGW_DATA(0x217fe48)
    strb r8, [r0, #0x42]
    ldr r0, [r10, #0x30]
    ldr r2, [sb]
    add r1, r0, #1
    add r0, r10, r0, lsl #2
    str r1, [r10, #0x30]
    str r2, [r0, #0x34]
    ldr r4, =REGW_DATA(0x217fea0)
    ldr r0, [r10, #0x30]
    ldr r2, [r4]
    add r1, r0, #1
    str r1, [r10, #0x30]
    add r0, r10, r0, lsl #2
    str r2, [r0, #0x34]
    strb r8, [r6, #0xe8f]
    ldr r0, =REGW_DATA(0x217f6f0)
    mov r8, r5
    ldr r1, =data_020de85c
    str r8, [r0, #0x74c]
    ldr r2, [r1]
    ldr ip, =data_020de864
    mov r2, r2, lsl #0xc
    str r2, [r0, #0x754]
    ldr r3, [r1, #4]
    ldr r1, [ip]
    mov r3, r3, lsl #0xc
    str r3, [sb]
    ldr r11, =data_020de834
    str r8, [r0, #0x7a4]
    str r2, [r0, #0x7ac]
    str r3, [r4]
    ldr r0, =data_020de83c
    ldr r2, [ip, #4]
    ldr sb, [r11]
    ldr r4, [r0]
    add r3, r2, sb
    mov sb, r3, lsl #0xc
    str r8, [r6, #0xeb4]
    mov r1, r1, lsl #0xc
    str r1, [r6, #0xebc]
    str sb, [r6, #0xec0]
    mov r6, #2
    ldr r0, =REGW_DATA(0x217f57c)
    mov r3, r4
    mov r2, r2, lsl #0xc
    str r6, [sp]
    bl Vram_Blit
    ldr r1, =data_020de84c
    ldr r0, =REGW_DATA(0x217f314)
    ldr r2, [r1, #4]
    ldr sb, [r1]
    mov r3, r4
    str r6, [sp]
    mov r1, sb, lsl #0xc
    mov r2, r2, lsl #0xc
    bl Vram_Blit
    strb r8, [r10, #0x5b]
    bl func_020a72f0
    rsb r0, r0, #3
    ldr r6, =REGW_DATA(0x217eb2c)
    ldr r4, =data_020de92c
    mov sb, r8
    strb r0, [r10, #0x5a]
    mov r11, #1
_L20a9fac:
    and r0, r8, #0xff
    bl func_020a7324
    cmp r0, #0
    bne _L20aa018
    ldrb r2, [r7, r8, lsl #1]
    add r0, r7, r8, lsl #1
    mov r1, #0x58
    mla r3, r2, r1, r6
    add r2, r10, sb
    strb r8, [r2, #0x58]
    add r1, r4, sb, lsl #3
    ldr r2, [r4, sb, lsl #3]
    ldr r1, [r1, #4]
    ldrb r0, [r0, #1]
    mov ip, #0x58
    mov r2, r2, lsl #0xc
    str r5, [r3, #0x28]
    mla ip, r0, ip, r6
    mov r1, r1, lsl #0xc
    str r2, [r3, #0x30]
    str r1, [r3, #0x34]
    str r5, [ip, #0x28]
    str r2, [ip, #0x30]
    str r1, [ip, #0x34]
    strb r11, [r3, #3]
    strb r11, [ip, #3]
    add sb, sb, #1
_L20aa018:
    add r8, r8, #1
    cmp r8, #3
    blt _L20a9fac
    ldr r0, =0x836
    mov r1, #5
    strb r1, [r10, #0x5d]
    bl func_02053258
    mov r0, r10
    bl func_020a9ce0
    mov r0, #1
    strb r0, [r10, #0x5f]
    b _L20aa3d0
_L20aa048:
    ldr r11, =REGW_DATA(0x217f57c)
    mov r0, r11
    bl Vram_LayerFree
    cmp r0, #0x1000
    bne _L20aa3d0
    ldr r0, =REGW_DATA(0x212c510)
    ldrh r0, [r0]
    cmp r0, #0x40
    bgt _L20aa090
    bge _L20aa0a4
    cmp r0, #2
    bgt _L20aa1d4
    cmp r0, #1
    blt _L20aa1d4
    beq _L20aa164
    cmp r0, #2
    beq _L20aa0b4
    b _L20aa1d4
_L20aa090:
    cmp r0, #0x80
    ldreqsb r0, [r10, #0x5b]
    addeq r0, r0, #1
    streqb r0, [r10, #0x5b]
    b _L20aa1d4
_L20aa0a4:
    ldrsb r0, [r10, #0x5b]
    sub r0, r0, #1
    strb r0, [r10, #0x5b]
    b _L20aa1d4
_L20aa0b4:
    mov r0, #0x44
    bl a5_sound
    ldr r3, =data_020de864
    ldr r2, =data_020de834
    ldr r1, [r3]
    ldr r0, =data_020de844
    ldr r3, [r3, #4]
    ldr r2, [r2]
    ldr r4, [r0]
    add r2, r3, r2
    mov r0, r11
    mov r1, r1, lsl #0xc
    mov r3, r4
    mov r2, r2, lsl #0xc
    str r8, [sp]
    bl Vram_Blit
    ldr r1, =data_020de84c
    mov r3, r4
    ldmia r1, {r2, r4}
    mov r1, r2, lsl #0xc
    ldr r2, =data_020de840
    ldr r0, =REGW_DATA(0x217f314)
    ldr r2, [r2]
    str r8, [sp]
    add r2, r4, r2
    mov r2, r2, lsl #0xc
    bl Vram_Blit
    mov r0, #0x58
    ldr r6, =REGW_DATA(0x217eb2c)
    mov r11, r5
    mov r1, r0
_L20aa130:
    add r2, r7, r11, lsl #1
    ldrb r8, [r7, r11, lsl #1]
    ldrb r3, [r2, #1]
    add r11, r11, #1
    mla r4, r8, r0, r6
    mla r2, r3, r1, r6
    strb r5, [r4, #3]
    strb r5, [r2, #3]
    cmp r11, #3
    blt _L20aa130
    mov r0, #0xf
    strb r0, [r10, #0x5d]
    b _L20aa1d4
_L20aa164:
    mov r8, r5
    mov ip, #0xa
    mov r11, #0x3c
    mov r1, r8
    mov r2, r8
    mov r3, r8
    mov r0, #3
    strb ip, [r10, #0x5d]
    strb r11, [r10, #0x5e]
    bl Node_Scroll
    ldr r1, =0x4001000
    ldr r0, [r1]
    bic r0, r0, #0x1f00
    orr r0, r0, #0x1900
    str r0, [r1]
    strb r8, [r6, #0xe8f]
    ldr r6, =REGW_DATA(0x217eb2c)
    mov r0, r4
_L20aa1ac:
    add r1, r7, r8, lsl #1
    ldrb r11, [r7, r8, lsl #1]
    ldrb r2, [r1, #1]
    add r8, r8, #1
    mla r3, r11, r0, r6
    mla r1, r2, r4, r6
    strb r5, [r3, #3]
    strb r5, [r1, #3]
    cmp r8, #3
    blt _L20aa1ac
_L20aa1d4:
    ldrb r2, [r10, #0x5a]
    mov r1, #0
    add r0, r10, #0x5b
    sub r2, r2, #1
    mov r2, r2, lsl #0x18
    mov r2, r2, asr #0x18
    mov r5, #1
    mov r4, r1
    bl Node_Sync2
    ldrsb r0, [r10, #0x5b]
    cmp r0, sb
    beq _L20aa210
    mov r0, #0x3d
    strb r5, [r10, #0x5f]
    bl a5_sound
_L20aa210:
    ldr r0, =REGW_DATA(0x217e6f0)
    ldr r2, =data_020de914
    str r4, [r0, #0x56c]
    ldrsb r3, [r10, #0x5b]
    ldr r1, =data_020de918
    ldr r2, [r2, r3, lsl #3]
    ldr r1, [r1, r3, lsl #3]
    mov r2, r2, lsl #0xc
    str r2, [r0, #0x574]
    mov r2, r1, lsl #0xc
    mov r1, #3
    str r2, [r0, #0x578]
    bl _Z15Scene7_AddEntryP9SceneWorki
    b _L20aa3d0
_L20aa248:
    strb r5, [r6, #0xc27]
    ldrb r0, [r10, #0x5e]
    cmp r0, #0x1e
    bne _L20aa26c
    ldr r0, =REGW_DATA(0x21806f0)
    add r1, r10, sb
    ldrb r0, [r0, #0x53d]
    ldrb r1, [r1, #0x58]
    bl func_020a7370
_L20aa26c:
    ldrb r0, [r10, #0x5e]
    sub r0, r0, #1
    strb r0, [r10, #0x5e]
    tst r0, #0xff
    bne _L20aa3d0
    ldr r0, [r10, #0x30]
    ldr r1, =REGW_DATA(0x217f6f0)
    sub r0, r0, #1
    sub r0, r0, #1
    str r0, [r10, #0x30]
    strb r8, [r6, #0xc27]
    ldr r0, =data_020de85c
    str r5, [r1, #0x74c]
    ldr r2, [r0]
    mov r2, r2, lsl #0xc
    str r2, [r1, #0x754]
    ldr r0, [r0, #4]
    mov r0, r0, lsl #0xc
    str r0, [r1, #0x758]
    str r5, [r1, #0x7a4]
    str r2, [r1, #0x7ac]
    str r0, [r1, #0x7b0]
    ldr r4, [r10, #8]
    mov r0, r4
    bl func_020ace40
    strb r5, [r4, #0x42]
    strb r8, [r4, #0x43]
    mov r0, r4
    strb r5, [r4, #0x40]
    ldr r1, [r0]
    ldr r1, [r1, #0xc]
    blx r1
    strb r5, [r10, #0x5b]
    bl func_020ac308
    add sp, sp, #0xc
    mov r0, r5
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20aa300:
    ldr r0, =REGW_DATA(0x217f57c)
    bl Vram_LayerFree
    cmp r0, #0x1000
    bne _L20aa3d0
    ldr r1, =data_020de84c
    ldr r0, =data_020de83c
    ldr r2, [r1, #4]
    ldr r6, [r1]
    mov r4, #2
    ldr r3, [r0]
    ldr r0, =REGW_DATA(0x217f314)
    str r4, [sp]
    mov r1, r6, lsl #0xc
    mov r2, r2, lsl #0xc
    bl Vram_Blit
    ldr r0, [r10, #0x30]
    ldr r3, =REGW_DATA(0x217fea0)
    sub r0, r0, #1
    sub r1, r0, #1
    str r0, [r10, #0x30]
    add r0, r10, r0, lsl #2
    ldr r2, [r0, #0x34]
    add r0, r10, r1, lsl #2
    str r2, [r3]
    str r1, [r10, #0x30]
    ldr r2, [r0, #0x34]
    ldr r0, =REGW_DATA(0x217f6f0)
    mov r1, r5
    str r2, [r0, #0x758]
    ldr r2, [r3]
    ldr r0, [r10, #8]
    rsb r2, r2, #0
    strb r5, [r0, #0x42]
    mov r6, r2, asr #0xc
    ldr r0, [r10, #8]
    mov r2, r6
    bl func_020a7918
    ldr r0, [r10, #8]
    mov r1, r5
    mov r2, r6
    bl func_020a79d8
    ldr r0, [r10, #8]
    strb r8, [r0, #0x43]
    ldr r0, [r10, #8]
    bl func_020a777c
    mov r0, r10
    bl func_020a9494
    ldr r1, =0x835
    add sp, sp, #0xc
    mov r0, r4
    strh r1, [r10, #0x60]
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20aa3d0:
    mov r0, r10
    ldr r6, =REGW_DATA(0x217e6f0)
    bl func_020a9aa0
    ldrb r0, [r10, #0x5a]
    mov r4, #0
    cmp r0, #0
    ble _L20aa42c
    add r5, sp, #4
_L20aa3f0:
    ldrsb r0, [r10, #0x5b]
    add r1, r10, r4
    ldrb r1, [r1, #0x58]
    cmp r0, r4
    bne _L20aa40c
    ldrb r1, [r5, r1, lsl #1]
    b _L20aa414
_L20aa40c:
    add r0, r5, r1, lsl #1
    ldrb r1, [r0, #1]
_L20aa414:
    mov r0, r6
    bl _Z15Scene7_AddEntryP9SceneWorki
    ldrb r0, [r10, #0x5a]
    add r4, r4, #1
    cmp r4, r0
    blt _L20aa3f0
_L20aa42c:
    mov r0, r6
    mov r1, #0x1e
    bl _Z15Scene7_AddEntryP9SceneWorki
    mov r0, r6
    mov r1, #0x17
    bl _Z15Scene7_AddEntryP9SceneWorki
    mov r0, #0
    add sp, sp, #0xc
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// rom: 0x020aa4ac func_020aa4ac
asm int func_020aa4ac(LayerNode* p_)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x1c
    ldr r4, =data_020de784
    ldr r3, =data_020de7b0
    mov r10, r0
    ldrb r0, [r4, #2]
    ldrb r2, [r4]
    ldrb r1, [r4, #1]
    ldrb r11, [r4, #3]
    ldrb sb, [r3]
    ldrb r8, [r3, #1]
    ldrb r7, [r3, #2]
    ldrb r6, [r3, #3]
    ldrb r5, [r3, #4]
    ldrb r4, [r3, #5]
    ldrb r3, [r10, #0x5d]
    strb r0, [sp, #0x18]
    ldrsb r0, [r10, #0x5b]
    strb r6, [sp, #0x13]
    strb r5, [sp, #0x14]
    str r0, [sp, #8]
    mov r0, #0
    strb r4, [sp, #0x15]
    strb r2, [sp, #0x16]
    strb r1, [sp, #0x17]
    strb r11, [sp, #0x19]
    strb sb, [sp, #0x10]
    strb r8, [sp, #0x11]
    strb r7, [sp, #0x12]
    cmp r3, #5
    mov r5, #1
    mov r4, #0x58
    add r6, sp, #0x16
    str r0, [sp, #0xc]
    bgt _L20aa550
    cmp r3, #5
    ldrge r5, =REGW_DATA(0x217eb2c)
    bge _L20aa6cc
    cmp r3, #0
    beq _L20aa584
    b _L20aaa54
_L20aa550:
    cmp r3, #0x14
    bgt _L20aa578
    cmp r3, #0xf
    blt _L20aaa54
    beq _L20aa880
    cmp r3, #0x10
    beq _L20aa8c4
    cmp r3, #0x14
    beq _L20aa910
    b _L20aaa54
_L20aa578:
    cmp r3, #0x19
    beq _L20aaa00
    b _L20aaa54
_L20aa584:
    ldr r0, =data_020de83c
    ldr r7, [sp, #0xc]
    ldr r11, [r0]
_L20aa590:
    ldr r0, =data_020de8bc
    ldrb r2, [r6, r7, lsl #1]
    add r0, r0, r7, lsl #3
    ldr r1, [r0, #4]
    ldr r0, =REGW_DATA(0x217eb2c)
    mla r0, r2, r4, r0
    strb r5, [r0, #3]
    mov r2, #0
    str r2, [r0, #0x28]
    ldr r2, =data_020de8bc
    ldr r3, [r2, r7, lsl #3]
    add r2, r1, #0x40
    mov r8, r3, lsl #0xc
    mov r1, r1, lsl #0xc
    str r1, [sp, #4]
    mov sb, r2, lsl #0xc
    str r8, [r0, #0x30]
    str sb, [r0, #0x34]
    mov r1, #2
    str r1, [sp]
    ldr r2, [sp, #4]
    mov r1, r8
    mov r3, r11
    bl Vram_Blit
    add r0, r6, r7, lsl #1
    ldrb ip, [r0, #1]
    ldr r0, =REGW_DATA(0x217eb2c)
    ldr r2, [sp, #4]
    mla r0, ip, r4, r0
    strb r5, [r0, #3]
    mov ip, #0
    str ip, [r0, #0x28]
    str r8, [r0, #0x30]
    mov r1, r8
    mov r3, r11
    str sb, [r0, #0x34]
    mov r8, #2
    str r8, [sp]
    bl Vram_Blit
    add r7, r7, #1
    cmp r7, #2
    blo _L20aa590
    ldr r1, =data_020de864
    ldr r0, =data_020de834
    ldr r2, =REGW_DATA(0x217e6f0)
    ldr r4, [r1, #4]
    ldr r0, [r0]
    ldr r6, [r1]
    add r3, r4, r0
    strb r5, [r2, #0xee7]
    mov r0, #0
    str r0, [r2, #0xf0c]
    mov r1, r6, lsl #0xc
    mov r0, r3, lsl #0xc
    str r1, [r2, #0xf14]
    str r0, [r2, #0xf18]
    mov r2, r4, lsl #0xc
    mov r4, r8
    ldr r0, =REGW_DATA(0x217f5d4)
    mov r3, r11
    str r4, [sp]
    bl Vram_Blit
    ldr r1, =data_020de84c
    ldr r0, =REGW_DATA(0x217f314)
    ldr r2, [r1, #4]
    ldr r4, [r1]
    mov r3, r11
    mov r1, r4, lsl #0xc
    mov r4, r8
    mov r2, r2, lsl #0xc
    str r4, [sp]
    bl Vram_Blit
    ldr r0, =0x838
    bl func_02053258
    mov r0, #5
    strb r0, [r10, #0x5d]
    mov r0, #0
_L20aa6c4:
    strb r0, [r10, #0x5b]
    b _L20aaa54
_L20aa6cc:
    and r1, r2, #0xff
    mla r0, r1, r4, r5
    bl Vram_LayerFree
    cmp r0, #0x1000
    bne _L20aaa54
    ldr r0, =REGW_DATA(0x212c510)
    ldrh r0, [r0]
    cmp r0, #0x10
    bgt _L20aa718
    bge _L20aa72c
    cmp r0, #2
    bgt _L20aa81c
    cmp r0, #1
    blt _L20aa81c
    beq _L20aa73c
    cmp r0, #2
    moveq r0, #0x14
    streqb r0, [r10, #0x5d]
    b _L20aa81c
_L20aa718:
    cmp r0, #0x20
    ldreqsb r0, [r10, #0x5b]
    subeq r0, r0, #1
    streqb r0, [r10, #0x5b]
    b _L20aa81c
_L20aa72c:
    ldrsb r0, [r10, #0x5b]
    add r0, r0, #1
    strb r0, [r10, #0x5b]
    b _L20aa81c
_L20aa73c:
    ldrsb r0, [r10, #0x5b]
    cmp r0, #0
    moveq r0, #0x14
    streqb r0, [r10, #0x5d]
    beq _L20aa81c
    cmp r0, #1
    bne _L20aa81c
    ldr r7, =0x4001000
    ldr r1, [sp, #0xc]
    ldr r0, [r7]
    mov r2, r1
    bic r0, r0, #0x1f00
    orr r0, r0, #0x1900
    str r0, [r7]
    mov r8, #0xf
    mov r7, #0x3c
    mov r3, r1
    mov r0, #7
    strb r8, [r10, #0x5d]
    strb r7, [r10, #0x5e]
    bl Node_Scroll
    ldr sb, [sp, #0xc]
    mov r3, #0
    mov r0, r4
_L20aa79c:
    add r1, r6, sb, lsl #1
    ldrb r8, [r6, sb, lsl #1]
    ldrb r2, [r1, #1]
    add sb, sb, #1
    mla r7, r8, r0, r5
    mla r1, r2, r4, r5
    strb r3, [r7, #3]
    strb r3, [r1, #3]
    cmp sb, #2
    blt _L20aa79c
    mov r4, #0x58
    ldr r0, =REGW_DATA(0x217eb2c)
    mov r2, #0
    add r1, sp, #0x10
    mov r5, r4
    mov r6, r4
_L20aa7dc:
    add r7, r1, r3, lsl #1
    ldrb r11, [r1, r3, lsl #1]
    ldrb r7, [r7, #1]
    and r8, r3, #0xff
    mla sb, r11, r4, r0
    add r3, r3, #1
    strb r2, [sb, #3]
    mla sb, r7, r5, r0
    mla r7, r8, r6, r0
    strb r2, [sb, #3]
    strb r2, [r7, #3]
    cmp r3, #3
    blt _L20aa7dc
    ldr r0, =REGW_DATA(0x217e6f0)
    strb r2, [r0, #0xee7]
    strb r2, [r0, #0xc27]
_L20aa81c:
    mov r1, #0
    add r0, r10, #0x5b
    mov r2, #1
    mov r4, r1
    bl Node_Sync2
    ldrsb r1, [r10, #0x5b]
    ldr r0, [sp, #8]
    cmp r0, r1
    beq _L20aa848
    mov r0, #0x3d
    bl a5_sound
_L20aa848:
    ldr r0, =REGW_DATA(0x217e6f0)
    ldr r2, =data_020de86c
    str r4, [r0, #0x56c]
    ldrsb r3, [r10, #0x5b]
    ldr r1, =data_020de870
    ldr r2, [r2, r3, lsl #3]
    ldr r1, [r1, r3, lsl #3]
    mov r2, r2, lsl #0xc
    str r2, [r0, #0x574]
    mov r2, r1, lsl #0xc
    mov r1, #3
    str r2, [r0, #0x578]
    bl _Z15Scene7_AddEntryP9SceneWorki
    b _L20aaa54
_L20aa880:
    ldrb r0, [r10, #0x5e]
    cmp r0, #0x1e
    bne _L20aa898
    ldr r0, =REGW_DATA(0x21806f0)
    ldrb r0, [r0, #0x53d]
    bl func_020a73ec
_L20aa898:
    ldrb r0, [r10, #0x5e]
    sub r0, r0, #1
    strb r0, [r10, #0x5e]
    tst r0, #0xff
    bne _L20aaa54
    mov r1, #2
    mov r0, #0x10
    strb r1, [r10, #0x5e]
    strb r0, [r10, #0x5d]
    bl func_020ac308
    b _L20aaa54
_L20aa8c4:
    ldrb r0, [r10, #0x5e]
    sub r0, r0, #1
    strb r0, [r10, #0x5e]
    tst r0, #0xff
    bne _L20aaa54
    ldr r4, [r10, #8]
    mov r0, r4
    bl func_020ace40
    ldr r0, [sp, #0xc]
    ldr r1, [sp, #0xc]
    strb r0, [r4, #0x42]
    strb r5, [r4, #0x43]
    mov r0, r4
    strb r1, [r4, #0x40]
    ldr r1, [r0]
    ldr r1, [r1, #0xc]
    blx r1
    ldr r0, [sp, #0xc]
    b _L20aa6c4
_L20aa910:
    ldr r0, =data_020de844
    ldr r7, [sp, #0xc]
    ldr sb, [r0]
_L20aa91c:
    ldr r0, =data_020de8bc
    ldrb r1, [r6, r7, lsl #1]
    add r0, r0, r7, lsl #3
    ldr r2, [r0, #4]
    ldr r0, =REGW_DATA(0x217eb2c)
    add r2, r2, #0x40
    mla r0, r1, r4, r0
    ldr r1, =data_020de8bc
    mov r8, r2, lsl #0xc
    ldr r1, [r1, r7, lsl #3]
    mov r2, r8
    mov r11, r1, lsl #0xc
    mov r1, r11
    mov r3, sb
    str r5, [sp]
    bl Vram_Blit
    add r0, r6, r7, lsl #1
    mov r2, r8
    ldrb r8, [r0, #1]
    ldr r0, =REGW_DATA(0x217eb2c)
    mov r1, r11
    mla r0, r8, r4, r0
    mov r3, sb
    str r5, [sp]
    bl Vram_Blit
    add r7, r7, #1
    cmp r7, #2
    blo _L20aa91c
    ldr r1, =data_020de864
    ldr r0, =data_020de834
    ldr r2, [r1, #4]
    ldr r0, [r0]
    ldr r1, [r1]
    add r2, r2, r0
    ldr r0, =REGW_DATA(0x217f5d4)
    mov r3, sb
    mov r1, r1, lsl #0xc
    mov r2, r2, lsl #0xc
    str r5, [sp]
    bl Vram_Blit
    ldr r1, =data_020de84c
    ldr r0, =data_020de840
    ldr r4, [r1]
    ldr r2, [r1, #4]
    ldr r1, [r0]
    ldr r0, =REGW_DATA(0x217f314)
    add r2, r2, r1
    mov r3, sb
    mov r1, r4, lsl #0xc
    mov r2, r2, lsl #0xc
    str r5, [sp]
    bl Vram_Blit
    mov r0, #0x44
    bl a5_sound
    mov r0, #0x19
    strb r0, [r10, #0x5d]
    b _L20aaa54
_L20aaa00:
    ldr r0, =REGW_DATA(0x217eb2c)
    and r1, r2, #0xff
    mla r0, r1, r4, r0
    bl Vram_LayerFree
    cmp r0, #0x1000
    bne _L20aaa54
    ldr r1, =data_020de84c
    ldr r0, =data_020de83c
    ldr r2, [r1, #4]
    ldr r4, [r1]
    ldr r1, =0x835
    ldr r3, [r0]
    strh r1, [r10, #0x60]
    mov r5, #2
    mov r1, r4, lsl #0xc
    mov r4, #1
    ldr r0, =REGW_DATA(0x217f314)
    mov r2, r2, lsl #0xc
    str r5, [sp]
    str r4, [sp, #0xc]
    bl Vram_Blit
_L20aaa54:
    ldr r5, =REGW_DATA(0x217e6f0)
    mov r6, #0
    add r4, sp, #0x16
_L20aaa60:
    ldrsb r0, [r10, #0x5b]
    cmp r0, r6
    bne _L20aaa74
    ldrb r1, [r4, r6, lsl #1]
    b _L20aaa7c
_L20aaa74:
    add r0, r4, r6, lsl #1
    ldrb r1, [r0, #1]
_L20aaa7c:
    mov r0, r5
    bl _Z15Scene7_AddEntryP9SceneWorki
    add r6, r6, #1
    cmp r6, #2
    blt _L20aaa60
    ldr r0, =REGW_DATA(0x217e6f0)
    mov r1, #0x1f
    bl _Z15Scene7_AddEntryP9SceneWorki
    ldr r0, [sp, #0xc]
    add sp, sp, #0x1c
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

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
    Cls_02124b14_vf04(), Cls_02124af0_vf05(), Cls_02124af0_vf06();
extern "C" void (*data_02124b1c[7])() = {
    Cls_02124b14_vf00, Cls_02124b14_vf01, Cls_02124b14_vf02, Cls_02124b14_vf03,
    Cls_02124b14_vf04, Cls_02124af0_vf05, Cls_02124af0_vf06,
};

// Itanium name for the same reason as Cls_02124b5c::vf00: keeps the vtable in the gap.
// Two function-local statics: a base node at g_0217e2d4+0x80 (guard word [2]) and a
// Cls_02124b14 at g_0217e498 (guard word [4], dead base-vptr store first).
// rom: 0x020aab80 Cls_02124af0::vf00
extern "C" void _ZN12Cls_02124af04vf00Ev(LayerNode* self)
{
    if ((g_0217e2d4[2] & 1) == 0) {
        g_0217e2d4[32] = (u32)data_02124b40;
        g_0217e2d4[2] |= 1;
    }
    if ((g_0217e2d4[4] & 1) == 0) {
        *(void**)g_0217e498 = data_02124b40;
        *(void**)g_0217e498 = data_02124b1c;
        g_0217e2d4[4] |= 1;
    }
    ((void (*)(LayerNode*))Node_Reset)(self);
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

// AF fields used here: +0x34 next node, +0x38 undo depth, +0x3c int undo stack[],
// +0x5c u8 timer, +0x5d s8 cursor, +0x5e u8 state.
// rom: 0x020ab190 Cls_02124af0::vf01
void Cls_02124af0::vf01()
{
    A3Menu menu = *(const A3Menu*)data_020de780;
    int session = ((int (*)(void))GetWirelessSession)();
    int state = ((int (*)(void))Game_MgrCheck)();
    switch (AF(u8, 0x5e)) {
    case 0:
        func_020ab4c4(this);
        ((void (*)(void*))func_020aad08)(this);
        AF(u8, 0x5e) = 2;
        break;
    case 1:
        ((void (*)(void*))func_020aaf4c)(this);
        AF(u8, 0x5e) = 2;
        break;
    case 2: {
        *(vu32*)0x04001000 = (*(vu32*)0x04001000 & ~0x1f00) | 0x1900;
        if (((int (*)(void*))Vram_LayerFree)(data_0217f1b4) != 0x1000)
            break;
        s8 sel = AF(s8, 0x5d);
        switch (*(u16*)REGW_DATA(0x212c510)) {
        case 0x80:
            AF(s8, 0x5d) = sel + 1;
            break;
        case 0x40:
            AF(s8, 0x5d) = sel - 1;
            break;
        case 2:
            AF(u8, 0x5e) = 3;
            ((void (*)(void*))func_020ab098)(this);
            a5_sound(0x44);
            break;
        case 1:
            if (sel == 0) {
                if (state == 0) {
                    wifi_Enable(session, 0);
                    AF(u8, 0x5e) = 4;
                    { s8 v = AF(s8, 0x5d); int n = AF(int, 0x38)++; (&AF(int, 0x3c))[n] = v; }
                    ((void (*)(void*))func_020aae54)(this);
                    a5_sound(0x3e);
                }
            } else if (sel == 1) {
                AF(u8, 0x5e) = 5;
                func_020280f0(5);
                { s8 v = AF(s8, 0x5d); int n = AF(int, 0x38)++; (&AF(int, 0x3c))[n] = v; }
                ((void (*)(void*))func_020aae54)(this);
                a5_sound(0x3e);
            }
            break;
        }
        if (((int (*)(void))Vram_TryLock)())
            Node_Sync2(&AF(u8, 0x5d), 0, 1);
        else
            Node_Sync2(&AF(u8, 0x5d), 1, 1);
        if (sel != AF(s8, 0x5d))
            a5_sound(0x3d);
        A3_SCENE.layer[3].src = 0;
        A3_SCENE.layer[3].bankA = data_020de88c[AF(s8, 0x5d)].x << 12;
        A3_SCENE.layer[3].bankB = data_020de88c[AF(s8, 0x5d)].y << 12;
        ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, 3);
        break;
    }
    case 3:
        if (((int (*)(void*))Vram_LayerFree)(data_0217f1b4) == 0x1000)
            func_020ace40(g_0217e6f0);
        break;
    case 4:
        if (((int (*)(void*))Vram_LayerFree)(data_0217f1b4) == 0x1000 && state == 2)
            Node_Attach(g_0217e6f0, AF(void*, 0x34));
        break;
    case 5:
        if (func_020280e0() & 0x40) {
            g_0212c7c8[0] = L_02084600(func_020280e0() & 0xf);
            Field_LeaveField();
            AF(u8, 0x5e) = 6;
        }
        break;
    case 6:
        if (((int (*)(void))Field_IsBusy)()) {
            func_0202809c();
            AF(u8, 0x5c) = 1;
            AF(u8, 0x5e) = 7;
        }
        break;
    case 7:
        if (--AF(u8, 0x5c) == 0)
            g_namebase[0x53e] = 0x84;
        break;
    }
    for (int i = 0; i < 2; i++) {
        if (AF(s8, 0x5d) == i)
            ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, menu.v[i][0]);
        else
            ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, menu.v[i][1]);
    }
    ((void (*)(void*, int))_Z15Scene7_AddEntryP9SceneWorki)(g_0217e6f0, 0x17);
}
