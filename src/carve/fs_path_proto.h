#pragma once

struct FSPathEntry {
    u8 pad00[0x14];
    char name[0x108];
    u32 flags;
    u8 tail120[0x50];
};

// The legacy declaration predates the path argument and success result.
#define func_02010728(...) func_02010728_legacy(void); extern "C" s32 func_02010728(const char* path)
