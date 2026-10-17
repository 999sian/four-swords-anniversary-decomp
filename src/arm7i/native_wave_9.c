/* ARM7i routines (0x02fc1268..0x02fc8394), written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;
typedef volatile u16 vu16; typedef volatile u32 vu32;

#define F8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F16(p, o) (*(u16*)((u8*)(p) + (o)))
#define F32(p, o) (*(u32*)((u8*)(p) + (o)))
#define IME (*(vu16*)0x04000208)

static inline u16 SetIme(u16 value) { u16 old = IME; IME = value; return old; }

#if ARM7I_FUNCTION == 0x02fc68e0
extern u8 data_02fe472c[];
u32 ARM7i_Get2E0_02FC68E0(void) { return F32(data_02fe472c, 0x2e0); }
#endif

#if ARM7I_FUNCTION == 0x02fc6a30
extern u8 data_02fe472c[];
u32 ARM7i_Get2E4_02FC6A30(void) { return F32(data_02fe472c, 0x2e4); }
#endif

#if ARM7I_FUNCTION == 0x02fc1268
u16 ARM7i_DisableIme_02FC1268(void) { return SetIme(0); }
#endif

#if ARM7I_FUNCTION == 0x02fc2f10
u16 ARM7i_DisableIme_02FC2F10(void) { return SetIme(0); }
#endif

#if ARM7I_FUNCTION == 0x02fc4634
void func_02fc2edc(vu16* reg, u16 bits);
void ARM7i_Set4824Bit9_02FC4634(void) { func_02fc2edc((vu16*)0x04004824, 0x200); }
#endif

#if ARM7I_FUNCTION == 0x02fc464c
void func_02fc2edc(vu16* reg, u16 bits);
void ARM7i_Set4824Bit8_02FC464C(void) { func_02fc2edc((vu16*)0x04004824, 0x100); }
#endif

#if ARM7I_FUNCTION == 0x02fc4664
void func_02fc2f28(vu16* reg, u16 mask);
void ARM7i_Clear4824Bit8_02FC4664(void) { func_02fc2f28((vu16*)0x04004824, 0xfeff); }
#endif

#if ARM7I_FUNCTION == 0x02fc4a98
u16 ARM7i_SwapBytes_02FC4A98(const u16* p) {
    u16 v = *p;
    return (u16)(((v & 0xff) << 8) | ((v & 0xff00) >> 8));
}
#endif

#if ARM7I_FUNCTION == 0x02fc6350
extern u8 data_02fe1718;
void func_02fc64e8(void);
void ARM7i_SetFlag10_02FC6350(void) { data_02fe1718 |= 0x10; func_02fc64e8(); }
#endif

#if ARM7I_FUNCTION == 0x02fc7868
extern u32 data_02fe4a20[];
void ARM7i_ClearSlot_02FC7868(s32 index) {
    if (index < 0) return;
    if ((u32)index < 26) data_02fe4a20[index] = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc783c
struct Count25 { u32 value:25; u32 high:7; };
extern u32 data_02fe4a20[];
void ARM7i_SetSlot_02FC783C(s32 index, const struct Count25* count) {
    if (index < 0) return;
    if ((u32)index < 26) data_02fe4a20[index] = count->value + 1;
}
#endif

#if ARM7I_FUNCTION == 0x02fc30e8
extern u32 data_037fc4b8;
extern u8 data_02fdd324[];
void func_037c5540(void* entry, void (*callback)(void), void* arg);
void ARM7i_Reset_02FC30E8(void) {
    data_037fc4b8 = 0;
    func_037c5540(data_02fdd324, ARM7i_Reset_02FC30E8, 0);
}
#endif

#if ARM7I_FUNCTION == 0x02fc546c
struct Hooks1608 { void (*f0)(void); void (*f4)(void); };
extern struct Hooks1608 data_02fe1608;
void func_02fc5498(void);
void ARM7i_Run_02FC546C(void) {
    func_02fc5498();
    if (data_02fe1608.f4) data_02fe1608.f4();
}
#endif

#if ARM7I_FUNCTION == 0x02fc2258
u16 func_02fc1268(void);
void func_037c67bc(void* arg);
extern u8 data_02fdd384[];
void ARM7i_Call67BC_02FC2258(void) {
    u16 ime = func_02fc1268();
    func_037c67bc(data_02fdd384);
    SetIme(ime);
}
#endif

#if ARM7I_FUNCTION == 0x02fc2f5c
u16 func_02fc2f10(void);
void ARM7i_CopyHalf_02FC2F5C(vu16* dst, const vu16* src) {
    u16 ime = func_02fc2f10();
    *dst = *src;
    SetIme(ime);
}
#endif

#if ARM7I_FUNCTION == 0x02fc2fc8
u16 func_02fc2f10(void);
extern u32 data_02fdd2b0;
void ARM7i_SetD2B0_02FC2FC8(void) {
    u16 ime = func_02fc2f10();
    data_02fdd2b0 = 1;
    SetIme(ime);
}
#endif

#if ARM7I_FUNCTION == 0x02fc2ff8
u16 func_02fc2f10(void);
extern u32 data_02fdd2b0;
void ARM7i_ClearD2B0_02FC2FF8(void) {
    u16 ime = func_02fc2f10();
    data_02fdd2b0 = 0;
    SetIme(ime);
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

#if ARM7I_FUNCTION == 0x02fc4aec
u32 func_037c6ec0(void);
void func_037c6ed4(u32 state);
extern u8* data_02fcc1cc;
void ARM7i_SetBits34_02FC4AEC(u32 bits) {
    u32 state = func_037c6ec0();
    F32(data_02fcc1cc, 0x34) |= bits;
    func_037c6ed4(state);
}
#endif

#if ARM7I_FUNCTION == 0x02fc4b1c
u32 func_037c6ec0(void);
void func_037c6ed4(u32 state);
extern u8* data_02fcc1cc;
void ARM7i_ClearBits34_02FC4B1C(u32 bits) {
    u32 state = func_037c6ec0();
    F32(data_02fcc1cc, 0x34) &= ~bits;
    func_037c6ed4(state);
}
#endif

#if ARM7I_FUNCTION == 0x02fc2edc
u16 func_02fc2f10(void);
void ARM7i_OrHalf_02FC2EDC(vu16* reg, u16 bits) {
    u16 ime = func_02fc2f10();
    *reg |= bits;
    SetIme(ime);
}
#endif

#if ARM7I_FUNCTION == 0x02fc2f28
u16 func_02fc2f10(void);
void ARM7i_AndHalf_02FC2F28(vu16* reg, u16 mask) {
    u16 ime = func_02fc2f10();
    *reg &= mask;
    SetIme(ime);
}
#endif

#if ARM7I_FUNCTION == 0x02fc4154
void func_03043bb4(vu16* reg, u16 value);
void ARM7i_Set4826_02FC4154(u32 value) {
    if (value == 0x200) func_03043bb4((vu16*)0x04004826, 0x200);
    else func_03043bb4((vu16*)0x04004826, value);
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

#if ARM7I_FUNCTION == 0x02fc6cdc
u32 func_037c6ec0(void);
void func_037c6ed4(u32 state);
void func_02fc31d0(void);
extern u8 data_02fe4a14[];
void ARM7i_Poll_02FC6CDC(void) {
    u32 state = func_037c6ec0();
    if (F32(data_02fe4a14, 8)) func_02fc31d0();
    func_037c6ed4(state);
}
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

#if ARM7I_FUNCTION == 0x02fc6318
extern u8 data_02fe1718[];
void func_02fc628c(void);
int ARM7i_IsFlag10_02FC6318(void) {
    if (F32(data_02fe1718, 0xc) == 0) func_02fc628c();
    return (data_02fe1718[0] & 0x10) ? 1 : 0;
}
#endif

#if ARM7I_FUNCTION == 0x02fc6fbc
struct Entry54 { u8 b0; u8 kind:3; u8 rest:5; u8 pad[0x52]; };
struct Entry54* func_02fc6b74(void);
void func_02fc0820(u32 value);
void ARM7i_Notify_02FC6FBC(s32 index) {
    func_02fc0820(func_02fc6b74()[index].kind == 0 ? 0x400 : 0x401);
}
#endif

#if ARM7I_FUNCTION == 0x02fc2f8c
u16 func_02fc2f10(void);
u16 ARM7i_NandHalf_02FC2F8C(vu16* reg, u16 mask) {
    u16 ime = func_02fc2f10();
    u16 old = *reg;
    *reg = ~(old & mask);
    SetIme(ime);
    return old;
}
#endif

#if ARM7I_FUNCTION == 0x02fc5498
extern u8 data_02fe1608[];
void func_02fc0d4c(u32 value);
u8* func_02fb288c(u32 handle);
void ARM7i_Stop_02FC5498(void) {
    u8* p;
    F32(data_02fe1608, 8) = 0;
    func_02fc0d4c(0x400);
    p = func_02fb288c(F32(data_02fe1608, 0xc));
    if (p) F32(p, 0x4b0) &= ~0x80;
}
#endif

#if ARM7I_FUNCTION == 0x02fc3294
void func_02fc2edc(vu16* reg, u16 bits);
void func_02fc2258(void);
void ARM7i_Setup4900_02FC3294(void) {
    *(vu16*)0x04004900 = *(vu16*)0x04004900 & ~0x1800;
    func_02fc2edc((vu16*)0x04004822, 0x200);
    func_02fc2edc((vu16*)0x04004822, 0x100);
    func_02fc2258();
}
#endif

#if ARM7I_FUNCTION == 0x02fc43fc
extern u8* data_02fcc1cc;
void func_03043bb4(vu16* reg, u16 value);
void func_02fc3bb8(u32 value);
void ARM7i_Setup4804_02FC43FC(void) {
    vu16* reg = (vu16*)0x04004804;
    func_03043bb4(reg, 0);
    func_03043bb4(reg + 1, F16(data_02fcc1cc, 0x2c));
    func_02fc3bb8(0xd);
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

#if ARM7I_FUNCTION == 0x02fc2198
extern void (*data_02fe15f8)(void);
void func_02fc35f0(void);
void func_03043a20(u32 a, u32 b, u32 c);
void ARM7i_Begin35F0_02FC2198(u32 a, u32 b, u32 c) {
    *(vu16*)0x04004900 &= 0xfffd;
    *(vu16*)0x040048d8 = 0;
    data_02fe15f8 = func_02fc35f0;
    func_03043a20(a, b, c);
}
#endif

#if ARM7I_FUNCTION == 0x02fc2810
extern void (*data_02fe15f8)(void);
void func_02fc3754(void);
void func_03043748(u32 a, u32 b, u32 c);
void ARM7i_Begin3754_02FC2810(u32 a, u32 b, u32 c) {
    *(vu16*)0x04004900 &= 0xfffd;
    *(vu16*)0x040048d8 = 0;
    data_02fe15f8 = func_02fc3754;
    func_03043748(a, b, c);
}
#endif

#if ARM7I_FUNCTION == 0x02fc76b4
s32 ARM7i_CompareWide_02FC76B4(const u16* a, const u16* b) {
    s32 diff = 0;
    s32 i;
    for (i = 0; i < 0x7fffffff; i++) {
        diff = a[i] - b[i];
        if (diff != 0 || a[i] == 0) break;
    }
    return diff;
}
#endif

#if ARM7I_FUNCTION == 0x02fc6a40
s32 ARM7i_WidenString_02FC6A40(u16* dst, const s8* src, s32 size) {
    s32 i;
    for (i = 0; i < size - 1 && src[i] != 0; i++) dst[i] = (u8)src[i];
    dst[i] = 0;
    return i;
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
