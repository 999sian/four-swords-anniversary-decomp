// Region A14 - cluster 0x0204138c..0x0204370c.  See a14_ent.h for the object layout.
//
// The block is one entity's method set: a 6-entry state dispatch (g_entState) drives a small
// state machine whose states all funnel through the shared "commit the draw rectangle" tail
// (write g_win, call func_0205063c) and then func_02085980.
#define EXTERN_C_DECL extern "C"

#include "a14_ent.h"
#include "../region.h"

extern "C" const u8 En_flags[];
// The u16-per-type flag table a14_ent.h calls g_entFlags (0x0212C584); the linker knows it as this.
extern "C" const u16 g_kindflag_0212c584[];

extern "C" const u16 data_020d3486[];

extern "C" const s8 data_020d346f[];

extern "C" void Obj_Commit(...);

extern "C" void Ent_ClearCells(...);
extern "C" void Ent_Free(...);
extern "C" void Ent_RecalcBox(Ent* e);

extern "C" void Func_02085cf8(...);

extern "C" void Win_Apply(u16* win, Ent* e);

extern "C" void Ent_Attach(...);

extern "C" void Ent_LandTest(Ent* e);

extern "C" void L_02085f98(...);

extern "C" void Ent_Abort(...);

extern "C" s32 Ent_InheritDir(Ent* e, Ent* n);

extern "C" void Obj_SetTile(Ent* e, u32 a);

// --- callees outside the block -------------------------------------------------------------
EXTERN_C_DECL void* Ent_AllocRaw(void* p, u32 n, u32 a); // 0x02084F98 (thumb)
EXTERN_C_DECL u32   GetGlobalContext(void);                  // 0x0208DA4C
u32 Game_IsBusy(void); // 0x0208DE54
EXTERN_C_DECL u8* WmManager_instance(void); // 0x02093B5C
EXTERN_C_DECL void  func_02085980(Ent* e);                   // 0x02085980 (thumb)
EXTERN_C_DECL void  func_02085f98(Ent* e, u32 a);            // 0x02085F98 (thumb)
EXTERN_C_DECL void SDK_02085d34(Ent* e); // 0x02085D34 (thumb)
EXTERN_C_DECL void  func_02085cf8(Ent* e);                   // 0x02085CF8 (thumb)
EXTERN_C_DECL u32   MapTileAt(u16 cell, u16 layer);          // 0x02083D4C (thumb)
EXTERN_C_DECL u32 MapTileAt2(u16 cell, u16 layer); // 0x02083CA8 (thumb)
EXTERN_C_DECL u16 g_0212c648[];  // scroll origin block; +0x18/+0x1a = x/y
EXTERN_C_DECL u32 g_fade_021348cc;
EXTERN_C_DECL void  func_0205063c(u16* win, Ent* e);         // 0x0205063C
EXTERN_C_DECL void  func_020410e4(Ent* e);                   // 0x020410E4
EXTERN_C_DECL void  func_020421f8(Ent* e);                   // 0x020421F8
EXTERN_C_DECL void  func_0204be88(Ent* e);                   // 0x0204BE88
EXTERN_C_DECL void  func_02042044(Ent* e);                   // 0x02042044
EXTERN_C_DECL u32   F_02076858(u32 a, u32 b, u32 c);      // 0x02076858
EXTERN_C_DECL void  func_02021c28(u32 a, u32 b, u32 c);      // 0x02021C28

// The "commit the draw rectangle" tail shared by most state functions.
static inline void Ent_commit(Ent* e) {
    g_win[0] = e->w;
    g_win[1] = e->h;
    g_win[2] = 0;
    func_0205063c(g_win, e);
}

// rom: 0x0204138c Ent_tick
void Ent_tick(Ent* e) {
    s32 v = (s32)e->timer - 1;
    e->timer = (u8)v;
    if (v & 0xff) return;
    e->state = 1;
    e->facing = 0x100;
    *(u16*)&e->pad7a[0] = 60;
}

// rom: 0x020413bc Ent_alloc
extern "C" Ent* Ent_alloc(Ent* e)
{
    Ent* p = (Ent*)Ent_AllocRaw(e, 0x68, 0x40);
    if (!p)
        return 0;
    GetGlobalContext();
    if (!Game_IsBusy()) {
        if (p != En_fxTable[WmManager_instance()[0]].inst)
            return 0;
        if (g_fade_021348cc)
            return 0;
    }
    struct EnFlagSlot { u16 flags; };
    if (((EnFlagSlot*)(En_flags + p->type * 0x94))->flags & 0x1091)
        return 0;
    return p;
}

// rom: 0x02041458 Ent_spawnAt
extern "C" void Ent_spawnAt(Ent* e, Ent* n)
{
    s32 v;
    u8 t;
    e->state = 4;
    e->timer = 8;
    e->next = n;
    v = Ent_InheritDir(e, n);
    t = (u8)((v & 0xff) >> 3);
    e->tileAlt = (u8)v;
    e->tile = t;
    Obj_SetTile(e, e->tile);
}

// rom: 0x02041498 Ent_cornerFree
// The four arms pick the two opposite corners of the hit box to probe.  Both are then turned
// into map cells and tested; the function is true only when neither cell is solid.  The corners
// are u16 because the ROM truncates them with lsr/lsr #16 rather than sign-extending.
bool Ent_cornerFree(Ent* e, int sel)
{
    u16 x0, y0, x1, y1;
    switch (sel >> 3) {
    case 0:
        x0 = e->x + ((u8*)e->anchor)[4];
        x1 = e->x - ((u8*)e->anchor)[4];
        y0 = y1 = e->y - ((u8*)e->anchor)[5];
        break;
    case 1:
        x0 = x1 = e->x + ((u8*)e->anchor)[2];
        y0 = e->y - ((u8*)e->anchor)[3];
        y1 = e->y + ((u8*)e->anchor)[3];
        break;
    case 2:
        x0 = e->x + ((u8*)e->anchor)[4];
        x1 = e->x - ((u8*)e->anchor)[4];
        y0 = y1 = e->y + ((u8*)e->anchor)[5];
        break;
    case 3:
        x0 = x1 = e->x - ((u8*)e->anchor)[2];
        y0 = e->y - ((u8*)e->anchor)[3];
        y1 = e->y + ((u8*)e->anchor)[3];
        break;
    }
    if (MapTileAt(((x0 - g_0212c648[0xc]) >> 4) | (((y0 - g_0212c648[0xd]) >> 4) << 6), e->layer) != 0
        || MapTileAt(((x1 - g_0212c648[0xc]) >> 4) | (((y1 - g_0212c648[0xd]) >> 4) << 6), e->layer) != 0)
        return false;
    return true;
}

// rom: 0x020415f4 Ent_state4
extern "C" u32 Ent_state4(Ent* e)
{
    Ent* next = e->next;
    if ((g_kindflag_0212c584[next->type] & 0x1000) != 0 || next->flags45 == 0) {
        Ent_Abort(e);
        return 0;
    }

    if ((u16)(e->x - next->x + 0x14) <= 0x28
        && (u16)(e->y - next->y + 0x14) <= 0x28)
        return 1;

    if (e->which != 0) {
        s32 dir = Ent_InheritDir(e, next);
        if (((e->slot - dir + 8) & 0x1f) > 0x10) {
            // requested slot is more than a quarter turn off: face the partner directly
            e->which = 0;
            e->cooldown = 8;
            e->tileAlt = (dir + 4) & 0x18;
            e->tile = e->tileAlt >> 3;
            Obj_SetTile(e, e->tile);
        } else if (Ent_cornerFree(e, e->slot)) {
            e->which = 0;
            e->cooldown = 8;
            e->tileAlt = e->slot;
            e->tile = e->tileAlt >> 3;
            Obj_SetTile(e, e->tile);
        } else {
            e->hold--;
            if (e->hold == 0)
                e->state = 1;
        }
    } else if (e->cooldown != 0) {
        e->cooldown--;
    } else {
        e->cooldown = 8;
        s32 tileAlt = (Ent_InheritDir(e, e->next) + 4) & 0x18;
        s32 tile = tileAlt >> 3;
        e->tileAlt = tileAlt;
        if (tile != e->tile) {
            e->tile = tile;
            Obj_SetTile(e, e->tile);
        }
    }
    return 0;
}

// rom: 0x02041774 Ent_pushAnim
extern "C" void Ent_pushAnim(Ent* e) {
    if (!e->prev) return;
    Ent_RecalcBox(e);
    if ((e->anim & 7) == 0) {
        e->prev->flags3c &= 0x7f;
        return;
    }
    e->prev->flags3c |= 0x80;
    e->prev->anchor = (void*)g_entBox[(e->anim & 7) + e->tile * 5 - 1];
}

// rom: 0x020417e8 Ent_update
struct EntAttr { u32 lo : 8; u32 b8 : 2; u32 hi : 22; };
void Ent_update(Ent* e)
{
    if (e->follow) {
        Ent* r = e->room;
        if (((u8*)r)[0x7f] & 1) {
            e->state = 6;
            e->timer = 0x1e;
            ((EntAttr*)&e->attr)->b8 |= 2;
            e->w = 0xf0;
            e->h = 0x120;
            ((u8*)r)[0x7f] &= ~1;
        }
    }
    g_entState[e->state](e);
    if (e->type != 2)
        return;
    Ent_Attach(e);
    Ent_LandTest(e);
    e->life--;
    if (e->life)
        return;
    e->life = 0x1e;
    L_02085f98(e, 0x59);
}

// rom: 0x020418bc Ent_state1
void Ent_state1(Ent* e)
{
    e->state = 1;
    e->attr = (e->attr & ~3) | 1;
    e->halfw = 2 - e->type;
    e->v38.h.depth = g_entOfs[e->type];
    e->life = 0x1e;
    switch (e->type) {
    case 0:
        e->attr = (((e->attr & ~0xc000) | 0x4000) & ~0xc0000000) | 0x40000000;
        break;
    case 1:
        e->blend = (e->blend & ~3) | 3;
        break;
    }
    Ent_ClearCells(e);
    Obj_SetTile(e, 0);
    Func_02085cf8(e);
    e->w = 0x800;
    e->h = 0x600;
    g_win[0] = e->w;
    g_win[1] = e->h;
    g_win[2] = 0;
    Win_Apply(g_win, e);
}

// rom: 0x0204198c Ent_grow
void Ent_grow(Ent* e)
{
    u8 done = 0;
    e->w -= 0x18;
    e->h -= 0x10;
    if (e->w <= ((u16*)g_entSize)[e->type * 2]) {
        e->w = ((u16*)g_entSize)[e->type * 2];
        done = 1;
    }
    if (e->h <= ((u16*)g_entSize)[e->type * 2 + 1]) {
        e->h = ((u16*)g_entSize)[e->type * 2 + 1];
        if (done)
            e->state = 2;
    }
    g_win[0] = e->w;
    g_win[1] = e->h;
    g_win[2] = 0;
    Win_Apply(g_win, e);
    Obj_Commit(e);
}

// rom: 0x02041a3c Ent_place
void Ent_place(Ent* e)
{
    Ent* r = e->room;
    u16 ox, oy;
    if (r->flags7d == 1) {
        e->state = 3;
        return;
    }
    ox = *(u16*)&e->x;
    oy = *(u16*)&e->y;
    if (e->follow) {
        e->x = r->x;
        e->y = r->y;
    } else {
        u8* m = (u8*)e + 0x78;
        u32 k = (g_entTick + 1) & 7;
        e->x = e->x + (s16)((m[k] & 0xf) - 8);
        e->y = e->y + (s16)(((m[k] & 0xf0) >> 4) - 8);
    }
    if (e->prev)
        ((u8*)e->prev + (g_entTick & 7))[0x78] = ((e->x - ox + 8) & 0xf) | (((e->y - oy + 8) & 0xf) << 4);
    Obj_Commit(e);
}

// rom: 0x02041b18 Ent_shrink
void Ent_shrink(Ent* e)
{
    u8 n = 0;
    s8 o;
    e->w += 8;
    e->h -= 8;
    if (e->w >= data_020d3486[e->type * 2]) {
        e->w = data_020d3486[e->type * 2];
        n++;
    }
    if (e->h <= data_020d3486[e->type * 2 + 1]) {
        e->h = data_020d3486[e->type * 2 + 1];
        n++;
    }
    e->v38.spin -= 0x8000;
    o = data_020d346f[e->type];
    if (o >= e->v38.h.depth) {
        e->v38.h.depth = o;
        if (n == 2) {
            e->state = 4;
            e->timer = 1;
        }
    }
    g_win[0] = e->w;
    g_win[1] = e->h;
    g_win[2] = 0;
    Win_Apply(g_win, e);
    Obj_Commit(e);
}

// rom: 0x02041c00 Ent_state5
void Ent_state5(Ent* e) {
    if (e->room->flags7d == 0) {
        e->state = 5;
        e->facing = 0;
    } else {
        e->timer--;
        if (e->timer == 0) {
            e->timer = 30;
            e->facing = e->facing + 0x30;
        }
    }
    func_02085980(e);
}
// rom: 0x02041c50 func_02041c50 (Ent_pinch)
extern "C" void func_02041c50(Ent* e)
{
    u8 n = 0;
    s8 o;
    e->w -= 8;
    e->h += 8;
    if (e->w <= ((u16*)g_entSize)[e->type * 2]) {
        e->w = ((u16*)g_entSize)[e->type * 2];
        n++;
    }
    if (e->h >= ((u16*)g_entSize)[e->type * 2 + 1]) {
        e->h = ((u16*)g_entSize)[e->type * 2 + 1];
        n++;
    }
    e->v38.spin += 0x8000;
    o = g_entOfs[e->type];
    if (o <= e->v38.h.depth) {
        e->v38.h.depth = o;
        if (n == 2)
            e->state = 2;
    }
    g_win[0] = e->w;
    g_win[1] = e->h;
    g_win[2] = 0;
    Win_Apply(g_win, e);
    Obj_Commit(e);
}
// rom: 0x02041d30 func_02041d30 (Ent_attachP)
extern "C" void func_02041d30(Ent* e)
{
    if (e->prev)
        ((u8*)e->prev + (g_entTick & 7))[0x78] = 0x88;
    if (--e->timer) {
        e->w -= 4;
        e->h += 8;
        g_win[0] = e->w;
        g_win[1] = e->h;
        g_win[2] = 0;
        Win_Apply(g_win, e);
        Obj_Commit(e);
        return;
    }
    if (e->prev) {
        e->room->room = e->prev;
        e->prev->follow = 1;
        e->prev->x = e->room->x;
        e->prev->y = e->room->y;
        Ent_ClearCells(e->prev);
        if (e->prev->prev) {
            e->prev->prev->x = e->room->x;
            e->prev->prev->y = e->room->y;
            Ent_ClearCells(e->prev->prev);
        }
    }
    SDK_02085d34(e);
    Ent_Free(e);
}
// rom: 0x02041e58 Ent_LandTest (func_02041e58)
extern "C" void Ent_LandTest(Ent* e)
{
    u16 cell = ((e->x - g_0212c648[0xc]) >> 4) | (((e->y - g_0212c648[0xd]) >> 4) << 6);
    Ent* n;
    if (MapTileAt2(cell, e->layer) != 0x138)
        return;
    n = (Ent*)F_02076858(0xf, 0xf, 0);
    if (!n)
        return;
    ((void (*)(Ent*, Ent*))Ent_RecalcBox)(e, n);
    func_02021c28(0x2f, cell, e->layer);
}
