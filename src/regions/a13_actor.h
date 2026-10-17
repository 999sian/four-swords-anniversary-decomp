// Slice 0x02032FD8-0x02037CB4 - shared object model and external declarations.
//
// The record is the same 0x94-byte `Actor` recovered in docs/decomp/a12_actor.md (table at
// 0x0212CED8; byte views at 0x0212CEBC / 0x0212CEE8 / 0x0212CECE with the same `index * 0x94`
// stride).  Several slots are read as different widths by different functions, so they are
// modelled as unions - that is a data-layout fact, not a codegen trick:
//   +0x28  a packed word, a `u8` flag, and a pointer to a sibling actor
//   +0x34  a word, with the screen y at +0x36
//   +0x38  a word, a byte at +0x39 and an s16 at +0x3a
//   +0x58  a link pointer, and also read as a word
//   +0x70  a row pointer, a u16, and bytes at +0x72 / +0x73
//   +0x74 / +0x78 / +0x7c  each a pointer, a u16, and/or a byte
// PROVENANCE, and the limit of it - read before trusting an offset here.
//
// Every field below was placed by MEASURING, not by transcribing a12's comments: a generated
// offsetof switch compiled with dsi/1.2p1 returned each field's address, and all 50 were checked
// individually.  `sizeof(Actor) == 0x94` was confirmed positively by Slice03.A13P4 with a
// negative-controlled array-bound probe.
//
// What that measurement does NOT establish is that the layout agrees with the ROM - it only
// establishes that the compiler agrees with my declaration, which is circular in the sense
// Slice05 identified.  The non-circular evidence is:
//   * the 60 MATCH rows across a13_actor.cpp + a13_p1..p7.cpp.  A MATCH row is byte equality
//     outside the masked positions, so it pins the offset AND the load width of every field it
//     touches.  This is the instrument of record; a probe is not.
//   * for the fields no source references (31 of 50: f00 f04 f16 f19 f1b f20..f27 f2c f3e f40
//     f42 f43 f47 f52 f53 f5f f60..f63 f68 f69 f6b f6c f6d), a displacement audit of
//     0x02032FD8-0x02037CB4 found 22 with NO access at that displacement anywhere in the range
//     and 0 whose width disagrees - where a naive base-register-blind pass flagged 9, every one
//     of those 9 turned out to be an access on a DIFFERENT Actor pointer, not on `self`.
//     So nothing in this slice contradicts them; equally, nothing here confirms them.  If you
//     start using one of those 31 fields, check its width against the ROM's own displacement
//     immediates before trusting the declaration.

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

union A32B { void* p; u32 w; u16 h; u8 b; };
struct AXY  { s16 x, y; };
struct ALB  { u8 lo, hi; };
struct AH16 { u16 lo, hi; };
struct AT78 { u16 tx, ty; };
struct AB70 { u8 b70, b71; u8 b72, b73; };
union AU70H { u16 h70; u16 h72; u8 b[4]; };  // +0x70 as a halfword, or the halfword at +0x72
struct AB74 { u8 b74, b75, b76, b77; };
struct AB78 { u8 b78, b79, b7a, b7b; };
struct AB7C { u8 b7c, b7d, b7e, b7f; };
struct AP30 { u16 lo; s16 x; };
struct AP34 { u16 lo; s16 y; };
struct AP38 { u8 b38; u8 b39; s16 h3a; };
struct AB28 { u8 b28; u8 flag29; u8 f2a; u8 dir; };
union AU70  { void* p; u32 w; u16 h; u8 b; AB70 s; AU70H hv; };
union AU30  { u32 w; AP30 s; };
union AU34  { u32 w; AP34 s; };
union AU38  { void* p; u32 w; AP38 s; };
union AU74  { void* p; u32 w; u16 h; u8 b; AB74 s; AXY xy; };
union AU78  { void* p; u32 w; u16 h; u8 b; AB78 s; AXY xy; AT78 t; };
union AU7C  { void* p; u32 w; u16 h; u8 b; AB7C s; };
union AU28  { void* p; u32 w; u8 b; AB28 s; };

struct Actor {
    A32B   f00;        // +0x00
    u32    f04;        // +0x04
    u8     f08;        // +0x08
    u8     f09;        // +0x09
    u8     phase;      // +0x0A  0..4
    u8     flag0b;     // +0x0B
    A32B   f0c;        // +0x0C  u32 = 0x100/0x200/0x300, u16, or a u8 kind marker
    u32    f10;        // +0x10
    u8     f14;        // +0x14  state number
    u8     f15;        // +0x15
    u8     f16;        // +0x16
    u8     f17;        // +0x17  state timer
    u8     f18;        // +0x18  sub-timer
    u8     f19;        // +0x19
    u8     f1a;        // +0x1A
    u8     f1b;        // +0x1B
    u32    f1c;        // +0x1C  packed low selectors
    u8     f20;        // +0x20
    u8     f21;        // +0x21
    u8     f22;        // +0x22
    u8     f23;        // +0x23  countdown to the next call
    u8     f24;        // +0x24  "reached the target" bits
    u8     f25;        // +0x25
    u8     f26;        // +0x26
    u8     f27;        // +0x27
    AU28   f28;        // +0x28  packed word / u8 flag / sibling pointer
    u16    f2c;        // +0x2C
    u8     f2e;        // +0x2E
    AU30   f30;        // +0x30  a word, with x at +0x32
    AU34   f34;        // +0x34  a word, with y at +0x36
    AU38   f38;        // +0x38  a word, a byte at +0x39, an s16 at +0x3a
    u8     f3c;        // +0x3C
    u8     f3d;        // +0x3D  movement mode
    u8     f3e;        // +0x3E
    u8     f3f;        // +0x3F
    u8     f40;        // +0x40
    u8     f41;        // +0x41  0x80 | slot
    u8     f42;        // +0x42
    u8     f43;        // +0x43
    u8     f44;        // +0x44
    u8     f45;        // +0x45  phase timer
    u8     f46;        // +0x46
    u8     f47;        // +0x47
    void*  cb;         // +0x48  per-state update callback
    Actor* owner;      // +0x4C  the object that owns this one
    u16    f50;        // +0x50
    u8     f52;        // +0x52
    u8     f53;        // +0x53
    Actor* parent;     // +0x54
    void*  prev;       // +0x58  actor list link
    u8     pad5c[2];
    u8     f5e;        // +0x5E  packed selector
    u8     f5f;        // +0x5F
    u8     f60;        // +0x60
    u8     f61;        // +0x61
    u8     f62;        // +0x62
    u8     f63;        // +0x63
    A32B   f64;        // +0x64  one of four sub-object pointers
    u8     f68;        // +0x68
    u8     f69;        // +0x69
    u8     f6a;        // +0x6A
    u8     f6b;        // +0x6B
    u8     f6c;        // +0x6C
    u8     f6d;        // +0x6D
    u16    f6e;        // +0x6E  a frame countdown
    AU70   f70;        // +0x70  the waypoint row, a u16, and bytes at +0x72 / +0x73
    AU74   f74;        // +0x74  the fallback row, or bytes at +0x75 / +0x76 / +0x77
    AU78   f78;        // +0x78  the moving target: tx at +0x78, ty at +0x7A
    AU7C   f7c;        // +0x7C  a counter byte, or a pointer
    u8     f80[0x14];
};

// The word at +0x6E is a frame countdown; the byte at +0x7C is at the end of the record.

// ---------------------------------------------------------------------------
// External callees.  Addresses are the ROM entry points; the linker resolves the
// calls, so only the symbol name and the argument shape matter for codegen.
// ---------------------------------------------------------------------------
typedef void (*VoidFn)(void);
typedef void (*ActorFn)(Actor*);
typedef void (*ActoriFn)(Actor*, int);
typedef u8    (*ActorU8Fn)(Actor*);
typedef s32   (*ActoriRetFn)(Actor*, int);

#define EXTERN_C_DECL extern "C"

EXTERN_C_DECL void  F_0200db54(Actor* self);
EXTERN_C_DECL void  F_02021ec4(void* self, int a);
EXTERN_C_DECL void  F_020266f8(void);
EXTERN_C_DECL void  F_02026720(void);
EXTERN_C_DECL void  F_02045ac0(Actor* self);
EXTERN_C_DECL void  F_02045eb4(Actor* self, int a);
EXTERN_C_DECL void  F_0204625c(int a, int b, int c);
EXTERN_C_DECL void  F_020463f0(int a, int b, int c);
EXTERN_C_DECL void  F_02049eb8(int a);
EXTERN_C_DECL void  F_02049f0c(Actor* self);
EXTERN_C_DECL void  F_02049f38(int a, ...);
EXTERN_C_DECL void  F_0204bcc8(int a, int b);
EXTERN_C_DECL void  F_0204bd00(int a, int b, int c, int d);
EXTERN_C_DECL Actor* F_0204bd80(int type);
EXTERN_C_DECL void* F_0204bdb8(int n);
EXTERN_C_DECL void  F_0204be88(Actor* self);
EXTERN_C_DECL void  F_0204c178(Actor* self, int a);
EXTERN_C_DECL void  F_0204fd40(Actor* self);
EXTERN_C_DECL void  F_0204fdf0(Actor* self);
EXTERN_C_DECL void  F_0205031c(Actor* self, Actor* other);
EXTERN_C_DECL void  F_02050390(Actor* self, int a, int b, int c);
EXTERN_C_DECL void  F_02050840(Actor* self);
EXTERN_C_DECL void  F_0205396c(Actor* self);
EXTERN_C_DECL void  F_020547ec(Actor* self);
EXTERN_C_DECL void  F_02060a70(Actor* self);
EXTERN_C_DECL void* F_02076858(int n, int a, int b);
EXTERN_C_DECL void  F_02076988(int a, int b, int c);
EXTERN_C_DECL void  F_02076a50(Actor* self, int a, int b, int c);
EXTERN_C_DECL void  F_02076fe0(int a, int b, int c, int d);
EXTERN_C_DECL u32   F_0208455c(void);
EXTERN_C_DECL void  F_020845b0(Actor* self);
EXTERN_C_DECL void  F_02084a7c(Actor* self, void* vtable);
EXTERN_C_DECL void  F_02084fd0(Actor* self, int a);
EXTERN_C_DECL void  F_020852ec(Actor* self, int a);
EXTERN_C_DECL void  F_020852f8(Actor* self, int a, int b);
EXTERN_C_DECL u8   F_02085608(Actor* self, int a);
EXTERN_C_DECL u8   F_02085620(Actor* self, int a, int b);
EXTERN_C_DECL u32  F_020856cc(Actor* self, int a);
EXTERN_C_DECL void  F_02085980(Actor* self);
EXTERN_C_DECL void  F_020859e0(Actor* self, int a);
EXTERN_C_DECL void  F_02085d78(Actor* self);
EXTERN_C_DECL void  F_02085f80(int a);
EXTERN_C_DECL u8   F_02086078(Actor* self, int a, int b, int c);
EXTERN_C_DECL u8   F_02086080(s16 a, s16 b, s16 c, s16 d);
EXTERN_C_DECL u8   F_02086200(s16 a, s16 b);
EXTERN_C_DECL u8   F_02086220(s16 a, s16 b, s16 c);
EXTERN_C_DECL void  F_02089524(Actor* self);
EXTERN_C_DECL void  F_0208ae30(Actor* self);
EXTERN_C_DECL void  F_0208da4c(void);
EXTERN_C_DECL u32    F_0208de54(void);
EXTERN_C_DECL u8*  F_02093b5c(void);

// NOTE: the functions inside this slice (0x02032FD8-0x02037CB4) are spread over several
// translation units, a13_actor.cpp plus a13_p1..a13_p7.cpp.  Each file declares the ones it
// calls but does not define, so nothing about them belongs here.  The ones that are called
// across a file boundary MUST use the C name F_<rom address>; everything else is free.

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
EXTERN_C_DECL Actor  g_0212ced8[];   // 0x0212CED8  the 0x94-byte records
EXTERN_C_DECL u8     g_0212cebc[];   // 0x0212CEBC  byte view, stride 0x94
EXTERN_C_DECL u8     g_0212cee8[];   // 0x0212CEE8  byte view, stride 0x94
EXTERN_C_DECL u8     g_0212ceb0[];   // 0x0212CEB0  byte view, stride 0x94
EXTERN_C_DECL u8     g_0212c7c8[];   // 0x0212C7C8  [0] = live count, [6] = a mode flag
EXTERN_C_DECL u8     g_0212c504[];   // 0x0212C504
EXTERN_C_DECL u16    g_0212c584[];    // 0x0212C584
EXTERN_C_DECL void*  g_0212c648;     // 0x0212C648  actor list head
EXTERN_C_DECL u8     g_0212c618;     // 0x0212C618
EXTERN_C_DECL u16    g_0212c5bc[];    // 0x0212C5BC
EXTERN_C_DECL u8     g_0212c5ac[];  // 0x0212C5AC
EXTERN_C_DECL u32*   g_021348b4;    // 0x021348B4
EXTERN_C_DECL u32    g_021348b8[];    // 0x021348B8
EXTERN_C_DECL void*  g_02134914;    // 0x02134914
EXTERN_C_DECL s8     g_020d0eba[];  // 0x020D0EBA
EXTERN_C_DECL u8     g_020d0eb8[];    // 0x020D0EB8
EXTERN_C_DECL s8     g_020d0ebc[];    // 0x020D0EBC
EXTERN_C_DECL s8     g_020d0ec0[];    // 0x020D0EC0
EXTERN_C_DECL u32    g_020d0ec2[];    // 0x020D0EC2
EXTERN_C_DECL u8     g_020d0ebe[];    // 0x020D0EBE
EXTERN_C_DECL u8     g_020d0f02[];    // 0x020D0F02
EXTERN_C_DECL s8     g_020d0f0a[];    // 0x020D0F0A
EXTERN_C_DECL u16    g_020d0d7e[];    // 0x020D0D7E
EXTERN_C_DECL u32*   g_020d0efa;    // 0x020D0EFA
EXTERN_C_DECL void*  g_020d1050[];    // 0x020D1050
EXTERN_C_DECL void*  g_020d0ff0[];    // 0x020D0FF0
EXTERN_C_DECL void*  g_020d101c[];    // 0x020D101C
EXTERN_C_DECL void*  g_020d1004;    // 0x020D1004
EXTERN_C_DECL u32    g_020cf9b8[];    // 0x020CF9B8
EXTERN_C_DECL u16    g_020d142c[];    // 0x020D142C
EXTERN_C_DECL u16    g_020d1440[];    // 0x020D1440
