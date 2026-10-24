#pragma once

// a16b.cpp's legacy `void func_0204ee64(void)` declarations predate its real signature
// (see main.cpp: int func_0204ee64(void*, int)): each one becomes the real declaration.
// Wireless status halfwords at data_02171e3c[4..5], snapshotted by func_0204ee64.
struct WStatus {
    unsigned short f0 : 2;
    unsigned short f2 : 1;
    unsigned short f3 : 1;
    unsigned short level : 2;
    unsigned short f6 : 1;
    unsigned short f7 : 1;
    unsigned short f8 : 8;
    unsigned short extra;
};
// Wireless control halfword at 0x02171e44.
struct WCtl {
    unsigned short f0 : 14;
    unsigned short f14 : 1;
    unsigned short f15 : 1;
};
// Player-plate word at 0x0216fb34: connected-player nibble and the link flag.
struct PlateBits {
    unsigned long players : 4;
    unsigned long f4 : 3;
    unsigned long linked : 1;
    unsigned long f8 : 24;
};

#define func_0204ee64(...) func_0204ee64_legacy(void); extern "C" int func_0204ee64(void* slots, int flag)
