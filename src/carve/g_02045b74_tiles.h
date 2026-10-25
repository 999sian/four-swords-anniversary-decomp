#pragma once
// The tile buffer is data; upgrade the staging function declaration.
#define g_tiles(...) g_tiles_legacy(__VA_ARGS__); extern "C" unsigned char g_tiles[]
