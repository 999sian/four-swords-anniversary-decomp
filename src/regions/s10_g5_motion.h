#pragma once
struct S10G5Motion {
    u8 pad00[0xa]; u8 f0a, f0b; u32 f0c;
    u8 pad10[8]; u8 f18; u8 pad19[0x17];
    union { s32 x; struct { u16 xFraction; s16 xInteger; }; };
    union { s32 y; struct { u16 yFraction; s16 yInteger; }; };
    u8 pad38[0x3a]; u16 f72, f74, f76;
    u8 pad78[4]; u16 f7c;
};
struct S10G5Slot { S10G5Motion* actor; u8 pad04[0x90]; };
