// Screen 0/1/2 of the sub-mode state machine (cluster 0x0209C6C8..0x0209C8xx).
// v0 = per-frame update, v1 = exit (called by func_020827a8), v2 = enter.
// rom: 0x0209c6c8 Screen0_Update
// rom: 0x0209c6f4 Screen1_Enter
// rom: 0x0209c75c Screen1_Exit
// rom: 0x0209c770 Screen1_Update
// rom: 0x0209c79c Screen2_Enter
// rom: 0x0209c84c Screen2_Exit
// rom: 0x0209c88c Screen2_Update
#include "state.h"



struct SubStateArena {
    u8  pad00[0xFC];
    s32 fadeCounter; // +0xFC
};

struct GlobalScrollContext {
    u8  pad00[0x10];
    s32 scrollX; // +0x10 (16)
    s32 scrollY; // +0x14 (20)
};

// ---- state 0 ------------------------------------------------------------------------------
// SubMode00_v0 @0x0209C6C8: idle; as soon as the display-list arena is empty, (re)run the
// transition into the requested sub-mode.
void Screen0_Update(void) {
    if (g_dl.pendingCount > 0) return;
    func_020827a8(g_subModeReq);
}

// ---- state 1: "loading / fade-in" screen ---------------------------------------------------
// SubMode23_v2 @0x0209C6F4 (enter).
void Screen1_Enter(void) {
    ((SubStateArena*)g_sub)->fadeCounter = 0;
    Subtask_InitBgSub(0);
    Subtask_LoadGfxSetC(12, 13, 14);
    Obj_Init0(0);
    Gfx2_0(0);
    GlobalScrollContext* ctx = (GlobalScrollContext*)GetGlobalContext();
    ctx->scrollX = 0;
    ctx->scrollY = 0;
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | 0x1800;
    Dl_Op2();
}

// SubMode12_v1 @0x0209C75C (exit).
void Screen1_Exit(void) {
    Subtask_ClearSlotUsed();
    Dl_Op6(0x1000);
}

// SubMode01_v0 @0x0209C770 (update): count 90 frames, then move to sub-mode 2.
void Screen1_Update(void) {
    s32 v = ((SubHead*)g_sub)->counter;
    if (v <= 0x5a) {
        ((SubHead*)g_sub)->counter = v + 1;
        return;
    }
    func_020827a8(2);
}

// ---- state 2: "title / attract" screen -----------------------------------------------------
// SubMode24_v2 @0x0209C79C (enter).
void Screen2_Enter(void) {
    WORK_TAIL->phase = 0;
    Subtask_InitBgSub(0);
    Subtask_LoadGfxSetC(15, 16, 17);
    Subtask_LoadGfxSetB(18, 19, 35);
    Subtask_LoadVarGfxB(0, 0x2000);
    Subtask_LoadGfxSetA(23, 26, -1, -1);
    Subtask_LoadVarGfxA(1, 0x2000);
    Obj_Init0(0);
    Gfx2_0(0x100);
    GlobalScrollContext* ctx = (GlobalScrollContext*)GetGlobalContext();
    ctx->scrollX = 0;
    ctx->scrollY = 0;
    REG_DISPCNT_SUB &= ~0x1f00;
    Dl_Op4(0x888);
}

// SubMode13_v1 @0x0209C84C (exit).
void Screen2_Exit(void) {
    REG_DISPCNT_SUB &= ~0x1f00;
    for (u32 i = 0; i < 4; i++) Obj_Free(i);
    Obj_FreeGfx(g_sub + 0x1c);
}

// SubMode02_v0 @0x0209C88C (update): the title's touch screen. Blinks its picture (BG2) every 45 frames.
// Once A or Start is pressed, or the title is already leaving, it flashes quickly for 40 frames and moves
// on to screen 3, the menu. Shows nothing during boot and the save error screen.
void Screen2_Update(void) {
    if (g_mainMode == TITLE_MAIN_MODE_BOOT || g_mainMode == TITLE_MAIN_MODE_SAVE_ERROR) {
        REG_DISPCNT_SUB &= ~SUB_LAYERS_MASK;
        return;
    }
    if (WORK->phase == 0) {
        if (WORK->timer % TITLE_BLINK_FRAMES == 0) {
            WORK->blink++;
            if (WORK->blink & 1) REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~SUB_LAYERS_MASK) | SUB_LAYERS_BG2;
            else REG_DISPCNT_SUB &= ~SUB_LAYERS_MASK;
        }
        if (WORK->timer > TITLE_INPUT_DELAY) {
            if ((g_keyInput & TITLE_KEYS_START) != 0 || Title_IsLeaving() != 0) {
                WORK->phase = 1;
                if ((g_keyInput & TITLE_KEYS_START) != 0) Sound_Play(TITLE_SFX_START);
            }
        }
    } else {
        WORK->phase++;
        s32 flashFrame = WORK->phase;
        if (flashFrame < 5) REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~SUB_LAYERS_MASK) | SUB_LAYERS_BG2;
        else if (flashFrame < 10) REG_DISPCNT_SUB &= ~SUB_LAYERS_MASK;
        else if (flashFrame < 15) REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~SUB_LAYERS_MASK) | SUB_LAYERS_BG2;
        else if (flashFrame < 20) REG_DISPCNT_SUB &= ~SUB_LAYERS_MASK;
        else if (flashFrame < 40) REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~SUB_LAYERS_MASK) | SUB_LAYERS_BG2;
        else {
            REG_DISPCNT_SUB &= ~SUB_LAYERS_MASK;
            SubMode_Set(3);
            Title_StartLeaving();
        }
    }
    WORK->timer++;
}
