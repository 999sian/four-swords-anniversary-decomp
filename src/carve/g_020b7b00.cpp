// Reuse the native implementations from regions/w7_m2d_gap_x.cpp with the
// modeled SDK symbols and original 84-byte owner-info ABI.
struct FSFile { unsigned char raw[0x48]; };
struct SDKAllocator;
extern "C" void FSi_InitCommandFile(FSFile*);
extern "C" int FS_OpenFile(FSFile*, const char*);
extern "C" unsigned int FS_GetLength(FSFile*);
extern "C" int FS_SeekFile(FSFile*, int, int);
extern "C" int FS_ReadFile(FSFile*, void*, int);
extern "C" void* NNS_FndAllocFromAllocator(SDKAllocator*, unsigned int);
extern "C" int MIi_UncompressBackwardChecked(void*, unsigned int, unsigned int);
extern "C" void NNS_FndFreeToAllocator(SDKAllocator*, void*);
struct OSOwnerInfo {
    unsigned char language, favoriteColor, birthMonth, birthDay;
    unsigned short nickname[11], nicknameLength;
    unsigned short comment[27], commentLength;
};
extern "C" void OS_GetOwnerInfo(OSOwnerInfo*);
extern "C" int FS_CloseFile(FSFile*);

extern "C" unsigned char m2d_GetFavoriteColor(void);
extern "C" void* m2d_LoadBLZFile(const char*, SDKAllocator*, unsigned int, unsigned int*);

// rom: 0x020b7b00 m2d_GetFavoriteColor
extern "C" unsigned char m2d_GetFavoriteColor(void)
{
    OSOwnerInfo info;
    OS_GetOwnerInfo(&info);
    return info.favoriteColor;
}

// rom: 0x020b7b1c m2d_LoadBLZFile
extern "C" void* m2d_LoadBLZFile(const char* path, SDKAllocator* heap, unsigned int align, unsigned int* outSize) {
    FSFile file;
    unsigned int tail;
    FSi_InitCommandFile(&file);
    if (!FS_OpenFile(&file, path))
        return 0;
    unsigned int len = FS_GetLength(&file);
    void* mem = 0;
    if (FS_SeekFile(&file, -4, 2) && FS_ReadFile(&file, &tail, 4) == 4) {
        unsigned int total = tail + len;
        if (FS_SeekFile(&file, 0, 0)) {
            unsigned int extra = 0;
            if (align != 4)
                extra = align;
            mem = NNS_FndAllocFromAllocator(heap, total + extra);
            if (mem) {
                int r = -1;
                unsigned int m = align - 1;
                void* p = (void*)(((unsigned int)mem + m) & ~m);
                int n = FS_ReadFile(&file, p, len);
                if (n == len) {
                    r = MIi_UncompressBackwardChecked(p, len, total);
                    if (r >= 0 && outSize)
                        *outSize = total;
                }
                if (r < 0) {
                    NNS_FndFreeToAllocator(heap, mem);
                    mem = 0;
                }
            }
        }
    }
    FS_CloseFile(&file);
    return mem;
}

