/* C implementations recovered from ARM7i static executable gaps. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
#ifndef ARM7I_FUNCTION
#define ARM7I_FUNCTION 0
#endif

#if ARM7I_FUNCTION == 0x03042c00
extern void ARM7i_CopyTwoBytesA(u8* out, const u8* in);
u8* ARM7i_Gap_03042C00(u8* out, int* length, const u8* entry, int count)
{
    int zero = 0;
    while (count != 0) {
        int i;
        const u8* text = entry + 1;
        for (i = 0; i < 10; i += 2, text += 2) {
            if (text[0] == 0 && text[1] == 0) goto terminated;
            if (*length == 255) return 0;
            ARM7i_CopyTwoBytesA(out, text);
            out += 2;
            ++*length;
        }
        text = entry + 14;
        for (i = 0; i < 12; i += 2, text += 2) {
            if (text[0] == 0 && text[1] == 0) goto terminated;
            if (*length == 255) return 0;
            ARM7i_CopyTwoBytesA(out, text);
            out += 2;
            ++*length;
        }
        text = entry + 28;
        for (i = 0; i < 4; i += 2, text += 2) {
            if (text[0] == 0 && text[1] == 0) goto terminated;
            if (*length == 255) return 0;
            ARM7i_CopyTwoBytesA(out, text);
            out += 2;
            ++*length;
        }
        out[0] = zero;
        out[1] = zero;
        --count;
        entry -= 32;
    }
    return out;
terminated:
    out[0] = zero;
    out[1] = zero;
    return out;
}
#endif

#if ARM7I_FUNCTION == 0x02faad18
struct Hook { u32 limit; void* arg; void (*fn)(void* arg); };
extern struct Hook data_03043f50;
void ARM7i_Gap_02FAAD18(u32 maximum, void (*callback)(void*), void* object)
{
    if (data_03043f50.limit < maximum) data_03043f50.limit = maximum;
    data_03043f50.fn = callback;
    data_03043f50.arg = object;
}
#endif

#if ARM7I_FUNCTION == 0x02fab184
extern void func_02fb0fd4(void* event, u32 flags);
void ARM7i_Gap_02FAB184(u8* object, u16 value)
{
    *(u16*)(object + 0x444) = value;
    func_02fb0fd4(object + 0x5c, 0x200);
}
#endif

#if ARM7I_FUNCTION == 0x02fabe3c
u32 ARM7i_Gap_02FABE3C(const u8* value) { return (u8)(value[1] >> 5) & 7; }
#endif

#if ARM7I_FUNCTION == 0x02fac118
extern void func_02fb0fd4(void* event, u32 flags);
void ARM7i_Gap_02FAC118(u8* object, u32 value)
{
    *(u32*)(object + 0x1f4) = value;
    func_02fb0fd4(object + 0x5c, 0x100);
}
#endif

#if ARM7I_FUNCTION == 0x02fac130
extern void func_037c7668(const void* src, void* dst, u32 size);
extern void func_02fb0fd4(void* event, u32 flags);
void ARM7i_Gap_02FAC130(u8* object, int count, const void* values)
{
    func_037c7668(values, object + 0x1fc, count * 2);
    object[0x1ef] = count;
    func_02fb0fd4(object + 0x5c, 0x20);
}
#endif

#if ARM7I_FUNCTION == 0x02fac164
void ARM7i_Gap_02FAC164(u8* object, u32 value) { *(u32*)(object + 0x244) = value; }
#endif

#if ARM7I_FUNCTION == 0x02fac16c
extern void func_02fb0fd4(void* event, u32 flags);
void ARM7i_Gap_02FAC16C(u8* object, u8 value)
{
    object[0x1ed] = value;
    func_02fb0fd4(object + 0x5c, 0x40);
}
#endif

#if ARM7I_FUNCTION == 0x02fac7e0
void ARM7i_Gap_02FAC7E0(void* object, u32 value) {}
#endif
#if ARM7I_FUNCTION == 0x02fac7e4
void ARM7i_Gap_02FAC7E4(void* object, u8 a, u8 b, u8 c, const u8* values) {}
#endif
#if ARM7I_FUNCTION == 0x02fac7e8
void ARM7i_Gap_02FAC7E8(void* object, const void* request) {}
#endif

#if ARM7I_FUNCTION == 0x02fad824
extern void func_02fb0fd4(void* event, u32 flags);
void ARM7i_Gap_02FAD824(u8* object, u8 value)
{
    object[0x4d0] = value;
    func_02fb0fd4(object + 0x5c, 0x400);
}
#endif
#if ARM7I_FUNCTION == 0x02fad83c
void ARM7i_Gap_02FAD83C(void* object) {}
#endif
#if ARM7I_FUNCTION == 0x02fad840
void ARM7i_Gap_02FAD840(void* object, const volatile u16* message)
{
    u8 i;
    for (i = 0; i < message[1]; ++i) {}
}
#endif

#if ARM7I_FUNCTION == 0x02fb1f88
struct Buf030412A4 { struct Buf030412A4* next; struct Buf030412A4* link; u16 kind; u16 pad; u32 x0c; u32 flags; s32 lim20; s32 min24; s32 lim28; s32 used; s32 pend; s32 need; };
struct Pool030412A4 { u32 x0; s32 free; struct Buf030412A4* list; };
void ARM7i_Gap_02FB1F88(struct Pool030412A4* pool, struct Buf030412A4* buf, s32 limit)
{
    s32 used = buf->used;
    buf->lim28 = limit;
    if (used > limit) {
        s32 released = used - limit;
        buf->used = used - released;
        pool->free += released;
    }
}
#endif

#if ARM7I_FUNCTION == 0x02fc3a14
u16 ARM7i_Gap_02FC3A14(void)
{
    u16 old = *(volatile u16*)0x04000208;
    *(volatile u16*)0x04000208 = 1;
    return old;
}
#endif

