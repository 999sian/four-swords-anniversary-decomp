#pragma once

// Save slot data shared by UI display and wireless advertising.
struct SrcB {
    unsigned int flags;
    unsigned char pad4, b5;
    unsigned short h6;
    char pad8[16];
    int f24;
    char pad2[52];
};
struct Sel { char pad[4]; unsigned char idx; };
