#ifndef G_02045B74_STAGE_H
#define G_02045B74_STAGE_H

extern "C" unsigned char data_0212c5ec[];        // saved stage record
extern "C" unsigned short data_0212c540;
extern "C" unsigned int data_0212c558;
extern "C" unsigned int data_0212c54c;

// g_0212c7c8 view
struct StageState {
    unsigned char unk00, kind;
    unsigned char pad02[6];
    unsigned int stage;
    unsigned int rec[4];
    unsigned int timer;
    unsigned char pad20[6];
    unsigned short unk26;
    unsigned char pad28[0x28];
    unsigned char count;
    unsigned char pad51;
    unsigned char unk52;
    unsigned char pad53[5];
    unsigned char b58[4];
    unsigned char v5c[4];
    unsigned char b60[4];
    unsigned char b64[4];
    unsigned char b68[4];
    unsigned char unk6c;
    unsigned char flags6d;
    unsigned char ready6e;
    unsigned char seen6f;
    unsigned char pad70[0x10];
    unsigned short unk80, unk82;
    unsigned char pad84[8];
    unsigned char loaded;
};

// data_0212c5ec
struct SavedStage {
    unsigned int stage;
    unsigned int rec[4];
    unsigned char b14[4];
    unsigned char b18[4];
    unsigned char b1c[4];
    unsigned char b20[4];
    unsigned char bits[4];
    unsigned char count;
};

extern "C" void func_02015b10(...);
// MI_CpuClear32-style wrapper
static inline void Stage_CpuClear32(void* dest, unsigned int size) { func_02015b10(0, dest, size); }
static inline void Stage_CpuFill32(void* dest, unsigned int data, unsigned int size) { func_02015b10(data, dest, size); }
static inline void Stage_CpuClear32b(void* dest, unsigned int size) { Stage_CpuFill32(dest, 0, size); }
static inline void Stage_ResetCounters(unsigned short* counter, unsigned int* first, unsigned int* second, unsigned int zero) {
    *counter = zero;
    *second = zero;
    *first = zero;
}

// En_table record +0x3e
struct PFlags { unsigned char a : 2; unsigned char b : 2; unsigned char c : 2; };
struct StagePlayer {
    unsigned char pad00[0x3e];
    PFlags flags;
    unsigned char pad3f[0x55];
};

#endif
