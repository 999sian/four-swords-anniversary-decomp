#include "bg_text_display_records.h"
/* data_02124c50 supplies count 3/pointer at +0x44c/+0x450.
 * The three-entry render loop writes the same 52-byte BG records,
 * including request ID, canvas pixel pointer, geometry and signed bearings. */
enum { CLASS_BG_PROVIDER_REQUEST_BASE = 9000 };
#define gClassBgTextDisplayRecords data_02124bb4
NameEntryDisplayRecord gClassBgTextDisplayRecords[3] = {
    { CLASS_BG_PROVIDER_REQUEST_BASE + 0, BG_TEXT_DISPLAY_SUB_BG1, 0, 800, 8, 4, 11, 2, 15, 0, 3, 0, 0, 0 },
    { CLASS_BG_PROVIDER_REQUEST_BASE + 1, BG_TEXT_DISPLAY_SUB_BG1, 0, 828, 8, 10, 11, 2, 15, 0, 3, 0, 0, 0 },
    { CLASS_BG_PROVIDER_REQUEST_BASE + 2, BG_TEXT_DISPLAY_SUB_BG1, 0, 856, 8, 16, 11, 2, 15, 0, 3, 0, 0, 0 },
};
