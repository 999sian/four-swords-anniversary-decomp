#pragma once

typedef void (*LoadFn)(unsigned int, unsigned int, unsigned int);
struct LoadFunctions { LoadFn fn[4]; };
struct Transfer { unsigned int size, offset, source; };
struct SubDisplay {
    unsigned char pad[0xd8];
    unsigned int scroll[4][2];
    int brightness, plane1, plane2, alpha1, alpha2;
};
struct ChrCounts {
    unsigned char pad[0x3014];
    unsigned int count[4];
};
