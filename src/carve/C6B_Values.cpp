#include "../region.h"
#include "../data/s5_Text.h"

struct C6BScalarValue : Value { int value; };

extern "C" void _ZdaPv(...);

// rom: 0x0208f394 _ZN12Cls_0211ae544vf01Ev
extern "C" void* _ZN12Cls_0211ae544vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f3a8 _ZN12Cls_0211af544vf05EP7Visitori
extern "C" int _ZN12Cls_0211af544vf05EP7Visitori(Value* self, Visitor* visitor, int index)
{ visitor->v16(); return 1; }

// rom: 0x0208f3c4 _ZN12Cls_0211ae544vf04EP6Cursor
extern "C" int _ZN12Cls_0211ae544vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f3cc _ZN12Cls_0211ae544vf03Ev
extern "C" int _ZN12Cls_0211ae544vf03Ev(void)
{ return 0; }

// rom: 0x0208f3d4 _ZN12Cls_0211aef44vf04EP6Cursor
extern "C" int _ZN12Cls_0211aef44vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f3dc _ZN12Cls_0211ae544vf00Ev
extern "C" void _ZN12Cls_0211ae544vf00Ev(void)
{ }

// rom: 0x0208f3e0 _ZN12Cls_0211aef44vf01Ev
extern "C" void* _ZN12Cls_0211aef44vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f3f4 _ZN12Cls_0211af344vf05EP7Visitori
extern "C" int _ZN12Cls_0211af344vf05EP7Visitori(Cls_0211af34* self, Visitor* visitor, int index)
{ visitor->v15(&self->cur); return 1; }

// rom: 0x0208f418 _ZN12Cls_0211aef44vf03Ev
extern "C" int _ZN12Cls_0211aef44vf03Ev(void)
{ return 0; }

// rom: 0x0208f420 _ZN12Cls_0211aef44vf02Ev
extern "C" int _ZN12Cls_0211aef44vf02Ev(void)
{ return 0; }

// rom: 0x0208f428 _ZN12Cls_0211ad544vf04EP6Cursor
extern "C" int _ZN12Cls_0211ad544vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f430 _ZN12Cls_0211aef44vf00Ev
extern "C" void _ZN12Cls_0211aef44vf00Ev(void)
{ }

// rom: 0x0208f434 _ZN12Cls_0211ad544vf01Ev
extern "C" void* _ZN12Cls_0211ad544vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f448 _ZN12Cls_0211af144vf05EP7Visitori
extern "C" int _ZN12Cls_0211af144vf05EP7Visitori(C6BScalarValue* self, Visitor* visitor, int index)
{ visitor->v14(self->value); return 1; }

// rom: 0x0208f46c _ZN12Cls_0211ad544vf02Ev
extern "C" int _ZN12Cls_0211ad544vf02Ev(void)
{ return 0; }

// rom: 0x0208f474 _ZN12Cls_0211ae744vf04EP6Cursor
extern "C" int _ZN12Cls_0211ae744vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f47c _ZN12Cls_0211ae744vf03Ev
extern "C" int _ZN12Cls_0211ae744vf03Ev(void)
{ return 0; }

// rom: 0x0208f484 _ZN12Cls_0211ad544vf00Ev
extern "C" void _ZN12Cls_0211ad544vf00Ev(void)
{ }

// rom: 0x0208f488 _ZN12Cls_0211ae744vf01Ev
extern "C" void* _ZN12Cls_0211ae744vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f49c _ZN12Cls_0211aef44vf05EP7Visitori
extern "C" int _ZN12Cls_0211aef44vf05EP7Visitori(C6BScalarValue* self, Visitor* visitor, int index)
{ visitor->v13(self->value); return 1; }

// rom: 0x0208f4c0 _ZN12Cls_0211ae144vf04EP6Cursor
extern "C" int _ZN12Cls_0211ae144vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f4c8 _ZN12Cls_0211ae144vf02Ev
extern "C" int _ZN12Cls_0211ae144vf02Ev(void)
{ return 0; }

// rom: 0x0208f4d0 _ZN12Cls_0211ae944vf04EP6Cursor
extern "C" int _ZN12Cls_0211ae944vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f4d8 _ZN12Cls_0211ae744vf00Ev
extern "C" void _ZN12Cls_0211ae744vf00Ev(void)
{ }

// rom: 0x0208f4dc _ZN12Cls_0211ae144vf01Ev
extern "C" void* _ZN12Cls_0211ae144vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f4f0 _ZN12Cls_0211aed44vf05EP7Visitori
extern "C" int _ZN12Cls_0211aed44vf05EP7Visitori(Value* self, Visitor* visitor, int index)
{ visitor->v12(); return 1; }

// rom: 0x0208f50c _ZN12Cls_0211ae944vf03Ev
extern "C" int _ZN12Cls_0211ae944vf03Ev(void)
{ return 0; }

// rom: 0x0208f514 _ZN12Cls_0211ae944vf02Ev
extern "C" int _ZN12Cls_0211ae944vf02Ev(void)
{ return 0; }

// rom: 0x0208f51c _ZN12Cls_0211adb44vf04EP6Cursor
extern "C" int _ZN12Cls_0211adb44vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f524 _ZN12Cls_0211ae144vf00Ev
extern "C" void _ZN12Cls_0211ae144vf00Ev(void)
{ }

// rom: 0x0208f528 _ZN12Cls_0211ae944vf01Ev
extern "C" void* _ZN12Cls_0211ae944vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f53c _ZN12Cls_0211aeb44vf05EP7Visitori
extern "C" int _ZN12Cls_0211aeb44vf05EP7Visitori(Value* self, Visitor* visitor, int index)
{ visitor->v11(); return 1; }

// rom: 0x0208f558 _ZN12Cls_0211adb44vf03Ev
extern "C" int _ZN12Cls_0211adb44vf03Ev(void)
{ return 0; }

// rom: 0x0208f560 _ZN12Cls_0211adb44vf02Ev
extern "C" int _ZN12Cls_0211adb44vf02Ev(void)
{ return 0; }

// rom: 0x0208f568 _ZN12Cls_0211af144vf04EP6Cursor
extern "C" int _ZN12Cls_0211af144vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f570 _ZN12Cls_0211ae944vf00Ev
extern "C" void _ZN12Cls_0211ae944vf00Ev(void)
{ }

// rom: 0x0208f574 _ZN12Cls_0211adb44vf01Ev
extern "C" void* _ZN12Cls_0211adb44vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f588 _ZN12Cls_0211ae944vf05EP7Visitori
extern "C" int _ZN12Cls_0211ae944vf05EP7Visitori(C6BScalarValue* self, Visitor* visitor, int index)
{ visitor->v10(self->value); return 1; }

// rom: 0x0208f5ac _ZN12Cls_0211af144vf03Ev
extern "C" int _ZN12Cls_0211af144vf03Ev(void)
{ return 0; }

// rom: 0x0208f5b4 _ZN12Cls_0211af144vf02Ev
extern "C" int _ZN12Cls_0211af144vf02Ev(void)
{ return 0; }

// rom: 0x0208f5bc _ZN12Cls_0211add44vf04EP6Cursor
extern "C" int _ZN12Cls_0211add44vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f5c4 _ZN12Cls_0211adb44vf00Ev
extern "C" void _ZN12Cls_0211adb44vf00Ev(void)
{ }

// rom: 0x0208f5c8 _ZN12Cls_0211af144vf01Ev
extern "C" void* _ZN12Cls_0211af144vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f5dc _ZN12Cls_0211ae744vf05EP7Visitori
extern "C" int _ZN12Cls_0211ae744vf05EP7Visitori(C6BScalarValue* self, Visitor* visitor, int index)
{ visitor->v9(self->value); return 1; }

// rom: 0x0208f600 _ZN12Cls_0211add44vf03Ev
extern "C" int _ZN12Cls_0211add44vf03Ev(void)
{ return 0; }

// rom: 0x0208f608 _ZN12Cls_0211add44vf02Ev
extern "C" int _ZN12Cls_0211add44vf02Ev(void)
{ return 0; }

// rom: 0x0208f610 _ZN12Cls_0211ae544vf02Ev
extern "C" int _ZN12Cls_0211ae544vf02Ev(void)
{ return 1; }

// rom: 0x0208f618 _ZN12Cls_0211af144vf00Ev
extern "C" void _ZN12Cls_0211af144vf00Ev(void)
{ }

// rom: 0x0208f61c _ZN12Cls_0211add44vf01Ev
extern "C" void* _ZN12Cls_0211add44vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f630 _ZN12Cls_0211ae544vf05EP7Visitori
extern "C" int _ZN12Cls_0211ae544vf05EP7Visitori(C6BScalarValue* self, Visitor* visitor, int index)
{ visitor->v8(self->value); return 1; }

// rom: 0x0208f654 _ZN12Cls_0211ad944vf04EP6Cursor
extern "C" int _ZN12Cls_0211ad944vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f65c _ZN12Cls_0211ad944vf03Ev
extern "C" int _ZN12Cls_0211ad944vf03Ev(void)
{ return 0; }

// rom: 0x0208f664 _ZN12Cls_0211ad544vf03Ev
extern "C" int _ZN12Cls_0211ad544vf03Ev(void)
{ return 1; }

// rom: 0x0208f66c _ZN12Cls_0211add44vf00Ev
extern "C" void _ZN12Cls_0211add44vf00Ev(void)
{ }

// rom: 0x0208f670 _ZN12Cls_0211ad944vf01Ev
extern "C" void* _ZN12Cls_0211ad944vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f684 _ZN12Cls_0211ae344vf05EP7Visitori
extern "C" int _ZN12Cls_0211ae344vf05EP7Visitori(C6BScalarValue* self, Visitor* visitor, int index)
{ visitor->v7(self->value); return 1; }

// rom: 0x0208f6a8 _ZN12Cls_0211ad944vf02Ev
extern "C" int _ZN12Cls_0211ad944vf02Ev(void)
{ return 0; }

// rom: 0x0208f6b0 _ZN12Cls_0211aeb44vf04EP6Cursor
extern "C" int _ZN12Cls_0211aeb44vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f6b8 _ZN12Cls_0211aeb44vf03Ev
extern "C" int _ZN12Cls_0211aeb44vf03Ev(void)
{ return 0; }

// rom: 0x0208f6c0 _ZN12Cls_0211ad944vf00Ev
extern "C" void _ZN12Cls_0211ad944vf00Ev(void)
{ }

// rom: 0x0208f6c4 _ZN12Cls_0211aeb44vf01Ev
extern "C" void* _ZN12Cls_0211aeb44vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f6d8 _ZN12Cls_0211ad344vf05EP7Visitori
extern "C" int _ZN12Cls_0211ad344vf05EP7Visitori(Value* self, Visitor* visitor, int index)
{ visitor->v6(); return 1; }

// rom: 0x0208f6f4 _ZN12Cls_0211aeb44vf02Ev
extern "C" int _ZN12Cls_0211aeb44vf02Ev(void)
{ return 0; }

// rom: 0x0208f6fc _ZN12Cls_0211af544vf04EP6Cursor
extern "C" int _ZN12Cls_0211af544vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f704 _ZN12Cls_0211af544vf03Ev
extern "C" int _ZN12Cls_0211af544vf03Ev(void)
{ return 0; }

// rom: 0x0208f70c _ZN12Cls_0211aeb44vf00Ev
extern "C" void _ZN12Cls_0211aeb44vf00Ev(void)
{ }

// rom: 0x0208f710 _ZN12Cls_0211af544vf01Ev
extern "C" void* _ZN12Cls_0211af544vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f724 _ZN12Cls_0211adf44vf05EP7Visitori
extern "C" int _ZN12Cls_0211adf44vf05EP7Visitori(C6BScalarValue* self, Visitor* visitor, int index)
{ visitor->v5(self->value); return 1; }

// rom: 0x0208f748 _ZN12Cls_0211af544vf02Ev
extern "C" int _ZN12Cls_0211af544vf02Ev(void)
{ return 0; }

// rom: 0x0208f750 _ZN12Cls_0211adf44vf04EP6Cursor
extern "C" int _ZN12Cls_0211adf44vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f758 _ZN12Cls_0211adf44vf03Ev
extern "C" int _ZN12Cls_0211adf44vf03Ev(void)
{ return 0; }

// rom: 0x0208f760 _ZN12Cls_0211af544vf00Ev
extern "C" void _ZN12Cls_0211af544vf00Ev(void)
{ }

// rom: 0x0208f764 _ZN12Cls_0211adf44vf01Ev
extern "C" void* _ZN12Cls_0211adf44vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f778 _ZN12Cls_0211add44vf05EP7Visitori
extern "C" int _ZN12Cls_0211add44vf05EP7Visitori(Value* self, Visitor* visitor, int index)
{ visitor->v4(); return 1; }

// rom: 0x0208f794 _ZN12Cls_0211adf44vf02Ev
extern "C" int _ZN12Cls_0211adf44vf02Ev(void)
{ return 0; }

// rom: 0x0208f79c _ZN12Cls_0211ad344vf04EP6Cursor
extern "C" int _ZN12Cls_0211ad344vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f7a4 _ZN12Cls_0211ad344vf03Ev
extern "C" int _ZN12Cls_0211ad344vf03Ev(void)
{ return 0; }

// rom: 0x0208f7ac _ZN12Cls_0211adf44vf00Ev
extern "C" void _ZN12Cls_0211adf44vf00Ev(void)
{ }

// rom: 0x0208f7b0 _ZN12Cls_0211ad344vf01Ev
extern "C" void* _ZN12Cls_0211ad344vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f7c4 _ZN12Cls_0211adb44vf05EP7Visitori
extern "C" int _ZN12Cls_0211adb44vf05EP7Visitori(C6BScalarValue* self, Visitor* visitor, int index)
{ visitor->v3(self->value); return 1; }

// rom: 0x0208f7e8 _ZN12Cls_0211ad344vf02Ev
extern "C" int _ZN12Cls_0211ad344vf02Ev(void)
{ return 0; }

// rom: 0x0208f7f0 _ZN12Cls_0211aed44vf04EP6Cursor
extern "C" int _ZN12Cls_0211aed44vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f7f8 _ZN12Cls_0211aed44vf03Ev
extern "C" int _ZN12Cls_0211aed44vf03Ev(void)
{ return 0; }

// rom: 0x0208f800 _ZN12Cls_0211ad344vf00Ev
extern "C" void _ZN12Cls_0211ad344vf00Ev(void)
{ }

// rom: 0x0208f804 _ZN12Cls_0211aed44vf01Ev
extern "C" void* _ZN12Cls_0211aed44vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f818 _ZN12Cls_0211ad944vf05EP7Visitori
extern "C" int _ZN12Cls_0211ad944vf05EP7Visitori(C6BScalarValue* self, Visitor* visitor, int index)
{ visitor->v2(self->value); return 1; }

// rom: 0x0208f83c _ZN12Cls_0211aed44vf02Ev
extern "C" int _ZN12Cls_0211aed44vf02Ev(void)
{ return 0; }

// rom: 0x0208f844 _ZN12Cls_0211ae344vf04EP6Cursor
extern "C" int _ZN12Cls_0211ae344vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f84c _ZN12Cls_0211ae344vf03Ev
extern "C" int _ZN12Cls_0211ae344vf03Ev(void)
{ return 0; }

// rom: 0x0208f854 _ZN12Cls_0211aed44vf00Ev
extern "C" void _ZN12Cls_0211aed44vf00Ev(void)
{ }

// rom: 0x0208f858 _ZN12Cls_0211ae344vf01Ev
extern "C" void* _ZN12Cls_0211ae344vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f86c _ZN12Cls_0211ae144vf05EP7Visitori
extern "C" int _ZN12Cls_0211ae144vf05EP7Visitori(Value* self, Visitor* visitor, int index)
{ visitor->v1(); return 1; }

// rom: 0x0208f888 _ZN12Cls_0211ae344vf02Ev
extern "C" int _ZN12Cls_0211ae344vf02Ev(void)
{ return 0; }

// rom: 0x0208f890 _ZN12Cls_0211ae744vf02Ev
extern "C" int _ZN12Cls_0211ae744vf02Ev(void)
{ return 1; }

// rom: 0x0208f898 _ZN12Cls_0211af344vf04EP6Cursor
extern "C" int _ZN12Cls_0211af344vf04EP6Cursor(void)
{ return 0; }

// rom: 0x0208f8a0 _ZN12Cls_0211ae344vf00Ev
extern "C" void _ZN12Cls_0211ae344vf00Ev(void)
{ }

// rom: 0x0208f8a4 _ZN12Cls_0211ad744vf01Ev
extern "C" void* _ZN12Cls_0211ad744vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f8b8 Cls_0211ad74_vf05
extern "C" int Cls_0211ad74_vf05(const Cls_0211ad74* self, Visitor* visitor, int index)
{
    Cursor cursor = {self->cur.enc, self->cur.ptr, self->cur.len};
    if (index < 0 || index >= self->count) return 0;
    for (int i = 0; i < index; ++i) cursor.next(0);
    visitor->v0(&cursor);
    return 1;
}

// rom: 0x0208f948 Cls_0211ad74_vf04
extern "C" int Cls_0211ad74_vf04(const Cls_0211ad74* self, Cursor* out)
{ *out = self->cur; return 1; }

// rom: 0x0208f968 _ZN12Cls_0211ad744vf02Ev
extern "C" unsigned int _ZN12Cls_0211ad744vf02Ev(const void* self)
{ return *(const unsigned int*)((const char*)self + 16); }

// rom: 0x0208f970 _ZN12Cls_0211ad744vf03Ev
extern "C" int _ZN12Cls_0211ad744vf03Ev(void)
{ return 0; }

// rom: 0x0208f978 _ZN12Cls_0211ad744vf00Ev
extern "C" void _ZN12Cls_0211ad744vf00Ev(void)
{ }

// rom: 0x0208f97c _ZN12Cls_0211af344vf01Ev
extern "C" void* _ZN12Cls_0211af344vf01Ev(void* self)
{ _ZdaPv(self); return self; }

// rom: 0x0208f990 _ZN12Cls_0211ad544vf05EP7Visitori
extern "C" int _ZN12Cls_0211ad544vf05EP7Visitori(Value* self, Visitor* visitor, int index)
{ visitor->v17(); return 1; }

// rom: 0x0208f9ac _ZN12Cls_0211af344vf03Ev
extern "C" int _ZN12Cls_0211af344vf03Ev(void)
{ return 0; }

// rom: 0x0208f9b4 _ZN12Cls_0211ae144vf03Ev
extern "C" int _ZN12Cls_0211ae144vf03Ev(void)
{ return 1; }

// rom: 0x0208f9bc _ZN12Cls_0211af344vf02Ev
extern "C" int _ZN12Cls_0211af344vf02Ev(void)
{ return 0; }

// rom: 0x0208f9c4 _ZN12Cls_0211af344vf00Ev
extern "C" void _ZN12Cls_0211af344vf00Ev(void)
{ }

