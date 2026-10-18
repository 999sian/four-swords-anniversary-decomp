// Screen 10 (cluster 0x020C8C60..0x020C8D20): the "4 Swords / mode select" screen.
// This is one of the highest sub-mode indices, so it is entered from the tail of the chain.
// rom: 0x020c8c60 Screen10_Enter   (SubMode32_v2_s10)
// rom: 0x020c8cc4 Screen10_Exit    (SubMode21_v1_s10)
// rom: 0x020c8cf8 Screen10_Update  (SubMode10_v0_s10)
#include "state.h"

struct GlobalScrollContext {
    u8  pad00[0x10];
    s32 scrollX; // +0x10 (16)
    s32 scrollY; // +0x14 (20)
};

// SubMode32_v2 @0x020C8C60 (enter).
void Screen10_Enter(void) {
    Subtask_InitBgSub(1);
    Subtask_LoadGfxSetA(43, 42, -1, -1);
    Obj_Init0(0);
    Gfx2_0(4);
    GlobalScrollContext* ctx = (GlobalScrollContext*)GetGlobalContext();
    ctx->scrollX = 0;
    ctx->scrollY = 0;
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | 0x1000;
    Dl_Op4(0x1000);
}

// SubMode21_v1 @0x020C8CC4 (exit).
void Screen10_Exit(void) {
    for (u32 i = 0; i < 4; i++) Obj_Free(i);
    Obj_FreeGfx(g_sub + 0x1c);
    Dl_Op3(0x1000);
}

// SubMode10_v0 @0x020C8CF8 (update): no per-frame work.
void Screen10_Update(void) {}

// Not code: the 0xE4 bytes from 0x020C8CFC (end of Screen10_Update) to 0x020C8DE0, where dsd's
// .text range ends.  The carve runs this unit to that 32-byte section end (docs/WORKFLOW.md,
// "When a carve fails"), so the source reproduces them verbatim.  dsd's Thumb func_020c8d20
// inside them is a false function (docs/REMAINING.md).  [INFERENCE] 0x020C8CFC is where
// __cweh_GetExceptionTableRange's empty exception table sits, i.e. the head of the static
// module's .rodata: a 128-byte high-entropy block, then a u16 table.
asm void Screen10_TextTail(void)
{
#include "romasm/state/c6_Screen10/Screen10_TextTail.inc"
}
