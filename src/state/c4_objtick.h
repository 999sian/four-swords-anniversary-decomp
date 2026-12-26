#pragma once
extern "C" u8 g_sub[];
extern "C" void NNS_G2dEntryOamManagerOam(...);
// Field_ObjTick (0x020B4150) views: its argument, the four pane descriptors at g_dl+0xEB0 and the
// cell-object fields of the 0x58-byte scene pool records it positions.
struct ObjTickCfg {
    s32 screen;                // +0x00  2 = the screen with the side icons
    s8  kind[4];               // +0x04  per-player panel kind (0 panel, 1 wide, 2 cleared)
    s8  size[4];               // +0x08  per-player icon size/cell base
    s8  alt[4];                // +0x0c  per-player alternate cell flag
    s8  extra[4];              // +0x10  per-player panel palette
    s16 x;                     // +0x14  horizontal slide
};
struct ObjTickPane {           // 24-byte pane descriptor (C0Pane in c0_helpers.cpp)
    s32 dst;                   // +0x00  x, 20.12 fixed
    s32 off;                   // +0x04
    u32 unk8;
    u32 stateIndex;
    u32 frame;                 // +0x10
    u32 pulse;                 // +0x14
};
struct ObjTickCell {           // 0x58-byte scene pool record, cell-object view
    u8  pad0[0x28];
    s32 f28;                   // +0x28
    u8  pad2c[4];
    s32 x;                     // +0x30  20.12 fixed
    s32 y;                     // +0x34  20.12 fixed
    u8  pad38[0x20];
};
struct ObjTickPos { s32 x, y; };
struct ObjTickScene { u8 pad0[0x34]; ObjTickCell* pool; };
namespace objtick { extern "C" SceneManager g_sceneMgr; }
#define OBJTICK_SCENE ((ObjTickScene*)objtick::g_sceneMgr.scene)
extern "C" void func_020ac8b4(void* c, u32 b, void* a);

// Park pool cell `idx` at (x, y) (20.12 fixed) and hand it to the OAM builder.
static inline void ObjTick_PlaceCell(u8** work, u8 idx, s32 x, s32 y)
{
    OBJTICK_SCENE->pool[idx].f28 = 0;
    OBJTICK_SCENE->pool[idx].x = x;
    OBJTICK_SCENE->pool[idx].y = y;
    func_020ac8b4(*work + 0x3e0, 0x10, &OBJTICK_SCENE->pool[idx]);
}
// Move pool cell `idx` to (x, y) (20.12 fixed) and hand it to the OAM builder.
static inline void ObjTick_MoveCell(u8** work, u8 idx, s32 x, s32 y)
{
    ObjTickCell* cell = &OBJTICK_SCENE->pool[idx];
    cell->x = x;
    cell->y = y;
    func_020ac8b4(*work + 0x3e0, 0x10, &OBJTICK_SCENE->pool[idx]);
}

// Park the two side cells of player `i` (pool cells i+6 and i+10) at row `y`, `dx` pixels left of
// their resting place.
static inline void ObjTick_PlaceSideCells(u8** work, const ObjTickCfg* cfg, s32 i, s32 dx, s32 y)
{
    ObjTick_PlaceCell(work, i + 6, (cfg->x + 0x70 - dx) << 12, y);
    ObjTick_PlaceCell(work, i + 10, (cfg->x + 0x78 - dx) << 12, y);
}

// Queue `*count` OAM records built at work+0x3E0 and advance the work area's OAM count.
static inline void ObjTick_EmitOam(u8** work, const int* count)
{
    NNS_G2dEntryOamManagerOam(g_sub, *work + 0x3e0, (u16)*count);
    *(s32*)(*work + 0x460) += *count;
}
// The same, for a count handed over as a value (bound to a temporary).
static inline void ObjTick_EmitOamRef(u8** work, const int& count)
{
    NNS_G2dEntryOamManagerOam(g_sub, *work + 0x3e0, (u16)count);
    *(s32*)(*work + 0x460) += count;
}
// Refresh both sub-task banks from their templates (the head of Field_ResetSlots).
extern "C" void Mem_Copy(const void* src, void* dst, u32 n);
static inline void ObjTick_CopyBanks(void)
{
    Mem_Copy(*(u8**)(g_sub + 0xb0) + 0xc, *(u8**)((u8*)g_sceneMgr.scene + 0xb0), 0x600);
    Mem_Copy(*(u8**)(g_sub + 0xd0) + 0xc, *(u8**)((u8*)g_sceneMgr.scene + 0xb4), 0x600);
}
