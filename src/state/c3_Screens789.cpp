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
#include "s5_Values.h"
#include "../region.h"
#include "screen9.h"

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

extern "C" u32 data_020dfb80;   // 0x020DFB80 DMA channel

extern "C" void func_0209dd44(...);

extern "C" int func_020a4ff0(void* list, u32 size);

// .data 0x021250C8..0x021250D8, read only by the screen-9 code.  One object: mwcc pools
// separately defined globals sorted by size, which would put the 8-byte table after the strings.
struct Screen9Data {
    u8   itemTab[8];   // 0x021250C8 colour table, ListItem_Configure's 11th argument
    char blankRow[4];  // 0x021250D0 " ", List_SetRowText in Screen9_Enter
    char blankSel[4];  // 0x021250D4 " ", List_SetRowText in Screen9_Frame
};
extern "C" Screen9Data data_021250c8 = { { 8, 9, 10, 11, 12, 13, 14, 15 }, " ", " " };

struct ListItem;
struct ListColour;
extern "C" int ListItem_Configure(ListItem*, void*, int, u32, u32, u32, u32, u32, u32, u32, const ListColour*);


extern "C" void* _Z10Main_Allocj(u32 size);

extern "C" void func_0208e670(void* interp, void* buffer, u32 size);

extern "C" int _ZN11GameContext11getLanguageEv(void* context);

extern "C" bool _ZN10KmsgInterp3runEjiP6MsgCtx(void* interp, u32 id, int language, void* context);

extern "C" void _Z19Subtask_LoadGfxSetAiiii(...);
extern "C" void MIi_CpuCopyFast(...);

extern "C" void func_020a3778(...);
extern "C" int List_FillFromItems(u8*, const void*, Value**, int);

void Screen9_Frame(void);   // 0x020ADFF0, the per-frame callback Screen9_Enter registers

extern "C" void NNS_G2dEntryOamManagerOam(...);
extern "C" void func_02082c54(...);
extern "C" int List_SetRowText(u8* list, const void* item, const u16* text);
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
    s8  angle;      // +0x00 brightness accumulator; angle >> 2 drives sub master brightness
    s8  spin;       // +0x01 per-frame brightness step (-1/0/+1)
    u8  pad0[2];
    u32 bufA;       // +0x04 saved buffer capacity from ctx+0x5C
    void* bufB;     // +0x08 saved buffer pointer from ctx+0x58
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
extern "C" u32 g_scr9GfxId;           // 0x020DFB80 DMA channel

// Screen-state tail at g_sub+0x3000 (0x0217D23C): the fields this cluster drives.
struct SubTailState {
    u8  pad0[0xd0];
    u8  unkD0;      // +0xD0
    s8  unkD1;      // +0xD1
    u8  pad1[0xe];
    u32 unkE0;      // +0xE0  sub BG1 horizontal scroll
    u32 unkE4;      // +0xE4  sub BG1 vertical scroll
    u8  pad2[0x10];
    s32 bgRot;      // +0xF8  sub master brightness, driven from g_screen9.angle
    u32 unkFC;      // +0xFC  first blend plane mask
    u32 unk100;     // +0x100 second blend plane mask
    u32 unk104;     // +0x104 first blend coefficient
    u32 unk108;     // +0x108 second blend coefficient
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
EXTERN_C_DECL void func_0208E670(void* a, void* b, u32 c);       // 0x0208E670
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
void Scene7_Measure(SceneWork* scene, const PackedRef* ref, s32 count)
{
    SizeTable tbl = data_020de998;
    u32 sel = ref->shape * 4 + ref->sub;
    s32 left = ref->x;
    s32 top = ref->y;
    const SpriteSize* size = tbl.size;
    s32 right = left + size[sel].w;
    s32 bottom = top + size[sel].h;

    for (s32 i = 1; i < count; i++) {
        if (left > ref[i].x) left = ref[i].x;
        if (right > ref[i].x + size[sel].w) right = ref[i].x + size[sel].w;
        if (top > ref[i].y) top = ref[i].y;
        if (bottom < ref[i].y + ((const SpriteSize*)(sel * 8 + (u32)size))->h) bottom = ref[i].y + ((const SpriteSize*)(sel * 8 + (u32)size))->h;
    }
    if (right < 0) return;
    if (left >= 0x100 || top >= 0xC0) return;
    if (bottom < 0 || count <= 0) return;
    m2d_G2dFlushOam((u8*)scene->handle0, (void*)ref, (u16)count);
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
// screen 9: "save-slot detail" - scrolls the slot list and fades the sub screen
// ============================================================================================

void Screen9_Frame(void);  // registered by Screen9_Enter

// Values queued through ctx+0x64.

// 0x020ADCFC: SubMode31_v2_s09 (enter).
// rom: 0x020adcfc Screen9_Enter
// Preserve the shared row offset across both calls.
#pragma opt_common_subs off
// Set up the scrolling text screen (it looks like the staff roll): 16 blank text rows on sub BG1, the
// message whose pieces Screen9_Frame puts in them, and the background graphics.
void Screen9_Enter(void)
{
    u16 emptyMap[0x400];
    s32 row;

    // Sub engine: BG0 with tiles at 0xC000 and its map at 0x2000, BG1 with tiles at 0x4000 and its map
    // at 0, each BG with its number as priority.
    GXS_SetGraphicsMode(0);
    GX_SetBankForSubBG(VRAM_BANK_C);
    GX_SetBankForSubBGExtPltt(VRAM_BANK_H);
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & BGCNT_KEEP_MASK) | (1 << BGCNT_TILES_SHIFT);
    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & BGCNT_KEEP_MASK) | ((4 << BGCNT_MAP_SHIFT) | (3 << BGCNT_TILES_SHIFT));
    REG_BG0CNT_SUB = REG_BG0CNT_SUB & ~BGCNT_PRIORITY_MASK;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & ~BGCNT_PRIORITY_MASK) | 1;
    REG_BG2CNT_SUB = (REG_BG2CNT_SUB & ~BGCNT_PRIORITY_MASK) | 2;
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & ~BGCNT_PRIORITY_MASK) | 3;
    SubBg0_ResetScroll();
    SubBg1_ResetScroll();
    SubBg2_ResetScroll();
    SubBg3_ResetScroll();
    TAIL->unkFC = 0;     // no blending
    TAIL->unk100 = 0;
    TAIL->unk104 = 0x1f;
    TAIL->unk108 = 0x1f;
    Mem_Fill(emptyMap, 0, sizeof(emptyMap));
    DC_FlushRange(emptyMap, sizeof(emptyMap));
    GXS_LoadBG0Scr(emptyMap, 0, sizeof(emptyMap));
    GXS_LoadBG1Scr(emptyMap, 0, sizeof(emptyMap));
    MI_WaitDma(g_gxDmaNo);
    SubBg_ClearMap(0);

    ListWidget_Open(g_list, SCREEN9_LIST_BUFFER_SIZE);
    *(u32*)(g_list + 0x98) = 0;  // letter spacing
    *(u32*)(g_list + 0x9c) = 0;  // line spacing

    // One row every two tiles down BG1, each with a palette of its own so that it can fade by itself.
    for (row = 0; row < SCREEN9_ROWS; row++) {
        u32 rowOffset = row * sizeof(ListItem);
        ListItem_Configure((ListItem*)((u8*)g_listItems + rowOffset), 0, 0, 1, row << 6, 0, row << 1,
                           SCREEN9_ROW_TILES_X, SCREEN9_ROW_TILES_Y, row, (const ListColour*)g_screen9Data.itemTab);
        List_SetRowText(g_list, (ListItem*)((u8*)g_listItems + rowOffset), (const u16*)g_screen9Data.blankRow);
    }

    // The message is long: give the interpreter a bigger pool until Screen9_Cleanup.
    Screen9ContextView* context = (Screen9ContextView*)GetGlobalContext();
    g_screen9.bufA = context->messagePoolSize;
    g_screen9.bufB = context->messagePool;
    KmsgInterp_SetPool(context->message, _Z10Main_Allocj(SCREEN9_MESSAGE_POOL_SIZE), SCREEN9_MESSAGE_POOL_SIZE);
    _ZN10KmsgInterp3runEjiP6MsgCtx(context->message, SCREEN9_MESSAGE_ID, _ZN11GameContext11getLanguageEv(GetGlobalContext()), 0);
    g_screen9.cursor = 0;

    _Z19Subtask_LoadGfxSetAiiii(0x2b, 0x2a, -1, -1);
    ScreenObj_SetId(4);
    Screen9ContextView* origin = (Screen9ContextView*)GetGlobalContext();
    origin->x = 0;
    origin->y = 0;
    REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~SUB_LAYERS_MASK) | SUB_LAYERS_BG1_OBJ;

    g_screen9.flag = 1;  // fill the first row
    g_screen9.active = 1;
    g_screen9.spin = 0;
    g_screen9.angle = 0;
    TAIL->bgRot = 0;     // normal brightness
    Session_SetFrameCallback(Screen9_Frame);
}
#pragma opt_common_subs reset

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
        Value* buf[32];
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
            buf[i] = (*(Value***)((u8*)ctx + 0x64))[g_screen9.cursor];
            g_screen9.cursor++;
            if (buf[i]->vf03() != 0) break;
            
        }
        List_FillFromItems(g_list, &g_listItems[row], buf, i);
    } else {
        List_SetRowText(g_list, &g_listItems[row], (const u16*)data_021250c8.blankSel);
        g_screen9.active = 0;
    }
    g_screen9.flag = 0;
}

// 0x020AE130: SubMode09_v0_s09 (update) - advance the brightness transition and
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

// 0x020AE280: step brightness down (-1/frame).
void Screen9_SpinBack(void) {
    g_screen9.spin = -1;
}

// 0x020AE294: stop the brightness transition and set brightness to -16.
void Screen9_SpinStop(void) {
    g_screen9.spin = 0;
    TAIL->bgRot = -16;
}

// 0x020AE2B8: step brightness up (+1/frame) and leave only sub OBJ enabled.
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
