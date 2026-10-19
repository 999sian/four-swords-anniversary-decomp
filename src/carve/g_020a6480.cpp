#define EXTERN_C_DECL extern "C"

#include "../region.h"

extern "C" void func_0209b5a4(...);
extern "C" int Dl_MakeCmd(int x, int y, int attr, int pal, int extra, unsigned char* out);

extern "C" void func_0209b2f4(...);
extern "C" void func_0209b680(...);
extern "C" void func_0209b3d8(...);
extern "C" void NNS_G2dEntryOamManagerOam(...);
extern unsigned short tab_02124ac8[];
extern unsigned short tab_02124ad6[];
extern "C" const unsigned short data_020df054[][4]; // OBJ width  [shape][size]
extern "C" const unsigned short data_020df03c[][4]; // OBJ height [shape][size]
extern "C" unsigned char* g_graphicsScanlineState;  // +0x3E0 OAM buffer, +0x460 OAM count
extern "C" unsigned char g_sub[];                    // OAM manager

#pragma cplusplus off

// rom: 0x20a6480 func_020a6480
void func_020a6480(int i, void* p)
{
    func_0209b2f4(p, 6, 0x15, 0x10, 2, 4, tab_02124ac8[i]);
}

// rom: 0x20a64c8 func_020a64c8
void func_020a64c8(int i, void* p)
{
    func_0209b2f4(p, 0x16, 0x15, 4, 2, 4, tab_02124ad6[i]);
}

// rom: 0x20a650c func_020a650c
void func_020a650c(int secs, void* p)
{
    int m = secs / 60;
    int s = secs % 60;
    if (m > 99)
        m = 99;
    func_0209b680(p, 0x1a, 0x15, 3, (unsigned short)(m / 10 + 8));
    func_0209b680(p, 0x1b, 0x15, 3, (unsigned short)(m % 10 + 8));
    func_0209b680(p, 0x1c, 0x15, 3, 7);
    func_0209b680(p, 0x1d, 0x15, 3, (unsigned short)(s / 10 + 8));
    func_0209b680(p, 0x1e, 0x15, 3, (unsigned short)(s % 10 + 8));
}

// rom: 0x20a6658 func_020a6658
void func_020a6658(int mode, void* p)
{
    func_0209b5a4(p, 2, 6, 0, 0x180);
    func_0209b5a4(p, 4, 6, 0, 0x180);
    switch (mode) {
    case 2:
        func_0209b3d8(p, 4, 6, 0, 1);
    case 1:
        func_0209b3d8(p, 2, 6, 0, 1);
    }
}

// rom: 0x20a66f0 func_020a66f0
void func_020a66f0(int mode, void* p)
{
    func_0209b5a4(p, 2, 0xb, 0, 0x180);
    func_0209b5a4(p, 4, 0xb, 0, 0x180);
    switch (mode) {
    case 2:
        func_0209b3d8(p, 4, 0xb, 1, 3);
    case 1:
        func_0209b3d8(p, 2, 0xb, 1, 3);
    }
}

// rom: 0x20a6788 func_020a6788
void func_020a6788(int mode, void* p)
{
    func_0209b5a4(p, 2, 0x10, 0, 0x180);
    func_0209b5a4(p, 4, 0x10, 0, 0x180);
    switch (mode) {
    case 2:
        func_0209b3d8(p, 4, 0x10, 2, 5);
    case 1:
        func_0209b3d8(p, 2, 0x10, 2, 5);
    }
}

// rom: 0x20a6830 func_020a6830
void func_020a6830(int n, void* p)
{
    func_0209b2f4(p, 0x1b, 4, 2, 3, 0, 0x180);
    func_0209b2f4(p, 0x1b, 8, 2, 3, 0, 0x180);
    func_0209b2f4(p, 0x1b, 0xc, 2, 3, 0, 0x180);
    func_0209b2f4(p, 0x1b, 0x10, 2, 3, 0, 0x180);
    switch (n) {
    case 4:
        func_0209b2f4(p, 0x1b, 0x10, 2, 2, 0, 0x12);
        func_0209b2f4(p, 0x1b, 0x12, 2, 1, 0, 0x14);
    case 3:
        func_0209b2f4(p, 0x1b, 0xc, 2, 2, 0, 0x12);
        func_0209b2f4(p, 0x1b, 0xe, 2, 1, 0, 0x14);
    case 2:
        func_0209b2f4(p, 0x1b, 8, 2, 2, 0, 0x12);
        func_0209b2f4(p, 0x1b, 0xa, 2, 1, 0, 0x14);
    case 1:
        func_0209b2f4(p, 0x1b, 4, 2, 2, 0, 0x12);
        func_0209b2f4(p, 0x1b, 6, 2, 1, 0, 0x14);
    case 0:
        break;
    }
}

// rom: 0x20a6a50 func_020a6a50
#pragma opt_propagation off
void func_020a6a50(int index, int x, int y, int timer, unsigned char selected)
{
    struct StageSlotView {
        unsigned char reserved[0x24];
        unsigned int flags : 2;
        unsigned int : 30;
        unsigned char tail[0xc];
    };
    struct OamStateView {
        unsigned char reserved[0x3e0];
        unsigned char oam[0x80];
        int count;
    };
    struct TimerView { int reserved; int timer; };
    extern struct StageSlotView g_stageSlots[];
    int attr, n, tile, palette;
    long width, height;
    unsigned int kind = g_stageSlots[index].flags;
    if (timer >= 0) {
        int attr, n;
        attr = 0x80000000;
        n = Dl_MakeCmd(x + 0x38 - (unsigned)data_020df054[(attr & 0xc000) >> 14][((unsigned)attr & 0xc0000000) >> 30] / 2,
                       y + 0x10 - (unsigned)data_020df03c[(attr & 0xc000) >> 14][((unsigned)attr & 0xc0000000) >> 30] / 2,
                       ((timer / 6) % 4) * 4 + 0x40, 1, attr, g_graphicsScanlineState + 0x3e0);
        NNS_G2dEntryOamManagerOam(g_sub, g_graphicsScanlineState + 0x3e0, (unsigned short)n);
        ((struct OamStateView*)g_graphicsScanlineState)->count += n;
    }
    { unsigned char** state = &g_graphicsScanlineState;
    const unsigned short (*widths)[4] = data_020df054;
    const unsigned short (*heights)[4] = data_020df03c;
    extern int g_s6Anim[2];
    attr = 0;
    n = Dl_MakeCmd(x + 0x38 - (unsigned)widths[(attr & 0xc000) >> 14][((unsigned)attr & 0xc0000000) >> 30] / 2,
                   y + 0x10 - (unsigned)heights[(attr & 0xc000) >> 14][((unsigned)attr & 0xc0000000) >> 30] / 2,
                   g_s6Anim[1] / 8 + 0x20,
                   kind + 7, attr, (*state) + 0x3e0);
    NNS_G2dEntryOamManagerOam(g_sub, (*state) + 0x3e0, (unsigned short)n);
    ((struct OamStateView*)(*state))->count += n;
    palette = 0;
    if (selected) {
        attr = 0;
        width = widths[(attr & 0xc000) >> 14][((unsigned)attr & 0xc0000000) >> 30];
        height = heights[(attr & 0xc000) >> 14][((unsigned)attr & 0xc0000000) >> 30];
        tile = 0x23;
    } else {
        attr = 0x4000;
        width = widths[(attr & 0xc000) >> 14][((unsigned)attr & 0xc0000000) >> 30];
        height = heights[(attr & 0xc000) >> 14][((unsigned)attr & 0xc0000000) >> 30];
        tile = index * 2;
        palette = kind + 7;
    }
    n = Dl_MakeCmd(x + 0x38 - width / 2, y + 0x10 - height / 2 - 8,
                   tile, palette, attr, (*state) + 0x3e0);
    NNS_G2dEntryOamManagerOam(g_sub, (*state) + 0x3e0, (unsigned short)n);
    ((struct OamStateView*)(*state))->count += n;
    }
}
#pragma opt_propagation reset
// rom: 0x20a6cc0 func_020a6cc0
// The ROM keeps `attr` in a register and masks it at run time: built without propagation.
#pragma opt_propagation off
void func_020a6cc0(int x, int y)
{
    int attr = 0;
    int n = Dl_MakeCmd(x + 0x38 - (unsigned)data_020df054[(attr & 0xc000) >> 14][(attr & 0xc0000000) >> 30] / 2,
                       y + 0x10 - (unsigned)data_020df03c[(attr & 0xc000) >> 14][(attr & 0xc0000000) >> 30] / 2,
                       0x24, 0, attr, g_graphicsScanlineState + 0x3e0);
    NNS_G2dEntryOamManagerOam(g_sub, g_graphicsScanlineState + 0x3e0, (unsigned short)n);
    *(int*)(g_graphicsScanlineState + 0x460) += n;
}
#pragma opt_propagation reset
