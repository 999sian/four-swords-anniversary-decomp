// Screen 3 of the sub-mode state machine (cluster 0x020C71F0..0x020C7DA0).
// v0 = per-frame update, v1 = exit (called by func_020827a8), v2 = enter.
//
// Screen 3 is the "pick a Link" screen: it keeps its own work area (reached through the
// pointer at 0x02186FDC, pointed at a static pool at 0x02186FE0 on entry) holding four
// 0x58-byte sprite objects, and it reads/writes the shared sub-screen state at
// g_sub/g_dl/g_subTail (see state.h).
// rom: 0x020c70ac Screen3_SetVariant2
// rom: 0x020c70c8 Screen3_SetupBg
// rom: 0x020c754c Screen3_Exit
// rom: 0x020c7c10 Screen3_LoadAssets
// rom: 0x020c7c3c Screen3_IsLoaded
#define EXTERN_C_DECL extern "C"

#include "state.h"
#include "../region.h"
#include "manual_asset.h"

extern "C" void func_02015c28(...);

extern "C" void func_0209a974(...);

extern "C" void _Z15Screen3_SetupBgi(...);

extern "C" void _Z19Subtask_LoadGfxSetCiii(...);
struct S3Pos;
extern "C" S3Pos data_020df1d0;

extern "C" void func_0209ba50(...);
extern "C" S3Pos data_020df1d8;

extern "C" void _Z19Subtask_LoadGfxSetAiiii(...);
extern "C" S3Pos data_020df1c8;

extern "C" void _Z19Subtask_LoadVarGfxAii(...);
extern "C" s32 func_02012f98(vu16*);

extern "C" void func_0209b90c(...);
struct OamAttr; struct CellObj;
extern "C" int func_020ac8b4(OamAttr*, int, CellObj*);

extern "C" void _Z10Main_Allocj(...);
struct VramLayer;
extern "C" void func_020acc2c(VramLayer*);

extern "C" void func_02015b10(...);
extern "C" void _Z18Screen3_LoadAssetsv(...);

extern "C" void Vram_LoadScr(...);
extern "C" void func_02082ee0(int);

extern "C" void func_020acbf4(...);
extern "C" void a5_sound(int);

extern "C" void func_020a3778(...);
extern "C" S3Pos data_020df1e0;
extern "C" void MI_CpuFill8(...);

extern "C" void data_020df1c4(...);
extern "C" void func_0209b9cc(int);
extern "C" void NNS_FndInitAllocatorForExpHeap(SDKAllocator*, void*, unsigned int);

extern "C" void func_020ac7dc(...);
struct Rect { s32 x, y; };
extern "C" Rect func_020acb7c(s32*, s32*, int);
extern "C" void func_02012e68(void);

extern "C" void _Z17Subtask_AllocSlotPi(...);
// .data 0x021271A8: Screen3_Update's frame threshold for the +0x66 counter (1800 = 30 s).
extern "C" u32 data_021271a8 = 1800;
extern "C" void GXx_SetMasterBrightness_(...);

extern "C" u32 NNSi_G2dGetAnimSequenceByIdx(...);
extern "C" s32 Anim_AllFinished(void);
extern "C" void func_020c80b0(...);

extern "C" void NNS_G2dInitCellAnimation(...);
extern "C" void Pad_SetBlend(u8, u8);
extern "C" void func_020c8100(...);
extern "C" int func_02187478(void);
extern "C" int func_02187538(void);
extern "C" int func_02187558(void*);
extern "C" int func_021875f4(int i);
extern "C" unsigned int func_02187634(int i, void* buffer);

struct R7CCellAnim;
extern "C" void NNS_G2dSetCellAnimationCurrentFrame(R7CCellAnim*, u32);
extern "C" void Anim_FreeFinished(void);
extern "C" void _Z18Sound_ResetVolumesv(...);

// --- library / hw helpers (names from the SDK side of the ROM) ------------------------------
EXTERN_C_DECL void* Mem_Set(void* dst, int val, u32 n);        // 0x02015C28
EXTERN_C_DECL void  Mem_Set2(void* dst, int val, u32 n);       // 0x02015B94
EXTERN_C_DECL void  Mem_Fill32(u32 val, void* dst, u32 n);     // 0x02015B10
EXTERN_C_DECL void  DC_FlushRange(void* p, u32 n);             // 0x020184B8
EXTERN_C_DECL void* Main_Alloc(u32 n);                         // 0x0208E148
EXTERN_C_DECL void  Main_Free(void* p);                        // 0x0208E188
EXTERN_C_DECL void  Bg3_SetScrollY(vu16* reg, int v);          // 0x02012F70
EXTERN_C_DECL void  GX_SetBgModeSub(int mode);                 // 0x02012F54  DISPCNT_SUB bits0-2
EXTERN_C_DECL void  GX_VramEnableC(int banks);                 // 0x02015084
EXTERN_C_DECL void  GX_VramEnableB(int banks);                 // 0x02015190
EXTERN_C_DECL void  Bg_ResetScroll(void);                      // 0x0209DC24  zero BG0OFS.. of sub BG
EXTERN_C_DECL void  Bg_ResetScroll2(void);                     // 0x0209DC6C
EXTERN_C_DECL void  Bg_ResetScroll3(void);                     // 0x0209DCB4
EXTERN_C_DECL void  Sound_Play(int id);                        // 0x02076FE0
EXTERN_C_DECL void  Main_SetMode(int mode);                    // 0x02082EE0
EXTERN_C_DECL void  GX_SaveDisplayState(void);                 // 0x02012E68
EXTERN_C_DECL void  GX_RestoreDisplayState(void);              // 0x0208D968

// --- display-list ops / screen-object helpers used by this screen ---------------------------
EXTERN_C_DECL void Dl_Op7(u32 a);                              // 0x0209BA50  op7, word3 = -a
EXTERN_C_DECL void Obj7_Init(int flag);                        // 0x0209A974  flag 0 = reset the object table
EXTERN_C_DECL u32* Subtask_AllocSlot(int* desc);               // 0x0209BE84  _Z17Subtask_AllocSlotPi
EXTERN_C_DECL void Bg_UploadVram(int bank, void* src, u32 off, u32 n);  // 0x0209DA7C

// --- sub-task slot objects (0x58 bytes, work->slots) ---------------------------------------
struct Obj58 {
    u8   idx;           // +0x00  index handed to Obj58_Init
    u8   b1;            // +0x01
    u8   b2;            // +0x02
    u8   active;        // +0x03
    u8   b4;            // +0x04
    u8   b5;            // +0x05
    u8   pad6[0xa];
    void* vtbl;         // +0x10
    u8   pad14[0x14];
    u32  f28;           // +0x28
    u8   pad2c[4];
    u32  x30;           // +0x30  projected x (12.12)
    u32  y34;           // +0x34  projected y
    u8   pad38[0x10];
    u16  res48;         // +0x48  resource index in the NANR table
    u8   pad4a[2];
    int  desc4c;        // +0x4C  sprite-slot descriptor for Subtask_AllocSlot
    u32  f50;           // +0x50
    void* p54;          // +0x54  Subtask slot (SubSlot*)
};
typedef struct Screen3Slot : Obj58 { } Screen3Slot;

struct SubSlot {        // object allocated by Subtask_AllocSlot
    u8  pad0[0x14];
    u32 f14;            // +0x14
};
EXTERN_C_DECL void  Obj58_Init(Obj58* o, u8 idx);              // 0x020ACBF4
EXTERN_C_DECL void  Obj58_Update(Obj58* o);                    // 0x020ACC2C
EXTERN_C_DECL void* Table16_Get(void* tbl, u32 idx);           // 0x020C2E00
EXTERN_C_DECL void  Slot_Init(void* slot, void* rec, void* ctx); // 0x020C4010
EXTERN_C_DECL void  Slot_Update(void* slot, u32 prio);         // 0x020C4084 (prio unused)
EXTERN_C_DECL void  Canvas_DrawSlot(void* canvas, u32 prio, Obj58* o);  // 0x020AC8B4
EXTERN_C_DECL void  Canvas_Init(void* canvas, int w, int h);   // 0x020AC7DC
EXTERN_C_DECL void  Canvas_Project(u32* out, u32* a, u32* b, u32 angle); // 0x020ACB7C

// --- screen-3 work area --------------------------------------------------------------------
// 0x02186FE0, reached through the pointer variable at 0x02186FDC.  0x6C-byte header followed
// by four 0x58-byte sprite objects allocated on entry.
typedef struct Screen3Work {
    u8            pad0[0x18];
    void*         buf18;    // +0x18  scratch buffer parsed into res1C
    void*         res1C;    // +0x1C  parsed NANR (animation)
    void*         buf20;    // +0x20  scratch buffer parsed into res24
    void*         res24;    // +0x24  parsed NCER (cells)
    u8            pad28[0x38];
    Screen3Slot*  slots;    // +0x60  four sprite objects
    s8            count;    // +0x64  number of sprite objects (4)
    s8            state;    // +0x65  0 = idle, 1 = fading to the next screen, 2 = chosen
    u16           frame;    // +0x66  frame counter, reset every g_s3FrameLimit frames
    void*         buf68;    // +0x68  scratch buffer uploaded to VRAM
} Screen3Work;

EXTERN_C_DECL u8           g_s3Variant;    // 0x0217D30C  "variant 2 chosen" byte
EXTERN_C_DECL s8           g_s3VariantReq; // 0x0217D30D  requested asset variant
EXTERN_C_DECL Screen3Work* g_s3Work;       // 0x02186FDC
EXTERN_C_DECL u8           g_s3Pool[];     // 0x02186FE0

// --- shared state views (offsets into the g_sub blob, see state.h) --------------------------
struct WorkAll;
struct SubTail {                // g_subTail @0x0217D23C (g_sub + 0x3000)
    u8  pad0[0xd0];
    u8  variant;                // +0xD0  1 = "variant 2 chosen"
    s8  variantReq;             // +0xD1  1 = its own asset set, 2 = the shared one
    u8  pad2[0x1e];
    u32 f0;                     // +0xF0
    u32 f4;                     // +0xF4
    u32 fadeTimer;              // +0xF8  stepped by Dl_Op4/-0x10 and Dl_Op7/+0x10
    u32 fade0;                  // +0xFC
    u32 fade1;                  // +0x100
    u32 fade2;                  // +0x104
    u32 fade3;                  // +0x108
    // g_dl + 0x110c is an alternate view of this member.
    struct WorkSlot { WorkAll* ptr; };
    WorkSlot work;              // +0x10C
};
#define S3TAIL ((SubTail*)g_subTail)
#define S3SHARED ((volatile SubTail*)g_subTail)

struct WorkAll {                // partial view of the 0x948-byte allocation at WORK
    u8  pad0[0x51c];
    s32 phase;                  // +0x51C
    u32 f520;                   // +0x520
    u32 f524;                   // +0x524
    u32 pad528;
    u32 timer;                  // +0x52C
    u32 blink;                  // +0x530
};
#define WORKA ((WorkAll*)WORK)

// 0x020DF1C4: per-Link data table - 4 resource ids followed by 4 coordinate pairs.
typedef struct S3Pos { s32 x, y; } S3Pos;
EXTERN_C_DECL u8 g_resIds[];   // 0x020DF1C4  four NANR resource ids
EXTERN_C_DECL S3Pos g_posA;    // 0x020DF1C8
EXTERN_C_DECL S3Pos g_posC;    // 0x020DF1D0
EXTERN_C_DECL S3Pos g_posB;    // 0x020DF1D8
EXTERN_C_DECL S3Pos g_posD;    // 0x020DF1E0

#define REG_BG0CNT_SUB (*(vu16*)0x04001008)
#define REG_BG1CNT_SUB (*(vu16*)0x0400100A)
#define REG_BG2CNT_SUB (*(vu16*)0x0400100C)
#define REG_BG3CNT_SUB (*(vu16*)0x0400100E)
#define REG_BG3Y_SUB   ((vu16*)0x0400106C)

// 0x0217D188 (g_sub + 0x2F4C): fade/window accumulator, 0x40 on entry, cleared by the update.
EXTERN_C_DECL u32 g_s3Fade;        // 0x0217D188
struct Screen3Selection { s32 value; };
EXTERN_C_DECL Screen3Selection g_s3Select;  // g_dl + 0xF64
EXTERN_C_DECL s32 g_cameraX;       // 0x0217D0EC
EXTERN_C_DECL s32 g_cameraY;       // 0x0217D0F0
EXTERN_C_DECL u32 g_s3Active;      // 0x0217D0FC  1 = the Links are on the canvas
// Read-only view of the 1800-frame data word at data_021271a8.
EXTERN_C_DECL const u32 g_s3FrameLimit;
EXTERN_C_DECL u32 g_fadeLevel;     // 0x0212C524
EXTERN_C_DECL u8  g_0212C4DC;      // 0x0212C4DC  main-mode 0 phase counter
EXTERN_C_DECL u8 g_020C80B0[];       // 0x020C80B0  ARM7-side listener entry 1
EXTERN_C_DECL u8 g_020C8100[];       // 0x020C8100  ARM7-side listener entry 2

typedef struct S3ModeBlk {
    u8  flag;           // +0x00  set once the pick has been accepted
    u8  pad1[11];
    u32 f12;            // +0x0C  -1 while the screen is finishing
} S3ModeBlk;
EXTERN_C_DECL S3ModeBlk g_0212C5AC;  // 0x0212C5AC

// --- resources loaded by Screen3_LoadResources ----------------------------------------------
EXTERN_C_DECL void  ManpagesNarc_Load(void);   // 0x020C7DA0
EXTERN_C_DECL void  func_020c7e28(void);       // 0x020C7E28
EXTERN_C_DECL void  func_020c7e3c(void);       // 0x020C7E3C
EXTERN_C_DECL void  func_020c7e58(void);       // 0x020C7E58
EXTERN_C_DECL void  func_020c8104(void);       // 0x020C8104
EXTERN_C_DECL void  func_020c8314(void);       // 0x020C8314
EXTERN_C_DECL void* func_020c806c(int size);    // 0x020C806C
EXTERN_C_DECL void  func_02016de0(int a, void* h);      // 0x02016DE0
EXTERN_C_DECL void  Blob_Init(void* o, u32 a, u32 b);   // 0x020C2C5C
EXTERN_C_DECL u32   func_0202050b34(void);              // 0x02050B34
EXTERN_C_DECL void  func_0202050b98(void);              // 0x02050B98
EXTERN_C_DECL void  func_020204625c(int a, int b);      // 0x0204625C

int Screen3_LoadAssets(void);
int Screen3_LoadResources(void);

// SubMode11_v2_s03 helper @0x020C70AC: mark the "variant 2" asset set as requested.
void Screen3_SetVariant2(void) {
    S3TAIL->variant = 1;
    S3TAIL->variantReq = 2;
}

// SubMode11_v2_s03 helper @0x020C70C8: set up the four sub-engine BG layers for screen 3
// (BG3 gets the 0x1090 char/screen base used by the manual-page renderer) and pick the
// BG3 scroll/fade ramp for the current variant.
void Screen3_SetupBg(int variant) {
    WORK->timer = 0;
    WORK->blink = 0;
    Bg_ResetScroll();
    Bg_ResetScroll2();
    Bg_ResetScroll3();
    GX_SetBgModeSub(0);
    GX_VramEnableC(4);
    GX_VramEnableB(0x80);
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & 0x43) | 0x1090;
    REG_BG2CNT_SUB = (REG_BG2CNT_SUB & 0x43) | 0x5100;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & 0x43) | 0x5300;
    REG_BG0CNT_SUB = (REG_BG0CNT_SUB & 0x43) | 0x1500;
    REG_BG0CNT_SUB = REG_BG0CNT_SUB & ~3;
    REG_BG1CNT_SUB = (REG_BG1CNT_SUB & ~3) | 1;
    REG_BG2CNT_SUB = (REG_BG2CNT_SUB & ~3) | 2;
    REG_BG3CNT_SUB = (REG_BG3CNT_SUB & ~3) | 3;
    if (!variant) {
        S3TAIL->fade0 = 4;
        S3TAIL->fade1 = 62;
        S3TAIL->fade2 = 10;
        S3TAIL->fade3 = 6;
    } else {
        S3TAIL->fade0 = 0;
        S3TAIL->fade1 = 0;
        S3TAIL->fade2 = 31;
        S3TAIL->fade3 = 31;
    }
}

// SubMode25_v2 @0x020C71F0 (enter): allocate the four Link objects, load their graphics and
// hand them to the canvas renderer.
// rom: 0x020c71f0 Screen3_Enter
extern "C" u8 data_0217d30c;
extern "C" s8 data_0217d30e;
#pragma opt_dead_assignments off
// Enters screen 3, the menu with two options: loads its graphics if they aren't up yet, starts the
// fade in, resets the shared state and creates the four sprites (both options, cursor and prompt),
// with the first option highlighted.
void Screen3_Enter(void)
{
    u32 i = 0;
    u32 workSize = 0x6c;
    u8* variant;
    WorkAll* volatile* workAddr;
    void* ctx;
    vu32* fade;

    g_s3Work = (Screen3Work*)g_s3Pool;
    func_02015c28(g_s3Pool, i, workSize); // memset
    workAddr = (WorkAll* volatile*)&g_work;
    (*workAddr)->timer = i;
    func_0209a974(i); // resets the sprite table
    variant = &data_0217d30c;
    if (*variant == 1) {
        s8* request = &data_0217d30e - 1; // SubTail.variantReq
        if (*request == S3_REQ_SHARED_GFX) {
            _Z15Screen3_SetupBgi(i);
            _Z19Subtask_LoadGfxSetCiii(0xf, 0x10, 0x11);
            func_0209ba50(0x444); // fade in from white
        } else if (*request == S3_REQ_SOUND) {
            a5_sound(0x1b2);
        }
        if (*request != S3_REQ_NONE) {
            _Z19Subtask_LoadGfxSetAiiii(0x17, 0x1a, -1, -1);
            _Z19Subtask_LoadVarGfxAii(1, 0x2000);
            REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~SUB_LAYERS_MASK) | SUB_LAYERS_BG0_BG3_OBJ;
        }
    } else {
        func_0209b90c(0x444); // fade in from black
        GXx_SetMasterBrightness_((vu16*)0x0400106c, workSize - 0x7c); // -16: black
        REG_DISPCNT_SUB = (REG_DISPCNT_SUB & ~SUB_LAYERS_MASK) | SUB_LAYERS_BG0_BG3;
    }
    fade = (vu32*)REGW(0x0217D188, 0x0217D168, 0x0217D248); // g_s3Fade
    *fade = 0x40;
    i = 0;
    S3SHARED->f0 = i;
    S3SHARED->f4 = 0x40;
    (*(Screen3Work* volatile*)&g_s3Work)->count = S3_SLOT_COUNT;
    g_s3Work->slots = (Screen3Slot*)((void* (*)(u32))_Z10Main_Allocj)(g_s3Work->count * sizeof(Screen3Slot));
    g_s3Work->state = i;
    // Clear the BG's tile map.
    g_s3Work->buf68 = ((void* (*)(u32))_Z10Main_Allocj)(0x600);
    func_02015b10(i, g_s3Work->buf68, 0x600);
    DC_FlushRange(g_s3Work->buf68, 0x600);
    Vram_LoadScr(i, g_s3Work->buf68, i, 0x600);
    for (; i < (u32)g_s3Work->count; i++) {
        func_020acbf4(&g_s3Work->slots[i], (u8)i);
    }
    i = 0;
    *variant = i;
    (*workAddr)->phase = i;
    (*workAddr)->f520 = i;
    (*workAddr)->f524 = i;
    ((Screen3DlState*)&g_dl)->selection = i;
    ((Screen3DlState*)&g_dl)->confirmed = i;
    ((Screen3SubState*)g_sub)->leaveProgress = i;
    ((Screen3DlState*)&g_dl)->cameraX = i;
    ((Screen3DlState*)&g_dl)->cameraY = i;
    func_020a3778(i);
    ctx = GetGlobalContext();
    ((u32*)ctx)[4] = i;
    ((u32*)ctx)[5] = i;
    Screen3AnimIds anims = *(Screen3AnimIds*)(void*)data_020df1c4;
    func_020ac7dc(g_s3Work, 0x18, 0x19); // loads the sprites' cells and animations
    for (; (s32)i < S3_SLOT_COUNT; i++) {
        Screen3Slot* slot = &g_s3Work->slots[i];
        slot->res48 = anims.id[i];
        slot->f50 = 0x1000;
        slot->p54 = ((void* (*)(int*))_Z17Subtask_AllocSlotPi)(&slot->desc4c);
        Screen3Work* work = g_s3Work;
        NNS_G2dInitCellAnimation(slot->p54, NNSi_G2dGetAnimSequenceByIdx(work->res24, slot->res48), work->res1C);
    }
    // The options don't animate: frame 0 is highlighted, frame 1 is not.
    s32 zero = 0;
    g_s3Work->slots[S3_SLOT_OPTION0].f50 = zero;
    ((SubSlot*)g_s3Work->slots[S3_SLOT_OPTION0].p54)->f14 = zero;
    NNS_G2dSetCellAnimationCurrentFrame((R7CCellAnim*)g_s3Work->slots[S3_SLOT_OPTION0].p54, 0);
    g_s3Work->slots[S3_SLOT_OPTION1].f50 = zero;
    ((SubSlot*)g_s3Work->slots[S3_SLOT_OPTION1].p54)->f14 = zero;
    NNS_G2dSetCellAnimationCurrentFrame((R7CCellAnim*)g_s3Work->slots[S3_SLOT_OPTION1].p54, 1);
}
#pragma opt_dead_assignments reset
// SubMode14_v1 @0x020C754C (exit): release the objects, the pooled gfx and the work buffers.
void Screen3_Exit(void) {
    for (u32 i = 0; i < 4; i++) Obj_Free(i);
    Obj_FreeGfx(g_sub + 0x1c);
    Obj_FreeGfx(g_s3Work);
    Main_Free(g_s3Work->slots);
    Main_Free(g_s3Work->buf68);
    Subtask_ClearSlotUsed();
}

// SubMode03_v0 @0x020C75A4 (update): place the four Link objects on the shared canvas once the
// screen has faded in, then watch for a pick (key 0x80) or a cancel (key 0x40) and fade out to
// the next sub-mode.  The Bg3 vertical scroll register doubles as the "screen is live" latch:
// -1 means the screen has not been scrolled in yet, >= 0 means it is running.
extern "C" s32 g_mainInitState;
struct S3SubHead { u8 pad0[0x1e8]; s32 angle; };                         // +0x1E8 pick rotation
struct S3DlState { u8 pad0[0xec0]; u32 active; u8 pad1[0xa0]; s32 select; }; // +0xEC0, +0xF64
EXTERN_C_DECL S3DlState g_0217c23c;   // == g_dl
#pragma opt_propagation off
// rom: 0x020c75a4 Screen3_Update
void Screen3_Update(void)
{
#define SUB(T, off) (*(T*)(g_sub + (off)))
    S3Pos posC = data_020df1d0;
    S3Pos posB = data_020df1d8;
    S3Pos posA = data_020df1c8;
    u32 i;

    if (func_02012f98(REG_BG3Y_SUB) == -1) {
        g_s3Fade = 0;
        if (g_s3Fade == 0) {
            vu32* disp = (vu32*)0x04001000;
            *disp = (*disp & ~0x1f00) | 0x1900;
            // These blend parameters are consumed by the VBlank display handler.
            S3SHARED->fade0 = 0x10;
            S3SHARED->fade1 = 8;
            S3SHARED->fade2 = S3SHARED->work.ptr->phase;
            S3SHARED->fade3 = 0x1f;
        }
    } else if (func_02012f98(REG_BG3Y_SUB) >= 0) {
        if (WORKA->phase < 0x1f) {
            if (WORKA->timer > 0x78 || g_0212C4DC >= 3)
                WORKA->phase++;
            volatile SubTail::WorkSlot* workSlot;
            WorkAll* work;
            S3SHARED->fade0 = 0x10;
            S3SHARED->fade1 = 8;
            // Reload this shared-state work slot between the blend stores.
            S3SHARED->fade2 = (work = (workSlot = (volatile SubTail::WorkSlot*)(g_dl.bytes0f74 + (0x110c - 0xf74)), workSlot->ptr))->phase;
            S3SHARED->fade3 = 0x1f - work->phase;
        }
        s32* camX = (s32*)(g_sub + 0x2eb0);
        u32 x = (u32)posC.x + (u32)*camX;
        g_s3Work->slots[0].f28 = 0;
        g_s3Work->slots[0].x30 = x << 12;
        g_s3Work->slots[0].y34 = (u32)posC.y << 12;
        func_020ac8b4((OamAttr*)((u8*)WORK + 0x3e0), 0x10, (CellObj*)&g_s3Work->slots[0]);
        x = (u32)posB.x + (u32)*camX;
        g_s3Work->slots[1].f28 = 0;
        g_s3Work->slots[1].x30 = x << 12;
        g_s3Work->slots[1].y34 = (u32)posB.y << 12;
        func_020ac8b4((OamAttr*)((u8*)WORK + 0x3e0), 0x10, (CellObj*)&g_s3Work->slots[1]);
        if (((S3SubHead*)g_sub)->angle == 0 && g_0212C4DC >= 3) {
            g_s3Work->slots[3].f28 = 0;
            g_s3Work->slots[3].x30 = (u32)posA.x << 12;
            g_s3Work->slots[3].y34 = (u32)posA.y << 12;
            func_020ac8b4((OamAttr*)((u8*)WORK + 0x3e0), 0x10, (CellObj*)&g_s3Work->slots[3]);
            g_s3Work->slots[2].x30 = 0x2c000;
            g_s3Work->slots[2].y34 = (((u32)g_0217c23c.select << 6) + 0x40) << 12;
            func_020ac8b4((OamAttr*)((u8*)WORK + 0x3e0), 0x10, (CellObj*)&g_s3Work->slots[2]);
        }
    }
    for (i = 0; i < g_s3Work->count; i++)
        func_020acc2c((VramLayer*)&g_s3Work->slots[i]);
    if (g_s3Work->state == 1) {
        g_mainInitState = S3SHARED->fadeTimer;
        if (g_mainInitState < 0x10)
            return;
        Screen3_LoadAssets();
        return;
    }
    if (g_s3Work->state == 2) {
        if (g_0212C5AC.flag != 0)
            return;
        func_02012e68();
        func_02082ee0(7);
        func_020827a8(2);
        return;
    }
    if (WORKA->phase >= 0x1f && ((S3SubHead*)g_sub)->angle == 0 && g_0212C4DC >= 3) {
        Screen3Selection* selection;
        u16 keys = g_keyInput;
        if (keys & 1) {
            g_0217c23c.active = 1;
            g_s3Work->slots[3].active = 0;
            a5_sound(0x3e);
        } else if ((keys & 0x40) && (selection = &g_s3Select)->value > 0) {
            g_s3Select.value = 0;
            g_s3Work->slots[0].f50 = 0;
            ((SubSlot*)g_s3Work->slots[0].p54)->f14 = 0;
            NNS_G2dSetCellAnimationCurrentFrame((R7CCellAnim*)g_s3Work->slots[0].p54, 0);
            g_s3Work->slots[1].f50 = 0;
            ((SubSlot*)g_s3Work->slots[1].p54)->f14 = 0;
            NNS_G2dSetCellAnimationCurrentFrame((R7CCellAnim*)g_s3Work->slots[1].p54, 1);
            a5_sound(0x3d);
            g_s3Work->frame = 0;
        } else if ((keys & 0x80) && (selection = &g_s3Select)->value == 0) {
            g_s3Select.value = 1;
            g_s3Work->slots[1].f50 = 0;
            ((SubSlot*)g_s3Work->slots[1].p54)->f14 = 0;
            NNS_G2dSetCellAnimationCurrentFrame((R7CCellAnim*)g_s3Work->slots[1].p54, 0);
            g_s3Work->slots[0].f50 = 0;
            ((SubSlot*)g_s3Work->slots[0].p54)->f14 = 0;
            NNS_G2dSetCellAnimationCurrentFrame((R7CCellAnim*)g_s3Work->slots[0].p54, 1);
            a5_sound(0x3d);
            g_s3Work->frame = 0;
        }
    }
    S3Pos zero = {0, 0};
    S3Pos pivot = data_020df1e0;
    Rect out;
    if (SUB(u32, 0x2ec0) != 0) {
        ((S3SubHead*)g_sub)->angle += 0xcc;
        if (((S3SubHead*)g_sub)->angle >= 0x1000) {
            ((S3SubHead*)g_sub)->angle = 0x1000;
            if (g_0217c23c.select == 0) {
                func_020827a8(7);
            } else {
                g_s3Work->state = 1;
                a5_sound(0x80040000);
                func_0209b9cc(0x1000);
            }
        }
        out = func_020acb7c(&zero.x, &pivot.x, ((S3SubHead*)g_sub)->angle);
        s32* cx = (s32*)(g_sub + 0x2eb0); s32* cy = (s32*)(g_sub + 0x2eb4);
        s32 x = out.x; s32 y = out.y;
        *cx = x >> 12; *cy = y >> 12;
    }
    WORKA->timer++;
    if (SUB(u32, 0x2ec0) != 0)
        return;
    if (g_0212C4DC < 3)
        return;
    g_s3Work->frame++;
    if (g_s3Work->frame < g_s3FrameLimit)
        return;
    if (!Anim_AllFinished() || g_s3Work->state == 2)
        return;
    g_s3Work->state = 2;
    g_0212C5AC.f12 = -1;
    func_0209b9cc(0x444);
    Pad_SetBlend(3, 4);
    a5_sound(0x80040000);
    Anim_FreeFinished();
#undef SUB
}
#pragma opt_propagation reset

// SubMode@0x020C7C10: once the fade-out finished, pull in the manual-page resources.
int Screen3_LoadAssets(void) {
    if (!Screen3_LoadResources()) return 0;
    ManpagesNarc_Load();
    func_020c7e28();
    func_020c7e3c();
    func_020c7e58();
    return 1;
}

// @0x020C7C3C: whether the screen-3 resources have been loaded.
int Screen3_IsLoaded(void) {
    return g_manualAssetState.ready;
}

// @0x020C7C4C: load screen-3's three files through the ARM7-side loader.
// rom: 0x020c7c4c Screen3_LoadResources
int Screen3_LoadResources(void)
{
    ManualAssetState* res = &g_manualAssetState;
    u32 zero = 0;
    MI_CpuFill8(res, zero, 0x40);
    res->ready = 1;

    void* context = GetGlobalContext();
    NNS_FndInitAllocatorForExpHeap(
        &res->allocator,
        (void*)*(u32*)context, 0x20);
    func_020c8104();
    func_020c8314();
    func_02012e68();

    u32* display = (u32*)0x04001000;
    u32 value = *display & ~0x10000;
    *display = value;
    *(u32*)REGW(0x212c524, 0x212c504, 0x212c5e4) = zero;
    S3TAIL->fadeTimer = zero;
    GXx_SetMasterBrightness_((void*)0x0400006c, zero);
    GXx_SetMasterBrightness_((void*)0x0400106c, zero);
    func_02016de0(1, func_020c80b0);
    func_02016de0(4, func_020c8100);

    if (func_02187478() == 0) {
        func_020c7e58();
        return 0;
    }
    res->common = func_020c806c(func_02187538());
    if (func_02187558(res->common) == 0) {
        func_020c7e58();
        return 0;
    }

    NNSG2dFont* entries = g_manualAssetState.fonts;
    for (s32 i = 0; i < 3; i++) {
        void* handle = res->pages[i] = func_020c806c(func_021875f4(i));
        if (handle == 0) {
            func_020c7e58();
            return 0;
        }
        func_02187634(i, handle);
        func_020c4e90(&entries[i], res->pages[i]);
    }
    _Z18Sound_ResetVolumesv();
    return 1;
}
