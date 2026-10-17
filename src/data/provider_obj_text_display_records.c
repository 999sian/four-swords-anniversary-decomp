/* Eight provider text records for sub-engine OBJ display kind 14.
 * Cls_0212640c_vf03 submits data_021265e0 to func_020a2b14:
 * descriptor+0x44c explicitly supplies count 8, descriptor+0x450 this array.
 * func_020a2f1c reads 52-byte records; its kind 14 path configures sub OBJ,
 * which interprets the last fields as priority/OAM index/color-depth flag.
 * These differ from the shared format's BG object-offset/priority fields. */
enum { PROVIDER_TEXT_REQUEST_BASE = 9000, PROVIDER_TEXT_SUB_OBJ = 14 };
typedef struct ProviderObjTextDisplayRecord {
    int requestId;                   /* +0x00 provider text request */
    int displayKind;                 /* +0x04 sub-engine OBJ */
    void* characterPixels;           /* +0x08 null selects hardware OBJ base */
    unsigned int characterTileIndex; /* +0x0c character data tile index */
    int screenPixelX;                /* +0x10 OBJ screen X in pixels */
    int screenPixelY;                /* +0x14 OBJ screen Y in pixels */
    int canvasTilesWide;             /* +0x18 canvas width in 8-pixel tiles */
    int canvasTilesHigh;             /* +0x1c canvas height in 8-pixel tiles */
    unsigned int paletteBank;        /* +0x20 OBJ attr2 palette bits 12..15 */
    short textOffsetX;               /* +0x24 signed pixel text bearing */
    short textOffsetY;               /* +0x26 signed pixel text bearing */
    unsigned int objectPriority;     /* +0x28 OBJ attr2 priority bits 10..11 */
    unsigned int oamEntryBase;       /* +0x2c first eight-byte OAM entry */
    unsigned int color256;           /* +0x30 nonzero selects 256-color; zero 4bpp */
} ProviderObjTextDisplayRecord;
typedef char ProviderObjTextDisplayRecord_size_check[(sizeof(ProviderObjTextDisplayRecord)==52)?1:-1];
#define gProviderObjTextDisplayRecords data_02126440
ProviderObjTextDisplayRecord gProviderObjTextDisplayRecords[8] = {
    { PROVIDER_TEXT_REQUEST_BASE + 0, PROVIDER_TEXT_SUB_OBJ, 0, 0, 56, 40, 12, 2, 6, 2, 2, 1, 0, 0 },
    { PROVIDER_TEXT_REQUEST_BASE + 1, PROVIDER_TEXT_SUB_OBJ, 0, 16, 168, 40, 10, 2, 6, 2, 2, 1, 12, 0 },
    { PROVIDER_TEXT_REQUEST_BASE + 2, PROVIDER_TEXT_SUB_OBJ, 0, 64, 56, 80, 12, 2, 6, 2, 2, 1, 3, 0 },
    { PROVIDER_TEXT_REQUEST_BASE + 3, PROVIDER_TEXT_SUB_OBJ, 0, 80, 168, 80, 10, 2, 6, 2, 2, 1, 15, 0 },
    { PROVIDER_TEXT_REQUEST_BASE + 4, PROVIDER_TEXT_SUB_OBJ, 0, 128, 56, 120, 12, 2, 6, 2, 2, 1, 6, 0 },
    { PROVIDER_TEXT_REQUEST_BASE + 5, PROVIDER_TEXT_SUB_OBJ, 0, 144, 168, 120, 10, 2, 6, 2, 2, 1, 18, 0 },
    { PROVIDER_TEXT_REQUEST_BASE + 6, PROVIDER_TEXT_SUB_OBJ, 0, 192, 56, 160, 12, 2, 6, 2, 2, 1, 9, 0 },
    { PROVIDER_TEXT_REQUEST_BASE + 7, PROVIDER_TEXT_SUB_OBJ, 0, 208, 168, 160, 10, 2, 6, 2, 2, 1, 21, 0 },
};
