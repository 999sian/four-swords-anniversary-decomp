/* func_02029b38 calls func_02029ab8 with count11. Each12-byte row maps
 * an original palette resource ID to selector1..5 alternatives. Selector0
 * retains input; explicit selector cases bound every alternative offset.
 * GameContext::getData resolves the selected resource. a5_2029c60 copies
 * or transforms16-color BGR555 palette banks in32-byte blocks. */
typedef struct PaletteResourceLowVariants {
    unsigned short originalId;
    unsigned short idForSelector1;
    unsigned short idForSelector2;
    unsigned short idForSelector3;
    unsigned short idForSelector4;
    unsigned short idForSelector5;
} PaletteResourceLowVariants;
typedef char PaletteResourceLowVariants_size_check[(sizeof(PaletteResourceLowVariants)==12)?1:-1];
PaletteResourceLowVariants data_020cfa38[11] = {
    { 0, 72, 83, 0, 72, 0 },
    { 13, 73, 84, 13, 73, 13 },
    { 11, 74, 85, 11, 74, 11 },
    { 31, 75, 86, 31, 75, 31 },
    { 12, 76, 87, 12, 76, 12 },
    { 2, 77, 88, 2, 77, 2 },
    { 1, 79, 90, 1, 79, 1 },
    { 8, 80, 91, 8, 80, 8 },
    { 9, 81, 92, 9, 81, 9 },
    { 10, 82, 93, 10, 82, 10 },
    { 3, 78, 89, 3, 78, 3 },
};
