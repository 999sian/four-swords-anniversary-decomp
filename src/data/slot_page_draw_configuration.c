/* Slot-page input navigation and ten counted BG tile painters.
 * func_020a94b4 copies exactly 12 navigation bytes, indexes four directions
 * per selection, and treats -1 as staying put. func_020a8904 copies exactly
 * 80 painter bytes and calls ten records of stride eight.
 * Two alignment bytes per painter are compiler padding, uncredited. */
enum { PICKER_STAY = -1 };
#define gSlotPickerDirections Picker4Table
/* Columns are up, down, left, right. Values are target selection IDs. */
signed char gSlotPickerDirections[3][4] = {
    {PICKER_STAY, 1, PICKER_STAY, PICKER_STAY},
    {0, PICKER_STAY, PICKER_STAY, 2},
    {0, PICKER_STAY, 1, PICKER_STAY}
};

typedef void (*SlotPagePainter)(int tileX, int tileY, int value, int tilemapBase);
extern void _Z15Gfx_LoadTileSetiiii(int,int,int,int);
extern void _Z16Gfx_LoadTileSetBiiii(int,int,int,int);
extern void _Z10MapRange6Eiiii(int,int,int,int);
extern void _Z10MapRange70iiii(int,int,int,int);
extern void _Z10MapRange72iiii(int,int,int,int);
extern void _Z10MapRange74iiii(int,int,int,int);
extern void _Z10MapRange76iiii(int,int,int,int);
extern void _Z9MapMode7Biiii(int,int,int,int);
extern void _Z9MapMode7Ciiii(int,int,int,int);
extern void _Z9MapMode7Diiii(int,int,int,int);
typedef struct SlotPageDrawRecord {
    unsigned char tileX;
    unsigned char tileY; /* adds selection row index * six before dispatch */
    SlotPagePainter draw;
} SlotPageDrawRecord;
typedef char SlotPageDrawRecord_size_check[(sizeof(SlotPageDrawRecord)==8)?1:-1];
#define gSlotPageDrawRecords PageDrawTable
SlotPageDrawRecord gSlotPageDrawRecords[10] = {
    {21,6,_Z15Gfx_LoadTileSetiiii},
    {22,5,_Z16Gfx_LoadTileSetBiiii},
    {8,6,_Z10MapRange6Eiiii},
    {10,6,_Z10MapRange70iiii},
    {2,5,_Z10MapRange72iiii},
    {13,6,_Z10MapRange74iiii},
    {15,6,_Z10MapRange76iiii},
    {26,4,_Z9MapMode7Biiii},
    {27,4,_Z9MapMode7Ciiii},
    {28,4,_Z9MapMode7Diiii}
};
