/* ARM7i partition 13 (build/agents/A7I_13.tsv), written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;

/* Field access at ROM-observed byte offsets. */
#define F8(p, off) (*(u8*)((u8*)(p) + (off)))
#define F16(p, off) (*(u16*)((u8*)(p) + (off)))
#define F32(p, off) (*(u32*)((u8*)(p) + (off)))
#define FP(p, off) (*(void**)((u8*)(p) + (off)))
#define FPTR(p, off) (*(u8**)((u8*)(p) + (off)))
#define REG32(a) (*(volatile u32*)(a))
#define REG16(a) (*(volatile u16*)(a))
#define IME (*(vu16*)0x04000208)
/* ARM7 shared-area pointer (fixed hardware-mapped address 0x0380fff4). */
#define SHARED_PTR (*(u8**)0x0380fff4)

static inline u16 SetIme(u16 value) { u16 old = IME; IME = value; return old; }

extern u8 data_02fd0d30[];
extern u8 data_02fd1d30[];
extern u8* data_02fdcd00;

#if ARM7I_FUNCTION == 0x02f931ec
extern u8 data_02fced30[];
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void func_02f90a38(u32 a);
extern u16* func_02f90940(void);
extern void func_02f909a4(u16* msg);
extern u8 data_02fd0fc8[];
void ARM7i_02F931EC(u8* a) {
    u8* work = data_02fced30;
    u16* msg;
    F32(FP(data_02fd0d30, 0x2d4), 0xa4) = F32(a, 4);
    func_037c5794(data_02fd0fc8);
    func_02f90a38(0xe);
    msg = func_02f90940();
    if (msg) {
        msg[0] = 0xe;
        msg[1] = 0;
        func_02f909a4(msg);
    }
    func_037c57e8(work + 0x2298);
}
#endif

#if ARM7I_FUNCTION == 0x02f94580
extern u32 func_037c6ec0(void);
extern void func_037c6ed4(u32 state);
extern int func_037c55cc(void* queue, u32* out, u32 flags);
extern u8 data_02fd2324[];
u32 ARM7i_02F94580(void) {
    u32 out = 0;
    u32 state = func_037c6ec0();
    if (func_037c55cc(data_02fd2324, &out, 0) == 0) {
        func_037c6ed4(state);
        return 0;
    }
    func_037c6ed4(state);
    return out;
}
#endif

#if ARM7I_FUNCTION == 0x02f9538c
u8 ARM7i_02F9538C(u16 freq) {
    if (freq == 2484) return 14;
    if (freq < 2484) return (freq - 2407) / 5;
    if (freq < 5000) return (freq - 2512) / 20 + 15;
    return (freq - 5000) / 5;
}
#endif

#if ARM7I_FUNCTION == 0x02f9546c
u16 ARM7i_02F9546C(u8* buf, u32 len) {
    u8* p = buf + 0xc;
    u8* end = buf + len;
    u16 count = 0;
    while (p[1] != 0 && p + p[1] + 2 <= end) {
        p += p[1] + 2;
        count++;
    }
    return count;
}
#endif

#if ARM7I_FUNCTION == 0x02f95f78
extern void func_037c7460(void* dst, void* src, u32 size);
int ARM7i_02F95F78(u8* dst) {
    u8* src = (u8*)0x04805f80;
    func_037c7460(dst, src, 0x14);
    func_037c7460(dst + 0x14, src + 0x20, 0x14);
    func_037c7460(dst + 0x28, src + 0x40, 0x14);
    func_037c7460(dst + 0x3c, src + 0x60, 0x14);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb4180
extern u8 data_02fd410c[];
typedef u32 (*ARM7iNextFn)(void* volume, u32 cluster);
u32 ARM7i_ChainBytes_02FB4180(u32 cluster)
{
    int count = 0;
    if (cluster < 2 || cluster > F32(FPTR(data_02fd410c, 12), 0x38))
        cluster = 0;
    while (cluster != 0 && cluster != 0xffffffff) {
        count++;
        cluster = (*(ARM7iNextFn*)(FPTR(FPTR(data_02fd410c, 12), 0x570) + 4))(FPTR(data_02fd410c, 12), cluster);
    }
    return (count * F8(FPTR(data_02fd410c, 12), 0x58)) << 9;
}
#endif

#if ARM7I_FUNCTION == 0x02fb5394
extern void func_037c7668(const void* src, void* dst, u32 size);
void ARM7i_Copy_02FB5394(void* dst, const void* src, u32 size)
{
    func_037c7668(src, dst, size);
}
#endif

#if ARM7I_FUNCTION == 0x02fb54a8
extern int func_02fb5404(u8* path);
extern int func_02fbc644(void);
extern int func_02fbe514(int drive);
u8* ARM7i_SplitDrive_02FB54A8(int* out, u8* path)
{
    int drive = func_02fb5404(path);
    if (drive == -2) {
        drive = func_02fbc644();
        if (func_02fbe514(drive) == 0)
            return 0;
    } else {
        if (drive == -1)
            return 0;
        if (func_02fbe514(drive) == 0)
            return 0;
        path += 4;
    }
    *out = drive;
    return path;
}
#endif

#if ARM7I_FUNCTION == 0x02fb65c4
extern u8* data_02fdcd00;
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern void func_02fb95e0(void* p);
void ARM7i_Release_02FB65C4(u32* p)
{
    void* q;
    func_02fbc81c(FPTR(data_02fdcd00, 0x358));
    p[6] = 1;
    q = (void*)p[0];
    func_02fbc828(FPTR(data_02fdcd00, 0x358));
    if (q != 0)
        func_02fb95e0(q);
}
#endif

#if ARM7I_FUNCTION == 0x02fb6748
extern int func_02fb6610(void* p, int mode);
int ARM7i_Mode2_02FB6748(void* p)
{
    return func_02fb6610(p, 2);
}
#endif

#if ARM7I_FUNCTION == 0x02fb69e0
extern int func_02fb68bc(void* p, int a, int b, int c);
int ARM7i_Invalidate_02FB69E0(void** p, u32 start, u32 size, int keep)
{
    u8* q = FPTR(*p, 4);
    u8* r = FPTR(q, 0x2c);
    if (r != 0) {
        u32 v = F32(r, 0x18);
        if (v >= start && v < start + size) {
            if (keep == 0)
                F32(q, 0x30) = 0;
            return func_02fb68bc(p, 0, size, keep);
        }
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb6b28
extern u8* data_02fdcd00;
extern void* func_02fb288c(int index);
extern void func_02fb2910(int index);
extern void func_02fbc828(void* lock);
void ARM7i_Unlock_02FB6B28(int index)
{
    void* p = func_02fb288c(index);
    if (p != 0 && F32(p, 4) != 0)
        func_02fb2910(index);
    func_02fbc828(FPTR(FPTR(data_02fdcd00 + index * 4, 0x2e4), 0x4d4));
}
#endif

#if ARM7I_FUNCTION == 0x02fb7484
extern int func_030435c8(u8* s, int c);
u8* ARM7i_CopyElement_02FB7484(u8* dst, int unused, u8* src)
{
    if (src == 0)
        return 0;
    while (src[0] != 0 || src[1] != 0) {
        if (func_030435c8(src, '\\') != 0) {
            src += 2;
            break;
        }
        dst[0] = src[0];
        dst[1] = src[1];
        src += 2;
        dst += 2;
    }
    dst[0] = 0;
    dst[1] = 0;
    return src;
}
#endif

#if ARM7I_FUNCTION == 0x02fb80e4
extern int func_02fb79bc(void* a, void* b, int c);
int ARM7i_Call79BC_02FB80E4(void** p, int c)
{
    u8* q = p[1];
    if (F32(q, 0x4c) != 0)
        return func_02fb79bc(p[0], q + 0x4c, c) != 0 ? 1 : 0;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb92f4
extern u8* data_02fdcd00;
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
void ARM7i_Link_02FB92F4(u8* node, u32 a, u32 b, u32 c)
{
    u8* head;
    func_02fbc81c(FPTR(data_02fdcd00, 0x358));
    F32(node, 0x34) = a;
    F32(node, 0x38) = b;
    F32(node, 0x3c) = c;
    F32(node, 0x24) = 1;
    head = FPTR(data_02fdcd00, 0x2d8);
    if (head != 0)
        FPTR(head, 0x44) = node;
    FPTR(node, 0x44) = 0;
    FPTR(node, 0x40) = FPTR(data_02fdcd00, 0x2d8);
    FPTR(data_02fdcd00, 0x2d8) = node;
    func_02fbc828(FPTR(data_02fdcd00, 0x358));
}
#endif

#if ARM7I_FUNCTION == 0x02fb9cd4
struct ARM7iKeyValue { int key; int value; };
int ARM7i_Lookup_02FB9CD4(struct ARM7iKeyValue* table, int key)
{
    while (table->key != 0) {
        if (table->key == key)
            break;
        table++;
    }
    return table->value;
}
#endif

#if ARM7I_FUNCTION == 0x02fbbbc4
extern int func_02fbbbf0(u8* a, u32 b, u32 mask);
int ARM7i_Func_02FBBBC4(u8* a, u32 b)
{
    if (F32(a, 0x28) == 8)
        return func_02fbbbf0(a, b, 0x0fffffff);
    else
        return func_02fbbbf0(a, b, 0xffff);
}
#endif

#if ARM7I_FUNCTION == 0x02fbc388
extern int func_02fbc220(void* x);
extern int func_02fbc2b4(void* x);
int ARM7i_Func_02FBC388(void* x)
{
    return func_02fbc220(x) && func_02fbc2b4(x);
}
#endif

#if ARM7I_FUNCTION == 0x02fbc834
extern u32 data_037fc5ac[];
u32 ARM7i_GetWord_02FBC834(void) { return data_037fc5ac[1]; }
#endif

#if ARM7I_FUNCTION == 0x02fc1060
extern void func_037c355c(void);
void ARM7i_TailCall_02FC1060(void) { func_037c355c(); }
#endif

#if ARM7I_FUNCTION == 0x02fc31d0
extern u32 data_02fdd2b0;
extern u8 data_02fdd324[];
void func_02fc4aec(u32 bits);
void func_037c5540(void* entry, void (*callback)(void), void* arg);
void ARM7i_Start_02FC31D0(void) {
    data_02fdd2b0 = 1;
    func_02fc4aec(0x80);
    func_037c5540(data_02fdd324, 0, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fc3b88
void func_02fc2f8c(vu16* reg, u16 value);
void func_02fc2f28(vu16* reg, u16 mask);
void ARM7i_Init481C_02FC3B88(void) {
    vu16* reg = (vu16*)0x0400481c;
    func_02fc2f8c(reg, 0x18);
    func_02fc2f28(reg + 2, 0xffe7);
}
#endif

#if ARM7I_FUNCTION == 0x02fc4ab8
void func_02fc2edc(vu16* reg, u16 bits);
void func_03043bb4(vu16* reg, u16 value);
void ARM7i_Set4808_02FC4AB8(u32 value) {
    vu16* reg = (vu16*)0x04004808;
    func_02fc2edc(reg, 0x100);
    func_03043bb4(reg + 1, value);
}
#endif

#if ARM7I_FUNCTION == 0x02fc6d98
struct Entry54 { u8 b0; u8 kind:3; u8 rest:5; u8 pad[0x52]; };
extern u8 data_02fe4a14[];
void func_02fc2ff8(void);
struct Entry54* func_02fc6b74(void);
void ARM7i_Check_02FC6D98(s32 index) {
    F32(data_02fe4a14, 8) = 0;
    func_02fc2ff8();
    if (func_02fc6b74()[index].kind == 0) F32(data_02fe4a14, 0) = 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fc7054
struct Node { u32 low:25; u32 type:4; u32 high:3; };
struct Node* func_02fc68f0(s32 id);
s32 func_02fc6f58(u32 type, s32 arg, s32* error);
struct Node* ARM7i_Find_02FC7054(s32 id, s32 arg, s32* error) {
    struct Node* node = func_02fc68f0(id);
    if (node == 0) *error = 5;
    else if (func_02fc6f58(node->type, arg, error) == 0) node = 0;
    return node;
}
#endif

#if ARM7I_FUNCTION == 0x02fcd388
extern u8 data_02fe7e14[];
extern void func_02fcd6fc(void* queue);
void ARM7i_02FCD388(int a, int b, int c)
{
    if (c == 0)
        func_02fcd6fc(data_02fe7e14);
}
#endif

#if ARM7I_FUNCTION == 0x03040c10
struct ARM7iCallback { u8 pad[0x20]; int value; u8 pad24[4]; void (*fn)(void* arg, void* self); void* arg; };
int ARM7i_03040C10(struct ARM7iCallback* cb, int value)
{
    cb->value = value;
    cb->fn(cb->arg, cb);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x0304179c
extern void func_03041668(void* p);
int ARM7i_0304179C(void* unused, void* p)
{
    func_03041668(p);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b034
extern int func_02f95d80(u16 id);
int ARM7i_02F9B034(u8* req, u16* reply)
{
    reply[1] = 1;
    return func_02f95d80(F16(req, 0x10));
}
#endif

#if ARM7I_FUNCTION == 0x02f9b10c
extern int func_02f95f54(u16 id);
int ARM7i_02F9B10C(u8* req, u16* reply)
{
    reply[1] = 1;
    return func_02f95f54(F16(req, 0x10));
}
#endif

#if ARM7I_FUNCTION == 0x02f9791c
extern int func_037c67bc(void* p);
int ARM7i_02F9791C(void)
{
    return func_037c67bc(SHARED_PTR + 0x60c);
}
#endif

#if ARM7I_FUNCTION == 0x02f98e98
int ARM7i_02F98E98(int bit)
{
    return (F16(SHARED_PTR, 0x534) >> bit) & 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b514
extern int func_02f964f8(u16 id, u8* data);
int ARM7i_02F9B514(u8* req, u16* reply)
{
    reply[1] = 1;
    return func_02f964f8(F16(req, 0x10), req + 0x12);
}
#endif

#if ARM7I_FUNCTION == 0x02f8d424
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8D424(void)
{
    u16* msg = func_037dd618();
    msg[0] = 26;
    msg[1] = 4;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f96f94
void ARM7i_02F96F94(void)
{
    REG16(0x04808028) = F16(SHARED_PTR, 0x3ae);
}
#endif

#if ARM7I_FUNCTION == 0x02f9b888
int ARM7i_02F9B888(u8* req, u16* reply)
{
    reply[1] = 2;
    reply[3] = F16(SHARED_PTR, 0x336);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9dfbc
void ARM7i_02F9DFBC(void)
{
    u8* s = SHARED_PTR;
    REG16(0x04808080) = 0;
    F16(s, 0x4a4) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb29dc
struct Fat { u8 pad[0x30]; u32 base; u8 pad2[0x28]; u32 shift; u8 pad3[8]; u32 limit; };
u32 ARM7i_02FB29DC(struct Fat* p, u32 n)
{
    u32 a;
    if (n < 2) return 0;
    a = (n - 2) << p->shift;
    a += p->base;
    if (a >= p->limit) return 0;
    return a;
}
#endif

#if ARM7I_FUNCTION == 0x02fb2288
int ARM7i_02FB2288(u16 x)
{
    int n = 0;
    if (x <= 1)
        return 0;
    while (x != 0) {
        n++;
        x >>= 1;
    }
    return n - 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f8ced4
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8CED4(u16 a, u16 b)
{
    u16* msg = func_037dd618();
    msg[0] = 16;
    msg[1] = 1;
    msg[2] = a;
    msg[3] = b;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f97c78
u16 ARM7i_02F97C78(void)
{
    u8* s = SHARED_PTR;
    u16* q = (u16*)(s + 0x5f4);
    q[2] = q[2] * F16(s, 0x5f4) + q[1];
    return q[2];
}
#endif

#if ARM7I_FUNCTION == 0x02f8c190
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8C190(u16 a, u16 b, u16 c)
{
    u16* msg = func_037dd618();
    msg[0] = 12;
    msg[1] = 1;
    msg[2] = a;
    msg[3] = b;
    msg[7] = c;
    func_037dd5cc(msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f9b534
extern int func_02f96608(u16 id);
int ARM7i_02F9B534(u8* req, u16* reply)
{
    reply[1] = 1;
    if (F16(SHARED_PTR, 0x32e) != 1)
        return 11;
    return func_02f96608(F16(req, 0x10));
}
#endif

#if ARM7I_FUNCTION == 0x03040000
void ARM7i_03040000(u8* table, u8* obj)
{
    u8* e = table + F32(obj, 0x1c) * 0x70;
    F32(obj, 0x10) += 6;
    F32(obj, 0x28) = 0;
    ((void (*)(u32, u8*))F32(e, 0x50))(F32(e, 0x4c), obj);
}
#endif

#if ARM7I_FUNCTION == 0x02f9b47c
extern int func_02f96400(u16 id);
int ARM7i_02F9B47C(u8* req, u16* reply)
{
    int result = 1;
    reply[1] = 1;
    if (F16(SHARED_PTR, 0x34c) >= 16)
        result = func_02f96400(F16(req, 0x10));
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f9bd7c
extern void func_037c133c(int a);
int ARM7i_02F9BD7C(u8* req, u16* reply)
{
    u16 state;
    reply[1] = 1;
    state = F16(SHARED_PTR, 0x34c);
    if (state == 0 || state == 16) {
        func_037c133c(0);
        return 0;
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fc8874
struct Entry8874 { u32 lo : 25; u32 kind : 4; u32 hi : 3; u32 arg; };
extern struct Entry8874* func_02fc6ff4(u32 id, int mode, void* owner);
extern u32 func_02fb4c30(u32 arg);
extern void func_02fc70a0(u32 a, u32 b, int c, void* d);
void ARM7i_02FC8874(u8* p)
{
    struct Entry8874* e = func_02fc6ff4(F32(p, 0x10), 2, p + 4);
    if (e != 0)
        func_02fc70a0(func_02fb4c30(e->arg), e->kind, 5, p + 4);
}
#endif

#if ARM7I_FUNCTION == 0x02f97de8
extern void func_02f97dac(void);
extern void func_02f9cf68(u32 a, u32 b);
void ARM7i_02F97DE8(u16* p)
{
    if (p[0] != 0) {
        func_02f97dac();
        func_02f9cf68(F32(p, 8), F32(p, 12) - 16);
        F16(SHARED_PTR, 0x3fc)++;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb28c0
extern u32* func_02fb288c(int index);
extern void func_02fbc81c(void* mutex);
extern void func_02fbc828(void* mutex);
u32* ARM7i_02FB28C0(int index)
{
    u32* entry = func_02fb288c(index);
    u32* result = 0;
    func_02fbc81c(FP(data_02fdcd00, 0x358));
    if (entry != 0 && *entry != 0)
        result = entry;
    func_02fbc828(FP(data_02fdcd00, 0x358));
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f9bf8c
extern void func_02f970a4(void);
extern void func_037c74c8(const void* src, void* dst, u32 size);
int ARM7i_02F9BF8C(u8* req, u16* reply)
{
    if (F16(SHARED_PTR, 0x34c) == 0)
        return 1;
    reply[1] = 0x5c;
    func_02f970a4();
    func_037c74c8(SHARED_PTR + 0x540, reply + 4, 0xb4);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb1658
extern u32 data_030440b0;
extern int func_02fab0e0(u32 ctx, u32 a, u32 b, u32 c, int d, u32* out);
extern int func_02fb158c(u32 handle);
int ARM7i_02FB1658(u32 a, u32 b, u32 c)
{
    u32 handle;
    int result = func_02fab0e0(data_030440b0, a, b, c, 0, &handle);
    if (result >= 0)
        result = func_02fb158c(handle);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fc80bc
extern void* func_02fc7764(void* list, u32* out, int mode, void* owner);
extern void func_02fc6d10(u32 handle, int flag);
extern u32 func_02fbc97c(void* entry);
extern void func_02fc70a0(u32 a, u32 b, int c, void* d);
extern void func_02fc6d98(u32 handle);
void ARM7i_02FC80BC(u8* p)
{
    u32 handle;
    void* entry = func_02fc7764(p + 0x10, &handle, 2, p);
    if (entry != 0) {
        func_02fc6d10(handle, 0);
        func_02fc70a0(func_02fbc97c(entry), handle, 1, p + 4);
        func_02fc6d98(handle);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02faee98
extern u32 data_02fcb904[];
extern int func_02faee28(int a, int index);
int ARM7i_02FAEE98(int a, u32 key)
{
    s8 i = -1;
    if (key != (u32)-1) {
        for (i = 0;; i++) {
            if (data_02fcb904[i] == 0)
                return 14;
            if (key == data_02fcb904[i])
                break;
        }
    }
    if (func_02faee28(a, i) != 1)
        return 14;
    return i;
}
#endif

#if ARM7I_FUNCTION == 0x02fc3d0c
extern u8* data_02fcc1cc;
extern void func_03043bb4(u32 reg, u32 value);
extern void func_02fc3bb8(int reg);
u16 ARM7i_02FC3D0C(int enable)
{
    if (enable)
        func_03043bb4(0x04004804, 1);
    else
        func_03043bb4(0x04004804, 0);
    func_03043bb4(0x04004806, 0);
    func_02fc3bb8(0x6a);
    return F32(data_02fcc1cc, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02fc07c0
extern u8 data_02fdd468[]; extern u8 data_02fdd424[]; extern u8* data_02fcc1cc;
void ARM7i_02FC07C0(u32 kind, u32* a, u32* b)
{
    u8* p;
    switch (kind) {
    case 0x400:
        p = data_02fdd468;
        break;
    case 0x401:
        p = data_02fdd424;
        break;
    default:
        p = data_02fcc1cc;
        break;
    }
    *a = F32(p, 0x34);
    *b = F32(p, 0x38) & 0xf9ff0008;
}
#endif

#if ARM7I_FUNCTION == 0x02fc6b10
extern u8 data_02fcc218[];
extern int func_037c7798(const void* a, const void* b, u32 size);
int ARM7i_02FC6B10(s8* name)
{
    int result = 0;
    if (func_037c7798(name, data_02fcc218, 5) == 0) {
        int ok = 1;
        if (name[5] != 0) {
            if (name[5] < '0' || name[5] > '9' || name[6] != 0)
                ok = 0;
        }
        if (ok)
            result = 1;
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f9eda8
extern void* func_037c0c10(void* node);
extern int func_02f9736c(void* a, u32 key);
int ARM7i_02F9EDA8(u32 key, u16 id)
{
    u8* node = FPTR(SHARED_PTR, 0x1a0);
    while (node != (u8*)-1) {
        if (F16(node, 0x24) == id && func_02f9736c(node + 0x28, key) != 0)
            return 1;
        node = func_037c0c10(node);
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc03e4
extern u32* func_02fb288c(int index);
extern void func_02fbc81c(void* mutex);
extern void func_02fbc828(void* mutex);
u32 ARM7i_02FC03E4(int index)
{
    u32 result = 0;
    u32* entry;
    func_02fbc81c(FP(((u8**)(data_02fdcd00 + 0x2e4))[index], 0x4d4));
    entry = func_02fb288c(index);
    if (entry != 0 && (F32(entry, 0x4b0) & 1))
        result = entry[0];
    func_02fbc828(FP(((u8**)(data_02fdcd00 + 0x2e4))[index], 0x4d4));
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02f98a6c
extern int func_037c43d4(u32 mask); extern void func_037c4364(int state); extern void func_02f99054(u16 id);
void ARM7i_02F98A6C(u16* req)
{
    int state;
    u16 id;
    u8* e;
    id = req[1];
    e = FPTR(SHARED_PTR, 0x31c) + id * 28;
    state = func_037c43d4(0x1000000);
    if (F16(SHARED_PTR, 0x350) == 1 && F16(e, 0x16) == 1)
        func_02f99054(id);
    F16(e, 0x16)--;
    func_037c4364(state);
}
#endif

#if ARM7I_FUNCTION == 0x02fbe0c8
extern void* func_02fbe038(u8* p, u32 id);
extern void func_02fbe06c(u8* p, void* entry);
void ARM7i_02FBE0C8(u8* p)
{
    int i;
    for (i = 0; i < (int)F32(p, 0x2c); i++) {
        u32 v = ((u32*)FPTR(p, 0x34))[i];
        if (v != 0 && (v & 0xc0000000) == 0x80000000) {
            void* entry = func_02fbe038(p, v & ~0xf0000000);
            if (entry != 0)
                func_02fbe06c(p, entry);
            ((u32*)FPTR(p, 0x34))[i] = v | 0x40000000;
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f9acf8
extern u8* func_037c0a00(void* pool, int size);
extern void func_037c0ed8(void* pool, void* msg);
extern void func_02f97f2c(int reason);
extern void func_02f96fdc(void* dst, u32 arg);
int ARM7i_02F9ACF8(u32 arg)
{
    u8* msg = func_037c0a00(SHARED_PTR + 0x188, 22);
    if (msg == 0) {
        func_02f97f2c(1);
        return 0;
    }
    F16(msg, 12) = 0x8b;
    F16(msg, 14) = 3;
    func_02f96fdc(msg + 16, arg);
    func_037c0ed8(SHARED_PTR + 0x188, msg);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb1158
extern u8 data_030463b8[]; extern u8 data_030463e0[]; extern u8 data_03046460[]; extern void func_037c5540(void* a, int b, int c); extern int func_037c4f4c(void* a); extern void func_037c513c(int ms);
void ARM7i_02FB1158(void)
{
    data_030463b8[0] = 1;
    func_037c5540(data_030463e0, 0x21, 0);
    for (;;) {
        if (func_037c4f4c(data_03046460) == 1)
            break;
        func_037c513c(10);
    }
    F32(data_030463b8, 12) = 0;
    F32(data_030463b8, 8) = 0;
    F32(data_030463b8, 0x4c) = 0;
    F32(data_030463b8, 0x48) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc384c
extern u8 data_02fe15f4[];
extern u32 data_02fdd2d4;
extern u32 data_037fc4bc;
extern u32 data_037fc4b4;
extern void func_037c70d4(void);
extern void func_02fc21e0(int ticks);
void ARM7i_02FC384C(void)
{
    if (F32(data_02fe15f4, 4) == 0)
        func_037c70d4();
    ((void (*)(void))F32(data_02fe15f4, 4))();
    func_02fc21e0(4000);
    if (!(data_02fdd2d4 & 0x40))
        data_037fc4b4 += data_037fc4bc & ~1;
}
#endif

#if ARM7I_FUNCTION == 0x02fc35f0
extern u32 data_037fc4b4;
extern u32 data_037fc4bc;
extern u32 data_037fc4b8;
extern u8 data_02fdd324[];
extern void func_02fc30e8(void);
extern void func_02fc2f8c(void* reg, u32 value);
extern void func_037c7498(void* dst, u32 src, u32 size);
extern int func_037c5540(void* queue, void* message, int flags);
void ARM7i_02FC35F0(void)
{
    func_02fc2f8c((void*)0x0400481e, 0x100);
    func_037c7498((void*)0x04004830, data_037fc4b4, data_037fc4bc);
    if (--data_037fc4b8 == 0) {
        data_037fc4b8 = 0;
        func_037c5540(data_02fdd324, (void*)func_02fc30e8, 0);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f97a24
typedef unsigned long long u64;
extern void func_037c67bc(void* alarm);
extern void func_037c66d8(void* alarm, u64 ticks, u32 arg, int flags);
void ARM7i_02F97A24(u32 ms, u32 arg)
{
    func_037c67bc(SHARED_PTR + 0x638);
    func_037c66d8(SHARED_PTR + 0x638, (((u64)ms * 0x82ea) >> 6) / 1000, arg, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fc44b4
extern u8* data_02fcc1cc;
extern void func_02fc4b50(void);
extern void func_02fc2f28(void* reg, u32 value);
extern void func_03043bb4(void* reg, u32 value);
extern void func_03043be0(int reg);
extern void func_02fc49bc(u32 a, int b, int c);
u16 ARM7i_02FC44B4(void)
{
    func_02fc4b50();
    func_02fc2f28((void*)0x04004822, 0xfeff);
    func_03043bb4((void*)0x04004804, 0);
    func_03043bb4((void*)0x04004806, 0);
    func_03043be0(0x4d);
    func_02fc49bc(0xf9ff0008, 0, 0);
    return F32(data_02fcc1cc, 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02f953f0
extern u8* func_02f954b0(u32 id, u16 len, u8* buf); extern void func_037c75d4(void* dst, u32 value, u32 size); extern void func_037c7668(const void* src, void* dst, u32 size);
int ARM7i_02F953F0(u8* buf, u32 len, u16* outLen, u8* out)
{
    u8* e = func_02f954b0(0, len, buf);
    if (e != 0) {
        func_037c75d4(out, 0, 0x20);
        if (e[1] > 0x20) {
            *outLen = 0;
            return 0;
        }
        func_037c7668(e + 2, out, e[1]);
        *outLen = e[1];
        return 1;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f97f74
extern u8* func_037c0a00(void* pool, int size);
extern void func_037c0ed8(void* pool, void* msg);
extern int func_037c43d4(u32 mask);
extern void func_037c4364(int state);
void ARM7i_02F97F74(void)
{
    u8* s = SHARED_PTR;
    u8* q = s + 0x344;
    u8* msg;
    int state;
    if (F16(q, 0xb0) == 0)
        return;
    msg = func_037c0a00(s + 0x188, 18);
    if (msg == 0)
        return;
    F16(msg, 12) = 0x186;
    F16(msg, 14) = 1;
    state = func_037c43d4(0x1000000);
    F16(msg, 16) = F16(q, 0xb0);
    F16(q, 0xb0) = 0;
    func_037c4364(state);
    func_037c0ed8(SHARED_PTR + 0x188, msg);
}
#endif

#if ARM7I_FUNCTION == 0x02f92190
extern int func_037c7798(const void* a, const void* b, u32 size);
u8* ARM7i_02F92190(u16* frame, u32 id, const void* oui)
{
    u8* ie = (u8*)frame + 0x40;
    u8* end = ie + frame[0] - 0x40;
    if (id != 0xdd)
        return 0;
    while (ie + ie[1] + 2 <= end) {
        if (ie[0] == id && func_037c7798(ie + 2, oui, 4) == 0)
            return ie;
        ie += ie[1] + 2;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc6a8c
int ARM7i_02FC6A8C(const s8* a, const s8* b, int n)
{
    int i;
    int diff = 0;
    for (i = 0; i < n; i++) {
        int ca = a[i];
        int cb = b[i];
        ca += (ca >= 'a' && ca <= 'z') ? -32 : 0;
        cb += (cb >= 'a' && cb <= 'z') ? -32 : 0;
        diff = ca - cb;
        if (diff != 0 || ca == 0)
            break;
    }
    return diff;
}
#endif

#if ARM7I_FUNCTION == 0x02fabd68
extern void func_02fae6ec(u32 ctx, u8 index, int a, u32 flags, u8 b, int c, u8* name, int d, int e);
void ARM7i_02FABD68(u8* p)
{
    u8 i;
    for (i = 0; i <= 3; i++) {
        u8 v = p[0xbd + i * 66];
        if (v != 0) {
            u32 flags = 1;
            if (i == p[0xbb])
                flags |= 2;
            func_02fae6ec(F32(p, 0), i, 2, flags, v, 0, p + 0xbe + i * 66, 3, 0);
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc3208
extern u32 data_02fdd2cc;
extern u16 data_02fcc1c4;
extern u16 data_02fcc1c6;
extern u32 data_02fdd2a8;
extern void func_02fc4940(void);
extern void func_037ddcb0(void);
extern void func_02fcc688(void);
extern void func_02fc4848(void);
extern void func_02fc49bc(u32 a, int b, int c);
void ARM7i_02FC3208(int restart)
{
    data_02fdd2cc = 1;
    func_02fc4940();
    if (data_02fcc1c4 != 0xff)
        func_037ddcb0();
    if (data_02fcc1c6 != 0xff)
        func_037ddcb0();
    if (data_02fdd2a8 != 0)
        func_02fcc688();
    if (restart) {
        func_02fc4848();
        func_02fc49bc(0xf9ff0008, 0, 1);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02faecac
extern void* func_03041430(int size);
extern void func_03041614(void* buf, int size);
extern u8* func_0304177c(void* buf);
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern int func_03042624(u32 ctx, void* buf, int type, int flags);
int ARM7i_02FAECAC(u32 ctx, u8 id, u32 kind, u32 level, u16 value)
{
    void* buf;
    u8* p;
    if ((kind != 0 && kind != 4) || level > 15)
        return 14;
    buf = func_03041430(4);
    if (buf == 0)
        return 2;
    func_03041614(buf, 4);
    p = func_0304177c(buf);
    func_037c75d4(p, 0, 4);
    p[0] = id;
    p[1] = kind | (level << 4);
    F16(p, 2) = value;
    return func_03042624(ctx, buf, 0x48, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02f9ec70
extern int func_02f9e438(u32 a, u16 b); extern u8* func_037c0a00(void* pool, int size); extern void func_02f97f2c(int reason); extern void func_02f9ed5c(void* dst, u32 a);
u8* ARM7i_02F9EC70(u32 a, u16 b, int check)
{
    u8* msg;
    if (check && func_02f9e438(a, b) == 0)
        return 0;
    msg = func_037c0a00(SHARED_PTR + 0x188, 0x36);
    if (msg == 0) {
        func_02f97f2c(2);
        return msg;
    }
    F16(msg, 12) = 0xffff;
    func_02f9ed5c(msg + 16, a);
    F16(msg, 0x3c) = b;
    F16(msg, 0x16) = 2;
    F16(msg, 0x22) = F16(msg, 0x16) + 28;
    F16(msg, 0x24) = 0xc0;
    return msg + 16;
}
#endif

#if ARM7I_FUNCTION == 0x02fadc4c
extern u8 data_03043d78[];
extern int func_02fb1a10(u32 ctx, int type, void* out, int size);
extern int func_03042af8(u32 ctx, u32 key, void* value, int size);
int ARM7i_02FADC4C(u32 ctx, u32 enable, u32 extra)
{
    u32 info[4];
    int result = func_02fb1a10(ctx, 1, info, 16);
    if (result != 0)
        return result;
    if (extra != 0)
        info[1] |= extra << 16;
    result = func_03042af8(ctx, F32(data_03043d78, 12) + 0x6c, &info[1], 4);
    if (result != 0)
        return result;
    if (enable != 0)
        result = func_03042af8(ctx, F32(data_03043d78, 12) + 0x74, &enable, 4);
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fa2e34
extern u8* data_02fcbba0;
extern void func_037c5518(void* a, void* b, int c);
extern u32* func_02fa2150(int size);
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern void func_02fa24c4(void);
extern void func_02fa25d8(void);
extern void func_02f90c18(int id, void* param);
extern void func_02fa34c0(int type, void* callback, u32 id, void* entry);
u32* ARM7i_02FA2E34(u32 id)
{
    struct { u32 arg; void* callback; u32 pad; } param;
    u32* entry;
    func_037c5518(data_02fcbba0 + 0x2078, data_02fcbba0 + 0x2098, 1);
    entry = func_02fa2150(12);
    if (entry == 0)
        return 0;
    func_037c75d4(entry, 0, 12);
    entry[0] = id;
    param.callback = (void*)func_02fa24c4;
    func_02f90c18(28, &param);
    func_02fa34c0(2, (void*)func_02fa25d8, id, entry);
    F32(data_02fcbba0, 0x209c) = 10;
    return entry;
}
#endif

#if ARM7I_FUNCTION == 0x02fb70e4
extern u8* func_02fb288c(u32 index);
extern int func_02fb6cc4(u8* drive, int raw);
extern int func_02fb6e84(u8* drive);
typedef int (*IoFunc)(u32 index, u32 sector, u32 count, void* buf, int flags);
int ARM7i_02FB70E4(u32 index, u32 sector, u32 count, void* buf, int raw)
{
    u8* drive = func_02fb288c(index);
    if ((F32(drive, 0x4b0) & 2) && raw == 0)
        sector += F32(drive, 0x8c);
    for (;;) {
        if (func_02fb6cc4(drive, raw) == 0)
            return 0;
        if (((IoFunc)FP(drive, 0x4cc))(index | 0x80, sector, count, buf, 0) != 0)
            return 1;
        if (func_02fb6e84(drive) != 2)
            return 0;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb6f84
extern u8* func_02fb288c(u32 index);
extern int func_02fb6cc4(u8* drive, int raw);
extern int func_02fb6e84(u8* drive);
extern void func_02fbe3f0(int error);
typedef int (*IoFunc)(u32 index, u32 sector, u32 count, void* buf, int flags);
int ARM7i_02FB6F84(u32 index, u32 sector, u32 count, void* buf, int raw)
{
    u8* drive = func_02fb288c(index);
    if ((F32(drive, 0x4b0) & 2) && raw == 0)
        sector += F32(drive, 0x8c);
    for (;;) {
        if (func_02fb6cc4(drive, 1) == 0)
            return 0;
        if (((IoFunc)FP(drive, 0x4cc))(index, sector, count, buf, 0) != 0)
            return 1;
        if (func_02fb6e84(drive) != 2)
            break;
    }
    func_02fbe3f0(13);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb986c
extern u8* data_02fdcd00; extern void func_02fbe3f0(int error); extern int func_02fb5478(u32 path); extern u8* func_02fb288c(int index); extern void func_02fb2910(int index); typedef int (*CtlFunc)(int index, int cmd, u32 arg);
int ARM7i_02FB986C(u32 path, u32 arg)
{
    int index;
    u8* drive;
    if (data_02fdcd00 == 0)
        return 0;
    func_02fbe3f0(0);
    index = func_02fb5478(path);
    if (index < 0) {
    fail:
        func_02fbe3f0(11);
        return 0;
    }
    drive = func_02fb288c(index);
    if (drive == 0 || !(F32(drive, 0x4b0) & 1))
        goto fail;
    func_02fb2910(index);
    if (((CtlFunc)FP(drive, 0x4d0))(index, 4, arg) == 0)
        return 1;
    func_02fbe3f0(0x33);
    return 0;
}
#endif
#if ARM7I_FUNCTION == 0x02f95ea0

int ARM7i_02F95EA0(u32 mode)
{
    u8* s = SHARED_PTR;
    u8* q = s + 0x344;
    if (mode > 3)
        return 5;
    F16(s, 0x334) = mode;
    if (mode == 0) {
        F16(q, 0x7c) &= 0xffef;
        F16(q, 0x8a) &= 0xbfff;
    } else {
        F16(q, 0x7c) |= 0x10;
        F16(q, 0x8a) |= 0x4000;
    }
    if (F16(q, 8) == 0x40 && mode == 1)
        F16(FPTR(SHARED_PTR, 0x4ac), 0x2e) = F16(q, 0x7c);
    if (mode == 0)
        mode = 1;
    REG16(0x04808006) = (REG16(0x04808006) & 0xffc7) | (mode << 3);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f96c84
extern void func_02f97880(void);
extern void func_037c337c(int us, void (*callback)(void));
extern void func_037c345c(void);
extern void func_02f974e0(int a, u32 b);
extern void func_02f976ac(void);
void ARM7i_02F96C84(void)
{
    u16 v;
    REG16(0x04808036) = 0;
    func_037c337c(8000, func_02f97880);
    REG16(0x04808168) = 0;
    switch (F16(SHARED_PTR, 0x5fc)) {
    case 2:
        REG16(0x04808158) = 0x6001;
        func_037c345c();
        v = REG16(0x0480815c);
        func_02f974e0(1, v & 0x7f);
        func_02f974e0(1, v);
        func_037c337c(40000, func_02f97880);
        func_02f976ac();
        break;
    case 3:
        func_02f976ac();
        break;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa4370
extern u8 data_02fcafd0[];
extern u8 data_02fcafcc[];
extern u8 data_02fcafc8[];
extern u8 data_02fcafc4[];
extern u8 data_02fcafc0[];
extern int func_037c7798(const void* a, const void* b, u32 size);
int ARM7i_02FA4370(const void* oui)
{
    if (func_037c7798(oui, data_02fcafd0, 4) == 0)
        return 1;
    if (func_037c7798(oui, data_02fcafcc, 4) == 0)
        return 2;
    if (func_037c7798(oui, data_02fcafc8, 4) == 0)
        return 8;
    if (func_037c7798(oui, data_02fcafc4, 4) == 0)
        return 16;
    if (func_037c7798(oui, data_02fcafc0, 4) == 0)
        return 4;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02faef2c
extern void* func_03041430(int size);
extern void func_03041614(void* buf, int size);
extern u8* func_0304177c(void* buf);
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_03042624(u8* ctx, void* buf, int type, int flags);
int ARM7i_02FAEF2C(u8* ctx, u8 id, u32 kind, int count, const void* data)
{
    s8 size = 6;
    void* buf;
    u8* p;
    u8 k;
    if (count != 0) {
        if (count > 32)
            return 14;
        size += (s8)((count - 1) * 2);
    }
    buf = func_03041430(size);
    if (buf == 0)
        return 2;
    func_03041614(buf, size);
    p = func_0304177c(buf);
    func_037c75d4(p, 0, size);
    k = kind;
    ctx[0x27] = k;
    p[1] = id;
    p[2] = k;
    p[3] = count;
    func_037c7668(data, p + 4, count * 2);
    return func_03042624(ctx, buf, 17, 0);
}
#endif
#if ARM7I_FUNCTION == 0x02fa3d0c

int ARM7i_02FA3D0C(const s8* pat, const s8* str)
{
    while (*str != 0) {
        if (*pat == '*') {
            while (*pat == '*')
                pat++;
            if (*pat == 0)
                return 1;
            while (*str != 0) {
                if (ARM7i_02FA3D0C(pat, str))
                    return 1;
                str++;
            }
            return 0;
        }
        if (*pat != *str)
            return 0;
        pat++;
        str++;
    }
    while (*pat == '*')
        pat++;
    return *pat == 0;
}
#endif
#if ARM7I_FUNCTION == 0x02f99c30
extern void func_02f9a5b4(void);
int ARM7i_02F99C30(u16* req, u16* reply)
{
    u8* s = SHARED_PTR;
    u8* q = s + 0x344;
    u8* w = s + 0x404;
    reply[1] = 3;
    if (F16(s, 0x32e) != 3 && F16(s, 0x32e) != 2)
        return 11;
    if (F16(q, 8) < 0x30)
        return 1;
    if (req[8] & 1)
        return 5;
    if (req[11] < 1)
        return 5;
    if (req[11] > 255)
        return 5;
    if (req[12] > 2000)
        return 5;
    if (req[12] < 10)
        return 5;
    F16(q, 0x70) = req[11];
    F16(q, 0x72) = req[11];
    FP(w, 0x18) = req;
    FP(w, 0x1c) = reply;
    F16(w, 0) = 0x60;
    func_02f9a5b4();
    return 0x80;
}
#endif

#if ARM7I_FUNCTION == 0x02fc3028
extern u32 data_037fc4b8;
extern u32 data_037fc4b4;
extern u8 data_02fdd324[];
extern void func_02fc384c(void);
extern int func_02fc4bc8(u16 value, u32 mask);
extern int func_037c5540(void* queue, void* message, int flags);
void ARM7i_02FC3028(void)
{
    if (data_037fc4b8 != 0 && data_037fc4b4 != 0) {
        if (REG16(0x04004900) & 2) {
            if (((REG16(0x04004900) & 0x100) && (REG16(0x04004900) & 0x800))
                || (!(REG16(0x04004900) & 0x200) && (REG16(0x04004900) & 0x1000))) {
                func_02fc384c();
                return;
            }
        } else if (func_02fc4bc8(REG16(0x0400481e), 0x300) != 0) {
            func_02fc384c();
            return;
        }
    }
    REG32(0x0380ffc0) |= 0x100;
    func_037c5540(data_02fdd324, 0, 0);
}
#endif
#if ARM7I_FUNCTION == 0x02f9a4b4
extern int func_02f9e4e4(void* p); extern void func_037c072c(int a, int b); extern void func_02f9de60(int result); extern void func_02f9a578(void); extern void func_02f979c4(u16 id, void (*callback)(void)); extern void func_02f9dac8(int a); extern void func_02f9da64(int a); extern void func_02f9ddd4(int a, int b); extern void func_02f9a950(void);
void ARM7i_02F9A4B4(void)
{
    u8* s = SHARED_PTR;
    u8* w = s + 0x404;
    int result;
    switch (F16(s, 0x404)) {
    case 0x50:
        result = func_02f9e4e4(FPTR(w, 0x18) + 16);
        if (result == 0) {
            F16(FPTR(w, 0x1c), 4) = 8;
            F16(w, 0) = 0x53;
            func_037c072c(2, 3);
        } else {
            F16(w, 0) = 0x51;
            func_02f9de60(result);
            func_02f979c4(F16(FPTR(w, 0x18), 24), func_02f9a578);
        }
        break;
    case 0x53:
        func_02f9dac8(1);
        func_02f9da64(1);
        func_02f9ddd4(1, 0);
        F16(w, 0) = 0;
        func_02f9a950();
        break;
    }
}
#endif
#if ARM7I_FUNCTION == 0x02fc7eb8
extern void* func_02fc7764(void* list, u32* out, int mode, void* owner); extern void func_02fc6d10(u32 handle, int flag); extern int func_02fbfaec(void* entry, u32 mode, u32 flags); extern int func_02fc70a0(int ok, u32 handle, int c, void* d); extern void func_02fb6368(int file); extern void func_02fc6d98(u32 handle);
void ARM7i_02FC7EB8(u8* p)
{
    u32 handle;
    void* entry = func_02fc7764(p + 0x24, &handle, 2, p);
    if (entry != 0) {
        u32 mode = 0x8501;
        s8* m = (s8*)(p + 0x14);
        u32 flags = 0;
        int file;
        int ok;
        if (F32(p, 0x10) != 0)
            mode |= 0x200;
        for (; *m != 0; m++) {
            if (*m == 'r')
                flags |= 0x80;
            else if (*m == 'w')
                flags |= 0x100;
        }
        func_02fc6d10(handle, 0);
        file = func_02fbfaec(entry, mode, flags);
        ok = 0;
        if (file >= 0)
            ok = 1;
        if (func_02fc70a0(ok, handle, 0, p + 4) != 0) {
            F32(p, 4) = 0;
            func_02fb6368(file);
        }
        func_02fc6d98(handle);
    }
}
#endif
#if ARM7I_FUNCTION == 0x02f962f4
struct Flags33a { u16 lo : 3; u16 b3 : 1; u16 b4 : 1; u16 b5 : 1; u16 hi : 10; };
#define FLAGS33A ((struct Flags33a*)(SHARED_PTR + 0x33a))
int ARM7i_02F962F4(u32 a, u32 b)
{
    if (a > 1 || b > 1)
        return 5;
    switch (a) {
    case 0:
        FLAGS33A->b5 = b;
        break;
    case 1:
        if (F16(SHARED_PTR, 0x32e) != 1)
            return 11;
        FLAGS33A->b5 = 0;
        break;
    }
    FLAGS33A->b4 = a;
    REG16(0x04808290) = FLAGS33A->b5 ^ FLAGS33A->b3;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02faf488
extern u8 data_03045d4c[];
extern u32 data_03045d2c;
extern u8 data_03045d50[];
extern void func_037c75d4(void* dst, u32 value, u32 size);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_03042a1c(u32 ctx, void* buf, int size);
extern int func_02faf868(u32 ctx, void* buf, int size);
int ARM7i_02FAF488(u32 ctx, u32 value, void* out)
{
    u32 type;
    func_037c75d4(data_03045d4c, 0, 8);
    if (data_03045d2c != 0)
        return -1;
    type = 6;
    func_037c7668(&type, data_03045d4c, 4);
    func_037c7668(&value, data_03045d50, 4);
    if (func_03042a1c(ctx, data_03045d4c, 8) != 0)
        return -1;
    if (func_02faf868(ctx, data_03045d4c, 4) != 0)
        return -1;
    func_037c7668(data_03045d4c, out, 4);
    return 0;
}
#endif
#if ARM7I_FUNCTION == 0x02fbb35c
extern int func_02fb56b4(const u8* name); extern int func_02fb5344(u8 c);
int ARM7i_02FBB35C(const u8* name)
{
    int len;
    int dots;
    int ext;
    int invalid;
    if (func_02fb56b4(name) != 0)
        return 0;
    len = 0;
    invalid = 0;
    dots = 0;
    ext = 0;
    while (name[len] != 0) {
        if (func_02fb5344(name[len]) != 0)
            invalid = 1;
        if (name[len] == '.') {
            ext = len + 1;
            dots++;
        }
        len++;
    }
    if (name[0] == ' ' || len == 0 || invalid || dots > 1 || (len - ext > 3 && dots > 0)
        || (dots == 0 && len > 8) || ext > 9 || ext == 1)
        return 0;
    return 1;
}
#endif
#if ARM7I_FUNCTION == 0x02fa7d44
extern void* func_02fa2150(u32 size);
extern void func_02fa21e0(void* p);
extern void* func_02fa2194(void* p, u32 size);
extern int ARM7I_02FA6AF0(const void* a, const void* b);
extern void func_037c367c(void* base, u32 n, u32 size, int (*cmp)(const void*, const void*));
typedef int (*ListFunc)(u32 handle, void* buf, int max);
int ARM7i_02FA7D44(u8* obj)
{
    u8* buf = func_02fa2150(0xa40);
    u8* r;
    int n;
    ListFunc fn;
    int (*cmp)(const void*, const void*);
    if (buf == 0)
        return -1;
    if (F32(obj, 0x128) != 0)
        n = -1;
    else if ((fn = (ListFunc)FP(FP(obj, 0xe4), 0x30)) == 0)
        n = -1;
    else
        n = fn(F32(obj, 0xd4), buf, 16);
    if (n < 0) {
        func_02fa21e0(buf);
        return -1;
    }
    if (n > 16)
        n = 16;
    r = func_02fa2194(buf, n * 164);
    if (r != 0 || n == 0)
        buf = r;
    cmp = ARM7I_02FA6AF0;
    if (buf != 0)
        func_037c367c(buf, n, 164, cmp);
    func_02fa21e0(FP(obj, 0xdc));
    FP(obj, 0xdc) = buf;
    F32(obj, 0xe0) = n;
    return 0;
}
#endif
#if ARM7I_FUNCTION == 0x02fc6614
extern u16 data_02fcc1c4;
extern u8 data_02fcc1d4[];
extern u8 data_02fcc1dc[];
extern u8 data_02fcc1e4[];
extern u8 data_02fcc1ec[];
extern u32 data_02fe1728;
extern void func_037c70d4(void);
extern void func_02fc6590(void);
extern void func_02fc5548(void);
extern int func_02fbede4(u32 a, void* ctx, const void* name);
struct Ctx6614 {
    u8 buf[0x4a8];
    u32 f4a8, f4ac, f4b0, f4b4, f4b8, f4bc, f4c0, f4c4, f4c8;
    void* f4cc;
    void* f4d0;
    u8 rest[0xa0];
};
int ARM7i_02FC6614(u32 a, u32 type)
{
    struct Ctx6614 ctx;
    int result;
    if (data_02fcc1c4 == 0xff)
        func_037c70d4();
    ctx.f4cc = (void*)func_02fc6590;
    ctx.f4d0 = (void*)func_02fc5548;
    ctx.f4a8 = 0;
    ctx.f4ac = 0;
    ctx.f4b0 = 3;
    ctx.f4b4 = type;
    ctx.f4b8 = 0;
    ctx.f4c4 = 0;
    ctx.f4c8 = 0;
    switch (type) {
    case 0:
        result = func_02fbede4(a, &ctx, data_02fcc1d4);
        break;
    case 1:
        result = func_02fbede4(a, &ctx, data_02fcc1dc);
        break;
    case 2:
        result = func_02fbede4(a, &ctx, data_02fcc1e4);
        break;
    case 3:
        result = func_02fbede4(a, &ctx, data_02fcc1ec);
        break;
    default:
        result = 0;
        break;
    }
    data_02fe1728 = a;
    return result;
}
#endif
#if ARM7I_FUNCTION == 0x02fc49bc
extern u8* data_02fcc1cc;
extern void func_02fc2f5c(void* src, void* reg);
extern int func_037c6ec0(void);
extern void func_037c6ed4(int state);
u16 ARM7i_02FC49BC(u32 setMask, u32 clrMask, int force)
{
    int state;
    if (!(F32(data_02fcc1cc, 0x34) & 8)) {
        func_02fc2f5c(data_02fcc1cc + 0x38, (void*)0x0400480c);
        func_02fc2f5c(data_02fcc1cc + 0x3a, (void*)0x0400480e);
        if (force != 0 || ((F32(data_02fcc1cc, 0x38) & 0x1e00) >> 1) == 0x500)
            setMask &= ~0x80000000;
        if (F32(data_02fcc1cc, 0x38) & setMask) {
            state = func_037c6ec0();
            F32(data_02fcc1cc, 0x34) |= 0x800;
            func_037c6ed4(state);
        }
        if (~F32(data_02fcc1cc, 0x38) & clrMask) {
            state = func_037c6ec0();
            F32(data_02fcc1cc, 0x34) |= 0x800;
            func_037c6ed4(state);
        }
    }
    return F32(data_02fcc1cc, 0x34);
}
#endif
#if ARM7I_FUNCTION == 0x02f9fc7c
extern int func_02f98e78(u32 id);
extern void func_02f98ad8(u16 id, int state);
extern void func_02f9ac80(void* addr, u16 value);
extern void func_02f9db54(u32 id);
extern void* func_02f9e468(void* addr, int reason);
extern void* func_02f9ec70(void* addr, int reason, int check);
extern void func_02f9de60(void* msg);
extern int func_02f9736c(void* a, void* b);
extern void func_037c133c(int a);
extern void func_02f96f40(void);
void ARM7i_02F9FC7C(u8* msg)
{
    u32 id;
    u8* q;
    id = F16(msg, 2);
    q = SHARED_PTR + 0x344;
    void* r;
    int state;
    switch (F16(q, 12)) {
    case 1:
        state = func_02f98e78(id);
        if (state == 0x40) {
            func_02f98ad8(id, 0x30);
            func_02f9ac80(msg + 30, F16(msg, 0x2c));
            func_02f9db54(id);
        } else {
            if (state == 0x30)
                r = func_02f9e468(msg + 30, 7);
            else
                r = func_02f9ec70(msg + 30, 7, 1);
            if (r != 0)
                func_02f9de60(r);
        }
        break;
    case 2:
    case 3:
        if (F16(q, 8) == 0x40 && func_02f9736c(msg + 30, q + 0x82) != 0) {
            func_037c133c(0x30);
            func_02f96f40();
            func_02f9ac80(msg + 30, F16(msg, 0x2c));
        }
        break;
    }
}
#endif
#if ARM7I_FUNCTION == 0x02f92ce4
extern u8 data_02fced30[];
extern u8 data_02fd2648[];
extern u8 data_02fd2668[];
extern void func_037c5518(void* queue, void* msgs, int count);
extern int func_037c5540(void* queue, void* msg, int flags);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern int func_02f90a8c(int id);
extern u16* func_02f90940(void);
extern void func_02f909a4(u16* msg);
void ARM7i_02F92CE4(u32* req)
{
    u8* work = data_02fced30;
    u8* buf = (u8*)req[1];
    u16 size = req[2];
    u16 index = req[3];
    u8 i;
    u8 count = (u32)size / 0x600;
    u16* msg;
    func_037c5518(data_02fd2648 + index * 0x120, data_02fd2668 + index * 0x120, count);
    for (i = 0; i < count; i++)
        func_037c5540(data_02fd2648 + index * 0x120, buf + i * 0x600, 1);
    func_037c5794(work + 0x22b0);
    if (func_02f90a8c(10) == 1) {
        func_037c5794(work + 0x2298);
        msg = func_02f90940();
        if (msg != 0) {
            msg[0] = 10;
            msg[1] = 0;
            F32(msg, 12) = 0;
            F32(msg, 8) = 0;
            msg[2] = index;
            func_02f909a4(msg);
        }
        func_037c57e8(work + 0x2298);
    }
    func_037c57e8(work + 0x22b0);
}
#endif
#if ARM7I_FUNCTION == 0x02f8cf90
extern u8 data_02fce79c[];
extern void func_037c7668(const void* src, void* dst, u32 size);
extern void func_037c7448(u32 value, void* dst, u32 size);
extern u16* func_02f8a1a8(void* work, void* param);
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* msg);
void ARM7i_02F8CF90(u8* req)
{
    u8 param[0x30];
    u8 work[0x200];
    u8* w = FPTR(data_02fce79c, 0x550);
    u16* result;
    u16* msg;
    func_037c7668(req + 4, w + 0xa2, 6);
    F32(w, 0xa8) = F32(req, 12);
    F16(w, 0xac) = F32(req, 16);
    F32(w, 0x18) = 1;
    func_037c7448(0, param, 0x30);
    F16(param, 0) = 0;
    F16(param, 6) = F32(req, 16);
    param[14] = F16(w, 0x1ec) == 2 ? 20 : 10;
    func_037c7668(req + 4, param + 24, 6);
    func_037c7668(w + 0xe0, param + 30, 6);
    F32(param, 44) = F32(req, 12);
    result = func_02f8a1a8(work, param);
    msg = func_037dd618();
    msg[0] = 18;
    if (result[2] == 0)
        msg[1] = 0;
    else
        msg[1] = 1;
    if (result[2] != 0) {
        msg[2] = 0x100;
        msg[3] = result[2];
    }
    func_037dd5cc(msg);
}
#endif
#if ARM7I_FUNCTION == 0x02f9db54
extern int func_02f98f84(u16 id); extern void* func_037c0c10(void* node); extern void func_02f98a6c(void* e); extern void func_02f989e0(void* e); extern void func_02f9cd08(void* list, void* node);
struct S20 { u8* p; u8 pad[16]; };
void ARM7i_02F9DB54(u16 id)
{
    u8* node;
    u8* next;
    u8* e;
    int changed = 0;
    u32 i;
    if (func_02f98f84(id) == 0)
        return;
    for (i = 0; i < 3; i++) {
        node = FPTR(SHARED_PTR + i * 12, 0x194);
        if (node == (u8*)-1)
            continue;
        do {
            next = func_037c0c10(node);
            e = node + 16;
            if (F16(e, 2) == id) {
                if (i == 1 || e == ((struct S20*)(SHARED_PTR + 0x438))[i].p) {
                    func_02f98a6c(e);
                    F16(e, 2) = 0;
                    func_02f989e0(e);
                } else {
                    F16(e, 8) = 2;
                    func_02f98a6c(e);
                    func_02f9cd08(SHARED_PTR + 0x194 + i * 12, node);
                    if (changed == 0)
                        changed = 1;
                }
            }
            node = next;
        } while (node != (u8*)-1);
    }
}
#endif
#if ARM7I_FUNCTION == 0x02f9d7a8
struct Bits14 { u16 lo : 2; u16 state : 2; u16 hi : 12; };
struct Bits12 { u16 lo : 13; u16 busy : 1; u16 hi : 2; };
extern void func_02f989e0(u8* e);
extern void func_037c0b18(void* list, void* prev, void* node);
extern void func_02f9d2a4(u8* e, int a);
extern void func_02f9cd08(void* list, void* node);
extern void func_02f9cd40(int which);
extern void func_02f99054(int id);
void ARM7i_02F9D7A8(u8* e, int flag)
{
    u8* s = SHARED_PTR;
    u8* w = s + 0x17c;
    F32(s, 0x554)++;
    if (((struct Bits14*)(e + 20))->state == 0) {
        func_02f989e0(e);
        func_037c0b18(w + 0x30, w + 0x24, e - 16);
        func_02f9d2a4(e, 0);
    } else {
        func_02f9cd08(w + 0x30, e - 16);
    }
    F16(SHARED_PTR, 0x454) = 0;
    if (!((struct Bits12*)(FPTR(SHARED_PTR, 0x45c) + 12))->busy) {
        REG16(0x048080ac) = 8;
        REG16(0x048080ae) = 5;
        if (flag) {
            if (F16(w, 0x2c) != 0)
                func_02f9cd40(1);
            if (F16(w, 0x20) != 0)
                func_02f9cd40(0);
        }
    }
    if (F16(w, 0x38) != 0) {
        if (flag)
            func_02f9cd40(2);
    } else {
        func_02f99054(0);
    }
}
#endif
#if ARM7I_FUNCTION == 0x02fa4994
extern u8 data_02fcbc0c[];
extern int func_037c7798(const void* a, const void* b, u32 size);
extern void func_02fa3e70(u32 a, int size, void* data, u32 b, void* out);
extern void func_02fa9e50(u32 a, int size, void* data, u32 b, void* out);
extern void func_02fa2230(void* dst, const void* src, int size);
extern void func_02fa21e0(void* p);
typedef int (*Fn24)(u32 handle, u8* addr);
typedef void (*Fn28)(u32 handle, u8* addr, u16 a, void* data, u32 b);
void ARM7i_02FA4994(u8* ctx, u32 key, int type, u8* addr, u16 a, void* data, u32 b, void* out)
{
    u8 digest[20];
    if (func_037c7798(addr, data_02fcbc0c, 6) == 0 && func_037c7798(ctx + 0x148, data_02fcbc0c, 6) == 0) {
        if (((Fn24)FP(FPTR(ctx, 0x128), 0x24))(F32(FPTR(ctx, 0x128), 0), ctx + 0x148) >= 0)
            addr = ctx + 0x148;
    }
    if (out != 0) {
        if (type == 1) {
            func_02fa3e70(key, 16, data, b, out);
        } else if (type == 2) {
            func_02fa9e50(key, 16, data, b, digest);
            func_02fa2230(out, digest, 16);
        }
    }
    ((Fn28)FP(FPTR(ctx, 0x128), 0x28))(F32(FPTR(ctx, 0x128), 0), addr, a, data, b);
    func_02fa21e0(data);
}
#endif
#if ARM7I_FUNCTION == 0x02f9b650
struct Bits33a { u16 b0 : 1; u16 b1 : 1; u16 b2 : 1; u16 rest : 13; };
extern void func_02f96fdc(void* dst, const void* src);
extern void func_037c7460(const void* src, void* dst, u32 size);
int ARM7i_02F9B650(u8* req, u16* reply)
{
    reply[1] = 0x21;
    func_02f96fdc(reply + 3, SHARED_PTR + 0x324);
    reply[6] = F16(SHARED_PTR, 0x32a);
    reply[7] = F16(SHARED_PTR, 0x32c);
    reply[8] = F16(SHARED_PTR, 0x3be);
    reply[9] = F16(SHARED_PTR, 0x32e);
    reply[10] = F16(SHARED_PTR, 0x330);
    reply[11] = F16(SHARED_PTR, 0x334);
    reply[12] = F16(SHARED_PTR, 0x336);
    reply[13] = ((struct Bits33a*)(SHARED_PTR + 0x33a))->b0;
    reply[14] = ((struct Bits33a*)(SHARED_PTR + 0x33a))->b1;
    reply[15] = F16(SHARED_PTR, 0x3c2);
    reply[16] = F16(SHARED_PTR, 0x33c);
    func_037c7460(SHARED_PTR + 0x384, reply + 17, 32);
    reply[33] = ((struct Bits33a*)(SHARED_PTR + 0x33a))->b2;
    reply[34] = F16(SHARED_PTR, 0x332);
    return 0;
}
#endif
#if ARM7I_FUNCTION == 0x02fa1904
struct Entry50 {
    u16 id;
    u16 a;
    u16 b;
    u8 addr[6];
    u16 count;
    u8 rates[32];
    u16 c;
    u16 age;
};
extern u32 func_02f97c0c(const u8* p);
extern void func_02f97be0(u8* dst, u32 value);
extern int func_02f9736c(const void* a, const void* b);
extern void func_037c7448(u32 value, void* dst, u32 size);
extern void func_02f96fdc(void* dst, const void* src);
void ARM7i_02FA1904(u16 a, u8* bss, u8* ie)
{
    struct Entry50* t = (struct Entry50*)(SHARED_PTR + 0x23c);
    struct Entry50* e;
    u32 i;
    u32 j;
    u32 freeSlot;
    u32 lruSlot;
    u32 minAge;
    if (func_02f97c0c(ie + 1) > 32)
        return;
    freeSlot = 4;
    lruSlot = 4;
    minAge = 0x400;
    for (i = 0; i < 4; i++, t++) {
        if (t->id != 0) {
            if (func_02f9736c(t->addr, bss + 36) != 0)
                goto found;
            if (t->age < minAge) {
                minAge = t->age;
                lruSlot = i;
            }
        } else {
            freeSlot = i;
        }
    }
    if (freeSlot != 4) {
        i = freeSlot;
    } else {
        if (lruSlot == 4)
            return;
        i = lruSlot;
    }
found:
    t = (struct Entry50*)(SHARED_PTR + 0x23c);
    e = &t[i];
    func_037c7448(0, e, sizeof(*e));
    e->age = 0x400;
    t[i].id = F16(bss, 18) & 0xff;
    e->a = a;
    func_02f96fdc(e->addr, bss + 36);
    e->count = func_02f97c0c(ie + 1);
    for (j = 0; j < e->count; j++)
        func_02f97be0(e->rates + j, func_02f97c0c(ie + 2 + j));
    e->c = F16(bss, 52);
    e->b = F16(bss, 54);
}
#endif
#if ARM7I_FUNCTION == 0x02fc4680
extern u8* data_02fcc1cc;
extern int func_02fc3ca4(void);
extern void func_03043bb4(void* reg, u32 value);
extern void func_02fc3bb8(int reg);
extern void func_02fc49bc(u32 a, int b, int c);
extern void func_02fc2f28(void* reg, u32 value);
extern void func_02fc2edc(void* reg, u32 value);
u16 ARM7i_02FC4680(int enable)
{
    if (enable != 0 && (F16(data_02fcc1cc, 0x24) & 0x400) == 0)
        enable = 0;
    if (enable != 0) {
        if (*(s16*)(data_02fcc1cc + 0x2e) == 0) {
            if (func_02fc3ca4() != 0)
                return F32(data_02fcc1cc, 0x34);
            func_03043bb4((void*)0x04004804, 2);
            func_03043bb4((void*)0x04004806, 0);
            func_02fc3bb8(0x46);
            func_02fc49bc(0xf9ff0008, 0, 0);
            if (F32(data_02fcc1cc, 0x34) == 0)
                func_02fc2f28((void*)0x04004828, 0x7fff);
        }
    } else {
        if (*(s16*)(data_02fcc1cc + 0x2e) == 0) {
            if (func_02fc3ca4() != 0)
                return F32(data_02fcc1cc, 0x34);
            func_03043bb4((void*)0x04004804, 0);
            func_03043bb4((void*)0x04004806, 0);
            func_02fc3bb8(0x46);
            func_02fc49bc(0xf9ff0008, 0, 0);
        }
        if (F32(data_02fcc1cc, 0x34) == 0)
            func_02fc2edc((void*)0x04004828, 0x8000);
    }
    return F32(data_02fcc1cc, 0x34);
}
#endif
#if ARM7I_FUNCTION == 0x02f98264
void ARM7i_02F98264(void)
{
    u32 errors = 0;
    u16* p;
    u32 i;
    u16 v;
    p = (u16*)0x04804000;
    v = 0xffff;
    for (i = 0; i < 0x2000; i += 2)
        *p++ = v--;
    p = (u16*)0x04804000;
    v = 0xffff;
    for (i = 0; i < 0x2000; i += 2, p++, v--) {
        if (*p != v && errors++ > 32)
            goto done;
    }
    p = (u16*)0x04804000;
    v = 0x5a5a;
    for (i = 0; i < 0x2000; i += 2) {
        *p++ = v;
        v = ~v;
    }
    p = (u16*)0x04804000;
    v = 0x5a5a;
    for (i = 0; i < 0x2000; i += 2, p++, v = ~v) {
        if (*p != v && errors++ > 32)
            goto done;
    }
    p = (u16*)0x04804000;
    v = 0xa5a5;
    for (i = 0; i < 0x2000; i += 2) {
        *p++ = v;
        v = ~v;
    }
    p = (u16*)0x04804000;
    v = 0xa5a5;
    for (i = 0; i < 0x2000; i += 2, p++, v = ~v) {
        if (*p != v && errors++ > 32)
            goto done;
    }
done:
    if (errors != 0)
        F16(SHARED_PTR, 0x33e) |= 2;
}
#endif
#if ARM7I_FUNCTION == 0x02f99df8
extern u8 data_02fca940[];
extern int func_02f9739c(u16 rates);
extern int func_02fa1ab4(int a);
extern void func_02f96490(const void* addr);
extern void func_02f964f8(u16 len, const void* ssid);
extern void func_02f96608(u16 interval);
extern void func_02f96660(u16 period);
extern void func_02f96830(u16 rates, int flag);
extern void func_02f96a9c(const void* p);
extern void func_02f96e14(u16 len, const void* data);
extern void func_037c0f5c(void);
int ARM7i_02F99DF8(u8* req, u16* reply)
{
    u8* s = SHARED_PTR;
    u8* q = s + 0x344;
    u8* a = s + 0x31c;
    reply[1] = 1;
    if (F16(a, 18) != 1 && F16(a, 18) != 0)
        return 11;
    if (F16(q, 8) != 0x20)
        return 1;
    if (F16(req, 16) > 32)
        return 5;
    if (F16(req, 16) == 0)
        return 5;
    if (F16(req, 50) < 10)
        return 5;
    if (F16(req, 50) > 1000)
        return 5;
    if (F16(req, 52) == 0)
        return 5;
    if (F16(req, 52) > 255)
        return 5;
    if (F16(req, 54) & 0xfff0)
        return 5;
    if (func_02f9739c(F16(req, 54)) == 0)
        return 5;
    if (F16(req, 56) == 0)
        return 5;
    if (F16(req, 56) & ~0xfff)
        return 5;
    if (F16(req, 58) == 0)
        return 5;
    if (F16(req, 58) & ~0xfff)
        return 5;
    if (F16(req, 60) > 128)
        return 5;
    if (func_02fa1ab4(0) != 0)
        return 14;
    if (F16(a, 18) == 0)
        func_02f96490(data_02fca940);
    else
        func_02f96490(a + 8);
    func_02f964f8(F16(req, 16), req + 18);
    func_02f96608(F16(req, 50));
    func_02f96660(F16(req, 52));
    func_02f96830(F16(req, 54), 0);
    func_02f96a9c(req + 56);
    func_02f96e14(F16(req, 60), req + 62);
    F16(q, 0xa4) = 0;
    func_037c0f5c();
    return 0;
}
#endif
