#define EXTERN_C_DECL extern "C"

#include "region.h"
#include "manual_run.h"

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
// Runs the digital manual until the player leaves it: fades in from white, then each frame reads the pad and the
// stylus and passes them to the control that's in use (or to each in turn until one takes them), and at the end
// fades out to white and shuts the viewer down. Closing the lid puts the console to sleep.
extern "C" void func_020bce14(ManualViewerRun* viewer)
{
    int brightness;
    ViewerTouch touch;
    OS_WaitVBlankIntr();
    GX_DispOn();
    REG_DISPCNT_SUB |= DISPCNT_SUB_ON;
    brightness = MANUAL_FADE_FRAMES + 1;
    do {
        brightness--;
        ManualViewer_UpdateScroll(viewer);
        OS_WaitVBlankIntr();
        m2d_SetMasterBrightness(brightness * MASTER_BRIGHTNESS_MAX / MANUAL_FADE_FRAMES);
        applyScroll(viewer, 0);
    } while (brightness > 0);
    while (viewer->exitRequested == 0) {
        ManualPad_Read(viewer->pad);
        if ((HW_BUTTON_XY_BUF & LID_CLOSED_MASK) >> LID_CLOSED_SHIFT) {
            PM_GoSleepMode(PM_TRIGGER_COVER_OPEN, 0, 0);
        }
        touch.x = 0;
        touch.y = 0;
        ManualTouch_Read(viewer->touch, &touch);
        switch (viewer->inputState) {
        case MANUAL_INPUT_IDLE:
            if (handleScrollButton(viewer, &touch)) break;
            if (handleTocInput(viewer, &touch)) break;
            if (handleDrag(viewer, &touch)) break;
            if (handleDpadScroll(viewer)) break;
            handleButtons(viewer);
            break;
        case MANUAL_INPUT_SCROLL_BUTTON:
            handleScrollButton(viewer, &touch);
            break;
        case MANUAL_INPUT_TOC:
            handleTocInput(viewer, &touch);
            break;
        case MANUAL_INPUT_DRAG:
            handleDrag(viewer, &touch);
            break;
        case MANUAL_INPUT_DPAD:
            handleDpadScroll(viewer);
            break;
        }
        ManualViewer_UpdateScroll(viewer);
        OS_WaitVBlankIntr();
        applyScroll(viewer, 0);
    }
    for (brightness = 0; brightness < MANUAL_FADE_FRAMES + 1; brightness++) {
        ManualViewer_UpdateScroll(viewer);
        OS_WaitVBlankIntr();
        m2d_SetMasterBrightness(brightness * MASTER_BRIGHTNESS_MAX / MANUAL_FADE_FRAMES);
        applyScroll(viewer, 0);
    }
    shutdown(viewer);
}

