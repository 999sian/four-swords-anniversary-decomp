#ifndef RESOURCE_COPY_RECORDS_H
#define RESOURCE_COPY_RECORDS_H
#include "region.h"
/* Explicit masks and 12-byte traversal in func_02029f10/func_02029fe8. */
enum { RESOURCE_COPY_ALWAYS = 10, RESOURCE_COPY_STOP = 13 };
enum { MAIN_BG_VRAM = 0x06000000, MAIN_OBJ_VRAM = 0x06400000 };
/* Fixed RAM buffers consumed by MM06_BlitCopy and FileSlot_AssignIcons.
 * These original words have no modeled relocation; retain their regional
 * fixed-address representation without inventing linker references. */
enum {
    MM06_HALFWORD_PLANE_B = REGW(0x021369a0, 0x02136980, 0x02136a60),
    ICON_TILE_PAGE_0 = REGW(0x02140fa0, 0x02140f80, 0x02141060),
    ICON_TILE_PAGE_1 = REGW(0x02148fa0, 0x02148f80, 0x02149060),
    ICON_TILE_PAGE_2 = REGW(0x02150fa0, 0x02150f80, 0x02151060)
};
typedef struct MainVramResourceCopyRecord {
    unsigned int resourceId : 24;
    unsigned int typeFilter : 4;
    unsigned int unusedHeaderBits : 3;
    unsigned int hasNext : 1;
    void* destination;
    unsigned int cachedCopyBytes : 31;
    unsigned int lz16Packed : 1;
} MainVramResourceCopyRecord;
typedef char MainVramResourceCopyRecord_size_check[(sizeof(MainVramResourceCopyRecord)==12)?1:-1];
extern MainVramResourceCopyRecord data_020d491c[8];
extern MainVramResourceCopyRecord data_020d4988[3];
extern MainVramResourceCopyRecord data_020d4a1c[16];
extern MainVramResourceCopyRecord data_020d4b00[73];
extern MainVramResourceCopyRecord data_0210389c[12];
extern MainVramResourceCopyRecord data_02103abc[25];
extern MainVramResourceCopyRecord* data_0210392c[43];
#endif
