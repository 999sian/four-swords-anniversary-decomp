#pragma once
template <class Work>
static inline bool Screen3_AdvanceFrame(u32 limit, Work** work)
{
    (*work)->frame++;
    return (*work)->frame < limit;
}
