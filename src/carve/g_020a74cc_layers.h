#pragma once

struct ScreenTransitionLayer {
    unsigned char pad00[3];
    unsigned char visible;
    unsigned char pad04[0x24];
    int mode;
    int pad2c;
    int x, y;
    unsigned char tail[0x20];
};
struct ScreenTransitionScene {
    unsigned char prefix[0x43c];
    ScreenTransitionLayer layers[24];
};
struct ScreenTransitionSubScene {
    unsigned char prefix[0x40c];
    ScreenTransitionLayer layers[24];
};
static inline ScreenTransitionLayer* ScreenTransitionLayerAt(ScreenTransitionLayer* layers, unsigned char index)
{
    return &layers[index];
}
