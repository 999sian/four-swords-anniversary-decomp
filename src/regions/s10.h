// Shared declarations for slice 0x02067040-0x0206DC1C (src/regions/s10_*.cpp).
//
// This is the "screen state machine" block that owns the 0x0206DC1C+ Chime/cog cluster: a
// per-screen state byte at Actor+0x14 (or +0x0A / +0x0B / +0x15 for a few screens) drives a
// table of per-state entry bodies, and each screen contributes one trampoline that indexes
// its own table.  Every other function in the slice is either a table trampoline (0x1C bytes,
// 40 of them) or a per-state entry/tick body that bumps the state byte, reprograms the +0x1C
// control word, resets the +0x17/+0x18 timers and calls the animation library.
//
// The shared "leave the state" tail is
//     if (this->f0b != GetGlobalContext()->curChar) func_0204be88(this);
// and the shared "still in this state" gate is func_02085980/func_020859e0 (thumb).
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"
#define F(T, p, o) (*(T *)((char *)(p) + (o)))

// ---------------------------------------------------------------- actor fields
// The object every function in the slice takes as its first argument.  sizeof 0x94 (recovered
// in docs/decomp/regiona18.md); only the fields the block actually touches are named.
#define AC_KIND    0x08  // u8
#define AC_KIND2   0x09  // u8
#define AC_F0A     0x0A  // u8  screen state byte (a few screens dispatch on this)
#define AC_F0B     0x0B  // u8  owning player / character slot
#define AC_F15     0x15  // u8  (one screen dispatches on this)
#define AC_SIDE    0x14  // u8  state byte, indexes the per-screen dispatch table
#define AC_F17     0x17  // u8  timer A
#define AC_F18     0x18  // u8  timer B
#define AC_CTRL    0x1C  // u32 packed control word
#define AC_F21     0x21  // u8
#define AC_X       0x32  // s16
#define AC_Y       0x36  // s16
#define AC_ACTIVE  0x3C  // u8
#define AC_F45     0x45  // u8
#define AC_BOX     0x48  // void* collision block
#define AC_OWNER   0x54  // void*
#define AC_F5E     0x5E  // u8
#define AC_F6A     0x6A  // u8
#define AC_F70     0x70  // void*

// ---------------------------------------------------------------- shared globals
// 0x0212C7C8 actor container, 0x0212CEB0 party records, 0x020D9F50/0x020D9F98 direction tables.
extern "C" {
extern u8  g_0212c7c8[];   // actor container
extern u8  g_0212ceb0[];   // party records
extern u8  g_0212c648[];   // camera box
extern u8  g_0212c75c[];   // per-character s16 pairs
extern u8  g_0212c594[];
extern u8  g_0212c7f5[];
extern u8  g_02115ea3[];
extern u8  g_02115ea8[];
extern u8  g_02115eaa[];
extern u8  g_02115e9c[];
extern u8  g_02171d24[];
extern u8  g_curChar[];    // GetGlobalContext()->0xCB0
extern u8  g_020d9f50[];   // s16[16]
extern u8  g_020d9f98[];   // s16[16]
extern u8  g_020da00c[];   // u8[16]
extern u8  g_020cf91c[];   // s8[16]
extern u8  g_020cf9b8[];   // u32[16] team bit masks
extern u32 g_02134954[];   // per-slot accumulation mask
}

// ---------------------------------------------------------------- external callees
extern "C" {
void  func_0204be88(void* self);                       // 0x0204BE88  free/retire
void* func_020460e8(u8 a);                             // 0x020460E8
u32   func_02048ee4(void);                             // 0x02048EE4
int   func_0200d948(int a, void* b, int c);            // 0x0200D948
void  func_0201c28(u16 a, u16 b, int c);               // 0x02021C28
void  func_02029c60(void* p, int a, int b);            // 0x02029C60
void* Alloc_Class(int cls, int count, int index);      // 0x02076858
void  func_02076fe0(int a);                            // 0x02076FE0
void  func_02081088(void* a, u16 b);                    // 0x02081088
void  func_0208365c(u32 a, u16 b, u16 c, int d);       // 0x0208365C  thumb
void  func_0208366c(u32 a, u16 b, u16 c, int d);       // 0x0208366C  thumb
u16   func_02083ca8(u16 a, u16 b);                     // 0x02083CA8  thumb
void  func_02083d28(int a, int b, int c);              // 0x02083D28  thumb
u32   Rand32(void);                                    // 0x0208455C
void  func_02085980(void* a);                          // 0x02085980  thumb
void  func_020859e0(void* a, int b);                   // 0x020859E0  thumb
void  func_02085c28(void* a);                          // 0x02085C28
void  func_02085ccc(void* a);                          // 0x02085CCC
void  func_02085cf8(void* a);                          // 0x02085CF8
void  func_02085d78(void* a);                          // 0x02085D78
void  func_02085f80(int a);                            // 0x02085F80  thumb
void  func_02085f98(void* a);                          // 0x02085F98
void  func_02085fac(int a);                            // 0x02085FAC
void  func_02085fd0(void* a);                          // 0x02085FD0
void  func_02086120(void* a, int b);                   // 0x02086120
int   func_020862a8(void* a);                          // 0x020862A8
void* GetGlobalContext(void);                          // 0x0208DA4C
void* Game_getData(void* ctx, u32 id);                 // 0x0208DDCC
int   Game_IsBusy(void* a);                            // 0x0208DE54
void* func_02093b5c(void);                             // 0x02093B5C
void* func_0209988(void* a);                           // 0x0209988
void  func_020af0c(int a);                             // 0x0208AF0C
}

typedef void (*ActFn)(void*);
typedef u16  (*CellFn)(u16 a, u16 b);

// ---------------------------------------------------------------- dispatch tables
// One per 0x1C-byte trampoline in the slice.  Declared as function-pointer arrays so the
// index expression produces the ROM's `ldr r1,[r1,r2,lsl #2]; blx r1`.
extern "C" {
extern ActFn g_t02067890[];  // 0x020DA5BC
extern ActFn g_t020678ac[];  // 0x020DA5B4
extern ActFn g_t020678c8[];  // 0x020DA5AC
extern ActFn g_t02067b44[];  // 0x02115B38
extern ActFn g_t02067bdc[];  // 0x02115B1C
extern ActFn g_t02067d68[];  // 0x02115BAC
extern ActFn g_t02067d84[];  // 0x02115B84
extern ActFn g_t02067ed0[];  // 0x02115B60
extern ActFn g_t02067f78[];  // 0x02115B90
extern ActFn g_t02068290[];  // 0x02115B50
extern ActFn g_t02068360[];  // 0x02115B78
extern ActFn g_t0206840c[];  // 0x02115B6C
extern ActFn g_t02068624[];  // 0x02115B58
extern ActFn g_t020688d8[];  // 0x02115B48
extern ActFn g_t02068bd8[];  // 0x020DA6DC
extern ActFn g_t02069270[];  // 0x02115C34
extern ActFn g_t0206928c[];  // 0x02115C04
extern ActFn g_t0206942c[];  // 0x02115C14
extern ActFn g_t02069630[];  // 0x02115C24
extern ActFn g_t02069724[];  // 0x02115BE8
extern ActFn g_t020697cc[];  // 0x02115BF0
extern ActFn g_t0206a0c8[];  // 0x020DA888
extern ActFn g_t0206ab6c[];  // 0x020DA914
extern ActFn g_t0206b068[];  // 0x02115D30
extern ActFn g_t0206b34c[];  // 0x020DA968
extern ActFn g_t0206b5b8[];  // 0x02115D58
extern ActFn g_t0206b7d4[];  // 0x02115D74
extern ActFn g_t0206ba64[];  // 0x02115D84
extern ActFn g_t0206bc60[];  // 0x02115DB0
extern ActFn g_t0206c398[];  // 0x02115DCC
extern ActFn g_t0206c704[];  // 0x02115E1C
extern ActFn g_t0206c894[];  // 0x020DAC94
extern ActFn g_t0206cf74[];  // 0x020DAD08
extern ActFn g_t0206d3fc[];  // 0x020DAD54
extern ActFn g_t0206d5c4[];  // 0x021161C0
extern ActFn g_t0206d610[];  // 0x02115EE8
extern ActFn g_t0206d6b0[];  // 0x02115EF8
extern ActFn g_t0206d704[];  // 0x02115F00
extern ActFn g_t0206d8f0[];  // 0x02115F50
extern ActFn g_t0206da58[];  // 0x02115F20
}
