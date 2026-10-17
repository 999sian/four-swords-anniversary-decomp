
extern "C" void func_02019dd4(...);

extern "C" void func_02019704(...);
extern "C" void func_02017a5c(...);
extern "C" void func_0200feb4(...);

extern "C" void func_0200f068(...);
extern "C" void func_0200ef6c(...);
extern "C" void func_0200f618(...);
extern "C" void func_0201daa8(...);

extern "C" void func_0200f3e8(...);
extern "C" void func_0200f594(...);
extern "C" void FSi_InitCommandFile(...);
extern "C" void func_02019718(...);
// Region R13, group T - the FSi command queue and the archive/path layer.
//
// Addresses (all ARM, in the NitroSDK FS range that starts just after the FATFS
// wrappers): FSi_NextCommand 0x200f3e8 (428), FSi_ExecuteAsyncCommand 0x200f594
// (132), FSi_ExecuteSyncCommand 0x200f618 (132), FSi_SendCommand 0x200f69c (312),
// FS_FindArchive 0x200f7d4 (140), FS_ChangeDir 0x200f8c8 (212),
// FSi_AppendPathComponent 0x200f99c (96).
//
// Every function here walks one of two shared records, and both are derived from the
// instructions rather than from the SDK typedefs:
//
//   FSiCommand - the queue element.  `ldr` at +0x08 and +0x0c so both are words;
//   +0x0c is a packed word (bit tests for 0x01/0x02/0x04/0x08/0x10/0x20/0x40, and
//   `lsr #8` + `and #0xff` for byte 1), +0x14 is a state word holding 0/2/3/6, and
//   +0x00 is the list link (`ldr r1,[r1]` walks it).  +0x18 is only ever taken as
//   an *address* (`add r0, base, #0x18`) and handed to OS_SleepThread /
//   OS_WakeupThread, so it is an embedded sub-record, not a pointer.
//
//   FSiQueue - the queue header, reachable as a command's `buf`.  Head at +0x08,
//   state at +0x14, and +0x0c is likewise passed by address to OS_WakeupThread.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define EXTERN_C_DECL extern "C"

// Passed by address to OS_SleepThread / OS_WakeupThread; only its offset is known.
struct FSiWake {
    u32 opaque[4];
};

struct FSiCommand {
    FSiCommand* next;   // +0x00
    void*       f04;
    void*       buf;    // +0x08
    u32         id;     // +0x0c
    void*       f10;
    u32         f14;    // +0x14  state word: 0, 2, 3, 6
    void*       f18;
    void*       rwq;    // +0x1c
    u32         isEnd;  // +0x20
};

struct FSiQueue {
    FSiCommand* next;   // +0x00
    void*       f04;
    FSiCommand* head;   // +0x08
    FSiWake     id;     // +0x0c
    u32         f10;
    u32         flags;  // +0x14
    FSiWake     f18;    // +0x18
};

struct FSARCHIVE {
    const char* name;   // +0x00  (or the name inline, see FSi_GetArchiveName)
    FSARCHIVE*  next;   // +0x04
    u32         f08;
    void*       f0c;
    void*       f10;
    u32         flags;  // +0x14
};
FSARCHIVE* FSi_ResolvePath(s8*, u16*, s8*);               // 0x200f9fc (body not in this TU)

EXTERN_C_DECL {
u32   OS_DisableInterrupts(void);
void  OS_RestoreInterrupts(u32);
void  OS_SleepThread(void*);
void  OS_WakeupThread(void*);
void  OS_Panic(const char*);
s32   FSi_InvokeArchiveInterface(void*, u32, ...);       // 0x200f068
void  FSi_ReleaseCommand(FSiCommand*, s32);              // 0x200ef6c
s32   FSi_MakeArchiveName(u8*);                          // 0x20102d4
s32   STD_StrNCmp(const char*, const char*, s32);         // 0x201daa8
const char* FSi_GetArchiveName(FSARCHIVE*);              // 0x200feb4
}

s32   FSi_AppendPathComponent(s8*, s32, const s8*, s32, s32*);
FSiCommand* FSi_NextCommand(FSiQueue*, s32);

extern FSARCHIVE* s_fsArchiveList;                       // 0x02128924







