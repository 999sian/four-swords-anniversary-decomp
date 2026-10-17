/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned short vu16;

extern int OS_SendMessage(void* queue, void* message, int flags);
extern int FUN_037d8254(void* arg);

#if ARM7_FUNCTION == 3
// rom: 0x037d5b08 FUN_037d5b08
int FUN_037d5b08(void* queue)
{
    int result = 1;
    if (OS_SendMessage(queue, (void*)17, 1) == 1)
        result = 0;
    return -result;
}
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037d5b30 FUN_037d5b30
void* FUN_037d5b30(void** link)
{
    void* next = link[1];
    if (next != link) {
        void** item = (void**)next;
        void* prev = item[0];
        void* after = item[1];
        *(void**)after = prev;
        ((void**)prev)[1] = after;
        item[1] = next;
        item[0] = next;
        return next;
    }
    return 0;
}
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037d5be8 FUN_037d5be8
int FUN_037d5be8(u8* object)
{
    if ((object[0] & 15) < 3)
        return 0;
    return FUN_037d8254(object);
}
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037d6188 FUN_037d6188
u32 FUN_037d6188(u32 value)
{
    u32 result = 0;
    if (value & 1) result |= 0x00300000;
    if (value & 2) result |= 0x00060000;
    if (value & 4) result |= 0x00018000;
    if (value & 8) result |= 0x00000180;
    if (value & 16) result |= 0x00000060;
    if (value & 32) result |= 0x00000010;
    return result;
}
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037d61c4 FUN_037d61c4
u32 FUN_037d61c4(u32 value, u32 mask)
{
    u32 bit = 1;
    u32 index = 0;
    while (index < 32) {
        if (mask & (bit << index)) {
            u32 selected = bit << index;
            if (value & selected)
                return selected;
        }
        ++index;
    }
    return bit << index;
}
#endif

#if ARM7_FUNCTION == 31
// rom: 0x037d7448 FUN_037d7448
int FUN_037d7448(u8* object)
{
    if (*(int*)(object + 64) < 0)
        return 0;
    return (object[23] & 75) == 0;
}
#endif

#if ARM7_FUNCTION == 40
// rom: 0x037d7ae4 FUN_037d7ae4
void* FUN_037d7ae4(void* node, void** link)
{
    void** item = node;
    link[0] = item[0];
    link[1] = item[1];
    *(void**)item[1] = link;
    ((void**)item[0])[1] = link;
    return link;
}
#endif

#if ARM7_FUNCTION == 42
// rom: 0x037d7b74 FUN_037d7b74
void FUN_037d7b74(void* node)
{
    void** item = node;
    *(void**)item[1] = item[0];
    ((void**)item[0])[1] = item[1];
    item[1] = item;
    item[0] = item;
}
#endif

#if ARM7_FUNCTION == 53
// rom: 0x037d8224 FUN_037d8224
int FUN_037d8224(void) { return 0; }
#endif

#if ARM7_FUNCTION == 55
// rom: 0x037d8238 FUN_037d8238
int FUN_037d8238(void) { return 0; }
#endif

#if ARM7_FUNCTION == 56
// rom: 0x037d8240 FUN_037d8240
int FUN_037d8240(void) { return 0; }
#endif

#if ARM7_FUNCTION == 57
// rom: 0x037d8248 FUN_037d8248
void FUN_037d8248(void) { }
#endif

#if ARM7_FUNCTION == 58
// rom: 0x037d824c FUN_037d824c
int FUN_037d824c(void) { return 0; }
#endif

#if ARM7_FUNCTION == 59
// rom: 0x037d8254 FUN_037d8254
int FUN_037d8254(void* ignored) { return 0; }
#endif

#if ARM7_FUNCTION == 65
// rom: 0x037d8484 FUN_037d8484
void FUN_037d8484(void) { }
#endif

#if ARM7_FUNCTION == 66
// rom: 0x037d8488 FUN_037d8488
u16 FUN_037d8488(volatile u16* value, u16 mask)
{
    u16 old = *value;
    *value = (u16)~(old & mask);
    return old;
}
#endif
