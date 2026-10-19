// Slice R7 (0x020c0000-0x020d0000): NitroSystem NNS_Snd / NNS_SndArc, 0x020c0130-0x020c1e88.
//
// This band is the ARM9 half of the SDK's sound-archive layer.  The one global it goes through
// is 0x021848b0, a `NNS_SND_ARC*` holding the arc currently being played; every accessor in the
// band reaches it through that single word, so the functions below take no arc argument at all.
//
// Layout, all of it read off the ROM rather than assumed:
//
//   0x021848b0  "g_sndArc"  NNS_SND_ARC*   -- the current arc
//
//   NNS_SND_ARC -- the +0x30-byte archive header is copied over this block at 0x020c050c, which
//   then resolves three of its offset words to base-relative pointers.  Which header word lands
//   in which arc field is paired as measured, not as the SDK names them:
//     hdr +0x10  u32  ->  arc +0x94
//     hdr +0x18  u32  ->  arc +0x98   the six-sub-table directory described below
//     hdr +0x20  u32  ->  arc +0x90   the file table described below
//     hdr +0x30  u32  zeroed by the init
//     arc +0x9c  u32  read chunk size, the cap in NNS_SndArcReadFile (0x020c08cc)
//
//   FAT record, 16 bytes, at FAT+0x0c+i*16, with the count at FAT+0x08:
//     +0x00  u32  file offset in the arc
//     +0x04  u32  file size          (NNS_SndArcGetFileSize reads FAT+i*16+0x10)
//     +0x08  void* loaded pointer    (NNS_SndArcGetFileAddress reads FAT+i*16+0x14)
//
//   The directory at arc+0x98 holds six sub-tables, one per 4-byte slot at +0x08, +0x0c, +0x10,
//   +0x14, +0x18 and +0x1c.  A slot is a byte offset *from the directory itself*, so a zero
//   slot means "table absent" and the accessors return 0 without touching memory.  A present
//   table is:  +0x00 u32 entry count, then entry[i] at +0x04+i*4, each an offset from the
//   directory rather than a pointer.  The six NNS_SndArcGet*Info accessors differ only in which
//   of the six slots they load, which is why they compile to six copies of one body.
#pragma once

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

struct NNS_SND_ARC {
    u8 hdr[0x10];      // +0x00  copied from the archive header by NNS_SndArcInitImpl
    u32 sym2Offset;    // +0x10
    u32 pad0a;         // +0x14
    u32 dirOffset;     // +0x18
    u32 pad0c;         // +0x1c
    u32 fatOffset;     // +0x20
    u8 pad1[0x0c];     // +0x24
    u32 zeroed;        // +0x30
    u8 pad2[0x5c];     // +0x34
    u8* fat;           // +0x90
    u8* sym2;          // +0x94
    u8* dir;           // +0x98
    u32 chunkSize;     // +0x9c
};

struct NNS_SND_ARC_FILE {
    u32 offset;
    u32 size;
    void* loaded;
    u32 reserved;
};
struct NNS_SND_ARC_FAT {
    u32 signature;
    u32 size;
    u32 count;
    NNS_SND_ARC_FILE files[1];
};

// Offsets of the six sub-table slots inside the arc+0x98 directory.
#define SND_DIR_SEQ     0x08
#define SND_DIR_SEQARC  0x0c
#define SND_DIR_BANK    0x10
#define SND_DIR_WAVE    0x14
#define SND_DIR_PLAYER  0x18
#define SND_DIR_GROUP   0x1c

extern NNS_SND_ARC* g_sndArc;   // 0x021848b0
