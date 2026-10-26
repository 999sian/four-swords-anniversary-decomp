#pragma once

struct ModeConfig_0202a9a0 {
    unsigned char mode, submode;
    unsigned char pad02[0x8e - 2];
    unsigned char flag8e;
    unsigned char pad8f;
    unsigned char options;
};

struct BgLayers_0202a9a0 {
    unsigned short control, pad02[3];
    unsigned short bg0control, bg0x, bg0y, pad0e[3];
    unsigned short bg1control, bg1x, bg1y, pad1a[3];
    unsigned short bg2control, bg2x, bg2y;
};
