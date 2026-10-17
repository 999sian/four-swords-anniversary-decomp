#include "bg_text_display_records.h"
/* Screen4 and Screen5 submit data_0211c168 to func_020a2b14.
 * Descriptor +0x44c/+0x450 supplies count 4 and this 52-byte BG record array. */
enum { SCREEN45_FIRST_MESSAGE_ID = 2116 };
#define gScreen45BgTextDisplayRecords data_020ddbac
NameEntryDisplayRecord gScreen45BgTextDisplayRecords[4] = {
    { SCREEN45_FIRST_MESSAGE_ID + 0, BG_TEXT_DISPLAY_SUB_BG1, 0, 800, 8, 4, 9, 2, 0, 0, 3, 0, 0, 0 },
    { SCREEN45_FIRST_MESSAGE_ID + 1, BG_TEXT_DISPLAY_SUB_BG1, 0, 818, 8, 8, 9, 2, 0, 0, 3, 0, 0, 0 },
    { SCREEN45_FIRST_MESSAGE_ID + 2, BG_TEXT_DISPLAY_SUB_BG1, 0, 836, 8, 12, 9, 2, 0, 0, 3, 0, 0, 0 },
    { SCREEN45_FIRST_MESSAGE_ID + 3, BG_TEXT_DISPLAY_SUB_BG1, 0, 854, 8, 16, 9, 2, 0, 0, 3, 0, 0, 0 },
};
