// Screens 7, 8 and 9 of the sub-mode state machine (cluster 0x020AD954..0x020AE318).
//
// main() drives PTR_SubMode[g_subMode] (see state.h); each screen owns three handlers
// (v0 update / v1 exit / v2 enter).  Screens 7..9 are the "save-slot list" screens: the shared
// scene object at 0x0217E6F0 holds the item list of the currently highlighted slot and the
// helpers below lay that list out and emit its OAM records.
//
// rom: 0x020ad954 Scene7_ClearAnim
// rom: 0x020ad964 Scene7_AddEntry
// rom: 0x020ad9a4 Scene7_Measure
// rom: 0x020adac0 Screen7_Enter
// rom: 0x020adad4 Screen7_Exit
// rom: 0x020adae8 Screen7_Update
// rom: 0x020adafc Screen7_NoopA
// rom: 0x020adb00 Screen7_NoopB
// rom: 0x020adb04 Screen8_Enter
// rom: 0x020adb68 Screen8_Exit
// rom: 0x020adbb8 Screen8_Update
// rom: 0x020adcfc Screen9_Enter
// rom: 0x020adf84 Screen9_Cleanup
// rom: 0x020adfe4 Screen9_Exit
// rom: 0x020adff0 Screen9_Frame
// rom: 0x020ae130 Screen9_Update
// rom: 0x020ae280 Screen9_SpinBack
// rom: 0x020ae294 Screen9_SpinStop
// rom: 0x020ae2b8 Screen9_SpinFwd
// rom: 0x020ae2e4 Screen9_IsActive
// rom: 0x020ae2f4 Screen9_DestroyItems
#define EXTERN_C_DECL extern "C"

#include "state.h"
#include "../region.h"

extern "C" void func_02012f54(...);

extern "C" void GX_SetBankForSubBG(...);

extern "C" void GX_SetBankForSubBGExtPltt(...);

extern "C" void func_0209dc24(...);

extern "C" void func_0209dc6c(...);

extern "C" void func_0209dcb4(...);

extern "C" void func_0209dcfc(...);

extern "C" void func_02015c28(...);

extern "C" void DC_FlushRange(...);

extern "C" void GXS_LoadBG0Scr(...);

extern "C" void GXS_LoadBG1Scr(...);

extern "C" u32 data_020dfb80;   // 0x020DFB80 screen-9 gfx id

extern "C" void func_0209dd44(...);

extern "C" void func_020a4ff0(...);

// .data 0x021250C8..0x021250D8, read only by the screen-9 asm bodies.  One object: mwcc pools
// separately defined globals sorted by size, which would put the 8-byte table after the strings.
struct Screen9Data {
    u8   itemTab[8];   // 0x021250C8 every list item gets it as ListItem_Configure's 7th argument
    char blankRow[4];  // 0x021250D0 " ", List_SetRowText in Screen9_Enter
    char blankSel[4];  // 0x021250D4 " ", List_SetRowText in Screen9_Frame
};
extern "C" Screen9Data data_021250c8 = { { 8, 9, 10, 11, 12, 13, 14, 15 }, " ", " " };

extern "C" void ListItem_Configure(...);


extern "C" void _Z10Main_Allocj(...);

extern "C" void func_0208e670(...);

extern "C" void _ZN11GameContext11getLanguageEv(...);

extern "C" void _ZN10KmsgInterp3runEjiP6MsgCtx(...);

extern "C" void _Z19Subtask_LoadGfxSetAiiii(...);
extern "C" void MIi_CpuCopyFast(...);

extern "C" void func_020a3778(...);
extern "C" void List_FillFromItems(...);

void Screen9_Frame(void);   // 0x020ADFF0, the per-frame callback Screen9_Enter registers

extern "C" void NNS_G2dEntryOamManagerOam(...);
extern "C" void func_02082c54(...);
extern "C" void List_SetRowText(...);
extern "C" void _Z11Game_IsBusyv(...);

// --- globals outside state.h's scope ---------------------------------------------------------
// The scene object every screen hands to its per-screen helpers (0x0217E6F0).
struct SceneEntry { u8 b[0x58]; };
struct SceneWork {
    u8         pad0[0x43c];
    SceneEntry entry[96];   // +0x43C  one 0x58-byte record per list item
    u8         pad1[4];
    u32        handle0;     // +0x2540 OAM handle used by Scene7_Measure
    u32        handle1;     // +0x2544 OAM handle used by Scene7_AddEntry
    u8         pad2[0x60];
    u16        anim;        // +0x25A8 animation accumulator (Scene7_AddEntry)
};
extern "C" SceneWork g_scene;

extern "C" u8  g_stageInfo[];   // 0x0212C7C8  per-stage byte table (+0x8E = layout mode)
extern "C" u8  g_gameCfg[];     // 0x0212C5BC
// 0x0212CA20: 0x34-byte per-slot records; +0x24 packs two 1-bit .. two 2-bit flags.
struct StageSlot {
    u8  pad0[0x24];
    u32 kind : 2;   // +0x24 bits 0..1
    u32 rest : 30;
    u8  pad4[0xc];  // stride is 0x34: the ROM's `i * 0x34` array indexing needs 0xC trailing bytes
};
extern "C" StageSlot g_stageSlots[];
extern "C" u16 data_0212c584;   // 0x0212C584  sub-engine key mirror
extern "C" const s16 FX_SinCosTable_[];  // 0x020C91FC  interleaved (sin, cos) pairs

// Screen-9 state object.
struct Screen9State {
    s8  angle;      // +0x00 fixed-point rotation, written as (angle >> 2) to the BG scroll reg
    s8  spin;       // +0x01 per-frame angle delta (-1/0/+1)
    u8  pad0[2];
    u32 bufA;       // +0x04 saved from ctx+0x5C
    u32 bufB;       // +0x08 saved from ctx+0x58
    u32 flag;       // +0x0C pending input list
    u32 cursor;     // +0x10 index into ctx->list(+0x64)
    u32 active;     // +0x14
    u32 scroll;     // +0x18 (scroll >> 8) + 0x20 drives the BG scroll, (scroll >> 12) & 0xF the row
};
extern "C" Screen9State g_screen9;  // 0x02180DA8

extern "C" u8  g_list[];        // 0x02180E24  the list widget
struct ListItem { u8 b[0x68]; };
extern "C" ListItem g_listItems[16];  // 0x02180FE0
extern "C" u16 g_paletteBuf[128];     // 0x02180EE0  16 palettes x 8 colours
extern "C" u16 g_itemCfg[];           // 0x021250C8  row configuration for a list item
extern "C" u16 g_strBlankA[];         // 0x021250D0  " " - filler row used by Screen9_Enter
extern "C" u16 g_strBlankB[];         // 0x021250D4  " " - filler row used by Screen9_Frame
extern "C" u32 g_scr9GfxId;           // 0x020DFB80

// Screen-state tail at g_sub+0x3000 (0x0217D23C): the fields this cluster drives.
struct SubTailState {
    u8  pad0[0xd0];
    u8  unkD0;      // +0xD0
    s8  unkD1;      // +0xD1
    u8  pad1[0xe];
    u32 unkE0;      // +0xE0
    u32 unkE4;      // +0xE4
    u8  pad2[0x10];
    s32 bgRot;      // +0xF8  BG rotation, driven from g_screen9.angle
    u32 unkFC;      // +0xFC
    u32 unk100;     // +0x100
    u32 unk104;     // +0x104
    u32 unk108;     // +0x108
};
// The ROM reaches the tail through a plain object at 0x0217D23C (a struct-typed symbol
// reproduces mwcc's addressing there; the g_subTail byte view in state.h does not).
extern "C" SubTailState g_subTailState;  // 0x0217D23C
#define TAIL (&g_subTailState)

// Sub BG control registers (sub engine 0x04001000 block).
#define REG_BG0CNT_SUB (*(vu16*)0x04001008)
#define REG_BG1CNT_SUB (*(vu16*)0x0400100A)
#define REG_BG2CNT_SUB (*(vu16*)0x0400100C)
#define REG_BG3CNT_SUB (*(vu16*)0x0400100E)

// --- helpers owned by other clusters ---------------------------------------------------------
EXTERN_C_DECL void func_020AD070(void* scene);   // 0x020AD070 scene enter (vtable user4)
EXTERN_C_DECL void func_020AD710(void* scene);   // 0x020AD710 scene exit
EXTERN_C_DECL void func_020AD87C(void* scene);   // 0x020AD87C scene update
EXTERN_C_DECL int  func_020AC8B4(u32 handle, int n, void* dst);  // 0x020AC8B4 emit OAM record
EXTERN_C_DECL void func_0209DC24(void);          // 0x0209DC24
EXTERN_C_DECL void func_0209DC6C(void);          // 0x0209DC6C
EXTERN_C_DECL void func_0209DCB4(void);          // 0x0209DCB4
EXTERN_C_DECL void func_0209DCFC(void);          // 0x0209DCFC
EXTERN_C_DECL void func_02012F54(int v);         // 0x02012F54
EXTERN_C_DECL void func_02015084(int v);         // 0x02015084
EXTERN_C_DECL void func_02015190(int v);         // 0x02015190
EXTERN_C_DECL void func_02015C28(void* dst, int fill, int n);  // 0x02015C28 memset
EXTERN_C_DECL void Cache_Flush(void* p, int n);  // 0x020184B8
EXTERN_C_DECL void Cls_0211c138_vf02(void* p, int a, int n);   // 0x02013A38
EXTERN_C_DECL void Cls_0211c138_vf03(void* p, int a, int n);   // 0x02013AF4
EXTERN_C_DECL void func_02015854(u32 v);         // 0x02015854
EXTERN_C_DECL void Mem_Copy(void* dst, const void* src, int n);  // 0x02015B5C
EXTERN_C_DECL int  Game_IsBusy(void* ctx);       // 0x0208DE54
EXTERN_C_DECL int  func_0209ECD4(void* p);       // 0x0209ECD4
EXTERN_C_DECL int  func_0209CE48(int x, int y, int a, int b, u32 c, void* dst);  // 0x0209CE48
EXTERN_C_DECL void m2d_G2dFlushOam(u8* gfx, void* oam, u16 n);   // 0x020C36FC
EXTERN_C_DECL void* Main_Alloc(u32 n);           // 0x0208E148
EXTERN_C_DECL void Main_Free(void* p);           // 0x0208E188
EXTERN_C_DECL void func_0208E670(void* a, u32 b, u32 c);         // 0x0208E670
EXTERN_C_DECL int  GameContext_getLanguage(void* ctx);           // 0x0208DFA4
EXTERN_C_DECL void KmsgInterp_run(void* interp, u32 id, int lang, void* ctx);  // 0x0208E4E0
EXTERN_C_DECL void func_02082C54(void* fn);      // 0x02082C54 frame-callback setter
EXTERN_C_DECL void func_020A4AF0(ListItem* item, int a1, int a2, int a3, int y, int a5,
                                 int a6, int a7, int a8, int idx, const u16* cfg);  // 0x020A4AF0
EXTERN_C_DECL int  func_020A4FF0(void* list, u32 n);   // 0x020A4FF0
EXTERN_C_DECL void func_020A507C(void* list);         // 0x020A507C
EXTERN_C_DECL int  func_020A5184(void* list, ListItem* item, const u16* str);  // 0x020A5184
EXTERN_C_DECL void func_020A520C(void* list, ListItem* item, void** src, int n);  // 0x020A520C
EXTERN_C_DECL void func_0200C868(void* array, int count, int elemSize, void* dtor);  // 0x0200C868
EXTERN_C_DECL void Cls_0212497c_dt1(void* p);         // 0x020A2DD4

// ============================================================================================
// screen 7: the scene object's own item helpers
// ============================================================================================

// 0x020AD954: reset the scene's 16-bit animation accumulator.
void Scene7_ClearAnim(SceneWork* scene) {
    scene->anim = 0;
}

// 0x020AD964: emit the OAM record of list item `idx` and accumulate its height.
void Scene7_AddEntry(SceneWork* scene, int idx) {
    scene->anim += (u16)func_020AC8B4(scene->handle1, 0x40, &scene->entry[idx]);
}

// 0x020AD9A4: sprite-size lookup used to lay the list items out.
struct SpriteSize { u32 w; u32 h; };
struct SizeTable { SpriteSize size[12]; };
extern "C" const SizeTable data_020de998;   // 0x020DE998 {8,8},{16,16},..,{32,64}: [shape*4+size]

// The first word packs y, a six-bit selector, a two-bit shape, x, b, and a
// two-bit sub-shape. Shape and sub-shape select the sprite-size table entry.
struct PackedRef {
 u32 y : 8;
 u32 a : 6;
 u32 shape : 2;
 u32 x : 9;
 u32 b : 5;
 u32 sub : 2;
 u32 extra;
};

// 0x020AD9A4: measure the on-screen extent of `count` packed list items and let
// m2d_G2dFlushOam() emit the resulting quad.  Returns early when the extent falls off screen.
// rom: 0x020ad9a4 Scene7_Measure
asm void Scene7_Measure(SceneWork* scene, const PackedRef* ref, s32 count)
{
 stmfd sp!, {r4, r5, r6, r7, r8, lr}
 sub sp, sp, #0x60
 ldr r7, =data_020de998
 add r6, sp, #0
 mov r4, r0
 mov lr, r1
 mov ip, r2
 mov r5, #6
_L20ad9c4:
 ldmia r7!, {r0, r1, r2, r3}
 stmia r6!, {r0, r1, r2, r3}
 subs r5, r5, #1
 bne _L20ad9c4
 ldr r2, [lr]
 add r8, sp, #0
 mov r0, r2, lsl #0x10
 mov r0, r0, lsr #0x1e
 mov r0, r0, lsl #2
 add r0, r0, r2, lsr #30
 add r1, sp, #4
 ldr r7, [r8, r0, lsl #3]
 ldr r5, [r1, r0, lsl #3]
 mov r3, r2, lsl #7
 mov r6, r2, lsl #0x18
 mov r1, r3, lsr #0x17
 cmp ip, #1
 mov r2, r6, lsr #0x18
 add r5, r5, r6, lsr #24
 add r3, r7, r3, lsr #23
 mov r6, #1
 ble _L20ada70
 add r0, r8, r0, lsl #3
 ldr r0, [r0, #4]
_L20ada24:
 ldr r8, [lr, r6, lsl #3]
 mov r8, r8, lsl #7
 cmp r1, r8, lsr #23
 mov r8, r8, lsr #0x17
 movhi r1, r8
 add r8, r8, r7
 cmp r3, r8
 movhi r3, r8
 ldr r8, [lr, r6, lsl #3]
 add r6, r6, #1
 mov r8, r8, lsl #0x18
 cmp r2, r8, lsr #24
 mov r8, r8, lsr #0x18
 movhi r2, r8
 add r8, r8, r0
 cmp r5, r8
 movlo r5, r8
 cmp r6, ip
 blt _L20ada24
_L20ada70:
 cmp r3, #0
 addlt sp, sp, #0x60
 ldmltfd sp!, {r4, r5, r6, r7, r8, pc}
 cmp r1, #0x100
 cmplt r2, #0xc0
 addge sp, sp, #0x60
 ldmgefd sp!, {r4, r5, r6, r7, r8, pc}
 cmp r5, #0
 cmpge ip, #0
 addle sp, sp, #0x60
 ldmlefd sp!, {r4, r5, r6, r7, r8, pc}
 add r0, r4, #0x2000
 mov r2, ip, lsl #0x10
 ldr r0, [r0, #0x540]
 mov r1, lr
 mov r2, r2, lsr #0x10
 bl NNS_G2dEntryOamManagerOam
 add sp, sp, #0x60
 ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

// 0x020ADAC0: SubMode29_v2_s07 (enter) - forward to the scene object's enter method.
void Screen7_Enter(void) {
    func_020AD070(&g_scene);
}

// 0x020ADAD4: SubMode18_v1_s07 (exit).
void Screen7_Exit(void) {
    func_020AD710(&g_scene);
}

// 0x020ADAE8: SubMode07_v0_s07 (update).
void Screen7_Update(void) {
    func_020AD87C(&g_scene);
}

// 0x020ADAFC / 0x020ADB00: the two unused callbacks of the screen-7 operation block.
void Screen7_NoopA(void) {}
void Screen7_NoopB(void) {}

// ============================================================================================
// screen 8: "pick a save slot" list
// ============================================================================================

// 0x020ADB04: SubMode30_v2_s08 (enter).
void Screen8_Enter(void) {
    Subtask_InitBgSub(1);
    Subtask_LoadGfxSetA(43, 42, -1, -1);
    Obj_Init0(0);
    Gfx2_0(4);
    u8* ctx = (u8*)GetGlobalContext();
    *(s32*)(ctx + 16) = 0;
    *(s32*)(ctx + 20) = 0;
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | 0x1000;
    Dl_Op4(0x2000);
}

// 0x020ADB68: SubMode19_v1_s08 (exit).
void Screen8_Exit(void) {
    for (u32 i = 0; i < 4; i++) Obj_Free(i);
    Obj_FreeGfx(g_sub + 0x1c);
    if (TAIL->unkD0 == 1 && TAIL->unkD1 == 2) return;
    Dl_Op3(0x1000);
}

// 0x020ADBB8: SubMode08_v0_s08 (update) - lay the slot list out vertically, skipping the
// selected row, and hand every entry to the OAM emitter.  The layout mode at
// g_stageInfo[0x8E] picks the sub-tile offsets.
void Screen8_Update(void) {
    u8* ctx = (u8*)GetGlobalContext();
    if (Game_IsBusy(GetGlobalContext()) == 0) return;
    if (func_0209ECD4(ctx + 0x1f8) == 0) return;
    s32 n = g_stageInfo[0];
    s32 sel = *(u8*)(g_gameCfg + 0x12) & 3;
    int drawn = 0;
    for (s32 i = 0; i < n; i++) {
        if (i == sel) continue;
        u32 flags = g_stageSlots[i].kind;
        s32 y = 128 - (n - 2) * 25 + drawn * 50;
        s32 mode = *(u8*)(g_stageInfo + 0x8e);
        s32 col = 0;
        s32 off = flags + 7;
        if (mode == 1 || mode == 4) { col = 8; off = flags + 3; }
        else if (mode == 2) { col = 16; off = flags + 11; }
        u32 sz = func_0209CE48(y - 16, 104, col, off, 0x80000000, (u8*)WORK + 0x3e0);
        m2d_G2dFlushOam((u8*)g_sub, (u8*)WORK + 0x3e0, (u16)sz);
        *(u32*)((u8*)WORK + 0x460) += sz;
        drawn++;
    }
}

// ============================================================================================
// screen 9: "save-slot detail" - rotates the slot list in and out
// ============================================================================================

void Screen9_Frame(void);  // registered by Screen9_Enter

// Interface of the objects queued through ctx+0x64; only the third virtual slot is used here.
struct QueuedObj {
    virtual int vf00();
    virtual int vf01();
    virtual int vf02();
    virtual int vf03();   // +0xC
};

// 0x020ADCFC: SubMode31_v2_s09 (enter).
// rom: 0x020adcfc Screen9_Enter
asm void Screen9_Enter(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x1c
    sub sp, sp, #0x800
    mov sb, #0
    mov r0, sb
    bl func_02012f54
    mov r0, #4
    bl GX_SetBankForSubBG
    mov r4, #0x80
    mov r0, r4
    bl GX_SetBankForSubBGExtPltt
    ldr r0, =0x400100a
    add r1, r4, #0x38c
    ldrh r2, [r0]
    sub r3, r0, #2
    and r2, r2, #0x43
    orr r2, r2, #4
    strh r2, [r0]
    ldrh r2, [r3]
    and r2, r2, #0x43
    orr r1, r2, r1
    strh r1, [r3]
    ldrh r1, [r3]
    bic r1, r1, #3
    strh r1, [r3]
    ldrh r1, [r0]
    bic r1, r1, #3
    orr r1, r1, #1
    strh r1, [r0]
    ldrh r1, [r0, #2]
    bic r1, r1, #3
    orr r1, r1, #2
    strh r1, [r0, #2]
    ldrh r1, [r0, #4]
    bic r1, r1, #3
    orr r1, r1, #3
    strh r1, [r0, #4]
    bl func_0209dc24
    bl func_0209dc6c
    bl func_0209dcb4
    bl func_0209dcfc
    ldr r0, =REGW(0x217d23c, 0x217d21c, 0x217d2fc)
    mov r4, #0x800
    str sb, [r0, #0xfc]
    mov r1, #0x1f
    str sb, [r0, #0x100]
    str r1, [r0, #0x104]
    str r1, [r0, #0x108]
    add r5, sp, #0x1c
    mov r1, sb
    mov r0, r5
    mov r2, r4
    bl func_02015c28
    mov r0, r5
    mov r1, r4
    bl DC_FlushRange
    mov r0, r5
    mov r1, sb
    mov r2, r4
    bl GXS_LoadBG0Scr
    mov r0, r5
    mov r2, r4
    mov r1, sb
    bl GXS_LoadBG1Scr
    ldr r0, =data_020dfb80
    ldr r0, [r0]
    bl func_02015854
    mov r0, sb
    bl func_0209dd44
    ldr r0, =REGW(0x2180e24, 0x2180e04, 0x2180ee4)
    mov r1, #0x400
    bl func_020a4ff0
    ldr r0, =REGW(0x2180e24, 0x2180e04, 0x2180ee4)
    ldr r5, =data_021250c8
    str sb, [r0, #0x98]
    ldr r4, =REGW(0x2180fe0, 0x2180fc0, 0x21810a0)
    str sb, [r0, #0x9c]
    mov r8, sb
    mov r7, #0x20
    mov r6, #2
    mov r11, #1
_L20ade40:
    mov r0, #0x68
    mul r10, sb, r0
    mov r0, sb, lsl #6
    stmia sp, {r0, r8}
    mov r0, sb, lsl #1
    str r0, [sp, #8]
    str r7, [sp, #0xc]
    str r6, [sp, #0x10]
    str sb, [sp, #0x14]
    mov r1, r8
    mov r2, r8
    mov r3, r11
    add r0, r4, r10
    str r5, [sp, #0x18]
    bl ListItem_Configure
    ldr r0, =REGW(0x2180e24, 0x2180e04, 0x2180ee4)
    ldr r2, =data_021250c8+8
    add r1, r4, r10
    bl List_SetRowText
    add sb, sb, #1
    cmp sb, #0x10
    blt _L20ade40
    bl GetGlobalContext
    mov r6, r0
    mov r5, #0x8000
    ldr r1, [r6, #0x5c]
    ldr r4, =REGW(0x2180da8, 0x2180d88, 0x2180e68)
    mov r0, r5
    str r1, [r4, #4]
    ldr r1, [r6, #0x58]
    str r1, [r4, #8]
    bl _Z10Main_Allocj
    mov r1, r0
    mov r2, r5
    add r0, r6, #0x44
    bl func_0208e670
    bl GetGlobalContext
    bl _ZN11GameContext11getLanguageEv
    mov r2, r0
    add r0, r6, #0x44
    ldr r1, =0xbb9
    mov r3, r8
    bl _ZN10KmsgInterp3runEjiP6MsgCtx
    str r8, [r4, #0x10]
    mov r0, #0x2b
    mov r1, #0x2a
    sub r2, r1, #0x2b
    mov r3, r2
    bl _Z19Subtask_LoadGfxSetAiiii
    mov r0, #4
    bl func_020a3778
    bl GetGlobalContext
    str r8, [r0, #0x10]
    str r8, [r0, #0x14]
    ldr r3, =0x4001000
    ldr r1, =REGW(0x217d23c, 0x217d21c, 0x217d2fc)
    ldr r2, [r3]
    ldr r0, =Screen9_Frame
    bic r2, r2, #0x1f00
    orr r2, r2, #0x1200
    str r2, [r3]
    str r11, [r4, #0xc]
    str r11, [r4, #0x14]
    strb r8, [r4, #1]
    strb r8, [r4]
    str r8, [r1, #0xf8]
    bl func_02082c54
    add sp, sp, #0x1c
    add sp, sp, #0x800
    ldmia sp!, {r4, r5, r6, r7, r8, sb, r10, r11, pc}
}

// 0x020ADF84: tear the screen-9 list down again (also called from Screen9_Exit).
void Screen9_Cleanup(void) {
    if (g_screen9.bufB == 0) return;
    func_02082C54(0);
    func_020A507C(g_list);
    void* p = *(void**)((u8*)GetGlobalContext() + 0x58);
    func_0208E670((u8*)GetGlobalContext() + 0x44, g_screen9.bufB, g_screen9.bufA);
    g_screen9.bufB = 0;
    g_screen9.bufA = 0;
    Main_Free(p);
}

// 0x020ADFE4: SubMode20_v1_s09 (exit).
void Screen9_Exit(void) {
    Screen9_Cleanup();
}

// 0x020ADFF0: per-frame callback registered by Screen9_Enter: mirror the sub BG palette, feed
// the pending input list into the selected row and keep the BG scroll in sync.
// rom: 0x020adff0 Screen9_Frame
void Screen9_Frame(void)
{
        QueuedObj* buf[32];
    int i;
    for (i = 0; i < 16; i++)
        MIi_CpuCopyFast(&g_paletteBuf[i * 8], (void*)(0x05000000 + ((i << 5) + 0x410)), 16);
    if (g_screen9.active == 0) return;
    i = 0;
    TAIL->unkE0 = 0;
    u32 s = g_screen9.scroll >> 8;
    TAIL->unkE4 = s + 0x20;
    if (g_screen9.flag == 0) return;
    u8* ctx;
    int row = (s >> 4) & 0xf;
    ctx = (u8*)GetGlobalContext();
    if (g_screen9.cursor < *(u32*)((u8*)ctx + 0x68)) {
        for (; i < 32; i++) {
            buf[i] = (*(QueuedObj***)((u8*)ctx + 0x64))[g_screen9.cursor];
            g_screen9.cursor++;
            if (buf[i]->vf03() != 0) break;
            
        }
        List_FillFromItems(g_list, &g_listItems[row], buf, i);
    } else {
        List_SetRowText(g_list, &g_listItems[row], data_021250c8.blankSel);
        g_screen9.active = 0;
    }
    g_screen9.flag = 0;
}

// 0x020AE130: SubMode09_v0_s09 (update) - advance the rotation, drive the BG scroll and
// refresh the 16x8 palette ring from the stage table.
// rom: 0x020ae130 Screen9_Update
void Screen9_Update(void)
{
    u32 sc; int k; u16 c; int j;
    Screen9State* s = &g_screen9;
    s8 spin = s->spin;
    if (spin != 0) {
        s->angle += spin;
        int a = s->angle;
        if (a >= 0x40 || a == 0 || a <= -0x40) s->spin = 0;
        TAIL->bgRot = a >> 2;
    }
    if (s->active == 0) return;
    int n = 1;
    if (Game_IsBusy(GetGlobalContext()) == 0 && (data_0212c584 & 8)) n = 8;
    u32 t; int i = 0;
    if (n > 0) {
        t = s->scroll;
        do {
            t += 0x80;
            if ((t & 0xfff) == 0) s->flag = 1;
            i++;
        } while (i < n);
        s->scroll = t;
    }
    sc = s->scroll;
    for (k = 0; k < 16; k++) {
        c = (u16)(FX_SinCosTable_[((int)((u32)(((sc >> 8) - (k << 4)) << 24) >> 17) >> 4) * 2] >> 7);
        if (c > 31) c = 31;
        u32 col = c | (u16)(c << 5) | (u16)(c << 10);
        for (j = 0; j < 8; j++) g_paletteBuf[k * 8 + j] = col;
    }
}

// 0x020AE280: spin the list backwards (-1/frame).
void Screen9_SpinBack(void) {
    g_screen9.spin = -1;
}

// 0x020AE294: stop the spin and reset the scroll.
void Screen9_SpinStop(void) {
    g_screen9.spin = 0;
    TAIL->bgRot = -16;
}

// 0x020AE2B8: spin the list forwards (+1/frame) and dim the sub screen.
void Screen9_SpinFwd(void) {
    g_screen9.spin = 1;
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~0x1f00) | 0x1000;
}

// 0x020AE2E4: is the screen-9 list still busy?
u32 Screen9_IsActive(void) {
    return g_screen9.active;
}

// 0x020AE2F4: destroy the 16 item records built by Screen9_Enter.
void Screen9_DestroyItems(void) {
    func_0200C868(g_listItems, 16, 104, (void*)&Cls_0212497c_dt1);
}
