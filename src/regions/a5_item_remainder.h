#pragma once
// Five-frame wobble cycle, indexed after the frame counter is quartered.
static inline s32 Item_wobbleRemainder(const s32 quarter)
{
    enum WobPeriod { WobNegative=-1, WobFive=5 };
    WobPeriod period=WobFive;
    s32 quotient=quarter/5;
    quotient=(s32)((s64)quotient*period);
    return quarter-quotient;
}
