#include "text_display_descriptor.h"
extern unsigned char data_020ddbac[];
/* Screens 4 and 5 share four message records; first sub-BG color base is 15.
 * Keep writable because the loader retains this original descriptor address. */
#define gScreen45TextDisplayDescriptor data_0211c168
TextDisplayDescriptor gScreen45TextDisplayDescriptor = {
    1024,
    TEXT_DISPLAY_UNIT_COLORS, TEXT_DISPLAY_UNIT_COLORS,
    TEXT_DISPLAY_COLOR15_FIRST, TEXT_DISPLAY_UNIT_COLORS,
    {0,0,0,0}, {0,0,0,0}, 0, 0,
    {{0,0,0}}, 0, 0, {{0,0,0}}, 0, 0,
    {0,0,0,0}, 0, 0, 4, data_020ddbac
};
