// rom: 0x0208dfc8 _Z9File_OpenP6FSFilePKc
// rom: 0x0208e038 _Z10File_CloseP6FSFile
// rom: 0x0208e044 _Z14File_GetLengthP6FSFile
// rom: 0x0208e050 _Z9File_ReadP6FSFilePvj
// rom: 0x0208e05c _Z16Heap_CreateArenaPPvi
// rom: 0x0208e0b0 _Z10Heap_AllocPPvj
// rom: 0x0208e0e0 _Z15Heap_AllocAlignPPvji
// rom: 0x0208e10c _Z9Heap_FreePPvS_
// rom: 0x0208e138 _Z12Heap_SetMainPPv
// rom: 0x0208e148 _Z10Main_Allocj
// rom: 0x0208e164 _Z15Main_AllocAlignji
// rom: 0x0208e188 _Z9Main_FreePv
// File loader + main-heap wrappers (FS_* / OS arena / NNS ExpHeap thin layer).
// g_mainHeap points at the storage cell holding the NNSFndHeapHandle (GameContext+0).
#pragma dont_inline on
struct FSFile { char d[0x48]; };                      // SDK FSFile (0x48 bytes)
extern "C" {
void FSi_InitCommandFile(FSFile*);                    // 0x020102d4 (FS_InitFile)
int  FS_OpenFile(FSFile*, const char*);               // 0x02010edc
void FS_CloseFile(FSFile*);                           // 0x02010ba0
unsigned FS_GetFileLength(FSFile*);                   // 0x02010be0
unsigned FS_ReadFile(FSFile*, void*, unsigned);       // 0x02010c84
void FS_Init(int);                                    // 0x02012a58
unsigned FS_TryLoadTable(void*, unsigned);            // 0x02012a38
void* OS_GetArenaHi(int);                             // 0x02018740
void* OS_GetArenaLo(int);                             // 0x02018754
void* OS_AllocFromArenaLo(int, unsigned, int);        // 0x02018908
void* NNS_FndCreateExpHeapEx(void*, unsigned, int);   // 0x020c2694
void* NNS_FndAllocFromExpHeapEx(void*, unsigned, int);// 0x020c26cc
unsigned NNS_FndFreeToExpHeap(void*, void*);          // 0x020c26fc
}
extern int g_fsTableLoaded;                           // 0x021770a0
void* Main_Alloc(unsigned size);
void* Main_AllocAlign(unsigned size, int align);
void Main_Free(void* p);

int File_Open(FSFile* f, const char* path) {
    if (!g_fsTableLoaded) {
        g_fsTableLoaded = 1;
        FS_Init(-1);
        unsigned n = FS_TryLoadTable(0, 0);
        void* p = Main_Alloc(n);
        FS_TryLoadTable(p, n);
    }
    FSi_InitCommandFile(f);
    return FS_OpenFile(f, path) != 0;
}

void File_Close(FSFile* f) { FS_CloseFile(f); }
unsigned File_GetLength(FSFile* f) { return FS_GetFileLength(f); }
unsigned File_Read(FSFile* f, void* buf, unsigned len) { return FS_ReadFile(f, buf, len); }

#define REG_IME (*(volatile unsigned short*)0x04000208)
void Heap_CreateArena(void** out, int) {
    unsigned lo = (unsigned)OS_GetArenaLo(0);
    unsigned hi = (unsigned)OS_GetArenaHi(0);
    unsigned size = (hi & ~15u) - ((lo + 15) & ~15u);
    void* mem = OS_AllocFromArenaLo(0, size, 16);
    *out = NNS_FndCreateExpHeapEx(mem, size, 2);
}

void* Heap_Alloc(void** h, unsigned size) {
    unsigned short old = REG_IME;
    REG_IME = 0;
    void* p = NNS_FndAllocFromExpHeapEx(*h, size, 4);
    unsigned short cur = REG_IME;
    REG_IME = old;
    return p;
}

void* Heap_AllocAlign(void** h, unsigned size, int align) {
    unsigned short old = REG_IME;
    REG_IME = 0;
    void* p = NNS_FndAllocFromExpHeapEx(*h, size, align);
    unsigned short cur = REG_IME;
    REG_IME = old;
    return p;
}

unsigned Heap_Free(void** h, void* p) {
    unsigned short old = REG_IME;
    REG_IME = 0;
    NNS_FndFreeToExpHeap(*h, p);
    unsigned short cur = REG_IME;
    REG_IME = old;
    return cur;
}

extern void** g_mainHeap;                             // 0x021770a4
void Heap_SetMain(void** h) { g_mainHeap = h; }
void* Main_Alloc(unsigned size) { return Heap_Alloc(g_mainHeap, size); }
void* Main_AllocAlign(unsigned size, int align) { return Heap_AllocAlign(g_mainHeap, size, align); }
void Main_Free(void* p) { Heap_Free(g_mainHeap, p); }
