// Slice 16 b1: 0x020AD710..0x020AD954 -- the scene object's teardown and per-frame update.
// The loaders, OAM measurer, enter pass and sub-BG initialiser that used to share this file sit
// outside the carved extent; they live in src/regions/w7_s16_b1_x.cpp.
#define EXTERN_C_DECL extern "C"

#include "a3_class_02124b80.h"
#include "../region.h"

// The scene object at 0x0217E6F0.  It opens with a LayerNode header (childCount at +0x2C
// is what the update pass's virtual dispatch indexes with), then the 96 list-item records.
struct SceneEntry {
    u8    pad0[2];
    u8    id;         // +0x02  the four "special row" markers the enter pass stamps
    u8    pad1[0x2D];
    s32   cursorX;    // +0x30  the OAM cursors the update pass publishes each frame
    s32   cursorY;    // +0x34
    u8    pad2[0x10];
    u16   anim;       // +0x48  the cell-animation index NNS_G2dInitCellAnimation is given
    u16   pad3;
    void* animCtx;    // +0x4C
    u32   bank;       // +0x50
    void* cell;       // +0x54
};

// One of the 0x20-byte gfx slots the scene owns.  Four heap blocks each, paired
// (raw buffer, parsed view) at 8-byte stride -- the same layout 0x020AC7DC fills.
struct FreeSlot {
    void* p0;
    u32  pad0;
    void* p1;
    u32  pad1;
    void* p2;
    u32  pad2;
    void* p3;
    u32  pad3[1];
};

struct SceneWork : LayerNode {
    u8         pad0[0x403];
    void*      f430;          // +0x430
    void*      f434;          // the two manager singletons the enter pass builds
    void*      f438;
    SceneEntry entry[96];    // +0x43C, stride 0x58
    u8         liveCount;    // +0x253C
    u8         pad1[1];
    u8         pending;      // +0x253E  a pending "play sound %d" request
    u8         pad2[1];
    u32        handle0;      // +0x2540  the OAM work blob (0x0217A23C)
    void*      handle1;      // +0x2544
    u8         pad3[0x64];   // +0x2548 the packed gfx block
    FreeSlot   slotsA[4];    // +0x25AC
    FreeSlot   slotsB[4];    // +0x262C
    void*      f26ac;
    void*      f26b0;
    void*      f26b4;
};

// The update pass writes four 8-byte cursor slots at +0x30D8 of the sub-engine OAM work buffer
// g_sub (0x0217A23C).  Going through the symbol keeps mwcc from folding the base into the offsets.
extern "C" unsigned char g_sub[0x4000];

// Callees, under their dsd symbol names.
EXTERN_C_DECL void _Z16Scene7_ClearAnimP9SceneWork(SceneWork* scene);   // 0x020AD954
EXTERN_C_DECL void func_020827a8(int id);         // 0x020827A8
EXTERN_C_DECL void func_020acc2c(SceneEntry* e);  // 0x020ACC2C
extern void Main_Free(void* p);                   // 0x0208E188 _Z9Main_FreePv
EXTERN_C_DECL void Obj_Free(int slot);            // 0x0209D690
EXTERN_C_DECL void Obj_FreeGfx(void* p);          // 0x0209D714
extern void Subtask_ClearSlotUsed(void);          // 0x0209BEE4 _Z21Subtask_ClearSlotUsedv
EXTERN_C_DECL void func_020ad87c(SceneWork* scene);

// rom: 0x020ad710 func_020ad710 (Scene7_Teardown)
EXTERN_C_DECL void func_020ad710(SceneWork* scene) {
    u8* gfx = (u8*)scene->handle0;
    if (scene->handle1 != 0) {
        Main_Free(scene->handle1);
        scene->handle1 = 0;
    }
    Obj_FreeGfx(gfx + 0x1C);
    Obj_FreeGfx((u8*)scene + 0x2548);
    if (scene->f26ac != 0) {
        Main_Free(scene->f26ac);
        scene->f26ac = 0;
    }
    if (scene->f26b0 != 0) {
        Main_Free(scene->f26b0);
        scene->f26b0 = 0;
    }
    if (scene->f26b4 != 0) {
        Main_Free(scene->f26b4);
        scene->f26b4 = 0;
    }
    for (u32 i = 0; i < 4; i++) {
        Obj_Free((int)i);
        FreeSlot* a = &scene->slotsA[i];
        if (a->p0 != 0) { Main_Free(a->p0); a->p0 = 0; }
        if (a->p1 != 0) { Main_Free(a->p1); a->p1 = 0; }
        if (a->p2 != 0) { Main_Free(a->p2); a->p2 = 0; }
        if (a->p3 != 0) { Main_Free(a->p3); a->p3 = 0; }
        FreeSlot* b = &scene->slotsB[i];
        if (b->p0 != 0) { Main_Free(b->p0); b->p0 = 0; }
        if (b->p1 != 0) { Main_Free(b->p1); b->p1 = 0; }
        if (b->p2 != 0) { Main_Free(b->p2); b->p2 = 0; }
        if (b->p3 != 0) { Main_Free(b->p3); b->p3 = 0; }
    }
    Subtask_ClearSlotUsed();
}

// rom: 0x020ad87c func_020ad87c (Scene7_Update)
EXTERN_C_DECL void func_020ad87c(SceneWork* scene)
{
    _Z16Scene7_ClearAnimP9SceneWork(scene);
    if (scene->pending != 0) {
        func_020827a8(scene->pending & 0x7f);
        scene->pending = 0;
        return;
    }
    ((LayerNode*)scene->child[scene->childCount])->vf01();
    u32 i;
    for (i = 0; i < 4; i++) {
        SceneEntry* e = &scene->entry[(u8)(i + 0x36)];
        ((s32*)g_sub)[0x30d8 / 4 + i * 2] = e->cursorX >> 12;
        ((s32*)g_sub)[0x30dc / 4 + i * 2] = e->cursorY >> 12;
    }
    for (i = 0; i < scene->liveCount; i++)
        func_020acc2c(&scene->entry[i]);
}
