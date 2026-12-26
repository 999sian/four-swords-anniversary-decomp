// Tagged "value" nodes (17 kinds, vtable 0x0211ad34..0x0211af74) dispatching to a Visitor with 18 slots.
#pragma once
#include "list_visitor.h"
extern "C" void FreeIfNonNull(void*); // 0x0200c748
struct Value {
    virtual void vf00(); virtual Value* vf01(); virtual int vf02(); virtual int vf03();
    virtual int vf04(Cursor*); virtual int vf05(Visitor*, int);
};
