/* ARM7i autoload-1 functions 0x02fb2d9c..0x02fb9e28, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

/* Field access at ROM-observed byte offsets. */
#define F8(p, off) (*(u8*)((u8*)(p) + (off)))
#define F16(p, off) (*(u16*)((u8*)(p) + (off)))
#define F32(p, off) (*(u32*)((u8*)(p) + (off)))
#define FPTR(p, off) (*(u8**)((u8*)(p) + (off)))

#if ARM7I_FUNCTION == 0x02fb6714
extern int func_02fb6610(void* p, int mode);
int ARM7i_Mode3_02FB6714(void* p)
{
    return func_02fb6610(p, 3);
}
#endif

#if ARM7I_FUNCTION == 0x02fb6748
extern int func_02fb6610(void* p, int mode);
int ARM7i_Mode2_02FB6748(void* p)
{
    return func_02fb6610(p, 2);
}
#endif

#if ARM7I_FUNCTION == 0x02fb6724
extern int func_02fb6610(void* p, int mode);
int ARM7i_Mode1Failed_02FB6724(void* p)
{
    int result = 1;
    if (func_02fb6610(p, result) != 0)
        result = 0;
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fb80d4
extern int func_02fb7b04(void* p);
int ARM7i_ClearAt4C_02FB80D4(u8* p)
{
    return func_02fb7b04(p + 0x4c);
}
#endif

#if ARM7I_FUNCTION == 0x02fb9448
extern int func_02fbe818(int a);
int ARM7i_CallZero_02FB9448(void)
{
    return func_02fbe818(0);
}
#endif

#if ARM7I_FUNCTION == 0x02fb5394
extern void func_037c7668(const void* src, void* dst, u32 size);
void ARM7i_Copy_02FB5394(void* dst, const void* src, u32 size)
{
    func_037c7668(src, dst, size);
}
#endif

#if ARM7I_FUNCTION == 0x02fb80bc
extern int func_02fb7564(void* a, void* b);
struct ARM7iPair { void* a; u8* b; };
int ARM7i_Call7564_02FB80BC(struct ARM7iPair* p)
{
    return func_02fb7564(p->a, p->b + 0x4c);
}
#endif

#if ARM7I_FUNCTION == 0x02fb9680
int ARM7i_Flag8_02FB9680(void* p)
{
    return (F8(FPTR(p, 4), 11) & 8) ? 1 : 0;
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

#if ARM7I_FUNCTION == 0x02fb9cf8
extern u8 data_02fcb938[];
extern int func_02fb9cd4(void* table, int key);
int ARM7i_LookupB938_02FB9CF8(int key)
{
    return func_02fb9cd4(data_02fcb938, key);
}
#endif

#if ARM7I_FUNCTION == 0x02fb51e4
extern int func_02fb9cf8(int key);
extern void func_02fb5254(int a, int flags);
void ARM7i_Print_02FB51E4(int key, int flags)
{
    func_02fb5254(func_02fb9cf8(key), flags);
}
#endif

#if ARM7I_FUNCTION == 0x02fb5370
int ARM7i_StrCopy_02FB5370(u8* dst, u8* src)
{
    int i = 0;
    do {
        dst[i] = src[i];
    } while (src[i++] != 0);
    return i;
}
#endif

#if ARM7I_FUNCTION == 0x02fb7540
void ARM7i_MarkE5_02FB7540(u8* p, int count)
{
    if (count == 0)
        return;
    while (count != 0) {
        *p = 0xe5;
        p -= 32;
        count--;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb95e0
extern void func_02fb954c(void* p);
extern void func_02fbe754(void* p);
void ARM7i_Free_02FB95E0(void* p)
{
    if (p != 0) {
        func_02fb954c(FPTR(p, 4));
        func_02fbe754(p);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb9698
int ARM7i_Flag10_02FB9698(void* p)
{
    if (F32(p, 0x14) != 0 || (F8(FPTR(p, 4), 11) & 0x10))
        return 1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb5478
extern int func_02fb5404(void* p);
extern int func_02fbe514(int a);
int ARM7i_Open_02FB5478(void* p)
{
    int result = func_02fb5404(p);
    if (result < 0 || func_02fbe514(result) == 0)
        return -1;
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fb5254
extern void* func_02fbb420(int a);
extern void func_02fbc844(const void* p);
extern u8 data_02fcbf48[];
extern u8 data_02fcbf4c[];
void ARM7i_Print_02FB5254(int a, int flags)
{
    func_02fbc844(func_02fbb420(a));
    if (flags & 1)
        func_02fbc844(data_02fcbf48);
    if (flags & 2)
        func_02fbc844(data_02fcbf4c);
}
#endif

#if ARM7I_FUNCTION == 0x02fb522c
extern int func_02fb5294(int a, u8* buf);
extern void func_02fb5254(int a, int flags);
void ARM7i_Print_02FB522C(int a, int flags)
{
    u8 buf[16];
    func_02fb5254(func_02fb5294(a, buf), flags);
}
#endif

#if ARM7I_FUNCTION == 0x02fb5200
extern int func_02fb9cf8(int key);
extern void* func_02fbb420(int a);
extern void func_02fbc844(const void* p);
extern void func_02fb5254(int a, int flags);
void ARM7i_Print_02FB5200(int key, int a, int flags)
{
    func_02fbc844(func_02fbb420(func_02fb9cf8(key)));
    func_02fb5254(a, flags);
}
#endif

#if ARM7I_FUNCTION == 0x02fb5318
u8* ARM7i_FindByte_02FB5318(u8* s, int c)
{
    while (s != 0 && *s != 0) {
        if (c == *s)
            return s;
        s++;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb5344
extern int func_02fb9cf8(int key);
extern u8* func_02fb5318(int s, int c);
int ARM7i_Has65_02FB5344(int c)
{
    return func_02fb5318(func_02fb9cf8(0x65), c) != 0 ? 1 : 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb8000
extern int func_02fb9cf8(int key);
extern u8* func_02fb5318(int s, int c);
int ARM7i_Has66_02FB8000(int c)
{
    return func_02fb5318(func_02fb9cf8(0x66), c) != 0 ? 1 : 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb91f8
extern int func_02fb9224(int a, int b);
int ARM7i_Advance_02FB91F8(u32* p)
{
    int next = func_02fb9224(p[0], p[3]);
    if (next != 0) {
        p[3] = next;
        return 1;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb6e84
extern int func_02fbe44c(int a, int b, int c);
int ARM7i_Check_02FB6E84(u32* p)
{
    int result = func_02fbe44c(p[13], 5, 0);
    if (result == 1 && p[0] != 0)
        p[1] = 1;
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fb53ac
extern void func_02fb53ec(u8* dst, int value, int count);
void ARM7i_CopyPadded_02FB53AC(u8* dst, const u8* src, int count)
{
    func_02fb53ec(dst, 0x20, count);
    while (count-- != 0) {
        u8 c = *src;
        if (c != 0) {
            *dst++ = c;
            src++;
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb6cc4
extern void func_02fbe3f0(int code);
extern int func_02fb6d04(void* p, int a, int b, int c);
int ARM7i_Call6D04_02FB6CC4(void* p, int b)
{
    if (p == 0 || !(F32(p, 0x4b0) & 1)) {
        func_02fbe3f0(0x34);
        return 0;
    }
    return func_02fb6d04(p, 0, b, 1);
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

#if ARM7I_FUNCTION == 0x02fb6c80
extern void* func_02fb288c(int index);
extern void func_02fbe3f0(int code);
extern int func_02fb6d04(void* p, int a, int b, int c);
int ARM7i_Call6D04_02FB6C80(int index)
{
    void* p = func_02fb288c(index);
    if (p == 0 || !(F32(p, 0x4b0) & 1)) {
        func_02fbe3f0(0x34);
        return 0;
    }
    return func_02fb6d04(p, 1, 0, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02fb74fc
u8 ARM7i_Checksum_02FB74FC(const u8* name)
{
    u8 i;
    u8 sum;
    sum = i = 0;
    for (; i < 11; i++)
        sum = (((sum & 1) << 7) | ((sum & 0xfe) >> 1)) + name[i];
    return sum;
}
#endif

#if ARM7I_FUNCTION == 0x02fb802c
extern int func_02fb7fd8(const u8* s, int n);
int ARM7i_IsDot_02FB802C(const u8* s)
{
    if (s[0] == '.') {
        if (s[1] == 0 || func_02fb7fd8(s + 1, 10) != 0)
            return 1;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb8070
extern int func_02fb7fd8(const u8* s, int n);
int ARM7i_IsDotDot_02FB8070(const u8* s)
{
    if (s[0] == '.' && s[1] == '.') {
        if (s[2] == 0 || func_02fb7fd8(s + 2, 9) != 0)
            return 1;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9404
extern void* func_02fbe754(void* p);
extern void* func_02fbe818(int a);
void* ARM7i_Create_02FB9404(void)
{
    void* p = func_02fbe754(0);
    if (p != 0) {
        void* q = func_02fbe818(0);
        FPTR(p, 4) = q;
        if (q == 0) {
            func_02fbe754(p);
            p = 0;
        }
    }
    return p;
}
#endif

#if ARM7I_FUNCTION == 0x02fb56b4
extern int func_02fb9cf8(int key);
extern int func_02fb5604(int s, int c);
int ARM7i_Has67or68_02FB56B4(int c)
{
    if (func_02fb5604(func_02fb9cf8(0x67), c) != 0 || func_02fb5604(func_02fb9cf8(0x68), c) != 0)
        return 1;
    return 0;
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

#if ARM7I_FUNCTION == 0x02fb6b70
extern u8* data_02fdcd00;
extern void* func_02fb288c(int index);
extern void func_02fb2910(int index);
extern void func_02fbc828(void* lock);
int ARM7i_Unlock_02FB6B70(int index)
{
    void* p = func_02fb288c(index);
    if (p != 0 && F32(p, 4) != 0)
        func_02fb2910(index);
    func_02fbc828(FPTR(FPTR(data_02fdcd00 + index * 4, 0x2e4), 0x4d4));
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb3218
extern u8 data_02fd410c[];
extern int func_02fb326c(int index, int value, int* out);
int ARM7i_ForEach_02FB3218(void)
{
    int value = 0;
    int i;
    for (i = 0; i < (int)F32(data_02fd410c, 0x290); i++) {
        if (func_02fb326c(i, value, &value) == 0)
            return 0;
    }
    return 1;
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

#if ARM7I_FUNCTION == 0x02fb7e18
extern int func_030435c8(u8* s, int c);
extern int func_030430cc(void* a, u8* s, int b);
int ARM7i_Call30CC_02FB7E18(void* a, u8* s, int b)
{
    u8 c;
    int result;
    if (func_030435c8(s, 0xe5) != 0)
        return 0;
    c = *s;
    if (c == 5)
        *s = 0xe5;
    result = func_030430cc(a, s, b);
    *s = c;
    return result;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9458
extern u8* data_02fdcd00;
extern void func_02fbe754(void* p);
void ARM7i_FreeMatching_02FB9458(int key)
{
    int i = 0;
    u32* e = (u32*)FPTR(data_02fdcd00, 0xfc);
    if ((int)F32(data_02fdcd00, 0x10) > 0) {
        for (; i < (int)F32(data_02fdcd00, 0x10); i++, e += 8) {
            if (e[0] == key)
                func_02fbe754(e);
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb5180
extern u8 data_02fdcd04[];
extern u8 data_02fdcd1c[];
extern void func_037c5770(void* p);
void* ARM7i_Alloc_02FB5180(void)
{
    int i;
    for (i = 0; i < 9; i++) {
        u8* e = data_02fdcd04 + i * 28;
        if (F32(e, 0x18) != 1) {
            F32(data_02fdcd1c, i * 28) = 1;
            func_037c5770(e);
            return e;
        }
    }
    return 0;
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

#if ARM7I_FUNCTION == 0x02fb6ab8
extern u8* data_02fdcd00;
extern int func_02fbe514(int index);
extern void func_02fbe3f0(int code);
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern int func_02fb6c80(int index);
int ARM7i_Lock_02FB6AB8(int index)
{
    if (func_02fbe514(index) == 0) {
        func_02fbe3f0(11);
    } else {
        func_02fbc81c(FPTR(FPTR(data_02fdcd00 + index * 4, 0x2e4), 0x4d4));
        if (func_02fb6c80(index) != 0)
            return 1;
        func_02fbc828(FPTR(FPTR(data_02fdcd00 + index * 4, 0x2e4), 0x4d4));
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9188
extern int func_02fb9698(void* p);
extern void func_02fbe3f0(int code);
extern u32 func_02fba890(void* a, void* b);
extern int func_02fb29dc(void* a, u32 n);
int ARM7i_Resolve_02FB9188(void** p)
{
    u32 n;
    if (func_02fb9698(p) == 0) {
        func_02fbe3f0(0x67);
        return 0;
    }
    if (p[5] == 0) {
        n = func_02fba890(p[0], p[1]);
        if (n < 2 || n > F32(p[0], 0x38)) {
            func_02fbe3f0(0x65);
            return 0;
        }
        return func_02fb29dc(p[0], n);
    }
    return (int)p[2];
}
#endif

#if ARM7I_FUNCTION == 0x02fb5404
extern int func_030435c8(u8* s, int c);
extern int func_02fbab90(u8* s, int base);
extern void func_02fbe3f0(int code);
int ARM7i_DriveIndex_02FB5404(u8* path)
{
    int drive;
    if (path[0] == 0 && path[1] == 0)
        return -2;
    if (func_030435c8(path + 2, ':') != 0) {
        drive = func_02fbab90(path, 'A');
        if (drive < 0 || drive > 25) {
            func_02fbe3f0(11);
            return -1;
        }
        return drive;
    }
    return -2;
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

#if ARM7I_FUNCTION == 0x02fb62f4
extern void func_02fbe3f0(int code);
extern int func_02fb606c(void* file, int offset, int* out, int whence);
int ARM7i_Seek_02FB62F4(void* file, int offset, int whence)
{
    int result;
    if (whence == 0) {
        if (offset < 0) {
            func_02fbe3f0(9);
            return -1;
        }
    } else if (whence == 1) {
        if (offset < 0) {
            offset = -offset;
            whence = 3;
        }
    } else if (whence == 2) {
        if (offset <= 0) {
            offset = -offset;
        } else {
            func_02fbe3f0(9);
            return -1;
        }
    }
    if (func_02fb606c(file, offset, &result, whence) != 0)
        return result;
    return -1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb4c30
extern u8* data_02fdcd00;
extern void func_02fbe3f0(int code);
extern void*** func_02fb6440(void* a, int mode);
extern int func_02fb4b70(void* p);
extern int func_02fb6b70(int index);
int ARM7i_Close_02FB4C30(void* a)
{
    int result;
    void*** p;
    if (data_02fdcd00 == 0)
        return 0;
    result = 0;
    func_02fbe3f0(0);
    p = func_02fb6440(a, 3);
    if (p != 0) {
        int index = F32(**p, 0x34);
        result = func_02fb4b70(p);
        if (func_02fb6b70(index) == 0)
            result = -1;
        return result;
    }
    return result;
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

#if ARM7I_FUNCTION == 0x02fb9604
extern void func_02fb5394(void* dst, const void* src, u32 size);
void ARM7i_CopyEntry_02FB9604(u8* dst, u8* src)
{
    func_02fb5394(dst, src, 8);
    if (dst[0] == 5)
        dst[0] = 0xe5;
    func_02fb5394(dst + 8, src + 8, 3);
    dst[11] = src[11];
    func_02fb5394(dst + 12, src + 12, 8);
    F16(dst, 22) = F16(src, 22);
    F16(dst, 24) = F16(src, 24);
    F16(dst, 20) = F16(src, 20);
    F16(dst, 26) = F16(src, 26);
    F32(dst, 28) = F32(src, 28);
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

#if ARM7I_FUNCTION == 0x02fb9c54
void ARM7i_Geometry_02FB9C54(u32 size, u32* perCluster, u32* rootEntries)
{
    u32 cluster;
    u32 root;
    if (size <= 1000) {
        cluster = 1;
        root = 32;
    } else {
        root = 512;
        if (size <= 0x2800)
            cluster = 4;
        else if (size <= 0x8000)
            cluster = 8;
        else if (size <= 0x40000)
            cluster = 4;
        else if (size <= 0x80000)
            cluster = 8;
        else if (size <= 0x100000)
            cluster = 16;
        else if (size <= 0x1000000)
            cluster = 8;
        else if (size <= 0x2000000)
            cluster = 16;
        else if (size <= 0x4000000)
            cluster = 32;
        else
            cluster = 64;
    }
    *perCluster = cluster;
    *rootEntries = root;
}
#endif

#if ARM7I_FUNCTION == 0x02fb6a34
extern u8* data_02fdcd00;
extern int func_02fb54a8(int* drive, u8* path);
extern void func_02fbe3f0(int code);
extern void func_02fbc81c(void* lock);
extern void func_02fbc828(void* lock);
extern int func_02fb6c80(int index);
int ARM7i_LockPath_02FB6A34(u8* path)
{
    int drive;
    if (func_02fb54a8(&drive, path) != 0) {
        func_02fbc81c(FPTR(FPTR(data_02fdcd00 + drive * 4, 0x2e4), 0x4d4));
        if (func_02fb6c80(drive) != 0)
            return drive;
        func_02fbc828(FPTR(FPTR(data_02fdcd00 + drive * 4, 0x2e4), 0x4d4));
        return -1;
    }
    func_02fbe3f0(11);
    return -1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb7b6c
struct ARM7iTimer { u32 count; u32 state; u32 current; u32 next; u32 pending; };
void ARM7i_Tick_02FB7B6C(struct ARM7iTimer* t)
{
    u32 next;
    if (t->count == 0)
        return;
    t->count--;
    if (t->pending != 0 && t->state == 0) {
        next = t->next;
        t->next = t->pending;
        t->pending = 0;
        t->state = 15;
        t->current = next;
        return;
    }
    next = t->next;
    if (next != 0 && t->state == 0) {
        t->pending = 0;
        t->next = 0;
        t->state = 15;
        t->current = next;
        return;
    }
    if (t->state != 0)
        t->state--;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9104
extern u32* func_02fb9404(void);
extern void* func_02fb9374(u8* volume, int a, int b);
extern void func_02fb954c(void* p);
extern void func_02fb92f4(void* node, u8* volume, int a, int b);
u32* ARM7i_OpenRoot_02FB9104(u8* volume)
{
    void* node;
    u32* h = func_02fb9404();
    if (h == 0)
        return 0;
    h[0] = (u32)volume;
    node = func_02fb9374(volume, 0, 0);
    if (node != 0) {
        func_02fb954c((void*)h[1]);
        h[1] = (u32)node;
    } else {
        func_02fb92f4((void*)h[1], volume, 0, 0);
    }
    h[0] = (u32)volume;
    h[2] = F32(volume, 0x2c);
    h[3] = F32(volume, 0x2c);
    h[4] = 0;
    h[5] = 1;
    return h;
}
#endif
