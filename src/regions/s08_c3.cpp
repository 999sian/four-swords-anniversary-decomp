
#include "../region.h"
#include "floor_switch.h"

extern "C" void data_020d8a5c(...);

extern "C" void En_table(...);

extern "C" void L_02085f98(...);

extern "C" void A6_TileStore16(...);

extern "C" void A6_TileStore8(...);

extern "C" void data_020d8c40(...);

extern "C" void data_021185aa(...);

extern "C" void L_02085890(...);

extern "C" void func_02021c28(...);

extern "C" void Ent_PlaySfx(...);

extern "C" void g_mainMode(...);

extern "C" void data_02115870(...);

extern "C" void data_020d8c48(...);

extern "C" void L_0208ae30(...);

extern "C" void Func_02056f30(...);

extern "C" void L_02083c84(...);

extern "C" void Ent_Free(...);

extern "C" void data_020d8dc8(...);

extern "C" void data_020d8dbc(...);

extern "C" void data_020d8a54(...);

extern "C" void g_entSlots(...);

extern "C" void func_0205b024(...);

extern "C" void func_02084110(...);

extern "C" void F_02076858(...);

extern "C" void Ent_RecalcBox(...);

extern "C" void Obj_Commit(...);

extern "C" void func_0205e114(...);

extern "C" void Obj_SetTile(...);
// Chunk 3 of slice 0x02057ccc-0x0205f848: 0x0205af04..0x0205b630 and
// 0x0205d940..0x0205e53c (25 functions).
//
// Two unrelated sub-clusters sit here, both driving the same 0x80-byte "actor"
// record that a16.cpp documents at length, so the struct, the field offsets and
// the engine helper addresses are shared with that file (re-declared locally
// because each region file is compiled standalone).
//
//

#define EXTERN_C_DECL extern "C"

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C extern "C"

struct Act;

// --- engine helpers ---------------------------------------------------------------
EXTERN_C s32   f2085980(Act* a);                       // 0x02085980
EXTERN_C void  f20859e0(Act* a, s32 b);                // 0x020859E0
EXTERN_C void  f2085f80(s32 a);                        // 0x02085F80
EXTERN_C void  f2085f98(Act* a, s32 b);                // 0x02085F98
EXTERN_C s32 f2085890(Act* a, s32 b, u16 c, u16 d); // 0x02085890
EXTERN_C void  f208ae30(Act* a);                       // 0x0208AE30
EXTERN_C void  f208ae78(Act* a);                       // 0x0208AE78
EXTERN_C s32   f2084110(Act* a);                       // 0x02084110
EXTERN_C void* f208da4c(void);                        // 0x0208DA4C
EXTERN_C s32   f208de54(void);                         // 0x0208DE54
EXTERN_C void* f208ddcc(void* ctx, s32 b);             // 0x0208DDCC
EXTERN_C s32   f2084600(s32 a);                        // 0x02084600
EXTERN_C void  f20845b0(void* a, void* b, s32 c);      // 0x020845B0
EXTERN_C s32   f20811a8(Act* a);                       // 0x020811A8
EXTERN_C u16   f2083ca8(u16 a, u16 b);                 // 0x02083CA8
EXTERN_C s32   f2083c84(Act* a);                       // 0x02083C84
EXTERN_C s32   f2083d18(Act* a, s32 b, s32 c);         // 0x02083D18
EXTERN_C u8    f2083d4c(u16 a, u16 b);                 // 0x02083D4C
EXTERN_C u16   f208367c(u16 a, u16 b, s32 c);          // 0x0208367C
EXTERN_C u16   f208367c2(u16 a, u16 b);                 // 0x0208367C, two-argument call form
EXTERN_C void  f208366c(u16 a, u16 b);                 // 0x0208366C
EXTERN_C void  f208365c(u8 a, u16 b, u16 c);           // 0x0208365C
EXTERN_C void  f2021c28(s32 a, u16 b, u16 c);          // 0x02021C28
EXTERN_C u8*   f2056f30(u16 a);                        // 0x02056F30
EXTERN_C void  f204be88(Act* a);                       // 0x0204BE88
EXTERN_C void  f204fd40(Act* a);                       // 0x0204FD40
EXTERN_C void  f205031c(Act* a, Act* b);               // 0x0205031C
EXTERN_C Act*  f2076858(s32 a, s32 b, s32 c);          // 0x02076858
EXTERN_C u32   f2093b5c(void);                         // 0x02093B5C
EXTERN_C void  f2099d88(u32 a, u8 b, u8 c);            // 0x02099D88
EXTERN_C void  f205e05c(Act* a, void* t);              // 0x0205E05C
EXTERN_C s32   f205b024(Act* a);                       // 0x0205B024
EXTERN_C s32   f205b5bc(Act* a);                       // 0x0205B5BC
EXTERN_C s32   f205b630(Act* a);                       // 0x0205B630
EXTERN_C void  f205e114(Act* a);                       // 0x0205E114

// --- globals ----------------------------------------------------------------------
EXTERN_C u16   g_0212c5bc[];    // 0x0212C5BC  read as one u16
EXTERN_C u8    g_0212c648[];    // 0x0212C648  camera origin; +0x18/+0x1A read unsigned
EXTERN_C u8    g_0212c7c8[];    // 0x0212C7C8  per-actor state block
EXTERN_C u8    g_0212c824[];    // 0x0212C824  u8[N] table of sub-step values
EXTERN_C u8    g_0212ceb0[];    // 0x0212CEB0  148-byte-stride table
EXTERN_C u32   g_02134954[];    // 0x02134954  per-team bitmask word
EXTERN_C u32   g_020cf9b8[];    // 0x020CF9B8  per-kind bitmask word
EXTERN_C u32   g_02115870[];    // 0x02115870  row-block base, selected by the count
EXTERN_C u16   g_020d8dbc[];    // 0x020D8DBC  u16[] sprite table
EXTERN_C u32   g_020d8dc8[];    // 0x020D8DC8  u32[] per-kind
EXTERN_C s8    g_020d8d00[];    // 0x020D8D00  s8[] pair table
EXTERN_C s8    g_020d8c40[];    // 0x020D8C40  s8[] displacement table

// --- the actor record -------------------------------------------------------------
struct Act {
    u8    f00;
    u8    f01;
    u8    f02;
    u8    f03;
    s32   f04;
    u8    f08;
    u8    f09;
    u8    f0A;   // actor kind
    u8    f0B;   // slot 0..3
    s32   f0C;
    s32   f10;
    u8    f14;   // state
    u8    f15;
    u8    f16;
    u8    f17;   // sub-step
    u8    f18;
    u8    f19;
    u8    f1A;
    u8    f1B;
    u32   f1C;   // packed attribute word
    u8    f20;
    s8    f21;
    s8    f22;
    u8    f23;
    s8    f24;
    s8    f25;
    s8    f26;
    s8    f27;
    void* f28;
    u16   f2C;
    u16   f2E;
    s16   f30;
    s16   f32;   // 12.4 fixed point screen x
    s16   f34;
    s16   f36;   // 12.4 fixed point screen y
    s32   f38;   // 32-bit: the ROM read-modify-writes all four bytes here ...
                   // ... and the s16 at +0x3A is its high half, not a separate field
    u8    f3C;
    u8    f3D;
    s8    f3E;
    s8    f3F;
    s8    f40;
    u8    f41;
    s8    f42;
    u8    f43;
    s8    f44;
    s8    f45;
    s8    f46;
    s8    f47;
    s32   f48;
    void* f4C;
    u16   f50;
    u8    f52;   // team slot
    u8    f53;
    void* f54;
    void* f58;
    u16   f5C;
    u8    f5E;
    u8    f5F;
    s16   f60;
    s16   f62;
    u8    f64;
    u8    f65;
    u8    f66;
    u8    f67;
    s32   f68;
    s32   f6C;
    s32   f70;
    u8    f74;
    u8    f75;
    u16   f76;
    u16   f78;
    u16   f7A;
    u16   f7C;
    u16   f7E;
};

// 0x29 and 0x2B are bytes inside the 0x28 pointer field: reached with a cast,
// not with a member.
#define F29(a) (((u8*)(a))[0x29])
// +0x3A is the high half of the 32-bit f38, not a field of its own.
#define F3A(a)  (*(s16*)((u8*)(a) + 0x3A))
#define F64H(a) (*(u16*)((u8*)(a) + 0x64))
#define F7E(a) (((u8*)(a))[0x7E])
#define F7F(a) (((u8*)(a))[0x7F])
#define F2A(a) (((u8*)(a))[0x2A])
#define F2B(a) (((u8*)(a))[0x2B])

struct CameraOrigin08 {
    u8  pad00[0x18];
    u16 x; // +0x18
    u16 y; // +0x1A
};

struct PlayerSlot94 {
    u8   pad00[0x28];
    Act* subActor; // +0x28
    u8   pad2C[0x0A];
    u16  alive;    // +0x36
    u8   pad38[0x5C];
};

// Camera origin at 0x0212C648, read as unsigned halfwords at +0x18 and +0x1A.
#define CAMX (((CameraOrigin08*)g_0212c648)->x)
#define CAMY (((CameraOrigin08*)g_0212c648)->y)

// 0x0212CEB0 probes: four "still alive" halfwords and the four linked sub-actors (stride 0x94).
#define E36   (((PlayerSlot94*)g_0212ceb0)[0].alive)
#define ECA   (((PlayerSlot94*)g_0212ceb0)[1].alive)
#define E15E  (((PlayerSlot94*)g_0212ceb0)[2].alive)
#define E1F2  (((PlayerSlot94*)g_0212ceb0)[3].alive)
#define P28   (((PlayerSlot94*)g_0212ceb0)[0].subActor)
#define PBC   (((PlayerSlot94*)g_0212ceb0)[1].subActor)
#define P150  (((PlayerSlot94*)g_0212ceb0)[2].subActor)
#define P1E4  (((PlayerSlot94*)g_0212ceb0)[3].subActor)
// The packed 12.4 tile coordinate every function in this file recomputes:
// Written as a macro, not a helper: the ROM inlines it at every site, sometimes
// twice inside one function (both arms of an if), which a shared function body
// cannot reproduce.
#define TILE(a)  (((((s32)(a)->f32 - (s32)CAMX) >> 4) | ((((s32)(a)->f36 - (s32)CAMY) >> 4) << 6)))

// The same shape against a linked sub-actor, biased by three.
#define TILEP(p) ((((s32)(p)->f32 >> 4) | ((((s32)(p)->f36 + 3) >> 4) << 6)))

s32 Actor_BigProbe(Act* a);

// rom: 0x0205b0d8 Actor_BigStep
void Actor_BigStep(Act* a) {
    a->f14 = a->f14 + 1;
    a->f3C = 0;
    a->f48 = (s32)data_020d8a5c;
    a->f7C = (u16)TILE(a);
    a->f7A = f2083ca8(a->f7C, a->f50);
    a->f76 = (u16)(((s32)a->f32 >> 4) | (((s32)a->f36 >> 4) << 6));
}

// Floor switch, while it's up: goes down once a player stands on it or an object lies on it. That turns on its bit
// in the room's switches. A switch that stays down for good needs no actor any more.
void Actor_BigFire(Act* a) {
    s32 pressedBy = Actor_BigProbe(a);      // a bit per player touching it, 16 for an object
    u16* playerFlags;
    if (pressedBy == 0) {
        return;
    }

    // Only count the players on the floor whose feet are on the switch's cell.
    playerFlags = (u16*)g_0212ceb0;
    if (pressedBy & 1) {
        if ((PLAYER_FLAGS(playerFlags, 0) & PLAYER_NOT_ON_FLOOR) || a->f76 != TILEP(P28)) {
            pressedBy &= 0xFE;
        }
    }
    if (pressedBy & 2) {
        if ((PLAYER_FLAGS(playerFlags, 1) & PLAYER_NOT_ON_FLOOR) || a->f76 != TILEP(PBC)) {
            pressedBy &= 0xFD;
        }
    }
    if (pressedBy & 4) {
        if ((PLAYER_FLAGS(playerFlags, 2) & PLAYER_NOT_ON_FLOOR) || a->f76 != TILEP(P150)) {
            pressedBy &= 0xFB;
        }
    }
    if (pressedBy & 8) {
        if ((PLAYER_FLAGS(playerFlags, 3) & PLAYER_NOT_ON_FLOOR) || a->f76 != TILEP(P1E4)) {
            pressedBy &= 0xF7;
        }
    }
    if (pressedBy == 0) {
        return;
    }

    gRoomSwitches[a->f52] = gRoomSwitches[a->f52] | gSwitchMasks[a->f0A];
    Ent_PlaySfxAt(a, SFX_SWITCH_DOWN);
    if (a->f0B != SWITCH_STAYS_DOWN) {
        a->f14 = SWITCH_STATE_DOWN;
        Map_SetTile(TILE_SWITCH_DOWN, a->f7C, a->f50);
        if (a->f0B != SWITCH_COMES_UP) {
            F7F(a) = a->f0B;                // frames until it comes back up
        }
    } else {
        Map_SetTile(TILE_SWITCH_DOWN_FOR_GOOD, a->f7C, a->f50);
        Actor_Free(a);
    }

    // Put back the tile of the object lying on it, which the switch's has just replaced.
    if (a->f78 != SWITCH_NO_OBJECT) {
        Map_StoreTile(a->f78, a->f7C, a->f50);
        Map_StoreTileAttr(F7E(a), a->f7C, a->f50);
    }
}

// rom: 0x0205b348 Actor_BigChase
void Actor_BigChase(Act* a) {
    s32 r = f205b630(a);
    u16* alive = (u16*)g_0212ceb0;
    if (r & 1) {
        if ((alive[0x1B] & 0x90) || a->f76 != TILEP(P28)) {
            r &= 0xFE;
        }
    }
    if (r & 2) {
        if ((alive[0x65] & 0x90) || a->f76 != TILEP(PBC)) {
            r &= 0xFD;
        }
    }
    if (r & 4) {
        if ((alive[0xAF] & 0x90) || a->f76 != TILEP(P150)) {
            r &= 0xFB;
        }
    }
    if (r & 8) {
        if ((alive[0xF9] & 0x90) || a->f76 != TILEP(P1E4)) {
            r &= 0xF7;
        }
    }
    if (r == 0) {
        a->f14 = 3;
    }
}

// rom: 0x0205b480 Actor_BigStick
void Actor_BigStick(Act* a) {
    u16 t = f2083ca8(a->f7C, a->f50);
    if (t != 0x149 && t != 0x148 && t != a->f7A) {
        a->f14 = 2;
        a->f78 = f208367c(a->f7C, a->f50, 2);
        F7E(a) = f2083d4c(a->f7C, a->f50);
        return;
    }
    if (a->f0B != 1) {
        F7F(a) = (u8)(F7F(a) - 1);
        if (F7F(a) == 0) {
            a->f14 = 1;
        }
    } else {
        a->f14 = 1;
    }
    if (a->f0B != 1) {
        if (F7F(a) != 0) {
            return;
        }
        g_02134954[a->f52] = g_02134954[a->f52] & ~g_020cf9b8[a->f0A];
        f2021c28(0x148, a->f7C, a->f50);
        f2085f98(a, 0x239);
    } else {
        g_02134954[a->f52] = g_02134954[a->f52] & ~g_020cf9b8[a->f0A];
        f2021c28(0x148, a->f7C, a->f50);
        f2085f98(a, 0x239);
    }
}

// rom: 0x0205b5bc Actor_BigProbe
s32 Actor_BigProbe(Act* a) {
    s32 r = f2084110(a);
    if (r != 0) {
        a->f78 = 0xFFFF;
        return r;
    }
    r = f2083ca8(a->f7C, a->f50);
    if (r == 0x148 || r == 0x14A || r == a->f7A) {
        return 0;
    }
    a->f78 = f208367c2(a->f7C, a->f50);
    F7E(a) = f2083d4c(a->f7C, a->f50);
    return 16;
}
