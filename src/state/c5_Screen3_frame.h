#pragma once

static inline u32 Screen3_AdvanceFrame(Screen3Work** work)
{
    (*work)->frame++;
    return (*work)->frame;
}
