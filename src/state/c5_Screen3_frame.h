template<class Work> static inline bool Screen3_AdvanceFrameCheck(unsigned int limit, Work** owner)
{
    unsigned short next = (*owner)->frame + 1;
    (*owner)->frame = next;
    return (*owner)->frame < limit;
}
