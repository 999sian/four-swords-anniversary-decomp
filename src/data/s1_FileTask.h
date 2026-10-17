#pragma once
// Slice s1 (0x0208c6b4..0x0208ca28): asynchronous file-load tasks run by a worker thread.
typedef unsigned char u8;
typedef unsigned int u32;

// Cls_0211abc4 (vtable 0x0211abcc): intrusive circular list node; dtor unlinks.
struct ListNode {
    ListNode* next;   // +4
    ListNode* prev;   // +8
    ListNode() { next = prev = this; }
    virtual ~ListNode() { unlink(); }
    void unlink() {
        next->prev = prev;
        prev->next = next;
        next = prev = this;
    }
};

struct FSFile { u8 raw[0x48]; };   // NitroSDK FSFile

// Cls_0211abb4 (vtable 0x0211abbc): a queued "read this file into a heap buffer" request. Size 0xa0.
struct FileLoadTask : ListNode {
    FSFile file;      // +0x0c
    u8* buf;          // +0x54  heap buffer (32-byte aligned)
    u32 size;         // +0x58  file length
    char path[0x40];  // +0x5c
    u8 done;          // +0x9c
    FileLoadTask(const char* p);
    virtual ~FileLoadTask() {}
    void setPath(const char* p);     // 0x208c75c
    u8* getBuf();                    // 0x208c76c
    u32 getSize();                   // 0x208c774
    u8 isDone();                     // 0x208c77c
    void waitDone();                 // 0x208c784
    bool load();                     // 0x208c7ac  (runs on the worker thread)
};
struct TaskEvent { u32 raw[3]; };    // OSEvent (0x0c)
struct TaskMutex { u32 raw[6]; };    // OSMutex (0x18)
struct TaskThread { u32 raw[0x30]; };// OSThread (0xc0)

void FileTask_threadProc(void* arg);   // 0x208c894
void FileTask_start(int dmaNo);        // 0x208c968
