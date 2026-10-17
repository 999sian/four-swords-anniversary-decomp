// Slice 16a: 0x020ACAB4..0x020AD020 -- the three VramLayer painters, Vram_Blit's painter
// selection, the residency/advance pair, the per-frame layer tick, and the four LayerNode
// child-list primitives plus the base LayerNode virtuals.
//
// Carved unit 0x020acab4-0x020ad020 (dsd/arm9/delinks.txt), defined in ROM order.  Everything
// the rest of the image calls is exported under its dsd/arm9/symbols.txt name.  The LayerNode
// vtable is ROM data outside this unit, so its virtual members are written as C-linkage
// functions (Node_Reset, Cls_02124af0_vf05/vf06): defining them as members would emit a vtable.
//
// LayerNode layout (a3_class_02124b80.h, confirmed by these bodies):
//   +0x00 vptr  +0x04 kind  +0x08 lay  +0x0C child[7] (4-byte stride)  +0x2C childCount (s8)
// VramLayer is a *different* record that happens to share the +0x28/+0x2C slot pair: there
// they are a 32-bit byte count and its progress cursor, not a size and a child count.  Its
// +0x10 is a plain painter pointer, which is what Vram_Blit's `mode` argument selects.
// a3_class_02124b80.h declares Node_Reset(int, int, int, int) and labels it 0x020AC038 (dsd's
// Node_Scroll); in the image Node_Reset is 0x020ACD98, defined below, so the header's
// declaration is renamed out of the way for this unit.
#define Node_Reset a3_hdr_Node_Reset
#include "a3_class_02124b80.h"
#undef Node_Reset

// The 8-byte interpolated rectangle the painters return and Vram_Blit caches at +0x30.
struct Rect {
    s32 x, y;
};

struct VramLayer {
    u8   pad00[0x05];
    u8   tick;         // +0x05  frame counter, wraps at 120
    u8   pad06[0x0a];
    Rect (*painter)(s32* a, s32* b, int n);  // +0x10
    Rect prev;         // +0x14  copied from +0x30 before each blit
    s32  src;          // +0x1C
    s32  dst;          // +0x20
    u32  pad24;        // +0x24
    s32  size;         // +0x28  bytes (a page count << 12)
    s32  done;         // +0x2C  bytes transferred so far
    Rect out;          // +0x30  last painter result
    u8   pad38[0x18];
    s32  animStep;     // +0x50  frames handed to the cell animation each tick
    void* anim;        // +0x54  attached NNS cell animation, or 0
};

// The 0x58-byte record Vram_Blit fills in: the head bytes are the layer's own flags and
// +0x10 is the painter Vram_Blit's `mode` argument picks.
struct VramLayerInit {
    u8   flagA;       // +0x00
    u8   flagB;       // +0x01
    u8   pad02[1];
    u8   visible;     // +0x03
    u8   pad04[0x0c];
    Rect (*painter)(s32* a, s32* b, int n);  // +0x10
    u8   pad14[0x44];
};

// The one table the two table-driven painters index, and the +/-1303 reciprocal they
// apply to it.  Index is (n << 3) >> 4 = n/2, so the table is read every other entry.
// 4-byte records: the painters read only the low half, but the stride is 4.
struct PainterTab { s16 v; s16 pad; };
const s16 PAINTER_RECIP_SUB = -1303;      // 0xFAE9
const s16 PAINTER_RECIP_ADD = 1303;       // 0x0517
extern "C" PainterTab FX_SinCosTable_[];   // 0x020C91FC

extern "C" void MI_CpuFill8(void* dst, u8 v, u32 n);                // 0x02015B94
extern "C" void NNS_G2dTickCellAnimation(void* anim, s32 frames);    // 0x020C4064
extern "C" int a5_alloc(s32 num, s32 den);   // 0x0200D948, the signed divide dsd names a5_alloc

int Vram_Paint(VramLayer* p, int n);
extern "C" int Vram_LayerFree(VramLayer* p);

// rom: 0x020acab4 Vram_PainterLinear
Rect Vram_PainterLinear(s32* a, s32* b, int n) {
    int w = n >> 3;
    s32 t = 512 - w;
    Rect r;
    r.x = (a[0] * t + b[0] * w) >> 9;
    r.y = (a[1] * t + b[1] * w) >> 9;
    return r;
}

// rom: 0x020acb04 Vram_PainterTableSub
Rect Vram_PainterTableSub(s32* a, s32* b, int n) {
    n += (FX_SinCosTable_[(n << 3) >> 4].v * PAINTER_RECIP_SUB) >> 12;
    int w = n >> 3;
    s32 t = 512 - w;
    Rect r;
    r.x = (a[0] * t + b[0] * w) >> 9;
    r.y = (a[1] * t + b[1] * w) >> 9;
    return r;
}

// rom: 0x020acb7c func_020acb7c (Vram_PainterTableAdd)
extern "C" Rect func_020acb7c(s32* a, s32* b, int n) {
    n += (FX_SinCosTable_[(n << 3) >> 4].v * PAINTER_RECIP_ADD) >> 12;
    int w = n >> 3;
    s32 t = 512 - w;
    Rect r;
    r.x = (a[0] * t + b[0] * w) >> 9;
    r.y = (a[1] * t + b[1] * w) >> 9;
    return r;
}

// rom: 0x020acbf4 func_020acbf4 (Vram_LayerInit)
// Zeroes the whole 0x58-byte layer record, then plants the mode-0 painter at +0x10 and the
// two flag bytes.  The painter store lands inside the memset's range, so the memset is a
// plain 0x58 fill, not a field-by-field clear.
extern "C" void func_020acbf4(void* dst_, u8 a) {
    VramLayerInit* p = (VramLayerInit*)dst_;
    MI_CpuFill8(p, 0, 0x58);
    p->flagA = a;
    p->visible = 1;
    p->painter = Vram_PainterLinear;
    p->flagB = 1;
}

// rom: 0x020acc2c func_020acc2c (Vram_LayerTick)
// Per-frame layer tick: paint one step while a transfer is pending, count the +0x05 frame
// byte modulo 120, then advance the attached cell animation by the +0x50 step.
extern "C" void func_020acc2c(VramLayer* p) {
    if (p->size != 0) Vram_Paint(p, 0x1000);
    int c = p->tick;
    int t = c + 1;
    c = t & 255;
    p->tick = t;
    if ((u32)c > 119) p->tick = 0;
    void* anim = p->anim;
    if (anim == 0) return;
    NNS_G2dTickCellAnimation(anim, p->animStep);
}

// rom: 0x020acc7c Vram_Advance
int Vram_Advance(VramLayer* p, int n) {
    s32 t = p->done + n;
    p->done = t;
    if (t >= p->size) {
        p->done = p->size;
        return 1;
    }
    return 0;
}

// rom: 0x020acca0 Vram_Blit
void Vram_Blit(void* dst_, int a, int b, u32 tex, int mode) {
    VramLayer* p = (VramLayer*)dst_;
    p->prev = p->out;
    p->src = a;
    p->dst = b;
    p->size = tex << 12;
    p->done = 0;
    switch (mode) {
    case 0: p->painter = Vram_PainterLinear; break;
    case 1: p->painter = Vram_PainterTableSub; break;
    case 2: p->painter = func_020acb7c; break;
    case 3: break;
    default: break;
    }
}

// rom: 0x020acd1c Vram_Paint
// Advance the transfer cursor, ask Vram_LayerFree for the transfer's progress, and run the
// painter once over (prev, src) -> out.  Returns Vram_Advance's "finished" flag.
// The 8-byte Rect return travels through a hidden r0 pointer, which is why each painter
// writes both its own stack slot and its r0 argument.
int Vram_Paint(VramLayer* p, int n) {
    int done = Vram_Advance(p, n);
    int resident = Vram_LayerFree(p);
    Rect r = p->painter(&p->prev.x, &p->src, resident);
    p->out = r;
    return done;
}

// rom: 0x020acd74 Vram_LayerFree
// Transfer progress as fx12: 0x1000 when the layer has no byte count, else done / pages.
extern "C" int Vram_LayerFree(VramLayer* p) {
    s32 size = p->size;
    if (size == 0) return 0x1000;
    return a5_alloc(p->done, size >> 12);
}

// rom: 0x020acd98 Node_Reset (LayerNode::vf00)
extern "C" void Node_Reset(void* self_) {
    LayerNode* self = (LayerNode*)self_;
    self->kind = 7;
    self->lay = 0;
    self->childCount = 0;
}

// rom: 0x020acdb0 Node_ClearChild
extern "C" void Node_ClearChild(LayerNode* self, LayerNode* c) {
    self->child[0] = c;
    self->childCount = 0;
    c->lay = self;
    c->vf03();
}

// rom: 0x020acdd8 Node_Attach
extern "C" void Node_Attach(LayerNode* self, LayerNode* c) {
    ((LayerNode*)self->child[(s32)self->childCount])->vf04();
    ((LayerNode*)self->child[(s32)self->childCount])->lay = 0;
    self->childCount = self->childCount + 1;
    self->child[(s32)self->childCount] = c;
    c->lay = self;
    c->vf03();
}

// rom: 0x020ace40 func_020ace40 (Node_DetachTop)
extern "C" void func_020ace40(void* p) {
    LayerNode* self = (LayerNode*)p;
    ((LayerNode*)self->child[(s32)self->childCount])->vf04();
    ((LayerNode*)self->child[(s32)self->childCount])->lay = 0;
    self->childCount = self->childCount - 1;
    ((LayerNode*)self->child[(s32)self->childCount])->vf03();
}

// rom: 0x020ace9c Cls_02124af0_vf05 (LayerNode::vf05, save-stream load)
extern "C" void Cls_02124af0_vf05(LayerNode* self, u32* cur) {
    Mem_Copy1((void*)&self->kind, (void*)*cur, 4);
    *cur += 4;
    u32 t = (u32)self->lay;
    Mem_Copy1((void*)&t, (void*)*cur, 4);
    *cur += 4;
    Mem_Copy1((void*)&self->childCount, (void*)*cur, 1);
    *cur += 1;
    for (u32 i = 0; i < (u32)self->childCount; i++) {
        u32 c = (u32)self->child[i];
        Mem_Copy1((void*)&c, (void*)*cur, 4);
        *cur += 4;
    }
}

// rom: 0x020acf5c Cls_02124af0_vf06 (LayerNode::vf06, save-stream store)
extern "C" void Cls_02124af0_vf06(LayerNode* self, u32* cur) {
    Mem_Copy1((void*)*cur, (void*)&self->kind, 4);
    u32 t;
    *cur += 4;
    Mem_Copy1((void*)*cur, (void*)&t, 4);
    *cur += 4;
    self->lay = (void*)t;
    Mem_Copy1((void*)*cur, (void*)&self->childCount, 1);
    *cur += 1;
    for (u32 i = 0; i < (u32)self->childCount; i++) {
        u32 c;
        Mem_Copy1((void*)*cur, (void*)&c, 4);
        *cur += 4;
        self->child[i] = (void*)c;
    }
}
