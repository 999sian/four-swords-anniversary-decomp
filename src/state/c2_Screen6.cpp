// Screen 6 sub-mode state machine - cluster 0x020A6A50..0x020A723C.
// v0 = per-frame update, v1 = exit, v2 = enter (see src/state/state.h).
//
// Screen 6 is an in-game screen: it loads gfx set C (chr 38 / scr 37) and set B (chr 39) plus its
// own raw pack entry 36 as the layer-B screen map, then keeps seven gfx objects alive in a
// 0x68-byte block at WORK+0x4B4 (the block ends exactly where WorkArea::phase begins).  Five of
// those objects are rebuilt every frame from the layer-B map, and four rotating "slots" carry a
// 48-frame lifetime each and are handed to func_020a6a50 while they live.  The animation only
// runs while the game is in main mode 2 (in-game) and that main mode is in sub-state 9 or 10.
// rom: 0x020a6f98 Screen6_Exit
// rom: 0x020a6ff0 Screen6_Update
#define EXTERN_C_DECL extern "C"

#include "state.h"
#include "../region.h"

extern "C" void MI_CpuFill8(...);

extern "C" void func_0209a974(...);

extern "C" void _Z17Subtask_InitBgSubi(...);

extern "C" void _Z19Subtask_LoadGfxSetCiii(...);

extern "C" void _Z19Subtask_LoadGfxSetBiii(...);

extern "C" void _Z19Subtask_LoadVarGfxBii(...);

extern "C" void _Z15Main_AllocAlignji(...);

extern "C" void func_02015d0c(...);

extern "C" void DC_FlushRange(...);

extern "C" void NNS_G2dGetUnpackedScreenData(...);

extern "C" void GXS_LoadBG2Scr(const void* src, u32 offset, u32 size);   // 0x02013BB0

extern "C" void data_020dfb80(...);

extern "C" void _Z19Subtask_LoadGfxSetAiiii(...);

extern "C" void _Z19Subtask_LoadVarGfxAii(...);

extern "C" void func_020a3778(...);

extern "C" void func_0209dd44(...);

extern "C" void func_0209b90c(...);

// --- library helpers (addresses from dsd/arm9/symbols.txt) ----------------------------------
EXTERN_C_DECL void  Mem_Fill(void* dst, int v, u32 n);                     // 0x02015B94
EXTERN_C_DECL void  Mem_Copy(const void* src, void* dst, u32 n);           // 0x02015D0C
EXTERN_C_DECL void  Cache_Flush(const void* p, u32 n);                     // 0x020184B8
EXTERN_C_DECL void* Main_AllocAlign(u32 size, int align);                  // 0x0208E164
EXTERN_C_DECL u32   Pack_Offset(int i);                                    // 0x0209B700
EXTERN_C_DECL u32   Pack_Size(int i);                                      // 0x0209B714
EXTERN_C_DECL void  parse_NSCR(void* raw, void* out);                      // 0x020C3028
EXTERN_C_DECL void  SubTask_InitBgSub0(int flag);                          // 0x0209A974
EXTERN_C_DECL void  func_02015854(int chan);                               // 0x02015854
EXTERN_C_DECL void  func_020a3570(void* objs);                             // 0x020A3570 ids -> objs
EXTERN_C_DECL void  func_020a6480(int id, void* map);                      // 0x020A6480
EXTERN_C_DECL void  func_020a64c8(int id, void* map);                      // 0x020A64C8
EXTERN_C_DECL void  func_020a650c(int id, void* map);                      // 0x020A650C
EXTERN_C_DECL void  func_020a6658(int id, void* map);                      // 0x020A6658
EXTERN_C_DECL void  func_020a66f0(int id, void* map);                      // 0x020A66F0
EXTERN_C_DECL void  func_020a6788(int id, void* map);                      // 0x020A6788
EXTERN_C_DECL void  func_020a6830(int id, void* map);                      // 0x020A6830
EXTERN_C_DECL void func_020a6a50(int i, s32 x, s32 y, s32 life, int traced); // 0x020A6A50 (src/carve/g_020a6480.cpp)
EXTERN_C_DECL void func_020a6cc0(int x, int y); // 0x020A6CC0 (src/carve/g_020a6480.cpp)


// --- globals used by this screen ------------------------------------------------------------
EXTERN_C_DECL u8  g_mode500;          // 0x0212C500  main-mode sub-state (see m_MainMode.cpp)
EXTERN_C_DECL u8* g_subtaskPack;      // 0x0212C55C  the loaded subtask pack (base of the entries)
EXTERN_C_DECL u8  g_s6State618[];     // 0x0212C618  set once the animation is allowed to run
EXTERN_C_DECL u8  g_s6ExitFlag5BC[];  // 0x0212C5BC  +0x11 makes the exit skip its Dl_Op3
EXTERN_C_DECL u8  g_s6Result7C8[];    // 0x0212C7C8  +0x8C makes the exit skip its Dl_Op3
EXTERN_C_DECL s32 g_s6Anim[2];        // 0x0217E2CC  slot cursor / 24-frame animation counter
EXTERN_C_DECL u8  g_s6Dfb80[];        // 0x020DFB80  low word = the DMA channel func_02015854 waits on

// --- structures -----------------------------------------------------------------------------
// The layer-B gfx set: its own symbol at 0x0217A2F8 (== g_sub + 0xBC = SubState::b in
// src/data/s7_Subtask.h).  Only the fields this screen touches are named; `raw` is the heap
// buffer holding pack entry 36 and `scr` the NSCR parsed out of it.
struct Nscr { u32 pad[2]; u32 size; u8 data[1]; };   // +0x08 size, +0x0C map data
struct LayerB {
    u8*    p0;         // +0x00
    u32*   pal;        // +0x04
    u8*    p8;         // +0x08
    void*  chr;        // +0x0C
    u8*    raw;        // +0x10  raw pack entry 36
    Nscr*  scr;        // +0x14  parsed screen map
    u8*    p18;        // +0x18
    void*  chr2;       // +0x1C
};
EXTERN_C_DECL u8 g_gfxB[];        // 0x0217A2F8  the layer-B gfx set
#define LAYER_B ((LayerB*)g_gfxB)

// The screen-6 object block: WORK+0x4B4, 0x68 bytes, ending at WorkArea::phase.
struct Screen6Objs {
    u32 id[7];         // +0x00  gfx-object ids, rebuilt by func_020a3570
    s32 traced;        // +0x1C  slot func_020a6a50 is told to trace, -1 when none
    s32 life[4];       // +0x20  per-slot lifetime in frames, -1 = slot idle
    s32 pos[4][2];     // +0x30  per-slot pair handed to func_020a6a50
    s32 slot[4];       // +0x50  per-slot "in use" words
    s32 f60;           // +0x60  pair handed to func_020a6cc0
    s32 f64;           // +0x64
};

// The parts of the work area this screen uses besides WorkArea::phase/timer.
struct Screen6WorkTail {
    u8    pad0[0x934];
    void* map;         // +0x934  layer B's screen-map data
};
#define WORK_TAIL6 (*(Screen6WorkTail*)(u8*)WORK)

// SubMode28_v2 @0x020A6D68 (enter): reset the object block, load the BG/OBJ gfx sets and the
// layer-B screen map (pack entry 36), build the seven objects, then turn the sub screen on.
// rom: 0x020a6d68 Screen6_Enter
asm void Screen6_Enter(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    ldr r10, =REGW(0x217d348, 0x217d328, 0x217d408)
    mov r11, #0
    ldr r3, [r10]
    mov r5, #0x68
    str r11, [r3, #0x51c]
    ldr r0, [r10]
    mov r1, r11
    add r0, r0, #0xb4
    mov r2, r5
    add r0, r0, #0x400
    add r4, r3, #0xb4
    bl MI_CpuFill8
    sub sb, r5, #0x69
    str sb, [r4, #0x42c]
    str sb, [r4, #0x428]
    str sb, [r4, #0x424]
    mov r0, r11
    str sb, [r4, #0x420]
    bl func_0209a974
    mov r0, #1
    bl _Z17Subtask_InitBgSubi
    ldr r8, =0x400100e
    mov r0, #0x26
    ldrh r3, [r8]
    add r2, r8, #0xfc000002
    mov r1, sb
    and r3, r3, #0x43
    orr r2, r3, r2
    strh r2, [r8]
    mov r2, #0x25
    bl _Z19Subtask_LoadGfxSetCiii
    mov r0, sb
    mov r1, #0x27
    mov r2, sb
    bl _Z19Subtask_LoadGfxSetBiii
    mov r0, #3
    mov r1, r11
    bl _Z19Subtask_LoadVarGfxBii
    ldr r7, =REGW(0x217a2f8, 0x217a2d8, 0x217a3b8)
    mov r5, #0x24
    mov r0, r5
    bl Pack_Offset
    ldr r1, =g_subtaskPack
    ldr r1, [r1]
    add r0, r1, r0
    str r0, [r7, #0x10]
    mov r0, r5
    bl Pack_Size
    mov r6, r0
    mov r1, #0x20
    bl _Z15Main_AllocAlignji
    mov r5, r0
    ldr r0, [r7, #0x10]
    mov r1, r5
    mov r2, r6
    bl func_02015d0c
    mov r1, r6
    str r5, [r7, #0x10]
    mov r0, r5
    bl DC_FlushRange
    ldr r0, [r7, #0x10]
    add r1, r7, #0x14
    bl NNS_G2dGetUnpackedScreenData
    ldr r1, [r7, #0x14]
    ldr r0, [r10]
    add r1, r1, #0xc
    str r1, [r0, #0x934]
    add r0, r4, #0x400
    bl func_020a3570
    ldr r1, [r10]
    ldr r0, [r4, #0x400]
    ldr r1, [r1, #0x934]
    bl func_020a6480
    ldr r1, [r10]
    ldr r0, [r4, #0x404]
    ldr r1, [r1, #0x934]
    bl func_020a64c8
    ldr r0, [r4, #0x408]
    ldr r1, [r10]
    ldr r1, [r1, #0x934]
    bl func_020a650c
    ldr r0, [r4, #0x40c]
    ldr r1, [r10]
    ldr r1, [r1, #0x934]
    bl func_020a6658
    ldr r0, [r4, #0x410]
    ldr r1, [r10]
    ldr r1, [r1, #0x934]
    bl func_020a66f0
    ldr r0, [r4, #0x414]
    ldr r1, [r10]
    ldr r1, [r1, #0x934]
    bl func_020a6788
    ldr r0, [r4, #0x418]
    ldr r1, [r10]
    ldr r1, [r1, #0x934]
    bl func_020a6830
    ldr r1, [r7, #0x14]
    add r0, r1, #0xc
    ldr r1, [r1, #8]
    bl DC_FlushRange
    ldr r2, [r7, #0x14]
    mov r1, r11
    add r0, r2, #0xc
    ldr r2, [r2, #8]
    bl GXS_LoadBG2Scr
    ldr r0, =data_020dfb80
    ldr r0, [r0]
    bl func_02015854
    mov r0, sb
    mov r1, #0x28
    mov r2, sb
    mov r3, sb
    bl _Z19Subtask_LoadGfxSetAiiii
    mov r0, #4
    mov r1, r11
    bl _Z19Subtask_LoadVarGfxAii
    mov r0, #8
    bl func_020a3778
    bl GetGlobalContext
    mov r1, #0x18
    str r1, [r0, #0x10]
    mov r4, #0xa8
    str r4, [r0, #0x14]
    mov r0, r11
    bl func_0209dd44
    sub r2, r8, #0xe
    add r0, r4, #0x7e0
    ldr r1, [r2]
    bic r1, r1, #0x1f00
    orr r1, r1, #0x1c00
    str r1, [r2]
    bl func_0209b90c
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// SubMode17_v1 @0x020A6F98 (exit): drop the four screen-object slots and the layer-A gfx set,
// and queue the display-list op unless the stage result still owns the display.
void Screen6_Exit(void) {
    for (u32 i = 0; i < 4; i++) Obj_Free(i);
    Obj_FreeGfx(g_sub + 0x1c);
    if (g_s6Result7C8[0x8c] == 0 && g_s6ExitFlag5BC[0x11] == 0) Dl_Op3(0x1000);
}

// SubMode06_v0 @0x020A6FF0 (update): refresh the five per-frame objects from the layer-B map,
// then - only in main mode 2 while that mode sits in sub-state 9 or 10 - run the four slots and
// advance the two cursors.
void Screen6_Update(void) {
    Screen6Objs* objs = (Screen6Objs*)((u8*)WORK + 0x4b4);
    LayerB* lb = LAYER_B;
    func_020a3570(objs);
    WORK_TAIL6.map = lb->scr->data;
    func_020a650c(objs->id[2], WORK_TAIL6.map);
    func_020a6658(objs->id[3], WORK_TAIL6.map);
    func_020a66f0(objs->id[4], WORK_TAIL6.map);
    func_020a6788(objs->id[5], WORK_TAIL6.map);
    func_020a6830(objs->id[6], WORK_TAIL6.map);
    Cache_Flush(WORK_TAIL6.map, lb->scr->size);
    GXS_LoadBG2Scr(WORK_TAIL6.map, 0, lb->scr->size);
    func_02015854(*(s32*)g_s6Dfb80);
    if (g_mainMode != 2) return;
    if ((u8)(g_mode500 + 0xf7) > 1) return;              // g_mode500 must be 9 or 10
    if (g_s6State618[0] == 0) return;
    for (s32 i = 0; i < 4; i++) {
        s32 idx = (g_s6Anim[0] + i) % 4;
        if (objs->slot[idx] == 0) continue;
        s32 px = objs->pos[idx][0];
        s32 py = objs->pos[idx][1];
        if (px != 0 || py != 0)
            func_020a6a50(idx, px, py, objs->life[idx], objs->traced == idx);
        if (objs->life[idx] >= 0) {
            objs->life[idx]++;
            if (objs->life[idx] >= 0x30) objs->life[idx] = -1;
        }
    }
    // Park the slot cursor on the next used slot, then tick the 24-frame animation counter.
    s32 idx = g_s6Anim[0];
    for (s32 i = 0; i < 4; i++) {
        idx = (idx + 1) % 4;
        g_s6Anim[0] = idx;
        if (objs->slot[idx] != 0) break;
    }
    if (objs->f60 != 0 || objs->f64 != 0) func_020a6cc0(objs->f60, objs->f64);
    g_s6Anim[1] = (g_s6Anim[1] + 1) % 24;
}
