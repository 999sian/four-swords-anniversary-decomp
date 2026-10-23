// WM_StepDataSharing takes (DS*, sendData, receiveData) and returns an error code, but
// g_0201e4c4.cpp still carries old `void WM_StepDataSharing(void);` prototypes. This
// macro rewrites those into a dummy declaration plus the real prototype.
#ifndef G_0201E4C4_WMSTEP_H
#define G_0201E4C4_WMSTEP_H
struct DS;
#define WM_StepDataSharing(args) WM_StepDataSharing_legacy(void); extern "C" int WM_StepDataSharing(DS* ds, const void* sendData, void* receiveData)
#endif
