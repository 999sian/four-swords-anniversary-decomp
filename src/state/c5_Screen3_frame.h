#pragma once
static inline bool Screen3_AdvanceFrame(u32 limit, Screen3Work** work)
{
    (*work)->frame++;
    return (*work)->frame < limit;
}
