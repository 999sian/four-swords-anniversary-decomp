/* Actor_UpdateI computes ((Rand32 << 29) >> 28), a byte offset equal to
 * (Rand32 & 7) * 2, then loads an unsigned halfword into actor+0x70.
 * Actor_UpdateE decrements a nonzero halfword counter when its earlier
 * phase gate permits the update. These are counter ticks, not a claim of
 * a fixed wall-clock/frame duration. Repeated values preserve selectors. */
unsigned short data_020d0ac2[8] = { 240, 180, 240, 120, 180, 300, 360, 240 };
