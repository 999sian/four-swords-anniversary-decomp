#pragma once

// a16b.cpp's legacy `void func_0204ee64(void)` declaration predates its real signature
// (see main.cpp: int func_0204ee64(void*, int)); retire it so the real definition,
// written as `int (func_0204ee64)(...)`, is the only declaration.
#define func_0204ee64(args) func_0204ee64_legacy(args)
