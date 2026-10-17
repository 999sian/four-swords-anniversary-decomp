/* ARM7i autoload-1 functions 0x02fabb64..0x02fb2a08, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

/* Field access at ROM-observed byte offsets. */
#define F8(p, off) (*(u8*)((u8*)(p) + (off)))
#define F16(p, off) (*(u16*)((u8*)(p) + (off)))
#define F32(p, off) (*(u32*)((u8*)(p) + (off)))
#define FPTR(p, off) (*(u8**)((u8*)(p) + (off)))

/* Driver state block at 0x0304409c. */
struct Driver {
    u32 w0;
    u32 pending4;      /* +0x04 */
    u32 pending8;      /* +0x08 */
    u32 wc;
    u32 pending10;     /* +0x10 */
    u8* obj;           /* +0x14 */
    u8 pad18[0x20];
    u32 w38, w3c, w40, w44;
    void (*callback)(int arg, int status); /* +0x48 */
    u32 w4c, w50, w54, w58;
};
extern struct Driver data_0304409c;
#define D data_0304409c

/* Doubly linked node used by several queues. */
struct Link { struct Link* next; struct Link* prev; };

#if ARM7I_FUNCTION == 0x02fabb64
extern void func_02faaf5c(void);
extern void func_037c75d4(void* dst, int value, u32 size);
extern u8 data_030442ac[];
void ARM7i_02FABB64(void)
{
    func_02faaf5c();
    D.obj = 0;
    func_037c75d4(data_030442ac, 0, 0x53c);
}
#endif

#if ARM7I_FUNCTION == 0x02fad154
int ARM7i_02FAD154(int unused, u32 value) { D.w50 = value; return 0; }
#endif

#if ARM7I_FUNCTION == 0x02fad168
int ARM7i_02FAD168(int unused, u32 value) { D.w54 = value; return 0; }
#endif

#if ARM7I_FUNCTION == 0x02fad17c
int ARM7i_02FAD17C(int unused, u32 value) { D.w58 = value; return 0; }
#endif

#if ARM7I_FUNCTION == 0x02fad7e4
extern void func_02fac7f8(u8* p, u32 id, void* data, u32 size, u32 flags);
void ARM7i_02FAD7E4(u8* p)
{
    u32 value;
    F32(p, 0x4cc) = 1;
    F32(p, 0x48c) = 0;
    F32(p, 0x484) = 0;
    value = 0x60;
    func_02fac7f8(p, 0x100d, &value, 4, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fad860
extern int func_02fb0fd4(u8* event, u32 bits);
void ARM7i_02FAD860(u32 a, u32 b)
{
    D.w40 = a;
    D.w44 = b;
    D.pending4 = 1;
    func_02fb0fd4(D.obj + 0x5c, 0x800);
}
#endif

#if ARM7I_FUNCTION == 0x02fad894
extern int func_02fb0fd4(u8* event, u32 bits);
void ARM7i_02FAD894(u32 a, u32 b)
{
    D.w38 = a;
    D.w3c = b;
    D.pending10 = 1;
    func_02fb0fd4(D.obj + 0x5c, 0x1000);
}
#endif

#if ARM7I_FUNCTION == 0x02fad8c8
extern int func_02fb0fd4(u8* event, u32 bits);
int ARM7i_02FAD8C8(void)
{
    D.pending8 = 1;
    return func_02fb0fd4(D.obj + 0x5c, 0x1000);
}
#endif

#if ARM7I_FUNCTION == 0x02fadb80
int ARM7i_02FADB80(u8* p) { return F32(p, 0x3c0) == 0 ? -1 : 0; }
#endif

#if ARM7I_FUNCTION == 0x02fadb94
extern int func_03042af8(u32 h, u32 a, u32 c, u32 b);
int ARM7i_02FADB94(u8* p, u32 a, u32 b, u32 c) { return func_03042af8(F32(p, 0x40), a, c, b); }
#endif

#if ARM7I_FUNCTION == 0x02fade98
void ARM7i_02FADE98(int arg)
{
    if (D.callback != 0) {
        D.callback(arg, 0);
        D.callback = 0;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fadf88
extern void func_02fb0fa4(void* p);
void ARM7i_02FADF88(void* p)
{
    if (p != 0)
        func_02fb0fa4(p);
}
#endif

#if ARM7I_FUNCTION == 0x02fae330 || ARM7I_FUNCTION == 0x02faeef4 || ARM7I_FUNCTION == 0x02faf238
extern void* func_03041430(int a);
extern int func_03042624(void* a, void* b, u32 c, u32 d);
#endif

#if ARM7I_FUNCTION == 0x02fae330
int ARM7i_02FAE330(void* a)
{
    void* b = func_03041430(0);
    if (b == 0)
        return 2;
    return func_03042624(a, b, 3, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02faeef4
int ARM7i_02FAEEF4(void* a)
{
    void* b = func_03041430(0);
    if (b == 0)
        return 2;
    return func_03042624(a, b, 0xe, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02faf238
int ARM7i_02FAF238(void* a)
{
    void* b = func_03041430(0);
    if (b == 0)
        return 2;
    return func_03042624(a, b, 0x49, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02faf1cc
extern u32 data_02fcb904[];
u32 ARM7i_02FAF1CC(int i)
{
    if (i == -1)
        return 0;
    return data_02fcb904[i];
}
#endif

#if ARM7I_FUNCTION == 0x02faf270
extern u32 data_03045d2c;
void ARM7i_02FAF270(void) { data_03045d2c = 0; }
#endif

#if ARM7I_FUNCTION == 0x02faf7c0 || ARM7I_FUNCTION == 0x02faf7d0
extern int func_02faf6fc(u32 a, u32 b, u32 c, u32 d);
#endif

#if ARM7I_FUNCTION == 0x02faf7c0
int ARM7i_02FAF7C0(u32 a, u32 b, u32 c) { return func_02faf6fc(a, b, c, 1); }
#endif

#if ARM7I_FUNCTION == 0x02faf7d0
int ARM7i_02FAF7D0(u32 a, u32 b, u32 c) { return func_02faf6fc(a, b, c, 0); }
#endif

#if ARM7I_FUNCTION == 0x02fafd04
extern void func_02fb0a14(u8* p);
extern void func_02fb0188(u8* p);
extern void func_02faffcc(u8* p);
void ARM7i_02FAFD04(u8* p)
{
    F32(p, 0x113c) |= 2;
    func_02fb0a14(p + 0xe40);
    func_02fb0188(p);
    func_02faffcc(p);
}
#endif

#if ARM7I_FUNCTION == 0x02fafd3c
extern u32 data_03043e90;
extern int func_02fb1a84(int a);
int ARM7i_02FAFD3C(void)
{
    data_03043e90 = 1;
    return func_02fb1a84(0);
}
#endif

#if ARM7I_FUNCTION == 0x02fafd5c
struct Hooks { u32 w0, w4; void (*notify)(u32 handle, int status); };
extern struct Hooks data_0304639c;
void ARM7i_02FAFD5C(u8* p)
{
    F32(p, 0x1144) = 1;
    if (F32(p, 0x1148) != 0 && data_0304639c.notify != 0)
        data_0304639c.notify(F32(p, 0x1148), -1);
}
#endif

#if ARM7I_FUNCTION == 0x02faff28
struct Link* ARM7i_02FAFF28(struct Link* head)
{
    struct Link* node = head->prev;
    struct Link* result = 0;
    if (node != head) {
        result = node;
        node->prev->next = node->next;
        node->next->prev = node->prev;
        node->prev = node;
        node->next = node;
    }
    return result == 0 ? 0 : result;
}
#endif

#if ARM7I_FUNCTION == 0x02fb0054
extern void func_030420b4(struct Link* node);
struct Link* ARM7i_02FB0054(struct Link* head)
{
    struct Link* node = head->prev;
    struct Link* result = 0;
    if (node != head) {
        result = node;
        func_030420b4(node);
    }
    return result == 0 ? 0 : result;
}
#endif

#if ARM7I_FUNCTION == 0x02fb0148
void ARM7i_02FB0148(u8* p)
{
    struct Link* node;
    void (*fn)(u32, int, int);
    for (node = (struct Link*)F32(p, 0xdd0); node != 0; node = node->next) {
    }
    fn = (void (*)(u32, int, int))F32(p, 0xde4);
    if (fn != 0)
        fn(F32(p, 0xdec), 0, 3);
}
#endif

#if ARM7I_FUNCTION == 0x02fb01d4
extern void func_02fb0088(u8* base, u8* entry, u32 c);
void ARM7i_02FB01D4(u8* base, int i, u32 c)
{
    if (F16(base, i * 0x70) != 0)
        func_02fb0088(base, base + i * 0x70, c);
}
#endif

#if ARM7I_FUNCTION == 0x02fb03ac
extern u8* func_03042890(u8* p, u8* list);
void ARM7i_02FB03AC(u8* p)
{
    u8* q = func_03042890(p, p + 0xdd4);
    if (q != 0)
        F32(q, 0x10) = F32(q, 0xc) + 6;
}
#endif

#if ARM7I_FUNCTION == 0x02fb0634
int ARM7i_02FB0634(u8* p, struct Link* node)
{
    struct Link* cur = (struct Link*)F32(p, 0xdd0);
    struct Link* last;
    if (cur == 0) {
        F32(p, 0xdd0) = (u32)node;
        node->next = 0;
        node->prev = 0;
        return 0;
    }
    while (cur != 0) {
        last = cur;
        cur = cur->next;
    }
    last->next = node;
    node->next = 0;
    node->prev = last;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb06dc
struct Timer { struct Timer* next; u8 pad4[0x1c]; s32 total; s32 delta; };
void ARM7i_02FB06DC(u8* p, struct Timer* t, int busy)
{
    if (busy != 0)
        return;
    for (; t != 0; t = t->next) {
        if (t->delta > 0) {
            t->total += t->delta;
            t->delta = 0;
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb0c2c
extern void func_03040b7c();
void ARM7i_02FB0C2C(void) { func_03040b7c(); }
#endif

#if ARM7I_FUNCTION == 0x02fb0ddc || ARM7I_FUNCTION == 0x02fb0e08
extern void func_02fb0cd8(u8* p, int dir, u32 v);
extern void func_02fb0c38(u8* p, int dir, u32 v);
#endif

#if ARM7I_FUNCTION == 0x02fb0ddc
void ARM7i_02FB0DDC(u8* p, u32 v)
{
    if (F32(p, 0x2f8) == 0)
        func_02fb0cd8(p, 0, v);
    else
        func_02fb0c38(p, 0, v);
}
#endif

#if ARM7I_FUNCTION == 0x02fb0e08
void ARM7i_02FB0E08(u8* p, u32 v)
{
    if (F32(p, 0x2f8) == 0)
        func_02fb0cd8(p, 1, v);
    else
        func_02fb0c38(p, 1, v);
}
#endif

#if ARM7I_FUNCTION == 0x02fb0f88 || ARM7I_FUNCTION == 0x02fb0fa4
struct Pair { u32 a, b; };
extern struct Pair data_037ffc70;
#endif

#if ARM7I_FUNCTION == 0x02fb0f88
extern int func_037c5ca4(u32 a, u32 b, void* p);
int ARM7i_02FB0F88(void* p) { return func_037c5ca4(data_037ffc70.a, data_037ffc70.b, p); }
#endif

#if ARM7I_FUNCTION == 0x02fb0fa4
extern int func_037c5db8(u32 a, u32 b, void* p);
int ARM7i_02FB0FA4(void* p) { return func_037c5db8(data_037ffc70.a, data_037ffc70.b, p); }
#endif

#if ARM7I_FUNCTION == 0x02fb0fc0
void ARM7i_02FB0FC0(u8* p, u32 v)
{
    F32(p, 0xc) = 0;
    F32(p, 0x8) = 0;
    F32(p, 0x10) = v;
}
#endif

#if ARM7I_FUNCTION == 0x02fb0fd4
extern int func_037c6ec0(void);
extern void func_037c6ed4(int saved);
extern void func_037c4fb4(u8* queue);
int ARM7i_02FB0FD4(u8* event, u32 bits)
{
    int saved = func_037c6ec0();
    F32(event, 0x10) |= bits;
    func_037c4fb4(event + 8);
    func_037c6ed4(saved);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb11c8
extern int func_037c5540(void* queue, u32 message, int flags);
extern u8 data_030463e0[];
int ARM7i_02FB11C8(void) { return func_037c5540(data_030463e0, 0x21, 0); }
#endif

#if ARM7I_FUNCTION == 0x02fb158c
struct Stack { u32 w0, w4, count; };
extern struct Stack data_03046d04;
extern u32 data_03046d10[];
void ARM7i_02FB158C(u32 v)
{
    if (data_03046d04.count != 0x20) {
        data_03046d10[data_03046d04.count] = v;
        data_03046d04.count = data_03046d04.count + 1;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb1dac || ARM7I_FUNCTION == 0x02fb1de0
extern int func_037d97ec(u8* obj, u32 op, u32 a, u32 b);
#endif

#if ARM7I_FUNCTION == 0x02fb1dac
extern void func_03041264(void);
int ARM7i_02FB1DAC(u8** p)
{
    F32(*p, 0x20) = (u32)func_03041264;
    F32(*p, 0x28) = (u32)p;
    return func_037d97ec(*p, 0x15, 0, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fb1de0
void ARM7i_02FB1DE0(u8** p)
{
    func_037d97ec(*p, 0x16, 0, 0);
    F32(*p, 0x20) = 0;
    F32(*p, 0x28) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb1e18 || ARM7I_FUNCTION == 0x02fb1e54
struct FreeList { struct Link* head; u8 pad4[0x48]; void (*release)(u32 h, int flags); };
extern struct FreeList data_03046d90;
#endif

#if ARM7I_FUNCTION == 0x02fb1e18
extern u8 data_03046d94[];
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
void ARM7i_02FB1E18(struct Link* node)
{
    func_037c5794(data_03046d94);
    node->next = data_03046d90.head;
    data_03046d90.head = node;
    func_037c57e8(data_03046d94);
}
#endif

#if ARM7I_FUNCTION == 0x02fb1e54
struct Handle { u32 busy; u32 h; };
extern struct Handle data_03046e80;
void ARM7i_02FB1E54(void)
{
    data_03046d90.release(data_03046e80.h, 0);
    data_03046e80.busy = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb1e94
extern void func_037d82b8();
void ARM7i_02FB1E94(void) { func_037d82b8(); }
#endif

#if ARM7I_FUNCTION == 0x02fb2288
int ARM7i_02FB2288(u16 x)
{
    int n = 0;
    if (x <= 1)
        return 0;
    while (x != 0) {
        x >>= 1;
        n++;
    }
    return n - 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb288c
extern int func_02fbe514(int i);
extern u8* data_02fdcd00;
u32 ARM7i_02FB288C(int i)
{
    u32 r = 0;
    if (func_02fbe514(i) != 0)
        r = F32(data_02fdcd00 + i * 4, 0x2e4);
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fb2980
u32 ARM7i_02FB2980(u8* p, u32 a)
{
    if (a < F32(p, 0x68) && F32(p, 0x30) <= a)
        return ((a - F32(p, 0x30)) >> F32(p, 0x5c)) + 2;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb29b4
u16 ARM7i_02FB29B4(u8* p, u32 a) { return (a - F32(p, 0x30)) % F8(p, 0x58); }
#endif

#if ARM7I_FUNCTION == 0x02fb29dc
u32 ARM7i_02FB29DC(u8* p, u32 n)
{
    u32 a;
    if (n < 2)
        return 0;
    a = F32(p, 0x30) + ((n - 2) << F32(p, 0x5c));
    if (a >= F32(p, 0x68))
        return 0;
    return a;
}
#endif
#if ARM7I_FUNCTION == 0x02fabdf4
extern void func_037c7668(void* dst, const void* src, u32 size);
void ARM7i_02FABDF4(u8* p, void* src, u8 value, u32 word)
{
    F32(p, 0x34) = 1;
    func_02fb0fd4(p + 0x5c, 1);
    func_037c7668(src, p + 0x23e, 6);
    F8(p, 0x3bd) = value;
    F32(p, 0x1e4) = word;
}
#endif

#if ARM7I_FUNCTION == 0x02fac970
extern int func_02fae61c(u8* p, u32 value);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
int ARM7i_02FAC970(u8* p, u32 value)
{
    int result = value;
    if (F32(p, 0x34) == 0)
        result = -1;
    else {
        func_037c5794(p + 0x44);
        result = func_02fae61c(FPTR(p, 0), result);
        func_037c57e8(p + 0x44);
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fac9b8
extern int func_02faecac(u8* p, u32 a, u32 b, u32 c, u32 extra);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
int ARM7i_02FAC9B8(u8* p, u32 a, u32 b, u32 c, u16 extra)
{
    int result = c;
    if (F32(p, 0x34) == 0)
        result = -1;
    else {
        func_037c5794(p + 0x44);
        result = func_02faecac(FPTR(p, 0), a, b, c, extra);
        func_037c57e8(p + 0x44);
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02faca18
extern int func_02faed44(u8* p, u32 a, u32 b, u32 c);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
int ARM7i_02FACA18(u8* p, u32 a, u32 b, u32 c)
{
    int result = c;
    if (F32(p, 0x34) == 0)
        result = -1;
    else {
        func_037c5794(p + 0x44);
        result = func_02faed44(FPTR(p, 0), a, b, c);
        func_037c57e8(p + 0x44);
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02facd4c
extern int func_02fae4dc(u8* p, u32 value, u32 zero);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
int ARM7i_02FACD4C(u8* p, u32 value)
{
    int result = value;
    if (F32(p, 0x34) == 0)
        result = -1;
    else {
        func_037c5794(p + 0x44);
        result = func_02fae4dc(FPTR(p, 0), result, 0);
        func_037c57e8(p + 0x44);
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02face2c
extern int func_02fabcec(u8* p);
extern int func_02fae330(u8* p);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
int ARM7i_02FACE2C(u8* p)
{
    int result = -1;
    if (F32(p, 0x34) != 0) {
        func_037c5794(p + 0x44);
        func_02fabcec(p);
        result = func_02fae330(FPTR(p, 0));
        F32(p, 0x38) = 0;
        func_037c57e8(p + 0x44);
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02face7c
extern int func_02fae558(u8* p, u32 a, u32 b, u32 c, u32 extra);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
int ARM7i_02FACE7C(u8* p, u32 a, u32 b, u32 c, u16 extra)
{
    int result = c;
    if (F32(p, 0x34) == 0)
        result = -1;
    else {
        func_037c5794(p + 0x44);
        result = func_02fae558(FPTR(p, 0), a, b, c, extra);
        func_037c57e8(p + 0x44);
    }
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02facedc
extern int func_02fae844(u8* p, u32 value);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
int ARM7i_02FACEDC(u8* p, u32 value)
{
    int result = value;
    if (F32(p, 0x34) == 0)
        result = -1;
    else {
        func_037c5794(p + 0x44);
        result = func_02fae844(FPTR(p, 0), result);
        func_037c57e8(p + 0x44);
    }
    return result;
}
#endif
#if ARM7I_FUNCTION == 0x02fae61c
extern int func_03041430(int flag);
extern void func_03041614(int value, int flag);
extern u8* func_0304177c(int value);
extern void func_037c75d4(void* dst, int value, u32 size);
extern void func_03042624(u8* p, int slot, int size, int mode);
int ARM7i_02FAE61C(u8* p, u8 value)
{
    int flag = 1;
    int handle = func_03041430(flag);
    if (handle == 0) goto done;
    func_03041614(handle, flag);
    u8* dst = func_0304177c(handle);
    func_037c75d4(dst, 0, 1);
    *dst = value;
    p[0x26] = value;
    func_03042624(p, handle, 0x12, 3);
done:
    return handle == 0 ? 2 : handle;
}
#endif
#if ARM7I_FUNCTION == 0x02facf24
extern int func_02fae684(void* object, int value);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
int ARM7i_02FACF24(u8* p, int value)
{
    int result = value;
    if (F32(p, 0x34) == 0) result = -1;
    else {
        func_037c5794(p + 0x44);
        result = func_02fae684(FPTR(p, 0), result);
        func_037c57e8(p + 0x44);
    }
    return result;
}
#endif
#if ARM7I_FUNCTION == 0x02fad070
extern int func_02faefe0(void* object, int value);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
int ARM7i_02FAD070(u8* p, int value)
{
    int result = value;
    if (F32(p, 0x34) == 0) result = -1;
    else {
        func_037c5794(p + 0x44);
        result = func_02faefe0(FPTR(p, 0), result);
        func_037c57e8(p + 0x44);
    }
    return result;
}
#endif
#if ARM7I_FUNCTION == 0x02fabb98
int ARM7i_02FABB98(u8* p, u32 index)
{
    int flag = 0;
    int result = 0;
    if (D.w0 != 0) flag = 1;
    else if (F32(p, 0x50c) == index) F32(p, 0x528) = 1;
    else if (p[0xb4] == 2) flag = 1;
    else if (p[0x4fc + p[index + 0x501]] < p[0x500]) result = 1;
    if (flag != 0) F32(p, 0x510) = 1;
    return result;
}
#endif
#if ARM7I_FUNCTION == 0x02fad8f0
extern int func_02faf178(void* object, u32 value);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
int ARM7i_02FAD8F0(u8* p, u32 value)
{
    int result = 0;
    func_037c5794(p + 0x44);
 if (F32(p, 0) != 0 && func_02faf178(FPTR(p, 0), value & 0xff) != 0)
  result = 0;
 else
  result = -1;
    func_037c57e8(p + 0x44);
    return result;
}
#endif
#if ARM7I_FUNCTION == 0x02faddf0
void ARM7i_02FB01D4(u8* base, int i, u32 c);
void ARM7i_02FADDF0(u8* p)
{
    ARM7i_02FB01D4(FPTR(p, 0x3c), F32(p, 0x4dc), 0xb);
    ARM7i_02FB01D4(FPTR(p, 0x3c), F32(p, 0x4e0), 0xb);
    ARM7i_02FB01D4(FPTR(p, 0x3c), F32(p, 0x4e4), 0xb);
    ARM7i_02FB01D4(FPTR(p, 0x3c), F32(p, 0x4e8), 0xb);
}
#endif
#if ARM7I_FUNCTION == 0x02fb0188
extern void func_02fb0088(u8* base, u8* entry, u32 value);
void ARM7i_02FB0188(u8* p)
{
    ARM7i_02FB0148(p);
    for (int i = 0; i < 9; i++) {
        if (F16(p, i * 0x70) != 0)
            func_02fb0088(p, p + i * 0x70, 0);
    }
}
#endif
#if ARM7I_FUNCTION == 0x02fadf28
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern void func_02fac250(u32 object, int state);
void ARM7i_02FADF28(u8* p)
{
    if (p != 0) {
        func_037c5794(p + 0x2c);
        F32(p, 4) = 0;
        F8(p, 0x10) = 0;
        for (int i = 0; i < 4; i++) F16(p, 8 + i * 2) = 0;
        func_037c57e8(p + 0x2c);
        func_02fac250(F32(p, 0x14), 1);
    }
}
#endif
