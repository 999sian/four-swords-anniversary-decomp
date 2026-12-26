#ifndef WM_TYPES_H
#define WM_TYPES_H

// Types of the NitroSDK wireless manager (WM), laid out as the game's code uses them.

enum WmErrCode {
    WM_ERRCODE_SUCCESS = 0,
    WM_ERRCODE_FAILED = 1,
    WM_ERRCODE_OPERATING = 2,
    WM_ERRCODE_ILLEGAL_STATE = 3,
    WM_ERRCODE_WM_DISABLE = 4,
    WM_ERRCODE_NO_DATASET = 5,
    WM_ERRCODE_INVALID_PARAM = 6,
    WM_ERRCODE_FIFO_ERROR = 8,
    WM_ERRCODE_NO_ENTRY = 11,        // the parent takes no more children
    WM_ERRCODE_OVER_MAX_ENTRY = 12   // the parent is full
};

// WmGameInfo::attribute
enum {
    WM_ATTR_ENTRY = 1,       // the parent accepts children
    WM_ATTR_MULTIBOOT = 2    // the parent offers DS Download Play
};

// What a parent's beacon says about its game.
struct WmGameInfo {
    unsigned short magicNumber;
    unsigned char  ver, platform;
    unsigned int   ggid;                 // game group: only equal ones can play together
    unsigned short tgid;                 // tells apart the sessions of one parent
    unsigned char  userGameInfoLength;
    unsigned char  attribute;            // WM_ATTR_*
    unsigned short parentMaxSize, childMaxSize;
    unsigned char  userGameInfo[112];
};

// Description of a parent found by a scan.
struct WmBssDesc {
    unsigned short length, rssi;
    unsigned char  bssid[6];
    unsigned short ssidLength;
    unsigned char  ssid[32];
    unsigned short capaInfo;
    unsigned short rateBasic, rateSupport;
    unsigned short beaconPeriod, dtimPeriod, channel, cfpPeriod, cfpMaxDuration;
    unsigned short gameInfoLength;
    unsigned short otherElementCount;
    WmGameInfo     gameInfo;
};

// WM_StartScanEx argument.
struct WmScanExParam {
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
};

// What WM_StepDataSharing receives: the data of every console, packed by AID.
struct WmDataSet {
    unsigned short aidBitmap;
    unsigned short receiveBitmap;
    unsigned char  data[0x1fc];
};

#endif
