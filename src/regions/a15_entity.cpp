// Carved unit 0x0206A0E4..0x0206AB6C: the EntB handlers (enter / tick / start / enter2) and
// EntB_Spawn, the spawner EntB_Enter2 calls. The handler table at 0x020DA888
// (src/data/w3_data_02.cpp) points at them by their dsd names, so every function here has C
// linkage. The rest of the 0x02069740..0x0206BA64 behaviour cluster is in
// src/regions/w7_a15_entity_x.cpp. ARM->Thumb call sites are the ROM's `blx` words
// (`dcd 0xFA......`): mwldarm does not turn `bl` into `blx` for Thumb targets defined by the dsd
// gap objects.
//
// One 0x94-byte object (`Ent`, see a15_entity.h) is advanced by a state byte at +0x14 that
// selects a handler out of a per-class table; the handler bumps the state and rewrites the
// packed control word at +0x1C (a bitfield container, hence the constant bic/orr pairs), then
// calls one of two update entry points -- 0x020859E0 "load" with a per-state second argument,
// or 0x02085980 "tick" -- and finally 0x0204BE88 ("run the state table") once the global flag
// at 0x021349C8 says the object may advance.
//
// The class table lives at 0x0212CEB0: 148-byte records, four of them, and the same stride
// shows up as a 148-byte multiply all over the block.  0x0212C7C8 holds the live count.
#define EXTERN_C_DECL extern "C"

#include "a15_entity.h"
 #include "../region.h"

// --- callees (dsd names) ------------------------------------------------------------------
EXTERN_C_DECL void  func_0204fd40(Ent*);                    // 0x0204FD40
EXTERN_C_DECL void  Ent_RecalcBox(Ent*, Ent*);              // 0x0205031C
EXTERN_C_DECL void  func_02050390(Ent*, Ent*, s32, s32);    // 0x02050390
EXTERN_C_DECL void  func_02021c28(s32, u16, u16);           // 0x02021C28
EXTERN_C_DECL Ent*  F_02076858(s32, s32, s32);              // 0x02076858
EXTERN_C_DECL void  func_0205747c(s32, s32);                // 0x0205747C
EXTERN_C_DECL void  F_02081088(Ent*, u16);                  // 0x02081088
EXTERN_C_DECL void  EntB_Spawn(Ent* e);                     // 0x0206A964, defined below

// --- literal-pool data (the asm bodies reach each through `ldr rX,=sym`) --------------------
EXTERN_C_DECL const u8   data_020da848[];   // 0x020DA848
EXTERN_C_DECL const u16  data_020da84c[];   // 0x020DA84C
EXTERN_C_DECL const u16  data_020da858[];   // 0x020DA858
EXTERN_C_DECL const u16  data_020da85e[];   // 0x020DA85E
EXTERN_C_DECL const s8   data_020da86a[];   // 0x020DA86A
EXTERN_C_DECL const s8   data_020da872[];   // 0x020DA872
EXTERN_C_DECL const s8   data_020da87c[];   // 0x020DA87C
EXTERN_C_DECL const s16  data_020da89c[];   // 0x020DA89C
EXTERN_C_DECL const u16  data_020da8d4[];   // 0x020DA8D4
EXTERN_C_DECL u8         En_table[];        // 0x0212CEB0 (148-byte class records)
EXTERN_C_DECL void  Ent_PlaySfx(s32);
EXTERN_C_DECL void  L_020847c8(Ent*);
EXTERN_C_DECL void  lbl_0208af0c(Ent*);
EXTERN_C_DECL u32   L_020856cc(Ent*, s32);
EXTERN_C_DECL void  L_02085f98(Ent*, s32);
EXTERN_C_DECL u32   Rand32(void);

// rom: 0x0206a0e4 EntB_Enter
#pragma thumb on
extern "C" void Obj_SetTile(Ent*, int);
extern "C" void Ent_PlaySfx(s32);
#pragma thumb on
#pragma thumb off
extern "C" void EntB_Enter(Ent* e)
{
    struct Camera { u8 pad[0x18]; u16 x, y; };
    struct Setup {
        static inline void Display(Ent* e) { e->f1C.f0 = 1; }
        static inline void Layer(Ent* e) { if (e->f0A == 0) e->f1C.f1 = 2; else e->f1C.f1 = 3; }
        static inline u16 Tile(s16 x, s16 y, u16 cameraX, u16 cameraY) { return (((y - cameraY) >> 4) * 64) | ((x - cameraX) >> 4); }
        static inline u8 Direction(int facing) { return facing ^ 0x10; }
        static inline void Finish(Ent* e, int kind, int direction, u32 index) {
            e->f0C = data_020da858[kind];
            e->f2B = direction;
            e->f68.s.a = e->f32 + data_020da89c[index];
            e->f68.s.b = e->f36 + data_020da89c[index + 1];
            e->f14 = 1;
            e->f18 = 0x10;
        }
        static inline u16 Position(int kind, Ent* e) {
            Camera* camera = (Camera*)REGW(0x212c648, 0x212c628, 0x212c708);
            s16 x = e->f32;
            u16 cameraX = camera->x;
            u16 cameraY = camera->y;
            s16 offset = (s16)((kind + 1) * 8);
            e->f32 += offset;
            s16 y = e->f36;
            e->f36 += offset;
            return Setup::Tile(x, y, cameraX, cameraY);
        }
    };
    e->f5E = (e->f5E & ~3) | 3;
    Setup::Display(e);
    e->f0B = 0;
    Setup::Layer(e);
    int direction = Setup::Direction(e->f2B);
    u8 kind = e->f0A;
    int index = (kind << 3) + ((u8)direction >> 2);
    u16 tile = Setup::Position(kind, e);
    Setup::Finish(e, kind, direction, index);
    if (kind != 0) Obj_SetTile(e, 0);
    else Obj_SetTile(e, 1);
    F_02081088(e, data_020da84c[e->f0A]);
    if ((e->f50 >> 14) != 2) {
        switch (e->f0A) {
        case 0:
            func_02021c28(0x32, (u16)(tile + 0x0), e->f50);
            func_02021c28(0x33, (u16)(tile + 0x1), e->f50);
            func_02021c28(0x34, (u16)(tile + 0x40), e->f50);
            func_02021c28(0x35, (u16)(tile + 0x41), e->f50);
            break;
        case 1:
            func_02021c28(0x36, (u16)(tile + 0x0), e->f50);
            func_02021c28(0x37, (u16)(tile + 0x1), e->f50);
            func_02021c28(0x38, (u16)(tile + 0x2), e->f50);
            func_02021c28(0x39, (u16)(tile + 0x40), e->f50);
            func_02021c28(0x3a, (u16)(tile + 0x41), e->f50);
            func_02021c28(0x3b, (u16)(tile + 0x42), e->f50);
            func_02021c28(0x3c, (u16)(tile + 0x80), e->f50);
            func_02021c28(0x3d, (u16)(tile + 0x81), e->f50);
            func_02021c28(0x3e, (u16)(tile + 0x82), e->f50);
            break;
        case 2:
            func_02021c28(0x3f, (u16)(tile + 0x0), e->f50);
            func_02021c28(0x40, (u16)(tile + 0x1), e->f50);
            func_02021c28(0x41, (u16)(tile + 0x2), e->f50);
            func_02021c28(0x42, (u16)(tile + 0x3), e->f50);
            func_02021c28(0x43, (u16)(tile + 0x40), e->f50);
            func_02021c28(0x44, (u16)(tile + 0x41), e->f50);
            func_02021c28(0x45, (u16)(tile + 0x42), e->f50);
            func_02021c28(0x46, (u16)(tile + 0x43), e->f50);
            func_02021c28(0x47, (u16)(tile + 0x80), e->f50);
            func_02021c28(0x48, (u16)(tile + 0x81), e->f50);
            func_02021c28(0x49, (u16)(tile + 0x82), e->f50);
            func_02021c28(0x4a, (u16)(tile + 0x83), e->f50);
            func_02021c28(0x4b, (u16)(tile + 0xc0), e->f50);
            func_02021c28(0x4c, (u16)(tile + 0xc1), e->f50);
            func_02021c28(0x4d, (u16)(tile + 0xc2), e->f50);
            func_02021c28(0x4e, (u16)(tile + 0xc3), e->f50);
            break;
        }
    } else {
        switch (e->f0A) {
        case 0:
            func_02021c28(0x5b, (u16)(tile + 0x0), e->f50);
            func_02021c28(0x5c, (u16)(tile + 0x1), e->f50);
            func_02021c28(0x5d, (u16)(tile + 0x40), e->f50);
            func_02021c28(0x5e, (u16)(tile + 0x41), e->f50);
            break;
        case 1:
            func_02021c28(0x5f, (u16)(tile + 0x0), e->f50);
            func_02021c28(0x60, (u16)(tile + 0x1), e->f50);
            func_02021c28(0x61, (u16)(tile + 0x2), e->f50);
            func_02021c28(0x62, (u16)(tile + 0x40), e->f50);
            func_02021c28(0x63, (u16)(tile + 0x41), e->f50);
            func_02021c28(0x64, (u16)(tile + 0x42), e->f50);
            func_02021c28(0x65, (u16)(tile + 0x80), e->f50);
            func_02021c28(0x66, (u16)(tile + 0x81), e->f50);
            func_02021c28(0x67, (u16)(tile + 0x82), e->f50);
            break;
        case 2:
            func_02021c28(0x68, (u16)(tile + 0x0), e->f50);
            func_02021c28(0x69, (u16)(tile + 0x1), e->f50);
            func_02021c28(0x6a, (u16)(tile + 0x2), e->f50);
            func_02021c28(0x6b, (u16)(tile + 0x3), e->f50);
            func_02021c28(0x6c, (u16)(tile + 0x40), e->f50);
            func_02021c28(0x6d, (u16)(tile + 0x41), e->f50);
            func_02021c28(0x6e, (u16)(tile + 0x42), e->f50);
            func_02021c28(0x6f, (u16)(tile + 0x43), e->f50);
            func_02021c28(0x70, (u16)(tile + 0x80), e->f50);
            func_02021c28(0x71, (u16)(tile + 0x81), e->f50);
            func_02021c28(0x72, (u16)(tile + 0x82), e->f50);
            func_02021c28(0x73, (u16)(tile + 0x83), e->f50);
            func_02021c28(0x74, (u16)(tile + 0xc0), e->f50);
            func_02021c28(0x75, (u16)(tile + 0xc1), e->f50);
            func_02021c28(0x76, (u16)(tile + 0xc2), e->f50);
            func_02021c28(0x77, (u16)(tile + 0xc3), e->f50);
            break;
        }
    }
    Ent_PlaySfx(0xb);
}
// rom: 0x0206a7b8 EntB_Tick
extern "C" void EntB_Tick(Ent* e) {
    func_0204fd40(e);
    e->f38.w = e->f38.w - 0x8000;
    e->f18 = e->f18 - 1;
    if (e->f18 != 0)
        return;
    u8 st = 2;
    e->f14 = st;
    e->f32 = e->f68.u.a;
    e->f36 = e->f68.u.b;
    e->f38.h.hi = st - 18;
    Ent* p = F_02076858(15, (u8)(e->f0A + 8), 0);
    if (p != 0)
        Ent_RecalcBox(e, p);
}

// rom: 0x0206a830 EntB_Start
extern "C" void EntB_Start(Ent* e)
{
    u8 k;
    if (e->f0B == 0)
        return;
    if (e->f17 & 1)
        En_table[0x39] = 1;
    if (e->f17 & 2)
        En_table[0x39 + 0x94] = 1;
    if (e->f17 & 4)
        En_table[0x39 + 0x94 * 2] = 1;
    if (e->f17 & 8)
        En_table[0x39 + 0x94 * 3] = 1;
    k = e->f0A;
    e->f14 = 3;
    e->f0C = data_020da85e[k];
    e->f2B ^= 0x10;
    e->f10 = 0xc000;
    e->f2E = data_020da848[k];
    Ent_PlaySfx(0xc);
}

// rom: 0x0206a8e4 EntB_Enter2
extern "C" void EntB_Enter2(Ent* e)
{
    L_020847c8(e);
    lbl_0208af0c(e);
    if (!(e->f50 & 0x8000)) {
        e->f1C.f5 = 1;
        e->f1C.f3 = e->f1C.f5;
    }
    if (L_020856cc(e, 0x1000))
        return;
    e->f14 = 4;
    e->f1C.f0 = 0;
    EntB_Spawn(e);
    func_0205747c(0x1e, e->f0A);
}

// rom: 0x0206a964 EntB_Spawn
extern "C" void EntB_Spawn(Ent* e)
{
    s32 zero = 0;
    const s8* tbl;
    s16 n;
    Ent* p;
    switch (e->f0A) {
    case 0:
        p = F_02076858(15, 14, zero);
        if (p)
            Ent_RecalcBox(e, p);
        n = 3;
        tbl = data_020da86a;
        L_02085f98(e, 0x6b);
        break;
    case 1:
        p = F_02076858(15, 14, zero);
        if (p)
            func_02050390(e, p, zero, 0x80000);
        p = F_02076858(15, 14, zero);
        if (p)
            func_02050390(e, p, zero, zero - 0x80000);
        n = 4;
        tbl = data_020da872;
        L_02085f98(e, 0x6c);
        break;
    case 2:
        p = F_02076858(15, 14, zero);
        if (p)
            func_02050390(e, p, zero - 0x100000, zero - 0x100000);
        p = F_02076858(15, 14, zero);
        if (p)
            func_02050390(e, p, zero - 0x100000, 0x100000);
        p = F_02076858(15, 14, 0);
        if (p)
            func_02050390(e, p, 0x100000, -0x100000);
        p = F_02076858(15, 14, 0);
        if (p)
            func_02050390(e, p, 0x100000, 0x100000);
        n = 5;
        tbl = data_020da87c;
        L_02085f98(e, 0x6d);
        break;
    }
    for (; n >= 0; n--) {
        p = F_02076858(zero, (u8)data_020da8d4[Rand32() & 0x1f], 1);
        if (p) {
            p->f2B = (Rand32() & 0x1f) | 0x80;
            func_02050390(e, p, tbl[n * 2] << 16, tbl[n * 2 + 1] << 16);
        }
    }
}
