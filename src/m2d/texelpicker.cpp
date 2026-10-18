// rom: 0x020b7378 m2d_CheckHeader
// rom: 0x020b73b8 fillRect
// rom: 0x020b7488 m2d_Clip
// rom: 0x020b7508 Surface3row
// rom: 0x020b7528 CreateTexelPicker
// rom: 0x020b7570 TexelPicker4pick
// rom: 0x020b7578 DirectTexelPickerC1
// rom: 0x020b75d0 DirectTexelPicker4pick
// rom: 0x020b75f0 Palette256TexelPickerC1
// rom: 0x020b766c Palette256TexelPicker4pick
// rom: 0x020b76bc m2d_GetFlipEntry
// rom: 0x020b76d0 m2d_FlipStart
// rom: 0x020b771c blit (ntmv::m2d::Surface::blit)
// rom: 0x020b786c blitTransformed (ntmv::m2d::Surface::blitTransformed)
#define EXTERN_C_DECL extern "C"

#include "surface.h"

extern "C" void* data_02126c30[];

extern "C" void* data_02126c3c[];

extern "C" void _ZN4ntmv3m2d8m2d_ClipENS0_5PointES1_PKNS0_8ClipRectE(...);

extern "C" void* data_02126c18[];   // TexelPicker vtable

extern "C" void _ZN4ntmv3m2d6detail17CreateTexelPickerEPNS1_11TexelPickerEPKPKPNS1_7TextureE(...);
extern "C" const ntmv::m2d::FlipEntry data_02126c4c[];

extern "C" void _ZN4ntmv3m2d7Surface3rowEs(...);
namespace ntmv { namespace m2d { namespace detail {
// Preserve the base initializer's stores before the texture fields overwrite them.
static inline void clearPicker(TexelPicker* p, void** vtable) {
    p->pixels = 0; p->palette = 0; p->w = 0; p->h = 0;
    p->stride = 0; p->transp0 = false;
    *(void***)p = vtable;
}
}}}
namespace ntmv { namespace m2d {

bool m2d_CheckHeader(const char* hdr, unsigned int magic) {
    return magic == (unsigned int)((hdr[0] << 24) | (hdr[1] << 16) | (hdr[2] << 8) | hdr[3])
        && *(const unsigned short*)(hdr + 4) == 0xFEFF;
}

// rom: 0x020b73b8 _ZN4ntmv3m2d7Surface8fillRectENS0_5PointES2_t
void Surface::fillRect(Point pos, Point size, unsigned short color) {
    ClipRect r = m2d_Clip(pos, size, &clip);
    if ((short)(r.x1 - r.x0) == 0)
        return;
    for (int y = r.y0; y < r.y1; y++) {
        unsigned short* p = row(pos.y + y);
        for (int x = r.x0; x < r.x1; x++)
            p[pos.x + x] = color;
    }
}

ClipRect m2d_Clip(Point pos, Point size, const ClipRect* bounds) {
    int px = pos.x;
    int d = bounds->x0 - px;
    ClipRect r;
    r.x0 = 0; r.y0 = 0; r.x1 = 0; r.y1 = 0;
    int x0 = 0;
    if (d >= 0) x0 = d;
    int x1 = size.x;
    int e = bounds->x1 - px;
    if (e <= x1) x1 = e;
    if (x0 < x1) {
        int py = pos.y;
        int y0 = bounds->y0 - py;
        if (y0 < 0) y0 = 0;
        int y1 = size.y;
        int f = bounds->y1 - py;
        if (f <= y1) y1 = f;
        if (y0 < y1) {
            r.x0 = x0; r.x1 = x1; r.y0 = y0; r.y1 = y1;
        }
    }
    return r;
}

// rom: 0x020b7508 _ZN4ntmv3m2d7Surface3rowEs
unsigned short* Surface::row(short y) {
    return pixels + stride * (y & (height - 1));
}

namespace detail {

TexelPicker* CreateTexelPicker(TexelPicker* mem, Texture* const* const* tex) {
    unsigned char f = (**tex)->format;
    if (f != 4) {
        if (f == 7)
            new (mem) DirectTexelPicker(tex);
    } else {
        new (mem) Palette256TexelPicker(tex);
    }
    return mem;
}

// rom: 0x020b7570 _ZN4ntmv3m2d6detail11TexelPicker4pickEPKNS0_5PointE
unsigned short TexelPicker::pick(const Point*) { return 0; }

// C linkage under the complete-object name avoids extra constructor and vtable copies.
// rom: 0x020b7578 _ZN4ntmv3m2d6detail17DirectTexelPickerC1EPKPKPNS1_7TextureE
extern "C" void _ZN4ntmv3m2d6detail17DirectTexelPickerC1EPKPKPNS1_7TextureE(DirectTexelPicker* self, Texture* const* const* tex) {
    self->palette = 0; self->w = 0; self->h = 0;
    self->stride = 0; self->transp0 = false;
    self->pixels = 0;
    *(void***)self = data_02126c3c;
    Texture* const* slot = *tex;
    const Texture* image = *slot;
    unsigned short h = image->h, w = image->w;
    self->w = w; self->h = h;
    self->pixels = (const unsigned char*)**tex + sizeof(Texture);
    self->stride = self->w * 2;
}

// rom: 0x020b75d0 _ZN4ntmv3m2d6detail17DirectTexelPicker4pickEPKNS0_5PointE
unsigned short DirectTexelPicker::pick(const Point* p) {
    return *(const unsigned short*)(pixels + p->y * stride + p->x * 2);
}

// Palette256TexelPicker::Palette256TexelPicker: C linkage under its Itanium name (see above).
// rom: 0x020b75f0 _ZN4ntmv3m2d6detail21Palette256TexelPickerC1EPKPKPNS1_7TextureE
extern "C" void _ZN4ntmv3m2d6detail21Palette256TexelPickerC1EPKPKPNS1_7TextureE(Palette256TexelPicker* self, Texture* const* const* tex) {
    clearPicker(self, data_02126c30);
    Texture* const* slot = *tex;
    const Texture* image = *slot;
    unsigned short h = image->h, w = image->w;
    self->w = w; self->h = h;
    Texture* texture = **tex;
    self->palette = (const unsigned short*)((const unsigned char*)texture + sizeof(Texture));
    self->pixels = (const unsigned char*)(self->palette + texture->ncolors);
    self->stride = self->w;
    self->transp0 = texture->transp0 != 0;
}

// rom: 0x020b766c _ZN4ntmv3m2d6detail21Palette256TexelPicker4pickEPKNS0_5PointE
unsigned short Palette256TexelPicker::pick(const Point* p) {
    unsigned int idx = *(pixels + p->y * stride + p->x);
    unsigned int alpha = 0x8000;
    if (idx == 0 && transp0)
        alpha = 0;
    return alpha | palette[idx];
}

} // namespace detail

// rom: 0x020b76bc ntmv::m2d::m2d_GetFlipEntry
const FlipEntry* m2d_GetFlipEntry(int idx) { return data_02126c4c + idx; }

Point m2d_FlipStart(const Point* size, const FlipEntry* e) {
    Point out;
    short* o = &out.x;
    const short* s = &size->x;
    int a = e->swap ? 1 : 0;
    int b = a ^ 1;
    o[a] = e->start[a] * (s[a] - 1);
    o[b] = e->start[b] * (s[b] - 1);
    return out;
}

// Stack image of a base TexelPicker (vtable 0x02126c18) that CreateTexelPicker re-constructs.
struct BlitPicker {
    void** vt;
    const unsigned char* pixels;
    const unsigned short* palette;
    short w, h;
    int stride;
    bool transp0;
};
// By-value Point temporaries: the ROM builds the clip size and the pick() argument in place.
static inline Point BlitPoint(short x, short y) { Point p; p.x = x; p.y = y; return p; }
static inline unsigned short BlitPick(detail::TexelPicker* t, Point p) { return t->pick(&p); }

// rom: 0x020b771c blit (ntmv::m2d::Surface::blit)
extern "C" void blit(Surface* self, Point pos, detail::Texture* const* const* src)
{
    Point size;
    size.x = (**src)->w; size.y = (**src)->h;
    ClipRect r = m2d_Clip(pos, size, &self->clip);
    if ((short)(r.x1 - r.x0) == 0) return;
    BlitPicker mem;
    mem.vt = data_02126c18; mem.pixels = 0; mem.palette = 0; mem.w = 0; mem.h = 0; mem.stride = 0; mem.transp0 = false;
    detail::TexelPicker* picker = detail::CreateTexelPicker((detail::TexelPicker*)&mem, src);
    for (short y = r.y0; y < r.y1; y++) {
        unsigned short* dst = self->row(pos.y + y);
        for (short x = r.x0; x < r.x1; x++) {
            unsigned short c = BlitPick(picker, BlitPoint(x, y));
            if (c & 0x8000) dst[pos.x + x] = c;
        }
    }
}

// rom: 0x020b786c blitTransformed (ntmv::m2d::Surface::blitTransformed)
extern "C" asm void blitTransformed(Surface* self, Point pos, Point size, detail::Texture* const* const* src, Point start, const FlipEntry* xf)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x54
    mov r10, r1
    str r0, [sp]
    ldrsh r8, [r2]
    ldrsh r7, [r2, #2]
    ldrsh r5, [r10]
    ldrsh r4, [r10, #2]
    mov r6, r3
    ldr r3, [sp]
    strh r4, [sp, #0x2a]
    add r0, sp, #0x34
    add r1, sp, #0x28
    add r2, sp, #0x24
    add r3, r3, #8
    strh r8, [sp, #0x24]
    strh r7, [sp, #0x26]
    strh r5, [sp, #0x28]
    ldr r4, [sp, #0x7c]
    bl _ZN4ntmv3m2d8m2d_ClipENS0_5PointES1_PKNS0_8ClipRectE
    ldrsh r11, [sp, #0x34]
    ldrsh r0, [sp, #0x38]
    sub r0, r0, r11
    mov r0, r0, lsl #0x10
    movs r0, r0, asr #0x10
    addeq sp, sp, #0x54
    ldmeqfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldrb r0, [r4, #4]
    ldr r1, [r6]
    cmp r0, #0
    movne r0, #1
    strne r0, [sp, #4]
    moveq r0, #0
    streq r0, [sp, #4]
    ldr r3, [r1]
    ldr r1, [sp, #4]
    ldrh sb, [r3, #2]
    add r2, r4, r1
    mov r8, r1, lsl #1
    eor r1, r1, #1
    ldrh r3, [r3]
    ldr r0, [sp, #0x78]
    ldrsb r5, [r2, #2]
    ldrsh r2, [r0, r8]
    strh r3, [sp, #0x30]
    mov r3, #0
    mla r2, r11, r5, r2
    mov r2, r2, lsl #0x10
    str r1, [sp, #8]
    mov r7, r1, lsl #1
    add r1, r4, r1
    ldrsb r1, [r1, #2]
    add r4, sp, #0x30
    strh sb, [sp, #0x32]
    ldrsh sb, [r4, r8]
    str r1, [sp, #0x1c]
    ldrsh r8, [r4, r7]
    ldrsh r1, [r0, r7]
    ldr r0, [sp, #0x1c]
    ldrsh r4, [sp, #0x36]
    sub r7, r8, #1
    mov r7, r7, lsl #0x10
    smlabb r0, r4, r0, r1
    ldr r1, =data_02126c18
    mov r8, r0, lsl #0x10
    str r1, [sp, #0x3c]
    sub sb, sb, #1
    mov r4, sb, lsl #0x10
    strh r3, [sp, #0x2c]
    strh r3, [sp, #0x2e]
    str r3, [sp, #0x40]
    str r3, [sp, #0x44]
    strh r3, [sp, #0x48]
    strh r3, [sp, #0x4a]
    str r3, [sp, #0x4c]
    strb r3, [sp, #0x50]
    mov r3, r7, asr #0x10
    str r3, [sp, #0x10]
    mov r2, r2, asr #0x10
    str r2, [sp, #0xc]
    mov r2, r8, asr #0x10
    add r0, sp, #0x3c
    mov r1, r6
    str r2, [sp, #0x18]
    mov sb, r4, asr #0x10
    bl _ZN4ntmv3m2d6detail17CreateTexelPickerEPNS1_11TexelPickerEPKPKPNS1_7TextureE
    ldrsh r1, [sp, #0x36]
    mov r11, r0
    str r1, [sp, #0x14]
    ldrsh r1, [sp, #0x3a]
    ldr r0, [sp, #0x14]
    cmp r0, r1
    addge sp, sp, #0x54
    ldmgefd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L20b79e4:
    ldrsh r2, [r10, #2]
    ldr r1, [sp, #0x14]
    ldr r0, [sp]
    add r1, r2, r1
    mov r1, r1, lsl #0x10
    mov r1, r1, asr #0x10
    bl _ZN4ntmv3m2d7Surface3rowEs
    mov r6, r0
    ldr r0, [sp, #0x18]
    ldrsh r8, [sp, #0x34]
    mov r2, r0
    cmp r0, #0
    ldr r0, [sp, #0x10]
    movle r2, #0
    cmp r2, r0
    movgt r2, r0
    ldr r0, [sp, #8]
    ldr r7, [sp, #0xc]
    mov r1, r0, lsl #1
    add r0, sp, #0x2c
    strh r2, [r0, r1]
    ldrsh r0, [sp, #0x38]
    cmp r8, r0
    bge _L20b7abc
    ldr r0, [sp, #4]
    mov r4, r0, lsl #1
_L20b7a4c:
    mov r1, r7
    cmp r7, #0
    movle r1, #0
    cmp r1, sb
    movgt r1, sb
    add r0, sp, #0x2c
    strh r1, [r0, r4]
    ldrsh r1, [sp, #0x2e]
    ldrsh r2, [sp, #0x2c]
    mov r0, r11
    strh r1, [sp, #0x22]
    strh r2, [sp, #0x20]
    ldr r2, [r0]
    add r1, sp, #0x20
    ldr r2, [r2]
    blx r2
    tst r0, #0x8000
    ldrnesh r1, [r10]
    addne r1, r1, r8
    movne r1, r1, lsl #1
    strneh r0, [r6, r1]
    add r0, r7, r5
    mov r0, r0, lsl #0x10
    mov r7, r0, asr #0x10
    ldrsh r0, [sp, #0x38]
    add r8, r8, #1
    cmp r8, r0
    blt _L20b7a4c
_L20b7abc:
    ldr r0, [sp, #0x14]
    ldrsh r1, [sp, #0x3a]
    add r0, r0, #1
    mov r2, r0, lsl #0x10
    cmp r1, r2, asr #16
    ldr r1, [sp, #0x18]
    ldr r0, [sp, #0x1c]
    add r1, r1, r0
    mov r0, r2, asr #0x10
    str r0, [sp, #0x14]
    mov r0, r1, lsl #0x10
    mov r0, r0, asr #0x10
    str r0, [sp, #0x18]
    bgt _L20b79e4
    add sp, sp, #0x54
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

}}
