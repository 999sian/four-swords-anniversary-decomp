#include "text_display_descriptor.h"
extern unsigned char data_02124bb4[];
/* Three provider BG records, using default hardware screen and OAM bases. */
#define gSlotTextDisplayDescriptor data_02124c50
TextDisplayDescriptor gSlotTextDisplayDescriptor = {
    1024,
    TEXT_DISPLAY_UNIT_COLORS, TEXT_DISPLAY_UNIT_COLORS,
    TEXT_DISPLAY_UNIT_COLORS, TEXT_DISPLAY_UNIT_COLORS,
    {0,0,0,0}, {0,0,0,0}, 0, 0,
    {{0,0,0}}, 0, 0, {{0,0,0}}, 0, 0,
    {0,0,0,0}, 0, 0, 3, data_02124bb4
};
