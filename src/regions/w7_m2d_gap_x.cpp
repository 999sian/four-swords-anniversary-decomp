// rom: 0x020b4e60 PageC1Ev
// rom: 0x020b4e8c Page::destroy
// rom: 0x020b4eb4 freePtr
// rom: 0x020b4ecc destroyPane
// rom: 0x020b7b00 m2d_GetFavoriteColor
// rom: 0x020b7b1c m2d_LoadBLZFile
#include "pane.h"

namespace ntmv { namespace m2d {

void destroyPane(Allocator* a, Pane* p);

void freePtr(Allocator* a, void* p) {
    if (p) m2d_heapFree(a->heap, p);
}

void destroyPane(Allocator* a, Pane* p) {
    if (p) {
        p->destroy(a);
        m2d_heapFree(a->heap, p);
    }
}

Page::Page() {
    root = 0;
    x = 0;
    height = 0;
    texCount = 0;
    texTable = 0;
    y = 0;
}

void Page::destroy(Allocator* a) {
    destroyPane(a, root);
    freePtr(a, texTable);
}

extern "C" {
struct FSFile { unsigned char raw[0x48]; };
struct OSOwnerInfo { unsigned char language, favoriteColor, month, day; unsigned char rest[0x50]; };
void OS_GetOwnerInfo(OSOwnerInfo* info);                  // 0x02019864
void FS_InitFile(FSFile* f);                              // 0x020102d4
int  FS_OpenFile(FSFile* f, const char* path);            // 0x02010edc
unsigned int FS_GetFileLength(FSFile* f);                 // 0x02010eec
int  FS_SeekFile(FSFile* f, int off, int origin);         // 0x02010c38
int  FS_ReadFile(FSFile* f, void* buf, int len);          // 0x02010c84
void FS_CloseFile(FSFile* f);                             // 0x02010ba0
int  MI_UncompressBLZ(void* data, unsigned int size, unsigned int maxSize);   // 0x02016af8
void* Heap_Alloc(Heap* h, unsigned int size);             // 0x020c2c34 (vtable slot 0)
void  Heap_Free(Heap* h, void* p);                        // 0x020c2c48 (vtable slot 1)
}

unsigned char m2d_GetFavoriteColor() {
    OSOwnerInfo info;
    OS_GetOwnerInfo(&info);
    return info.favoriteColor;
}

void* m2d_LoadBLZFile(const char* path, Heap* heap, unsigned int align, unsigned int* outSize) {
    FSFile file;
    unsigned int tail;
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, path))
        return 0;
    unsigned int len = FS_GetFileLength(&file);
    void* mem = 0;
    if (FS_SeekFile(&file, -4, 2) && FS_ReadFile(&file, &tail, 4) == 4) {
        unsigned int total = tail + len;
        if (FS_SeekFile(&file, 0, 0)) {
            unsigned int extra = 0;
            if (align != 4)
                extra = align;
            mem = Heap_Alloc(heap, total + extra);
            if (mem) {
                int r = -1;
                unsigned int m = align - 1;
                void* p = (void*)(((unsigned int)mem + m) & ~m);
                int n = FS_ReadFile(&file, p, len);
                if (n == len) {
                    r = MI_UncompressBLZ(p, len, total);
                    if (r >= 0 && outSize)
                        *outSize = total;
                }
                if (r < 0) {
                    Heap_Free(heap, mem);
                    mem = 0;
                }
            }
        }
    }
    FS_CloseFile(&file);
    return mem;
}

}}
