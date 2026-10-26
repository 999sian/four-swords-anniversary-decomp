#pragma once

enum ItemWobbleFrame { ItemWobbleNegative = -1 };

static inline s32 Item_wobbleIndex(ItemWobbleFrame frame, s32* next)
{
    s32 quarter = frame / 4;
    *next = frame;
    ++*next;
    enum WobPeriod { WobNegative = -1, WobFive = 5 };
    WobPeriod period = WobFive;
    s32 quotient = quarter / 5;
    quotient = (s32)((s64)quotient * period);
    return quarter - quotient;
}
