#ifndef A5_ITEM_WOBBLE_VIEW_H
#define A5_ITEM_WOBBLE_VIEW_H
static inline s32 Item_wobbleIndexView(const Item* item, s32* next)
{
    s32 frame = item->frame;
    s32 quarter = frame / 4;
    *next = frame;
    ++*next;
    enum WobPeriod { WobNegative = -1, WobFive = 5 };
    WobPeriod period = WobFive;
    s32 quotient = quarter / 5;
    quotient = (s32)((s64)quotient * period);
    return quarter - quotient;
}
#endif
