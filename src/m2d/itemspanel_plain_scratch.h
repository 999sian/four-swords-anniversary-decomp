#pragma once
#include "itemspanel_plain_proto.h"
struct ItemsPanelPlainScratch {
    volatile int start;
    NNSG2dTextDir dir;
    ntmv::m2d::Point size;
    ntmv::m2d::Point pos;
};
