#include "text_display_descriptor.h"
extern unsigned char data_02125560[];
/* 71 glyph display records; its caller replaces sub BG1 screen base. */
#define gNameEntryTextDisplayDescriptor data_0212510c
TextDisplayDescriptor gNameEntryTextDisplayDescriptor = {
    1024,
    TEXT_DISPLAY_UNIT_COLORS, TEXT_DISPLAY_UNIT_COLORS,
    TEXT_DISPLAY_UNIT_COLORS, TEXT_DISPLAY_UNIT_COLORS,
    {0,0,0,0}, {0,0,0,0}, 0, 0,
    {{0,0,0}}, 0, 0, {{0,0,0}}, 0, 0,
    {0,0,0,0}, 0, 0, 71, data_02125560
};
