// ============================================================================
// Four Swords Anniversary Edition (DSiWare ARM9)
// Unit: src/carve/g_20694f4.cpp (ROM 0x020694F4..0x02069D64)
// Victory / Stage-Clear UI & Orbiting Emblem Entity ("EntA") State Handlers
// Target compiler: Metrowerks CodeWarrior for Nintendo DS (dsi/1.2p1)
// ============================================================================

extern "C" void* state_handlers_02115be8[];
extern "C" void* state_handlers_02115bf0[];
extern "C" void* state_handlers_02115c24[];
#include "region.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

// OAM / sprite attribute bitfield at EntAActor+0x1C (4-byte aligned)
struct EntAFlags {
    u32 objMode   : 2; // +0x1C [1:0]  GXOamMode (0 = normal, 2 = window/semi-transparent)
    u32 b2        : 2; // +0x1C [3:2]  Reserved OAM mode bits
    u32 b4        : 2; // +0x1C [5:4]  Mosaic / render flags
    u32 gfxLayer  : 2; // +0x1C [7:6]  Layer/blend group (0, 2, 3)
    u32 b8        : 6; // +0x1C [13:8] Affine / flip flags
    u32 priority  : 2; // +0x1C [15:14] BG/OBJ priority (0 = front, 1 = mid, 3 = back)
    u32 palette   : 4; // +0x1C [19:16] 16-color palette bank index (0..15)
    u32 b20       : 4; // +0x1C [23:20] Tile bank / scale flags
    u32 b24       : 6; // +0x1C [29:24] Reserved attribute bits
    u32 shape     : 2; // +0x1C [31:30] GXOamShape (0 = square, 3 = special)
};

// Secondary render bitfield at EntAActor+0x5E
struct EntAB5e {
    u8 lo : 2;
    u8    : 6;
};

// 6-byte local stack configuration table (3 x u16 coordinates/tile indices).
// Copied onto the stack by value in EntA_Load5 (struct copy via ldmia/stmia)
// to index per-slot X offset, Y offset, and OAM tile ID by `this_->slotIndex`.
struct EntAPos3 {
    u16 v[3];
};

// Spawn coordinate + initial animation triple in data_02115c78 / data_02115c7c
struct EntASpawnSpec {
    s16 pixelX;
    s16 pixelY;
    s16 animIndex;
};

// Stage-clear / HUD controller state block at data_021349c0
struct StageUiWork {
    u8 pad00[2];
    u8 gameVariant;   // +0x02: mode variant (0, 1, 2) controlling palette & SFX
    u8 pad03[5];
    u8 dismissPhase;  // +0x08: >= 1 dismisses static banners; >= 2 dismisses orbiters
    u8 orbitRadius;   // +0x09: radial distance multiplier (8.8 fixed-point scale)
    u8 orbitAngularV; // +0x0A: per-frame angular velocity added to orbitAngle
};

// EntAActor (size >= 0x62 bytes): UI / stage-clear banner & orbiting emblem entity
struct EntAActor {
    /* 0x00 */ u8        pad00[0x0A];
    /* 0x0A */ u8        variant;      // Spawn preset index into data_02115c78 (stride 3 s16)
    /* 0x0B */ u8        slotIndex;    // Sub-entity / player slot index (0..2)
    /* 0x0C */ u32       driftSpeed;   // Horizontal drift speed ((Rand32() & 0x3F) + 0x40)
    /* 0x10 */ u8        pad10[4];
    /* 0x14 */ u8        state;        // Primary state-machine phase index
    /* 0x15 */ u8        subState;     // Secondary sub-state (zoom phase in func_020694f4)
    /* 0x16 */ u8        pad16;
    /* 0x17 */ u8        timer;        // Frame countdown timer
    /* 0x18 */ u8        pad18[3];
    /* 0x1B */ u8        spriteBank;   // Sprite graphics bank ID (0x4E, 0x6B, 0x8D, 0xB2, 0xB3)
    /* 0x1C */ EntAFlags flags;        // 32-bit OAM / render attribute bitfields
    /* 0x20 */ u8        animFlags;    // Animation control flags (0x30, 0x40, 0x80)
    /* 0x21 */ u8        animIndex;    // Active animation sequence index
    /* 0x22 */ u8        pad22[9];
    /* 0x2B */ u8        driftShift;   // Drift fixed-point shift (8)
    /* 0x2C */ u8        pad2C[6];
    /* 0x32 */ s16       pixelX;       // Screen X position (pixels)
    /* 0x34 */ u8        pad34[2];
    /* 0x36 */ s16       pixelY;       // Screen Y position (pixels)
    /* 0x38 */ u8        pad38[0x20];
    /* 0x58 */ EntAActor* follow;      // Target actor pointer for follower modes
    /* 0x5C */ u8        pad5C[2];
    /* 0x5E */ EntAB5e   flags5E;      // Secondary 2-bit mode field
    /* 0x5F */ u8        pad5F;
    /* 0x60 */ union {
        u16 zoomStep;                  // Affine zoom progress (0..0x12C, step +4)
        s16 zoomSigned;                // Signed view passed to affine scale helper
        u8  orbitAngle;                // 256-stepbradial angle index into sin/cos table
    };
};

enum EntAConstants {
    ENTA_ZOOM_MAX          = 0x12C, // Maximum affine zoom factor (300)
    ENTA_ZOOM_STEP         = 4,     // Per-frame zoom increment
    ENTA_HOLD_FRAMES       = 0x5A,  // 90-frame hold duration at peak Y=8
    ENTA_WRAP_MAX_X        = 0x140, // Right wrap threshold (320 px)
    ENTA_WRAP_RESET_X      = -0x80, // Left wrap reset coordinate (-128 px)
    ENTA_ORBIT_CENTER_X    = 0x80,  // Orbit center X (128 px, screen center)
    ENTA_ORBIT_CENTER_Y    = 0x6C,  // Orbit center Y (108 px)
    ENTA_COS_PHASE_OFFSET  = 0x40,  // +64 quarter-turn offset for cosine in 256-entry sin LUT
    ENTA_SFX_ORBIT_STEP    = 0x7E,  // Sound effect played during pre-orbit countdown
    ENTA_SFX_ORBIT_DISMISS = 0x200, // Sound effect played when orbiter is dismissed
};

typedef void (*EntAStateHandler)(void*);

extern "C" StageUiWork data_021349c0;
extern "C" s16 data_02115c78[];
extern "C" s16 data_02115c7c[];
extern "C" s16 g_entOfsT[];
extern "C" const u8 data_02115bdc[];
extern "C" const u8 data_02115bdf[];
extern "C" u16 g_frameCounter;
extern "C" EntAPos3 data_020da7c0;
extern "C" EntAPos3 data_020da7b8;
extern "C" EntAPos3 data_020da7b0;
extern "C" const s16 g_020d7e58[];

// Descriptive SDK/game names mapped to exact ROM symbol names for 100% link/objdiff compatibility
#define EntA_UpdateZoomIn      func_020694f4
#define EntA_WaitDismiss       func_0206959c
#define EntA_InitStaticBanner  func_020695c8
#define EntA_DispatchBanner    func_02069630
#define EntA_InitSlideBanner   func_0206964c
#define EntA_SlideBannerIn     func_020696a8
#define EntA_HoldSlideBanner   func_020696e0
#define EntA_SlideBannerOut    func_02069700
#define EntA_DispatchCloud     func_02069724
#define EntA_DispatchOrbiter   func_020697cc

#define Gfx_InitAffineTransform  func_0202b5d4
#define Gfx_SetAffineCenterScale func_0202b620
#define Gfx_ResetAffineTransform func_0202b598
#define Ent_StepHorizontalDrift  func_0204fd40
#define Sound_PlayMenuCue        func_02029b38

extern "C" void EntA_UpdateZoomIn(EntAActor* this_);
extern "C" void EntA_WaitDismiss(EntAActor* this_);
extern "C" void EntA_InitStaticBanner(EntAActor* this_);
extern "C" void EntA_DispatchBanner(void* self);
extern "C" void EntA_InitSlideBanner(EntAActor* this_);
extern "C" void EntA_SlideBannerIn(EntAActor* this_);
extern "C" void EntA_HoldSlideBanner(EntAActor* this_);
extern "C" void EntA_SlideBannerOut(EntAActor* this_);
extern "C" void EntA_DispatchCloud(void* self);
extern "C" void EntA_Enter(EntAActor* this_);
extern "C" void EntA_Clamp(EntAActor* this_);
extern "C" void EntA_DispatchOrbiter(void* self);
extern "C" void EntA_Place(EntAActor* this_);
extern "C" void EntA_Enter2(EntAActor* this_);
extern "C" void EntA_Tick(EntAActor* this_);
extern "C" void EntA_Load(EntAActor* this_);
extern "C" void EntA_Load2(EntAActor* this_);
extern "C" void EntA_Load3(EntAActor* this_);
extern "C" void EntA_Load4(EntAActor* this_);
extern "C" void EntA_Load5(EntAActor* this_);

extern "C" void Gfx_InitAffineTransform(int, int);
extern "C" void Gfx_SetAffineCenterScale(int, int, int);
extern "C" void Obj_SetTile(EntAActor*, int);
extern "C" void Pad_SetBlend(int, int);
extern "C" void Obj_Commit(EntAActor*);
extern "C" void a5_sound(int);
extern "C" void Gfx_ResetAffineTransform(void);
extern "C" void Ent_Free(EntAActor*);
extern "C" u32 Rand32(void);
extern "C" void Ent_StepHorizontalDrift(EntAActor*);
extern "C" void Sound_PlayMenuCue(int);

// rom: 0x20694f4 func_020694f4
// Drives the two-substate affine zoom-in sequence for the banner entity.
extern "C" void EntA_UpdateZoomIn(EntAActor* this_)
{
    Obj_Commit(this_);
    switch (this_->subState) {
    case 0:
        // Substate 0: initialize affine transform parameters and hardware blend
        Gfx_InitAffineTransform(0x1f, 0x3f);
        Gfx_SetAffineCenterScale(this_->pixelX, this_->pixelY, 0);
        this_->zoomStep = 0;
        Pad_SetBlend(2, 8);
        this_->subState++;
        return;
    case 1:
        // Substate 1: ramp affine scale by +4 per frame up to ENTA_ZOOM_MAX (300)
        if (this_->zoomStep < ENTA_ZOOM_MAX) {
            this_->zoomStep += ENTA_ZOOM_STEP;
            Gfx_SetAffineCenterScale(this_->pixelX, this_->pixelY, this_->zoomSigned);
            return;
        }
        this_->state++;
        this_->subState = 0;
        Gfx_ResetAffineTransform();
        return;
    }
}

// rom: 0x206959c func_0206959c
// Commits OAM state each frame and frees the entity once dismissPhase reaches 2.
extern "C" void EntA_WaitDismiss(EntAActor* this_)
{
    Obj_Commit(this_);
    if (data_021349c0.dismissPhase >= 2)
        Ent_Free(this_);
}

// rom: 0x20695c8 func_020695c8
// One-shot initializer placing a static banner from the variant coordinate table.
extern "C" void EntA_InitStaticBanner(EntAActor* this_)
{
    s16* p;
    if (this_->state != 0)
        return;
    this_->state++;
    this_->flags.objMode = 2;
    this_->flags.shape = 0;
    this_->flags.priority = 1;
    p = data_02115c78 + this_->variant * 3;
    this_->pixelX = p[0];
    this_->pixelY = p[1];
    this_->animIndex = p[2];
}

// rom: 0x2069630 func_02069630
// Primary state-table dispatcher for the sliding banner entity (state_handlers_02115c24).
extern "C" void EntA_DispatchBanner(void* self)
{
    ((EntAStateHandler*)state_handlers_02115c24)[((EntAActor*)self)->state](self);
}

// rom: 0x206964c func_0206964c
// State 0: loads initial coordinates and animation for the vertical slide-in banner.
extern "C" void EntA_InitSlideBanner(EntAActor* this_)
{
    s16* p;
    this_->state++;
    this_->flags.shape = 0;
    this_->flags.priority = 0;
    this_->flags.objMode = 2;
    p = data_02115c78 + this_->variant * 3;
    this_->pixelX = p[0];
    this_->pixelY = p[1];
    this_->animIndex = p[2];
}

// rom: 0x20696a8 func_020696a8
// State 1: slides banner downward (+4 px/frame) until reaching Y = 8, then arms 90-frame hold timer.
extern "C" void EntA_SlideBannerIn(EntAActor* this_)
{
    this_->pixelY += 4;
    if (this_->pixelY < 8)
        return;
    this_->pixelY = 8;
    this_->state++;
    this_->timer = ENTA_HOLD_FRAMES;
}

// rom: 0x20696e0 func_020696e0
// State 2: holds banner on screen until countdown timer reaches zero.
extern "C" void EntA_HoldSlideBanner(EntAActor* this_)
{
    if (--this_->timer == 0)
        this_->state++;
}

// rom: 0x2069700 func_02069700
// State 3: slides banner upward (-4 px/frame) and frees the entity once off-screen (Y < -32).
extern "C" void EntA_SlideBannerOut(EntAActor* this_)
{
    this_->pixelY -= 4;
    if (this_->pixelY < -0x20)
        Ent_Free(this_);
}

// rom: 0x2069724 func_02069724
// State-table dispatcher for the drifting background cloud/layer entity (state_handlers_02115be8).
extern "C" void EntA_DispatchCloud(void* self)
{
    ((EntAStateHandler*)state_handlers_02115be8)[((EntAActor*)self)->state](self);
}

// rom: 0x2069740 EntA_Enter
// State 0: initializes randomized horizontal drift speed and back-priority OAM attributes.
extern "C" void EntA_Enter(EntAActor* this_)
{
    this_->state++;
    this_->flags.objMode = 2;
    this_->flags.shape = 3;
    this_->flags.priority = 3;
    this_->driftShift = 8;
    this_->driftSpeed = (Rand32() & 0x3f) + 0x40;
    this_->animIndex = data_02115c7c[this_->variant * 3];
}

// rom: 0x20697ac EntA_Clamp
// State 1: advances horizontal drift and wraps X from +320 back to -128.
extern "C" void EntA_Clamp(EntAActor* this_)
{
    Ent_StepHorizontalDrift(this_);
    if (this_->pixelX > ENTA_WRAP_MAX_X)
        this_->pixelX = ENTA_WRAP_RESET_X;
}

// rom: 0x20697cc func_020697cc
// State-table dispatcher for the orbiting emblem entity (state_handlers_02115bf0).
extern "C" void EntA_DispatchOrbiter(void* self)
{
    ((EntAStateHandler*)state_handlers_02115bf0)[((EntAActor*)self)->state](self);
}

// rom: 0x20697e8 EntA_Place
// Computes circular orbit screen coordinates around (128, 108) using the 256-entry sin/cos LUT.
extern "C" void EntA_Place(EntAActor* this_)
{
    u8 angle = this_->orbitAngle;
    u8 radius = data_021349c0.orbitRadius;
    this_->pixelX = ((radius * g_020d7e58[angle + ENTA_COS_PHASE_OFFSET]) >> 8) + ENTA_ORBIT_CENTER_X;
    this_->pixelY = ((radius * g_020d7e58[angle]) >> 8) + ENTA_ORBIT_CENTER_Y;
}

// rom: 0x206983c EntA_Enter2
// State 0: configures orbiting emblem palette, staggered delay timer, and initial phase angle.
extern "C" void EntA_Enter2(EntAActor* this_)
{
    this_->state++;
    this_->spriteBank = 0x8d;
    this_->animIndex = data_02115bdc[this_->slotIndex];
    this_->animFlags = 0x30;
    this_->flags.objMode = 2;
    this_->flags.shape = 0;
    this_->flags.priority = 0;
    this_->flags.gfxLayer = 2;
    switch (data_021349c0.gameVariant) {
    case 0:
        this_->flags.palette = 0xb;
        break;
    case 1:
        Sound_PlayMenuCue(0x24);
        this_->flags.palette = data_02115bdf[this_->slotIndex] + 0xb;
        break;
    case 2:
        this_->flags.palette = 0xc;
        break;
    }
    this_->timer = this_->slotIndex * 0x15 + 0x3c;
    this_->orbitAngle = 0x6a - this_->slotIndex * 0x2a;
    EntA_Place(this_);
}

// rom: 0x2069930 EntA_Tick
// State 1: counts down pre-orbit timer, then advances orbit angle by orbitAngularV each frame.
extern "C" void EntA_Tick(EntAActor* this_)
{
    if (data_021349c0.dismissPhase >= 2) {
        a5_sound(ENTA_SFX_ORBIT_DISMISS);
        Ent_Free(this_);
        return;
    }
    if (this_->timer != 0) {
        this_->timer--;
        if (this_->slotIndex == 0)
            a5_sound(ENTA_SFX_ORBIT_STEP);
        return;
    }
    this_->orbitAngle += data_021349c0.orbitAngularV;
    EntA_Place(this_);
}

// rom: 0x20699a4 EntA_Load
extern "C" void EntA_Load(EntAActor* this_)
{
    if (this_->state == 0) {
        s16* p;
        this_->state++;
        this_->flags.shape = 0;
        this_->flags.priority = 0;
        this_->flags.objMode = 2;
        this_->flags.palette = 5;
        p = data_02115c78 + this_->variant * 3;
        this_->pixelX = p[0];
        this_->pixelY = p[1];
        Obj_SetTile(this_, 2);
    }
    Obj_Commit(this_);
    if (data_021349c0.dismissPhase >= 1)
        Ent_Free(this_);
}

// rom: 0x2069a38 EntA_Load2
extern "C" void EntA_Load2(EntAActor* this_)
{
    if (this_->state == 0) {
        s16* p;
        this_->state++;
        this_->spriteBank = 0x6b;
        this_->animFlags = 0x40;
        this_->flags.shape = 0;
        this_->flags.priority = 0;
        this_->flags.objMode = 2;
        this_->flags.gfxLayer = 2;
        this_->flags.palette = 5;
        p = data_02115c78 + this_->variant * 3;
        this_->pixelX = p[0];
        this_->pixelY = p[1];
        Obj_SetTile(this_, 0);
    }
    Obj_Commit(this_);
    if (data_021349c0.dismissPhase >= 1)
        Ent_Free(this_);
}

// rom: 0x2069ae4 EntA_Load3
extern "C" void EntA_Load3(EntAActor* this_)
{
    if (this_->state == 0) {
        s16* p;
        this_->state++;
        this_->flags5E.lo = 3;
        this_->spriteBank = 0x4e;
        this_->animFlags = 0x80;
        this_->flags.shape = 0;
        this_->flags.priority = 0;
        this_->flags.gfxLayer = 3;
        this_->flags.palette = 1;
        p = data_02115c78 + this_->variant * 3;
        this_->pixelX = p[0];
        this_->pixelY = p[1];
    }
    this_->flags.objMode = (g_frameCounter & 0x10) ? 2 : 0;
    if (data_021349c0.dismissPhase >= 1)
        Ent_Free(this_);
}

// rom: 0x2069bac EntA_Load4
extern "C" void EntA_Load4(EntAActor* this_)
{
    if (this_->state == 0) {
        this_->state++;
        this_->flags.shape = 0;
        this_->flags.priority = 0;
        this_->flags.objMode = 2;
        this_->pixelX = 8;
        this_->pixelY = 0xa0;
    }
    this_->spriteBank = 0xb2;
    this_->flags.palette = 8;
    if (data_021349c0.dismissPhase >= 1)
        Ent_Free(this_);
}

// rom: 0x2069c20 EntA_Load5
// Copies the three 6-byte EntAPos3 lookup vectors onto the local stack frame and
// positions/highlights the active variant's slot icon.
extern "C" void EntA_Load5(EntAActor* this_)
{
    EntAPos3 x = data_020da7c0;
    EntAPos3 y = data_020da7b8;
    EntAPos3 t = data_020da7b0;
    if (this_->state == 0) {
        this_->state++;
        this_->flags.shape = 0;
        this_->flags.priority = 0;
        this_->flags.objMode = 2;
        this_->pixelX = x.v[this_->slotIndex] + 8;
        this_->pixelY = y.v[this_->slotIndex] + 0x10;
        Obj_SetTile(this_, (u8)t.v[this_->slotIndex]);
    }
    this_->spriteBank = 0xb3;
    this_->flags.palette = 6;
    this_->flags.objMode = (data_021349c0.gameVariant == this_->slotIndex) ? 2 : 0;
    Obj_Commit(this_);
    if (data_021349c0.dismissPhase >= 1)
        Ent_Free(this_);
}
