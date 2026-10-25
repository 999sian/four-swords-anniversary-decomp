#pragma once
#include "regiona7.h"
#pragma push
#pragma opt_propagation off
static inline void WirelessAdvertClearKind(WirelessAdvert* advert)
{
    advert->kind = 0;
}
#pragma pop
