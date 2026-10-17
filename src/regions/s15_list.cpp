// Carved unit 0x020a5f14..0x020a6158: Cls_021249a4's virtuals vf05..vf21 (the window/list item
// widget, layout in s15_list.h).  dsd names each body Cls_021249a4_vfNN and the vtable and the
// -4 thunks at 0x020a6158.. reference those names, so the bodies are C-linkage free functions
// taking the object as their first argument (the `this` register of the member they implement).
#include "s15_list.h"

extern "C" {

s32   GetGlobalContext();                           // 0x0208DA4C  result discarded
void* _ZN11GameContext7getFontEv();                 // 0x0208DFC0  GameContext::getFont, this still in r0
s32   func_020a5570(Cls_021249a4* self, s32 n);     // 0x020A5570  row find

// rom: 0x020a5f14 Cls_021249a4_vf05
void Cls_021249a4_vf05(Cls_021249a4* self)
{
    if (self->m94) {
        self->ma0++;
        return;
    }
    if (self->m95) {
        self->m95 = 0;
        return;
    }
    GetGlobalContext();
    Font** fonts = (Font**)_ZN11GameContext7getFontEv();
    self->mb0 = *(s16*)((u8*)self->m60 + 0x5c);
    Font* font = fonts[0];
    self->mb4 = self->mb4 + (self->m9c + font->row[1]);
    self->ma4++;
}

// rom: 0x020a5f8c Cls_021249a4_vf06
void Cls_021249a4_vf06(Cls_021249a4* self)
{
    if (self->m94 || self->m95) {
        return;
    }
}
// rom: 0x020a5f98 Cls_021249a4_vf07
void Cls_021249a4_vf07(Cls_021249a4* self)
{
    if (self->m94 || self->m95) {
        return;
    }
}
// rom: 0x020a5fa4 Cls_021249a4_vf08
void Cls_021249a4_vf08(Cls_021249a4* self)
{
    if (self->m94 || self->m95) {
        return;
    }
}
// rom: 0x020a5fb0 Cls_021249a4_vf09
void Cls_021249a4_vf09(Cls_021249a4* self)
{
    if (self->m94 || self->m95) {
        return;
    }
}
// rom: 0x020a5fbc Cls_021249a4_vf10
void Cls_021249a4_vf10(Cls_021249a4* self)
{
    if (self->m94 || self->m95) {
        return;
    }
}
// rom: 0x020a5fc8 Cls_021249a4_vf11
void Cls_021249a4_vf11(Cls_021249a4* self)
{
    if (self->m94 || self->m95) {
        return;
    }
}

// rom: 0x020a5fd4 Cls_021249a4_vf12
void Cls_021249a4_vf12(Cls_021249a4* self, s32 n)
{
    if (!self->m94) {
        if (self->m95) {
            self->ma8 += self->m98 + 16;
        } else {
            func_020a5570(self, n - 1);
            self->mb0 += self->m98 + 16;
        }
    }
}

// rom: 0x020a602c Cls_021249a4_vf13
void Cls_021249a4_vf13(Cls_021249a4* self, s32 n)
{
    if (!self->m94) {
        if (self->m95) {
            self->ma8 += self->m98 + 16;
        } else {
            func_020a5570(self, n + 27);
            self->mb0 += self->m98 + 16;
        }
    }
}

// rom: 0x020a6084 Cls_021249a4_vf14
void Cls_021249a4_vf14(Cls_021249a4* self, s32 n)
{
    if (self->m94) {
        return;
    }
    if (self->m95) {
        self->ma8 += n;
    } else {
        self->mb0 += n;
    }
}

// rom: 0x020a60b4 Cls_021249a4_vf15
void Cls_021249a4_vf15(Cls_021249a4* self, s32 n)
{
    if (self->m94 || self->m95) {
        return;
    }
    self->mb0 = ((((s32*)self->m60)[14] << 3) - self->ma8) / 2;
}

// rom: 0x020a60e8 Cls_021249a4_vf16
void Cls_021249a4_vf16(Cls_021249a4* self, s32 n)
{
    if (self->m94 || self->m95) {
        return;
    }
    self->mb0 = (((s32*)self->m60)[14] << 3) - self->ma8;
}

// rom: 0x020a6110 Cls_021249a4_vf17
void Cls_021249a4_vf17(Cls_021249a4* self)
{
    if (self->m94 || self->m95) {
        return;
    }
}

// rom: 0x020a611c Cls_021249a4_vf18
void Cls_021249a4_vf18(Cls_021249a4* self, s32 v)
{
    if (!self->m94 && !self->m95) {
        self->mb8 = v;
    }
}

// rom: 0x020a6134 Cls_021249a4_vf19
void Cls_021249a4_vf19(Cls_021249a4* self)
{
    if (self->m94 || self->m95) {
        return;
    }
}
// rom: 0x020a6140 Cls_021249a4_vf20
void Cls_021249a4_vf20(Cls_021249a4* self)
{
    if (self->m94 || self->m95) {
        return;
    }
}
// rom: 0x020a614c Cls_021249a4_vf21
void Cls_021249a4_vf21(Cls_021249a4* self)
{
    if (self->m94 || self->m95) {
        return;
    }
}

}
