/* ARM7i autoload-1 functions 0x02fa4938..0x02fabb64, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

/* Field access at ROM-observed byte offsets. */
#define F8(p, off) (*(u8*)((u8*)(p) + (off)))
#define F16(p, off) (*(u16*)((u8*)(p) + (off)))
#define F32(p, off) (*(u32*)((u8*)(p) + (off)))
#define FPTR(p, off) (*(u8**)((u8*)(p) + (off)))

/* Device object reached through an ops table at +0xe4; callbacks take the word at +0xd4 first. */
typedef int (*ARM7iOp)();
struct ARM7iDevice { u8 header[0xd4]; int argument; u8 gap[0xe4 - 0xd8]; const ARM7iOp* ops; };
#define OP(dev, off) ((dev)->ops[(off) / 4])

/* Object whose +0x128 points at a { context, ..., callbacks } block. */
struct ARM7iHandler { void* context; ARM7iOp ops[1]; };

#if ARM7I_FUNCTION == 0x02fa4e50
int ARM7i_CallHandler30_02FA4E50(u8* object)
{
    struct ARM7iHandler* handler = (struct ARM7iHandler*)FPTR(object, 0x128);
    return handler->ops[0x30 / 4 - 1](handler->context);
}
#endif

#if ARM7I_FUNCTION == 0x02fa505c
int ARM7i_02FA505C(u8* object, int value)
{
    if (value != 0 && F32(object, 0x164) != 1)
        return 0;
    return value;
}
#endif

#if ARM7I_FUNCTION == 0x02fa50b8
int ARM7i_CallHandler08_02FA50B8(u8* object)
{
    struct ARM7iHandler* handler = (struct ARM7iHandler*)FPTR(object, 0x128);
    return handler->ops[0x08 / 4 - 1](handler->context);
}
#endif

#if ARM7I_FUNCTION == 0x02fa6114
extern int func_02fa50b8(u8* object);
void ARM7i_02FA6114(u8* object)
{
    if (func_02fa50b8(object) == 5)
        F32(object, 0x15c)++;
}
#endif

#if ARM7I_FUNCTION == 0x02fa6138
extern void func_02fa2230(void* dst, int a, int b);
void ARM7i_02FA6138(u8* object, int a, int b)
{
    if (object != 0) {
        F32(object, 0x20) = b;
        func_02fa2230(object, a, b);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa6164
extern void func_02fa2230(void* dst, int a, int b);
void ARM7i_02FA6164(u8* object, int a)
{
    if (object != 0)
        func_02fa2230(object + 0x138, a, 6);
}
#endif

#if ARM7I_FUNCTION == 0x02fa67d4
extern int func_02fa3350(void* object);
int ARM7i_02FA67D4(u8* object) { return func_02fa3350(FPTR(object, 0x90)); }
#endif

#if ARM7I_FUNCTION == 0x02fa67e4
extern int func_02fa3310(void* object);
int ARM7i_02FA67E4(u8* object) { return func_02fa3310(FPTR(object, 0x90)); }
#endif

#if ARM7I_FUNCTION == 0x02fa6924
extern int func_02fa68dc(void* object);
int ARM7i_02FA6924(u8* object) { return func_02fa68dc(FPTR(object, 0x118)); }
#endif

#if ARM7I_FUNCTION == 0x02fa6c1c
extern void func_02fa7048(void);
extern int func_02fa370c(void* fn, void* object, int flags);
int ARM7i_02FA6C1C(void* object) { return func_02fa370c(func_02fa7048, object, 0); }
#endif

#if ARM7I_FUNCTION == 0x02fa6d58
extern void func_02fa6c38(void);
extern int func_02fa370c(void* fn, void* object, int flags);
extern void func_02fa69e0(void* object, void* field);
void ARM7i_02FA6D58(u8* object)
{
    func_02fa370c(func_02fa6c38, object, 0);
    func_02fa69e0(object, object + 0x9c);
}
#endif

#if ARM7I_FUNCTION == 0x02fa6f88
int ARM7i_CallOp68_02FA6F88(struct ARM7iDevice* dev, int a, int b, int c)
{
    ARM7iOp op = OP(dev, 0x68);
    if (op == 0) return 0;
    return op(dev->argument, a, b, c);
}
#endif

#if ARM7I_FUNCTION == 0x02fa701c
int ARM7i_CallOp64_02FA701C(struct ARM7iDevice* dev, int a)
{
    ARM7iOp op = OP(dev, 0x64);
    if (op == 0) return 0;
    return op(dev->argument, a);
}
#endif

#if ARM7I_FUNCTION == 0x02fa7ba8
int ARM7i_CallOp88_02FA7BA8(struct ARM7iDevice* dev, int a)
{
    ARM7iOp op = OP(dev, 0x88);
    if (op == 0) return -1;
    return op(dev->argument, a);
}
#endif

#if ARM7I_FUNCTION == 0x02fa7bd4
int ARM7i_CallOp28_02FA7BD4(struct ARM7iDevice* dev, int a)
{
    ARM7iOp op = OP(dev, 0x28);
    if (op == 0) return -1;
    return op(dev->argument, a);
}
#endif

#if ARM7I_FUNCTION == 0x02fa7c00
int ARM7i_CallOp50_02FA7C00(struct ARM7iDevice* dev, int a)
{
    ARM7iOp op = OP(dev, 0x50);
    if (op == 0) return -1;
    return op(dev->argument, a);
}
#endif

#if ARM7I_FUNCTION == 0x02fa7048 || ARM7I_FUNCTION == 0x02fa7f40
struct ARM7iProfile {
    struct ARM7iProfile* next;
    u8 pad4[12];
    u8* ssid;
    int length;
    u32 pad18;
    u8 bssid[6];
    u32 fixedBssid;
    u8 pad28[0x64 - 0x28];
    int scan;
    u8 pad68[0xd4 - 0x68];
    int disabled;
};
struct ARM7iProfileList {
    struct ARM7iProfile* profiles;
    u32 pad4[3];
    int mode;
};
struct ARM7iScanOps {
    const char* name;
    u32 pad4[2];
    int (*getSsid)(void*, u8*);
    u32 pad10[7];
    int (*scan)(void*, u8*, u32);
};
struct ARM7iScanDevice {
    u8 pad0[0x90];
    struct ARM7iProfileList* config;
    u8 pad94[8];
    u8 bssid[6];
    u8 padA2[0xb8 - 0xa2];
    int idle;
    struct ARM7iProfile* current;
    u8 padC0[0xd4 - 0xc0];
    void* arg;
    struct ARM7iProfile* previous;
    u8 padDC[8];
    struct ARM7iScanOps* ops;
    u8 padE8[16];
    int state;
    u8 padFC[32];
    int request;
    u32 scans;
    u32 pad124;
    int active;
};
extern int func_037c7ca0(const char* a, const char* b);
extern const char data_02fcbd34[];
#endif

#if ARM7I_FUNCTION == 0x02fa7048
#define FIRST_PROFILE ((struct ARM7iProfile*)1)
extern void ARM7i_SetState_02FA6FB4(u8* dev, int state);
extern struct ARM7iProfile* ARM7I_02FA7F40(struct ARM7iScanDevice* dev);
extern void* ARM7i_Fill_02FA2288(void* p, u32 value, u32 size);
extern void ARM7I_02FA9100(struct ARM7iScanDevice* dev, int event, void* info);
extern int ARM7i_02FA370C(u32 callback, u32 context, u32 arg);
extern int ARM7i_02FA3604(s32 sec, s32 usec, u32 callback, u32 context, u32 arg);
extern void ARM7I_02FA7684(struct ARM7iScanDevice* dev, void* entry, struct ARM7iProfile* profile);
void ARM7I_02FA7048(struct ARM7iScanDevice* dev, int unused)
{
    struct ARM7iProfile* p;
    int enabled;
    int request;
    int result;
    if (dev->idle)
        return;
    enabled = 0;
    for (p = dev->config->profiles; p; p = p->next) {
        if (!p->disabled) {
            enabled++;
            break;
        }
    }
    if (!enabled && !dev->request) {
        ARM7i_SetState_02FA6FB4((u8*)dev, 1);
        return;
    }
    request = dev->request;
    dev->request = 0;
    if (dev->config->mode && dev->ops && !func_037c7ca0(dev->ops->name, data_02fcbd34))
        dev->config->mode = 0;
    if (!dev->config->mode) {
        u32 info[26];
        p = ARM7I_02FA7F40(dev);
        if (p) {
            if (!dev->current)
                dev->current = p;
            ARM7i_Fill_02FA2288(info, 0, sizeof(info));
            ARM7I_02FA9100(dev, 0, info);
        }
        return;
    }
    if (dev->state == 0 || dev->state == 1u)
        ARM7i_SetState_02FA6FB4((u8*)dev, 2);
    p = dev->config->profiles;
    if (dev->previous != FIRST_PROFILE) {
        for (; p; p = p->next) {
            if (p == dev->previous) {
                p = p->next;
                break;
            }
        }
    }
    for (; p; p = p->next) {
        if (!p->disabled && (p->scan || dev->config->mode == 2))
            break;
    }
    if (request != 2 && dev->config->mode == 2) {
        if (!p) {
            dev->previous = FIRST_PROFILE;
            ARM7i_02FA370C((u32)ARM7I_02FA7048, (u32)dev, 0);
            ARM7i_02FA3604(0, 0, (u32)ARM7I_02FA7048, (u32)dev, 0);
        } else {
            if (p->next)
                dev->previous = p;
            else
                dev->previous = FIRST_PROFILE;
            ARM7I_02FA7684(dev, 0, p);
        }
        return;
    }
    if (p)
        dev->previous = p;
    else
        dev->previous = FIRST_PROFILE;
    if (!dev->scans && dev->config->mode == 1) {
        dev->scans++;
        ARM7I_02FA9100(dev, 3, 0);
        return;
    }
    if (dev->active) {
        result = -1;
    } else {
        u32 length = p ? p->length : 0;
        u8* ssid = p ? p->ssid : 0;
        result = dev->ops->scan ? dev->ops->scan(dev->arg, ssid, length) : -1;
    }
    if (result) {
        ARM7i_02FA370C((u32)ARM7I_02FA7048, (u32)dev, 0);
        ARM7i_02FA3604(10, 0, (u32)ARM7I_02FA7048, (u32)dev, 0);
    }
}
#undef FIRST_PROFILE
#endif

#if ARM7I_FUNCTION == 0x02fa7f40
extern void* ARM7i_Copy_02FA2230(void* dst, const void* src, u32 size);
extern int ARM7i_CallOp08_02FA809C(struct ARM7iDevice* dev, int a);
extern int func_037c7798(const void* a, const void* b, u32 size);
struct ARM7iProfile* ARM7I_02FA7F40(struct ARM7iScanDevice* dev)
{
    u8 ssid[32];
    u8 bssid[6];
    struct ARM7iProfile* p;
    int len;
    int any;
    if (dev->active)
        return 0;
    len = dev->ops->getSsid ? dev->ops->getSsid(dev->arg, ssid) : -1;
    if (len < 0)
        return 0;
    if (dev->active)
        ARM7i_Copy_02FA2230(bssid, dev->bssid, 6);
    else if (ARM7i_CallOp08_02FA809C((struct ARM7iDevice*)dev, (int)bssid) < 0)
        return 0;
    any = (!dev->config->mode && dev->ops &&
           func_037c7ca0(dev->ops->name, data_02fcbd34) == 0) ? 1 : 0;
    for (p = dev->config->profiles; p; p = p->next) {
        if (p->disabled)
            continue;
        if ((len == p->length && !func_037c7798(ssid, p->ssid, len)) || any) {
            if (p->fixedBssid && func_037c7798(bssid, p->bssid, 6))
                continue;
            return p;
        }
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa809c
int ARM7i_CallOp08_02FA809C(struct ARM7iDevice* dev, int a)
{
    ARM7iOp op = OP(dev, 0x08);
    if (op == 0) return -1;
    return op(dev->argument, a);
}
#endif

#if ARM7I_FUNCTION == 0x02fa8200
extern void func_02fa6c38(void);
extern int func_02fa370c(void* fn, void* object, int flags);
extern void func_02fa69e0(void* object, void* field);
void ARM7i_02FA8200(u8* object)
{
    func_02fa370c(func_02fa6c38, object, 0);
    func_02fa69e0(object, object + 0x9c);
}
#endif

#if ARM7I_FUNCTION == 0x02fa8230
extern int func_02fa6fb4();
int ARM7i_TailCall_02FA8230(void) { return func_02fa6fb4(); }
#endif

#if ARM7I_FUNCTION == 0x02fa8244
extern int func_02fa7c2c();
int ARM7i_TailCall_02FA8244(void) { return func_02fa7c2c(); }
#endif

#if ARM7I_FUNCTION == 0x02fa8250
extern int func_02fa7cb8();
int ARM7i_TailCall_02FA8250(void) { return func_02fa7cb8(); }
#endif

#if ARM7I_FUNCTION == 0x02fa825c
extern int func_02fa7f40();
int ARM7i_TailCall_02FA825C(void) { return func_02fa7f40(); }
#endif

#if ARM7I_FUNCTION == 0x02fa82e0
extern int func_02fa6f88();
int ARM7i_TailCall_02FA82E0(void) { return func_02fa6f88(); }
#endif

#if ARM7I_FUNCTION == 0x02fa856c
int ARM7i_CallOp5C_02FA856C(struct ARM7iDevice* dev)
{
    ARM7iOp op = OP(dev, 0x5c);
    if (op == 0) return 0;
    return op(dev->argument);
}
#endif

#if ARM7I_FUNCTION == 0x02fa8598
int ARM7i_CallOp10_02FA8598(struct ARM7iDevice* dev, int a)
{
    ARM7iOp op = OP(dev, 0x10);
    if (op == 0) return 0;
    return op(dev->argument, a);
}
#endif

#if ARM7I_FUNCTION == 0x02fa8dec
extern void func_02fa37e0();
int ARM7i_02FA8DEC(void) { func_02fa37e0(); return 0; }
#endif

#if ARM7I_FUNCTION == 0x02fa8ef8
int ARM7i_02FA8EF8(u8* object)
{
    u32 state = F32(object, 0xc8);
    if (state == 4 || state == 16)
        return 0;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fa9e50
extern int func_02fa9e78(int a, int b, int c, int d, int e);
int ARM7i_02FA9E50(int a, int b, int c, int d, int e) { return func_02fa9e78(e, c, d, a, b); }
#endif

#if ARM7I_FUNCTION == 0x02fa9e78
extern int func_037c3644();
int ARM7i_TailCall_02FA9E78(void) { return func_037c3644(); }
#endif

#if ARM7I_FUNCTION == 0x02fa9ff0
extern int func_037c35a8();
int ARM7i_TailCall_02FA9FF0(void) { return func_037c35a8(); }
#endif

#if ARM7I_FUNCTION == 0x02fa9ffc
extern int func_037c35d8();
int ARM7i_TailCall_02FA9FFC(void) { return func_037c35d8(); }
#endif

#if ARM7I_FUNCTION == 0x02faa008
extern int func_037c3618();
int ARM7i_TailCall_02FAA008(void) { return func_037c3618(); }
#endif

#if ARM7I_FUNCTION == 0x02fab0e0
extern int func_02faf608(void* a, int b, int c, int d, int e, int f);
int ARM7i_02FAB0E0(u8* object, int b, int c, int d, int e, int f) { return func_02faf608(FPTR(object, 0x40), b, c, d, e, f); }
#endif

#if ARM7I_FUNCTION == 0x02fab104
extern int func_02faf7c0(void* a, int b, int c);
extern int func_02faf7d0(void* a, int b, int c);
int ARM7i_02FAB104(u8* object, int select, int b, int c)
{
    if (select != 0)
        return func_02faf7c0(FPTR(object, 0x40), b, c);
    return func_02faf7d0(FPTR(object, 0x40), b, c);
}
#endif

#if ARM7I_FUNCTION == 0x02fab1a0
extern void func_02fb1478(void* field);
int ARM7i_02FAB1A0(u8* object)
{
    F32(object, 0x440) = 1;
    if (F32(object, 0x480) != 0)
        func_02fb1478(object + 0x44c);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa5074
void ARM7i_02FA5074(u8* object)
{
    struct ARM7iHandler* handler = (struct ARM7iHandler*)FPTR(object, 0x128);
    handler->ops[0x14 / 4 - 1](handler->context, 17);
    handler = (struct ARM7iHandler*)FPTR(object, 0x128);
    handler->ops[0x0c / 4 - 1](handler->context, 0, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fa604c
extern u8* func_02fa2124(u32 size);
u8* ARM7i_Create_02FA604C(void* handler)
{
    u8* object = func_02fa2124(0x18c);
    if (object == 0)
        return 0;
    F32(object, 0xec) = 1;
    FPTR(object, 0x128) = handler;
    F32(object, 0x150) = 0xa8c0;
    F32(object, 0x154) = 70;
    F32(object, 0x158) = 60;
    return object;
}
#endif

#if ARM7I_FUNCTION == 0x02fa6098
extern void func_02fa21e0(void* block);
void ARM7i_Destroy_02FA6098(u8* object)
{
    if (object != 0) {
        func_02fa21e0(FPTR(object, 0x174));
        func_02fa21e0(FPTR(object, 0x17c));
        func_02fa21e0(FPTR(object, 0x180));
        func_02fa21e0(FPTR(object, 0x128));
        func_02fa21e0(object);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa60d4
extern void func_02fa2230(void* dst, const void* src, u32 size);
extern void func_02fa2288(void* dst, int value, u32 size);
void ARM7i_02FA60D4(u8* object, const void* address)
{
    if (object != 0) {
        func_02fa2230(object + 0x148, address, 6);
        func_02fa2288(object + 0xf0, 0, 8);
        F32(object, 0xf8) = 0;
        F32(object, 0xec) = 1;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa66a8
extern int func_02fa44d0(void* a, u32 b, int c);
int ARM7i_02FA66A8(u8* object, int value)
{
    if (object == 0 || FPTR(object, 0x174) == 0)
        return -1;
    if (func_02fa44d0(FPTR(object, 0x174), F32(object, 0x178), value) != 0)
        return -2;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa68dc
extern int func_037c7798(const void* a, const void* b, u32 size);
struct ARM7iAddrNode { struct ARM7iAddrNode* next; u8 address[6]; };
struct ARM7iAddrNode* ARM7i_FindAddress_02FA68DC(struct ARM7iAddrNode* node, const u8* address)
{
    for (; node != 0; node = node->next) {
        if (func_037c7798(node->address, address, 6) == 0)
            return node;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa6bd0
extern void func_02fa7048(void);
extern int func_02fa370c(void* fn, void* object, int flags);
extern int func_02fa3604(int a, int b, void* fn, void* object, int flags);
int ARM7i_02FA6BD0(void* object, int a, int b)
{
    func_02fa370c(func_02fa7048, object, 0);
    return func_02fa3604(a, b, func_02fa7048, object, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fa7f04
extern int func_02fa7e1c(void* object);
extern int func_02fa7d44(void* object);
int ARM7i_02FA7F04(void* object)
{
    if (func_02fa7e1c(object) == 0)
        return 0;
    if (func_02fa7d44(object) < 0)
        return -1;
    return func_02fa7e1c(object);
}
#endif

#if ARM7I_FUNCTION == 0x02fa81b4
extern void func_02fa7048(void);
extern int func_02fa370c(void* fn, void* object, int flags);
extern int func_02fa3604(int a, int b, void* fn, void* object, int flags);
int ARM7i_02FA81B4(void* object, int a, int b)
{
    func_02fa370c(func_02fa7048, object, 0);
    return func_02fa3604(a, b, func_02fa7048, object, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fa8268
extern void func_02fa2230(void* dst, const void* src, u32 size);
extern int func_02fa809c(void* object, void* out);
int ARM7i_02FA8268(u8* object, void* out)
{
    if (FPTR(object, 0x128) != 0) {
        func_02fa2230(out, object + 0x9c, 6);
        return 0;
    }
    return func_02fa809c(object, out);
}
#endif

#if ARM7I_FUNCTION == 0x02fa82a0
extern int func_02fa6768(int a, int b, int c, int d, int e, int f, int g, int h, int i);
int ARM7i_02FA82A0(int a, int b, int c, int d, int e, int f, int g, int h, int i)
{
    return func_02fa6768(a, b, c, d, e, f, g, h, i);
}
#endif

#if ARM7I_FUNCTION == 0x02fa8c64
extern int func_037c7ca0(const void* a, const void* b);
struct ARM7iNameNode { u32 w0; struct ARM7iNameNode* next; u8 pad[0xe]; u8 name[1]; };
struct ARM7iNameNode* ARM7i_FindName_02FA8C64(struct ARM7iNameNode** list, const void* name)
{
    struct ARM7iNameNode* node;
    for (node = *list; node != 0; node = node->next) {
        if (func_037c7ca0(node->name, name) == 0)
            return node;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa8e00
extern void func_02fa8bf0(void* object, void* node);
extern void func_02fa3bb8();
extern void func_02fa21e0(void* block);
void ARM7i_02FA8E00(u8* object)
{
    void* node;
    if (object != 0) {
        while ((node = FPTR(object, 0)) != 0)
            func_02fa8bf0(object, node);
        func_02fa3bb8();
        if (FPTR(object, 0x10) != 0)
            func_02fa21e0(FPTR(object, 0x10));
        func_02fa21e0(FPTR(object, 0x20));
        func_02fa21e0(object);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa8e50
extern int func_02fa8e8c(void* object, int value);
extern int func_02fa6bd0(void* object, int a, int b);
void ARM7i_02FA8E50(u8* object)
{
    if (F32(object, 0x94) != 0) {
        F32(object, 0x94) = 0;
        func_02fa8e8c(object, 0);
        func_02fa6bd0(object, 0, 0);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa8eb8
extern int func_02fa6fb4(void* object, int value);
extern void func_02fa2288(void* dst, int value, u32 size);
void ARM7i_02FA8EB8(u8* object)
{
    func_02fa6fb4(object, 0);
    func_02fa2288(object + 0x9c, 0, 6);
    func_02fa2288(object + 0xa2, 0, 6);
}
#endif

#if ARM7I_FUNCTION == 0x02faa7f0
extern u8* func_02fa2150(u32 size);
extern void func_02faa15c(void* object, void* owner);
u8* ARM7i_Create_02FAA7F0(void* owner, int kind)
{
    u8* object;
    if (kind != 16)
        return 0;
    object = func_02fa2150(0xb0);
    if (object == 0)
        return 0;
    func_02faa15c(object, owner);
    return object;
}
#endif

#if ARM7I_FUNCTION == 0x02fa4938
extern void func_02fa3e70(void* a, int size, int b, int c, void* out);
extern void func_02fa9e50(void* a, int size, int b, int c, void* out);
extern void func_02fa2230(void* dst, const void* src, u32 size);
void ARM7i_02FA4938(void* a, int mode, int b, int c, void* out)
{
    u8 buffer[20];
    if (mode == 1) {
        func_02fa3e70(a, 16, b, c, out);
    } else if (mode == 2) {
        func_02fa9e50(a, 16, b, c, buffer);
        func_02fa2230(out, buffer, 16);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa4de0
extern int func_02fa370c(void* fn, void* object, int flags);
extern int func_02fa4e50(void* object);
void ARM7i_02FA4DE0(u8* object, int value, int notify)
{
    struct ARM7iHandler* handler = (struct ARM7iHandler*)FPTR(object, 0x128);
    func_02fa370c(handler->ops[0x1c / 4 - 1], handler->context, 0);
    func_02fa4e50(object);
    handler = (struct ARM7iHandler*)FPTR(object, 0x128);
    handler->ops[0](handler->context, 7);
    if (notify != 0) {
        handler = (struct ARM7iHandler*)FPTR(object, 0x128);
        handler->ops[0x48 / 4 - 1](handler->context, value, 3, 1);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa6564
extern void func_02fa21e0(void* block);
extern void* func_02fa2150(u32 size);
extern void func_02fa2230(void* dst, const void* src, u32 size);
int ARM7i_SetBlob174_02FA6564(u8* object, const void* data, u32 size)
{
    if (object == 0)
        return -1;
    func_02fa21e0(FPTR(object, 0x174));
    if (data == 0 || size == 0) {
        FPTR(object, 0x174) = 0;
        F32(object, 0x178) = 0;
    } else {
        void* copy = func_02fa2150(size);
        FPTR(object, 0x174) = copy;
        if (copy == 0)
            return -1;
        func_02fa2230(copy, data, size);
        F32(object, 0x178) = size;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa65d0
extern void func_02fa21e0(void* block);
extern void* func_02fa2150(u32 size);
extern void func_02fa2230(void* dst, const void* src, u32 size);
int ARM7i_SetBlob17C_02FA65D0(u8* object, const void* data, u32 size)
{
    if (object == 0)
        return -1;
    func_02fa21e0(FPTR(object, 0x17c));
    if (data == 0 || size == 0) {
        FPTR(object, 0x17c) = 0;
        F32(object, 0x184) = 0;
    } else {
        void* copy = func_02fa2150(size);
        FPTR(object, 0x17c) = copy;
        if (copy == 0)
            return -1;
        func_02fa2230(copy, data, size);
        F32(object, 0x184) = size;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa663c
extern void func_02fa21e0(void* block);
extern void* func_02fa2150(u32 size);
extern void func_02fa2230(void* dst, const void* src, u32 size);
int ARM7i_SetBlob180_02FA663C(u8* object, const void* data, u32 size)
{
    if (object == 0)
        return -1;
    func_02fa21e0(FPTR(object, 0x180));
    if (data == 0 || size == 0) {
        FPTR(object, 0x180) = 0;
        F32(object, 0x188) = 0;
    } else {
        void* copy = func_02fa2150(size);
        FPTR(object, 0x180) = copy;
        if (copy == 0)
            return -1;
        func_02fa2230(copy, data, size);
        F32(object, 0x188) = size;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa69e0
extern int func_037c7798(const void* a, const void* b, u32 size);
extern void func_02fa21e0(void* block);
struct ARM7iAddrNode { struct ARM7iAddrNode* next; u8 address[6]; };
int ARM7i_RemoveAddress_02FA69E0(u8* object, const u8* address)
{
    struct ARM7iAddrNode* prev = 0;
    struct ARM7iAddrNode* node = (struct ARM7iAddrNode*)FPTR(object, 0x118);
    for (; node != 0; prev = node, node = node->next) {
        if (func_037c7798(node->address, address, 6) == 0) {
            if (prev == 0)
                FPTR(object, 0x118) = (u8*)node->next;
            else
                prev->next = node->next;
            func_02fa21e0(node);
            return 0;
        }
    }
    return -1;
}
#endif

#if ARM7I_FUNCTION == 0x02fa6fb4
extern int func_02fa701c(void* dev, int state);
void ARM7i_SetState_02FA6FB4(u8* dev, int state)
{
    if (state == 7 && F32(dev, 0xfc) != 0) {
        F32(dev, 0xfc) = 0;
        F32(dev, 0x100) = 1;
        func_02fa701c(dev, state);
    } else if (state == 0 || state == 3 || state == 4 || state == 1) {
        F32(dev, 0xfc) = 1;
        func_02fa701c(dev, state);
    }
    F32(dev, 0xf8) = state;
}
#endif

#if ARM7I_FUNCTION == 0x02fa72fc
int ARM7i_MapState_02FA72FC(int state)
{
    switch (state) {
    case 1: return 0;
    case 2: return 1;
    case 4: return 4;
    case 16: return 3;
    case 0: case 8: default: return 2;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa8160
extern int func_02fa4184(void* a, int b, int c, int d, int e);
int ARM7i_02FA8160(struct ARM7iDevice* dev, int a, int b, int c, int d)
{
    if (FPTR(dev, 8) != 0)
        return func_02fa4184(FPTR(dev, 8), a, b, c, d);
    if (OP(dev, 0x60) == 0)
        return -1;
    return OP(dev, 0x60)(dev->argument, a, b, c, d);
}
#endif

#if ARM7I_FUNCTION == 0x02fa8bf0
extern void func_02fa85f0(void* node);
extern void func_02fa21e0(void* block);
extern void func_02fa6fb4(void* dev, int state);
struct ARM7iListNode { u32 w0; struct ARM7iListNode* next; };
int ARM7i_Unlink_02FA8BF0(struct ARM7iListNode** list, struct ARM7iListNode* node)
{
    struct ARM7iListNode* p = *list;
    if (p == node) {
        *list = node->next;
    } else {
        while (p != 0 && p->next != node)
            p = p->next;
        if (p == 0)
            return -1;
        p->next = node->next;
    }
    func_02fa85f0(node);
    func_02fa21e0(node);
    func_02fa6fb4(node, 1);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa9b18
extern int func_037c494c(char* dst, unsigned int size, const char* format, ...);
extern const char data_02fcbd9c[];
struct ARM7iNameNode { u32 w0; struct ARM7iNameNode* next; u8 pad[0xe]; u8 name[1]; };
int ARM7i_FormatNames_02FA9B18(struct ARM7iNameNode** list, char* buffer, int size)
{
    char* p = buffer;
    char* end = buffer + size;
    struct ARM7iNameNode* node;
    for (node = *list; node != 0; node = node->next) {
        int room = end - p;
        int n = func_037c494c(p, room, data_02fcbd9c, node->name);
        if (n < 0 || n >= room) {
            *p = 0;
            break;
        }
        p += n;
    }
    return p - buffer;
}
#endif

#if ARM7I_FUNCTION == 0x02faaca8
struct ARM7iSlot { u8 pad[0xc]; u32 a; u32 b; u8 pad2[0xc]; };
extern struct ARM7iSlot data_03043f50[10];
void ARM7i_ClearSlots_02FAACA8(void)
{
    struct ARM7iSlot* s = data_03043f50;
    s[6].a = s[6].b = 0;
    s[0].a = s[0].b = 0;
    s[1].a = s[1].b = 0;
    s[9].a = s[9].b = 0;
    s[8].a = s[8].b = 0;
    s[7].a = s[7].b = 0;
    s[5].a = s[5].b = 0;
    s[4].a = s[4].b = 0;
    s[2].a = s[2].b = 0;
    s[3].a = s[3].b = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02faaef0
extern int func_02fad9d0(void* a, u32* b, u32* c);
extern void func_037c513c(int ms);
extern int func_02fad93c(void* a, u32* b, u32* c);
int ARM7i_02FAAEF0(void* a, u32 value)
{
    u32 y;
    u32 x;
    x = value;
    y = 0x4000;
    if (func_02fad9d0(a, &y, &x) == 0 && value == 0x100) {
        func_037c513c(50);
        y = 0x40c0;
        x = 0;
        func_02fad93c(a, &y, &x);
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fab130
extern void func_02fb1e94(void* object);
extern void func_02fb1478(void* timer);
extern void func_02fb1318(void* timer, u32 ms, int flags);
int ARM7i_02FAB130(u8* object)
{
    F32(object, 0x440) = 0;
    func_02fb1e94(object);
    if (F32(object, 0x480) != 0) {
        func_02fb1478(object + 0x44c);
        func_02fb1318(object + 0x44c, F32(object, 0x480) * 1000, 0);
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa61a0
int ARM7i_SetParam_02FA61A0(u8* object, u32 which, u32 value)
{
    int result = 0;
    if (object == 0)
        return -1;
    switch (which) {
    case 0:
        if (value != 0)
            F32(object, 0x150) = value;
        else
            result--;
        break;
    case 1:
        if (value != 0 && value <= 100)
            F32(object, 0x154) = value;
        else
            result = -1;
        break;
    case 2:
        if (value != 0)
            F32(object, 0x158) = value;
        else
            result--;
        break;
    case 3: F32(object, 0x160) = value; break;
    case 4: F32(object, 0x164) = value; break;
    case 5: F32(object, 0x168) = value; break;
    case 6: F32(object, 0x16c) = value; break;
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fa66e0
extern u8 data_02fcbd28[];
extern u8 data_02fcbd20[];
extern int func_02fa6768(void* dev, int a, void* b, int c, int d, void* e, int f, int g, int h);
int ARM7i_02FA66E0(u8* dev, int to, int c, int g, int h)
{
    if (F32(dev, 0xc8) == 8) {
        int rate = 2;
        if (h != 5)
            rate = 4;
        if (F32(dev, 0xd0) != 0)
            rate = F32(dev, 0xd0);
        if (to != 0)
            F32(dev, 0xc0) = rate;
        else
            F32(dev, 0xc4) = rate;
    }
    return func_02fa6768(dev, 1, to != 0 ? dev + 0x9c : data_02fcbd20, c, to, data_02fcbd28, 0, g, h);
}
#endif

#if ARM7I_FUNCTION == 0x02fa6c38
extern int func_037c7798(const void* a, const void* b, u32 size);
extern u8 data_02fcbd2c[];
extern void func_02fa6934(void* dev, void* address, int flag);
extern void func_02fa6114(void* object);
extern void func_02fa7c2c(void* dev, int state);
extern void func_02fa7048(void);
extern int func_02fa370c(void* fn, void* object, int flags);
extern int func_02fa3604(int a, int b, void* fn, void* object, int flags);
void ARM7i_02FA6C38(u8* dev)
{
    u8* address = dev + 0x9c;
    int flag = 1;
    if (func_037c7798(address, data_02fcbd2c, 6) == 0) {
        address = dev + 0xa2;
        flag = 0;
    }
    func_02fa6934(dev, address, flag);
    func_02fa6114(FPTR(dev, 0xec));
    func_02fa7c2c(dev, 3);
    F32(dev, 0xb4) = 1;
    func_02fa370c(func_02fa7048, dev, 0);
    func_02fa3604(0, 0, func_02fa7048, dev, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fa6cd0
extern int func_037c7ca0(const void* a, const void* b);
extern u8 data_02fcbd34[];
extern void func_02fa6c38(void);
extern int func_02fa370c(void* fn, void* object, int flags);
extern int func_02fa3604(int a, int b, void* fn, void* object, int flags);
void ARM7i_02FA6CD0(u8* dev, int a, int b)
{
    u8* sub = FPTR(dev, 0x90);
    if (sub != 0 && F32(sub, 0x10) == 0 && FPTR(dev, 0xe4) != 0 &&
        func_037c7ca0(*(void**)FPTR(dev, 0xe4), data_02fcbd34) == 0)
        return;
    func_02fa370c(func_02fa6c38, dev, 0);
    func_02fa3604(a, b, func_02fa6c38, dev, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fa7c2c
extern int func_037c7798(const void* a, const void* b, u32 size);
extern u8 data_02fcbd2c[];
extern void func_02fa6e68(void* dev, void* address);
extern void func_02fa8eb8(void* dev);
extern void func_02fa6158(void* object, u32 value);
void ARM7i_02FA7C2C(struct ARM7iDevice* dev, int state)
{
    u8* address = 0;
    if (func_037c7798((u8*)dev + 0x9c, data_02fcbd2c, 6) != 0) {
        if (FPTR(dev, 0x128) == 0 && OP(dev, 0x38) != 0)
            OP(dev, 0x38)(dev->argument, (u8*)dev + 0x9c, state);
        address = (u8*)dev + 0x9c;
    }
    func_02fa6e68(dev, address);
    func_02fa8eb8(dev);
    F32(dev, 0xbc) = 0;
    func_02fa6158(FPTR(dev, 0xec), 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fa7cb8
extern int func_037c7798(const void* a, const void* b, u32 size);
extern u8 data_02fcbd2c[];
extern void func_02fa6fb4(void* dev, int state);
extern void func_02fa6e68(void* dev, void* address);
extern void func_02fa6158(void* object, u32 value);
void ARM7i_02FA7CB8(struct ARM7iDevice* dev, int state)
{
    u8* address = 0;
    func_02fa6fb4(dev, 0);
    if (func_037c7798((u8*)dev + 0x9c, data_02fcbd2c, 6) != 0) {
        if (FPTR(dev, 0x128) == 0 && OP(dev, 0x34) != 0)
            OP(dev, 0x34)(dev->argument, (u8*)dev + 0x9c, state);
        address = (u8*)dev + 0x9c;
    }
    func_02fa6e68(dev, address);
    F32(dev, 0xbc) = 0;
    func_02fa6158(FPTR(dev, 0xec), 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fa80c8
extern u8* func_02fa2150(u32 size);
extern void func_02fa2230(void* dst, const void* src, u32 size);
extern void func_02fa2288(void* dst, int value, u32 size);
u8* ARM7i_NewPacket_02FA80C8(u8* dev, u8 type, const void* data, int size, u32* outSize, void** outBody)
{
    u8* packet;
    *outSize = size + 4;
    packet = func_02fa2150(size + 4);
    if (packet == 0) {
        packet = 0;
    } else {
        packet[0] = F32(FPTR(dev, 0x90), 0xc);
        packet[1] = type;
        *(u16*)(packet + 2) = (u16)(((size & 0xff) << 8) | (size >> 8));
        if (data != 0)
            func_02fa2230(packet + 4, data, size);
        else
            func_02fa2288(packet + 4, 0, size);
        if (outBody != 0)
            *outBody = packet + 4;
    }
    return packet;
}
#endif

#if ARM7I_FUNCTION == 0x02faae5c
extern u8 data_0304409c[];
extern u8 data_03044744[];
extern u8 data_030442ac[];
extern u8 data_0304418c[];
extern void func_02faaf5c();
extern void func_02fafd3c();
extern void func_02faaca8(void);
extern void func_02fb1478(void* timer);
extern void func_02fb1504(void* timer);
extern void func_02fb1158(void);
extern void func_037c75d4(void* dst, int value, u32 size);
void ARM7i_02FAAE5C(void)
{
    if (F32(data_0304409c, 0x14) != 0)
        func_02faaf5c();
    else
        func_02fafd3c();
    F32(data_0304409c, 0x54) = 0;
    F32(data_0304409c, 0x50) = 0;
    F32(data_0304409c, 0x58) = 0;
    F32(data_0304409c, 0x48) = 0;
    func_02faaca8();
    func_02fb1478(data_03044744);
    func_02fb1504(data_03044744);
    func_02fb1158();
    F32(data_0304409c, 0x14) = 0;
    func_037c75d4(data_030442ac, 0, 0x53c);
    func_037c75d4(data_0304418c, 0, 0x120);
}
#endif
