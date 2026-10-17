// Tagged "value" nodes (17 kinds, vtable 0x0211ad34..0x0211af74) dispatching to a Visitor with 18 slots.
#pragma once
struct Cursor;
struct Visitor {
    virtual void v0(Cursor*); virtual void v1(); virtual void v2(int); virtual void v3(int); virtual void v4();
    virtual void v5(int); virtual void v6(); virtual void v7(int); virtual void v8(int); virtual void v9(int);
    virtual void v10(int); virtual void v11(); virtual void v12(); virtual void v13(int); virtual void v14(int);
    virtual void v15(Cursor*); virtual void v16(); virtual void v17();
};
extern "C" void FreeIfNonNull(void*); // 0x0200c748
struct Value {
    virtual void vf00(); virtual Value* vf01(); virtual int vf02(); virtual int vf03();
    virtual int vf04(Cursor*); virtual int vf05(Visitor*, int);
};
