static inline bool Screen3_AdvanceFrameCheck(unsigned int limit, Screen3Work** owner)
{
    (*owner)->frame++;
    return (*owner)->frame < limit;
}
