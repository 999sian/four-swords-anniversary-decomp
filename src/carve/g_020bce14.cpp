#define EXTERN_C_DECL extern "C"

#include "region.h"

extern "C" void OS_WaitVBlankIntr(...);

extern "C" void func_02012ea8(...);

extern "C" void _ZN4ntmv3m2d12ManualViewer12updateScrollEv(...);

extern "C" void _ZN4ntmv3m2d23m2d_SetMasterBrightnessEi(...);

extern "C" void applyScroll(...);

extern "C" void func_020be9f0(...);

extern "C" void func_0201d038(...);

extern "C" void func_020beb00(...);

extern "C" int handleScrollButton(...);

extern "C" int handleTocInput(...);

extern "C" int handleDrag(...);

extern "C" int handleDpadScroll(...);

extern "C" void handleButtons(...);

extern "C" void shutdown(...);

// rom: 0x020bce14 func_020bce14
// Manual viewer main loop: fade out, run the input loop until the quit flag, fade in, shut down.
struct ViewerTouch { unsigned short x; unsigned short y; unsigned short touch; unsigned short validity; };
extern "C" void func_020bce14(unsigned char* mv)
{
    int i;
    ViewerTouch touch;
    OS_WaitVBlankIntr();
    func_02012ea8();
    *(volatile unsigned int*)0x4001000 |= 0x10000;
    i = 17;
    do {
        i--;
        _ZN4ntmv3m2d12ManualViewer12updateScrollEv(mv);
        OS_WaitVBlankIntr();
        _ZN4ntmv3m2d23m2d_SetMasterBrightnessEi(i * 16 / 16);
        applyScroll(mv, 0);
    } while (i > 0);
    while (mv[0x40621] == 0) {
        func_020be9f0(mv + 0x403a0);
        if ((*(unsigned short*)0x2ffffa8 & 0x8000) >> 15) {
            func_0201d038(4, 0, 0);
        }
        touch.x = 0;
        touch.y = 0;
        func_020beb00(mv + 0x403a6, &touch);
        switch (*(short*)(mv + 0x403a6 + 0x278)) {
        case 0:
            if (handleScrollButton(mv, &touch)) break;
            if (handleTocInput(mv, &touch)) break;
            if (handleDrag(mv, &touch)) break;
            if (handleDpadScroll(mv)) break;
            handleButtons(mv);
            break;
        case 1:
            handleScrollButton(mv, &touch);
            break;
        case 2:
            handleTocInput(mv, &touch);
            break;
        case 3:
            handleDrag(mv, &touch);
            break;
        case 4:
            handleDpadScroll(mv);
            break;
        }
        _ZN4ntmv3m2d12ManualViewer12updateScrollEv(mv);
        OS_WaitVBlankIntr();
        applyScroll(mv, 0);
    }
    for (i = 0; i < 17; i++) {
        _ZN4ntmv3m2d12ManualViewer12updateScrollEv(mv);
        OS_WaitVBlankIntr();
        _ZN4ntmv3m2d23m2d_SetMasterBrightnessEi(i * 16 / 16);
        applyScroll(mv, 0);
    }
    shutdown(mv);
}

