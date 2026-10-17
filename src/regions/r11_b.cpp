// Region R11-B - the carve gap 0x02041c50..0x02041edc, immediately past the a14_ent unit
// (which stops at 0x02041c00) and just short of the next delink unit, s05_b3, at 0x02041edc+1.
//
// Three more methods of the same 0x80-byte object a14_ent.h describes: the pinching tail of the
// shrink animation, the per-frame partner re-parent, and the ground-tile probe.  The object
// layout and the shared globals are the a14 ones, so this unit reuses that header rather than
// declaring a second, subtly different copy of the same struct.
#define EXTERN_C_DECL extern "C"

#include "a14_ent.h"

extern "C" void MapTileAt2(...);

extern "C" void F_02076858(...);

extern "C" void Ent_RecalcBox(...);

extern "C" void Ent_ClearCells(...);

extern "C" void Win_Apply(...);
extern "C" void SDK_02085d34(...);

extern "C" void Obj_Commit(...);
extern "C" void Ent_Free(...);

// --- callees outside the block -------------------------------------------------------------
EXTERN_C_DECL void  func_0205063c(u16* win, Ent* e);          // 0x0205063C
EXTERN_C_DECL void  func_02085980(Ent* e);                     // 0x02085980 (thumb)
EXTERN_C_DECL void  func_0205031c(Ent* e);                     // 0x0205031C
EXTERN_C_DECL void  func_02085d34(Ent* e);                     // 0x02085D34 (thumb)
EXTERN_C_DECL void  func_0204be88(Ent* e);                     // 0x0204BE88
EXTERN_C_DECL void  func_020421f8(Ent* e);                     // 0x020421F8
EXTERN_C_DECL u32   func_02083ca8(u16 cell, u16 layer);       // 0x02083CA8 (thumb)
EXTERN_C_DECL u32   func_02076858(u32 a, u32 b, u32 c);       // 0x02076858
EXTERN_C_DECL void  func_02021c28(u32 a, u32 b, u32 c);       // 0x02021C28

// The per-type minimum size, reached through a flat u16 view of the same table a14_ent.h
// declares as {u16 w; u16 h}[].  The ROM indexes the .h member as (type*2 + 1) * 2 rather than
// type*4 + 2, which is the element-index-then-scale form a u16 pointer produces, so the pointer
// form is the one that reproduces it.
#define g_sz ((const u16*)g_entSize)

// The "commit the draw rectangle" tail shared with a14_ent.cpp.  Both units spell it out rather
// than sharing a header, because it is a static inline in each and never crosses a link.
static inline void Ent_commit(Ent* e) {
    g_win[0] = e->w;
    g_win[1] = e->h;
    g_win[2] = 0;
    func_0205063c(g_win, e);
}


#define ENT_COPY_XY(dst, src)                                 \
    do {                                                      \
        *(volatile s16*)&(dst)->x = *(volatile s16*)&(src)->x; \
        *(volatile s16*)&(dst)->y = *(volatile s16*)&(src)->y; \
    } while (0)


