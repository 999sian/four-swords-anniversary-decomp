#include "native_recovered_network.h"

#if ARM7I_FUNCTION == 0x02f93550
typedef void (*ScanCallback)(u16*);
struct ScanState {
    u8 pad[0x28];
    u8* handle;
    u8 reserved[0xa0 - 0x2c];
    u32 allChannels;
};
struct ScanWork {
    u8 pad[0x22d4];
    struct ScanState* state;
    ScanCallback callback;
};
struct ScanPage {
    u8 pad[0x2d4];
    struct ScanState* state;
    ScanCallback callback;
};
struct ScanRequest {
    u16 id;
    u8 mode, pad;
    u32 values[5];
    ScanCallback callback;
    u32 unused;
    u8 mac[6];
    u16 length;
    u8 ssid[32];
    u8 reserved[10];
    u16 channel;
};
struct Mib02FAD228 { u32 id, val; };
extern struct ScanWork data_02fced30;
extern struct ScanPage data_02fd0d30;
extern int ARM7i_02FAD228(u8*, struct Mib02FAD228*);
extern int ARM7i_02FACD4C(u8*, u32);
extern void func_037c3dac(void*, u32);
extern int func_037c7798(const void*, const void*, u32);
extern int ARM7i_02FAC8E0(u8*, int, int, int, u16, u16, u16, u8, u8);
extern u16 ARM7i_02F95330(u32);
extern int ARM7i_02FACCB0(u8*, int, int, int, u32);
extern int ARM7i_02FACA70(u8*, u8, u32, const u8*, u16, const u8*);
extern void ARM7i_02F90A38(u32);

#define SET_MIB(number, index) do {                       \
    mib.id = (number);                                    \
    mib.val = req->values[index];                         \
    if (ARM7i_02FAD228(handle, &mib)) goto fail;           \
} while (0)

void ARM7I_02F93550(struct ScanRequest* req)
{
    struct ScanWork* work = &data_02fced30;
    u8* handle = data_02fd0d30.state->handle;
    u16 channels[32];
    struct Mib02FAD228 mib;
    u8 empty[6];
    u16 result[2];
    u8 mode = 0, flags;
    int count;

    data_02fd0d30.callback = req->callback;
    SET_MIB(13, 0);
    SET_MIB(10, 1);
    SET_MIB(3, 2);
    SET_MIB(8, 3);
    SET_MIB(5, 4);
    if (ARM7i_02FACD4C(handle, 0)) goto fail;
    func_037c3dac(empty, 6);
    flags = 1;
    flags |= 4;
    if (req->mode != 1 && !func_037c7798(req->mac, empty, 6)) {
        flags |= 8;
        work->state->allChannels = 1;
    } else {
        work->state->allChannels = 0;
    }
    if (ARM7i_02FAC8E0(handle, 0xffff, 0xffff, 0xffff, 200, 200, 200, 0, flags)) goto fail;
    count = 0;
    if (work->state->allChannels != 1) {
        channels[0] = ARM7i_02F95330(req->channel);
        count = 1;
    }
    if (ARM7i_02FACCB0(handle, 0, 2, count, (u32)channels)) goto fail;
    switch (req->mode) {
    case 0: mode = 1; break;
    case 1: mode = 2; break;
    }
    if (!ARM7i_02FACA70(handle, mode, (u8)req->length, req->ssid, ARM7i_02F95330(req->channel), req->mac))
        return;
fail:
    if (work->callback) {
        result[0] = 24;
        result[1] = 9;
        if (work->callback) work->callback(result);
        work->callback = 0;
    }
    ARM7i_02F90A38(24);
}
#endif
