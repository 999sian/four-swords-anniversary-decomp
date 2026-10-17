/* func_02029fe8 scans three 12-byte low-selector rows or five 10-byte
 * high-selector rows before looking up and copying/unpacking a resource.
 * Mode2_PaletteByType resets selector0, then assigns1..9 from stage/room
 * record byte+1. ApplyEntry calls that producer before the loading consumer.
 * func_02029b38 additionally scans six10-byte palette variant rows at
 * data_020cf97a. Selected IDs feed GameContext::getData and32-byte palette
 * bank transfers. The last2zero bytes are alignment only and uncredited. */
typedef struct ResourceCopyLowVariants {
    unsigned short originalId;
    unsigned short idForSelector1;
    unsigned short idForSelector2;
    unsigned short idForSelector3;
    unsigned short idForSelector4;
    unsigned short idForSelector5;
} ResourceCopyLowVariants;
typedef struct ResourceCopyHighVariants {
    unsigned short originalId;
    unsigned short idForSelector6;
    unsigned short idForSelector7;
    unsigned short idForSelector8;
    unsigned short idForSelector9;
} ResourceCopyHighVariants;
typedef struct ResourceCopyVariants {
    ResourceCopyLowVariants lowSelectors[3];
    ResourceCopyHighVariants highSelectors[5];
    ResourceCopyHighVariants paletteHighSelectors[6];
    unsigned short unreviewedAlignmentHalfword;
} ResourceCopyVariants;
typedef char ResourceCopyLowVariants_size_check[(sizeof(ResourceCopyLowVariants)==12)?1:-1];
typedef char ResourceCopyHighVariants_size_check[(sizeof(ResourceCopyHighVariants)==10)?1:-1];
typedef char ResourceCopyVariants_size_check[(sizeof(ResourceCopyVariants)==148)?1:-1];
ResourceCopyVariants data_020cf924 = {
    {
        { 180, 643, 651, 654, 643, 654 },
        { 184, 644, 652, 655, 644, 655 },
        { 645, 644, 653, 656, 644, 656 },
    },
    {
        { 180, 180, 657, 180, 180 },
        { 184, 184, 184, 184, 184 },
        { 185, 185, 658, 185, 185 },
        { 183, 183, 183, 183, 183 },
        { 182, 182, 182, 182, 182 },
    },
    {
        { 2, 2, 133, 2, 2 },
        { 1, 1, 135, 1, 1 },
        { 8, 8, 136, 8, 8 },
        { 9, 9, 137, 9, 9 },
        { 10, 10, 138, 10, 10 },
        { 3, 3, 134, 3, 3 },
    },
    0
};
