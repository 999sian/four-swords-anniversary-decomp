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

extern "C" void func_02015c28(...);

extern "C" void func_0209a974(...);

extern "C" void _Z15Screen3_SetupBgi(...);

extern "C" void _Z19Subtask_LoadGfxSetCiii(...);
extern "C" void data_020df1d0(...);

extern "C" void func_0209ba50(...);
extern "C" void data_020df1d8(...);

extern "C" void _Z19Subtask_LoadGfxSetAiiii(...);
extern "C" void data_020df1c8(...);

extern "C" void _Z19Subtask_LoadVarGfxAii(...);
extern "C" void func_02012f98(...);

extern "C" void func_0209b90c(...);
extern "C" void func_020ac8b4(...);

extern "C" void _Z10Main_Allocj(...);
extern "C" void func_020acc2c(...);

extern "C" void func_02015b10(...);
extern "C" void _Z18Screen3_LoadAssetsv(...);

extern "C" void Vram_LoadScr(...);
extern "C" void func_02082ee0(...);

extern "C" void func_020acbf4(...);
extern "C" void a5_sound(...);

extern "C" void func_020a3778(...);
extern "C" void data_020df1e0(...);
extern "C" void MI_CpuFill8(...);

extern "C" void data_020df1c4(...);
extern "C" void func_0209b9cc(...);
extern "C" void NNS_FndInitAllocatorForExpHeap(...);

extern "C" void func_020ac7dc(...);
extern "C" void func_020acb7c(...);
extern "C" void func_02012e68(...);

extern "C" void _Z17Subtask_AllocSlotPi(...);
// .data 0x021271A8: Screen3_Update's frame threshold for the +0x66 counter (1800 = 30 s).
extern "C" u32 data_021271a8 = 1800;
extern "C" void GXx_SetMasterBrightness_(...);

extern "C" u32 NNSi_G2dGetAnimSequenceByIdx(...);
extern "C" void Anim_AllFinished(...);
extern "C" void func_020c80b0(...);

extern "C" void NNS_G2dInitCellAnimation(...);
extern "C" void Pad_SetBlend(...);
extern "C" void func_020c8100(...);
extern "C" int func_02187478(void);
extern "C" void func_02187538(void);
extern "C" int func_02187558(void);
extern "C" void func_021875f4(int i);
extern "C" void func_02187634(int i, u32 handle);
extern "C" u8 g_manualAssetState[];
extern "C" u8 g_manualAssetAllocator[];
extern "C" u32 g_manualAssetEntries[];

extern "C" void NNS_G2dSetCellAnimationCurrentFrame(...);
extern "C" void Anim_FreeFinished(...);
extern "C" void _Z18Sound_ResetVolumesv(...);

// --- library / hw helpers (names from the SDK side of the ROM) ------------------------------
EXTERN_C_DECL void* Mem_Set(void* dst, int val, u32 n);        // 0x02015C28
EXTERN_C_DECL void  Mem_Set2(void* dst, int val, u32 n);       // 0x02015B94
EXTERN_C_DECL void  Mem_Fill32(u32 val, void* dst, u32 n);     // 0x02015B10
EXTERN_C_DECL void  DC_FlushRange(void* p, u32 n);             // 0x020184B8
EXTERN_C_DECL void* Main_Alloc(u32 n);                         // 0x0208E148
EXTERN_C_DECL void  Main_Free(void* p);                        // 0x0208E188
EXTERN_C_DECL void  Bg3_SetScrollY(vu16* reg, int v);          // 0x02012F70
EXTERN_C_DECL s32   Bg3_GetScrollY(vu16* reg);                 // 0x02012F98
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
typedef struct S3Res {
    u8  pad0[4];
    u8  blob[0x10];     // +0x04  object with a vtable (Blob_Init)
    u32 f14;            // +0x14  ARM7 handle
    u32 h18[3];         // +0x18  three ARM7 file handles
    u32 pad24[6];
    u8  ready;          // +0x3C  set once the loader has been kicked off
    u8  pad3d[3];
} S3Res;
EXTERN_C_DECL S3Res g_s3State;      // 0x0218704C

// --- shared state views (offsets into the g_sub blob, see state.h) --------------------------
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
    void* work;                 // +0x10C
};
#define S3TAIL ((SubTail*)g_subTail)

struct WorkAll {                // the 0x800-byte Big struct at WORK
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
typedef struct S3Pos { u32 x, y; } S3Pos;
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
EXTERN_C_DECL u32 g_s3Select;      // 0x0217D1A0  0 = no Link picked, 1 = one is picked
EXTERN_C_DECL s32 g_cameraX;       // 0x0217D0EC
EXTERN_C_DECL s32 g_cameraY;       // 0x0217D0F0
EXTERN_C_DECL u32 g_s3Active;      // 0x0217D0FC  1 = the Links are on the canvas
EXTERN_C_DECL u32 g_s3FrameLimit;  // 0x021271A8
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
EXTERN_C_DECL u32   func_020c806c(void);       // 0x020C806C
EXTERN_C_DECL void  func_020c4e90(void* dst, u32 src);  // 0x020C4E90
EXTERN_C_DECL void  func_02016de0(int a, void* h);      // 0x02016DE0
EXTERN_C_DECL void  Blob_Init(void* o, u32 a, u32 b);   // 0x020C2C5C
EXTERN_C_DECL u32   func_0202050b34(void);              // 0x02050B34
EXTERN_C_DECL void  func_0202050b98(void);              // 0x02050B98
EXTERN_C_DECL void  func_020204625c(int a, int b);      // 0x0204625C
EXTERN_C_DECL u8    g_s3Entries[];                      // 0x02187070  3 x 8-byte entries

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
asm void Screen3_Enter(void)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, lr}
    sub sp, sp, #4
    mov r5, #0
    mov r4, #0x6c
    ldr r0, =REGW(0x2186fe0, 0x2186fc0, 0x21870a0)
    ldr r3, =REGW(0x2186fdc, 0x2186fbc, 0x218709c)
    mov r1, r5
    mov r2, r4
    str r0, [r3]
    bl func_02015c28
    ldr r7, =REGW(0x217d348, 0x217d328, 0x217d408)
    mov r0, r5
    ldr r1, [r7]
    str r5, [r1, #0x52c]
    bl func_0209a974
    ldr r6, =REGW(0x217d30c, 0x217d2ec, 0x217d3cc)
    ldrb r0, [r6]
    cmp r0, #1
    bne _L20c72c0
    ldr r8, =REGW(0x217d30d, 0x217d2ed, 0x217d3cd)
    ldrsb r0, [r8]
    cmp r0, #2
    bne _L20c7270
    mov r0, r5
    bl _Z15Screen3_SetupBgi
    mov r0, #0xf
    mov r1, #0x10
    mov r2, #0x11
    bl _Z19Subtask_LoadGfxSetCiii
    add r0, r4, #0x3d8
    bl func_0209ba50
    b _L20c7280
_L20c7270:
    cmp r0, #1
    bne _L20c7280
    ldr r0, =0x1b2
    bl a5_sound
_L20c7280:
    ldrsb r0, [r8]
    cmp r0, #0
    beq _L20c72ec
    mov r1, #0x1a
    sub r2, r1, #0x1b
    mov r3, r2
    mov r0, #0x17
    bl _Z19Subtask_LoadGfxSetAiiii
    mov r0, #1
    mov r1, #0x2000
    bl _Z19Subtask_LoadVarGfxAii
    ldr r1, =0x4001000
    ldr r0, [r1]
    bic r0, r0, #0x1f00
    orr r0, r0, #0x1900
    b _L20c72e8
_L20c72c0:
    add r0, r4, #0x3d8
    bl func_0209b90c
    ldr r5, =0x400106c
    sub r1, r4, #0x7c
    mov r0, r5
    bl GXx_SetMasterBrightness_
    sub r1, r5, #0x6c
    ldr r0, [r1]
    bic r0, r0, #0x1f00
    orr r0, r0, #0x900
_L20c72e8:
    str r0, [r1]
_L20c72ec:
    ldr r2, =REGW(0x217d188, 0x217d168, 0x217d248)
    mov r1, #0x40
    ldr r0, =REGW(0x217d23c, 0x217d21c, 0x217d2fc)
    str r1, [r2]
    mov r5, #0
    str r5, [r0, #0xf0]
    ldr r8, =REGW(0x2186fdc, 0x2186fbc, 0x218709c)
    str r1, [r0, #0xf4]
    ldr r0, [r8]
    mov r1, #4
    strb r1, [r0, #0x64]
    ldr r1, [r8]
    mov r0, #0x58
    ldrsb r1, [r1, #0x64]
    smulbb r0, r1, r0
    bl _Z10Main_Allocj
    ldr r1, [r8]
    mov r4, #0x600
    str r0, [r1, #0x60]
    ldr r1, [r8]
    mov r0, r4
    strb r5, [r1, #0x65]
    bl _Z10Main_Allocj
    ldr r1, [r8]
    mov r2, r4
    str r0, [r1, #0x68]
    mov r0, r5
    ldr r1, [r8]
    ldr r1, [r1, #0x68]
    bl func_02015b10
    ldr r0, [r8]
    mov r1, r4
    ldr r0, [r0, #0x68]
    bl DC_FlushRange
    mov r3, r4
    mov r0, r5
    ldr r1, [r8]
    mov r2, r5
    ldr r1, [r1, #0x68]
    bl Vram_LoadScr
    ldr r1, [r8]
    ldrsb r0, [r1, #0x64]
    cmp r0, #0
    bls _L20c73c4
    mov r4, #0x58
_L20c73a0:
    ldr r0, [r1, #0x60]
    and r1, r5, #0xff
    mla r0, r5, r4, r0
    bl func_020acbf4
    ldr r1, [r8]
    add r5, r5, #1
    ldrsb r0, [r1, #0x64]
    cmp r5, r0
    blo _L20c73a0
_L20c73c4:
    mov r5, #0
    ldr r0, [r7]
    strb r5, [r6]
    str r5, [r0, #0x51c]
    ldr r0, [r7]
    ldr r1, =REGW(0x217c23c, 0x217c21c, 0x217c2fc)
    str r5, [r0, #0x520]
    ldr r2, [r7]
    ldr r0, =REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    str r5, [r2, #0x524]
    str r5, [r1, #0xf64]
    str r5, [r1, #0xec0]
    str r5, [r0, #0x1e8]
    str r5, [r1, #0xeb0]
    mov r0, r5
    str r5, [r1, #0xeb4]
    bl func_020a3778
    bl GetGlobalContext
    str r5, [r0, #0x10]
    ldr r1, =data_020df1c4
    str r5, [r0, #0x14]
    ldr r7, =REGW(0x2186fdc, 0x2186fbc, 0x218709c)
    ldrb r2, [r1]
    ldrb r6, [r1, #1]
    ldrb r4, [r1, #2]
    ldrb r3, [r1, #3]
    strb r2, [sp]
    strb r4, [sp, #2]
    ldr r0, [r7]
    mov r1, #0x18
    mov r2, #0x19
    strb r6, [sp, #1]
    strb r3, [sp, #3]
    add r4, sp, #0
    bl func_020ac7dc
    mov r8, #0x1000
    mov r6, #0x58
_L20c7458:
    ldr r1, [r7]
    ldrb r0, [r4, r5]
    ldr r1, [r1, #0x60]
    mla sb, r5, r6, r1
    strh r0, [sb, #0x48]
    str r8, [sb, #0x50]
    add r0, sb, #0x4c
    bl _Z17Subtask_AllocSlotPi
    str r0, [sb, #0x54]
    ldr r10, [r7]
    ldrh r1, [sb, #0x48]
    ldr r0, [r10, #0x24]
    bl NNSi_G2dGetAnimSequenceByIdx
    mov r1, r0
    ldr r0, [sb, #0x54]
    ldr r2, [r10, #0x1c]
    bl NNS_G2dInitCellAnimation
    add r5, r5, #1
    cmp r5, #4
    blt _L20c7458
    ldr r5, =REGW(0x2186fdc, 0x2186fbc, 0x218709c)
    mov r4, #0
    ldr r0, [r5]
    mov r1, r4
    ldr r0, [r0, #0x60]
    str r4, [r0, #0x50]
    ldr r0, [r5]
    ldr r0, [r0, #0x60]
    ldr r0, [r0, #0x54]
    str r4, [r0, #0x14]
    ldr r0, [r5]
    ldr r0, [r0, #0x60]
    ldr r0, [r0, #0x54]
    bl NNS_G2dSetCellAnimationCurrentFrame
    ldr r0, [r5]
    mov r1, #1
    ldr r0, [r0, #0x60]
    str r4, [r0, #0xa8]
    ldr r0, [r5]
    ldr r0, [r0, #0x60]
    ldr r0, [r0, #0xac]
    str r4, [r0, #0x14]
    ldr r0, [r5]
    ldr r0, [r0, #0x60]
    ldr r0, [r0, #0xac]
    bl NNS_G2dSetCellAnimationCurrentFrame
    add sp, sp, #4
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, pc}
}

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
// rom: 0x020c75a4 Screen3_Update
asm void Screen3_Update(void)
{
    stmfd sp!, {r4, r5, r6, r7, r8, lr}
    sub sp, sp, #0x30
    ldr r2, =data_020df1d0
    ldr r1, =data_020df1d8
    ldr r0, =data_020df1c8
    ldr r5, =0x400106c
    ldr r7, [r2]
    ldr r6, [r2, #4]
    ldr r4, [r1]
    ldr r3, [r1, #4]
    ldr r2, [r0]
    ldr r1, [r0, #4]
    mov r0, r5
    str r7, [sp, #0x28]
    str r6, [sp, #0x2c]
    str r4, [sp, #0x20]
    str r3, [sp, #0x24]
    str r2, [sp, #0x18]
    str r1, [sp, #0x1c]
    ldr r4, =REGW(0x2186fdc, 0x2186fbc, 0x218709c)
    mov r7, #0
    bl func_02012f98
    cmn r0, #1
    bne _L20c7654
    ldr r0, =REGW(0x217d188, 0x217d168, 0x217d248)
    cmp r7, #0
    str r7, [r0]
    bne _L20c783c
    sub r2, r5, #0x6c
    ldr r1, [r2]
    ldr r0, =REGW(0x217d23c, 0x217d21c, 0x217d2fc)
    bic r1, r1, #0x1f00
    orr r1, r1, #0x1900
    str r1, [r2]
    mov r1, #0x10
    str r1, [r0, #0xfc]
    mov r1, #8
    str r1, [r0, #0x100]
    ldr r2, [r0, #0x10c]
    mov r1, #0x1f
    ldr r2, [r2, #0x51c]
    str r2, [r0, #0x104]
    str r1, [r0, #0x108]
    b _L20c783c
_L20c7654:
    mov r0, r5
    bl func_02012f98
    cmp r0, #0
    blt _L20c783c
    ldr r8, =REGW(0x217d348, 0x217d328, 0x217d408)
    ldr r1, [r8]
    ldr r0, [r1, #0x51c]
    cmp r0, #0x1f
    bge _L20c76cc
    ldr r0, [r1, #0x52c]
    cmp r0, #0x78
    bhi _L20c7694
    ldr r0, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    ldrb r0, [r0]
    cmp r0, #3
    blo _L20c76a0
_L20c7694:
    ldr r0, [r1, #0x51c]
    add r0, r0, #1
    str r0, [r1, #0x51c]
_L20c76a0:
    ldr r0, =REGW(0x217d23c, 0x217d21c, 0x217d2fc)
    mov r1, #0x10
    str r1, [r0, #0xfc]
    mov r1, #8
    str r1, [r0, #0x100]
    ldr r2, [r8]
    ldr r1, [r2, #0x51c]
    str r1, [r0, #0x104]
    ldr r1, [r2, #0x51c]
    rsb r1, r1, #0x1f
    str r1, [r0, #0x108]
_L20c76cc:
    ldr r0, [r4]
    ldr r6, =REGW(0x217d0ec, 0x217d0cc, 0x217d1ac)
    ldr r0, [r0, #0x60]
    ldr r1, [r6]
    ldr r2, [sp, #0x28]
    str r7, [r0, #0x28]
    ldr r0, [r4]
    add r1, r2, r1
    ldr r0, [r0, #0x60]
    mov r1, r1, lsl #0xc
    str r1, [r0, #0x30]
    ldr r0, [r4]
    ldr r1, [sp, #0x2c]
    ldr r0, [r0, #0x60]
    mov r1, r1, lsl #0xc
    str r1, [r0, #0x34]
    ldr r0, [r4]
    mov r5, #0x10
    ldr r3, [r8]
    ldr r2, [r0, #0x60]
    mov r1, r5
    add r0, r3, #0x3e0
    bl func_020ac8b4
    ldr r0, [r4]
    ldr r1, [r6]
    ldr r0, [r0, #0x60]
    ldr r2, [sp, #0x20]
    str r7, [r0, #0x80]
    add r2, r2, r1
    ldr r0, [r4]
    mov r2, r2, lsl #0xc
    ldr r0, [r0, #0x60]
    ldr r1, [sp, #0x24]
    str r2, [r0, #0x88]
    ldr r0, [r4]
    mov r2, r1, lsl #0xc
    ldr r0, [r0, #0x60]
    mov r1, r5
    str r2, [r0, #0x8c]
    ldr r0, [r4]
    ldr r3, [r8]
    ldr r2, [r0, #0x60]
    add r0, r3, #0x3e0
    add r2, r2, #0x58
    bl func_020ac8b4
    ldr r0, =REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    ldr r0, [r0, #0x1e8]
    cmp r0, #0
    bne _L20c783c
    ldr r0, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    ldrb r0, [r0]
    cmp r0, #3
    blo _L20c783c
    ldr r0, [r4]
    ldr r2, [sp, #0x18]
    ldr r1, [r0, #0x60]
    ldr r0, [sp, #0x1c]
    str r7, [r1, #0x130]
    ldr r1, [r4]
    mov r3, r2, lsl #0xc
    ldr r1, [r1, #0x60]
    mov r2, r0, lsl #0xc
    str r3, [r1, #0x138]
    ldr r0, [r4]
    mov r1, r5
    ldr r0, [r0, #0x60]
    str r2, [r0, #0x13c]
    ldr r0, [r4]
    ldr r3, [r8]
    ldr r2, [r0, #0x60]
    add r0, r3, #0x3e0
    add r2, r2, #0x108
    bl func_020ac8b4
    ldr r0, [r4]
    mov r2, #0x2c000
    ldr r1, [r0, #0x60]
    ldr r0, =REGW(0x217c23c, 0x217c21c, 0x217c2fc)
    str r2, [r1, #0xe0]
    ldr r1, [r0, #0xf64]
    ldr r0, [r4]
    mov r1, r1, lsl #6
    add r1, r1, #0x40
    ldr r0, [r0, #0x60]
    mov r1, r1, lsl #0xc
    str r1, [r0, #0xe4]
    ldr r0, [r4]
    ldr r3, [r8]
    ldr r2, [r0, #0x60]
    mov r1, r5
    add r0, r3, #0x3e0
    add r2, r2, #0xb0
    bl func_020ac8b4
_L20c783c:
    ldr r0, [r4]
    mov r5, #0
    ldrsb r1, [r0, #0x64]
    cmp r1, #0
    bls _L20c7874
    mov r6, #0x58
_L20c7854:
    ldr r0, [r0, #0x60]
    mla r0, r5, r6, r0
    bl func_020acc2c
    ldr r0, [r4]
    add r5, r5, #1
    ldrsb r1, [r0, #0x64]
    cmp r5, r1
    blo _L20c7854
_L20c7874:
    ldrsb r1, [r0, #0x65]
    cmp r1, #1
    bne _L20c78a8
    ldr r1, =REGW(0x217d23c, 0x217d21c, 0x217d2fc)
    ldr r0, =REGW(0x212c524, 0x212c504, 0x212c5e4)
    ldr r1, [r1, #0xf8]
    cmp r1, #0x10
    str r1, [r0]
    addlt sp, sp, #0x30
    ldmltfd sp!, {r4, r5, r6, r7, r8, pc}
    bl _Z18Screen3_LoadAssetsv
    add sp, sp, #0x30
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_L20c78a8:
    cmp r1, #2
    bne _L20c78e0
    ldr r0, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    ldrb r0, [r0]
    cmp r0, #0
    addne sp, sp, #0x30
    ldmnefd sp!, {r4, r5, r6, r7, r8, pc}
    bl func_02012e68
    mov r0, #7
    bl func_02082ee0
    mov r0, #2
    bl func_020827a8
    add sp, sp, #0x30
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
_L20c78e0:
    ldr r6, =REGW(0x217d348, 0x217d328, 0x217d408)
    ldr r1, [r6]
    ldr r1, [r1, #0x51c]
    cmp r1, #0x1f
    ldrge r1, =REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    ldrge r1, [r1, #0x1e8]
    cmpge r1, #0
    bne _L20c7a40
    ldr r1, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    ldrb r1, [r1]
    cmp r1, #3
    blo _L20c7a40
    ldr r1, =REGW(0x212c510, 0x212c4f0, 0x212c5d0)
    ldrh r3, [r1]
    tst r3, #1
    beq _L20c7940
    ldr r1, =REGW(0x217c23c, 0x217c21c, 0x217c2fc)
    mov r2, #1
    str r2, [r1, #0xec0]
    ldr r1, [r0, #0x60]
    mov r0, #0x3e
    strb r7, [r1, #0x10b]
    bl a5_sound
    b _L20c7a40
_L20c7940:
    tst r3, #0x40
    ldrne r2, =REGW(0x217d1a0, 0x217d180, 0x217d260)
    ldrne r1, [r2]
    cmpne r1, #0
    ble _L20c79b4
    str r7, [r2]
    ldr r0, [r0, #0x60]
    mov r1, r7
    str r7, [r0, #0x50]
    ldr r0, [r4]
    ldr r0, [r0, #0x60]
    ldr r0, [r0, #0x54]
    str r7, [r0, #0x14]
    ldr r0, [r4]
    ldr r0, [r0, #0x60]
    ldr r0, [r0, #0x54]
    bl NNS_G2dSetCellAnimationCurrentFrame
    ldr r0, [r4]
    mov r1, #1
    ldr r0, [r0, #0x60]
    str r7, [r0, #0xa8]
    ldr r0, [r4]
    ldr r0, [r0, #0x60]
    ldr r0, [r0, #0xac]
    str r7, [r0, #0x14]
    ldr r0, [r4]
    ldr r0, [r0, #0x60]
    ldr r0, [r0, #0xac]
    b _L20c7a2c
_L20c79b4:
    tst r3, #0x80
    beq _L20c7a40
    ldr r2, =REGW(0x217d1a0, 0x217d180, 0x217d260)
    ldr r1, [r2]
    cmp r1, #0
    bne _L20c7a40
    mov r5, #1
    str r5, [r2]
    ldr r0, [r0, #0x60]
    mov r1, r7
    str r7, [r0, #0xa8]
    ldr r0, [r4]
    ldr r0, [r0, #0x60]
    ldr r0, [r0, #0xac]
    str r7, [r0, #0x14]
    ldr r0, [r4]
    ldr r0, [r0, #0x60]
    ldr r0, [r0, #0xac]
    bl NNS_G2dSetCellAnimationCurrentFrame
    ldr r0, [r4]
    mov r1, r5
    ldr r0, [r0, #0x60]
    str r7, [r0, #0x50]
    ldr r0, [r4]
    ldr r0, [r0, #0x60]
    ldr r0, [r0, #0x54]
    str r7, [r0, #0x14]
    ldr r0, [r4]
    ldr r0, [r0, #0x60]
    ldr r0, [r0, #0x54]
_L20c7a2c:
    bl NNS_G2dSetCellAnimationCurrentFrame
    mov r0, #0x3d
    bl a5_sound
    ldr r0, [r4]
    strh r7, [r0, #0x66]
_L20c7a40:
    ldr r0, =data_020df1e0
    add r1, sp, #0x10
    ldr r8, =REGW(0x217d0fc, 0x217d0dc, 0x217d1bc)
    str r7, [r1]
    str r7, [r1, #4]
    ldr r1, [r0, #4]
    ldr r2, [r0]
    ldr r0, [r8]
    str r2, [sp, #8]
    str r1, [sp, #0xc]
    cmp r0, #0
    beq _L20c7b00
    ldr r1, =REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    ldr r0, [r1, #0x1e8]
    add r0, r0, #0xcc
    str r0, [r1, #0x1e8]
    cmp r0, #0x1000
    blt _L20c7ac8
    mov r5, #0x1000
    ldr r0, =REGW(0x217c23c, 0x217c21c, 0x217c2fc)
    str r5, [r1, #0x1e8]
    ldr r0, [r0, #0xf64]
    cmp r0, #0
    bne _L20c7aac
    mov r0, #7
    bl func_020827a8
    b _L20c7ac8
_L20c7aac:
    ldr r1, [r4]
    mov r2, #1
    ldr r0, =0x80040000
    strb r2, [r1, #0x65]
    bl a5_sound
    mov r0, r5
    bl func_0209b9cc
_L20c7ac8:
    ldr r1, =REGW(0x217a23c, 0x217a21c, 0x217a2fc)
    add r0, sp, #0
    ldr r3, [r1, #0x1e8]
    add r1, sp, #0x10
    add r2, sp, #8
    bl func_020acb7c
    ldr r1, [sp]
    ldr r0, [sp, #4]
    ldr r3, =REGW(0x217d0ec, 0x217d0cc, 0x217d1ac)
    mov r1, r1, asr #0xc
    ldr r2, =REGW(0x217d0f0, 0x217d0d0, 0x217d1b0)
    mov r0, r0, asr #0xc
    str r1, [r3]
    str r0, [r2]
_L20c7b00:
    ldr r1, [r6]
    ldr r0, [r1, #0x52c]
    add r0, r0, #1
    str r0, [r1, #0x52c]
    ldr r0, [r8]
    cmp r0, #0
    addne sp, sp, #0x30
    ldmnefd sp!, {r4, r5, r6, r7, r8, pc}
    ldr r0, =REGW(0x212c4dc, 0x212c4bc, 0x212c59c)
    ldrb r0, [r0]
    cmp r0, #3
    addlo sp, sp, #0x30
    ldmlofd sp!, {r4, r5, r6, r7, r8, pc}
    ldr r2, [r4]
    ldr r0, =data_021271a8
    ldrh r1, [r2, #0x66]
    ldr r0, [r0]
    add r1, r1, #1
    strh r1, [r2, #0x66]
    ldr r1, [r4]
    ldrh r1, [r1, #0x66]
    cmp r1, r0
    addlo sp, sp, #0x30
    ldmlofd sp!, {r4, r5, r6, r7, r8, pc}
    bl Anim_AllFinished
    cmp r0, #0
    ldrne r3, [r4]
    ldrnesb r0, [r3, #0x65]
    cmpne r0, #2
    addeq sp, sp, #0x30
    ldmeqfd sp!, {r4, r5, r6, r7, r8, pc}
    mov r2, #2
    ldr r1, =REGW(0x212c5ac, 0x212c58c, 0x212c66c)
    ldr r0, =0x444
    strb r2, [r3, #0x65]
    sub r2, r2, #3
    str r2, [r1, #0xc]
    bl func_0209b9cc
    mov r0, #3
    mov r1, #4
    bl Pad_SetBlend
    ldr r0, =0x80040000
    bl a5_sound
    bl Anim_FreeFinished
    add sp, sp, #0x30
    ldmia sp!, {r4, r5, r6, r7, r8, pc}
}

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
    return g_s3State.ready;
}

// @0x020C7C4C: load screen-3's three files through the ARM7-side loader.
// rom: 0x020c7c4c Screen3_LoadResources
int Screen3_LoadResources(void)
{
    S3Res* res = (S3Res*)g_manualAssetState;
    u32 zero = 0;
    MI_CpuFill8(res, zero, 0x40);
    res->ready = 1;

    void* context = GetGlobalContext();
    NNS_FndInitAllocatorForExpHeap(
        g_manualAssetAllocator,
        *(u32*)context, 0x20);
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
    func_02187538();
    res->f14 = func_020c806c();
    if (func_02187558() == 0) {
        func_020c7e58();
        return 0;
    }

    u32* entries = g_manualAssetEntries;
    for (s32 i = 0; i < 3; i++) {
        func_021875f4(i);
        u32 handle = res->h18[i] = func_020c806c();
        if (handle == 0) {
            func_020c7e58();
            return 0;
        }
        func_02187634(i, handle);
        func_020c4e90((void*)((u8*)entries + i * 8), res->h18[i]);
    }
    _Z18Sound_ResetVolumesv();
    return 1;
}
