#ifndef G_02045B74_KEYS_H
#define G_02045B74_KEYS_H
#include "g_02045b74_stage.h"

extern "C" unsigned short data_0212c58c[], data_0212c584[];

// Clears both key-state arrays (current and previous).
static inline void Mode2_ClearKeys(unsigned short value)
{
    for (unsigned char i = 0; i < 4; i++) {
        ((volatile unsigned short*)data_0212c58c)[i] = value;
        ((volatile unsigned short*)data_0212c584)[i] = ((volatile unsigned short*)data_0212c58c)[i];
    }
}

#endif
