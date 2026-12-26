// Names for drawing a scene's sprite layers (func_020ac8b4 in src/carve/g_020ab4c4.cpp).
#pragma once

enum { LAYER_SCREEN_WIDTH = 256, LAYER_SCREEN_HEIGHT = 192 };
enum { LAYER_OAM_Y_RANGE = 256 };           // an OAM's y wraps around here
enum { LAYER_BLINK_SHOWN_FROM = 60 };       // a blinking layer is hidden before this tick
enum { LAYER_FX_BITS = 12 };                // CellObj::posX and posY are 20.12 fixed point

// OamAttr::attr2
enum { OAM_PRIORITY_MASK = 0xc00, OAM_PRIORITY_SHIFT = 10 };

#define g_objSizeTable          data_020dea58   // OBJ {width, height} in pixels, by shape * 4 + size
#define g_subOamManager         g_sub           // the sub screen's NNSG2dOamManagerInstance comes first in it
