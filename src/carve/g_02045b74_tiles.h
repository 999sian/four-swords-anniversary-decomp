#pragma once
extern "C" void func_02015b10(...);
struct StageTileBuffer {
    unsigned int words[1024];
    void clear() { func_02015b10(0, words, sizeof(words)); }
};
// The tile buffer is data; upgrade the staging function declaration.
#define g_tiles(...) g_tiles_legacy(__VA_ARGS__); extern "C" StageTileBuffer g_tiles
