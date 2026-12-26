#pragma once

struct FSPathEntry {
    unsigned char pad00[0x14];
    char name[0x108];
    unsigned int flags;
    unsigned char tail120[0x50];
};

// NitroSDK's names for what FS_DeleteDirectoryAuto (func_02010728) uses
enum { FS_PATH_MAX = 0x118 };               // the longest path, with its archive's name
enum { FS_PERMIT_R = 1 };
enum { FS_ATTRIBUTE_IS_DIRECTORY = 0x100 }; // FSPathEntry::flags
enum { FS_RESULT_ALREADY_DONE = 8 };
#define FS_GetArchiveResultCode     ((s32 (*)(char*))func_0200f860)     // (path): of the last command
#define FS_DeleteFile               (func_02010374)     // in brackets: func_02010374( is a macro
#define FS_OpenDirectory(dir, path, mode)   func_02010dcc((R1Obj*)(dir), (u32)(path), mode)
#define FS_ReadDirectory(dir, entry)        func_02010e78((R1Obj*)(dir), (R1Obj*)(entry))
#define FS_CloseDirectory(dir)              func_02010e50((int)(dir))
#define FS_CURRENT_DIR              ((const void*)data_020dfb48)        // "."
#define FS_PARENT_DIR               ((const void*)data_020dfb4c)        // ".."
#define STD_CopyString              _Z10R1g_StrCpyPaS_
#define STD_CompareString           _Z12R1e_CmpWordsPKvS0_
#define STD_GetStringLength         _Z13func_0201d96cv

// The legacy declaration predates the path argument and success result. The definition is spelled
// `void func_02010728(void)` for that reason: this makes both `s32 func_02010728(const char* path)`.
#define func_02010728(...) func_02010728_legacy(void); extern "C" s32 func_02010728(const char* path)
