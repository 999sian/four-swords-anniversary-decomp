typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* The transfer loops compare byte offsets as signed words. */
#if ARM7_FUNCTION == 1
// rom: 0x037c7448 FUN_037c7448
void FUN_037c7448(u16 value, void* dst, u32 size)
{
    for (u32 i = 0; ; i += 2) {
        if ((int)i >= (int)size) break;
        *(u16*)((u8*)dst + i) = value;
    }
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037c7460 FUN_037c7460
void FUN_037c7460(const void* src, void* dst, u32 size)
{
    for (u32 i = 0; ; i += 2) {
        if ((int)i >= (int)size) break;
        *(u16*)((u8*)dst + i) = *(const u16*)((const u8*)src + i);
    }
}
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037c747c FUN_037c747c
void FUN_037c747c(const void* src, volatile u16* port, u32 size)
{
    for (u32 i = 0; ; i += 2) {
        if ((int)i >= (int)size) break;
        *port = *(const u16*)((const u8*)src + i);
    }
}
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037c7498 FUN_037c7498
void FUN_037c7498(const volatile u16* port, void* dst, u32 size)
{
    for (u32 i = 0; ; i += 2) {
        if ((int)i >= (int)size) break;
        *(u16*)((u8*)dst + i) = *port;
    }
}
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037c74e0 FUN_037c74e0
void FUN_037c74e0(const volatile u32* src, volatile u32* dst, u32 size)
{
    for (u32 i = 0; ; i += 4) {
        if ((int)i >= (int)size) break;
        *dst = *src;
    }
}
#endif
