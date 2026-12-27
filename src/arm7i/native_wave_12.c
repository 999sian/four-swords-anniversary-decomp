/* ARM7i functions of partition 12, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* message);

#if ARM7I_FUNCTION == 0x02f8b108
void ARM7i_Notify_02F8B108(u16 a, u16 b)
{
    u16* m = func_037dd618();
    m[0] = 8;
    m[1] = 1;
    m[4] = 0;
    m[2] = a;
    m[3] = b;
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f8bc3c
void ARM7i_Notify_02F8BC3C(u16 a, u16 b)
{
    u16* m = func_037dd618();
    m[0] = 11;
    m[1] = 1;
    m[2] = a;
    m[3] = b;
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02f98e78
extern u8* data_0380fff4;
u16 ARM7i_Get_02F98E78(int i)
{
    return *(u16*)(*(u8**)(data_0380fff4 + 0x31c) + i * 0x1c);
}
#endif

#if ARM7I_FUNCTION == 0x02fb6714
extern void func_02fb6610(void* a, int b);
void ARM7i_Call_02FB6714(void* a)
{
    func_02fb6610(a, 3);
}
#endif

#if ARM7I_FUNCTION == 0x02f8c1cc
extern int func_02f8c21c(u8* req, int zero, u16* out);
void ARM7i_Report_02F8C1CC(u8* req)
{
    u16 id = *(u32*)(req + 4);
    u16 value;
    if (func_02f8c21c(req, 0, &value) == 1) {
        u16* m = func_037dd618();
        m[0] = 13;
        m[1] = 0;
        m[4] = id;
        m[5] = value;
        func_037dd5cc(m);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f8dfc0
extern u8 data_02fce79c[];
extern void func_02f8ef38(u16 id);
void ARM7i_Dispatch_02F8DFC0(u8* req)
{
    if (**(u16**)(data_02fce79c + 0x550) == 9)
        func_02f8ef38(*(u32*)(req + 4));
}
#endif

#if ARM7I_FUNCTION == 0x02f9a930
extern u8* data_0380fff4;
extern void func_02f9acf8(void* p);
void ARM7i_Call_02F9A930(void)
{
    func_02f9acf8(data_0380fff4 + 0x3c6);
}
#endif

#if ARM7I_FUNCTION == 0x02f9b4fc
extern void ARM7i_SetAddress_02F96490(void* a, void* b);
void ARM7i_Call_02F9B4FC(u8* a, u16* b)
{
    b[1] = 1;
    ARM7i_SetAddress_02F96490(a + 0x10, b);
}
#endif

#if ARM7I_FUNCTION == 0x02fb9448
extern void func_02fbe818(int a);
void ARM7i_Call_02FB9448(void)
{
    func_02fbe818(0);
}
#endif

#if ARM7I_FUNCTION == 0x02fbc828
extern void func_037c57e8(void);
void ARM7i_Call_02FBC828(void)
{
    func_037c57e8();
}
#endif

#if ARM7I_FUNCTION == 0x02fbe500
extern u8* data_02fdcd00;
u32 ARM7i_Get_02FBE500(void)
{
    return *(u32*)(data_02fdcd00 + 0xc);
}
#endif

#if ARM7I_FUNCTION == 0x02fc464c
extern void func_02fc2edc(void* reg, int value);
void ARM7i_Call_02FC464C(void)
{
    func_02fc2edc((void*)0x04004824, 0x100);
}
#endif

#if ARM7I_FUNCTION == 0x02fbe3f0
extern u8* func_02fbe230(void);
int ARM7i_Set_02FBE3F0(u32 value)
{
    *(u32*)(func_02fbe230() + 4) = value;
    return -1;
}
#endif

#if ARM7I_FUNCTION == 0x03041288
extern void func_037d97ec(u32 a, int b, int c, int d);
void ARM7i_Call_03041288(u32* p)
{
    func_037d97ec(*p, 0x17, 0, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fcc888
int ARM7i_Test_02FCC888(void)
{
    return (*(volatile u32*)0x04004400 & 0x1f) == 0x10;
}
#endif

#if ARM7I_FUNCTION == 0x02fb95e0
extern void func_02fb954c(u32 a);
extern void func_02fbe754(void* p);
void ARM7i_Free_02FB95E0(u32* p)
{
    if (p != 0) {
        func_02fb954c(p[1]);
        func_02fbe754(p);
    }
}
#endif

#if ARM7I_FUNCTION == 0x03041264
extern u8 data_03046d90[];
void ARM7i_Call_03041264(u32* p)
{
    (*(void (**)(u32))(data_03046d90 + 0x60))(p[1]);
}
#endif

#if ARM7I_FUNCTION == 0x02f9b860
extern u8* data_0380fff4;
int ARM7i_Get_02F9B860(int unused, u16* out)
{
    out[1] = 2;
    out[3] = *(u16*)(data_0380fff4 + 0x334);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9bfe0
extern u8* data_0380fff4;
int ARM7i_Get_02F9BFE0(int unused, u16* out)
{
    out[1] = 2;
    out[3] = *(u16*)(data_0380fff4 + 0x34c);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9ba34
extern u8* data_0380fff4;
int ARM7i_Get_02F9BA34(int unused, u16* out)
{
    out[1] = 2;
    out[3] = *(u16*)(data_0380fff4 + 0x322) - 1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x030435c8
int ARM7i_Match_030435C8(u8* p, u32 v)
{
    if (p[1] == 0)
        return v == p[0];
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb9698
int ARM7i_Test_02FB9698(u8* p)
{
    if (*(u32*)(p + 0x14) != 0 || ((*(u8**)(p + 4))[0xb] & 0x10))
        return 1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fcc90c
void ARM7i_Wait_02FCC90C(void)
{
    while ((*(volatile u32*)0x04004400 & 0x80000000) ? 1 : 0)
        ;
}
#endif

#if ARM7I_FUNCTION == 0x02f9bbb0
extern u8* data_0380fff4;
extern void ARM7i_CopyThreeHalfwords(u16* dst, const u16* src);
int ARM7i_Get_02F9BBB0(int unused, u16* out)
{
    out[1] = 4;
    ARM7i_CopyThreeHalfwords(out + 3, (u16*)(data_0380fff4 + 0x3a8));
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc2ff8
extern u16 func_02fc2f10(void);
extern u32 data_02fdd2b0;
void ARM7i_Restore_02FC2FF8(void)
{
    u16 ime = func_02fc2f10();
    u16 old;
    data_02fdd2b0 = 0;
    old = *(volatile u16*)0x04000208;
    *(volatile u16*)0x04000208 = ime;
}
#endif

#if ARM7I_FUNCTION == 0x02fbc354
extern int func_02fbc220(void* p);
extern int func_02fbc490(void* p);
int ARM7i_Check_02FBC354(void* p)
{
    if (func_02fbc220(p) != 0 && func_02fbc490(p) != 0)
        return 1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc4154
extern void func_03043bb4(void* reg, u32 value);
void ARM7i_Set_02FC4154(u32 value)
{
    if (value == 0x200)
        func_03043bb4((void*)0x04004826, 0x200);
    else
        func_03043bb4((void*)0x04004826, (u16)value);
}
#endif

#if ARM7I_FUNCTION == 0x02fbf1dc
extern int func_02fbf214(void);
extern int ARM7i_02FBE40C(void);
extern int ARM7i_Set_02FBE3F0(u32 value);
int ARM7i_Check_02FBF1DC(void)
{
    if (func_02fbf214() == 0) {
        if (ARM7i_02FBE40C() == 0)
            ARM7i_Set_02FBE3F0(0x48);
        return 0;
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9be74
extern u8* data_0380fff4;
extern void func_037c12a0(void);
extern void func_02f95878(void);
int ARM7i_Run_02F9BE74(int unused, u16* out)
{
    out[1] = 1;
    if (*(u16*)(data_0380fff4 + 0x34c) >= 0x20)
        func_037c12a0();
    func_02f95878();
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fcd760
void ARM7i_Add128_02FCD760(u32* p, u32 v)
{
    u32 old = p[0];
    u32 sum = old + v;
    int i;
    p[0] = sum;
    if (sum < old) {
        for (i = 1; i < 4 && ++p[i] == 0; i++)
            ;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f99578
extern void func_037c12a0(void);
extern void func_02f97078(void);
int ARM7i_Run_02F99578(u8* p, u16* out)
{
    out[1] = 1;
    if (*(u16*)(p + 0x10) > 1)
        return 5;
    func_037c12a0();
    if (*(u16*)(p + 0x10) == 1)
        func_02f97078();
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f9b43c
extern u8* data_0380fff4;
extern int ARM7i_SetFlag6_02F963C0(u16 v);
int ARM7i_Run_02F9B43C(u8* p, u16* out)
{
    int r = 1;
    out[1] = 1;
    if (*(u16*)(data_0380fff4 + 0x34c) >= 0x10)
        r = ARM7i_SetFlag6_02F963C0(*(u16*)(p + 0x10));
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fb6cc4
extern int ARM7i_Set_02FBE3F0(u32 value);
extern int func_02fb6d04(void* p, int b, u32 c, int d);
int ARM7i_Call_02FB6CC4(u8* p, u32 arg)
{
    if (p == 0 || !(*(u32*)(p + 0x4b0) & 1)) {
        ARM7i_Set_02FBE3F0(0x34);
        return 0;
    }
    return func_02fb6d04(p, 0, arg, 1);
}
#endif

#if ARM7I_FUNCTION == 0x02f91870
extern u8 data_02fd0d30[];
extern void ARM7i_02FAD070(void* p, int v);
extern void func_02fad744(void* p, int a, int b, int c);
extern void func_02f90a38(int v);
void ARM7i_Start_02F91870(void)
{
    u8* x = *(u8**)(*(u8**)(data_02fd0d30 + 0x2d4) + 0x28);
    ARM7i_02FAD070(x, 0x7f);
    func_02fad744(x, 1, 5, 2);
    func_02f90a38(0x16);
}
#endif

#if ARM7I_FUNCTION == 0x02fc106c
extern u8 data_02fdd2e0[];
extern void func_037c74c8(const void* src, void* dst, u32 size);
extern void ARM7i_Add128_02FCD760(u32* p, u32 v);
extern void func_02fcc708(u32* p);
void ARM7i_Advance_02FC106C(u32 n)
{
    u32 buf[4];
    func_037c74c8(data_02fdd2e0, buf, 16);
    ARM7i_Add128_02FCD760(buf, n << 5);
    func_02fcc708(buf);
}
#endif

#if ARM7I_FUNCTION == 0x02fb15b4
extern u8 data_03046d04[];
extern u32 data_030440b0;
extern u8 data_03046d10[];
extern int ARM7i_02FAB104(u32 a, int b, u32 c, void* d);
void ARM7i_Flush_02FB15B4(void)
{
    u32 x = data_030440b0;
    if (*(u32*)(data_03046d04 + 8) != 0) {
        if (ARM7i_02FAB104(x, 1, *(u32*)(data_03046d04 + 8), data_03046d10) >= 0)
            *(u32*)(data_03046d04 + 8) = 0;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc76b4
int ARM7i_Compare16_02FC76B4(const u16* a, const u16* b)
{
    int d = 0;
    int i;
    for (i = 0; i < 0x7fffffff; i++) {
        d = a[i] - b[i];
        if (d != 0 || a[i] == 0)
            break;
    }
    return d;
}
#endif

#if ARM7I_FUNCTION == 0x02f95878
extern u8* data_0380fff4;
extern void func_02f97a9c(void);
extern void ARM7i_Setup158_02F96C0C(void);
extern void func_02f9760c(void);
extern void func_02f95c10(void);
extern void func_02f95a90(void);
extern void func_02f95ca8(u32 a, u16 b);
extern void func_02f9955c(void);
extern void func_02f9aee0(void);
extern void func_02f992ec(void);
extern void ARM7i_Init_02F966D8(void);
void ARM7i_Start_02F95878(void)
{
    func_02f97a9c();
    ARM7i_Setup158_02F96C0C();
    func_02f9760c();
    func_02f95c10();
    func_02f95a90();
    func_02f95ca8(*(u32*)(data_0380fff4 + 0x31c), *(u16*)(data_0380fff4 + 0x320));
    func_02f9955c();
    func_02f9aee0();
    func_02f992ec();
    ARM7i_Init_02F966D8();
}
#endif

#if ARM7I_FUNCTION == 0x02fb56b4
extern void* func_02fb9cf8(int id);
extern int func_02fb5604(void* a, void* p);
int ARM7i_Check_02FB56B4(void* p)
{
    if (func_02fb5604(func_02fb9cf8(0x67), p) != 0 || func_02fb5604(func_02fb9cf8(0x68), p) != 0)
        return 1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc6a40
int ARM7i_Widen_02FC6A40(u16* dst, const s8* src, int n)
{
    int i;
    for (i = 0; i < n - 1 && src[i] != 0; i++)
        dst[i] = (u8)src[i];
    dst[i] = 0;
    return i;
}
#endif

#if ARM7I_FUNCTION == 0x02fae914
extern int ARM7i_Transfer10To08(void* q, int n);
extern u8* ARM7i_GetWord10_0304177C(void* q);
extern int func_030426dc(u32 a, void* q, u32 r);
int ARM7i_Send_02FAE914(u8* p, void* q, u32 r)
{
    if (ARM7i_Transfer10To08(q, 2) != 0)
        return 2;
    ARM7i_GetWord10_0304177C(q)[1] = 2;
    return func_030426dc(*(u32*)(p + 0x14), q, r);
}
#endif

#if ARM7I_FUNCTION == 0x02f9be20
extern u8* data_0380fff4;
extern void func_037c133c(int v);
int ARM7i_Run_02F9BE20(int unused, u16* out)
{
    out[1] = 1;
    if (*(u16*)(data_0380fff4 + 0x34c) == 0x10 || (*(u16*)(data_0380fff4 + 0x34c) == 0x20 && *(u16*)(data_0380fff4 + 0x356) == 0)) {
        func_037c133c(0x20);
        return 0;
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb3218
extern u8 data_02fd410c[];
extern int func_02fb326c(int i, u32 v, u32* out);
int ARM7i_All_02FB3218(void)
{
    u32 v = 0;
    int i;
    for (i = 0; i < *(int*)(data_02fd410c + 0x290); i++) {
        if (func_02fb326c(i, v, &v) == 0)
            return 0;
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb0f30
extern int func_03040fe0(u32 a, int b, void* c, int d, int e, int f);
int ARM7i_Close_02FB0F30(u8* p)
{
    u32 out;
    void (*cb)(u32) = *(void (**)(u32))(p + 0x2ec);
    if (cb != 0)
        cb(*(u32*)(p + 0x40));
    return func_03040fe0(*(u32*)(p + 0x2c), 0x440, &out, 4, 0x259, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fc7f84
extern void* func_02fc7764(void* a, u32* out, int b, void* p);
extern void func_02fc6d10(u32 a, int b);
extern u32 func_02fb833c(void* r);
extern void func_02fc70a0(u32 a, u32 b, int c, void* d);
extern void ARM7i_Check_02FC6D98(u32 a);
void ARM7i_Run_02FC7F84(u8* p)
{
    u32 out;
    void* r = func_02fc7764(p + 0x10, &out, 2, p);
    if (r != 0) {
        func_02fc6d10(out, 0);
        func_02fc70a0(func_02fb833c(r), out, 1, p + 4);
        ARM7i_Check_02FC6D98(out);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02f95d24
extern u8* data_0380fff4;
extern u16* ARM7i_CopyThreeHalfwords(u16* dst, const u16* src);
int ARM7i_SetMac_02F95D24(u16* mac)
{
    if (mac[0] & 1)
        return 5;
    ARM7i_CopyThreeHalfwords((u16*)(data_0380fff4 + 0x324), mac);
    ARM7i_CopyThreeHalfwords((u16*)0x04808018, mac);
    *(u32*)(data_0380fff4 + 0x340) |= 2;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fae8b8
extern void* func_03041430(int n);
extern void ARM7i_AddWord08(void* q, int n);
extern u8* ARM7i_GetWord10_0304177C(void* q);
extern int func_03042624(u32 a, void* q, int b, int c);
int ARM7i_Send_02FAE8B8(u32 a, int flag)
{
    void* q = func_03041430(1);
    u8* w;
    if (q == 0)
        return 2;
    ARM7i_AddWord08(q, 1);
    w = ARM7i_GetWord10_0304177C(q);
    *w = flag == 1 ? 1 : 0;
    return func_03042624(a, q, 0x20, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fbe06c
struct ARM7iNode { struct ARM7iNode* next; struct ARM7iNode* prev; u32 w8; u32 state; };
struct ARM7iNodeList { u8 pad[0x10]; struct ARM7iNode* current; struct ARM7iNode* head; };
void ARM7i_Requeue_02FBE06C(struct ARM7iNodeList* list, struct ARM7iNode* n)
{
    if (n->next != 0)
        n->next->prev = n->prev;
    if (n->prev != 0)
        n->prev->next = n->next;
    if (list->current == n)
        list->current = n->next;
    n->state = 2;
    n->prev = 0;
    if (list->head != 0)
        list->head->prev = n;
    n->next = list->head;
    list->head = n;
}
#endif

#if ARM7I_FUNCTION == 0x02fbd48c
extern u8* data_02fdcd00;
extern void ARM7i_02FBC81C(u32 a);
extern void ARM7i_Call_02FBC828(u32 a);
void ARM7i_Release_02FBD48C(u32* item)
{
    u8* g;
    ARM7i_02FBC81C(*(u32*)(data_02fdcd00 + 0x358));
    g = data_02fdcd00;
    item[0] = *(u32*)(g + 0x2b4);
    *(u32**)(g + 0x2b4) = item;
    item[3] = 0;
    *(u32*)(g + 0x2bc) += 1;
    *(u32*)(g + 0x2c0) -= 1;
    ARM7i_Call_02FBC828(*(u32*)(data_02fdcd00 + 0x358));
}
#endif

#if ARM7I_FUNCTION == 0x02f90b98
extern u8 data_02fd1204[];
extern int func_037c6ec0(void);
extern int func_037c55cc(void* queue, void* out, int flags);
extern void func_037c6ed4(int s);
u16* ARM7i_Take_02F90B98(u16 v)
{
    u16* m = 0;
    int s = func_037c6ec0();
    if (func_037c55cc(data_02fd1204, &m, 0) == 0) {
        func_037c6ed4(s);
        return 0;
    }
    *m = v | 0x4000;
    func_037c6ed4(s);
    return m;
}
#endif

#if ARM7I_FUNCTION == 0x02fc40f0
extern void func_03043bb4(void* reg, u32 value);
extern void func_02fc3bb8(int v);
extern void func_02fc49bc(u32 a, int b, int c);
extern u8* data_02fcc1cc;
u16 ARM7i_Reset_02FC40F0(void)
{
    func_03043bb4((void*)0x04004804, 0);
    func_03043bb4((void*)0x04004806, 0);
    func_02fc3bb8(7);
    func_02fc49bc(0xf9ff0008, 0, 0);
    return *(u32*)(data_02fcc1cc + 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02f97644
extern void ARM7i_02FA1B90(u32 a, int b, u32* out);
extern void ARM7i_WriteRf_02F974E0(u32 reg, u32 v);
void ARM7i_InitRf_02F97644(void)
{
    u32 v;
    u32 i;
    u32 a;
    *(volatile u16*)0x04808160 = 0x100;
    v = 0;
    for (i = 0, a = 0x64; i < 0x69; i++, a++) {
        ARM7i_02FA1B90(a, 1, &v);
        ARM7i_WriteRf_02F974E0(i, v);
    }
    ARM7i_WriteRf_02F974E0(0x5a, 2);
}
#endif

#if ARM7I_FUNCTION == 0x02fb1058
extern int func_037c6ec0(void);
extern void func_037c6ed4(int s);
extern void func_037c513c(int ticks);
int ARM7i_WaitFlags_02FB1058(u8* p, u32 mask, int count)
{
    int s = func_037c6ec0();
    while ((*(u32*)(p + 0x10) & mask) == 0 && --count != 0)
        func_037c513c(1);
    *(u32*)(p + 0x10) &= ~mask;
    func_037c6ed4(s);
    return count == 0 ? 1 : 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f94514
extern u8 data_02fced30[];
extern u32* ARM7i_02F94580(void);
extern int func_037c5540(void* queue, void* message, int flags);
int ARM7i_Post_02F94514(u32 v)
{
    u8* base = data_02fced30;
    u32* m = ARM7i_02F94580();
    if (m == 0)
        return -1;
    m[0] = 4;
    m[1] = v;
    m[2] = 0;
    if (func_037c5540(base + 0x21f8, m, 0) == 0)
        func_037c5540(base + 0x35f4, m, 1);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbc2b4
int ARM7i_Count_02FBC2B4(u8* p)
{
    u32 i;
    u32 count = 0;
    u32 v;
    for (i = 2; i <= *(u32*)(p + 0x38); i++) {
        if ((*(int (**)(void*, u32, u32*))(*(u8**)(p + 0x570) + 0xc))(p, i, &v) == 0)
            return 0;
        if (v == 0)
            count++;
    }
    *(u32*)(p + 0x84) = count;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02faee28
int ARM7i_ValidRate_02FAEE28(u8* p, u32 v)
{
    int r = 1;
    switch (p[0x27]) {
    case 1:
        if (v < 4 || v > 11)
            r = 0;
        break;
    case 4:
        if (v > 3)
            r = 0;
        break;
    case 5:
        if (v < 4 || v > 11)
            r = 0;
        break;
    case 2:
    case 3:
        if (v > 11)
            r = 0;
        break;
    case 0:
        break;
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fbc90c
u32 ARM7i_FromBcd_02FBC90C(u32 bcd)
{
    u32 r = 0;
    int i;
    u32 m;
    for (i = 0; i < 8; i++) {
        if (((bcd >> (i * 4)) & 0xf) >= 10)
            return 0;
    }
    for (i = 0, m = 1; i < 8; i++) {
        r += m * ((bcd >> (i * 4)) & 0xf);
        m *= 10;
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fb5404
extern int ARM7i_Match_030435C8(const u8* p, u32 v);
extern int func_02fbab90(const u8* p, int base);
extern int ARM7i_Set_02FBE3F0(u32 value);
int ARM7i_DriveIndex_02FB5404(const u8* path)
{
    int n;
    if (path[0] == 0 && path[1] == 0)
        return -2;
    if (ARM7i_Match_030435C8(path + 2, ':') != 0) {
        n = func_02fbab90(path, 'A');
        if (n >= 0 && n <= 0x19)
            return n;
        ARM7i_Set_02FBE3F0(0xb);
        return -1;
    }
    return -2;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0e70
extern u8 data_02fdd344[];
extern u8 data_02fdd364[];
extern int func_037c5540(void* queue, void* message, int flags);
extern int func_037c55cc(void* queue, void* out, int flags);
struct ARM7iCall_02FC0E70 { u32 a, b, c, w0c, w10, e, command, d; };
u32 ARM7i_Call_02FC0E70(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    void* reply;
    struct ARM7iCall_02FC0E70 msg;
    if (b == 0)
        return 0x200;
    msg.a = a;
    msg.b = b;
    msg.c = c;
    msg.d = d;
    msg.e = e;
    msg.command = 0xa2;
    reply = &msg;
    func_037c5540(data_02fdd344, &msg, 1);
    func_037c55cc(data_02fdd364, &reply, 1);
    return (u32)reply;
}
#endif

#if ARM7I_FUNCTION == 0x02f938b4
extern u8 data_02fd0d30[];
extern int func_02fad228(void* dev, void* msg);
extern void func_02f90a38(int v);
void ARM7i_Request_02F938B4(u32* req)
{
    struct { u32 command; u32 arg; } msg;
    u16 status[2];
    u8* dev = *(u8**)(*(u8**)(data_02fd0d30 + 0x2d4) + 0x28);
    u16 result;
    *(u32*)(data_02fd0d30 + 0x2e0) = req[2];
    msg.command = 0xe;
    msg.arg = req[1];
    result = 0;
    if (func_02fad228(dev, &msg) != 0)
        result = 9;
    if (req[2] != 0) {
        status[0] = 0x1a;
        status[1] = result;
        ((void (*)(u16*))req[2])(status);
    }
    func_02f90a38(0x1a);
}
#endif

#if ARM7I_FUNCTION == 0x02fb4c30
extern u8* data_02fdcd00;
extern int ARM7i_Set_02FBE3F0(u32 value);
extern void* func_02fb6440(void* a, int b);
extern int func_02fb4b70(void* x);
extern int func_02fb6b70(u32 v);
int ARM7i_Open_02FB4C30(void* a)
{
    int r;
    void* x;
    u32 v;
    if (data_02fdcd00 == 0)
        return 0;
    r = 0;
    ARM7i_Set_02FBE3F0(0);
    x = func_02fb6440(a, 3);
    if (x != 0) {
        v = *(u32*)(**(u8***)x + 0x34);
        r = func_02fb4b70(x);
        if (func_02fb6b70(v) == 0)
            r = -1;
        return r;
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fc443c
extern void func_02fc4b50(void);
extern void ARM7i_02FC2F28(void* reg, u32 mask);
extern void func_03043bb4(void* reg, u32 value);
extern void func_03043be0(int v);
extern void func_02fc49bc(u32 a, int b, int c);
extern u8* data_02fcc1cc;
u16 ARM7i_Reset_02FC443C(void)
{
    func_02fc4b50();
    ARM7i_02FC2F28((void*)0x04004822, 0xfeff);
    func_03043bb4((void*)0x04004804, 0);
    func_03043bb4((void*)0x04004806, 0);
    func_03043be0(0x73);
    func_02fc49bc(0xf9ff0008, 0, 0);
    return *(u32*)(data_02fcc1cc + 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02f920c8
extern u8 data_02fd10b0[];
extern int func_037c7798(const void* a, const void* b, u32 n);
u8* ARM7i_FindEntry_02F920C8(u8* p, int len, int index)
{
    int i;
    u8* g;
    u8* end;
    end = p + len;
    g = data_02fd10b0;
    for (i = 0; i <= index; i++) {
        u8* next = p + *(u16*)p;
        if (next > end)
            return 0;
        if (i == index)
            break;
        p = next;
    }
    if (*(u16*)p != 0 && func_037c7798(p + 0xc, g + 0xe, *(u32*)(g + 0x30)) == 0)
        return p;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f97abc
extern u8* data_0380fff4;
extern void func_037c7460(const void* src, void* dst, u32 size);
void ARM7i_RingWrite_02F97ABC(const u8* src, u8* dst, u32 len)
{
    u32 first;
    u32 rest;
    len = (len + 1) & ~1;
    if (dst + len > (u8*)0x04805f60) {
        first = (u8*)0x04805f60 - dst;
        rest = len - first;
    } else {
        first = len;
        rest = 0;
    }
    func_037c7460(dst, (void*)src, first);
    if (rest != 0)
        func_037c7460(dst + first - *(u16*)(data_0380fff4 + 0x3de), (void*)(src + first), rest);
}
#endif

#if ARM7I_FUNCTION == 0x02fb2810
extern int func_02fb29dc(void* p);
extern void* func_02fbd4ec(void* p, int x);
extern int ARM7i_Check_02FBF1DC(void* r, u32 n);
extern void func_02fbd30c(void* r);
int ARM7i_Load_02FB2810(u8* p)
{
    void* r;
    u32 i;
    int x = func_02fb29dc(p);
    if (x == 0)
        return 0;
    for (i = 0; i < p[0x58]; i++, x++) {
        r = func_02fbd4ec(p, x);
        if (r == 0)
            return 0;
        if (i == 0 && ARM7i_Check_02FBF1DC(r, p[0x58]) == 0)
            return 0;
        func_02fbd30c(r);
    }
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f98df8
extern u8* data_0380fff4;
extern void func_02f99054(int i);
extern int func_02f98f64(int i);
extern void ARM7i_Enable3EA_02F96D94(void);
void ARM7i_Remove_02F98DF8(int i)
{
    u8* w = data_0380fff4;
    int bit;
    func_02f99054(i);
    bit = func_02f98f64(i);
    if (bit != 0) {
        *(u16*)(*(u8**)(data_0380fff4 + 0x31c) + i * 0x1c + 2) = 0;
        *(u16*)(w + 0x53e) &= ~(1 << bit);
        *(u16*)(w + 0x53c) -= 1;
        if (*(u16*)(w + 0x53c) == 0)
            ARM7i_Enable3EA_02F96D94();
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb029c
extern u8 data_03043f1c[];
extern void func_02fafd9c(u32 a, u16 b, void* c);
extern void func_03040abc(void* a, void* b);
void ARM7i_Complete_02FB029C(u8* a, u8* b)
{
    func_02fafd9c(*(u32*)(b + 0x10) - 6, *(u32*)(b + 0x18) + 6, data_03043f1c);
    if (*(u32*)(a + 0x60) != 0) {
        *(u32*)(b + 0x10) = *(u32*)(b + 0xc);
        *(u32*)(b + 0x20) = 0x10;
        (*(void (**)(u32, void*))(a + 0x54))(*(u32*)(a + 0x4c), b);
    } else {
        *(u32*)(b + 0x10) = *(u32*)(b + 0xc);
        func_03040abc(a, b);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc6590
extern int func_02fc0dfc(u32 b, u32 c, u32 a, int mode, void* out);
extern int func_02fc0a6c(u32 b, u32 c, u32 a, int mode, void* out);
extern int func_02fc09f8(u32 b, u32 c, u32 a, int mode, void* out);
int ARM7i_Access_02FC6590(u32 flags, u32 a, u32 b, u32 c, int direct)
{
    u32 out[2];
    u16 r;
    if (direct != 0)
        r = func_02fc0dfc(b, c, a, 0x401, out);
    else if (flags & 0x80)
        r = func_02fc0a6c(b, c, a, 0x401, out);
    else
        r = func_02fc09f8(b, c, a, 0x401, out);
    return r == 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc0d70
extern u32 data_037fb490[];
extern u32 data_037fb49c[];
extern void func_037c7668(const void* src, void* dst, u32 size);
int ARM7i_CacheRead_02FC0D70(void* dst, u32 count, u32 sector, u32 id)
{
    u32 base;
    u32 last;
    if (data_037fb490[1] == 0)
        return 0;
    if (data_037fb490[0] != id)
        return 0;
    base = data_037fb490[2];
    last = base + 7;
    if (sector >= base && sector <= last && count <= last - sector + 1) {
        func_037c7668(data_037fb49c + (((sector - base) << 9) >> 2), dst, count << 9);
        return 1;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fadbb4
extern u8 data_0304409c[];
extern void func_03042af8(u32 dev, u32 addr, u8* buf, u32 len);
extern void func_02faf7e0(u32 dev, u32 addr);
extern void func_03042938(u32 dev, u8* buf, u32 len);
#define DEV_02FADBB4 (*(u32*)(*(u8**)(data_0304409c + 0x14) + 0x40))
void ARM7i_Write_02FADBB4(u32 unused, u32 offset, u8* buf, u32 len, u32 base, int stream)
{
    u32 n;
    if (stream == 0) {
        func_03042af8(DEV_02FADBB4, base + offset, buf, len);
    } else {
        func_02faf7e0(DEV_02FADBB4, base + offset);
        while (len != 0) {
            n = 0x200;
            if (len <= 0x200)
                n = len;
            func_03042938(DEV_02FADBB4, buf, n);
            len -= n;
            buf += n;
        }
        func_02faf7e0(DEV_02FADBB4, 0);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc3f3c
extern u8* data_02fcc1cc;
extern u16 data_02fe1604;
extern int func_037c6ec0(void);
extern void func_037c6ed4(int s);
extern void func_03043bb4(void* reg, u32 value);
extern void func_02fc3bb8(int v);
u16 ARM7i_Start_02FC3F3C(void)
{
    int s = func_037c6ec0();
    u8* p;
    *(u32*)(data_02fcc1cc + 0x34) &= ~0xfeff;
    func_037c6ed4(s);
    func_03043bb4((void*)0x04004804, 0x1aa);
    func_03043bb4((void*)0x04004806, 0);
    func_02fc3bb8(0x408);
    p = data_02fcc1cc;
    if (*(u32*)(p + 0x34) == 0)
        data_02fe1604 = 1;
    else
        data_02fe1604 = 0;
    return *(u32*)(p + 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02facf6c
struct ARM7iStreamRequest {
    u32 params[13];
    u16 nominalSize, maxSize;
    u8 index, direction, queue, type, voice, streamId, priority;
};
extern int data_03043d78[];
extern void func_037c75d4(void* dst, int value, u32 size);
extern int ARM7i_02FAF0AC(s32* p, int mode);
extern int ARM7I_02FAEB00(u8* obj, u8* p);
int ARM7I_02FACF6C(u8* dev, u8 index, u8 direction, u8 mode, u8 voice, u8 type,
                   u8 streamId, u8 priority, u16 nominalSize, u16 maxSize,
                   u32 minInterval, u32 maxInterval, u32 timeout, u32 minRate,
                   u32 meanRate, u32 peakRate, u32 suspension, u32 start,
                   u32 allowance, u32 mediumTime, u32 phyRate)
{
    struct ARM7iStreamRequest msg;
    int ret = 0;
    if (*(u32*)(dev + 0x34) == 0) {
        ret--;
    } else {
        func_037c75d4(&msg, 0, 63);
        msg.index = index;
        msg.direction = direction;
        msg.voice = voice;
        msg.type = type;
        msg.streamId = streamId;
        msg.priority = priority;
        msg.nominalSize = nominalSize;
        msg.maxSize = maxSize;
        msg.params[0] = minInterval;
        msg.params[1] = maxInterval;
        msg.params[2] = timeout;
        msg.params[5] = minRate;
        msg.params[6] = meanRate;
        msg.params[7] = peakRate;
        msg.params[3] = suspension;
        msg.params[4] = start;
        msg.params[11] = allowance;
        msg.params[12] = mediumTime;
        msg.params[10] = phyRate;
        msg.queue = 0xff;
        ret = ARM7i_02FAF0AC((s32*)msg.params, data_03043d78[4]);
        if (ret == 0)
            ret = ARM7I_02FAEB00(*(u8**)dev, (u8*)&msg);
    }
    return ret;
}
#endif

#if ARM7I_FUNCTION == 0x02fad0b8
extern void func_037c5794(void* lock);
extern void func_037c57e8(void* lock);
extern void func_037c75d4(void* dst, int v, u32 size);
extern int ARM7i_02FAEEF4(u32 a);
extern void ARM7i_02FB1010(void* p, int n);
extern void func_037c7668(const void* src, void* dst, u32 size);
int ARM7i_Read_02FAD0B8(u8* dev, s8* outCount, void* out)
{
    int r;
    if (*(u32*)(dev + 0x34) == 0) {
        r = -1;
    } else {
        func_037c5794(dev + 0x44);
        *(s8*)(dev + 0x1ef) = -1;
        func_037c75d4(dev + 0x1fc, 0, 0x40);
        r = ARM7i_02FAEEF4(*(u32*)dev);
        if (r != 0) {
            func_037c57e8(dev + 0x44);
            return -1;
        }
        func_037c57e8(dev + 0x44);
        ARM7i_02FB1010(dev + 0x5c, 0x20);
        *outCount = *(s8*)(dev + 0x1ef);
        func_037c7668(dev + 0x1fc, out, *(s8*)(dev + 0x1ef) * 2);
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f9a2b0
extern u8* data_0380fff4;
extern void func_037c0f5c(void);
extern void func_037c12a0(void);
extern void func_02f979c4(u16 a, void (*cb)(void));
extern void func_02f9a350(void);
extern void func_02f9a950(void);
struct ARM7iScan { u16 state; u16 w2; u16 count; u16 w6; u8 pad8[0x10]; u8* req; u8* reply; };
struct ARM7iWorkSub { u8 pad[0x400]; struct ARM7iScan scan; };
struct ARM7iWorkHead { u32 w0; struct ARM7iWorkSub sub; };
void ARM7i_ScanStep_02F9A2B0(void)
{
    struct ARM7iWorkHead* w = (struct ARM7iWorkHead*)data_0380fff4;
    struct ARM7iScan* s = &w->sub.scan;
    switch (s->state) {
    case 0x20:
        func_037c0f5c();
        s->count = 0;
        s->w6 = 0;
        s->state = 0x21;
        func_02f979c4(*(u16*)(s->req + 0x10), func_02f9a350);
        break;
    case 0x25:
        *(u16*)(s->reply + 4) = s->count;
        *(u16*)(s->reply + 6) = s->w6;
        if (s->count != 0)
            func_037c12a0();
        s->state = 0;
        func_02f9a950();
        break;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fb0c38
extern u8* func_03040bb8(u8* p);
extern void ARM7i_02FB0C2C(void);
extern void func_03040b7c(u8* p, u8* req);
int ARM7i_Submit_02FB0C38(u8* p, int flag, int alloc)
{
    int r = 0;
    u8* req = 0;
    if (alloc != 0) {
        req = func_03040bb8(p);
        if (req == 0) {
            r = 2;
        } else {
            *(void (**)(void))(req + 0x28) = ARM7i_02FB0C2C;
            *(u8**)(req + 0x2c) = p;
            if (flag == 0)
                r = 1;
            r = (*(int (**)(u32, int, u8*))(p + 0x2f8))(*(u32*)(p + 0x2c), r, req);
        }
    } else {
        if (flag == 0)
            r = 1;
        r = (*(int (**)(u32, int, u8*))(p + 0x2f8))(*(u32*)(p + 0x2c), r, 0);
    }
    if (r != 0 && req != 0)
        func_03040b7c(p, req);
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02f94618
extern u8 data_02fd0d30[];
extern u8 data_02fced30[];
extern u8 data_02fffcf4[];
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_037c7798(const void* a, const void* b, u32 n);
extern int ARM7i_02F90A8C(int v);
extern u32* ARM7i_Take_02F90B98(u16 v);
extern int ARM7i_02F90BFC(void);
extern int func_037c5540(void* queue, void* message, int flags);
int ARM7i_SetBssid_02F94618(u8* req)
{
    u8* base = data_02fced30;
    u32* m;
    int busy;
    *(u32*)(*(u8**)(data_02fd0d30 + 0x2d4) + 0x3c) = *(u32*)(req + 8);
    func_037c7668(req, *(u8**)(data_02fd0d30 + 0x2d4) + 0x40, 6);
    if (func_037c7798(data_02fffcf4, req, 6) != 0 && ARM7i_02F90A8C(3) == 1) {
        m = ARM7i_Take_02F90B98(0x17);
        busy = ARM7i_02F90BFC();
        m[1] = 3;
        m[2] = 7;
        if (busy == 0)
            func_037c5540(base + 0x24d4, m, 1);
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa0978
extern u8* data_0380fff4;
extern u16 ARM7i_Get_02F98E78(int i);
extern void func_02f98ad8(u16 i, int v);
extern void func_02f9aa24(void* mac, u16 v);
extern void func_02f9db54(int i);
extern int ARM7i_EqualThreeHalfwords(const void* a, const void* b);
extern void func_037c133c(int v);
extern void func_02f96f40(void);
void ARM7i_Beacon_02FA0978(u8* e)
{
    u32 idx = *(u16*)(e + 2);
    u8* s = data_0380fff4 + 0x344;
    switch (*(u16*)(s + 0xc)) {
    case 1:
        if (ARM7i_Get_02F98E78(idx) > 0x20) {
            func_02f98ad8(idx, 0x20);
            func_02f9aa24(e + 0x1e, *(u16*)(e + 0x2c));
            func_02f9db54(idx);
        }
        break;
    case 2:
    case 3:
        if (*(u16*)(s + 8) > 0x20 && ARM7i_EqualThreeHalfwords(e + 0x1e, s + 0x82) != 0) {
            func_037c133c(0x20);
            func_02f96f40();
            func_02f9aa24(e + 0x1e, *(u16*)(e + 0x2c));
        }
        break;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fa34c0 || ARM7I_FUNCTION == 0x02fa3574
struct ARM7iKeyEntry { int key; u32 w4, w8, wc; };
struct ARM7iKeyTable { u8 pad[8]; int max; int count; struct ARM7iKeyEntry* entries; u8 pad14[0x18]; u32 dirty; };
extern struct ARM7iKeyTable data_02fd40cc;
#endif

#if ARM7I_FUNCTION == 0x02fa34c0
extern void* ARM7i_Alloc_02FA2150(u32 size);
extern void* ARM7i_Realloc_02FA2194(void* p, u32 size);
int ARM7i_AddKey_02FA34C0(int key, u32 d, u32 b, u32 c)
{
    struct ARM7iKeyEntry* e;
    if (data_02fd40cc.entries == 0)
        e = ARM7i_Alloc_02FA2150((data_02fd40cc.count + 1) * sizeof(struct ARM7iKeyEntry));
    else
        e = ARM7i_Realloc_02FA2194(data_02fd40cc.entries, (data_02fd40cc.count + 1) * sizeof(struct ARM7iKeyEntry));
    if (e == 0)
        return -1;
    e[data_02fd40cc.count].key = key;
    e[data_02fd40cc.count].w4 = b;
    e[data_02fd40cc.count].w8 = c;
    e[data_02fd40cc.count].wc = d;
    data_02fd40cc.count++;
    data_02fd40cc.entries = e;
    if (key > data_02fd40cc.max)
        data_02fd40cc.max = key;
    data_02fd40cc.dirty = 1;
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa3574
extern void* ARM7i_02FA2250(void* dst, void* src, u32 size);
void ARM7I_02FA3574(int key)
{
    int i;
    struct ARM7iKeyTable* table = &data_02fd40cc;
    if (!data_02fd40cc.entries || !data_02fd40cc.count)
        return;
    for (i = 0; i < data_02fd40cc.count; i++) {
        if (key == data_02fd40cc.entries[i].key)
            break;
    }
    if (i == data_02fd40cc.count)
        return;
    if (i != data_02fd40cc.count - 1) {
        struct ARM7iKeyEntry* dst = &table->entries[i];
        int remaining = data_02fd40cc.count - i - 1;
        i = i + 1U;
        ARM7i_02FA2250(dst, &table->entries[i], remaining * sizeof(*dst));
    }
    table->count--;
    table->dirty = 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fa3c7c
extern int func_037c494c(char* dst, u32 size, const char* format, ...);
extern const char data_02fcbbfc[], data_02fcbc04[]; /* "%02X", "%02x" */
int ARM7I_02FA3C7C(char* out, u32 size, const u8* data, u32 count, int upper)
{
    u32 i;
    char* p = out;
    char* end = out + size;
    if (!size)
        return 0;
    for (i = 0; i < count; i++) {
        int n = func_037c494c(p, end - p, upper ? data_02fcbbfc : data_02fcbc04, data[i]);
        if (n < 0 || n >= end - p) {
            end[-1] = 0;
            return p - out;
        }
        p += n;
    }
    end[-1] = 0;
    return p - out;
}
#endif

#if ARM7I_FUNCTION == 0x02f9607c
extern u8* data_0380fff4;
extern void func_02f97be0(u8* p, u8 v);
int ARM7i_SetBeaconPeriod_02F9607C(u16 v, int apply)
{
    u8* p;
    if (v < 10)
        return 5;
    *(u16*)(data_0380fff4 + 0x33c) = v;
    if (apply)
        *(volatile u16*)0x04808134 = v;
    if (*(u16*)(data_0380fff4 + 0x4a4) != 0) {
        p = *(u8**)(data_0380fff4 + 0x4ac) + 0x24 + *(u16*)(data_0380fff4 + 0x3da);
        if (*(u16*)(data_0380fff4 + 0x352) == 1) {
            func_02f97be0(p + 6, v);
            func_02f97be0(p + 7, v >> 8);
        } else {
            func_02f97be0(p + 6, 0xff);
            func_02f97be0(p + 7, 0xff);
        }
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f96164
extern u8* data_0380fff4;
extern void ARM7i_Update140_02F96ADC(void);
struct ARM7iFlags33A { u16 low:2; u16 bit2:1; u16 high:13; };
int ARM7i_SetFlag2_02F96164(u16 on)
{
    u8* s = data_0380fff4 + 0x344;
    if (on > 1)
        return 5;
    ((struct ARM7iFlags33A*)(data_0380fff4 + 0x33a))->bit2 = on;
    if (on == 0)
        *(u16*)(s + 0x7c) &= ~0x20;
    else
        *(u16*)(s + 0x7c) |= 0x20;
    if (*(u16*)(s + 8) == 0x40 && *(u16*)(data_0380fff4 + 0x32e) == 1)
        *(u16*)(*(u8**)(data_0380fff4 + 0x4ac) + 0x2e) = *(u16*)(s + 0x7c);
    if (on == 0)
        *(volatile u16*)0x048080bc &= ~6;
    else
        *(volatile u16*)0x048080bc |= 6;
    ARM7i_Update140_02F96ADC();
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbc688
extern u8* data_02fdcd00;
extern u32 data_02fdd218[];
extern u32 data_02fcc148;
extern int func_02fb4d70(void);
extern int func_02fbe550(void);
extern u32 ARM7i_02FBC810(void);
struct ARM7iVolume { u8 pad[0x4d4]; u32 lock; u8 pad4d8[0x9c]; };
int ARM7i_InitFs_02FBC688(void)
{
    int i = 0;
    struct ARM7iVolume* v;
    data_02fdcd00 = 0;
    if (func_02fb4d70() == 0)
        return 0;
    if (func_02fbe550() == 0)
        return 0;
    v = *(struct ARM7iVolume**)(data_02fdcd00 + 0xec);
    for (; i < *(int*)data_02fdcd00; i++, v++) {
        if ((v->lock = ARM7i_02FBC810()) == 0)
            return 0;
    }
    for (i = 0; i < 0x1a; i++)
        ((u32*)(data_02fdcd00 + 0x2e4))[i] = 0;
    data_02fdd218[1] = 0;
    data_02fdd218[0] = *(u32*)(data_02fdcd00 + 0xec);
    data_02fcc148 = 0;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fb97a8
extern u8* data_02fdcd00;
extern int ARM7i_Set_02FBE3F0(u32 value);
extern int func_02fb5478(u32 a);
extern u8* ARM7i_02FB288C(int d);
extern void func_02fb96cc(u32 total, u32* b, u32* a, u32* c);
int ARM7i_GetGeometry_02FB97A8(u32 a, u32* geom)
{
    int d;
    u8* v;
    u32 total;
    if (data_02fdcd00 == 0)
        return 0;
    ARM7i_Set_02FBE3F0(0);
    d = func_02fb5478(a);
    if (d < 0) {
    fail:
        ARM7i_Set_02FBE3F0(0xb);
        return 0;
    }
    v = ARM7i_02FB288C(d);
    if (v == 0)
        goto fail;
    if (!(*(u32*)(v + 0x4b0) & 1))
        goto fail;
    if ((*(int (**)(int, int, u32*))(v + 0x4d0))(d, 5, geom) != 0) {
        ARM7i_Set_02FBE3F0(0x33);
        return 0;
    }
    total = geom[3];
    if (total == 0)
        total = geom[1] * geom[0] * geom[2];
    func_02fb96cc(total, &geom[1], &geom[0], &geom[2]);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f90acc
extern u8 data_02fced30[];
extern u8 data_02fd0e88[];
extern void (*data_02fca758[])(u16* m);
extern int func_037c55cc(void* queue, void* out, int flags);
extern void func_037c4e1c(void);
extern int func_037c6ec0(void);
extern void func_037c6ed4(int s);
extern void func_02f909e4(u32 cmd);
extern int func_037c5540(void* queue, void* message, int flags);
void ARM7i_RequestThread_02F90ACC(void)
{
    u8* g = data_02fced30;
    void* queue = data_02fd0e88;
    u16* m;
    int s;
    u32 cmd;
    for (;;) {
        func_037c55cc(queue, &m, 1);
        if (m == 0) {
            func_037c4e1c();
            return;
        }
        s = func_037c6ec0();
        cmd = *m;
        if (cmd & 0x4000)
            cmd &= 0xbfff;
        if (cmd < 0x1e) {
            func_02f909e4(cmd);
            data_02fca758[cmd](m);
        }
        *m |= 0x8000;
        if (*m & 0x4000)
            func_037c5540(g + 0x24d4, m, 1);
        func_037c6ed4(s);
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc6700
struct ARM7iSeqB { u32 seq:25; u32 hi:7; u32 w4, w8; };
struct ARM7iSeqA { u32 seq:25; u32 hi:7; u8 pad[0x64c]; };
struct ARM7iSeqTable { struct ARM7iSeqB b[8]; struct ARM7iSeqA a[8]; u32 w32e0; u32 w32e4; };
extern struct ARM7iSeqTable data_02fe172c;
extern void func_037c7014(u32* out);
void ARM7i_SeedSeq_02FC6700(void)
{
    struct ARM7iSeqTable* t = &data_02fe172c;
    u32 buf[8];
    u32 x = 0;
    u32 base;
    int i;
    func_037c7014(buf);
    for (i = 0; i < 8; i++)
        x ^= buf[i];
    base = (x << 3) & 0x1ffffff;
    for (i = 0; i < 8; i++)
        t->a[i].seq = base + i;
    {
        u32 base2 = (~x << 3) & 0x1ffffff;
        int k;
        for (k = 0; k < 8; k++)
            t->b[k].seq = base2 + k;
    }
    t->w32e0 = 0;
    t->w32e4 = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f99958
extern u8* data_0380fff4;
extern void func_037c133c(int v);
extern u16* ARM7i_CopyThreeHalfwords(u16* dst, const u16* src);
extern void func_02f9a38c(void);
struct ARM7iScan { u16 state; u16 w2; u16 count; u16 w6; u8 pad8[0x10]; u8* req; u16* reply; };
struct ARM7iWorkSub { u8 pad[0x400]; struct ARM7iScan scan; };
struct ARM7iWorkHead { u32 w0; struct ARM7iWorkSub sub; };
int ARM7i_StartScan_02F99958(u8* req, u16* out)
{
    u8* w = data_0380fff4;
    struct ARM7iScan* s;
    u16 mode;
    u8* sub;
    out[1] = 6;
    mode = *(u16*)(w + 0x32e);
    s = &((struct ARM7iWorkHead*)w)->sub.scan;
    sub = w + 0x344;
    if (mode != 3 && mode != 2)
        return 0xb;
    if (*(u16*)(sub + 8) < 0x20)
        return 1;
    if (*(u16*)(req + 0x10) & 1)
        return 5;
    if (*(u16*)(req + 0x16) > 1)
        return 5;
    if (*(u16*)(req + 0x18) > 0x7d0)
        return 5;
    if (*(u16*)(req + 0x18) < 10)
        return 5;
    func_037c133c(0x20);
    s->req = req;
    s->reply = out;
    s->state = 0x30;
    out[7] = *(u16*)(req + 0x16);
    ARM7i_CopyThreeHalfwords(out + 4, (u16*)(s->req + 0x10));
    func_02f9a38c();
    return 0x80;
}
#endif

#if ARM7I_FUNCTION == 0x02fa4e70
int ARM7i_CipherParams_02FA4E70(int keyLen, int a, int b, u32* outA, u32* outB)
{
    int r = 0;
    switch (keyLen) {
    case 16:
        if (a != 16 || b < 16) {
            r = -1;
        } else {
            *outA = 6;
            *outB = 3;
        }
        break;
    case 8:
        if (a != 32 || b < 32) {
            r = -1;
        } else {
            *outA = 6;
            *outB = 2;
        }
        break;
    case 4:
        if (a != 13 || b < 13) {
            r = -1;
        } else {
            *outA = 0;
            *outB = 1;
        }
        break;
    case 2:
        if (a != 5 || b < 5) {
            r = -1;
        } else {
            *outA = 0;
            *outB = 1;
        }
        break;
    default:
        return -1;
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fa6d8c
extern void ARM7i_SetBlob17C_02FA65D0(u32 dev, int a, int b);
extern void ARM7i_SetBlob180_02FA663C(u32 dev, int a, int b);
extern void ARM7i_SetBlob174_02FA6564(u32 dev, int a, int b);
extern void ARM7i_SetParam_02FA61A0(u32 dev, int id, u32 v);
void ARM7i_Configure_02FA6D8C(u8* p, u8* cfg)
{
    int i;
    if (*(u32*)(cfg + 0x58) & 8)
        *(u32*)(p + 0xc8) = 8;
    else
        *(u32*)(p + 0xc8) = 4;
    ARM7i_SetBlob17C_02FA65D0(*(u32*)(p + 0xec), 0, 0);
    ARM7i_SetBlob180_02FA663C(*(u32*)(p + 0xec), 0, 0);
    ARM7i_SetBlob174_02FA6564(*(u32*)(p + 0xec), 0, 0);
    *(u32*)(p + 0xc0) = 1;
    *(u32*)(p + 0xc4) = 1;
    *(u32*)(p + 0xcc) = 0;
    for (i = 0; i < 4; i++) {
        u32 v = ((u32*)(cfg + 0xa8))[i];
        if (v > 5) {
            *(u32*)(p + 0xc0) = 4;
            *(u32*)(p + 0xc4) = 4;
            break;
        }
        if (v != 0) {
            *(u32*)(p + 0xc0) = 2;
            *(u32*)(p + 0xc4) = 2;
            break;
        }
    }
    ARM7i_SetParam_02FA61A0(*(u32*)(p + 0xec), 6, *(u32*)(p + 0xc8));
    ARM7i_SetParam_02FA61A0(*(u32*)(p + 0xec), 4, *(u32*)(p + 0xc0));
    ARM7i_SetParam_02FA61A0(*(u32*)(p + 0xec), 5, *(u32*)(p + 0xc4));
}
#endif

#if ARM7I_FUNCTION == 0x02fc1144
extern u8* data_02fcc1c4[];
extern u8 data_02fdd424[];
extern void ARM7i_Call_02FC464C(void);
extern void func_02fc21e0(int v);
extern void func_02fc43fc(void);
extern void func_02fc49bc(u32 a, int b, int c);
extern u16 ARM7i_Reset_02FC40F0(void);
extern void func_02fc4218(int v);
extern void func_02fc4088(void);
extern void func_02fc2258(void);
extern void func_02fc4664(void);
extern int func_037c7798(const void* a, const void* b, u32 n);
int ARM7i_Apply_02FC1144(u16* cfg)
{
    int r = 0x200;
    if (cfg[0] != 0 && cfg[0x21] < 2 && (u8*)cfg == data_02fcc1c4[1] && data_02fcc1c4[2] == data_02fdd424) {
    ARM7i_Call_02FC464C();
    func_02fc21e0(0xfa0);
    *(u16*)(data_02fdd424 + 0x2c) = *(u16*)(data_02fcc1c4[1] + 0x2c);
    func_02fc43fc();
    func_02fc49bc(0xf9ff0008, 0, 0);
    if (((*(u32*)(data_02fdd424 + 0x38) & 0x1e00) >> 1) == 0x400) {
        ARM7i_Reset_02FC40F0();
        *(u32*)(data_02fdd424 + 0x34) = 0;
        func_02fc4218(0);
        func_02fc4088();
        r = 0;
    }
    func_02fc2258();
    func_02fc4664();
    if (r == 0) {
        if (func_037c7798(cfg, data_02fdd424, 0x10) != 0)
            r = 0x200;
    }
    }
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x02fb1ea0
struct ARM7iFlow { struct ARM7iFlow* next; u32 w4; u16 type; u16 wa; u32 wc; u32 flags; int share; int quota; u32 used; u32 total; u8 pad24[0xc]; int weight; };
struct ARM7iFlowCtx { int total; int left; struct ARM7iFlow* special; };
extern int _s32_div_f(int a, int b);
void ARM7i_Distribute_02FB1EA0(struct ARM7iFlowCtx* c, struct ARM7iFlow* list, int total)
{
    struct ARM7iFlow* n;
    c->left = total;
    c->total = total;
    for (n = list; n != 0; n = n->next) {
        n->quota = n->weight;
        if (n->type == 0x100) {
            n->total += n->quota;
            n->used += n->quota;
            c->left -= n->quota;
            n->flags |= 0x80000000;
        } else if (n->type == 0x102) {
            c->special = n;
        }
    }
    if (c->left > 0) {
        for (n = list; n != 0; n = n->next) {
            if (n->type == 0x100) {
                n->share = n->weight;
            } else {
                int w = n->weight;
                int v = (c->left / w * w) >> 1;
                if (w >= v)
                    v = w;
                n->share = v;
            }
        }
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc3bb8
extern u8* data_02fcc1cc;
extern int ARM7i_ContainsMask(u32 v, u32 mask);
extern void func_02fc2f8c(void* reg, u32 v);
extern void ARM7i_02FC2F28(void* reg, u32 mask);
extern void func_03043bb4(void* reg, u32 value);
extern void func_02fc2edc(void* reg, u32 v);
u16 ARM7i_Start_02FC3BB8(u32 v)
{
    while (ARM7i_ContainsMask(*(volatile u16*)0x0400481e, 0x4000) == 1) {
        if (*(u32*)(data_02fcc1cc + 0x34) != 0)
            goto done;
    }
    func_02fc2f8c((void*)0x0400481e, 0x807f);
    func_02fc2f8c((void*)0x0400481c, 1);
    func_02fc2f8c((void*)0x0400481c, 4);
    ARM7i_02FC2F28((void*)0x04004822, 0x7f80);
    func_03043bb4((void*)0x04004800, v);
    if (v != 0) {
        while (ARM7i_ContainsMask(*(volatile u16*)0x0400481c, 5) == 0) {
            if (*(u32*)(data_02fcc1cc + 0x34) != 0)
                break;
        }
    }
    func_02fc2edc((void*)0x04004822, 0x807f);
done:
    return *(u32*)(data_02fcc1cc + 0x34);
}
#endif

#if ARM7I_FUNCTION == 0x02f90c18
extern u8 data_02fced30[];
extern u8 data_02fd0e88[];
extern u16* ARM7i_Take_02F90B98(u16 v);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_037c5540(void* queue, void* message, int flags);
int ARM7i_Request_02F90C18(u16 cmd, u16* req)
{
    u8* g = data_02fced30;
    u16* m = ARM7i_Take_02F90B98(cmd);
    int r;
    req[0] = cmd;
    switch (cmd) {
    case 0x18:
        func_037c7668(req + 1, m + 1, 0xfe);
        break;
    case 0x19:
        func_037c7668(req + 1, m + 1, 0x36);
        break;
    case 0x1a:
        func_037c7668(req + 1, m + 1, 0xa);
        break;
    case 0x1b:
        func_037c7668(req + 1, m + 1, 0x12);
        break;
    case 0x1c:
        func_037c7668(req + 1, m + 1, 6);
        break;
    case 0x1d:
        func_037c7668(req + 1, m + 1, 6);
        break;
    default:
        func_037c5540(g + 0x24d4, m, 1);
        return 0;
    }
    r = func_037c5540(data_02fd0e88, m, 0);
    if (r == 0)
        func_037c5540(g + 0x24d4, m, 1);
    return r;
}
#endif

#if ARM7I_FUNCTION == 0x03041520
extern u8 data_03043fbc[];
extern u8 data_03043f9c[];
extern u8 data_03043fdc[];
extern u8 data_03043ffc[];
extern u8 data_0304403c[];
extern u8* func_030417b4(void* pool);
u8* ARM7i_AllocBuffer_03041520(int size)
{
    u8* b = 0;
    if (b == 0 && size <= 0x80) {
        b = func_030417b4(data_03043fbc);
        size = 0x80;
    }
    if (b == 0 && size <= 0x100) {
        b = func_030417b4(data_03043f9c);
        size = 0x100;
    }
    if (b == 0 && size <= 0x200) {
        b = func_030417b4(data_03043fdc);
        size = 0x200;
    }
    if (b == 0 && size <= 0x400) {
        b = func_030417b4(data_03043ffc);
        size = 0x400;
    }
    if (b == 0 && size <= 0x680) {
        b = func_030417b4(data_0304403c);
        size = 0x680;
    }
    if (b == 0)
        return 0;
    *(u8**)(b + 0x14) = b + 0x1c;
    *(u8**)(b + 0x10) = *(u8**)(b + 0x14) + 0x80;
    *(u32*)(b + 8) = 0;
    *(u32*)(b + 0xc) = size;
    *(u8**)(b + 0x18) = *(u8**)(b + 0x10) + size;
    return b;
}
#endif

#if ARM7I_FUNCTION == 0x02f951cc
extern u8 data_02fd0d30[];
extern u8 data_02fced30[];
extern void func_037c5794(void* lock);
extern void func_037c57e8(void* lock);
extern int ARM7i_02F90A8C(int v);
extern u32* ARM7i_Take_02F90B98(u16 v);
extern int ARM7i_02F90BFC(void);
extern int func_037c5540(void* queue, void* message, int flags);
int ARM7i_Event_02F951CC(u32* ev)
{
    u8* g = data_02fced30;
    u32 flags = ev[0];
    u32* m;
    if (*(u16*)(*(u8**)(data_02fd0d30 + 0x2d4) + 0x24) == 3)
        flags &= ~6;
    if ((flags & 4) && *(u32*)(g + 0x22f0) == 0) {
        func_037c5794(g + 0x22b0);
        if (ARM7i_02F90A8C(8) == 1 && *(u32*)(g + 0x3c78) == 0) {
            m = ARM7i_Take_02F90B98(0x14);
            *(u16*)(g + 0x2378) = 10;
            if (ARM7i_02F90BFC() == 0)
                func_037c5540(g + 0x24d4, m, 1);
        }
        func_037c57e8(g + 0x22b0);
    }
    if (flags & 0x40) {
        int busy;
        m = ARM7i_Take_02F90B98(0x17);
        busy = ARM7i_02F90BFC();
        m[1] = 3;
        m[2] = 7;
        if (busy == 0)
            func_037c5540(g + 0x24d4, m, 1);
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f918b4
extern u8 data_02fced30[];
extern void ARM7i_02FAB1A0(u32 dev);
extern void ARM7i_02FAAE5C(void);
extern void func_037c513c(int ticks);
extern int func_037d8f8c(void);
extern void func_037d82c4(void);
extern void func_037c5794(void* lock);
extern void func_037c57e8(void* lock);
extern void func_02f90a38(int v);
extern u16* ARM7i_02F90940(void);
extern void ARM7i_02F909A4(u16* m);
void ARM7i_Shutdown_02F918B4(u32* req)
{
    u8* g = data_02fced30;
    u32 mode = req[1];
    u16* m;
    if (mode == 1)
        ARM7i_02FAB1A0(*(u32*)(*(u8**)(g + 0x22d4) + 0x28));
    ARM7i_02FAAE5C();
    if (mode == 1)
        func_037c513c(5);
    if (func_037d8f8c() != 1) {
        func_037c5794(g + 0x2298);
        func_02f90a38(4);
        m = ARM7i_02F90940();
        if (m != 0) {
            m[0] = 4;
            m[1] = 10;
            ARM7i_02F909A4(m);
        }
        func_037c57e8(g + 0x2298);
    }
    func_037d82c4();
    func_037c5794(g + 0x2298);
    *(u16*)(*(u8**)(g + 0x22d4) + 0x24) = 1;
    *(u32*)(g + 0x3914) = 0;
    func_02f90a38(4);
    func_02f90a38(3);
    m = ARM7i_02F90940();
    if (m != 0) {
        m[0] = 4;
        m[1] = 0;
        ARM7i_02F909A4(m);
    }
    func_037c57e8(g + 0x2298);
    *(u32*)(*(u8**)(g + 0x22d0) + 4) = 0;
    *(u32*)(g + 0x22d0) = 0;
    *(u32*)(g + 0x22d4) = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fbe230
extern u8* data_02fdcd00;
extern u32 ARM7i_GetWord_02FBC834(void);
extern void ARM7i_FillBytes(void* p, int v, u32 n);
extern void ARM7i_Free_02FB95E0(u32* p);
struct ARM7iTaskSlot { u32 key; u8 pad4[0x10]; u32* files[(0x7c - 0x14) / 4]; };
#define TASKS_02FBE230 (*(struct ARM7iTaskSlot**)(data_02fdcd00 + 0x2a4))
struct ARM7iTaskSlot* ARM7i_TaskSlot_02FBE230(void)
{
    int i;
    int j;
    u32 key = ARM7i_GetWord_02FBC834();
    if (*(int*)(data_02fdcd00 + 0x18) == 1)
        return TASKS_02FBE230;
    for (i = 0; i < *(int*)(data_02fdcd00 + 0x18); i++) {
        if (key == TASKS_02FBE230[i].key)
            return &TASKS_02FBE230[i];
    }
    for (i = 1; i < *(int*)(data_02fdcd00 + 0x18); i++) {
        if (TASKS_02FBE230[i].key == 0) {
        init:
            ARM7i_FillBytes(&TASKS_02FBE230[i], 0, sizeof(struct ARM7iTaskSlot));
            TASKS_02FBE230[i].key = key;
            return &TASKS_02FBE230[i];
        }
    }
    i = 0;
    for (j = 0; j < *(int*)data_02fdcd00; j++) {
        if (TASKS_02FBE230->files[j] != 0) {
            ARM7i_Free_02FB95E0(TASKS_02FBE230->files[j]);
            TASKS_02FBE230->files[j] = 0;
        }
    }
    goto init;
}
#endif

#if ARM7I_FUNCTION == 0x02f9adc4
extern u8* data_0380fff4;
extern u8* func_037c0a00(void* heap, u32 size);
extern void func_02f97f2c(int v);
extern void func_02f97be0(u8* p, u8 v);
extern u16* ARM7i_CopyThreeHalfwords(u16* dst, const u16* src);
extern u8 ARM7i_ReadByte_02F97C0C(const u8* p);
extern void func_037c7460(const void* src, void* dst, u32 size);
extern void func_037c0ed8(void* heap, void* pkt);
int ARM7i_SendProbe_02F9ADC4(u8* bss)
{
    u8* w = data_0380fff4;
    u8* s = w + 0x344;
    u8* pkt = func_037c0a00(w + 0x188, *(u16*)(w + 0x3e4) + 0x3e);
    u16 n;
    if (pkt == 0) {
        func_02f97f2c(1);
        return 0;
    }
    *(u16*)(pkt + 0xc) = 0x8d;
    *(u16*)(pkt + 0xe) = (*(u16*)(s + 0xa0) + 1) / 2 + 0x16;
    func_02f97be0(pkt + 0x1f, *(u16*)(bss + 0x12));
    func_02f97be0(pkt + 0x1e, *(u16*)(bss + 0xe));
    ARM7i_CopyThreeHalfwords((u16*)(pkt + 0x2e), (u16*)(bss + 0x1e));
    n = *(u16*)(s + 0xa0);
    *(u16*)(pkt + 0x16) = n;
    if (n != 0) {
        if (*(u16*)(s + 0xa2) & 1) {
            u32 i;
            u8* p = *(u8**)(s + 0x9c) + 1;
            u8* d = pkt + 0x3c;
            for (i = 0; i < *(u16*)(pkt + 0x16); i++) {
                func_02f97be0(d, ARM7i_ReadByte_02F97C0C(p));
                p++;
                d++;
            }
        } else {
            func_037c7460(*(u8**)(s + 0x9c), pkt + 0x3c, n + 1);
        }
    }
    func_037c0ed8(data_0380fff4 + 0x188, pkt);
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fa23a4
extern u8* data_02fcbba0;
extern void func_037c7668(const void* src, void* dst, u32 size);
extern int func_037c5668(void* queue, u32 msg, int flags);
extern int func_037c5540(void* queue, u32 msg, int flags);
extern void func_037c70d4(void);
void ARM7i_Reply_02FA23A4(u16* msg)
{
    u32 reply;
    switch (msg[1]) {
    case 0:
        if (msg[8] == 0) {
            reply = 0xc;
            func_037c7668(msg, data_02fcbba0 + 0x1128, 0x100);
            break;
        }
        if (func_037c5668(data_02fcbba0 + 0x1234, 0xe, 0) == 0)
            func_037c70d4();
        return;
    case 1:
    case 9:
        if (func_037c5668(data_02fcbba0 + 0x1234, 0xe, 0) == 0)
            func_037c70d4();
        return;
    case 12:
        if (msg[8] != 0xc)
            return;
        *(u16*)(data_02fcbba0 + 0x1872) = ((u8*)msg)[0x14] == 0 ? 1 : 0;
        reply = 0xf;
        break;
    default:
        func_037c70d4();
        break;
    }
    if (func_037c5540(data_02fcbba0 + 0x1234, reply, 0) == 0)
        func_037c70d4();
}
#endif

#if ARM7I_FUNCTION == 0x02faa82c
extern void ARM7i_Copy_02FA2230(void* dst, const void* src, u32 n);
extern void* ARM7i_Create_02FAA7F0(const void* key, int len);
extern void func_02faa28c(void* ctx, u8* in, u8* out);
extern void ARM7i_Free_02FA21E0(void* ctx);
int ARM7i_KeyUnwrap_02FAA82C(const void* key, int n, const u8* in, u8* out)
{
    u8 a[8];
    u8 b[16];
    u8* r;
    int i;
    int j;
    void* ctx;
    u8* last;
    ARM7i_Copy_02FA2230(a, in, 8);
    ARM7i_Copy_02FA2230(out, in + 8, n * 8);
    ctx = ARM7i_Create_02FAA7F0(key, 16);
    if (ctx == 0)
        return -1;
    last = out + (n - 1) * 8;
    for (j = 5; j >= 0; j--) {
        r = last;
        for (i = n; i >= 1; i--) {
            ARM7i_Copy_02FA2230(b, a, 8);
            b[7] ^= (u8)(n * j + i);
            ARM7i_Copy_02FA2230(b + 8, r, 8);
            func_02faa28c(ctx, b, b);
            ARM7i_Copy_02FA2230(a, b, 8);
            ARM7i_Copy_02FA2230(r, b + 8, 8);
            r -= 8;
        }
    }
    ARM7i_Free_02FA21E0(ctx);
    for (i = 0; i < 8; i++) {
        if (a[i] != 0xa6)
            return -1;
    }
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fb326c
extern char data_02fcbf38[];
extern u32 data_02fd42d4[];
extern void func_02fb5370(char* dst, const char* src);
extern void ARM7i_ExpandByteString(u16* dst, const char* src);
extern int func_02fb5770(const u16* path, int flags, int mode);
extern u32*** func_02fb6440(int fd, u32 mode);
extern void ARM7i_WriteSplitIndex(u32* vol, u32 b, u32 v);
extern u32 ARM7i_ReadSplitIndex(u32 a, u32 b);
extern u32 ARM7i_ChainBytes_02FB4180(u32 v);
extern void ARM7i_Unlock_02FB6B28(u32 lock);
extern void func_02fb6368(int fd);
int ARM7i_CreateNumbered_02FB326C(int idx, int n, int* out)
{
    char name[0xe];
    u16 path[0xd];
    int fd;
    u32*** f;
    u32* vol;
    for (; n < 999; n++) {
        int rem;
        int tens;
        func_02fb5370(name, data_02fcbf38);
        name[5] = n / 100 + '0';
        rem = n - n / 100 * 100;
        tens = rem / 10;
        name[6] = (u8)tens + '0';
        name[7] = rem - tens * 10 + '0';
        ARM7i_ExpandByteString(path, name);
        fd = func_02fb5770(path, 0x501, 0x180);
        if (fd >= 0) {
            f = func_02fb6440(fd, 0);
            if (f != 0) {
                vol = (*f)[0];
                ARM7i_WriteSplitIndex(vol, (u32)(*f)[1], data_02fd42d4[idx]);
                (*f)[1][7] = ARM7i_ChainBytes_02FB4180(ARM7i_ReadSplitIndex((u32)(*f)[0], (u32)(*f)[1]));
                ((u32*)f)[5] = 1;
                ARM7i_Unlock_02FB6B28(vol[0xd]);
            }
            func_02fb6368(fd);
            break;
        }
    }
    if (n == 999)
        return 0;
    *out = n + 1;
    return 1;
}
#endif

#if ARM7I_FUNCTION == 0x02f9047c
extern u8 data_02fce79c[];
extern u16* func_037dd618(void);
extern void func_037dd5cc(u16* message);
extern u16* ARM7i_Request1_02F89D74(void* req, u16 a, u16 b, u16 c);
extern u16* ARM7i_Request100_02F8A1A8(void* req, void* info);
extern void func_037c7668(const void* src, void* dst, u32 size);
extern void func_037c7448(int v, void* dst, u32 size);
struct ARM7iJoinInfo { u16 w0; u16 w2, w4; u16 w6; u8 pad8[6]; u8 timeout; u8 bF; u8 pad10[8]; u8 bssid[6]; u8 mac[6]; u8 pad24[8]; void* buf; };
void ARM7i_Connect_02F9047C(u32* req)
{
    u8 buf[0x200];
    struct ARM7iJoinInfo info;
    u8* rq = buf;
    u8* cfg = *(u8**)(data_02fce79c + 0x550);
    u16* m = func_037dd618();
    u16* r;
    m[0] = 0x28;
    if (*(u16*)cfg != 0xb) {
        m[1] = 3;
        func_037dd5cc(m);
        return;
    }
    r = ARM7i_Request1_02F89D74(rq, req[1] == 1 ? 1 : 0, 0, 1);
    if (r[2] != 0) {
        m[1] = 1;
        m[2] = 1;
        m[3] = r[2];
        func_037dd5cc(m);
        return;
    }
    cfg = *(u8**)(data_02fce79c + 0x550);
    func_037c7668(cfg + 0x18a, cfg + 0xa2, 6);
    *(u8**)(cfg + 0xa8) = rq;
    *(u16*)(cfg + 0xac) = 0;
    *(u32*)(cfg + 0x18) = 1;
    func_037c7448(0, &info, sizeof(info));
    info.w0 = 0;
    info.w6 = 0;
    info.timeout = *(u16*)(cfg + 0x1ec) == 2 ? 0x14 : 0xa;
    func_037c7668(cfg + 0x18a, info.bssid, 6);
    func_037c7668(cfg + 0xe0, info.mac, 6);
    info.buf = buf;
    r = ARM7i_Request100_02F8A1A8(buf, &info);
    if (r[2] != 0) {
        m[1] = 1;
        m[2] = 0x100;
        m[3] = r[2];
        func_037dd5cc(m);
        return;
    }
    m[1] = 0;
    func_037dd5cc(m);
}
#endif

#if ARM7I_FUNCTION == 0x02fb18a0
struct ARM7iPortCfg { u16 port; u16 w2; u8 enabled; u8 state; u16 w6; u32 w8; };
extern u8 data_03046d90[];
extern struct ARM7iPortCfg data_03046dac[2];
extern u8 data_03046df4[];
extern u8 data_03046e80[];
extern u8 data_03046dd0[];
extern u8 data_03046f68[];
extern u8 data_03046d94[];
extern u8 data_03043f44[];
extern void func_037c75d4(void* dst, int v, u32 size);
extern void func_02fb1b70(void);
extern void ARM7i_02FB1E54(void);
extern void func_037c5770(void* lock);
extern void func_037d8148(void* p);
int ARM7i_InitNet_02FB18A0(u32* cfg)
{
    u32 i;
    func_037c75d4(data_03046dac, 0, 0x24);
    func_037c75d4(data_03046df4, 0, 0x8c);
    func_037c75d4(data_03046e80, 0, 0xe8);
    func_037c75d4(data_03046dd0, 0, 0x24);
    func_037c75d4(data_03046f68, 0, 0x180);
    *(u32*)data_03046d90 = 0;
    for (i = 0; i < 2; i++) {
        data_03046dac[i].port = 0x271;
        data_03046dac[i].state = 0;
        data_03046dac[i].enabled = 1;
    }
    data_03046df4[0] = 0x27;
    *(u8**)(data_03046df4 + 0xc) = data_03043f44;
    *(u32*)(data_03046df4 + 0x10) = 1;
    *(u32*)(data_03046df4 + 0x14) = 0;
    *(struct ARM7iPortCfg**)(data_03046df4 + 0x18) = data_03046dac;
    *(void (**)(void))(data_03046df4 + 0x1c) = func_02fb1b70;
    *(void (**)(void))(data_03046df4 + 0x20) = ARM7i_02FB1E54;
    *(u32*)(data_03046df4 + 0x24) = 0;
    *(u32*)(data_03046df4 + 0x28) = 0;
    *(u32*)(data_03046df4 + 0x2c) = 0;
    *(u16*)(data_03046d90 + 0x1e) = 0x200;
    *(u16*)(data_03046d90 + 0x2a) = 0x201;
    *(u8**)(data_03046df4 + 0x30) = data_03046df4;
    *(u32*)(data_03046d90 + 0x48) = cfg[2];
    *(u32*)(data_03046d90 + 0x4c) = cfg[3];
    *(u32*)(data_03046d90 + 0x50) = cfg[4];
    *(u32*)(data_03046d90 + 0x54) = cfg[5];
    *(u32*)(data_03046d90 + 0x58) = cfg[6];
    *(u32*)(data_03046d90 + 0x5c) = cfg[7];
    *(u32*)(data_03046d90 + 0x60) = cfg[8];
    func_037c5770(data_03046d94);
    func_037d8148(data_03046df4);
    return 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fa83cc
extern u32 data_02fd4108;
extern u8* ARM7i_CallOp5C_02FA856C(u8* dev);
extern void ARM7i_Copy_02FA2230(void* dst, const void* src, u32 n);
extern void func_02fa82ec(void);
extern u32 func_02fa42c4(void* a, void* b, u32 type, void (*cb)(void), u8* dev, int f);
extern void ARM7i_02FA204C(int a, int b);
extern int ARM7i_02FA4160(u32 a, void* b);
extern int ARM7i_CallOp10_02FA8598(u8* dev, int v);
extern int ARM7i_CallOp50_02FA7C00(u8* dev, void* info);
extern void func_02fa6e68(u8* dev, int v);
extern void ARM7i_CallOps24_02FA85C4(u8* dev, int v);
extern void ARM7i_CallOp28_02FA7BD4(u8* dev, int v);
extern void ARM7i_CallOp88_02FA7BA8(u8* dev, int v);
extern void func_02fa7048(u8* dev, int v);
int ARM7i_Start_02FA83CC(u8* dev, int wait)
{
    u32 info[4];
    u8* addr;
    for (;;) {
        if (*(u32*)(*(u8**)(dev + 0xe4) + 0x60) != 0) {
            addr = ARM7i_CallOp5C_02FA856C(dev);
            if (addr != 0)
                ARM7i_Copy_02FA2230(dev + 0x10, addr, 6);
            break;
        }
        *(u32*)(dev + 8) = func_02fa42c4(dev + 0x16, ARM7i_CallOp5C_02FA856C(dev), 0x888e, func_02fa82ec, dev, 0);
        if (*(u32*)(dev + 8) != 0)
            break;
        if (wait == 0)
            return -1;
        ARM7i_02FA204C(5, 0);
    }
    if (*(u32*)(dev + 8) != 0 && ARM7i_02FA4160(*(u32*)(dev + 8), dev + 0x10) != 0)
        return -1;
    if (*(s8*)(dev + 0x7a) != 0) {
        *(u32*)(dev + 0xc) = func_02fa42c4(dev + 0x7a, dev + 0x10, 0x888e, func_02fa82ec, dev, 0);
        if (*(u32*)(dev + 0xc) == 0)
            return -1;
    }
    if (ARM7i_CallOp10_02FA8598(dev, 1) < 0) {
        if (ARM7i_CallOp50_02FA7C00(dev, info) >= 0 && (info[3] & 3))
            return -1;
    }
    func_02fa6e68(dev, 0);
    ARM7i_CallOps24_02FA85C4(dev, 0);
    ARM7i_CallOp28_02FA7BD4(dev, 1);
    ARM7i_CallOp88_02FA7BA8(dev, 0);
    *(u32*)(dev + 0xd8) = 1;
    func_02fa7048(dev, 0);
    data_02fd4108++;
    return 0;
}
#endif
