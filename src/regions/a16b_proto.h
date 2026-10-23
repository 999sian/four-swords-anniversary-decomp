#pragma once

// a16b.cpp's legacy no-argument declaration of func_0204ee64 predates its real signature
// (see main.cpp: int func_0204ee64(void*, int)); give it the real parameters.
#define func_0204ee64(args) func_0204ee64(void* slots, int flag)
