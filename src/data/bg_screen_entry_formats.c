/* func_020a58d0 supplies the three DISPCNT BG-mode bits (0..7).
 * func_020a5a44 indexes mode*16 + bg*4 for the four hardware BGs.
 * func_020a55d0/func_020a590c interpret values 0,1,2 as blocked
 * 16-bit, linear 8-bit, and linear 16-bit tile-map entries respectively.
 * Value 3 at mode6/BG2 and -1 elsewhere take the unsupported path;
 * their distinct original encodings are retained. Both 16-bit writers
 * combine a character index with the palette bank in bits12..15. */
enum BgScreenEntryFormat {
    BG_SCREEN_UNAVAILABLE = -1,
    BG_SCREEN_BLOCKED_16 = 0,
    BG_SCREEN_LINEAR_8 = 1,
    BG_SCREEN_LINEAR_16 = 2,
    BG_SCREEN_MODE6_BG2_UNSUPPORTED = 3
};
#define gBgScreenEntryFormats data_020de6fc
int gBgScreenEntryFormats[8][4] = {
    { BG_SCREEN_BLOCKED_16, BG_SCREEN_BLOCKED_16, BG_SCREEN_BLOCKED_16, BG_SCREEN_BLOCKED_16 },
    { BG_SCREEN_BLOCKED_16, BG_SCREEN_BLOCKED_16, BG_SCREEN_BLOCKED_16, BG_SCREEN_LINEAR_8 },
    { BG_SCREEN_BLOCKED_16, BG_SCREEN_BLOCKED_16, BG_SCREEN_LINEAR_8, BG_SCREEN_LINEAR_8 },
    { BG_SCREEN_BLOCKED_16, BG_SCREEN_BLOCKED_16, BG_SCREEN_BLOCKED_16, BG_SCREEN_LINEAR_16 },
    { BG_SCREEN_BLOCKED_16, BG_SCREEN_BLOCKED_16, BG_SCREEN_LINEAR_8, BG_SCREEN_LINEAR_16 },
    { BG_SCREEN_BLOCKED_16, BG_SCREEN_BLOCKED_16, BG_SCREEN_LINEAR_16, BG_SCREEN_LINEAR_16 },
    { BG_SCREEN_UNAVAILABLE, BG_SCREEN_UNAVAILABLE, BG_SCREEN_MODE6_BG2_UNSUPPORTED, BG_SCREEN_UNAVAILABLE },
    { BG_SCREEN_UNAVAILABLE, BG_SCREEN_UNAVAILABLE, BG_SCREEN_UNAVAILABLE, BG_SCREEN_UNAVAILABLE },
};
