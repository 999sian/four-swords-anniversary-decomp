// The marker that bobs over this console's own player (actor type 0x2e of s08_c02.cpp).
// Select turns it on and off, and a stage starts with it.
#pragma once

struct MsAct;

#define LocalMarker_Init     func_0205aa14
#define LocalMarker_Follow   func_0205aae8
#define Math_Abs             func_02029a44
#define gMarkerBobHeights    data_020d8a34      // 8 heights above the player, -28 to -24

// G7C8::f6D, the stage's flags for it
enum {
    LOCAL_MARKER_OFF    = 1,    // turned off: one that stays on goes away
    LOCAL_MARKER_TIMED  = 2,    // one is shown for a limited time
    LOCAL_MARKER_HIDDEN = 8     // not drawn for now
};

#define SESSION_MARKER_RESTART 2        // byte 7 of WmManager_instance(): a new timed marker replaces this one

#define MS_DISPLAY_NORMAL      1        // MsAct::f1C bits 0-1, drawn among the stage's actors
#define PLAYER_ANIM_NO_MARKER  0xa9     // the player's animation that hides what floats over it
#define MAIN_MODE_10           10       // here the marker's time runs wherever the camera is

// 0x0212C648
struct MarkerCamera {
    MsAct*        target;       // +0x00 the actor it follows
    unsigned char pad04[0x1C];
    short         x;            // +0x20
    short         y;            // +0x22
};
