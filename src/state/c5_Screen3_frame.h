#pragma once

template<class T>
static inline u32 Screen3_AdvanceFrame(T** work)
{
    (*work)->frame++;
    return (*work)->frame;
}
