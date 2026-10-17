#ifndef BG_TEXT_DISPLAY_RECORDS_H
#define BG_TEXT_DISPLAY_RECORDS_H
/* Shared 52-byte descriptor for the existing name-entry records and two
 * further consumer-counted sub-engine BG1 display arrays. */
enum { BG_TEXT_DISPLAY_SUB_BG1 = 11 };
typedef struct NameEntryDisplayRecord {
    int requestId;                    /* +0x00 message or provider request */
    int displayKind;                  /* +0x04 11 = sub-engine BG1 */
    void* characterPixels;            /* +0x08 null hardware base or canvas buffer */
    unsigned int characterTileIndex; /* +0x0c character tile base */
    int screenTileX;                  /* +0x10 BG tilemap column */
    int screenTileY;                  /* +0x14 BG tilemap row */
    int canvasTilesWide;              /* +0x18 canvas width in tiles */
    int canvasTilesHigh;              /* +0x1c canvas height in tiles */
    unsigned int paletteBank;         /* +0x20 BG tilemap palette bank */
    short textOffsetX;                /* +0x24 signed pixel bearing */
    short textOffsetY;                /* +0x26 signed pixel bearing */
    int objectOffsetX;                /* +0x28 offset for OBJ kinds */
    int objectOffsetY;                /* +0x2c offset for OBJ kinds */
    unsigned int objectPriority;      /* +0x30 OBJ priority bits 10..11 */
} NameEntryDisplayRecord;
typedef char NameEntryDisplayRecord_size_check[(sizeof(NameEntryDisplayRecord)==52)?1:-1];
#endif
