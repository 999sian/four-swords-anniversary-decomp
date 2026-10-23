// Slice R7C - private types and externs for the NitroSystem G2D band
// 0x020c2b90..0x020c4574.  Slice-unique names only (R7C*), so nothing here
// collides with another region's header.
#ifndef R7C_G2D_H
#define R7C_G2D_H

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned int   u32;
typedef signed int     s32;

#define R7C_EXTERN extern "C"
#define func_020c577c(args) func_020c577c(const SDKCharCanvas* cc, const SDKFont* font, s32 x, s32 y, s32 color, const void* glyphData)
#define func_020c5bec(args) func_020c5bec(const SDKCharCanvas* cc, u32 color, s32 x, s32 y, s32 w, s32 h)
#define func_020c5a54(args) func_020c5a54(const SDKCharCanvas* cc, u32 color, s32 x, s32 y, s32 w, s32 h)
#define func_020c53b4(args) func_020c53b4(const void* arg)

// Character-canvas area size word: width and height in log2 OBJ units.
union R7CCharAreaSize { u32 raw; struct { u32 w : 8; u32 h : 8; u32 : 16; } f; };

// Repeats a palette index over a word: 4bpp (format 4) every nibble, 8bpp every byte.
static inline u32 R7CColorPattern(u32 color, u32 format)
{
    if (format == 4) {
        color |= color << 4;
        color |= color << 8;
    } else {
        color |= color << 8;
    }
    return color | (color << 16);
}

struct SDKGlyphBlit {
    u32* dst;
    const u8* src;
    s32 x, y, w, h;
    s32 stride, srcBits, dstBits;
    u32 color;
};

// ---------------------------------------------------------------- NNS_FND allocator
// The four-word record the 0x020c2b90 / 0x020c2bb4 thunks traverse with
// `mov r2,r0; ldmib r2,{r0,r2}` and that NNS_FndInitAllocatorForExpHeap fills in.
typedef void* (*R7CAllocFn)(void* heap, u32 size, u32 data);
typedef struct R7CAllocator {
    R7CAllocFn alloc;   // +0x00
    void*      heap;    // +0x04
    u32        data;    // +0x08
    u32        rsvd;    // +0x0c
} R7CAllocator;

R7C_EXTERN void* NNS_FndAllocFromExpHeapEx(void* heap, u32 size, u32 data); // 0x020c26cc
R7C_EXTERN void* NNS_FndAllocFromFrmHeapEx(void* heap, u32 size, u32 data); // 0x020c28bc

// ---------------------------------------------------------------- binary-block linker
// NNS_G2dFindBinaryBlock walks a linked list of 8-byte entries hanging off the
// file root's u16 at +0x0c (offset) / +0x0e (count).
typedef struct R7CBinList {
    u32 binType;
    u32 nextOffset;
} R7CBinList;

typedef struct R7CBinFile {
    u8  pad00[0x0c];
    u16 blockListOffset;   // +0x0c
    u16 numBlocks;         // +0x0e
} R7CBinFile;

// A bare `{ u16 count; u16 pad; u32* offset; }` table.  `offset` is a byte offset from the table
// until NNSi_G2dUnpackOffsetTable runs and an absolute pointer to the u32 entry array afterwards;
// the function then turns every entry of that array into a pointer as well.
typedef struct R7COffsetTable {
    u16  count;
    u16  pad;
    u32* offset;
} R7COffsetTable;

// ---------------------------------------------------------------- cell bank
// 0x020c2e18: (flag & 1) picks a 16-byte or an 8-byte cell record.
typedef struct R7CCellBankData {
    u16 numCells;   // +0x00
    u16 flag;       // +0x02
    void* cellArray; // +0x04  (already relocated by the caller before this is read)
} R7CCellBankData;

R7C_EXTERN void* NNSi_G2dGetCellByIdx(R7CCellBankData*, u32); // 0x020c2e80

// ---------------------------------------------------------------- AnimController
// Field offsets read by 0x020c30e8 / 0x020c323c / 0x020c33ec / 0x020c3444.
typedef struct R7CAnimCtrl {
    void* pFrame;         // +0x00 current frame record
    void* pCurFrameData;  // +0x04
    u32   reverse;        // +0x08
    u32   loopMode;       // +0x0c
    u32   time;           // +0x10
    u32   speed;          // +0x14
    u32   unk18;          // +0x18 (flip mode selector)
    void* pSeq;           // +0x1c
    u8    rnd[0x14];      // +0x20 .. +0x33
} R7CAnimCtrl;

R7C_EXTERN void NNSi_G2dRndInit(void* rnd);                    // 0x020c342c
R7C_EXTERN void NNSi_G2dRndSetType(void* rnd, u16 type);       // 0x020c3efc
R7C_EXTERN void NNS_G2dResetAnimCtrlState(R7CAnimCtrl*);       // 0x020c3444
R7C_EXTERN void NNSi_G2dAnimCtrlHandleBoundary(R7CAnimCtrl*);  // 0x020c30e8
R7C_EXTERN s32  NNS_G2dTickAnimCtrl(R7CAnimCtrl*);             // 0x020c323c

// ---------------------------------------------------------------- cell animation
typedef struct R7CRnd {
    u32 type;       // +0x00
    u32 scaleX;     // +0x04   fixed point
    u32 scaleY;     // +0x08   fixed point
    u16 pad0c[3];   // +0x0c .. +0x11
    u16 flags;      // +0x12
} R7CRnd;

typedef struct R7CCellAnim {
    R7CAnimCtrl ctrl;      // +0x00 .. +0x33
    void*  cellBank;       // +0x34
    u32    unk38;          // +0x38
    R7CRnd rnd;            // +0x3c
} R7CCellAnim;


R7C_EXTERN void NNS_G2dInitAnimCtrl(R7CAnimCtrl*);                        // 0x020c33ec
R7C_EXTERN void NNS_G2dSetCellAnimationSequence(R7CCellAnim*, void*);      // 0x020c404c
R7C_EXTERN void NNSi_G2dCellAnimApplyCurrentFrame(R7CCellAnim*);          // 0x020c3f34

#endif // R7C_G2D_H
