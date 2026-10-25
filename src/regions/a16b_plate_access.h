#pragma once
#include "a16b_proto.h"

#pragma push
#pragma opt_propagation off
static inline void PlateSetLinked(PlateBits* const& word, unsigned int linked)
{
    word->linked = linked;
}

static inline void PlateClearStatus(PlateBits* const& word)
{
    word->players = 0;
    word->f4 = 0;
    word->linked = 0;
    word->f8 = 0;
}
#pragma pop
