#define EXTERN_C_DECL extern "C"

#include "region.h"

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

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
extern "C" SaveState data_02171d10;
#define g_saveState data_02171d10
// write-abort request: 1 asked, 3 taken, 4 done
extern "C" u32 data_02171e24;
#define g_02171e24 data_02171e24
// region-7 image
extern "C" u8 g_02171df8[16];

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

struct GlobalContextSave {
    union {
        u16 words[1];
        struct {
            u8  pad000[0x4b0];
            u16 saveBuf[0x400]; // +0x4b0
        };
    };
};

extern "C" {
void* func_020c8104(void);
s32 func_020197d8(void);
void func_020c8314(void*);
void func_020c8340(void*);
GlobalContextSave* GetGlobalContext(void);
u32 Save_Sum16(const void* p, u32 n);
int _Z13func_02056e70i(int result);   // func_02056e70(int): FS result -> save mode
void func_02015ae4(u32 fill, void* dst, u32 n);         // MIi_CpuClear32
void func_02015af8(const void* src, void* dst, u32 n);  // MIi_CpuCopy32
int func_020106d8(const char*, u32);
s32 func_0200f860(const char*);
u32 func_02010910(void*, void*);
u32 func_02010a28(void*, void*, u32);
void FSi_InitCommandFile(FSFile*);
int func_02010300(const char*, u32);
int func_02010b1c(FSFile*, const char*, u32);
int func_02010aac(FSFile*, u32);
s32 func_02010d54(FSFile*, const void*, s32);
int FS_WaitAsync(FSFile*);
int FS_CloseFile(FSFile*);
u32 FS_GetFileLength(FSFile*);
s32 FS_ReadFile(FSFile*, void*, s32);

extern u32 data_020d851c[];
extern const u8 data_020d8524[];               // {0xffff, 0xffff, 'INIT'}
extern const char s_saveSignature32[];
extern u16 data_020d8550[];
extern const u8 s_saveHeaderTemplate_S4FT[];
extern u32 data_021152d0[];
extern const char s_path_all_dat[];
extern const char s_path_backup_dat[];
extern const char data_02115310[];
extern const char s_path_savedata_dir[];
extern const char data_02115340[];
extern const char data_0211535c[];
extern const char data_02115378[];

void func_0205614c(int n, void* d);
int func_02056160(int n, void* d);
void func_02056174(void* d);
s8 func_02056188(void* d);
void func_020561a4(int n);
s32 DSiModeQuery(void);
s32 func_020562ec(int region, void* buf);
u32 func_02056478(SaveHdr* h, void* data, u32 n);
u32 func_020564e4(SaveHdr* h);
SaveRegion* Save_GetRegionDesc(int region);
u32 Save_VerifyBlocks(u32 first, void* rec, s32 nbytes);
u32 func_020565e8(u32 first, SaveHdr* h);
u32 Save_ReadFile(u32 slot);
void func_020566dc(void* rec, u32 first, s32 nbytes);
s32 Save_EnsureFiles(void);
void func_0205687c(int region, void* data);
void func_02056998(int n);
void Save_WriteBlocks(void* rec, u32 first, s32 nbytes);
s32 Save_InitDefaultImage(void);
int func_02056b40(const char* path);
s32 func_02056b74(const char* path, void* buf, u32 size);
s32 func_02056c7c(void* buf, const char* path);
int func_02056d00(u32 idx, void* rec);
u32 func_02056d44(u32 idx, void* rec);
void func_02056ddc(u32 idx, void* rec);
u32 func_02056e1c(u32 size, void* file);
}

// rom: 0x0205614c func_0205614c
extern "C" void func_0205614c(int n, void* d)
{
    func_0205687c((u8)(n | 4), d);
}

// rom: 0x02056160 func_02056160
extern "C" int func_02056160(int n, void* d)
{
    return func_020562ec((u8)(n | 4), d);
}

// rom: 0x02056174 func_02056174
extern "C" void func_02056174(void* d)
{
    func_0205687c(7, d);
}

// rom: 0x02056188 func_02056188
extern "C" s8 func_02056188(void* d)
{
    return func_020562ec(7, d);
}

// rom: 0x020561a4 func_020561a4
extern "C" void func_020561a4(int n)
{
    Save_WriteBlocks(data_020d851c, Save_GetRegionDesc((u8)(n | 4))->hdrBlock, 8);
    Save_EnsureFiles();
}

// rom: 0x020561d0 DSiModeQuery
extern "C" s32 DSiModeQuery(void)
{
    s32 r = Save_ReadFile(1);
    if (r == 0 && g_saveState.length == 0x800) {
        SaveRegion* d = Save_GetRegionDesc(3);
        if (Save_VerifyBlocks(d->dataBlock, (void*)s_saveSignature32, d->size) == 0) {
            g_saveState.mode = _Z13func_02056e70i(r);
            return 1;
        }
    }
    r = Save_ReadFile(2);
    if (r == 0 && g_saveState.length == 0x800) {
        SaveRegion* d = Save_GetRegionDesc(3);
        if (Save_VerifyBlocks(d->dataBlock, (void*)s_saveSignature32, d->size) == 0) {
            g_saveState.mode = _Z13func_02056e70i(r);
            Save_EnsureFiles();
            return 1;
        }
    }
    s32 mode = _Z13func_02056e70i(r);
    g_saveState.mode = mode;
    switch (mode) {
    case 3:
    case 4:
        return 0;
    }
    int missing = 0;
    if (r != 11)
        missing = 1;
    if (r == 11)
        r = Save_InitDefaultImage();
    g_saveState.mode = _Z13func_02056e70i(r);
    if (missing) {
        g_saveState.mode = 1;
        return 0;
    }
    return 1;
}

// rom: 0x020562ec func_020562ec
extern "C" s32 func_020562ec(int region, void* buf)
{
    SaveRegion* d;
    SaveHdr hdr;
    int bad1 = 0;
    int bad2 = 0;
    g_saveState.mode = 0;
    d = Save_GetRegionDesc(region);
    if (Save_ReadFile(1) == 0) {
        switch (func_020565e8(d->hdrBlock, &hdr)) {
        case 0:
            func_020566dc(buf, d->dataBlock, d->size);
            if (func_02056478(&hdr, buf, d->size)) {
                g_saveState.mode = 0;
                return 0;
            }
            bad1 = 1;
            break;
        case 8:
            g_saveState.mode = 8;
            return 8;
        case 6:
            bad1 = 1;
            break;
        }
    }
    s32 r = Save_ReadFile(2);
    if (r == 0) {
        switch (func_020565e8(d->hdrBlock, &hdr)) {
        case 0:
            func_020566dc(buf, d->dataBlock, d->size);
            if (func_02056478(&hdr, buf, d->size)) {
                Save_EnsureFiles();
                g_saveState.mode = 0;
                return 0;
            }
            bad2 = 1;
            break;
        case 8:
            Save_EnsureFiles();
            g_saveState.mode = 8;
            return 8;
        case 6:
            bad2 = 1;
            break;
        }
    }
    func_02015ae4(0, buf, d->size);
    if (g_saveState.mode != 6)
        g_saveState.mode = _Z13func_02056e70i(r);
    if (bad2 || bad1)
        g_saveState.mode = 6;
    return g_saveState.mode;
}

// rom: 0x02056478 func_02056478
extern "C" u32 func_02056478(SaveHdr* h, void* data, u32 n)
{
    u16 s = Save_Sum16(&h->magic, 4) + Save_Sum16(data, n);
    if (h->sum != s || h->nsum != (u16)(0x10000 - s) || h->magic != 0x54463453)
        return 0;
    return 1;
}

// rom: 0x020564e4 func_020564e4
extern "C" u32 func_020564e4(SaveHdr* h)
{
    switch (h->magic) {
    case 0x54463453:
        return h->sum + h->nsum != 0x10000 ? 0 : 2;
    case 0x466c6544:
    case 0x54494e49:
        if ((h->sum & h->nsum) == 0xffff)
            return 1;
        return 0;
    }
    return 0;
}

// rom: 0x02056564 Save_GetRegionDesc
extern "C" SaveRegion* Save_GetRegionDesc(int region)
{
    return &((SaveRegion*)data_020d8550)[region & 7];
}

// rom: 0x0205657c Save_VerifyBlocks
// Returns 1 on the first block whose verify step reports non-zero, else 0.
extern "C" u32 Save_VerifyBlocks(u32 first, void* rec, s32 nbytes)
{
    nbytes = nbytes / 8;
    first = (first << 13) >> 16;
    while (nbytes-- > 0) {
        if (func_02056d44(first, rec) != 0)
            return 1;
        first = (first + 1) << 16 >> 16;
        rec = (u8*)rec + 8;
    }
    return 0;
}

// rom: 0x020565e8 func_020565e8
extern "C" u32 func_020565e8(u32 first, SaveHdr* h)
{
    func_020566dc(h, first, 8);
    u32 r = func_020564e4(h);
    switch (r) {
    case 0:
        return 6;
    case 1:
        return 8;
    case 2:
        r = 0;
    }
    return r;
}

// rom: 0x0205663c Save_ReadFile
extern "C" u32 Save_ReadFile(u32 slot)
{
    const char* path;
    s32 mode = func_020197d8();
    u32 r = 0;
    void* lock = func_020c8104();
    if (mode == 3) {
        if (slot == 1)
            path = s_path_all_dat;
        else if (slot == 2)
            path = s_path_backup_dat;
        if (g_saveState.loaded != 0) {
            if (data_021152d0[0] == slot)
                return 0;
        }
        data_021152d0[0] = slot;
        func_020c8314(lock);
        r = func_02056c7c(GetGlobalContext()->saveBuf, path);
        func_020c8340(lock);
    }
    return r;
}

// rom: 0x020566dc func_020566dc
extern "C" void func_020566dc(void* rec, u32 first, s32 nbytes)
{
    nbytes = nbytes / 8;
    first = (first << 13) >> 16;
    while (nbytes-- > 0) {
        func_02056d00(first, rec);
        first = (first + 1) << 16 >> 16;
        rec = (u8*)rec + 8;
    }
}

// rom: 0x02056738 Save_EnsureFiles
extern "C" s32 Save_EnsureFiles(void)
{
    void* lock = func_020c8104();
    if (func_020197d8() == 3) {
        func_020c8314(lock);
        s32 result = func_02056e1c(0x800, (void*)data_02115310);
        if (result != 0) {
            func_020c8340(lock);
            return result;
        }
        func_02056b40(s_path_savedata_dir);
        switch (func_02056b74(data_02115340, GetGlobalContext()->saveBuf, 0x800)) {
        case 0:
            break;
        case 10:
            func_020c8340(lock);
            return 10;
        case 14:
            func_020c8340(lock);
            return 14;
        }
        result = func_02056e1c(0x800, (void*)data_0211535c);
        if (result != 0) {
            func_020c8340(lock);
            return result;
        }
        switch (func_02056b74(data_02115378, GetGlobalContext()->saveBuf, 0x800)) {
        case 0:
            break;
        case 10:
            func_020c8340(lock);
            return 10;
        case 14:
            func_020c8340(lock);
            return 14;
        }
        func_020c8340(lock);
    }
    return 0;
}

// write `data` to its region with a fresh 'S4FT' header built in `hdr`
static inline void Save_WriteRegion(SaveHdr* hdr, int region, void* data)
{
    SaveRegion* d = Save_GetRegionDesc(region);
    hdr->magic = 0x54463453;
    u16 sum = Save_Sum16(&hdr->magic, 4) + Save_Sum16(data, d->size);
    hdr->sum = sum;
    hdr->nsum = 0x10000 - sum;
    Save_WriteBlocks(data, d->dataBlock, d->size);
    Save_WriteBlocks(hdr, d->hdrBlock, 8);
}

// rom: 0x0205687c func_0205687c
extern "C" void func_0205687c(int region, void* data)
{
    SaveHdr hdr;
    Save_WriteRegion(&hdr, 7, g_02171df8);
    if (region != 7)
        Save_WriteRegion(&hdr, region, data);
    g_saveState.mode = _Z13func_02056e70i(Save_EnsureFiles());
}

// rom: 0x02056998 func_02056998
extern "C" void func_02056998(int n)
{
    void* init = (void*)data_020d8524;
    if (n & 0xc0)
        return;
    Save_WriteBlocks(init, Save_GetRegionDesc((u8)(n | 4))->hdrBlock, 8);
}

// rom: 0x020569cc Save_WriteBlocks
extern "C" void Save_WriteBlocks(void* rec, u32 first, s32 nbytes)
{
    nbytes = nbytes / 8;
    first = (first << 13) >> 16;
    while (nbytes-- > 0) {
        func_02056ddc(first, rec);
        first = (first + 1) << 16 >> 16;
        rec = (u8*)rec + 8;
    }
}

// rom: 0x02056a28 Save_InitDefaultImage
extern "C" s32 Save_InitDefaultImage(void)
{
    SaveHdr hdr;
    void* init = (void*)data_020d8524;
    Save_WriteBlocks(init, Save_GetRegionDesc(6)->hdrBlock, 8);
    Save_WriteBlocks(init, Save_GetRegionDesc(5)->hdrBlock, 8);
    Save_WriteBlocks(init, Save_GetRegionDesc(4)->hdrBlock, 8);
    SaveRegion* d = Save_GetRegionDesc(3);
    Save_WriteBlocks((void*)s_saveSignature32, d->dataBlock, d->size);
    func_02015af8(s_saveHeaderTemplate_S4FT, g_02171df8, 16);
    Save_WriteRegion(&hdr, 7, g_02171df8);
    return Save_EnsureFiles();
}

// rom: 0x02056b40 func_02056b40
extern "C" int func_02056b40(const char* path)
{
    if (func_020106d8(path, 3))
        return 1;
    return func_0200f860(path) == 8;
}

// rom: 0x02056b74 func_02056b74
extern "C" s32 func_02056b74(const char* path, void* buf, u32 size)
{
    FSFile file;
    FSi_InitCommandFile(&file);
    func_02010300(path, 3);
    if (!func_02010b1c(&file, path, 2))
        return func_0200f860(path);
    func_02010aac(&file, 0);
    func_02010d54(&file, buf, size);
    if (FS_IsBusy(&file)) {
        do {
            if (g_02171e24 == 1) {
                g_02171e24 = 3;
                FS_WaitAsync(&file);
                break;
            }
        } while (FS_IsBusy(&file));
    }
    if (g_02171e24 == 3)
        g_02171e24 = 4;
    FS_CloseFile(&file);
    g_saveState.loaded = 0;
    return 0;
}

// rom: 0x02056c7c func_02056c7c
extern "C" s32 func_02056c7c(void* buf, const char* path)
{
    FSFile file;
    FSi_InitCommandFile(&file);
    if (!func_02010b1c(&file, path, 1))
        return func_0200f860(path);
    u32 len = FS_GetFileLength(&file);
    g_saveState.length = len;
    FS_ReadFile(&file, buf, len);
    FS_CloseFile(&file);
    g_saveState.loaded = 1;
    return 0;
}

// rom: 0x02056d00 func_02056d00
extern "C" int func_02056d00(u32 idx, void* rec)
{
    u16 offset = idx << 2;
    for (u32 i = 0; i < 4; i++)
        ((u16*)rec)[i] = ((GlobalContextSave*)(GetGlobalContext()->words + offset + i))->saveBuf[0];
    return 0;
}

// rom: 0x02056d44 func_02056d44
extern "C" u32 func_02056d44(u32 index, void* rec)
{
    u16* words = (u16*)rec;
    GlobalContextSave* ctx = GetGlobalContext();
    int offset = index * 4;
    if (words[0] == ctx->saveBuf[offset]) {
        ctx = GetGlobalContext();
        if (words[1] == ctx->saveBuf[offset + 1]) {
            ctx = GetGlobalContext();
            if (words[2] == ctx->saveBuf[offset + 2]) {
                ctx = GetGlobalContext();
                if (words[3] == ctx->saveBuf[offset + 3])
                    return 0;
            }
        }
    }
    return 1;
}

// rom: 0x02056ddc func_02056ddc
extern "C" void func_02056ddc(u32 idx, void* rec)
{
    u16 offset = idx << 2;
    for (u32 i = 0; i < 4; i++)
        ((GlobalContextSave*)(GetGlobalContext()->words + offset + i))->saveBuf[0] = ((u16*)rec)[i];
}

// rom: 0x02056e1c func_02056e1c
extern "C" u32 func_02056e1c(u32 size, void* file)
{
    u8 work[0x30];
    if (!func_02010910(file, work))
        return 10;
    return func_02010a28(work, file, size) ? 0 : 7;
}
