#pragma once

// a16b.cpp's legacy `void func_0204ee64(void)` declarations predate its real signature
// (see main.cpp: int func_0204ee64(void*, int)): each one becomes the real declaration.
#define func_0204ee64(...) func_0204ee64_legacy(void); extern "C" int func_0204ee64(void* slots, int flag)
