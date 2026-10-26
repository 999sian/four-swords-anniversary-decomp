#pragma once

template<class Work>
static inline bool Screen3_FrameReached(Work** work, u32 limit)
{
    (*work)->frame++;
    return (*work)->frame >= limit;
}
