// The shaped window that opens and closes on the screen (0x0202B5D4-0x0202BA58 in regiona26_b.cpp): each line gets
// its own left and right edge, copied to the window's register by HDMA.
#pragma once

#define Window_Start          func_0202b5d4
#define Window_DrawCircle     func_0202b620
#define Window_DrawTriangle   func_0202b828
#define Window_AddEdge        func_0202ba58     // (x0, y0, x1, y1, which edge)

// Two buffers, used in turn: for each line the window's right edge, then its left one
#define gWindowLines          data_021352a0
#define gWindowLinesIndex     data_0212c4c8     // the one to draw in
#define gWindowEdges          data_021387a0     // scratch: the x of each of the triangle's edges, on every line
#define gWindowDma            a26_cfg_c59c

#define gSine                 data_020d7e58     // 256 steps a turn, 0x100 = 1.0
#define gCosine               data_020d7ed8
#define Mem_Clear             func_02029a50

enum {
    WINDOW_LINES = 192,
    WINDOW_LINES_SIZE = WINDOW_LINES * 2,
    TRIANGLE_EDGES = 3,
    WINDOW_EDGES_SIZE = WINDOW_LINES * TRIANGLE_EDGES * 2,
    WINDOW_NO_EDGE = -1,                        // in gWindowEdges: the edge doesn't cross that line
    DISP_WINDOW_H = 0x2c                        // halfword of g_0212c75c: the window's edges on the first line
};

// Where the triangle's corners are from its middle: the top, bottom left and bottom right ones at angle 0
#define TRIANGLE_TOP(angle)     (((angle) - 0x40) & 0xff)
#define TRIANGLE_LEFT(angle)    (((angle) + 0x68) & 0xff)
#define TRIANGLE_RIGHT(angle)   (((angle) - 0xe8) & 0xff)
