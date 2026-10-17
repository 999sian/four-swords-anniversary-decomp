#include "text_display_descriptor.h"
extern unsigned char data_02126440[];
/* Eight provider OBJ records; its caller replaces subObjOamBase at runtime. */
#define gProviderObjTextDisplayDescriptor data_021265e0
TextDisplayDescriptor gProviderObjTextDisplayDescriptor = {
    1024,
    TEXT_DISPLAY_UNIT_COLORS, TEXT_DISPLAY_UNIT_COLORS,
    TEXT_DISPLAY_UNIT_COLORS, TEXT_DISPLAY_COLOR15_FIRST,
    {0,0,0,0}, {0,0,0,0}, 0, 0,
    {{0,0,0}}, 0, 0, {{0,0,0}}, 0, 0,
    {0,0,0,0}, 0, 0, 8, data_02126440
};
