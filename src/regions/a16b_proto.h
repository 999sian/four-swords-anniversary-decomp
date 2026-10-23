#pragma once

// a16b.cpp's legacy `void func_0204ee64(void)` declarations predate its real signature
// (see main.cpp: int func_0204ee64(void*, int)): each one becomes the real declaration.
// Wireless status halfwords at data_02171e3c[4..5], snapshotted by func_0204ee64.
struct WStatus {
    u16 lo : 2;
    u16 b2 : 1;
    u16 b3 : 1;
    u16 lv : 2;
    u16 b6 : 1;
    u16 b7 : 1;
    u16 hi : 8;
    u16 extra;
};
// Player-plate word at 0x0216fb34: connected-player nibble and the sync flag.
struct PlateBits {
    u32 cur : 4;
    u32 b4 : 3;
    u32 sync : 1;
    u32 rest : 24;
};

#define func_0204ee64(...) func_0204ee64_legacy(void); extern "C" int func_0204ee64(void* slots, int flag)
