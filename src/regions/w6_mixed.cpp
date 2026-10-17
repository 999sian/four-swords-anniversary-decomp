typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

extern "C" u8* func_0208da4c(void); // 0x0208DA4C
extern "C" u32 func_02010910(void*, void*); // 0x02010910
extern "C" u32 func_02010a28(void*, void*, u32); // 0x02010A28
extern "C" void* func_020c8104(void); // 0x020C8104
extern "C" s32 func_020197d8(void); // 0x020197D8
extern "C" void func_020c8314(void*); // 0x020C8314
extern "C" void func_020c8340(void*); // 0x020C8340
extern "C" void func_02056b40(const char*); // 0x02056B40
extern "C" const char s_alldat_02115310[];  // 0x02115310 "dataPub:/savedata/all.dat"
extern "C" const char s_savedir_0211532c[]; // 0x0211532C "dataPub:/savedata/"
extern "C" const char s_alldat_02115340[];  // 0x02115340 "dataPub:/savedata/all.dat"
extern "C" const char s_alldat_0211535c[];  // 0x0211535C "dataPub:/savedata/all.dat"
extern "C" const char s_backup_02115378[];  // 0x02115378 "dataPub:/savedata/backup.dat"
// FSFile (0x48 bytes): only the status word is touched here; bit 0 = busy.
struct FSFile {
    u8 pad00[0x0c];
    u32 stat;          // +0x0c
    u8 pad10[0x38];
};

static inline int FS_IsBusy(volatile const FSFile* file)
{
    return (file->stat & 1) ? 1 : 0;
}

// the save-state block at 0x02171d10
struct SaveState {
    u32 mode;          // +0
    u32 loaded;        // +4  set once all.dat has been read, cleared after a write
    u32 length;        // +8  length of the file last read
};
extern "C" SaveState g_saveState;      // 0x02171d10
extern "C" u32 g_02171e24;             // 0x02171e24 write-abort request: 1 asked, 3 taken, 4 done

extern "C" void FSi_InitCommandFile(FSFile*);                    // 0x020102D4
extern "C" int func_02010300(const char*, u32);                  // 0x02010300 create file
extern "C" int func_02010b1c(FSFile*, const char*, u32);         // 0x02010B1C open file
extern "C" s32 func_0200f860(const char*);                       // 0x0200F860 archive result code
extern "C" int func_02010aac(FSFile*, u32);                      // 0x02010AAC set file length
extern "C" s32 func_02010d54(FSFile*, const void*, s32);         // 0x02010D54 write file (async)
extern "C" int FS_WaitAsync(FSFile*);                            // 0x02010124
extern "C" int FS_CloseFile(FSFile*);                            // 0x02010BA0
extern "C" u32 FS_GetFileLength(FSFile*);                        // 0x02010BE0
extern "C" s32 FS_ReadFile(FSFile*, void*, s32);                 // 0x02010C84

s32 func_02056b74(const char*, void*, u32);
u32 func_02056e1c(u32, void*);
s32 Save_EnsureFiles(void);

// One entry of the save region table at 0x020d8550 (12 bytes, indexed by region & 7).
struct SaveRegion {
    u16 size;          // +0  payload bytes
    u16 hdrBlock;      // +2  block of the 8-byte header
    u16 f4;
    u16 dataBlock;     // +6  first payload block
    u32 f8;
};

// 8-byte region header: checksum pair, then the magic the checksum covers.
struct SaveHdr {
    u16 sum;           // +0
    u16 nsum;          // +2  0x10000 - sum
    u32 magic;         // +4  'S4FT'
};

extern "C" SaveRegion* Save_GetRegionDesc(int region);                  // 0x02056564
extern "C" u32 Save_Sum16(u16* p, u32 n);                               // 0x02056120
extern "C" void Save_WriteBlocks(void* rec, u32 first, s32 nbytes);     // 0x020569CC
extern "C" void func_02015af8(const void* src, void* dst, u32 n);       // 0x02015AF8 MIi_CpuCopy32
int func_02056e70(int result);                                         // 0x02056E70 FS result -> save mode
extern "C" const u8 data_020d8524[];               // 0x020d8524 {0xffff, 0xffff, 'INIT'}
extern "C" const u8 s_saveSignature32[];           // 0x020d852c
extern "C" const u8 s_saveHeaderTemplate_S4FT[];   // 0x02117e50
extern "C" u8 g_02171df8[16];                      // 0x02171df8 region-7 image




u32 func_0205663c(u32 slot);                                   // 0x0205663C read all.dat / backup.dat
u32 func_020565e8(u32 first, SaveHdr* h);                      // 0x020565E8 read + classify header
u32 func_02056478(SaveHdr* h, void* data, u32 n);              // 0x02056478 checksum ok
extern "C" u32 Save_VerifyBlocks(u32 first, void* rec, s32 nbytes);           // 0x0205657C
extern "C" void r5_saveForEach_02056d00(void* rec, u32 first, s32 nbytes);    // 0x020566DC read blocks
extern "C" void func_02015ae4(u32 fill, void* dst, u32 n);     // 0x02015AE4 MIi_CpuClear32









extern "C" u8 g_0212c7c8[];               // 0x0212C7C8 stage state block (+1 layout kind)
extern "C" u16 g_0212c75c[];              // 0x0212C75C BG control shadow
extern "C" u8 g_0212c648[];               // 0x0212C648 BG anchor block (+0x28/+0x2a u16 x/y, 12.4)
extern "C" const u16 data_020ce4d0[];     // 0x020CE4D0
extern "C" void func_0208ae14(void);      // 0x0208AE14 (thumb)
extern "C" u16 g_021387a0[];              // 0x021387A0 0x4000-byte map staging buffer
extern "C" void* const data_020d7680[];   // 0x020D7680 per-index map data
extern "C" u16 g_02158fa4[];              // 0x02158FA4
extern "C" u16 g_02163fa8[];              // 0x02163FA8
extern "C" void func_02029a50(void* p, u32 size);                     // 0x02029A50 clear
extern "C" void func_02021ec4(void* data, u32 flag);                  // 0x02021EC4
extern "C" void func_0202a128(u16* dst, const u16* src, u16 w, u16 h); // 0x0202A128 copy rows
extern "C" void func_02057344(void);                                  // 0x02057344





extern "C" u32 g_0215bfa4[];              // 0x0215BFA4
extern "C" u32 g_02166fa8[];              // 0x02166FA8
extern "C" u16 g_02140fa0[];              // 0x02140FA0
extern "C" u16 g_02148fa0[];              // 0x02148FA0
extern "C" u8 g_02158fa0[];               // 0x02158FA0
extern "C" u8 g_02163fa4[];               // 0x02163FA4
extern "C" u8 g_02135640[];               // 0x02135640
extern "C" u8 g_02135840[];               // 0x02135840
extern "C" u32 g_02134914;                // 0x02134914
extern "C" void MIi_CpuCopyFast(const void* src, void* dst, u32 n);   // 0x02015B5C
void Layout_Expand(u16* dst, u8* tab);                                // 0x0202382C


extern "C" u16 data_020d8168[];     // 0x020D8168 (w, h) per layout, 12.4
extern "C" void* const data_020d78b4[];   // 0x020D78B4 per-layout map data

struct W6Ent {
    u8 pad00[9];
    u8 state;          // +0x09 handler index
    u8 sub;            // +0x0a
    u8 pad0b[9];
    u8 f14;            // +0x14
    u8 pad15[2];
    u8 timer;          // +0x17
    u8 count;          // +0x18
    u8 pad19[0x19];
    s16 f32;           // +0x32
    u8 pad34[2];
    s16 f36;           // +0x36
    u32 f38;           // +0x38
    u8 pad3c;
    u8 f3d;            // +0x3d
    u8 pad3e[3];
    u8 f41;            // +0x41
    u8 pad42[0x16];
    W6Ent* f58;        // +0x58
    u8 pad5c[0x20];
    u32 f7c;           // +0x7c
};
struct Slot94 {
    W6Ent* ent;
    u8 pad[0x90];
};
extern "C" Slot94 g_0212ced8[];                         // 0x0212CED8
extern "C" void (*const data_020d85b8[])(W6Ent*);       // 0x020D85B8 state handlers
extern "C" void func_02057614(W6Ent* e);                // 0x02057614
extern "C" void func_020857c8(W6Ent* e);                // 0x020857C8 (thumb)
extern "C" W6Ent* func_02076858(int id, int a, int b);  // 0x02076858 spawn
extern "C" void func_02076fe0(s32 id);                  // 0x02076FE0 sound
extern "C" void Ent_Free(W6Ent* e);                     // 0x0204BE88
extern "C" void func_02050390(W6Ent*, W6Ent*, s32, s32);  // 0x02050390
extern "C" const s8 data_021154f4[];                    // 0x021154F4 (dx, dy) pairs


