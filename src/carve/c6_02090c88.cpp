#include "wireless_defs.h"

extern "C" void data_0211b0d4(...);

extern "C" void wifi_ErrorReset(...);

extern "C" void func_02092940(...);

extern "C" void wifi_PowerOn(...);

extern "C" void func_020929dc(...);

extern "C" void wifi_PowerOffDisable(...);

extern "C" void func_02092aac(...);

extern "C" void wifi_EndScanStartScan(...);

extern "C" void func_02092be0(...);

extern "C" void wifi_ParentStart(...);

extern "C" void wifi_StepDataSharing(...);

extern "C" void wifi_EndParent(...);

extern "C" void wifi_StartMP(...);

extern "C" void wifi_StepDataSharing_2(...);

extern "C" void wifi_Disconnect(...);

extern "C" void func_02093294(...);

extern "C" void func_020932f4(...);

extern "C" void func_020932f8(...);

extern "C" void _ZN10WmBssEntry4tickEv(...);
#define EXTERN_C_DECL extern "C"

// Wireless manager (vtable Cls_0211b0cc).  The step state machine's fields sit at +0x1c9c and up
// (same layout as WirelessState in c6_02090ecc.cpp); the 16 BSS entries (0xd0 bytes each) start
// at +0xd04.
struct WirelessSm {
    unsigned char pad0000[0x1c9c];
    int active;                       // +0x1c9c  0 = manager idle
    unsigned char pad1ca0[0x24];
    int state;                        // +0x1cc4  step index 0..15 (15 = error)
    unsigned char pad1cc8[0x10];
    int phase;                        // +0x1cd8  -999 = reset request, -1000 = abort request
    unsigned char phaseFlag;          // +0x1cdc
    unsigned char dataPending;        // +0x1cdd
};

// The 8-byte scoped IME guard { vptr, saved } (vtable data_0211b0d4).  The ROM inlines its ctor
// and dtor at both exits, including the dead volatile IME read before the restore.  Plain inline
// helpers, as in c6_02090ecc.cpp: a C++ dtor would make mwcc emit the out-of-line copy that
// s13_wifi.cpp owns (Cls_0211b0cc_dt1).
struct ImeGuard {
    const void* vptr;
    unsigned int saved;
};
union ImeGuardSlot { ImeGuard g; unsigned int raw[2]; };
static inline void ImeGuard_enter(ImeGuard* g)
{
    g->vptr = (const void*)data_0211b0d4;
    unsigned int saved = *(volatile unsigned short*)0x04000208;
    *(volatile unsigned short*)0x04000208 = 0;
    g->saved = saved;
}
// IME write that hands back the previous value; the guard's restore discards it.
static inline unsigned short ImeSet(unsigned short v)
{
    unsigned short old = *(volatile unsigned short*)0x04000208;
    *(volatile unsigned short*)0x04000208 = v;
    return old;
}
static inline void ImeGuard_leave(ImeGuard* g)
{
    g->vptr = (const void*)data_0211b0d4;
    ImeSet((unsigned short)g->saved);
}

// wifi_Update: runs the wireless session for a frame, with interrupts off: handles an error a callback left in
// phase, runs the current state's step, and ages the parents found by scanning. Does nothing until the session is
// set up.
extern "C" void Cls_0211b0cc__vptr_user1(WirelessSm* self)
{
    ImeGuardSlot guard;
    ImeGuard_enter(&guard.g);
    if (self->active == 0) {
        ImeGuard_leave(&guard.g);
        return;
    }
    if (self->phase == PHASE_ERROR)
        wifi_ErrorReset(self);
    if (self->phase == PHASE_FATAL_ERROR) {
        self->state = WIRELESS_FATAL_ERROR;
        self->phase = 0;
    }
    self->dataPending = 0;
    switch (self->state) {
    case WIRELESS_OFF: wifi_StepOff(self); break;
    case WIRELESS_OPENING: wifi_PowerOn(self); break;
    case WIRELESS_IDLE: wifi_StepIdle(self); break;
    case WIRELESS_CLOSING: wifi_PowerOffDisable(self); break;
    case WIRELESS_SCAN_STARTING: wifi_StepScanStarting(self); break;
    case WIRELESS_SCANNING: wifi_EndScanStartScan(self); break;
    case WIRELESS_SCAN_ENDING: wifi_StepScanEnding(self); break;
    case WIRELESS_HOST_STARTING: wifi_ParentStart(self); break;
    case WIRELESS_HOSTING: wifi_StepDataSharing(self); break;
    case WIRELESS_HOST_ENDING: wifi_EndParent(self); break;
    case WIRELESS_JOINING: wifi_StartMP(self); break;
    case WIRELESS_JOINED: wifi_StepDataSharing_2(self); break;
    case WIRELESS_LEAVING: wifi_Disconnect(self); break;
    case WIRELESS_RESETTING: wifi_StepResetting(self); break;
    case WIRELESS_ERROR: wifi_StepError(self); break;
    case WIRELESS_FATAL_ERROR: wifi_StepFatalError(self); break;
    }
    if (self->state >= WIRELESS_IDLE) {
        // The WmBssEntry array at +0xd04, 0xd0 bytes each
        for (int i = 0; i < WIRELESS_SCAN_ENTRIES; i++)
            WmBssEntry_Tick((unsigned char*)self + 0xd04 + i * 0xd0);
    }
    ImeGuard_leave(&guard.g);
}
