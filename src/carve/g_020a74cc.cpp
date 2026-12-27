extern "C" unsigned char _ZTV9LayerNode[];
#pragma RTTI off
#include "scene_node.h"
struct ScreenOffsetPair { int x, y; };
struct ScreenPositionRecord { int mode; int pad04; int x, y; unsigned char tail[0x48]; };
struct ScreenScenePositions { unsigned char prefix[0x464]; ScreenPositionRecord records[3]; };
extern "C" const ScreenOffsetPair data_020de8fc[];
extern "C" ScreenScenePositions g_scene;
struct ScreenCharacterData { unsigned char prefix[0x10]; unsigned int size; void* payload; };
struct ScreenSubAssets { unsigned char prefix[0xa8]; ScreenCharacterData* character; };
struct ScreenSubTail { unsigned char prefix[0xd0]; unsigned char immediateMode; };
extern "C" ScreenSubAssets g_sub;
extern "C" ScreenSubTail g_subTail;
class ScreenNode {
public:
 virtual void vf00();
 virtual void vf01();
 virtual void vf02();
 virtual void vf03();
 virtual void vf04();
};
struct ScreenNodeOwner {
 unsigned char pad00[12];
 ScreenNode* children[7];
 int vramSize;
 signed char childCount;
 unsigned char pad2d[7];
 ScreenNode* primaryChild;
 ScreenNode* immediateChild;
 ScreenNode* tertiaryChild;
 unsigned char selection;
 unsigned char queuedSelection;
 unsigned char pad42;
 unsigned char needsRefresh;
 unsigned int pad44;
 int queuedCount;
 int queuedIds[1];
};
#define EXTERN_C_DECL extern "C"

#include "region.h"
#include "g_020a74cc_layers.h"
#include "g_020a74cc_init.h"
#include "g_020a74cc_transition_tables.h"

extern "C" unsigned char* GetGlobalContext(...);

extern "C" int func_0204c2e0(...);

extern "C" int func_020a7324(...);

extern "C" int _ZN11GameContext11getLanguageEv(...);

extern "C" void func_020a2b14(...);

extern "C" void a5_sound(...);
extern "C" void func_02082ee0(...);
extern "C" void DC_FlushRange(...);

extern "C" void func_020a723c(...);
extern "C" void Node_ClearChild(...);
extern "C" void Node_Scroll(...);
extern "C" void Vram_LoadChr(int, const void*, unsigned int, unsigned int);
extern "C" void func_020a2d30(...);
extern "C" void Vram_Blit(...);
extern "C" int Vram_LayerFree(...);

extern "C" void func_020a74cc(void);
extern "C" void func_020a74d0(void);
extern "C" void func_020a74d4(void);
extern "C" int func_020a76d0(void);
extern "C" void func_020a777c(ScreenNodeOwner*);
extern "C" void func_020a7918(void* self, int x, int y);
extern "C" void func_020a79d8(ScreenNodeOwner*, int, int);
extern "C" void func_020a7a60(void* self, int which);
extern "C" void func_020a8138(void* self);
extern "C" void func_020a8148(void* self);
extern "C" void func_020a8158(void* self);
extern "C" void func_020a8168(void* self);
extern "C" int func_020a8178(void);
// rom: 0x020a74cc func_020a74cc
extern "C" void func_020a74cc(void)
{ }

// rom: 0x020a74d0 func_020a74d0
extern "C" void func_020a74d0(void)
{ }

// rom: 0x020a74d4 func_020a74d4
extern "C" void func_020a74d4(void)
{
    func_020a74cc();
    func_020a723c(0);
    func_020a723c(1);
    func_020a723c(2);
    func_020a74d0();
}

extern "C" unsigned char _ZTV12Cls_021250d8[], data_02124b64[];
extern "C" unsigned int g_0217e2d4[];
extern "C" unsigned char g_02171df8[];

inline void* operator new(unsigned long, void* p) { return p; }

// Only the node prefixes initialized by the guarded constructors are modeled here.
struct ScreenLayerSetup {
    void* primaryVptr;
    unsigned char nodeFields[0x2c];
    ScreenLayerSetup() : primaryVptr(_ZTV9LayerNode + 8) {}
};
struct ScreenTertiarySetup : ScreenLayerSetup {
    void* secondaryVptr;
    ScreenTertiarySetup() { primaryVptr = _ZTV12Cls_021250d8 + 8; secondaryVptr = _ZTV12Cls_021250d8 + 48; }
};
struct ScreenImmediateSetup : ScreenLayerSetup {
    ScreenImmediateSetup() { primaryVptr = data_02124b64; }
};

extern "C" LayerNode data_0217e324;
extern "C" ScreenTertiarySetup data_0217e384;
extern "C" ScreenImmediateSetup data_0217e434;

#pragma push
#pragma use_simple_stdpnew on
// rom: 0x020a74fc Cls_02124b80::vf00
void Cls_02124b80::vf00()
{
    if (!(g_0217e2d4[6] & 1)) {
        new ((void*)&data_0217e384) ScreenTertiarySetup;
        g_0217e2d4[6] |= 1;
    }
    if (!(g_0217e2d4[5] & 1)) {
        // The guard table addresses the primary node (data_0217e324) at +0x50.
        new ((unsigned char*)g_0217e2d4 + 0x50) ScreenLayerSetup;
        g_0217e2d4[5] |= 1;
    }
    if (!(g_0217e2d4[1] & 1)) {
        new ((void*)&data_0217e434) ScreenImmediateSetup;
        g_0217e2d4[1] |= 1;
    }
    LayerNode::vf00();
    f34 = &data_0217e324;
    f38 = (LayerNode*)&data_0217e434;
    f3c = (LayerNode*)&data_0217e384;
    kind = 0;
    f34->vf00();
    f38->vf00();
    f3c->vf00();
    f40 = g_02171df8[4];
    f41 = 0;
    history.count = 0;
    f43 = 0;
    a5_sound(0x193);
    func_020a74d4();
    Node_ClearChild(this, f34);
}
#pragma pop
// rom: 0x020a761c Cls_02124b80_vf03
void Cls_02124b80::vf03()
{
    ScreenNodeOwner* self = (ScreenNodeOwner*)this;
    if (g_subTail.immediateMode) {
        self->immediateChild->vf03();
        return;
    }
    int isEmpty = !self->queuedCount;
    if (isEmpty) {
        self->queuedSelection = 0;
    } else {
        --self->queuedCount;
        self->queuedSelection = self->queuedIds[self->queuedCount];
        Vram_LoadChr(1, g_sub.character->payload, 0, g_sub.character->size);
    }
    self->needsRefresh = 1;
    func_020a777c(self);
    self->children[self->childCount]->vf03();
}

struct ScreenSlot { unsigned char pad00[0x47]; signed char state; unsigned char pad48[8]; };
extern "C" ScreenSlot g_021350b0[];

// rom: 0x020a76d0 func_020a76d0
extern "C" int func_020a76d0(void)
{
    unsigned char i;
    int scroll = 0;
    for (i = 0; i < 3; i++) {
        switch (g_021350b0[i].state) {
        case 3:
        case 4:
            func_02082ee0(0xb);
            break;
        case 7:
            scroll = 5;
            break;
        case 6:
            scroll = 4;
            break;
        }
    }
    if (scroll == 0)
        return 0;
    Node_Scroll(scroll, (unsigned char)(i + 1), 0, 0);
    return 1;
}

// rom: 0x020a777c func_020a777c
struct ScreenTextRecord {
 unsigned int id;
 int pad04;
 unsigned char* dst;
 int slot;
 int width;
 int x;
 int y;
 unsigned char pad1c[8];
 short ofs;
 unsigned short lines;
 unsigned char pad28[0xc];
};
extern "C" ScreenTextRecord data_02124bb4[];
extern "C" unsigned char data_02124c50[];
extern "C" unsigned char* g_02180da4;
extern "C" unsigned char g_namebase[];
extern "C" void func_020a777c(ScreenNodeOwner* self)
{
    int w;
    short rem;
    ScreenTextRecord* tbl;
    unsigned int i;
    ScreenTextRecord* r;
    int cols;
    unsigned char** chr;
    func_020a2d30();
    w = (0x100 - func_0204c2e0(0x84f, 0, GetGlobalContext() + 0x1bc)) / 2;
    cols = w / 8;
    rem = w % 8;
    chr = &g_02180da4;
    tbl = data_02124bb4;
    for (i = 0; i < 3; i++) {
        r = &tbl[i];
        if (func_020a7324(i & 0xff)) {
            r->id = i + 0x2328;
            r->width = 8;
            r->ofs = 0;
            r->x = i * 6 + 4;
            r->lines = 3;
            r->y = 0xb;
        } else {
            r->id = 0x84f;
            r->width = cols;
            r->ofs = w % 8;
            r->x = i * 6 + 5;
            r->lines = 2;
            r->y = 0xe;
        }
        r->dst = *chr + r->slot * 32;
    }
    *(int*)(data_02124c50 + 0x38) = *(int*)(g_namebase + 0x6ac);
    if (self)
        self = (ScreenNodeOwner*)((char*)self + 0x30);
    func_020a2b14(data_02124c50, _ZN11GameContext11getLanguageEv(GetGlobalContext()), self);
    DC_FlushRange(*chr + 0x6400, 0xa80);
    Vram_LoadChr(1, *chr + 0x6400, 0x6400, 0xa80);
}

// rom: 0x020a78f4 Cls_02124b80_vf04
void Cls_02124b80::vf04()
{
    ScreenNodeOwner* self = (ScreenNodeOwner*)this;
    self->children[self->childCount]->vf04();
    func_020a2d30();
}

struct ScreenLayer { unsigned char pad00[0x28]; int mode; int pad2c; int x, y; unsigned char tail[0x20]; };
extern "C" ScreenLayer g_layers[];

// rom: 0x020a7918 func_020a7918
struct ScreenLayerPairs { unsigned char ids[3][2]; };
extern "C" const ScreenLayerPairs data_020de7c8;
extern "C" const ScreenOffsetPair data_020de92c[];
static inline void ScreenLayer_SetPos(ScreenLayer* l, int x, int y)
{
    l->mode = 0;
    l->x = x << 12;
    l->y = y << 12;
}
extern "C" void func_020a7918(void* self, int x, int y)
{
    ScreenLayerPairs p = data_020de7c8;
    unsigned int i;
    for (i = 0; i < 3; i++) {
        int px = x + data_020de92c[i].x;
        int py = y + data_020de92c[i].y;
        ScreenLayer_SetPos(&g_layers[p.ids[i][0]], px, py);
        ScreenLayer_SetPos(&g_layers[p.ids[i][1]], px, py);
    }
}

// rom: 0x020a79d8 func_020a79d8
extern "C" void func_020a79d8(ScreenNodeOwner* unused, int x, int y)
{
    int x0 = data_020de8fc[0].x + x;
    int y0 = data_020de8fc[0].y + y;
    int x1 = data_020de8fc[1].x + x;
    int y1 = data_020de8fc[1].y + y;
    int x2 = data_020de8fc[2].x + x;
    int y2 = data_020de8fc[2].y + y;
    g_scene.records[0].mode = 0;
    g_scene.records[0].x = x0 << 12;
    g_scene.records[0].y = y0 << 12;
    g_scene.records[1].mode = 0;
    g_scene.records[1].x = x1 << 12;
    g_scene.records[1].y = y1 << 12;
    g_scene.records[2].mode = 0;
    g_scene.records[2].x = x2 << 12;
    g_scene.records[2].y = y2 << 12;
}

// rom: 0x020a7a60 func_020a7a60
extern "C" const ScreenLayerPairs data_020de7b8;
extern "C" const ScreenOffsetPair data_020de85c[], data_020de864[], data_020de84c[];
extern "C" const int data_020de834[], data_020de840[];
extern "C" const unsigned int data_020de838[], data_020de844[];
#pragma opt_propagation off
extern "C" char g_0217fe6c[];
extern "C" char g_0217f314[];
#pragma scheduling reset
extern "C" void func_020a7a60(void* self, int which)
{
    ScreenLayerPairs idx = data_020de7b8;
    switch (which) {
    case 0: {
        int y, x, rawX, x2;
        unsigned int k;
        unsigned int i;
        ScreenTransitionScene* a = (ScreenTransitionScene*)&g_scene;
        ScreenTransitionSubScene* b = (ScreenTransitionSubScene*)REGW(0x217f6f0,0x217f6d0,0x217f7b0);
        a->layers[4].visible = 1;
        a->layers[23].visible = 1;
        const ScreenOffsetPair* layer23Origin = data_020de84c;
        const int* layer23YOffset = data_020de840;
        b->layers[8].mode = 0;
        rawX = ScreenTransitionTables::data_020de85c[0].x;
        x = rawX << 12;
        b->layers[8].x = x;
        x2 = (rawX - 256) << 12;
        y = ScreenTransitionTables::data_020de85c[0].y << 12;
        b->layers[8].y = y;
        b->layers[9].mode = 0; b->layers[9].x = x2; b->layers[9].y = y;
        b->layers[10].mode = 0; b->layers[10].x = x2; b->layers[10].y = y;
        a->layers[4].mode = 0;
        a->layers[4].x = data_020de864[0].x << 12;
        a->layers[4].y = (data_020de864[0].y + data_020de834[0]) << 12;
        a->layers[23].mode = 0;
        a->layers[23].x = layer23Origin->x << 12;
        a->layers[23].y = (layer23Origin->y + *layer23YOffset) << 12;
        k = data_020de838[0];
        Vram_Blit((ScreenTransitionLayer*)REGW(0x217fe14,0x217fdf4,0x217fed4), x,y,k,2);
        Vram_Blit((ScreenTransitionLayer*)g_0217fe6c, x,y,k,2);
        i=0;
        do {
            ScreenTransitionLayer* p=(ScreenTransitionLayer*)&g_layers[(unsigned char)i];
            ScreenTransitionLayer* q=(ScreenTransitionLayer*)&g_layers[idx.ids[i][0]];
            ScreenTransitionLayer* r=(ScreenTransitionLayer*)&g_layers[idx.ids[i][1]];
            p->visible=1; q->visible=1; r->visible=1;
            p->mode=0;
            int px = data_020de8fc[i].x;
            int py = data_020de8fc[i].y << 12;
            p->x=(px+256)<<12; p->y=py;
            q->mode=0;
            int qx = ScreenTransitionTables::data_020de92c[i].x;
            int entryX = (qx + 256) << 12;
            int qy = ScreenTransitionTables::data_020de92c[i].y << 12;
            q->x = entryX; q->y = qy;
            r->mode = 0; r->x = entryX; r->y = qy;
            Vram_Blit(p,px<<12,py,k,2);
            qx <<= 12;
            Vram_Blit(q,qx,qy,k,2);
            Vram_Blit(r,qx,qy,k,2);
        } while (++i < 3);
        break;
    }
    case 1: {
        unsigned int i;
        ScreenTransitionLayer* r;
        int y, x;
        int qx, qy;
        ScreenTransitionScene* a = (ScreenTransitionScene*)&g_scene;
        ScreenTransitionSubScene* b = (ScreenTransitionSubScene*)REGW(0x217f6f0,0x217f6d0,0x217f7b0);
        const ScreenOffsetPair* layer23Origin = data_020de84c;
        int off = g_namebase[0x53d] * 48;
        b->layers[8].mode = 0;
        int rawX = ScreenTransitionTables::data_020de85c[0].x;
        x = rawX << 12;
        b->layers[8].x = x;
        int rawY = ScreenTransitionTables::data_020de85c[0].y;
        b->layers[8].y = rawY << 12;
        y = (rawY + off) << 12;
        a->layers[4].mode=0; a->layers[4].x=data_020de864[0].x<<12;
        a->layers[4].y=(data_020de864[0].y+data_020de834[0])<<12;
        a->layers[23].mode = 0;
        a->layers[23].x = layer23Origin->x << 12;
        a->layers[23].y = (layer23Origin->y + data_020de840[0]) << 12;
        unsigned int k = data_020de838[0];
        b->layers[9].mode = 0; b->layers[9].x = (rawX + 256) << 12; b->layers[9].y = y;
        b->layers[10].mode = 0; b->layers[10].x = (rawX + 256) << 12; b->layers[10].y = y;
        Vram_Blit((ScreenTransitionLayer*)REGW(0x217fe14,0x217fdf4,0x217fed4),x,y,k,2);
        Vram_Blit((ScreenTransitionLayer*)g_0217fe6c,x,y,k,2);
        i=0;
        do {
            ScreenTransitionLayer* p=(ScreenTransitionLayer*)&g_layers[(unsigned char)i];
            int px=data_020de8fc[i].x;
            p->mode=0; p->x=(px-256)<<12;
            int py=(data_020de8fc[i].y-off)<<12;
            p->y=py;
            ScreenTransitionLayer* q=(ScreenTransitionLayer*)&g_layers[idx.ids[i][0]];
            q->mode=0;
            qx=ScreenTransitionTables::data_020de92c[i].x;
            q->x=(qx-256)<<12;
            qy=(ScreenTransitionTables::data_020de92c[i].y-off)<<12;
            q->y=qy;
            r=(ScreenTransitionLayer*)&g_layers[idx.ids[i][1]];
            r->mode=0; r->x=(qx-256)<<12; r->y=qy;
            Vram_Blit(p,px<<12,py,k,2);
            Vram_Blit(q,qx<<12,qy,k,2);
            Vram_Blit(r,qx<<12,qy,k,2);
        } while (++i < 3);
        break;
    }
    case 2: {
        unsigned int i;
        int qx;
        unsigned int k = data_020de838[0];
        int x = (ScreenTransitionTables::data_020de85c[0].x + 256) << 12;
        ScreenTransitionSubScene* b = (ScreenTransitionSubScene*)REGW(0x217f6f0,0x217f6d0,0x217f7b0);
        Vram_Blit((ScreenTransitionLayer*)REGW(0x217fe14,0x217fdf4,0x217fed4),x,b->layers[9].y,k,1);
        Vram_Blit((ScreenTransitionLayer*)g_0217fe6c,x,b->layers[10].y,k,1);
        i=0;
        do {
            ScreenTransitionLayer* p=(ScreenTransitionLayer*)&g_layers[(unsigned char)i];
            Vram_Blit(p,(data_020de8fc[i].x-256)<<12,p->y,k,1);
            ScreenTransitionLayer* q=(ScreenTransitionLayer*)&g_layers[idx.ids[i][0]];
            qx=(ScreenTransitionTables::data_020de92c[i].x-256)<<12;
            Vram_Blit(q,qx,q->y,k,1);
            ScreenTransitionLayer* r=(ScreenTransitionLayer*)&g_layers[idx.ids[i][1]];
            Vram_Blit(r,qx,r->y,k,1);
        } while (++i < 3);
        break;
    }
    case 3: {
        unsigned int i;
        int qx;
        unsigned int k = data_020de838[0];
        int x = (ScreenTransitionTables::data_020de85c[0].x - 256) << 12;
        ScreenTransitionSubScene* b = (ScreenTransitionSubScene*)REGW(0x217f6f0,0x217f6d0,0x217f7b0);
        Vram_Blit((ScreenTransitionLayer*)REGW(0x217fe14,0x217fdf4,0x217fed4),x,b->layers[9].y,k,1);
        Vram_Blit((ScreenTransitionLayer*)g_0217fe6c,x,b->layers[10].y,k,1);
        unsigned int k2=data_020de844[0];
        Vram_Blit((ScreenTransitionLayer*)REGW(0x217ec8c,0x217ec6c,0x217ed4c),data_020de864[0].x<<12,(data_020de864[0].y+data_020de834[0])<<12,k2,1);
        Vram_Blit((ScreenTransitionLayer*)g_0217f314,data_020de84c[0].x<<12,(data_020de84c[0].y+data_020de840[0])<<12,k2,1);
        i=0;
        do {
            ScreenTransitionLayer* p=(ScreenTransitionLayer*)&g_layers[(unsigned char)i];
            Vram_Blit(p,(data_020de8fc[i].x+256)<<12,p->y,k,1);
            ScreenTransitionLayer* q=(ScreenTransitionLayer*)&g_layers[idx.ids[i][0]];
            qx=(ScreenTransitionTables::data_020de92c[i].x+256)<<12;
            Vram_Blit(q,qx,q->y,k,1);
            ScreenTransitionLayer* r=(ScreenTransitionLayer*)&g_layers[idx.ids[i][1]];
            Vram_Blit(r,qx,r->y,k,1);
        } while (++i < 3);
        break;
    }
    }
}
// rom: 0x020a8138 func_020a8138
extern "C" void func_020a8138(void* self)
{
    func_020a7a60(self, 0);
}

// rom: 0x020a8148 func_020a8148
extern "C" void func_020a8148(void* self)
{
    func_020a7a60(self, 1);
}

// rom: 0x020a8158 func_020a8158
extern "C" void func_020a8158(void* self)
{
    func_020a7a60(self, 2);
}

// rom: 0x020a8168 func_020a8168
extern "C" void func_020a8168(void* self)
{
    func_020a7a60(self, 3);
}

// rom: 0x020a8178 func_020a8178
extern "C" int func_020a8178(void)
{
    return Vram_LayerFree(g_layers) == 0x1000;
}
