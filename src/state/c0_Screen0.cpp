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

struct DlQueueArena {
    u8  pad00[0xF50];
    s32 pendingCount; // +0xF50
};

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
    if (((DlQueueArena*)g_dl)->pendingCount > 0) return;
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

// SubMode02_v0 @0x0209C88C (update): title screen. Blinks the DISPCNT luminance bits every
// 45 frames, and after 30 frames either a key or func_020510F0() starts the 5-step fade-out.
void Screen2_Update(void) {
    if (g_mainMode == 0 || g_mainMode == 11) {
        REG_DISPCNT_SUB &= ~0x1f00;
        return;
    }
    if (WORK->phase == 0) {
        if (WORK->timer % 45 == 0) {
            WORK->blink++;
            if (WORK->blink & 1) REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | 0x400;
            else REG_DISPCNT_SUB &= ~0x1f00;
        }
        if (WORK->timer > 30) {
            if ((g_keyInput & 9) != 0 || func_020510F0() != 0) {
                WORK->phase = 1;
                if ((g_keyInput & 9) != 0) func_02076FE0(0x3e);
            }
        }
    } else {
        WORK->phase++;
        s32 p = WORK->phase;
        if (p < 5) REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | 0x400;
        else if (p < 10) REG_DISPCNT_SUB &= ~0x1f00;
        else if (p < 15) REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | 0x400;
        else if (p < 20) REG_DISPCNT_SUB &= ~0x1f00;
        else if (p < 40) REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | 0x400;
        else {
            REG_DISPCNT_SUB &= ~0x1f00;
            func_020827a8(3);
            func_02051070();
        }
    }
    WORK->timer++;
}
