// The eleven state thunks of cluster chunk 0x02058f18..0x02059be4 that sit OUTSIDE the carved
// unit src/regions/s08_c1.cpp (0x02059848..0x02059ae8): 0x0205942c..0x02059804 and 0x02059b40 /
// 0x02059be4.  They are claimed from here; the carved file keeps only its own extent.


extern "C" void Rand32(...);
extern "C" void Pad_BitMask(...);

extern "C" void func_0200db54(...);
extern "C" void Func_0204d634(...);
// Cluster 0x02057ccc..0x0205f848, chunk 1: 0x02058f18..0x02059be4.
//
// PROVENANCE of every number in docs/decomp/s08_c1.tsv, so the rows are re-runnable.
// The claims are `python3 tools/verify_matches.py docs/decomp/s08_c1.tsv` at CodeWarrior
// dsi/1.2p1, flags
//   -c -O4,p -enum int -char signed -str noreuse -proc arm946e -interworking
//   -Cpp_exceptions off -RTTI on -ipa file
// The tsv notes additionally quote a *strict* count (words differing with nothing masked)
// and a relocation count per function.  Those two were produced by throwaway scratch
// scripts that no longer exist - /tmp was swept mid-session - so here is the method in
// full, because a number in a filed row should name the instrument that produced it:
//   1. compile the TU via codegen_matrix.compile_obj at the flags above;
//   2. take the function body and its R_ARM_* relocations with codegen_matrix.elf_func,
//      and the ROM bytes with rom_func(addr, len(body));
//   3. MASKED count: apply verify_matches.masked_with_extra to BOTH sides with the same
//      reloc dict and the same interworking-site list (verify_matches.interworking_sites).
//      Masking one side with an empty reloc set over-counts and reads as a false NEAR;
//      masking neither is what makes a call site read as a difference;
//   4. STRICT count: compare body[i:i+4] == rom[i:i+4] with nothing masked at all.  A
//      MATCH row is real when strict == number of reloc positions, since every remaining
//      difference is then a linker-resolved word.  A masked count is a lower bound and
//      a pass on its own proves nothing.
// A negative control is required before believing any of it: an extractor that matches
// zero functions reports "0 failing" as a clean pass, which is how this file's own
// harness failed on its first run.  tools/rowcount.py --check is the project guard.
//
// Bits_AllClear (0x020591E8) and Bits_AnySet (0x02059224) are defined here
// because six of the state thunks below call them, but they are NOT claimed in
// docs/decomp/s08_c1.tsv: the same two addresses are already claimed from
// src/regions/s08_actor.cpp, and a duplicate claim on the same address+name gets
// stripped out of this file by something in the toolchain.  See the note to Main.
//
// Same per-slot actor record as the rest of the cluster.  Fields used here:
//   +0x0A kind / class id, +0x0B a 6-bit hit-mask byte, +0x14 state index,
//   +0x17 down-counting sub-step timer, +0x18 a small step index,
//   +0x32/+0x36 12.4 fixed-point screen x / y (signed halves),
//   +0x4C pointer to the paired record ("owner"), +0x50 a u16 coordinate,
//   +0x52 slot index into g_msTable (0x02134954),
//   +0x60..0x77 twelve signed halves: a 12-entry position list (h[0..11]) whose
//   last six entries double as a hit list.  +0x60 is also read and written as a
//   word by the "start" and "wait" states.
//
// Two separate questions about this struct, with different evidence behind each.
// An offset probe answers neither of them on its own: it confirms the struct is
// self-consistent, and the struct is self-consistent whether or not it is right.
//
// 1. WHERE each field is.  Eleven are pinned by a displacement immediate carried
//    by a byte-exact row below; the other two are not:
//      observed  +0x0A +0x0B +0x14 +0x17 +0x18 +0x32 +0x36 +0x4C +0x50 +0x52 +0x60
//      inferred  +0x34, a pure pad - never read or written, but Ms_Start's
//                `ldrsh r1,[r4,#54]` only matches while something occupies +0x34
//      asserted  +0x58, the cluster model's second record pointer.  No function in
//                this chunk touches it (its only user, 0x02058f18 is not mine).
//    The whole struct compiles clean under a negative-controlled
//    `typedef char chk[(OFF(f)==n)?1:-1]`, which does reject a wrong expectation -
//    but that checks the struct against these names, not against the ROM.
//
// 2. HOW WIDE each field is, which no offset probe can reach: a wrong element type
//    yields a wrong load width, never a wrong displacement, so it presents as a
//    register-choice tie rather than as a layout bug.  Measured from the load and
//    store mnemonics the ROM actually uses at each displacement:
//      byte          +0x0A +0x0B +0x14 +0x17 +0x18 +0x52        (ldrb/strb)
//      signed half   +0x32 +0x36                                 (ldrsh)
//      unsigned half +0x50 and +0x60..+0x77                      (ldrh/strh)
//      word/pointer  +0x4C, and +0x60 as well                    (ldr/str)
//    +0x60 is reached at two widths in different states, which is why it is a
//    union rather than a single field; a one-type spelling is wrong for one of them.
//    f58 has no width evidence either, for the same reason it has no offset one.
//
// Two families of near-identical bit-test state thunks live here, a "length 3"
// one (states 1..5) and a "length 2" one (states 1..5).  Each is init / tick /
// check / step / step-and-set-a-bit; the step-and-set bodies poke a bit into
// g_msTable[a->f52] and then call the "on hit" thunk.
//
// rom: 0x020591e8 Bits_AllClear
// rom: 0x02059224 Bits_AnySet
// rom: 0x0205942c Ms_Step2C
// rom: 0x020594c0 Ms_State3
// rom: 0x020594e0 Ms_Tick3
// rom: 0x0205952c Ms_Check3
// rom: 0x0205956c Ms_Step3
// rom: 0x020595e4 Ms_Step3B
// rom: 0x02059694 Ms_PairInit
// rom: 0x02059730 Ms_PairTick
// rom: 0x02059804 Ms_PairBack
// rom: 0x02059848 Ms_PairDone
// rom: 0x02059878 Ms_PlayInit
// rom: 0x02059898 Ms_PlayTick
// rom: 0x02059950 Ms_PlayDone
// rom: 0x02059a28 Ms_Shuffle
// rom: 0x02059a74 Ms_Count6
// rom: 0x02059b40 Ms_Start
// rom: 0x02059be4 Ms_Wait

#define EXTERN_C_DECL extern "C"

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

extern u32 g_msTable[];                      // 0x02134954, 4-byte entries
struct MsPos { u16 x; u16 y; };
extern MsPos g_pos2[];                     // 0x0213492C, 4-byte entries
extern u16 g_posX[];                         // 0x0213492C
extern u16 g_posY[];                         // 0x0213492E
extern u16 g_animTab[];                      // 0x020D8918, 4-byte stride

struct MsAct {
    u8    f00[0x0A];
    u8    f0A;    // kind / class id
    u8    f0B;    // 6-bit hit mask
    u8    f0C[0x14 - 0x0C];
    u8    f14;    // state index
    u8    f15;
    u8    f16;
    u8    f17;    // sub-step timer
    u8    f18;    // step index
    u8    f19[0x32 - 0x19];
    s16   f32;    // 12.4 screen x
    s16   f34;
    s16   f36;    // 12.4 screen y
    u8    f38[0x4C - 0x38];
    MsAct* f4C;   // paired record
    u16   f50;    // coordinate
    u8    f52;    // slot index into g_msTable
    u8    f53[0x58 - 0x53];
    MsAct* f58;
    u8    f5C[0x60 - 0x5C];
    union {
        u32 w;                        // bit mask (0x02059B40 / 0x02059BE4)
        u16 h[12];                    // the flat 12-entry view
        struct { u16 h[6]; u16 k[6]; } s;   // 6 x / 6 hit entries, all ldrh in the ROM
    } f60;
};

extern "C" {
void  Sfx_Play(int id);                     // 0x02076FE0
void* Ms_Create(int kind, int n, int p);    // 0x02076858
MsAct* Ms_Alloc2(MsAct* a, int n, int p);   // 0x0204BE28
void  Ms_OnHit(MsAct* a);                   // 0x0204BE88
void  Ms_Anim11(MsAct* a);                  // 0x02059AE8
int   Ms_Rand();                            // 0x0208455C
// 0x0200DB54 returns its integer result in r1, not r0 (a 32.32 pair).  The
// long long declaration is the honest one and compiles identically to an int one
// here, but the high word still lands in r0: see Ms_Shuffle for what that costs.
long long Ms_RandRange(int lo, int hi);     // 0x0200DB54
u32   Ms_Mask(u8 kind);                     // 0x020460E8
u32   Ms_Pack(u8 slot, u8 sel);             // 0x0204D634
int   Ms_Hit(u16 x, u16 y);                 // 0x02083CA8
void  Ms_Anim(int id, u16 x, u16 y);        // 0x02021C28

void  Ms_Shuffle(MsAct* a);                 // 0x02059A28
u8    Ms_Count6(MsAct* a);                  // 0x02059A74
}

// Bits_AllClear (0x020591E8) and Bits_AnySet (0x02059224) are claimed from src/regions/s08_actor.cpp.
extern "C" int Bits_AllClear(int bits, int start, int len);
extern "C" int Bits_AnySet(int bits, int start, int len);











