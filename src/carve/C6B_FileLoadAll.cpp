// rom: 0x0208d9c4 DataManager_loadFileToHeap
#pragma dont_inline on
struct FSFile { char d[0x48]; };                      // SDK FSFile (0x48 bytes)
int File_Open(FSFile* f, const char* path);
unsigned File_GetLength(FSFile* f);
unsigned File_Read(FSFile* f, void* buf, unsigned len);
void File_Close(FSFile* f);
void* Main_AllocAlign(unsigned size, int align);
void Main_Free(void* p);

// Reads the whole file into a heap block (aligned); *outSize = file length. Returns 0 on failure.
extern "C" void* DataManager_loadFileToHeap(unsigned* outSize, const char* path, int align) {
    FSFile f;
    void* buf;
    if (File_Open(&f, path) == 1) {
        *outSize = File_GetLength(&f);
        buf = Main_AllocAlign(*outSize, align);
        if (*outSize != File_Read(&f, buf, *outSize)) {
            Main_Free(buf);
            buf = 0;
        }
        File_Close(&f);
    } else return 0;
    return buf;
}
