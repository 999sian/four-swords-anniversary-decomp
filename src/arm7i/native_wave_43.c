/* ARM7i slice A7I_43 functions, written from the ROM disassembly. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

/* ARM7 shared-area pointer (fixed address 0x0380fff4). */
#define SHARED_PTR (*(u8**)0x0380fff4)
/* Field access at ROM-observed byte offsets. */
#define F16(p, o) (*(u16*)((u8*)(p) + (o)))
#define F32(p, o) (*(u32*)((u8*)(p) + (o)))
#define FPTR(p, o) (*(u8**)((u8*)(p) + (o)))

#if ARM7I_FUNCTION == 0x02fa0a28
struct Info02FA0A28 {
    u8* data;
    u16 h4;
    u16 cap;
    u16 len;
    u16 flags;
    u16 present;
    u16 he;
    u16 h10;
    u16 channel;
    u16 rates;
    u16 rates2;
    u16 otherCount;
    u16 otherLen;
    u8* ssidIe;
    u8* ie4;
    u8* ie5;
    u8* vendorIe;
};
extern u8 func_02f97c0c(const u8* p);
extern int func_02f9729c(u16 len, const u8* ssid);
extern void func_02f973bc(const u8* ie, u16* out);

void ARM7i_02FA0A28(struct Info02FA0A28* info)
{
    u8* s344 = SHARED_PTR + 0x344;
    u8* p;
    int rest;
    u32 len;
    u32 id;

    info->channel = F16(s344, 0x7a);
    if (info->present & 0x800)
        info->flags |= 1;
    p = info->data;
    rest = info->len;
    while (rest > 0) {
        id = func_02f97c0c(p++);
        len = func_02f97c0c(p++);
        switch (id) {
        case 0:
            if (len > 32)
                break;
            info->present |= 1;
            info->ssidIe = p - 2;
            if (len == 0 && (info->present & 0x800)) {
                info->flags |= 1;
                break;
            }
            info->flags &= ~1;
            if (func_02f9729c(len, p))
                info->flags |= 1;
            break;
        case 1:
            if (len < 1)
                break;
            info->present |= 4;
            func_02f973bc(p - 2, &info->rates);
            if ((info->rates & ~(F16(s344, 0x60) | F16(s344, 0x62))) == 0 && (F16(s344, 0x60) & (info->rates | info->rates2)) == F16(s344, 0x60))
                info->flags |= 4;
            else
                info->flags &= ~4;
            break;
        case 3:
            if (len < 1)
                break;
            info->present |= 2;
            info->channel = func_02f97c0c(p);
            if (info->channel == F16(FPTR(SHARED_PTR, 0x41c), 0x4a))
                info->flags |= 2;
            else
                info->flags &= ~2;
            break;
        case 5:
            if (len >= 3) {
                info->present |= 0x100;
                info->ie5 = p - 2;
            }
            break;
        case 4:
            if (len >= 6) {
                info->present |= 0x200;
                info->ie4 = p - 2;
            }
            break;
        case 0xdd:
            if (len < 8 || func_02f97c0c(p) != 0 || func_02f97c0c(p + 1) != 9 || func_02f97c0c(p + 2) != 0xbf || func_02f97c0c(p + 3) != 0) {
                info->otherCount++;
                info->otherLen += len + 2;
            } else {
                info->present |= 0x400;
                info->vendorIe = p - 2;
            }
            break;
        case 2:
        case 6:
            break;
        default:
            info->otherCount++;
            info->otherLen += len + 2;
            break;
        }
        p += len;
        rest -= len + 2;
    }
    if (info->present & 8) {
        if ((F16(s344, 0x64) & 1) || (info->h4 & 0x8000))
            info->flags |= 8;
    }
    if (info->present & 0x30) {
        if ((info->cap & 3) == (F16(s344, 0x7c) & 3))
            info->flags |= 0x10;
        if ((info->cap & 0x10) == (F16(s344, 0x7c) & 0x10))
            info->flags |= 0x20;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa1c3c
extern void func_037cc774(void* mutex);
extern void func_037cc7d8(void* mutex);
extern void func_02fa1b58(void);
extern void func_037da230(u32 cmd, u32 len, void* out);
extern u8* func_037c0a00(void* heap, u32 size);

int ARM7i_02FA1C3C(void)
{
    u32 len;

    func_037cc774(*(void**)(SHARED_PTR + 0x314));
    func_02fa1b58();
    len = 0;
    func_037da230(0x2c, 2, &len);
    func_037cc7d8(*(void**)(SHARED_PTR + 0x314));
    if (len < 0xa4 || len > 0x1d6)
        return 0;
    len += 2;
    *(u8**)(SHARED_PTR + 0x318) = func_037c0a00(SHARED_PTR + 0x188, len);
    if (*(u8**)(SHARED_PTR + 0x318) == 0)
        return 0;
    *(u8**)(SHARED_PTR + 0x318) += 12;
    func_037cc774(*(void**)(SHARED_PTR + 0x314));
    func_02fa1b58();
    func_037da230(0x2a, len, *(u8**)(SHARED_PTR + 0x318));
    func_037cc7d8(*(void**)(SHARED_PTR + 0x314));
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fa27c8
struct Bss02FA27C8 {
    u8 bssid[6];
    u8 ssid[0x22];
    u32 ssidLen;
    u8 wpa[0x28];
    u32 wpaLen;
    u8 rsn[0x28];
    u32 rsnLen;
    u32 rate;
    u16 capability;
    u8 pad[0xa4 - 0x8a];
};
extern u8* data_02fcbba0;
extern u32 data_02fcaed0[];
extern u8 data_02fcaecc[];
extern void func_037c75d4(void* dst, int value, u32 size);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern u8* func_02f920c8(void* list, u32 size, int index);
extern u8* ARM7i_02F92190(u8* frame, u32 id, const void* oui);
extern u8* ARM7i_02F92144(u8* frame, u32 id);
#pragma optimization_level 3
u16 ARM7i_02FA27C8(void* unused, struct Bss02FA27C8* out, u32 count)
{
    int i = 0;
    u8* frame;
    u8* ie;
    func_037c75d4(out, 0, count * sizeof(struct Bss02FA27C8));
    while (i < F16(data_02fcbba0, 0x1a80) - 1 || i < count - 1) {
        frame = func_02f920c8(data_02fcbba0 + 0x1880, 0x200, i);
        if (frame == 0)
            break;
        func_037c7668(frame + 4, out[i].bssid, 6);
        func_037c7668(frame + 0xc, out[i].ssid, F16(frame, 0xa));
        ie = ARM7i_02F92190(frame, 0xdd, data_02fcaecc);
        if (ie) {
            func_037c7668(ie, out[i].wpa, ie[1] + 2);
            out[i].wpaLen = ie[1] + 2;
        }
        ie = ARM7i_02F92144(frame, 0x30);
        if (ie) {
            func_037c7668(ie, out[i].rsn, ie[1] + 2);
            out[i].rsnLen = ie[1] + 2;
        }
        out[i].ssidLen = F16(frame, 0xa);
        out[i].rate = data_02fcaed0[F16(frame, 0x36)];
        out[i].capability = F16(frame, 0x2c);
        i++;
    }
    return F16(data_02fcbba0, 0x1a80);
}
#pragma optimization_level reset
#endif

#if ARM7I_FUNCTION == 0x02fa2afc
struct Params02FA2AFC {
    u8* bssid;
    u32 f04;
    u32 f08;
    u32 f0c;
    u8* ie;
    u32 ieLen;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
};
struct Req02FA2AFC {
    u16 h0;
    u8 b2;
    u8 b3;
    u32 privacy;
    u32 ieType;
    u32 mode;
    u32 f18;
    u32 f1c;
    void (*callback)(u16* msg);
    u16 bssLen;
    u8 bss[0x3c];
    u16 bssEnd;
    u8 pad[0xa4];
};
struct Drv02FA2AFC {
    u8* ctx;
    u8 pad4[6];
    u8 ieType;
};
extern u8* data_02fcbba0;
extern u8* func_02f920c8(void* list, u32 size, int index);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_037c7798(const void* a, const void* b, u32 size);
extern void func_037c70d4(void);
extern int ARM7i_02FA2ABC(int a);
extern int ARM7i_Request_02F90C18(u16 cmd, void* req);
extern void ARM7i_Reply_02FA23A4(u16* msg);

int ARM7i_02FA2AFC(struct Drv02FA2AFC* drv, struct Params02FA2AFC* params)
{
    struct Req02FA2AFC req;
    u8* state;
    u8* entry = 0;
    int i;
    u32 privacy;
    u32 type;
    u32 mode;
    u32 alg;

    privacy = 1;
    state = FPTR(drv->ctx, 0x90);
    if (params->f18 == 0 && params->f1c == 0 && params->ieLen == 0)
        privacy = 0;
    req.privacy = privacy;
    if (params->ieLen == 0)
        type = 0;
    else
        type = (params->ie[0] == 0x30) ? 2 : 1;
    drv->ieType = type;
    req.ieType = type;
    alg = params->f24;
    switch (params->f20) {
    case 0:
        mode = 5;
        break;
    case 1:
        mode = 6;
        break;
    case 2:
        if ((alg & 3) == 3)
            mode = 4;
        else if (alg & 2)
            mode = 2;
        else
            mode = 1;
        break;
    case 3:
        mode = 1;
        break;
    case 4:
    default:
        mode = 4;
        break;
    }
    req.mode = mode;
    req.f1c = ARM7i_02FA2ABC(params->f1c);
    req.f18 = ARM7i_02FA2ABC(params->f18);
    if (F32(state, 0x10) == 2) {
        entry = func_02f920c8(data_02fcbba0 + 0x1880, 0x200, 0);
        if (entry == 0)
            return -1;
        FPTR(data_02fcbba0, 0x2074) = entry;
        req.b2 = 0;
        func_037c7668(entry, &req.bssLen, 0x40);
        req.bssLen = 0x40;
        req.bssEnd = 0;
        req.callback = ARM7i_Reply_02FA23A4;
    } else {
        for (i = 0; i < F16(data_02fcbba0, 0x1a80); i++) {
            entry = func_02f920c8(data_02fcbba0 + 0x1880, 0x200, i);
            if (entry != 0 && func_037c7798(params->bssid, entry + 4, 6) == 0)
                break;
        }
        if (i == F16(data_02fcbba0, 0x1a80))
            func_037c70d4();
        FPTR(data_02fcbba0, 0x2074) = entry;
        req.b2 = 0;
        func_037c7668(entry, &req.bssLen, 0x40);
        req.bssLen = 0x40;
        req.bssEnd = 0;
        req.callback = ARM7i_Reply_02FA23A4;
    }
    ARM7i_Request_02F90C18(0x18, &req);
    return 0;
}
#endif
