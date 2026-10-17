// Slice fsoam - NitroSystem FS/NARC image loader, G2D anim controller, OAM manager,
// image/palette load cores (0x020c29c8..0x020c4010). Private types + externs.
#ifndef W3_B20C0_FSOAM_H
#define W3_B20C0_FSOAM_H

typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned int   u32;
typedef signed int     s32;

#define FX extern "C"

// ---------------------------------------------------------------- FS / NARC
// FSArchive is the 0x5c-byte SDK prefix initialized at 0x0200fce4.
// NARC archives append the backing image and the FAT/FIMG pointers.
typedef struct FsArchive { u8 raw[0x5c]; } FsArchive;
typedef struct NarcArchive {
    FsArchive archive;
    u8* narc;                      // 0x5c: original NARC image
    u8* fat;                       // 0x60: FAT block header
    u8* img;                       // 0x64: FIMG payload
} NarcArchive;
typedef struct FsFile { u32 pad0[2]; FsArchive* arc; u8 raw[60]; } FsFile; // 0x48 bytes

FX int   parse_NARC(void* narc);                                       // 0x020c2984
FX void  func_0200fce4(FsArchive*);                                    // 0x0200fce4 FS_InitArchive
FX u32   strlen(const char*);                                          // 0x02008264
FX int   func_0200fd08(FsArchive*, const char*, u32);                    // 0x0200fd08 FS_RegisterArchiveName
FX int   func_02012410(FsArchive*, void*, u32, u32, u32, u32, u32, u32); // 0x02012410 FS_LoadArchive
FX void  func_0200fe08(FsArchive*);                                    // 0x0200fe08 FS_ReleaseArchiveName
FX void  FSi_InitCommandFile(FsFile*);                                 // 0x020102d4
FX int   FS_OpenFile(FsFile*, const char*);                            // 0x02010edc
FX int   func_02012780(FsFile*);                                       // 0x02012780
FX void  FS_CloseFile(FsFile*);                                        // 0x02010ba0

// ---------------------------------------------------------------- misc SDK
FX void  MIi_CpuClear16(u32 data, void* dst, u32 size);                // 0x02015ab0
FX void  DC_FlushRange(const void* p, u32 size);                       // 0x020184b8

#endif
