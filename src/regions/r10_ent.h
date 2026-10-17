// R10 header for 0x02070000-0x02080000.
//
// Layouts here were measured from this slice's disassembly, not inherited: every offset below is
// reached by exactly one load width in the range, so each is a plain typed field, and a storage
// word read at two widths is a union.  The 0x94-byte record is the actor record the 0x0207xxxx
// frame driver walks as `base + i*0x94`.
#ifndef R10_ENT_H
#define R10_ENT_H

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

struct R10Node;
struct R10Rec;

// The 0x94-byte actor/effect record.  Every field below is one this slice reaches at exactly one
// width; explicit padding throughout, so no compiler struct-layout default can move a field.
struct R10Rec {
    u8      pad00[8];
    u8  f08;       // +0x08  kind, read as a byte everywhere in this slice
    u8  f09;       // +0x09  id
    u8  id;        // +0x0A  player slot
    u8  f0B;       // +0x0B
    u32 f0C;       // +0x0C
    u32 f10;       // +0x10
    u8  f14;       // +0x14  step counter
    u8      pad15[2];
    u8  f17;       // +0x17
    u8  f18;       // +0x18  2-bit flag group on the owner
    u8      pad19[3];
    u32 f1C;       // +0x1C  2-bit flag groups
    u8      pad20[3];
    u8  f23;       // +0x23
    u8      pad24[4];
    // +0x28 is a pointer in the player view and a flag word in the effect view; +0x2B is its
    // top byte, read on its own, so the two are one four-byte group with two views.
    union { R10Rec* link; struct { u8 p[2]; u8 f2A; u8 f2B; } v; };
    u16 f2C;       // +0x2C
    u8  f2E;       // +0x2E
    u8      pad2F[3];
    s16 f32;       // +0x32  tile x
    u8      pad34[2];
    s16 f36;       // +0x36  tile y
    u8      pad38[2];
    s16 f3A;       // +0x3A  signed halfword
    u8  f3C;       // +0x3C
    u8  f3D;       // +0x3D
    u8      pad3E[3];
    u8  f41;       // +0x41
    u8      pad42[2];
    u8  f44;       // +0x44
    u8  f45;       // +0x45
    u8      pad46[2];
    void*   f48;   // +0x48  speed row
    R10Rec* f4C;   // +0x4C  partner
    u8      pad50[4];
    R10Rec* f54;   // +0x54  owner
    R10Rec* f58;   // +0x58  owner's back-pointer
    u8      pad5C[8];
    R10Rec* f64;   // +0x64
    u8      pad68[0x10];
    s16 f78;       // +0x78
    s16 f7A;       // +0x7A
    u8  f7C;       // +0x7C
    u8      pad7D[0x0E];
    u8  f8B;       // +0x8B
    u8      pad8C[8];
};

// 0x02078xxx list node: +4 next, +8 kind, +9 id, +0x45 scratch.
struct R10Node {
    u32      pad00;
    R10Node* next;  // +0x04
    u8  kind;       // +0x08
    u8  id;         // +0x09
    u8      pad0A[0x3B];
    u8  f45;        // +0x45
};

// 0x0212C6B0: two intrusive list heads at +0x24 and +0x34.
struct R10Lists {
    u8       pad00[0x24];
    R10Node* headA;  // +0x24
    u8       pad28[0x0C];
    R10Node* headB;  // +0x34
};

// 0x0212C75C: the spawn window record.
struct R10Win {
    u16 f00;
    u8  pad02[0x64];
    u16 f66;
    u16 f68;
};

// 0x021349C0: three state bytes.
struct R10State { u8 f0; u8 f1; u8 f2; };

// 0x0212C58C: four u16 zone words at +0 and the mode frame counter at +0x1C.
struct R10Zone { u16 a[4]; u8 pad[0x14]; u32 f1C; };

// 0x02093B5C result: two bytes at +0 and +1.
struct R10Mode { u8 b0; u8 b1; };

extern "C" {
extern u32         g_2134954;    // 0x02134954
extern R10State    g_21349c0;    // 0x021349C0
extern R10Zone     g_zone;        // 0x0212C58C
extern u16         g_212c584[2]; // 0x0212C584  zone flags
extern u16         g_212c5bc;    // 0x0212C5BC  frame counter
extern void      (*g_212c564)(void); // 0x0212C564  indirect call target
extern u8          g_212c4c8;    // 0x0212C4C8
extern u8          g_212c4dc;    // 0x0212C4DC
extern u8          g_212c500;    // 0x0212C500
extern u8          g_212c618[3]; // 0x0212C618
extern R10Lists    g_212c6b0;    // 0x0212C6B0
extern R10Node     g_212c6d0;    // 0x0212C6D0  list A sentinel
extern R10Node     g_212c6e0;    // 0x0212C6E0  list B sentinel
extern R10Rec      g_212ceb0[8]; // 0x0212CEB0  actor base, stride 0x94
extern R10Win      g_212c75c;    // 0x0212C75C
extern u8          g_212c7c8;    // 0x0212C7C8  actor count

extern u32     r10_GlobalContext(void);   // 0x0208DA4C
extern R10Mode* r10_ModeState(void);        // 0x02093B5C
extern int     r10_func_02028fe8(void);
extern void    r10_func_02029650(void);
extern void    r10_func_0209e788(void*, int, int);
extern int     r10_func_0208de54(void);
extern void    r10_func_02054788(int);
extern void    r10_func_0207758c(int);
extern void    r10_func_02077684(int);
extern u32     r10_Rand32(void);           // 0x0208455C
extern R10Rec* r10_func_0207752c(int, int);
extern void    r10_func_02027bd0(void);
extern void    r10_func_02056f0c(void);
extern void    r10_func_0208309c(void);
extern void    r10_func_02054d30(void);
extern void    r10_func_0209e26c(void*, int);
extern void    r10_func_02083fb8(void);
extern void    r10_func_020830ec(void);
extern void    r10_func_02080ed4(void);
extern void    r10_func_0203ab30(R10Node*);
extern void    r10_func_0205d9c8(R10Node*);
extern void    r10_func_020ae280(void);
extern int     r10_func_020ae2e4(void);
extern void    r10_func_02076fe0(u32);
extern void    r10_func_0202903c(void);
extern void    r10_func_0204625c(int, int);

extern s8   g_020dcb94[];   // 0x020DCB94  s8 row, indexed by owner->f7C
extern u32   g_020dcc80;      // 0x020DCC80  its ADDRESS is installed at +0x48
extern u16   g_0212cee6[];   // 0x0212CEE6
extern void (*g_020dccfc[])(R10Rec*);  // 0x020DCCFC  4-entry dispatch by +0x14

extern void r10_func_0207e734(R10Rec*);         // 0x0207E734
extern void r10_func_0204be88(R10Rec*);         // 0x0204BE88
extern void r10_func_0205031c(R10Rec*, R10Rec*); // 0x0205031C
extern int  r10_func_02056cc(R10Rec*, int);      // 0x020856CC (thumb)
extern void r10_func_02085a60(R10Rec*);          // 0x02085A60 (thumb)
extern void r10_func_02085f80(u32);              // 0x02085F80 (thumb)
extern void r10_func_020859e0(R10Rec*, int); // 0x020859E0 (thumb)
extern void r10_func_02085980(R10Rec*); // 0x02085980 (thumb)
extern int  r10_func_0208b668(R10Rec*);          // 0x0208B668 (thumb)
extern void r10_func_0208b644(R10Rec*); // 0x0208B644 (thumb)
extern void r10_func_0208af0c(R10Rec*);          // 0x0208AF0C (thumb)

}

#endif

// Tables and callees reached only by the 0x0207EXXX band.
extern s8   g_020dccb8[];   // 0x020DCCB8  s8 row indexed by +0x2A
extern s8   g_020dccbc[];   // 0x020DCCBC  s8 row indexed by +0x2A*2
extern u16   g_020dcccc[];   // 0x020DCCCC  u16 row indexed by +0x0A*2
extern u32   g_020dccc4;     // 0x020DCCC4  its ADDRESS is installed at +0x48
extern u16   g_02117ba8[];   // 0x02117BA8
extern void (*g_020dce2c[])(R10Rec*);  // 0x020DCE2C  4-entry dispatch by +0x0A

extern R10Rec* r10_func_02076858(int, int, int);  // 0x02076858
extern void r10_func_02050390(R10Rec*, R10Rec*, int, int);  // 0x02050390
extern void r10_func_0204fd40(R10Rec*);           // 0x0204FD40
extern int  r10_func_02086080(s32, s32, s32, s32); // 0x02086080 (thumb)
extern void r10_func_02086200(R10Rec*, int);      // 0x02086200 (thumb)
extern s8   g_020dce54[];   // 0x020DCE54  s8 row indexed by +0x2B
extern s16   g_020d7e58[];   // 0x020D7E58  s16 row indexed by +0x2B*16
