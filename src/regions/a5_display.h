#ifndef A5_DISPLAY_H
#define A5_DISPLAY_H
struct A5DisplayState {
    unsigned char unk_00[0x8e];
    unsigned char mode;
    unsigned char getMode() const { return mode; }
};
#endif
