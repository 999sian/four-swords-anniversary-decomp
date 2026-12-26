#include "../region.h"
#include "../data/s1_DataMgr.h"

// The preceding Thumb sprite handlers share this PC-relative literal pool.
// The four loads at 0208bb96/bbca/bbfa/bc52 use the last four fields;
// 0208bcc4 is not a separate function.
typedef void (*SpriteHandler)();
struct SpriteOffset { signed char x, y; };
struct SpriteOffsets {
    SpriteOffset lastDirection[4];
    const SpriteOffset* directions[4];
};

extern "C" {
    extern SpriteHandler data_0211aa70[6], data_0211aa88[3], s_dataManager_rodata_start[3];
    extern const u8 data_0215afa4[];
    extern const u16 data_0211a370[];
    extern const SpriteOffsets data_0211aab8;
    extern void* data_0211aad8[2]; // ResBase destructor entries
}

struct SpriteLiterals {
    const unsigned flag, threshold;
    const SpriteHandler* const handlers;
    const SpriteHandler* const states;
    const unsigned clearFlags, effect;
    const u8* const tiles;
    const u16* const tileMasks;
    const unsigned baseSpeed, clearActive;
    const SpriteHandler* const updateStates;
    const int initialStep;
    const SpriteOffset* const* const offsets;
    const int nextStep;
};

#pragma define_section sprite_literals ".text" abs32 RW
#pragma section sprite_literals begin
SpriteLiterals spriteLiterals = {
    1 << 12, 0xfff8, data_0211aa70, data_0211aa88,
    0xf3ff, 0xd5, data_0215afa4, data_0211a370,
    1 << 8, 0xfffe, s_dataManager_rodata_start, 2 << 16,
    data_0211aab8.directions, 1 << 16
};
#pragma section sprite_literals end

// rom: 0x0208bcd4 _ZN7ResBaseC2Ev
extern "C" void _ZN7ResBaseC2Ev(void* self)
{
    *(void***)self = data_0211aad8;
}
