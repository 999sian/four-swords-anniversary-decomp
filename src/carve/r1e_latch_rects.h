#pragma once
struct LatchedRects {
    u8 pad00[0x1c];
    s32 x, width, dx, y, height, dy;
    u16 enabled;
};
// NitroSDK CP divider inlines (CP_SetDivImm32_32 / CP_SetDiv32_32 / CP_GetDivResult32).
static inline void R1e_SetDivDenom32(u32 denom) {
    *(volatile unsigned long long*)0x04000298 = denom;
}
static inline void R1e_SetDivImm32_32(u32 numer, u32 denom) {
    *(volatile u32*)0x04000290 = numer;
    R1e_SetDivDenom32(denom);
}
static inline void R1e_SetDiv32_32(u32 numer, u32 denom) {
    *(volatile u16*)0x04000280 = 0;
    R1e_SetDivImm32_32(numer, denom);
}
static inline void R1e_WaitDiv(void) {
    while (*(volatile u16*)0x04000280 & 0x8000) {}
}
static inline s32 R1e_GetDivResult32(void) {
    R1e_WaitDiv();
    return *(volatile s32*)0x040002a0;
}
extern "C" u32 _Z13func_02019704v(void);
extern "C" void _Z13R1h_EnableIrqj(u32);
struct LatchingRect : R1eRect {
    inline void latch(volatile LatchedRects* out) {
        long zero = 0;
        if (this == 0) { out->enabled = zero; return; }
        u32 irq = _Z13func_02019704v();
        volatile R1eFb* divider = (volatile R1eFb*)0x04000280;
        int width = f04;
        if (width) {
            divider->h00 = zero;
            divider->f10 = 0x10000000;
            int x = f00;
            divider->f18 = width;
            divider->f1c = zero;
            out->x = x;
            out->width = width;
            while (divider->h00 & 0x8000) {}
            out->dx = *(volatile s32*)0x040002a0;
        } else { out->x = zero; out->width = zero; out->dx = zero; }
        int height = f06;
        if (height) {
            divider->h00 = zero;
            divider->f10 = 0x10000000;
            int y = f02;
            divider->f18 = height;
            divider->f1c = zero;
            out->y = y;
            out->height = height;
            while (divider->h00 & 0x8000) {}
            out->dy = *(volatile s32*)0x040002a0;
        } else { out->y = zero; out->height = zero; out->dy = zero; }
        _Z13R1h_EnableIrqj(irq);
        out->enabled = 1;
    }
    // Same, with the divider's DENOM written as one 64-bit value (CP_SetDiv32_32).
    inline void latch64(volatile LatchedRects* out) {
        long zero = 0;
        if (this == 0) { out->enabled = zero; return; }
        u32 irq = _Z13func_02019704v();
        volatile R1eFb* divider = (volatile R1eFb*)0x04000280;
        int width = f04;
        if (width) {
            divider->h00 = zero;
            divider->f10 = 0x10000000;
            unsigned long long denom = (u32)width;
            int x = f00;
            *(volatile unsigned long long*)0x04000298 = denom;
            out->x = x;
            out->width = width;
            while (divider->h00 & 0x8000) {}
            out->dx = *(volatile s32*)0x040002a0;
        } else { out->x = zero; out->width = zero; out->dx = zero; }
        int height = f06;
        if (height) {
            divider->h00 = zero;
            divider->f10 = 0x10000000;
            unsigned long long denom = (u32)height;
            int y = f02;
            *(volatile unsigned long long*)0x04000298 = denom;
            out->y = y;
            out->height = height;
            while (divider->h00 & 0x8000) {}
            out->dy = *(volatile s32*)0x040002a0;
        } else { out->y = zero; out->height = zero; out->dy = zero; }
        _Z13R1h_EnableIrqj(irq);
        out->enabled = 1;
    }
};
