#pragma once

enum ItemWobblePeriod { ItemWobbleNegative = -1, ItemWobbleFive = 5 };

static inline s32 Item_wobbleIndex(const s32 quarter, ItemWobblePeriod period)
{
    s32 quotient = quarter / 5;
    quotient = (s32)((s64)quotient * period);
    return quarter - quotient;
}
