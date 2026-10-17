// Band H of cluster 0x0202A128-0x02030F8C: the three functions that fell between the address bands
// B..G, at 0x0202E970, 0x0202F138 and 0x0202FE98.  All three drive the same 0x80-byte scene node
// that 0x0202E1AC and the rest of the node cluster operate on.
//
// Like every band, this file is self-contained: the shared header carries only the typedefs,
// EXTERN_C_DECL and Hub149C0, so everything this band addresses is declared here under a26h_.
#define EXTERN_C_DECL extern "C"

#include "regiona26.h"
#include "../region.h"

extern "C" void Obj_Commit(...);

extern "C" void GetGlobalContext(...);

extern "C" void _Z11Game_IsBusyv(...);

extern "C" void WmManager_instance(...);

extern "C" void* Func_0204bcc8(...);
extern "C" void En_fxTable(...);

extern "C" void* func_0204bd00(...);
extern "C" void L_02084a20(...);

extern "C" void func_02050390(...);
extern "C" void En_flags(...);

extern "C" void func_0204c178(...);
extern "C" void func_02025d9c(...);

extern "C" void data_020d0326(...);
extern "C" void L_0208ae78(...);

extern "C" u32 Rand32(...);

extern "C" void Obj_SetTile(...);

struct A26HKid;

// The scene node.  Only the fields these three functions touch are named; the rest is padding so
// the offsets land where the ROM reads them.
struct A26HNode {
    u8  pad00[0x14];
    u8  f14;       // +0x14  state, incremented at the end of 0x0202E970
    u8  pad15[2];
    u8  f17;       // +0x17  frame timer
    u8  f18;       // +0x18
    u8  pad19[3];
    u32 f1c;       // +0x1C  the +0x1C control word (CODegen §2)
    u8  pad20[0x08];
    u8  f28;       // +0x28
    u8  f29;       // +0x29
    u8  f2a;       // +0x2A
    u8  f2b;       // +0x2B
    u8  pad2c[2];
    u8  f2e;       // +0x2E
    u8  pad2f[5];
    // +0x34 is written once as a halfword (strh 3) and read-modify-written as a word
    // (ldr / add #3 / str), so it needs both views.  Declaring it u8 gave strb/ldrb on all
    // three sites and the residue read as a register-choice tie.
    union {
        u32 f34;                      // +0x34
        struct { u16 lo, hi; } h;     // lo is the halfword the ROM's strh writes
    } u34;
    u8  pad38[3];
    u8  f3b;       // +0x3B
    u8  f3c;       // +0x3C  a 7-bit counter whose bit 7 is used as a flag
    u8  pad3d[0x0B];
    u32 f48;       // +0x48  draw callback
    u32 f4c;       // +0x4C
    u8  pad50[4];
    A26HNode* f54; // +0x54
    A26HKid*  f58; // +0x58  first member of the three-kid chain
    A26HNode* f5c; // +0x5C
    u8  pad60[0x14];
    A26HKid*  f74; // +0x74  second member
    A26HKid*  f78; // +0x78  third member
    u8  pad7c[4];
};

// The three sub-objects 0x0202F138 allocates (0x0204BD00) and links onto the node.
struct A26HKid {
    u8  pad0[8];
    u8  f8;
    u8  f9;
    u8  fa;
    u8  pad0b[0x49];
    A26HNode* owner;   // +0x54
    A26HKid*  next;    // +0x58
    u8  pad5c[0x18];
};

// Draw callbacks stored as bare addresses into the node's +0x48 field.
#define A26H_CB_D020  0x020D0210u   // stored by 0x0202E970
#define A26H_CB_F298  0x020D0338u   // stored by 0x0202F138  (pool word at 0x0202F298)

EXTERN_C_DECL void  a26h_arm(int a);        // 0x0204BCC8  pool alloc, 16-byte class
EXTERN_C_DECL void* a26h_alloc(void);        // 0x0204BD00
EXTERN_C_DECL void  a26h_link(int t, void* o);   // 0x0204C178
EXTERN_C_DECL void  a26h_attach(void* n, void* k, s32 a, s32 b);  // 0x02050390
EXTERN_C_DECL u32   a26h_rand(void);        // 0x0208455C  xorshift PRNG, no argument
EXTERN_C_DECL void  a26h_hook(void* n);     // 0x020859E0  Thumb entry
EXTERN_C_DECL void  a26h_4bdb8(u32 n);      // 0x0204BDB8


// rom: 0x0202f138 Node_BuildChain
void Node_BuildChain(A26HNode* n)
{
    A26HKid* a;
    A26HKid* b;
    A26HKid* c;
    u8 r;
    n->f3c &= 0x7f;
    if ((a = (A26HKid*)Func_0204bcc8()) == 0) return;
    if ((b = (A26HKid*)func_0204bd00()) == 0) return;
    if ((c = (A26HKid*)func_0204bd00()) == 0) return;
    n->u34.h.lo = 3;
    a->f8 = 3;
    b->f8 = 3;
    c->f8 = 3;
    a->f9 = 0x1b;
    b->f9 = 0x1b;
    c->f9 = 0x1b;
    a->fa = 1;
    b->fa = 2;
    c->fa = 3;
    a->owner = n;
    b->owner = n;
    c->owner = n;
    a->next = b;
    b->next = c;
    c->next = 0;
    func_02050390(n, a, 0, 2);
    func_02050390(n, b, 0, 1);
    func_02050390(n, c, 0, 0);
    func_0204c178(4, a);
    func_0204c178(4, b);
    func_0204c178(4, c);
    n->u34.f34 += 3;
    n->f1c = (n->f1c & ~3) | 1;
    n->f3c |= 0x80;
    n->f48 = (u32)data_020d0326;
    n->f58 = a;
    n->f74 = b;
    n->f78 = c;
    n->f14 = 1;
    n->f17 = 1;
    n->f18 = 1;
    r = Rand32() & 0x1f;
    n->f2b = r;
    n->f2a = ((r + 4) & 0x1c) >> 2;
    Obj_SetTile(n, n->f2a);
}

