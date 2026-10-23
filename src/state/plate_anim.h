#pragma once

struct PlateObj {
    unsigned char pad00[0x28];
    int mode;
    unsigned int pad2c;
    int x, y;
    unsigned char pad38[0x20];
};
struct PlateG { unsigned char pad00[0x724]; PlateObj obj[2]; };
struct SubG { unsigned char pad00[0xc24]; PlateObj obj[2]; };
