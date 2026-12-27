#include "native_recovered_network.h"

#if ARM7I_FUNCTION == 0x02f9729c
struct SsidFilter {
    u8 pad[0x1e];
    u16 length;
    u8 bytes[32];
    u8 mask[32];
};

struct WifiWork {
    u8 pad[0x344];
    struct SsidFilter ssid;
    u8 pad1[0x404 - 0x3a4];
    u16 mode;
};

extern struct WifiWork *data_0380fff4;
extern u8 ARM7i_ReadByte_02F97C0C(const void *address);

int ARM7I_02F9729C(u16 length, const u8 *ssid)
{
    const struct WifiWork *work = data_0380fff4;
    const struct SsidFilter *filter = &work->ssid;
    const u8 *name;
    const u8 *mask;
    u32 i;

    if (length > 32)
        return 0;
    if (!filter->length)
        return 1;
    if (work->mode == 19) {
        if (length < filter->length)
            return 0;
        length = filter->length;
    } else if (length != filter->length) {
        return 0;
    }

    name = filter->bytes;
    mask = filter->mask;
    for (i = 0; i < length; i++) {
        u8 bits = ARM7i_ReadByte_02F97C0C(mask);
        mask++;
        u8 received = ARM7i_ReadByte_02F97C0C(ssid);
        ssid++;
        u8 expected = ARM7i_ReadByte_02F97C0C(name);
        name++;
        if ((received | bits) != (expected | bits))
            return 0;
    }
    return 1;
}
#endif
