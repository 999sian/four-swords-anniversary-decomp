/* ARM7i autoload-1 functions 0x02f88000..0x02f8f17c, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

/* Field access at ROM-observed byte offsets. */
#define F8(p, off) (*(u8*)((u8*)(p) + (off)))
#define F16(p, off) (*(u16*)((u8*)(p) + (off)))
#define F32(p, off) (*(u32*)((u8*)(p) + (off)))
#define FPTR(p, off) (*(u8**)((u8*)(p) + (off)))

/* Global work block at 0x02fcd79c; the ROM reaches fields past 0x1000 through a 0x02fce79c pool word. */
struct ARM7iWork {
    u8 sendQueue[0x28];     /* +0x0000 */
    u8 freeQueue[0x30];     /* +0x0028 */
    u8 replyQueue[0x30];    /* +0x0058 */
    u8 eventQueue[0x14bc];  /* +0x0088 */
    void* heapA;            /* +0x1544 */
    void* heapB;            /* +0x1548 */
    u8* state;              /* +0x154c */
    u8* config;             /* +0x1550 */
    u8 ring[32];            /* +0x1554 */
    u32 ringIndex;          /* +0x1574 */
    u32 w1578, w157c, w1580, w1584, w1588, w158c, w1590;
};
extern struct ARM7iWork data_02fcd79c;
#define W data_02fcd79c

/* Request block posted through 0x02f88208; the reply pair follows data[length]. */
struct ARM7iRequest { u16 header[6]; u16 command; u16 length; u16 data[1]; };

#if ARM7I_FUNCTION == 0x02f88208
extern void func_037c5540(void* queue, void* message, int flags);
extern void func_037c55cc(void* queue, void* out, int flags);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* message);
extern void func_037c8928(void);
extern void func_037c70d4(void);
struct ARM7iReply { u8 pad[0xe]; u16 index; u8 pad10[4]; u16 table[1]; };
struct ARM7iReply* ARM7i_PostAndWait_02F88208(void* message)
{
    struct ARM7iReply* reply;
    func_037c5540(W.sendQueue, message, 1);
    func_037c55cc(W.replyQueue, &reply, 1);
    if (reply->table[reply->index] == 14) {
        u16* m = func_037dd618();
        m[0] = 0x80;
        m[1] = 0x13;
        m[2] = 0x18;
        func_037dd5cc(m);
        func_037c8928();
        func_037c70d4();
    }
    return reply;
}
#endif

#if ARM7I_FUNCTION == 0x02f88284
extern int func_037c5540(void* queue, void* message, int flags);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* message);
void ARM7i_TryPost_02F88284(int unused, u16* message, int block)
{
    if (block == 0) {
        if (func_037c5540(W.eventQueue, message, 0) == 0) {
            if (W.state != 0) {
                u16* m = func_037dd618();
                m[0] = *message;
                m[1] = 8;
                m[2] = 0;
                m[3] = 0;
                func_037dd5cc(m);
            }
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f882ec
int ARM7i_MatchAddress_02F882EC(const u8* addr)
{
    u8* c = W.config;
    return addr[0] == c[0xe0] && addr[1] == c[0xe1] && addr[2] == c[0xe2] &&
           addr[3] == c[0xe3] && addr[4] == c[0xe4] && addr[5] == c[0xe5];
}
#endif

#if ARM7I_FUNCTION == 0x02f88554
void ARM7i_PushRing_02F88554(u32 value)
{
    u32 x;
    W.ring[W.ringIndex] = value;
    W.ringIndex = (W.ringIndex + 1) & 31;
    x = value ^ (*(u16*)0x02ffff98 << 1);
    *(u16*)0x02ffff98 = x ^ (x >> 16);
}
#endif

#if ARM7I_FUNCTION == 0x02f88598
void ARM7i_FillRing_02F88598(u8 value)
{
    int i;
    for (i = 0; i < 32; i++)
        W.ring[i] = value;
    W.ringIndex = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f885d0
extern int func_02f8860c(u32 value);
int ARM7i_RingAverageLevel_02F885D0(void)
{
    int i;
    u32 sum = 0;
    for (i = 0; i < 32; i++)
        sum += W.ring[i];
    return func_02f8860c(sum >> 5);
}
#endif

#if ARM7I_FUNCTION == 0x02f8860c
int ARM7i_Level_02F8860C(u32 value)
{
    if (F8(W.state, 0x53) == 8) {
        if (value < 22) return 0;
        if (value < 28) return 1;
        if (value < 34) return 2;
        return 3;
    }
    if (value < 8) return 0;
    if (value < 14) return 1;
    if (value < 20) return 2;
    return 3;
}
#endif

#if ARM7I_FUNCTION == 0x02f88674
extern int func_037c6ec0(void);
extern void func_037c6ed4(int state);
extern void func_037c5240(void);
extern void func_037c5274(void);
extern void func_037c5088(void* list, u32 value);
extern void* func_02f95a7c(void);
extern u8 data_037e529c[], data_037e5340[];
void ARM7i_Apply_02F88674(void)
{
    int s = func_037c6ec0();
    func_037c5240();
    func_037c5088(data_037e529c, W.w158c);
    func_037c5088(func_02f95a7c(), W.w1588);
    func_037c5088(data_037e5340, W.w1584);
    func_037c5274();
    func_037c6ed4(s);
}
#endif

#if ARM7I_FUNCTION == 0x02f886cc
extern int func_037c6ec0(void);
extern void func_037c6ed4(int state);
extern void func_037c5240(void);
extern void func_037c5274(void);
extern void func_037c5088(void* list, u32 value);
extern void* func_02f95a7c(void);
extern u8 data_037e529c[], data_037e5340[];
void ARM7i_Apply_02F886CC(void)
{
    int s = func_037c6ec0();
    func_037c5240();
    func_037c5088(data_037e5340, W.w1578);
    func_037c5088(func_02f95a7c(), W.w157c);
    func_037c5088(data_037e529c, W.w1580);
    func_037c5274();
    func_037c6ed4(s);
}
#endif

#if ARM7I_FUNCTION == 0x02f88724
extern int func_037c6ec0(void);
extern void func_037c6ed4(int state);
struct ARM7iSlot { u32 flags; u8 pad[12]; };
struct ARM7iSlots { u8 pad[0xd0]; struct ARM7iSlot slot[32]; };
struct ARM7iSlot* ARM7i_TakeFlagged_02F88724(void)
{
    struct ARM7iSlot* result = 0;
    int s = func_037c6ec0();
    struct ARM7iSlots* st = (struct ARM7iSlots*)W.state;
    if (st != 0) {
        int i;
        for (i = 0; i < 32; i++) {
            if (st->slot[i].flags & 0x8000) {
                result = &st->slot[i];
                st->slot[i].flags &= ~0x8000;
                break;
            }
        }
    }
    func_037c6ed4(s);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8878c
void ARM7i_ClearRates_02F8878C(void)
{
    u8* c = W.config;
    F16(c, 0x38) = 0;
    F16(c, 0x3a) = 0;
    F16(c, 0x30) = 0;
    F16(c, 0x32) = 0;
    F16(c, 0x3c) = 0;
    F16(c, 0x3e) = 0;
    F16(c, 0x34) = 0;
    F16(c, 0x36) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f887c0
void ARM7i_SetRateA_02F887C0(u16 value)
{
    u8* c = W.config;
    u16 v;
    if (value > 512) value = 512;
    F16(c, 0x30) = value;
    F16(c, 0x34) = value;
    v = value + 4;
    if (F16(c, 0x188) == 0) {
        F16(c, 0x3c) = v;
        F16(c, 0x38) = v;
    } else {
        F16(c, 0x3e) = v;
        F16(c, 0x3a) = v;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f88808
void ARM7i_SetRateB_02F88808(u16 value)
{
    u8* c = W.config;
    u16 v;
    if (value > 512) value = 512;
    F16(c, 0x36) = value;
    F16(c, 0x32) = value;
    v = value + 2;
    if (F16(c, 0x188) == 0) {
        F16(c, 0x3e) = v;
        F16(c, 0x3a) = v;
    } else {
        F16(c, 0x3c) = v;
        F16(c, 0x38) = v;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f88850
void ARM7i_SetRateC_02F88850(u32 value)
{
    u8* c = W.config;
    F16(c, 0x30) = value;
    if (F16(c, 0x188) == 0)
        F16(c, 0x38) = value + 4;
    else
        F16(c, 0x3a) = value + 4;
}
#endif

#if ARM7I_FUNCTION == 0x02f8887c
void ARM7i_SetRateD_02F8887C(u32 value)
{
    u8* c = W.config;
    F16(c, 0x32) = value;
    if (F16(c, 0x188) == 0)
        F16(c, 0x3a) = value + 2;
    else
        F16(c, 0x38) = value + 2;
}
#endif

#if ARM7I_FUNCTION == 0x02f888a8
int ARM7i_IsIdle_02F888A8(void)
{
    return W.w1590 == 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f8834c
struct ARM7iBssSource {
    void* data;       /* +0x00 */
    u16 length;       /* +0x04 */
    u16 pad06;
    u32 id;           /* +0x08 */
    u16 h0c;          /* +0x0c */
    u16 capA;         /* +0x0e */
    u16 pad10;
    u16 capB;         /* +0x12 */
    u16 capC;         /* +0x14 */
    u8 pad16[0x34 - 0x16];
    u16 h34;          /* +0x34 */
    u16 h36;          /* +0x36 */
};
struct ARM7iBssInfo {
    u16 h00;
    u8 b02, b03;
    u32 id;           /* +0x04 */
    u16 h08;
    u8 length;        /* +0x0a */
    u8 caps;          /* +0x0b */
    u16 h0c, h0e;
    u8 data[1];       /* +0x10 */
};
extern void func_037c7668(const void* src, void* dst, u32 size);
void ARM7i_FillInfo_02F8834C(struct ARM7iBssInfo* info, struct ARM7iBssSource* src)
{
    info->id = src->id;
    info->h08 = src->h0c;
    info->caps = (src->capC ? 4 : 0) | ((src->capA ? 1 : 0) | (src->capB ? 2 : 0));
    info->length = src->length;
    info->h00 = 1;
    info->b02 = 1;
    info->b03 = 0;
    info->h0c = src->h34;
    info->h0e = (src->capB != 0 && src->h36 >= 8) ? 8 : src->h36;
    if (info->length != 0)
        func_037c7668(src->data, info->data, (info->length + 1) & ~1);
}
#endif

#if ARM7I_FUNCTION == 0x02f8d2bc
struct ARM7iBssInfo;
struct ARM7iBssSource;
extern void ARM7i_FillInfo_02F8834C(struct ARM7iBssInfo* info, struct ARM7iBssSource* src);
extern u16* ARM7i_Request245_02F8A730(struct ARM7iRequest* req, u16 size, const void* src);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* message);
void ARM7I_02F8D2BC(u32* req)
{
    u32 buf[0x80];
    u32 info[0x20];
    u8* c = W.config;
    enum Reply { SUCCESS, FAILURE } status;
    u8 flags;
    u16* result;
    u16* msg;

    F32(c, 0xe8) = req[1];
    F16(c, 0xec) = req[2];
    F32(c, 0xf0) = req[3];
    F16(c, 0xf4) = req[4];
    flags = req[5];
    F16(c, 0xf6) = (flags & 1) != 0;
    F16(c, 0xfa) = (flags & 2) != 0;
    F16(c, 0xfc) = (flags & 4) != 0;
    F16(c, 0xfe) = (flags & 8) != 0;
    ARM7i_FillInfo_02F8834C((struct ARM7iBssInfo*)info, (struct ARM7iBssSource*)(c + 0xe8));
    result = ARM7i_Request245_02F8A730((struct ARM7iRequest*)buf, F16(c, 0xec) + 16, info);

    msg = func_037dd618();
    msg[0] = 0x18;
    status = result[2] == 0 ? SUCCESS : FAILURE;
    msg[1] = status;
    if (result[2]) {
        msg[2] = 0x245;
        msg[3] = result[2];
    }
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f88410
extern void func_037c7668(const void* src, void* dst, u32 size);
extern void func_037c7448(u32 value, void* dst, u32 size);
extern u16* func_02f8a39c(void* request);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* message);
int ARM7i_BuildRequest_02F88410(u32 command, u8* req)
{
    u8* c = W.config;
    u16* r;
    u16 status;
    func_037c7668(c + 0xe0, req + 0x10, 6);
    F16(req, 0x16) = 7;
    F16(req, 0x18) = F16(c, 0x1f4);
    F16(req, 0x1e) = F16(c, 0x1ec);
    F16(req, 0x1c) = F16(c, 0xe6);
    if (F32(c, 0x198) == 0) {
        F16(req, 0x20) = 0;
        F16(req, 0x22) = 0;
        func_037c7448(0, req + 0x24, 0x50);
        F16(req, 0x9e) = 0;
    } else {
        F16(req, 0x20) = F16(c, 0x196);
        F16(req, 0x22) = F16(c, 0xc4);
        func_037c7668(c + 0x19c, req + 0x24, 0x50);
        F16(req, 0x9e) = 1;
    }
    F16(req, 0x74) = 1;
    F16(req, 0x76) = 1;
    if (F16(c, 0xe6) == 1)
        F16(req, 0x78) = 0;
    else
        F16(req, 0x78) = 16;
    F16(req, 0x7a) = 10;
    if (command == 0x26) {
        func_037c7448(0, req + 0x7c, 0x20);
    } else {
        func_037c7448(0, req + 0x7c, 8);
        func_037c7448(0xffff, req + 0x84, 0x18);
    }
    F16(req, 0x9c) = F16(c, 0x1ee);
    r = func_02f8a39c(req);
    status = r[2];
    if (status == 0)
        return 1;
    r = func_037dd618();
    r[0] = command;
    r[1] = 1;
    r[2] = 0x200;
    r[3] = status;
    func_037dd5cc(r);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f881fc
extern void func_037c34c8(void);
void ARM7i_Call_02F881FC(void)
{
    func_037c34c8();
}
#endif

#if ARM7I_FUNCTION == 0x02f899c0
extern int func_037c6ec0(void);
extern void func_037c6ed4(int state);
extern void func_037c5db8(void* heapA, void* heapB, void* block);
void ARM7i_FreeBlock_02F899C0(void* block)
{
    int s = func_037c6ec0();
    func_037c5db8(W.heapA, W.heapB, block);
    func_037c6ed4(s);
}
#endif

#if ARM7I_FUNCTION == 0x02f89a0c
struct ARM7iSlot { u32 flags; u32 arg; };
extern struct ARM7iSlot* func_02f88724(void);
extern int func_037c5540(void* queue, void* message, int flags);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* message);
void ARM7i_PostEvent2D_02F89A0C(void)
{
    u8* c = W.config;
    struct ARM7iSlot* m = func_02f88724();
    int ok;
    if (m == 0) {
        ok = 0;
    } else {
        m->flags = 0x2d;
        m->arg = F16(c, 0x68);
        ok = func_037c5540(W.eventQueue, m, 0);
    }
    if (ok != 0) {
        F16(c, 0x66) = 1;
    } else {
        u16* e = func_037dd618();
        e[0] = 0x80;
        e[1] = 8;
        e[2] = 0x16;
        e[3] = 0x2d;
        func_037dd5cc(e);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f89a8c
extern int func_02f89aa0(u32 value);
int ARM7i_PostEvent2BShort_02F89A8C(u32 value)
{
    return func_02f89aa0((u16)value);
}
#endif

#if ARM7I_FUNCTION == 0x02f89aa0
struct ARM7iSlot { u32 flags; u32 arg; };
extern struct ARM7iSlot* func_02f88724(void);
extern int func_037c5540(void* queue, void* message, int flags);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* message);
void ARM7i_PostEvent2B_02F89AA0(u32 value)
{
    struct ARM7iSlot* m = func_02f88724();
    struct ARM7iWork* w = &W;
    int ok;
    if (m == 0) {
        ok = 0;
    } else {
        m->flags = 0x2b;
        m->arg = value;
        ok = func_037c5540(w->eventQueue, m, 0);
    }
    if (ok == 0 && w->state != 0) {
        u16* e = func_037dd618();
        e[0] = 0x80;
        e[1] = 8;
        e[2] = 0x16;
        e[3] = 0x2b;
        func_037dd5cc(e);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f89b20
extern u8* func_037c5ca4(void* heapA, void* heapB, u32 size);
extern void func_02f899c0(void* block);
extern int func_037c5540(void* queue, void* message, int flags);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* message);
void ARM7i_PostFreeBlock_02F89B20(void)
{
    struct ARM7iWork* w = &W;
    u8* m = func_037c5ca4(W.heapA, W.heapB, 0x40);
    int ok;
    if (m == 0) {
        ok = 0;
    } else {
        F16(m, 0xc) = 0x185;
        F16(m, 0xe) = 0;
        ok = func_037c5540(w->freeQueue, m, 0);
    }
    if (ok == 0) {
        if (m != 0)
            func_02f899c0(m);
        if (w->state != 0) {
            u16* e = func_037dd618();
            e[0] = 0x80;
            e[1] = 8;
            e[2] = 0x16;
            e[3] = 0x80;
            func_037dd5cc(e);
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f89bc4
extern void func_02f89bd0(void);
void ARM7i_Call_02F89BC4(void)
{
    func_02f89bd0();
}
#endif

#if ARM7I_FUNCTION == 0x02f89bd0
struct ARM7iSlot { u32 flags; u32 arg; };
extern struct ARM7iSlot* func_02f88724(void);
extern int func_037c5540(void* queue, void* message, int flags);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* message);
void ARM7i_PostEvent2C_02F89BD0(void)
{
    struct ARM7iWork* w;
    struct ARM7iSlot* m = func_02f88724();
    u8* c = W.config;
    int ok = 0;
    F16(c, 0x5e) = 0;
    F16(c, 0x60) = 0;
    F16(c, 0x88) = 0;
    w = &W;
    if (m != 0) {
        m->flags = 0x2c;
        ok = func_037c5540(w->eventQueue, m, 0);
    }
    if (ok == 0 && w->state != 0) {
        u16* e = func_037dd618();
        e[0] = 0x80;
        e[1] = 8;
        e[2] = 0x16;
        e[3] = 0x2c;
        func_037dd5cc(e);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f89c60
extern void func_037c65a8(void* object);
extern u8 data_037e5410[], data_037e53e4[];
void ARM7i_Pair_02F89C60(void)
{
    func_037c65a8(data_037e5410);
    func_037c65a8(data_037e53e4);
}
#endif

#if ARM7I_FUNCTION == 0x02f89c84
typedef void (*ARM7iEventHandler)(u16* message);
extern void func_037c55cc(void* queue, void* out, int flags);
extern void func_037c4e1c(void);
extern ARM7iEventHandler data_02fca6a0[];
void ARM7i_EventLoop_02F89C84(void)
{
    u8* c = W.config;
    struct ARM7iWork* w = &W;
    u16* msg;
    u32 cmd;
    for (;;) {
        func_037c55cc(w->eventQueue, &msg, 1);
        if (msg == 0) {
            func_037c4e1c();
            return;
        }
        cmd = *msg;
        if (cmd & 0x8000)
            cmd &= 0x7fff;
        if (cmd < 0x2e) {
            F32(c, 4) = 1;
            F16(c, 2) = cmd;
            data_02fca6a0[cmd](msg);
            F32(c, 4) = 0;
        }
        *msg = cmd | 0x8000;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f89d28
extern void* func_02f88208(struct ARM7iRequest* req);
u16* ARM7i_Request0_02F89D28(struct ARM7iRequest* req, u16 arg)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0;
    req->length = 1;
    req->data[0] = arg;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f89d74
extern void* func_02f88208(struct ARM7iRequest* req);
u16* ARM7i_Request1_02F89D74(struct ARM7iRequest* req, u16 a, u16 b, u16 c)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 1;
    req->length = 3;
    req->data[0] = a;
    req->data[1] = b;
    req->data[2] = c;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f89dcc
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request2_02F89DCC(struct ARM7iRequest* req, u32 size, const void* addr, u16 a3,
                             const void* s0, u16 s1, const void* s2, u16 s3)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 2;
    req->length = 0x1f;
    func_037c7460(addr, &req->data[0], 6);
    req->data[3] = a3;
    func_037c7460(s0, &req->data[4], 0x20);
    req->data[20] = s1;
    func_037c7460(s2, &req->data[21], 0x10);
    req->data[29] = s3;
    req->data[30] = 0;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = (size >> 1) - 0x2c;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f89e80
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request3_02F89E80(struct ARM7iRequest* req, u16 a, const void* src)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 3;
    req->length = 0x22;
    req->data[0] = a;
    req->data[1] = 0;
    func_037c7460(src, &req->data[2], 0x44);
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 5;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f89ef8
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request4_02F89EF8(struct ARM7iRequest* req, const void* addr, u16 a, u16 b)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 4;
    req->length = 5;
    func_037c7460(addr, &req->data[0], 6);
    req->data[3] = a;
    req->data[4] = b;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 6;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f89f78
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request5_02F89F78(struct ARM7iRequest* req, const void* addr, u16 a)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 5;
    req->length = 4;
    func_037c7460(addr, &req->data[0], 6);
    req->data[3] = a;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 4;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f89fec
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request6_02F89FEC(struct ARM7iRequest* req, const void* addr, u16 a, u16 b)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 6;
    req->length = 5;
    func_037c7460(addr, &req->data[0], 6);
    req->data[3] = a;
    req->data[4] = b;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 3;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a068
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request9_02F8A068(struct ARM7iRequest* req, u16 a, const void* key, u16 b,
                             u16 c, u16 d, u16 e, u16 f, u16 size, const void* body)
{
    u16* result;
    req->data[0] = a;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 9;
    req->length = (size + 1) / 2 + 23;
    func_037c7460(key, &req->data[1], 32);
    req->data[17] = b;
    req->data[18] = c;
    req->data[19] = d;
    req->data[20] = e;
    req->data[21] = f;
    req->data[22] = size;
    func_037c7460(body, &req->data[23], size);
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a128
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request10_02F8A128(struct ARM7iRequest* req, u16 a, u16 b, u16 c, const void* src)
{
    u16* result;
    req->data[1] = a;
    req->data[2] = b;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 10;
    req->length = 12;
    req->data[0] = 0;
    req->data[3] = c;
    func_037c7460(src, &req->data[4], 16);
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 0x12;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a1a8
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request100_02F8A1A8(struct ARM7iRequest* req, u16* info)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x100;
    req->length = 0x18;
    func_037c7460(info, &req->data[0], 0x30);
    info[1] = 0;
    info[2] = 0;
    info[4] = 0;
    info[5] = 0;
    info[6] = 0;
    info[8] = 0;
    info[9] = 0;
    info[10] = 0;
    info[11] = 0;
    info[18] = 0;
    info[19] = 0;
    info[20] = 0;
    info[21] = 0;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 2;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a250
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request101_02F8A250(struct ARM7iRequest* req, u16 a, u16 b, u32 c)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x101;
    req->length = 4;
    req->data[0] = a;
    req->data[1] = b;
    *(u32*)&req->data[2] = c;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a2b4
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request102_02F8A2B4(struct ARM7iRequest* req, u16 a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g, u16 h, u32 i)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x102;
    req->length = 10;
    req->data[0] = a;
    req->data[1] = b;
    req->data[2] = c;
    req->data[3] = d;
    req->data[4] = e;
    req->data[5] = f;
    req->data[6] = g;
    req->data[7] = h;
    *(u32*)&req->data[8] = i;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a348
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request104_02F8A348(struct ARM7iRequest* req, u16 a)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x104;
    req->length = 1;
    req->data[0] = a;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a39c
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request200_02F8A39C(struct ARM7iRequest* req)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x200;
    req->length = 0x48;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a3f0
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request207_02F8A3F0(struct ARM7iRequest* req, u16 a)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x207;
    req->length = 1;
    req->data[0] = a;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a448
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request20B_02F8A448(struct ARM7iRequest* req, u16 a)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x20b;
    req->length = 1;
    req->data[0] = a;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a4a0
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request20D_02F8A4A0(struct ARM7iRequest* req, const void* src)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x20d;
    req->length = 16;
    func_037c7460(src, &req->data[0], 32);
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a514
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request20E_02F8A514(struct ARM7iRequest* req, u16 a)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x20e;
    req->length = 1;
    req->data[0] = a;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a56c
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request211_02F8A56C(struct ARM7iRequest* req, u16 a, u16 b, u16 c)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x211;
    req->length = 3;
    req->data[0] = a;
    req->data[1] = b;
    req->data[2] = c;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a5d0
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request212_02F8A5D0(struct ARM7iRequest* req, u16 a)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x212;
    req->length = 1;
    req->data[0] = a;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a628
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request215_02F8A628(struct ARM7iRequest* req, u16 a)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x215;
    req->length = 1;
    req->data[0] = a;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a680
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request216_02F8A680(struct ARM7iRequest* req, u16 a)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x216;
    req->length = 1;
    req->data[0] = a;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a6d8
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request242_02F8A6D8(struct ARM7iRequest* req, u16 a)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x242;
    req->length = 1;
    req->data[0] = a;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a730
extern void* func_02f88208(struct ARM7iRequest* req);
extern void func_037c7460(const void* src, void* dst, u32 size);
u16* ARM7i_Request245_02F8A730(struct ARM7iRequest* req, u16 size, const void* src)
{
    u16* result;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->command = 0x245;
    req->length = (size + 1) / 2 + 1;
    req->data[0] = size;
    func_037c7460(src, &req->data[1], size);
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = 1;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a7b8
extern u16* func_02f8a8b4(struct ARM7iRequest* req, u16 command, u16 status);
u16* ARM7i_Request281_02F8A7B8(struct ARM7iRequest* req)
{
    return func_02f8a8b4(req, 0x281, 4);
}
#endif

#if ARM7I_FUNCTION == 0x02f8a7d0
extern u16* func_02f8a8b4(struct ARM7iRequest* req, u16 command, u16 status);
u16* ARM7i_Request283_02F8A7D0(struct ARM7iRequest* req)
{
    return func_02f8a8b4(req, 0x283, 3);
}
#endif

#if ARM7I_FUNCTION == 0x02f8a7e8
extern u16* func_02f8a8b4(struct ARM7iRequest* req, u16 command, u16 status);
u16* ARM7i_Request284_02F8A7E8(struct ARM7iRequest* req)
{
    return func_02f8a8b4(req, 0x284, 2);
}
#endif

#if ARM7I_FUNCTION == 0x02f8a7fc
extern u16* func_02f8a8b4(struct ARM7iRequest* req, u16 command, u16 status);
u16* ARM7i_Request301_02F8A7FC(struct ARM7iRequest* req)
{
    return func_02f8a8b4(req, 0x301, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02f8a814
extern u16* func_02f8a8b4(struct ARM7iRequest* req, u16 command, u16 status);
u16* ARM7i_Request302_02F8A814(struct ARM7iRequest* req)
{
    return func_02f8a8b4(req, 0x302, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02f8a82c
extern u16* func_02f8a8b4(struct ARM7iRequest* req, u16 command, u16 status);
u16* ARM7i_Request303_02F8A82C(struct ARM7iRequest* req)
{
    return func_02f8a8b4(req, 0x303, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02f8a844
extern u16* func_02f8a8b4(struct ARM7iRequest* req, u16 command, u16 status);
u16* ARM7i_Request304_02F8A844(struct ARM7iRequest* req)
{
    return func_02f8a8b4(req, 0x304, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02f8a858
extern u16* func_02f8a8b4(struct ARM7iRequest* req, u16 command, u16 status);
u16* ARM7i_Request305_02F8A858(struct ARM7iRequest* req)
{
    return func_02f8a8b4(req, 0x305, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02f8a870
extern u16* func_02f8a8b4(struct ARM7iRequest* req, u16 command, u16 status);
u16* ARM7i_Request306_02F8A870(struct ARM7iRequest* req)
{
    return func_02f8a8b4(req, 0x306, 9);
}
#endif

#if ARM7I_FUNCTION == 0x02f8a888
extern u16* func_02f8a8b4(struct ARM7iRequest* req, u16 command, u16 status);
u16* ARM7i_Request307_02F8A888(struct ARM7iRequest* req)
{
    return func_02f8a8b4(req, 0x307, 92);
}
#endif

#if ARM7I_FUNCTION == 0x02f8a8a0
extern u16* func_02f8a8b4(struct ARM7iRequest* req, u16 command, u16 status);
u16* ARM7i_Request308_02F8A8A0(struct ARM7iRequest* req)
{
    return func_02f8a8b4(req, 0x308, 2);
}
#endif

#if ARM7I_FUNCTION == 0x02f8a8b4
extern void* func_02f88208(struct ARM7iRequest* req);
u16* ARM7i_RequestEmpty_02F8A8B4(struct ARM7iRequest* req, u16 command, u16 status)
{
    u16* result;
    req->command = command;
    req->header[0] = 0;
    req->header[1] = 0;
    req->header[2] = 0;
    req->header[3] = 0;
    req->header[4] = 0;
    req->header[5] = 0;
    req->length = 0;
    result = (u16*)((u8*)req + req->length * 2 + 0x10);
    result[0] = req->command;
    result[1] = status;
    func_02f88208(req);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f8a8fc
struct ARM7iStartParams { u32 unused; u8* state; u8* config; u32 w0c; u32 w10; };
extern int func_02f9062c(void);
extern void func_02f8fb34(u32 value);
extern void func_02fcc650(int enable);
extern int func_02f8fde4(u16* a, u16* b);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* message);
void ARM7i_Start_02F8A8FC(struct ARM7iStartParams* params)
{
    struct ARM7iWork* w = &W;
    u16 a, b;
    u16* m;
    u8* st;
    if (func_02f9062c() != 0) {
        m = func_037dd618();
        m[0] = 0;
        m[1] = 3;
    } else {
        st = params->state;
        w->state = st;
        w->config = params->config;
        FPTR(st, 0) = params->config;
        F32(st, 8) = params->w0c;
        func_02f8fb34(params->w10);
        func_02fcc650(0);
        if (func_02f8fde4(&a, &b) == 0) {
            func_02fcc650(1);
            m = func_037dd618();
            m[0] = 0;
            m[1] = 1;
            m[2] = a;
            m[3] = b;
        } else {
            F16(FPTR(st, 0), 0) = 2;
            m = func_037dd618();
            m[0] = 0;
            m[1] = 0;
        }
    }
    func_037dd5cc(m);
}
#endif
