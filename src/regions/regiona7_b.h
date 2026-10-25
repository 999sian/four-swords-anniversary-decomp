#pragma once
static inline Cam* StateMachineScrollCamera(void)
{
    return (Cam*)REGW(0x0212c648, 0x0212c628, 0x0212c708);
}
