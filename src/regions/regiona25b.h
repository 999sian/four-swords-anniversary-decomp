// Group B of cluster 0x0205f848-0x02062e14 (functions 0x0205fe24-0x02060404).
//
// Derived from src/regions/regiona25.h, widened where this group reads a field at a second width
// than regiona25.h declares, and where regiona25.h models +0x28 of Party as a raw byte:
//
//   * Actor +0x38  u32   (0x0205fe24 adds 0x4000 to the whole word)
//   * Actor +0x3a  s16   (the same word, read signed; regiona25.h has it u16)
//   * Actor +0x60  Ref*  (a small sub-object; regiona25.h calls it `mask`)
//   * Actor +0x7c  u16   *and* a pointer — reached through a cast, storage declared once (§13l)
//   * Party +0x0c  u8    (regiona25.h has it inside pad0b)
//   * Party +0x28  Actor* (the same 0x94-byte record shape as Actor: +0x17/+0x2a/+0x2b/+0x36 line up)
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

#define EXTERN_C_DECL extern "C"

struct Actor;

// --- shared globals ---------------------------------------------------------
struct Ctx {
    u8     live    ; // +0x00  element count of the Party bank
    u8   pad01[0x13];
    u8     state   ; // +0x14
    u8   pad15[2];
    u8     timer   ; // +0x17
};

// Camera box: 0x18/0x1a origin.
struct Cam {
    Actor* owner  ; // +0x00  the actor Scroll_Create installed
    u8   pad04[0x18 - 0x04];
    u16    ox     ; // +0x18
    u16    oy     ; // +0x1a
};

// The sub-object hanging off Actor +0x60: only bytes +2 and +4 are touched by this group.
struct Ref {
    u8 pad00[2];
    u8 a02;
    u8 a03;
    u8 a04;
};

struct Party {
    u8   pad00[8];
    u16  kind    ; // +0x08
    u8   pad0a[2];
    u8   a0c     ; // +0x0c
    u8   pad0d[0x1b];
    Actor* sub   ; // +0x28
    u8   pad2c[0xc];
    u8   a38     ; // +0x38
    u8   pad39[0x94 - 0x39];
};

struct Actor {
    u8   pad00[8];
    u8 a08;                            // +0x08
    u8 a09;                            // +0x09
    u8 a0a;                            // +0x0a
    u8 a0b;                            // +0x0b
    u32 anim;                          // +0x0c
    u32 w10;                          // +0x10  0x0205ff54 stores 0x18000 here
    u8 a14;                            // +0x14  state byte
    u8 a15;                            // +0x15  sub-state byte
    u8 a16;                            // +0x16
    u8 a17;                            // +0x17  timer
    u8   pad18[4];
    u32 flags;                         // +0x1c
    u8   pad20[4];
    s16 a24;                           // +0x24
    u8   pad26[0x29 - 0x26];
    u8 f29;                            // +0x29
    u8 f2a;                            // +0x2a
    u8 f2b;                            // +0x2b
    u8   pad2c[6];
    s16 x;                             // +0x32
    s16 x34;                           // +0x34
    s16 y;                             // +0x36
    u32 w38;                           // +0x38  the s16 at +0x3a is reached by cast
    u8   pad3c[0x48 - 0x3c];
    u8   pad48[0x50 - 0x48];
    u16 id;                            // +0x50
    u8   pad52[6];
    u32 f58;                           // +0x58  holds a sub-object pointer
    u8   pad5c[2];
    u8 f5e;                            // +0x5e
    u8   pad5f[1];
    Ref* sub60;                        // +0x60
    u8   pad64[0x70 - 0x64];
    u16 w70;                           // +0x70
    u16 w72;                           // +0x72
    u8   pad74[4];
    u16 w78;                           // +0x78
    u8   pad7a[2];
    u16 f7c;                           // +0x7c  also read as a pointer, via cast
    u8   pad7e[2];
};

#define A38_S(a)   (*(s16 *)((u8 *)(a) + 0x3a))
#define A7C_P(a)   (*(void **)((u8 *)(a) + 0x7c))

// The .bss this group touches (past the image end: no dsd symbol, no relocation, so the bodies
// that read it are ROM transcriptions with the pool words as constants):
//   0x0212c7c8 Ctx (+0x00 live count, +0x14 state, +0x17 timer)   0x0212ceb0 Party[4], 0x94 each
//   0x0212c648 Cam                                                 0x02134954 slot mask words
//   0x0212c584 u16 zone table                                      0x0217d384 flag bytes

// --- callees (exact dsd symbol names) ---------------------------------------
extern "C" {
u32   Msg_Select(u32 a);                          // 0x02027ec4
void  func_02049eb8(void);                        // 0x02049eb8
void  func_02049f0c(u16 a);                       // 0x02049f0c
void* Func_0204bcc8(void);                        // 0x0204bcc8 (no arguments: it loads r0 from its own pool first)
void  Ent_Free(void* a);                          // 0x0204be88
void  func_0204c178(int a, void* b);              // 0x0204c178
void  func_0204fa60(void* a, u32 b);              // 0x0204fa60
void  Ent_RecalcBox(void* a, void* b);            // 0x0205031c
u32*  Func_02056f30(u16 a);                       // 0x02056f30
void  func_020266f8(void);                        // 0x020266f8
void  func_02053958(void);                        // 0x02053958
void  func_02057508(u16 a, u16 b);                // 0x02057508
void  func_02060a70(void* a);                     // 0x02060a70
void  func_020608cc(void* a);                     // 0x020608cc
void* F_02076858(int a, int b, u32 c);            // 0x02076858
void  a5_sound(int a);                            // 0x02076fe0
}
