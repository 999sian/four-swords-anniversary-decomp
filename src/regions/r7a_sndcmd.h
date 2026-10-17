// Slice R7A, sub-band 0x020c0130-0x020c05c4: the NNS_Snd command/driver half.
//
// 0x0218485c is NOT a pointer global.  Every function that touches it does
// `ldr rX, [pc, #..]` to that address and then indexes off the *loaded address*
// (`ldr r1, [r6, #0x24]`, `str r4, [r6]`, `add r0, r6, #0x3c`), so the symbol is the
// record itself and the "player handle" lives at +0x00 inside it.
//
// The record, all offsets read off the ROM:
//
//   +0x00  void*   handle     tested != 0 by 0x020c02d0/0x020c0350/0x020c0434/0x020c048c,
//                           cleared by 0x020c02b0 and at the tail of 0x020c0350
//   +0x04  s32     mode       early-out when non-zero in 0x020c02d0; == 1 selects the
//                           four-zero-argument output-selector command in 0x020c0350
//   +0x0c  void*   bufA       zeroed then DC-flushed, twice, by 0x020c048c
//   +0x10  void*   bufB
//   +0x14  u32     bufLen     byte count for both buffers
//   +0x1c  u32     flag       stored 0 by 0x020c048c
//   +0x20  u32     seqId      non-zero -> SND_20bf45c in 0x020c0350
//   +0x24  u32     chMask     channel mask, arg 0 of every SND_* command here
//   +0x28  u32     chArg      arg 1; non-zero -> SND_20bf48c in 0x020c0350
//   +0x2c  s32     bank       sequence bank.  Signed: every use is the same
//                           `(bank >= 0) ? 1 << bank : 0` mask, and a negative bank
//                           also suppresses two blocks in 0x020c0350.
//   +0x3c  QUEUE   queue      the command ring; see below
//   +0x4c  u32     pending    non-zero gates the ring flush in 0x020c02d0
//   +0x50  u32     lastVol    last value applied by 0x020c02d0
//
// QUEUE (0x020c1e54/0x020c1e88/0x020c1ea0 read exactly these four words):
//   +0x00 u32 read cursor, +0x04 u32 table base, +0x08 u32 write cursor, +0x0c u32 end.
//
// The per-sequence record that 0x020c0130 and 0x020c01a0 take by pointer is a different
// type; only the fields this band reads are named:
//
//   +0x08 / +0x18  passed whole to SND_201d678 / SND_201d698
//   +0x2c  u32     flag; bit 1 makes 0x020c0130 return, and it is then set
//   +0x44  u32     written by 0x020c01a0, added to the table entry before the volume calc
//   +0x48  u32     timer id, shifted into arg 0
//   +0x4c  u32     timer id, shifted into arg 2
//   +0x50  u32     channel count, the loop bound of 0x020c01a0
//   +0x54  u8[]    channel list, one byte per entry
#pragma once

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

#define EXTERN_C_DECL extern "C"

struct SND_QUEUE {
    u32 read;   // +0x00
    u32 base;   // +0x04
    u32 write;  // +0x08
    u32 end;    // +0x0c
};

struct SND_PLAYER {
    void*  handle;    // +0x00
    s32    mode;      // +0x04
    u8     pad08[4];  // +0x08
    void*  bufA;      // +0x0c
    void*  bufB;      // +0x10
    u32    bufLen;    // +0x14
    u32    pad18;     // +0x18
    u32    flag;      // +0x1c
    u32    seqId;     // +0x20
    u32    chMask;    // +0x24
    u32    chArg;     // +0x28
    s32    bank;      // +0x2c
    u8     pad30[0x0c];  // +0x30
    SND_QUEUE queue;  // +0x3c
    u32    pending;   // +0x4c
    u32    lastVol;   // +0x50
};

// The per-sequence record.  Only the members this band reads are named; the array is
// declared one-past-the-end so the indexed read at +0x54 + i is expressible.
struct SND_SEQ {
    u8  pad00[0x2c];
    u32 flag;       // +0x2c
    u8  pad30[0x14];
    u32 bias;       // +0x44
    u32 timerA;     // +0x48
    u32 timerB;     // +0x4c
    u32 chanCount;  // +0x50
    u8  chan[1];    // +0x54
};

// One 8-byte record per channel: the volume is looked up at bias + entry[1].
struct SND_VOL_TAB {
    u32 head;
    u32 off;
};

struct SND_ARC {
    u8  hdr[0x10];
    u32 sym2Offset;  // +0x10
    u32 pad014;
    u32 dirOffset;   // +0x18
    u32 pad01c;
    u32 fatOffset;   // +0x20
    u8  pad24[0x0c];
    u32 zeroed;      // +0x30
    u8  pad34[0x5c];
    u8* fat;         // +0x90
    u8* sym2;        // +0x94
    u8* dir;         // +0x98
    u32 chunkSize;   // +0x9c
};

struct SND_FAT_REC {
    u32   offset;  // +0x00
    u32   size;    // +0x04
    void* loaded;  // +0x08
};

extern SND_PLAYER  g_0218485c;   // 0x0218485c, the player record itself
extern u32         g_02184814;   // 0x02184814
extern u32         g_0218481c;   // 0x0218481c, task queue handed to SND_2018090
extern SND_VOL_TAB g_02184794[8];  // 0x02184794
extern SND_ARC*    g_sndArc;     // 0x021848b0, defined by the NNS_SndArc accessor file

// --- SND hardware command queue ---------------------------------------------
EXTERN_C_DECL void r7a_SND_201aca4(s32 mask, s32 a, s32 mask2, s32 d);  // cmd 0x0c, 4 args
EXTERN_C_DECL s32  r7a_SND_201accc(s32 a, s32 b, s32 mask, s32 d);      // cmd 0x0d, 4 args
EXTERN_C_DECL void r7a_SND_201ad70(s32 mask, s32 a, s32 b);             // cmd 0x14, 3 args
EXTERN_C_DECL void r7a_SND_201ae84(s32 a, s32 b, s32 c, s32 d);         // cmd 0x19, 4 args
EXTERN_C_DECL s16  r7a_SND_201ba08(s32 idx);
EXTERN_C_DECL void r7a_SND_201d678(void* p);
EXTERN_C_DECL void r7a_SND_201d698(void* p);

// --- sound player primitives ------------------------------------------------
EXTERN_C_DECL s32  r7a_SND_2018090(void* queue, void* out, s32 block);
EXTERN_C_DECL void* r7a_SND_201b4b8(void);
EXTERN_C_DECL s32  r7a_SND_201b2b0(s32 flag);
EXTERN_C_DECL s32  r7a_SND_201b44c(void* p);
EXTERN_C_DECL void r7a_SND_20bf45c(s32 v);
EXTERN_C_DECL void r7a_SND_20bf48c(s32 v);
EXTERN_C_DECL void r7a_SND_20bf4a8(s32 v);
EXTERN_C_DECL s32  r7a_SND_20c1e54(void* q);
EXTERN_C_DECL void r7a_SND_20c1e88(void* q);
EXTERN_C_DECL s32  r7a_SND_20c1ea0(void* q);

// --- memory / cache ---------------------------------------------------------
EXTERN_C_DECL void r7a_MI_memset(void* d, s32 v, s32 n);   // 0x02015ae4
EXTERN_C_DECL void r7a_MI_memcpy(void* d, void* s, s32 n);  // 0x02015af8
EXTERN_C_DECL void r7a_DC_flush(void* p, s32 n);           // 0x020184b8

// --- this band --------------------------------------------------------------
EXTERN_C_DECL void r7a_020c0130(SND_SEQ* seq);
EXTERN_C_DECL void r7a_020c01a0(SND_SEQ* seq, u32 bias);
EXTERN_C_DECL void r7a_020c02b0(void);
EXTERN_C_DECL void r7a_020c02d0(void);
EXTERN_C_DECL void r7a_020c0350(void);
EXTERN_C_DECL void r7a_020c0434(void);
EXTERN_C_DECL void r7a_020c048c(void);
EXTERN_C_DECL void r7a_020c050c(SND_ARC* arc, u8* buf);
