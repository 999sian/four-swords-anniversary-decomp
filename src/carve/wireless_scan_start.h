#ifndef WIRELESS_SCAN_START_H
#define WIRELESS_SCAN_START_H
// What wifi_StartScanEx (c6_02090ecc.cpp) uses to look for parents.
#include "wireless_defs.h"

// The scan's fields in WirelessState, see wireless_session.h
struct WirelessScanWork {
    unsigned char  pad0000[0xcc0];
    // WM_StartScanEx argument (WmScanExParam in wm_types.h), +0xcc0
    struct Param {
        void*          scanBuf;
        unsigned short scanBufSize;
        unsigned short channelList;
        unsigned short maxChannelTime;
        unsigned char  bssid[6];
        unsigned short scanType;
        unsigned short ssidLength;
        unsigned char  ssid[32];
        unsigned short ssidMatchLength;
        unsigned char  reserved36[14];
    } param;
    unsigned char  pad0d04[0xfa0];
    void*          scanBuffer;              // +0x1ca4
};

enum {
    WM_SCANTYPE_ACTIVE = 1,
    WM_SCAN_BUFFER_SIZE = 0x400,
    WM_BSSID_SIZE = 6
};

#define WM_GetDispersionScanPeriod    func_0201f730     // 30-39 ms, varies by console
#define wifi_OnScan                   func_020934dc
#define str_WM_StartScanEx            data_0211b10c

#endif
