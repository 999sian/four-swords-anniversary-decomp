#pragma once

// g_020ad020.cpp's legacy `void func_020ad528(void)` declarations predate its real signature
// (it takes the scene owner and returns the sub-screen tail it set up): each becomes the real one.
#define func_020ad528(...) func_020ad528_legacy(void); extern "C" void* func_020ad528(void* self)
