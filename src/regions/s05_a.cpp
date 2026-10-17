// Slice 05, block A: 0x0203e950..0x0203ee28 -- the per-frame state handlers of the object.
// See s05_obj.h for the layout.  The `// rom:` comments are what the integrator carves from.
#define EXTERN_C_DECL extern "C"

#include "s05_obj.h"

#include "../region.h"
extern "C" void func_0203eed4(...);
extern "C" void data_020d2a9c(...);
extern "C" void g_dirS8(...);

extern "C" void L_020847a0(Obj* o);

extern "C" void Obj_Commit(...);

extern "C" void Rand32(...);

extern "C" void Obj_SetTile(...);

extern "C" u32 L_020856cc(Obj* o, u32 a);



// --- callees outside the range ---------------------------------------------------------------
EXTERN_C_DECL u32   func_0208455c(void);                  // thumb
EXTERN_C_DECL void  func_02085980(Obj* o);                // thumb
EXTERN_C_DECL void  func_020859e0(Obj* o, u32 a);         // thumb
EXTERN_C_DECL void  func_020847a0(Obj* o);                // thumb
EXTERN_C_DECL u32   func_020847c8(Obj* o);                // thumb, result tested
EXTERN_C_DECL u32   func_020856cc(Obj* o, u32 a);         // thumb
EXTERN_C_DECL u32   func_02086044(Obj* o, u32 a);         // thumb
EXTERN_C_DECL u32   func_02084f2c(u32 a, u32 b, u32 c);   // thumb
EXTERN_C_DECL u32   MapTileAt(u32 cell, u16 layer);       // thumb, 0x02083d4c
EXTERN_C_DECL void  func_02089e34(Obj* o, u32 a, u16 x, u16 y);  // thumb
EXTERN_C_DECL void  func_0205747c(u32 a, u32 b);
EXTERN_C_DECL void  func_0204be88(Obj* o);
EXTERN_C_DECL void  func_0204fd40(Obj* o);
EXTERN_C_DECL void  Calls_fn_02050390(Obj* o);            // 0x0203eed4
static bool Obj_clearRun(Obj* o);
static bool Obj_hasRoom(Obj* o);
// The map cell the object sits in.  The `* 64` is load-bearing and the naming is not: a shift on
// the LEFT operand of `|` is absorbed into the `orr` as a shifted-register operand, while a
// multiply (or a shift on the right operand) stays a separate `lsl` -- which is the ROM's form.
static inline u16 Obj_cell(Obj* o) {
    return (u16)(((o->y + (s32)((const struct Box*)o->anchor)->dy - g_scroll_0212c648[13]) >> 4) * 64
               | ((o->x - g_scroll_0212c648[12]) >> 4));
}

// rom: 0x0203e950 Obj_spawn
void Obj_spawn(Obj* o)
{
    if (Obj_clearRun(o)) {
        o->state = 3;
        o->timer = 30;
        return;
    }
    o->state = 1;
    o->timer = (u8)(func_0208455c() & 15) + 15;
}

// rom: 0x0203e990 Obj_s1
void Obj_s1(Obj* o)
{
    func_02085980(o);
    func_02085980(o);
    o->timer--;
    if (o->timer == 0) {
        o->state = 4;
        o->facing = 0x300;
        return;
    }
    func_0203eed4(o);
}

// rom: 0x0203e9d4 Obj_s3
void Obj_s3(Obj* o)
{
    if (func_020847c8(o) == 0) {
        o->state = 6;
        o->facing = 0xe0;
        o->tile ^= 0x10;
        o->attr10 = 0x18000;
        func_0205747c(8, 0);
        return;
    }
    func_02085980(o);
    u32 i = o->row * 4;
    func_02089e34(o, 9, (u16)(o->x + g_boxofs_020d2a9c[i]), (u16)(o->y + g_boxofs_020d2a9c[i + 1]));
    i = o->row * 4;
    func_02089e34(o, 9, (u16)(o->x + g_boxofs_020d2a9c[i + 2]), (u16)(o->y + g_boxofs_020d2a9c[i + 3]));
    if (Obj_hasRoom(o))
        o->state = 5;
}

// rom: 0x0203eacc Obj_s6
void Obj_s6(Obj* o)
{
    s32 f = o->facing - 0x20;
    o->facing = f;
    if (f >= 0x100) {
        u32 i = o->row * 4;
        func_02089e34(o, 9, (u16)(o->x + g_boxofs_020d2a9c[i]), (u16)(o->y + g_boxofs_020d2a9c[i + 1]));
        i = o->row * 4;
        func_02089e34(o, 9, (u16)(o->x + g_boxofs_020d2a9c[i + 2]), (u16)(o->y + g_boxofs_020d2a9c[i + 3]));
    }
    if (o->facing <= 0) {
        o->state = 1;
        o->timer = 0x10;
        return;
    }
    func_020847c8(o);
    func_0203eed4(o);
}

// rom: 0x0203eba4 Obj_s7
void Obj_s7(Obj* o)
{
    func_020847c8(o);
    if (func_02086044(o, 0x1800) == 0) {
        o->state = 1;
        o->timer = 30;
    }
}

// rom: 0x0203ebd4 Obj_s8
void Obj_s8(Obj* o)
{
    if (o->timer != 0) {
        if ((o->timer & 0x1f) == 0) {
            o->row ^= 2;
            o->tile = o->row << 3;
            func_020859e0(o, (u8)(o->row + 4));
        }
        o->timer--;
        return;
    }
    if (L_020856cc(o, 0x1c00) == 0) {
        o->state = 8;
        o->timer = 30;
        o->facing = 0x120;
    }
}

// rom: 0x0203ec50 Obj_s9
void Obj_s9(Obj* o)
{
    L_020847a0(o);
    func_02085980(o);
    if (--o->timer != 0)
        return;
    o->timer = 30;
    s32 r = func_0208455c() & 0x18;
    o->tile = r;
    if ((r >> 3) != o->row) {
        o->row = r >> 3;
        func_020859e0(o, (u8)(o->row + 4));
    }
}

// rom: 0x0203ecb8 Obj_s10
void Obj_s10(Obj* o)
{
    o->state = 1;
    ((Attr*)&o->attr)->f = 1;
    o->pal = 4;
    o->flags3c = 0;
    o->facing = 0x100;
    o->attr10 = 0x12000;
    o->row = o->tile >> 3;
    func_020859e0(o, (u8)(o->row + 8));
}

// rom: 0x0203ed14 Obj_s11
void Obj_s11(Obj* o)
{
    func_0204fd40(o);
    if (func_02086044(o, 0x1800) == 0) {
        o->state = 2;
        o->timer = 30;
    }
}

// rom: 0x0203ed44 Obj_s12
void Obj_s12(Obj* o) {
    Attr* a = (Attr*)&o->attr;
    a->f = a->f ^ 1;
    o->timer--;
    if (o->timer == 0)
        func_0204be88(o);
}

// rom: 0x0203ed84 Obj_clearRun
static bool Obj_clearRun(Obj* o)
{
    u16 cell = Obj_cell(o);
    for (u16 i = 0; i < 4; i++) {
        if (MapTileAt(cell, o->layer))
            return false;
        cell += g_rowscale_020cf91c[o->tile >> 3];
    }
    return true;
}

// rom: 0x0203ee28 Obj_hasRoom
static bool Obj_hasRoom(Obj* o)
{
    s32 yc = (o->y + (s32)((const struct Box*)o->anchor)->dy - g_scroll_0212c648[13]) >> 4;
    s32 xc = (o->x - g_scroll_0212c648[12]) >> 4;
    u16 cell = (u16)(yc * 64 | xc);
    cell += (u16)((s16)g_rowscale_020cf91c[o->tile >> 3] * 3);
    if (func_02084f2c(cell, o->layer, 9) == 0) {
        if (MapTileAt(cell, o->layer))
            return true;
    }
    return false;
}
