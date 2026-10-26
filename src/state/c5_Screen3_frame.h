#pragma once

template<class T>
static inline bool Screen3_AdvanceFrame(u32 limit, T** work)
{
    (*work)->frame++;
    return (*work)->frame >= limit;
}
