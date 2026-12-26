#pragma once

struct S10G5TileActor {
    u8 pad00[0xA]; u8 f0a, f0b; u32 f0c; u8 pad10[4];
    u8 f14, f15, f16, f17, f18; u8 pad19[3]; u32 f1c;
    u8 pad20[0xB]; u8 f2b; u8 pad2c[6]; s16 x; u8 pad34[2]; s16 y;
    u8 pad38[0x18]; u16 f50; u8 pad52[0xE]; u32 f60;
    u16 f64, f66; u8 f68; u8 pad69[7]; u16 f70;
    u8 f72, pad73; u32 f74; s16 f78, f7a; u16 f7c, f7e;
};
#pragma once
struct S10G5TileActor {
    u8 pad00[0xA]; u8 f0a, f0b; u32 f0c; u8 pad10[4];
    u8 f14, f15, f16, f17, f18; u8 pad19[3]; u32 f1c;
    u8 pad20[0xB]; u8 f2b; u8 pad2c[6]; s16 x; u8 pad34[2]; s16 y;
    u8 pad38[0x18]; u16 f50; u8 pad52[0xE]; u32 f60;
    u16 f64, f66; u8 f68; u8 pad69[7]; u16 f70;
    u8 f72, pad73; u32 f74; s16 f78, f7a; u16 f7c, f7e;
};
