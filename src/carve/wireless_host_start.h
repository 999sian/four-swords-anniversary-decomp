#ifndef WIRELESS_HOST_START_H
#define WIRELESS_HOST_START_H
// What wifi_ParentStart (c6_02090ecc.cpp) uses to become a parent.
#include "wireless_defs.h"

// WirelessState::phase in WIRELESS_HOST_STARTING. In a WAIT phase a WM call is under way; its callback moves on to
// the next phase, or to PHASE_ERROR.
enum HostStartPhase {
    HOST_WAIT_MEASURE = 0,
    HOST_MEASURE_NEXT = 1,              // measure the next allowed channel; after the last one, set the parameters
    HOST_WAIT_PARAMETER = 2,
    HOST_START_PARENT = 3,
    HOST_WAIT_PARENT = 4,
    HOST_START_MP = 5,
    HOST_WAIT_MP = 6,                   // until data sharing runs
    HOST_READY = 7
};

// The MP buffers in WirelessState, see wireless_session.h
struct WirelessMpBuffers {
    unsigned char pad0000[0x1ca8];
    void*         receiveBuffer;        // +0x1ca8
    void*         sendBuffer;
    unsigned int  receiveBufferSize, sendBufferSize;
};
#define WIRELESS_PARENT_PARAM(self)   ((unsigned char*)(self) + 0x1a0)      // WmParentParam

enum { WM_MP_ONCE_PER_FRAME = 1 };

#define wifi_NextAllowedChannel       func_02092590     // channel = the next one in channelMask, 0 = no more
#define wifi_AllocateMpBuffers        func_0209244c     // returns false if it can't
#define wifi_OnSetParentParameter     func_02093644
#define wifi_OnParentEvent            func_02093690     // the parent started, or a child came or went
#define wifi_OnStartMP                wifi_StartDataSharing

// Names of the calls, for wifi_CheckWMResult. str_WM_MeasureChannel is another function's copy.
#define str_WM_MeasureChannel_2       data_0211b1e8
#define str_WM_SetParentParameter     data_0211b1fc
#define str_WM_StartParent            data_0211b214
#define str_WM_StartMP                data_0211b224

#endif
