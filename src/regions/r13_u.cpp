
extern "C" void func_02017a5c(...);

extern "C" void func_0200ffcc(...);

extern "C" void func_0200ef6c(...);

extern "C" void func_0201005c(...);

extern "C" void FSi_InitCommandFile(...);

extern "C" void func_0200f068(...);

extern "C" void func_02019704(...);

extern "C" void func_0200f7d4(...);

extern "C" void STD_CopyLString(...);

extern "C" void func_02019dd4(...);

extern "C" void func_02019718(...);
// Region R13 group U - the FS archive mount/unmount/name-registration layer,
// 0x0200fd08..0x02010058, the last piece of the ARM9 entry/SDK-init band.
//
// docs/SDK_FUNCTIONS.md already names all five functions here (FS_RegisterArchiveName,
// FS_ReleaseArchiveName, FS_MountArchive, FS_UnloadArchive, FS_SuspendArchive); a name in
// that table verifies the name, not the bytes.  Every status below was measured with
// /tmp/r13v/d.py (compiles this file with the pinned dsi/1.2p1 flags and diffs the compiled
// function against the ROM bytes word by word).
//
// Archive-table layout, read off the instruction stream rather than assumed:
//   +0x00 name     `ldr`/`ldrsb` on [arc+0] and [arc+3] - a `char*` that either points into
//                  the 16x16 name table at 0x02128934, or (for names of 3 bytes or fewer) is
//                  the archive's own first word, which is why [arc+3] tests the name kind.
//   +0x04 next     singly-linked list, walked with a pointer-to-pointer.
//   +0x08 infos    info chain, freed on unload.
//   +0x0c dirpos   polled while the suspend bit is set.
//   +0x14 state    bits measured: 0x01 registered, 0x02 mounted, 0x08 suspended,
//                  0x10 busy, 0x40 suspending, 0x80 unmounting (0xa2 cleared on unload).
//   +0x20 userdata +0x24 dev_procs, both written by FS_MountArchive.
// The two list globals (0x02128924 head, 0x02128928 current) are adjacent, so they are
// modelled as one object: that is what lets the compiler form `[base,#4]` as the ROM does.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef signed long long s64;

#define EXTERN_C_DECL extern "C"

struct FSArchive;
struct FSiCmdFile;

// ------------------------------------------------------------------ callees (not mine)
EXTERN_C_DECL u32  r13_2019704(void);            // 0x02019704  disable interrupts, return old
EXTERN_C_DECL void r13_2019718(u32);             // 0x02019718  restore interrupts
EXTERN_C_DECL void r13_2019dd4(void);            // 0x02019dd4  panic, does not return
EXTERN_C_DECL s32  r13_200f7d4(const char*, u32);// 0x0200f7d4  FS_FindArchive
EXTERN_C_DECL s32  r13_201d804(void*, const char*, s32);  // 0x0201d804  STD_CopyLString
EXTERN_C_DECL void r13_2017a5c(u32*);            // 0x02017a5c  hardware poll on arc->dirpos
EXTERN_C_DECL void r13_200ef6c(void*, s32);      // 0x0200ef6c  release one info-chain node
EXTERN_C_DECL void r13_20102d4(FSiCmdFile*);     // 0x020102d4  FSi_InitCommandFile
EXTERN_C_DECL void r13_200f068(FSiCmdFile*, u32); // 0x0200f068  FSi_InvokeArchiveInterface
EXTERN_C_DECL s32  FS_SuspendArchive(FSArchive*);
EXTERN_C_DECL void FS_ResumeArchive(FSArchive*);

typedef struct FSiCmdFile {
    u32   f_00;
    u32   f_04;
    void* target;   // +0x08  the only field FS_MountArchive sets
    u32   f_0c;
    void* arg;      // +0x10
    u32   f_14;
    u32   f_18;
    u32   f_1c;
    u32   pad[10];  // sizeof == 0x48, the frame both mount and unload reserve
} FSiCmdFile;

typedef struct FSArchive {
    union { char* name; char name_buf[4]; };
    struct FSArchive* next;
    void*      infos;
    u32        dirpos;
    u32        f_10;
    u32        state;
    u32        f_18;
    u32        result;
    void*      userdata;
    const void* dev_procs;
} FSArchive;

typedef struct FSArchiveGlobals {
    FSArchive* list;     // 0x02128924
    FSArchive* current;  // 0x02128928
} FSArchiveGlobals;

EXTERN_C_DECL FSArchiveGlobals g_fsArchiveGlobals;
EXTERN_C_DECL char g_fsNameTable[16][16];        // 0x02128934




