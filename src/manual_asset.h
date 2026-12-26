#pragma once
#include "nns_text.h"

#ifdef __cplusplus
namespace ntmv { namespace m2d { class ManualViewer; } }
#else
typedef struct SDKAllocator SDKAllocator;
typedef struct SDKAllocatorFuncs SDKAllocatorFuncs;
typedef struct ManualAssetState ManualAssetState;
#endif

struct SDKAllocator;
struct SDKAllocatorFuncs {
    void* (*alloc)(SDKAllocator*, unsigned int);
    void (*free)(SDKAllocator*, void*);
};
struct SDKAllocator {
    const SDKAllocatorFuncs* funcs;
    void* heap;
    unsigned int data, reserved;
};

// The source state starts at the viewer slot; the font objects are at +0x24.
struct ManualAssetState {
#ifdef __cplusplus
    ntmv::m2d::ManualViewer* viewer;
#else
    struct ManualViewer* viewer;
#endif
    SDKAllocator allocator;
    void* common;
    void* pages[3];
    NNSG2dFont fonts[3];
    unsigned char ready;
    unsigned char reserved[3];
};
#ifdef __cplusplus
extern "C" ManualAssetState g_manualAssetState;

extern "C" void _ZN4ntmv3m2d12m2d_AppStartEPvPKcS3_S3_it(
    ntmv::m2d::ManualViewer*, SDKAllocator*, const char*, const char*, NNSG2dFont* const*, unsigned short);
extern "C" void func_020befd0(ntmv::m2d::ManualViewer**, SDKAllocator*, const char*, const char*, NNSG2dFont* const*);
extern "C" void func_020beff4(ntmv::m2d::ManualViewer**, SDKAllocator*, const char*, const char*, NNSG2dFont* const*, unsigned short);
extern "C" void func_020bf05c(ntmv::m2d::ManualViewer**);
extern "C" void func_020bf06c(ntmv::m2d::ManualViewer**, SDKAllocator*);
extern "C" void func_020c4e90(NNSG2dFont*, const void*);
#else
extern ManualAssetState g_manualAssetState;
#endif
