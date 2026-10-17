typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#pragma arm on

extern "C" int FileLoadTask_isDone(void *);
extern "C" void *FileLoadTask_getBuf(void *);
extern "C" void SoundData_setSlotData(int, int, void *);
extern "C" void SoundData_freeFile(void *);

extern void *g_loadTasks_02176278[];

// rom: 0x0208ccc8 func_0208ccc8
int func_0208ccc8(int id) {
    int n = id - 0x1ea;
    int base = 2 * n;
    void *t0 = g_loadTasks_02176278[base];
    if (t0 == 0) {
        if (g_loadTasks_02176278[base + 1] == 0)
            return 1;
    }
    if (t0 != 0 && !FileLoadTask_isDone(t0))
        return 0;
    void *t1 = g_loadTasks_02176278[base + 1];
    if (t1 != 0 && !FileLoadTask_isDone(t1))
        return 0;
    if (g_loadTasks_02176278[base] != 0)
        SoundData_setSlotData(n, 0, FileLoadTask_getBuf(g_loadTasks_02176278[base]));
    if (g_loadTasks_02176278[base + 1] != 0)
        SoundData_setSlotData(n, 1, FileLoadTask_getBuf(g_loadTasks_02176278[base + 1]));
    for (int i = 0; i < 2; i++) {
        SoundData_freeFile(g_loadTasks_02176278[base + i]);
        g_loadTasks_02176278[base + i] = 0;
    }
    return 1;
}
