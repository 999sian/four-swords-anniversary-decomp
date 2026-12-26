#ifndef WM_CODES_H
#define WM_CODES_H

// NitroSDK's names (wm.h) for the wireless manager's command, error and state codes.

enum WMApiid {
    WM_APIID_INITIALIZE = 0,
    WM_APIID_END = 2,
    WM_APIID_ENABLE = 3,
    WM_APIID_DISABLE = 4,
    WM_APIID_START_PARENT = 8,
    WM_APIID_START_CONNECT = 12,
    WM_APIID_START_MP = 14,
    WM_APIID_SET_MP_DATA = 15,
    WM_APIID_ASYNC_KIND_MAX = 44,   // commands below this have a callback of their own
    WM_APIID_INDICATION = 0x80,
    WM_APIID_PORT_SEND = 0x81,
    WM_APIID_PORT_RECV = 0x82
};

enum WMErrCode {
    WM_ERRCODE_SUCCESS = 0,
    WM_ERRCODE_FAILED = 1,
    WM_ERRCODE_OPERATING = 2,       // accepted, the callback reports the result
    WM_ERRCODE_ILLEGAL_STATE = 3,
    WM_ERRCODE_WM_DISABLE = 4,      // the ARM7 runs no wireless driver
    WM_ERRCODE_NO_DATASET = 5,
    WM_ERRCODE_INVALID_PARAM = 6,
    WM_ERRCODE_NO_CHILD = 7,
    WM_ERRCODE_FLASH_ERROR = 19
};

enum WMState {
    WM_STATE_MP_PARENT = 9,
    WM_STATE_MP_CHILD = 10
};

// DS::state (SDK: WMDataSharingInfo::state).
enum WMDataSharingState {
    WM_DATASHARING_STATE_READY = 0,
    WM_DATASHARING_STATE_STARTED = 1,
    WM_DATASHARING_STATE_RETRY_SEND = 4,    // the send queue was full: send again on the next step
    WM_DATASHARING_STATE_ERROR = 5
};

// Data sharing keeps a ring of 4 data sets. A set starts with the bitmap of the AIDs whose data
// belongs in it; on the parent, that of the AIDs still missing until the set is sent.
enum {
    WM_DS_RING_MASK = 3,
    WM_DS_DATASET_SIZE = 0x200,
    WM_DS_CHILD_SEND_OFS = 16,      // in halfwords: where a child builds what it sends
    WM_DS_SEQ_NONE = 0xffff,        // the set wasn't sent, as there is no child
    WM_AID_PARENT = 0,
    WM_AID_PARENT_BIT = 1 << WM_AID_PARENT
};

#define WMi_CheckStateEx            fn_0201ee4c     // (count, states...): 0 if in one of them
#define WM_GetAID                   fn_0201f2e8
#define WM_GetConnectedAIDs         fn_0201f318
#define WmDataSharingReceiveData    func_02020b84   // stores one AID's data in the set being filled
#define WmDataSharingSendDataSet    func_02020c54   // sends that set if it is complete
#define WmCopy                      func_02015ac8   // (source, dest, size)
#define WmClear                     fn_02015b10     // (value, dest, size)
#define WM_SetPortCallback          fn_0201f3c4     // (port, callback, argument)
#define MATH_CountPopulation        fn_02015528     // number of bits set
enum {
    WM_DS_RING_SIZE = WM_DS_RING_MASK + 1,
    WM_DS_HEADER_SIZE = 4,          // the two bitmaps at a set's start
    WM_DS_DATA_MAX = 508,           // everyone's data together
    WM_DS_INFO_SIZE = 0x820         // sizeof(WMDataSharingInfo)
};

enum WMStateCode {
    WM_STATECODE_CONNECTED = 7,
    WM_STATECODE_DISCONNECTED = 9,
    WM_STATECODE_MPEND_IND = 11,
    WM_STATECODE_MP_IND = 12,
    WM_STATECODE_DISCONNECTED_FROM_MYSELF = 26
};

enum {
    WM_NUM_PORTS = 16,
    WM_FIFO_BUF_SIZE = 0x100,
    WM_STATUS_BUF_SIZE = 0x800,
    WM_STATUS_MP_RECV_BUF_SIZE = 0x39,  // halfword of the status block: size of the MP receive buffer
    WM_FIFO_DONE = 0x8000,              // set in a message's command once the ARM9 has handled it
    WM_FIFO_BUF_NUM = 10,               // command buffers to the ARM7
    // The buffer given to WM_Init: the ARM9's work area, the ARM7's, the status block, then two FIFO buffers.
    WM_ARM9_BUF_SIZE = 0x200,
    WM_ARM7_BUF_SIZE = 0x300,
    WM_DMA_MAX_NUM = 3,
    PXI_PROC_ARM7 = 1,
    PXI_FIFO_TAG_WM = 10,               // the FIFO channel of the two CPUs' WM halves
    OS_MESSAGE_BLOCK = 1
};

// The SDK functions WM_Init uses.
#define WmClearFifoRecvFlag         func_0201f2c4
#define WmReceiveFifo               func_0201eedc   // handles the ARM7's messages
#define OS_DisableInterrupts        func_02019704
#define OS_RestoreInterrupts        R1h_EnableIrq
#define OS_InitMessageQueue         func_02017fd4
#define OS_SendMessage              func_02017ffc
#define DC_InvalidateRange          R1g_CacheRange
#define DC_StoreRange               func_0201849c
#define MI_DmaFill32                func_02015588   // (channel, dest, value, size, 1), waits for the end
#define PXI_Init                    func_0201a064
#define PXI_IsCallbackReady         func_0201a1b8
#define PXI_SetFifoRecvCallback     func_0201a16c
#define IsVideoMemory               func_02018bec   // palettes, VRAM, OAM
#define IsAddress0Dxxxxxx           func_02018bd0

#endif
