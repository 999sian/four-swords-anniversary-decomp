#pragma once

#include "../nns_char_canvas.h"
#include "../nns_text.h"

// Window text renderer: canvas at +0x0c, text environment at +0x24.
struct ObjV108 {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    short x04, x06;
    void* m08;
    SDKCharCanvas gfx;
    NNSG2dTextCanvas text;
    unsigned char m34;
    signed char x35;
    unsigned char x36;
    void* host;
    unsigned char* H() const { return (unsigned char*)host; }
};

extern "C" void _ZN12Cls_0211ed285allocEiiiiiiii(ObjV108*, void*, void*, int, int, int, int, int);

typedef char a5_canvas_size_check[(sizeof(SDKCharCanvas) == 0x18) ? 1 : -1];
typedef char a5_owner_size_check[(sizeof(ObjV108) == 0x3c) ? 1 : -1];
typedef char a5_canvas_offset_check[((unsigned int)&(((ObjV108*)0)->gfx) == 0x0c) ? 1 : -1];
typedef char a5_canvas_funcs_check[((unsigned int)&(((ObjV108*)0)->gfx.funcs) == 0x20) ? 1 : -1];
typedef char a5_text_canvas_check[((unsigned int)&(((ObjV108*)0)->text) == 0x24) ? 1 : -1];
typedef char a5_baseline_check[((unsigned int)&(((ObjV108*)0)->x35) == 0x35) ? 1 : -1];
typedef char a5_dirty_check[((unsigned int)&(((ObjV108*)0)->x36) == 0x36) ? 1 : -1];
typedef char a5_host_check[((unsigned int)&(((ObjV108*)0)->host) == 0x38) ? 1 : -1];

// Path cursor: canvas at +0x04, text environment at +0x1c.
struct ObjV80 {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    SDKCharCanvas canvas;
    NNSG2dTextCanvas text;
    unsigned short* screen;
    short f30, f32, f34;
    unsigned short table[0x20];
    signed char f76, f77;
    unsigned char f78, f79;
    unsigned char log[9];
    unsigned char centered, glyphDrawn;
};

extern "C" void func_020a0f24(ObjV80*, const void*);
extern "C" void func_020a0fec(ObjV80*, const void*, unsigned int);
extern "C" ObjV80* func_020a1100(ObjV80*, unsigned int);
extern "C" ObjV80* func_020a1108(ObjV80*, unsigned int);
extern "C" void func_020a1110(ObjV80*, const char*, unsigned int);

typedef char path_size_check[(sizeof(ObjV80) == 0x88) ? 1 : -1];
typedef char path_canvas_offset[((unsigned int)&(((ObjV80*)0)->canvas) == 0x04) ? 1 : -1];
typedef char path_funcs_offset[((unsigned int)&(((ObjV80*)0)->canvas.funcs) == 0x18) ? 1 : -1];
typedef char path_text_offset[((unsigned int)&(((ObjV80*)0)->text) == 0x1c) ? 1 : -1];
typedef char path_screen_offset[((unsigned int)&(((ObjV80*)0)->screen) == 0x2c) ? 1 : -1];
typedef char path_centered_offset[((unsigned int)&(((ObjV80*)0)->centered) == 0x83) ? 1 : -1];
typedef char path_drawn_offset[((unsigned int)&(((ObjV80*)0)->glyphDrawn) == 0x84) ? 1 : -1];
