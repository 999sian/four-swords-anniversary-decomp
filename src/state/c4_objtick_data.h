#pragma once
#include "c4_objtick.h"
// Field_ObjTick's base icon position (0x020DED84), read-only: the file's own declaration of the
// symbol is an untyped stub, so the typed const view lives in a namespace of its own.
namespace objtick { extern "C" const ObjTickPos data_020ded84; }
// The resting position of the base icon, returned by value.
static inline ObjTickPos ObjTick_BasePos(void) { return objtick::data_020ded84; }
// Fill player `i`'s 0x1c x 4 panel strip in `buf` with palette `pal`.
extern "C" s32 g_rowStride;
extern "C" void func_0209b508(void* a, s32 b, s32 c, s32 d, s32 e, s32 f);
static inline void ObjTick_FillPanel(void* buf, s32 i, s32 pal)
{
    ::func_0209b508(buf, 2, i * g_rowStride + 4, 0x1c, 4, pal);
}
// Park pool cell `idx` (narrowed to a byte here) at (x, y), 20.12 fixed.
static inline void ObjTick_PlaceCellAt(u8** work, s32 idx, s32 x, s32 y)
{
    OBJTICK_SCENE->pool[(u8)idx].f28 = 0;
    OBJTICK_SCENE->pool[(u8)idx].x = x;
    OBJTICK_SCENE->pool[(u8)idx].y = y;
    func_020ac8b4(*work + 0x3e0, 0x10, &OBJTICK_SCENE->pool[(u8)idx]);
}
// The four pane descriptors (g_dl + 0xEB0).
extern "C" ObjTickPane g_0217D0EC[];
// The scene manager as Field_ObjTick's bank refresh names it (the same object as g_sceneMgr).
namespace objtick { extern "C" SceneManager g_sceneMgr; }
// The scene manager as plain bytes: mwccarm may then move its loads past stores to other objects,
// while still reading the scene pointer again after each of them.
namespace objtick_bytes { extern "C" u8 g_sceneMgr[]; }
// The panel row stride seen the same way.
namespace objtick_bytes { extern "C" u8 g_rowStride[]; }
#define OBJTICK_ROW_STRIDE (*(s32*)objtick_bytes::g_rowStride)
#define OBJTICK_SCENE_PTR (*(u8**)(objtick_bytes::g_sceneMgr + 4))
#define OBJTICK_POOL (((ObjTickScene*)OBJTICK_SCENE_PTR)->pool)
// ObjTick_PlaceCell and ObjTick_MoveCell through that view.
static inline void ObjTick_ParkCell(u8** work, u8 idx, s32 x, s32 y)
{
    OBJTICK_POOL[idx].f28 = 0;
    OBJTICK_POOL[idx].x = x;
    OBJTICK_POOL[idx].y = y;
    func_020ac8b4(*work + 0x3e0, 0x10, &OBJTICK_POOL[idx]);
}
static inline void ObjTick_ShiftCell(u8** work, u8 idx, s32 x, s32 y)
{
    ObjTickCell* cell = &OBJTICK_POOL[idx];
    cell->x = x;
    cell->y = y;
    func_020ac8b4(*work + 0x3e0, 0x10, &OBJTICK_POOL[idx]);
}
// The display-list builders return the number of OAM records they wrote; the file's own
// declarations are untyped stubs, so the typed views live here.
namespace objtick {
extern "C" int Dl_MakeCmd(...);
extern "C" int Dl_MakeCmdEx(...);
extern "C" int Dl_MakeCmd80(...);
// The panel cell writer as Field_ObjTick calls it: unprototyped, so its last (stack) argument is
// evaluated first, as the ROM does.
extern "C" void func_0209b508(...);
}
