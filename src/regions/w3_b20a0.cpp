// w3_b20a0: empty-virtual (`bx lr`) stubs in the 0x020A0000-0x020B0000 band.
// Secondary-base thunks at 0x020a6158..0x020a6278 live in src/carve/g_020a6158.cpp.
// Bare `{}` stubs remain here.





// rom: 0x020a74cc func_020a74cc
void func_020a74cc() {}
// rom: 0x020a74d0 func_020a74d0
void func_020a74d0() {}

struct Cls_02124af0 { void vf02(); };
// rom: 0x020ab520 Cls_02124af0::vf02
void Cls_02124af0::vf02() {}

struct Cls_02124b14 { void vf04(); void vf02(); };
// rom: 0x020ab6cc Cls_02124b14::vf04
void Cls_02124b14::vf04() {}
// rom: 0x020ac014 Cls_02124b14::vf02
void Cls_02124b14::vf02() {}

struct Cls_02124b38 { void vf04(); void vf03(); void vf02(); void vf01(); };
// rom: 0x020ac018 Cls_02124b38::vf04
void Cls_02124b38::vf04() {}
// rom: 0x020ac01c Cls_02124b38::vf03
void Cls_02124b38::vf03() {}
// rom: 0x020ac020 Cls_02124b38::vf02
void Cls_02124b38::vf02() {}
// rom: 0x020ac024 Cls_02124b38::vf01
void Cls_02124b38::vf01() {}

struct Cls_021250d8 { void vf02(); };
// rom: 0x020afc5c Cls_021250d8::vf02
void Cls_021250d8::vf02() {}


// -0x30 adjust: the secondary virtual base starts after the 0x30-byte primary base.
struct ThC { int pad[11]; inline virtual void a(); };
struct Vf07Out;
struct ThD { inline virtual int vf07(Vf07Out*, int); };
struct Cls_02124b80 : ThC, ThD {
    inline int vf07(Vf07Out*, int);     // 0x020a8d78 a3_class_02124b80.cpp
};
static Cls_02124b80 s_cls_02124b80_thunk_vtable;
