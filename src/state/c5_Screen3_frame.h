#pragma once

template<class Work>
static inline u32 Screen3_AdvanceFrame(Work** work)
{
    (*work)->frame++;
    return (*work)->frame;
}
