#pragma once
// File-action menu slide animation (func_020a92e0 in a3_class_02124b80.cpp, called via
// func_020a9494 / func_020a94a4). The three buttons (Start, Copy, Erase) each have a
// {selected, normal} pair of TileBlock layers in g_layers (where src = move duration,
// bankA = x, bankB = y in 20.12 fixed point).

enum FileMenuSlideMode {
    FILE_MENU_SLIDE_IN  = 0, // show buttons below the screen and ease them up into place
    FILE_MENU_SLIDE_OUT = 1  // ease buttons back down below the screen
};

// Columns in each {selected, normal} layer-index pair (W7Idx6::v[entry][col]).
enum {
    ENTRY_LAYER_SELECTED = 0,
    ENTRY_LAYER_NORMAL   = 1
};

// Vertical pixel offset placing the buttons below the 192 px screen while hidden.
enum {
    FILE_MENU_OFFSCREEN_DY = 0x90
};

// Easing mode for Vram_Blit (pairs with LAYER_MOVE_TABLE_SUB = 1 in a3_class_02124b80.h).
enum {
    LAYER_MOVE_TABLE_ADD = 2 // ease-out via func_020acb7c (decelerating into target)
};

#define gFileMenuEntryLayers     (*(W7Idx6*)data_020de790) // { {11,12}, {13,14}, {15,16} }
#define gFileMenuEntryPos        data_020de8cc             // pixel (x, y): {128,96}, {84,136}, {172,136}
#define gFileMenuSlideInFrames   (*(u32*)data_020de838)    // 20 frames
#define gFileMenuSlideOutFrames  (*(u32*)data_020de848)    // 20 frames

#define Layer_StartMove          Vram_Blit                 // (layer, targetX, targetY, frames, easingMode)

