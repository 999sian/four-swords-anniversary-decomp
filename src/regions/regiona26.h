// Shared primitives for src/regions/regiona26_*.cpp (cluster 0x0202A128-0x02030F8C).
//
// This header deliberately holds ONLY what every band needs: the five base typedefs,
// EXTERN_C_DECL, and the 0x021349C0 hub record that several bands touch.  Callee prototypes,
// data globals and band-specific record layouts are declared LOCALLY in each band's own .cpp
// under a band-local prefix (a26b_, a26c_, ...) so that two bands can never collide on a name and
// so that no band can break another by appending here.  See docs/CODegen.md for the codegen
// findings the sources are written against.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

// The 0x28-byte hub record at 0x021349C0, cleared as 0x28 *halfwords* by 0x0202A9A0.  Bands A, B
// and D all write it, so its layout is the one thing that genuinely belongs in a shared header.
struct Hub149C0 {
    u8  f0;       // +0x00
    u8  f1;       // +0x01
    u8  f2;       // +0x02
    u8  state;    // +0x03  picks the 5/4/3 follow-up written at 0x0202AD40
    u16 timer;    // +0x04  frame counter, stored as a halfword
    u8  f6;       // +0x06
    u8  f7;       // +0x07
    u8  f8;       // +0x08  set by 0x0202AEE4
    u8  pad9[0x1F];
};

// The same record as the stage select screen uses it.
struct StageSelectWork {
    u8  unk00[2];
    u8  choice;        // +0x02  the highlighted stage
    u8  choiceCount;   // +0x03
    u16 timer;         // +0x04
    u8  unk06[2];
    u8  dismissPhase;  // +0x08  STAGE_SELECT_SHOWN...
    u8  orbitRadius;   // +0x09  of the emblems' circle
    u8  orbitSpeed;    // +0x0A  angle they move per frame
};
#define gStageSelect (*(StageSelectWork*)&data_021349c0)

// StageSelectWork.dismissPhase: the screen's sprites free themselves when it gets far enough.
enum {
    STAGE_SELECT_SHOWN = 0,
    STAGE_SELECT_HIDE_MENU = 1,
    STAGE_SELECT_HIDE_EMBLEMS = 2,
    STAGE_SELECT_LEAVE = 3,
    STAGE_SELECT_LEFT = 4,        // set from outside this screen's steps, which wait for it
    STAGE_SELECT_DONE = 5
};

// Steps (data_0212c4dc) of func_0202b18c, which plays out the choice.
enum {
    STAGE_CHOSEN_START = 0,
    STAGE_CHOSEN_SPAWN_EMBLEMS = 1,
    STAGE_CHOSEN_CIRCLE = 2,
    STAGE_CHOSEN_CLOSE_IN = 3,
    STAGE_CHOSEN_REVEAL = 4,
    STAGE_CHOSEN_HOLD = 5,
    STAGE_CHOSEN_WAIT_LEFT = 6,
    STAGE_CHOSEN_END = 7
};

enum {
    ENTITY_STAGE_SELECT_SPRITE = 0x31, // its variants:
    STAGE_SELECT_STAGE_BANNER = 5,     // + the chosen stage
    STAGE_SELECT_EMBLEM = 0xb
};
