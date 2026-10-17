// rom: 0x0208c6b4 _ZN12FileLoadTaskC2EPKc
// rom: 0x0208c6f4 _ZN12FileLoadTaskD1Ev
// rom: 0x0208c720 _ZN12FileLoadTaskD0Ev
// rom: 0x0208c75c _ZN12FileLoadTask7setPathEPKc
// rom: 0x0208c76c _ZN12FileLoadTask6getBufEv
// rom: 0x0208c774 _ZN12FileLoadTask7getSizeEv
// rom: 0x0208c77c _ZN12FileLoadTask6isDoneEv
// rom: 0x0208c784 _ZN12FileLoadTask8waitDoneEv
// rom: 0x0208c7ac _ZN12FileLoadTask4loadEv
// rom: 0x0208c82c _ZN8ListNodeD0Ev
// rom: 0x0208c868 _ZN8ListNodeD1Ev
// rom: 0x0208c894 _Z19FileTask_threadProcPv
// rom: 0x0208c968 _Z14FileTask_starti
#include "s1_FileTask.h"

extern "C" {
void FSi_InitCommandFile(FSFile*);                           // 0x020102d4 (inits the FSFile)
int   FS_OpenFile(FSFile* f, const char* path);           // 0x02010edc (FS_OpenFileEx mode 1)
u32   FS_GetFileLength(FSFile* f);                        // 0x02010be0
int   FS_ReadFileAsync(FSFile* f, void* dst, u32 len);    // 0x02010cdc (clamps len, sends the read without blocking)
int   FS_WaitAsync(FSFile* f);                            // 0x02010124 (TRUE when the command succeeded)
void  FS_CloseFile(FSFile* f);                            // 0x02010ba0
char* strcpy(char* d, const char* s);                     // 0x02008280
void  taskYield();                                        // 0x0208ca28 -> 0x02017b84
void  OS_LockMutex(TaskMutex* m);                         // 0x020181f0
void  OS_UnlockMutex(TaskMutex* m);                       // 0x02018240
void  OS_InitMutex(TaskMutex* m);                         // 0x020181cc
void  OS_InitEvent(TaskEvent* e);                         // 0x02019e70
void  OS_WaitEvent(TaskEvent* e, u32 pattern, u32 mode);  // 0x02019e84
void  OS_ClearEvent(TaskEvent* e, u32 pattern);           // 0x02019f78
void  OS_ExitThread();                                    // 0x02017950
void  FS_Init(int dmaNo);                                 // 0x02012a58
u32   FS_TryLoadTable(void* mem, u32 size);               // 0x02012a38
void  OS_EnableIrqMask(u32 mask);                         // 0x02016f48
u32   OS_GetThreadPriority(void* thread);                 // 0x02017ce0
void  OS_CreateThread(TaskThread* t, void (*f)(void*), void* arg, void* stackTop, u32 stackSize, u32 prio); // 0x02017860
void  OS_WakeupThreadDirect(TaskThread* t);               // 0x02017b14
void  OS_ThreadTail();                                    // 0x02017c34
extern struct { void* pad; void* current; } OSi_ThreadInfo;   // 0x02129938
extern u8 g_taskStackTop[];                               // 0x02176238
}
void* Main_Alloc(u32 size);                               // 0x0208e148
void* Main_AllocAlign(u32 size, int align);               // 0x0208e164

// Worker-thread statics at 0x02172138: quit; [global-dtor chain node]; head; ev; mutex; thread (+0x4000 stack at 0x02172238).
// The ROM addresses head.next as [&quit + 0x14] (same .bss anchor); this compiler can't lay the chain node out
// the same way, so the anchor-relative read is spelled out.
extern int g_ftQuit;           // 0x02172138
extern ListNode g_ftHead;      // 0x02172148
extern TaskEvent g_ftEvent;    // 0x02172154
extern TaskMutex g_ftMutex;    // 0x02172160
extern TaskThread g_ftThread;  // 0x02172178
static inline ListNode* headNext() { return *(ListNode**)((u8*)&g_ftQuit + 0x14); }

// mwcc emits C1+C2 constructors and D2 copies the ROM does not keep (its link dead-stripped them),
// and defers the inline destructors to the end of the unit; the ROM keeps the FileLoadTask
// destructors right after the constructor and the ListNode ones after load().  So the
// constructor and four destructors use typed C functions under their Itanium ABI
// names, preserving their native return-this behavior. The two vtables
// ({0, 0, D1, D0}, address point +8) remain named pointer arrays.
extern "C" FileLoadTask* _ZN12FileLoadTaskD1Ev(FileLoadTask*);
extern "C" FileLoadTask* _ZN12FileLoadTaskD0Ev(FileLoadTask*);
extern "C" ListNode* _ZN8ListNodeD1Ev(ListNode*);
extern "C" ListNode* _ZN8ListNodeD0Ev(ListNode*);
extern "C" void _ZN12FileLoadTask7setPathEPKc(FileLoadTask*, const char*);
extern "C" void _ZdaPv(void*);                              // operator delete 0x0200c748
extern "C" void* _ZTV12FileLoadTask[4] = {0, 0, (void*)_ZN12FileLoadTaskD1Ev, (void*)_ZN12FileLoadTaskD0Ev};
extern "C" void* _ZTV8ListNode[4] = {0, 0, (void*)_ZN8ListNodeD1Ev, (void*)_ZN8ListNodeD0Ev};

// FileLoadTask::FileLoadTask(const char* p): ListNode links itself, done = 0, the FSFile is
// initialised, then setPath(p).
// rom: 0x0208c6b4 _ZN12FileLoadTaskC2EPKc
extern "C" FileLoadTask* _ZN12FileLoadTaskC2EPKc(FileLoadTask* self, const char* path)
{
    *(void**)self = _ZTV12FileLoadTask + 2;
    self->next = self->prev = self;
    self->done = 0;
    FSi_InitCommandFile(&self->file);
    self->setPath(path);
    return self;
}

// FileLoadTask::~FileLoadTask() (empty) with ~ListNode() inlined: back to the ListNode vtable, unlink.
// rom: 0x0208c6f4 _ZN12FileLoadTaskD1Ev
extern "C" FileLoadTask* _ZN12FileLoadTaskD1Ev(FileLoadTask* self)
{
    *(void**)self = _ZTV8ListNode + 2;
    self->unlink();
    return self;
}

// rom: 0x0208c720 _ZN12FileLoadTaskD0Ev
extern "C" FileLoadTask* _ZN12FileLoadTaskD0Ev(FileLoadTask* self)
{
    *(void**)self = _ZTV8ListNode + 2;
    self->unlink();
    _ZdaPv(self);
    return self;
}

#pragma dont_inline on
void FileLoadTask::setPath(const char* p) { strcpy(path, p); }
#pragma dont_inline off
u8* FileLoadTask::getBuf() { return buf; }
u32 FileLoadTask::getSize() { return size; }
u8 FileLoadTask::isDone() { return done; }

void FileLoadTask::waitDone() {
    while (!done) taskYield();
}

bool FileLoadTask::load() {
    bool ok = false;
    if (FS_OpenFile(&file, path)) {
        size = FS_GetFileLength(&file);
        buf = (u8*)Main_AllocAlign(size, 32);
        if (buf) {
            if (size == FS_ReadFileAsync(&file, buf, size)) {
                if (FS_WaitAsync(&file)) ok = true;
            }
        }
        FS_CloseFile(&file);
    }
    done = 1;
    return ok;
}

// ListNode::~ListNode() { unlink(); }, deleting and complete forms.
// rom: 0x0208c82c _ZN8ListNodeD0Ev
extern "C" ListNode* _ZN8ListNodeD0Ev(ListNode* self)
{
    *(void**)self = _ZTV8ListNode + 2;
    self->unlink();
    _ZdaPv(self);
    return self;
}

// rom: 0x0208c868 _ZN8ListNodeD1Ev
extern "C" ListNode* _ZN8ListNodeD1Ev(ListNode* self)
{
    *(void**)self = _ZTV8ListNode + 2;
    self->unlink();
    return self;
}

void FileTask_threadProc(void* arg) {
    while (!g_ftQuit) {
        for (;;) {
            OS_LockMutex(&g_ftMutex);
            bool empty = (&g_ftHead == headNext());
            OS_UnlockMutex(&g_ftMutex);
            if (!empty) break;
            OS_WaitEvent(&g_ftEvent, 1, 0);
            OS_ClearEvent(&g_ftEvent, 1);
        }
        OS_LockMutex(&g_ftMutex);
        ListNode* n = headNext();
        n->unlink();
        OS_UnlockMutex(&g_ftMutex);
        ((FileLoadTask*)n)->load();
        taskYield();
    }
    OS_ExitThread();
}

void FileTask_start(int dmaNo) {
    g_ftQuit = 0;
    FS_Init(dmaNo);
    u32 need = FS_TryLoadTable(0, 0);
    FS_TryLoadTable(Main_Alloc(need), need);
    OS_EnableIrqMask(((dmaNo & 16) ? 0x10000000 : 0x100) << (dmaNo & 3));
    OS_InitMutex(&g_ftMutex);
    OS_InitEvent(&g_ftEvent);
    OS_CreateThread(&g_ftThread, FileTask_threadProc, 0, g_taskStackTop, 0x4000,
                    OS_GetThreadPriority(OSi_ThreadInfo.current));
    OS_WakeupThreadDirect(&g_ftThread);
    OS_ThreadTail();
}
