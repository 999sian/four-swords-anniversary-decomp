// Group 1 of slice 0x02067040-0x0206DC1C: the per-screen state bodies of the
// 0x0206DC1C+ Chime/cog block, 0x02067040-0x02068290.
//
// Three idioms recur and are worth naming once:
//
//  * the "+0x1C control word" prologue every *enter* body opens with --
//        ctrl = (ctrl & ~3) | 2;  ctrl &= ~0xC000;  ctrl = (ctrl & ~0xC0000000) | 0x40000000;
//    written as separate statements, never hoisted into a local (docs/CODegen.md 2);
//  * the camera-relative cell index, which every *tick* body recomputes
//        cell = (u16)((((y - cam.f1a) >> 4) * 64) | ((x - cam.f18) >> 4));
//    the `* 64` spelling is the one that produces asr/lsl/orr (docs/CODegen.md 13r-bis);
//  * the "still counting?" gate, `if (--p->f17) return;`, which mwcc if-converts.
//
// Carved unit 0x02067040-0x02067890 (dsd/arm9/delinks.txt): func_02067040 and func_02067770.
// The group's other bodies live in w7_s10_g1_x.cpp.  Callees and tables are referenced by their
// dsd/arm9/symbols.txt names (s10.h's func_0201c28, Alloc_Class and g_0212c648 are the
// image's func_02021c28, F_02076858 and data_0212c648).
#define EXTERN_C_DECL extern "C"

#include "s10.h"

extern "C" {
void  func_02021c28(u16 a, u16 b, int c);          // 0x02021C28 (s10.h: func_0201c28)
void* F_02076858(int cls, int count, int index);   // 0x02076858 (s10.h: Alloc_Class)
struct CameraOriginBox {
    u8  pad00[0x18];
    u16 originX; // +0x18
    u16 originY; // +0x1A
};

struct TilePatchActor {
    /* 0x00 */ u8  pad00[0x0A];
    /* 0x0A */ u8  variant;   // +0x0A: patch size/shape variant (0..3)
    /* 0x0B */ u8  pad0B[0x0C];
    /* 0x17 */ u8  timer;     // +0x17: spread radius index (timer >> 1)
    /* 0x18 */ u8  pad18[0x1A];
    /* 0x32 */ s16 pixelX;    // +0x32: world X coordinate
    /* 0x34 */ u8  pad34[2];
    /* 0x36 */ s16 pixelY;    // +0x36: world Y coordinate
    /* 0x38 */ u8  pad38[0x18];
    /* 0x50 */ u16 mapLayer;  // +0x50: target tilemap layer
};

extern CameraOriginBox data_0212c648; // 0x0212C648  camera box (s10.h: g_0212c648)
extern u8   data_020da420[];          // 0x020DA420  u8[] lut
extern u16* data_020da450[];          // 0x020DA450  u16*[] per-mode tile blocks

// rom: 0x02067040 func_02067040
void func_02067040(TilePatchActor* this_)
{
    u16* tab = data_020da450[this_->variant];
    u32 cell;

    switch (this_->variant) {
    case 0:
        cell = (u16)((((this_->pixelY - data_0212c648.originY) >> 4) * 64)
                    | ((this_->pixelX - 8 - data_0212c648.originX) >> 4));
        func_02021c28(tab[0], (u16)(cell - 65), this_->mapLayer);
        func_02021c28(tab[1], (u16)(cell - 64), this_->mapLayer);
        func_02021c28(tab[2], (u16)(cell - 63), this_->mapLayer);
        func_02021c28(tab[3], (u16)(cell - 62), this_->mapLayer);
        func_02021c28(tab[4], (u16)(cell - 1), this_->mapLayer);
        func_02021c28(tab[5], (u16)(cell + 0), this_->mapLayer);
        func_02021c28(tab[6], (u16)(cell + 1), this_->mapLayer);
        func_02021c28(tab[7], (u16)(cell + 2), this_->mapLayer);
        func_02021c28(tab[8], (u16)(cell + 63), this_->mapLayer);
        func_02021c28(tab[9], (u16)(cell + 64), this_->mapLayer);
        func_02021c28(tab[10], (u16)(cell + 65), this_->mapLayer);
        func_02021c28(tab[11], (u16)(cell + 66), this_->mapLayer);
        break;
    case 1:
        cell = (u16)((((this_->pixelY - data_0212c648.originY) >> 4) * 64)
                    | ((this_->pixelX - data_0212c648.originX) >> 4));
        func_02021c28(tab[0], (u16)(cell - 66), this_->mapLayer);
        func_02021c28(tab[1], (u16)(cell - 65), this_->mapLayer);
        func_02021c28(tab[2], (u16)(cell - 64), this_->mapLayer);
        func_02021c28(tab[3], (u16)(cell - 63), this_->mapLayer);
        func_02021c28(tab[4], (u16)(cell - 62), this_->mapLayer);
        func_02021c28(tab[5], (u16)(cell - 2), this_->mapLayer);
        func_02021c28(tab[6], (u16)(cell - 1), this_->mapLayer);
        func_02021c28(tab[7], (u16)(cell + 0), this_->mapLayer);
        func_02021c28(tab[8], (u16)(cell + 1), this_->mapLayer);
        func_02021c28(tab[9], (u16)(cell + 2), this_->mapLayer);
        func_02021c28(tab[10], (u16)(cell + 62), this_->mapLayer);
        func_02021c28(tab[11], (u16)(cell + 63), this_->mapLayer);
        func_02021c28(tab[12], (u16)(cell + 64), this_->mapLayer);
        func_02021c28(tab[13], (u16)(cell + 65), this_->mapLayer);
        func_02021c28(tab[14], (u16)(cell + 66), this_->mapLayer);
        break;
    case 2:
        cell = (u16)((((this_->pixelY - data_0212c648.originY) >> 4) * 64)
                    | ((this_->pixelX - 8 - data_0212c648.originX) >> 4));
        func_02021c28(tab[0], (u16)(cell - 66), this_->mapLayer);
        func_02021c28(tab[1], (u16)(cell - 65), this_->mapLayer);
        func_02021c28(tab[2], (u16)(cell - 64), this_->mapLayer);
        func_02021c28(tab[3], (u16)(cell - 63), this_->mapLayer);
        func_02021c28(tab[4], (u16)(cell - 62), this_->mapLayer);
        func_02021c28(tab[5], (u16)(cell - 61), this_->mapLayer);
        func_02021c28(tab[6], (u16)(cell - 2), this_->mapLayer);
        func_02021c28(tab[7], (u16)(cell - 1), this_->mapLayer);
        func_02021c28(tab[8], (u16)(cell + 0), this_->mapLayer);
        func_02021c28(tab[9], (u16)(cell + 1), this_->mapLayer);
        func_02021c28(tab[10], (u16)(cell + 2), this_->mapLayer);
        func_02021c28(tab[11], (u16)(cell + 3), this_->mapLayer);
        func_02021c28(tab[12], (u16)(cell + 62), this_->mapLayer);
        func_02021c28(tab[13], (u16)(cell + 63), this_->mapLayer);
        func_02021c28(tab[14], (u16)(cell + 64), this_->mapLayer);
        func_02021c28(tab[15], (u16)(cell + 65), this_->mapLayer);
        func_02021c28(tab[16], (u16)(cell + 66), this_->mapLayer);
        func_02021c28(tab[17], (u16)(cell + 67), this_->mapLayer);
        break;
    case 3:
        cell = (u16)((((this_->pixelY - data_0212c648.originY) >> 4) * 64)
                    | ((this_->pixelX - data_0212c648.originX) >> 4));
        func_02021c28(tab[0], (u16)(cell - 67), this_->mapLayer);
        func_02021c28(tab[1], (u16)(cell - 66), this_->mapLayer);
        func_02021c28(tab[2], (u16)(cell - 65), this_->mapLayer);
        func_02021c28(tab[3], (u16)(cell - 64), this_->mapLayer);
        func_02021c28(tab[4], (u16)(cell - 63), this_->mapLayer);
        func_02021c28(tab[5], (u16)(cell - 62), this_->mapLayer);
        func_02021c28(tab[6], (u16)(cell - 61), this_->mapLayer);
        func_02021c28(tab[7], (u16)(cell - 3), this_->mapLayer);
        func_02021c28(tab[8], (u16)(cell - 2), this_->mapLayer);
        func_02021c28(tab[9], (u16)(cell - 1), this_->mapLayer);
        func_02021c28(tab[10], (u16)(cell + 0), this_->mapLayer);
        func_02021c28(tab[11], (u16)(cell + 1), this_->mapLayer);
        func_02021c28(tab[12], (u16)(cell + 2), this_->mapLayer);
        func_02021c28(tab[13], (u16)(cell + 3), this_->mapLayer);
        func_02021c28(tab[14], (u16)(cell + 61), this_->mapLayer);
        func_02021c28(tab[15], (u16)(cell + 62), this_->mapLayer);
        func_02021c28(tab[16], (u16)(cell + 63), this_->mapLayer);
        func_02021c28(tab[17], (u16)(cell + 64), this_->mapLayer);
        func_02021c28(tab[18], (u16)(cell + 65), this_->mapLayer);
        func_02021c28(tab[19], (u16)(cell + 66), this_->mapLayer);
        func_02021c28(tab[20], (u16)(cell + 67), this_->mapLayer);
        break;
    default:
        break;
    }
}

// rom: 0x02067770 func_02067770
void func_02067770(TilePatchActor* this_)
{
    TilePatchActor* q;

    q = (TilePatchActor*)F_02076858(0xf, 2, 0);
    if (q) {
        q->pixelX = this_->pixelX - data_020da420[this_->timer >> 1];
        q->pixelY = this_->pixelY - 20;
        q->mapLayer = this_->mapLayer;
    }
    q = (TilePatchActor*)F_02076858(0xf, 2, 0);
    if (q) {
        q->pixelX = this_->pixelX + data_020da420[this_->timer >> 1];
        q->pixelY = this_->pixelY - 20;
        q->mapLayer = this_->mapLayer;
    }
    q = (TilePatchActor*)F_02076858(0xf, 2, 0);
    if (q) {
        q->pixelX = this_->pixelX - data_020da420[this_->timer >> 1];
        q->pixelY = this_->pixelY + 20;
        q->mapLayer = this_->mapLayer;
    }
    q = (TilePatchActor*)F_02076858(0xf, 2, 0);
    if (q) {
        q->pixelX = this_->pixelX + data_020da420[this_->timer >> 1];
        q->pixelY = this_->pixelY + 20;
        q->mapLayer = this_->mapLayer;
    }
}
}
