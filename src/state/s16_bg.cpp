#include "state.h"
#include "../region.h"

#define REGW_DATA(addr) (REGW(addr, (addr) - 0x20, (addr) + 0xc0))

struct Pair { s32 x, y; };
extern "C" u8 g_nameTab[5];
extern "C" void func_0209dc24(void);
extern "C" void func_02012f54(s32 a);
extern "C" void GX_SetBankForSubBG(s32 bank);
extern "C" void GX_SetBankForSubBGExtPltt(s32 bank);

// rom: 0x020b11dc func_020b11dc
s32 func_020b11dc(s32 i) {
    struct Name { s8 c[5]; };
    Name t = *(Name*)g_nameTab;
    return t.c[i];
}

// rom: 0x020b1224 func_020b1224
extern "C" u32 data_0217d31c;
extern "C" u32 data_0217d320;
extern "C" u32 data_0217d324;
extern "C" u32 data_0217d328;
void func_020b1224(void)
{
    struct FadeTail {
        u8 pad[0xfc];
        s32 fade0, fade1, fade2, fade3;
        void init() volatile {
            fade0 = 4;
            fade1 = 62;
            fade2 = 10;
            fade3 = 6;
        }
    };
    vu32* ofs = (vu32*)0x04001014;
    vu16* bg3;
    vu16* bg2;
    vu16* bg1;
    vu16* bg0;
    WorkArea* volatile* work = (WorkArea* volatile*)REGW_DATA(0x0217d348);
    (*work)->timer = 0;
    (*work)->blink = 0;
    func_0209dc24();
    Pair* scroll1 = (Pair*)&data_0217d31c;
    Pair* scroll1v = (Pair*)&data_0217d320;
    scroll1->x = -256;
    scroll1v->x = 0;
    *ofs = (scroll1->x & 0x1ff) | ((scroll1v->x << 16) & 0x1ff0000);
    Pair* scroll2 = (Pair*)&data_0217d324;
    Pair* scroll2v = (Pair*)&data_0217d328;
    scroll2->x = -256;
    scroll2v->x = 0;
    ofs[1] = (scroll2->x & 0x1ff) | ((scroll2v->x << 16) & 0x1ff0000);
    func_02012f54(0);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubBGExtPltt(0x80);
    bg3 = (vu16*)0x0400100e;
    bg2 = (vu16*)0x0400100c;
    bg1 = (vu16*)0x0400100a;
    bg0 = (vu16*)0x04001008;
    *bg3 = (*bg3 & 0x43) | 0x1090;
    *bg2 = (*bg2 & 0x43) | 0x5100;
    *bg1 = (*bg1 & 0x43) | 0x5300;
    *bg0 = (*bg0 & 0x43) | 0x150c;
    *bg0 = *bg0 & ~3u;
    *bg1 = (*bg1 & ~3u) | 1;
    *bg2 = (*bg2 & ~3u) | 2;
    *bg3 = (*bg3 & ~3u) | 3;
    ((volatile FadeTail*)g_subTail)->init();
}
