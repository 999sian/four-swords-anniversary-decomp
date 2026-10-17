/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;

#define REG_IME (*(vu16*)0x04000208)

extern void FUN_037c5ac4(int value);
extern void FUN_037c5ad8(int value);
extern void MI_CpuFill8(void* dst, u32 value, u32 size);
extern void OS_UnlockMutex(void* mutex, u32 flags);
extern void SVC_WaitByLoop(int count);
extern void FUN_037c87bc(u16 mask, u16 value);
extern void OS_CancelAlarm(void* alarm);
extern int OS_SendMessage(void* queue, void* message, int flags);
extern u16 CalcDecayCoeff(int value);
extern u16 data_037fc588[2];
extern u16 data_037fc82c;
extern u16 data_037fc83c;
extern u16 data_037fc848;
extern u8 data_037fc97c[];
extern u8 data_037fc99c[];
extern struct { u32 pending; u32 value; } data_037fe058;
extern struct { u32 word0; u32 word4; } data_037fe534;

#if ARM7_FUNCTION == 1
// rom: 0x037c0120 OS_EnableInterrupts
u16 OS_EnableInterrupts(void)
{
    u16 previous = REG_IME;
    REG_IME = 1;
    return previous;
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037c0298 FUN_037c0298
void FUN_037c0298(void) { FUN_037c5ad8(1); }
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037c02a8 FUN_037c02a8
void FUN_037c02a8(void) { FUN_037c5ac4(1); }
#endif

#if ARM7_FUNCTION == 4
// rom: 0x037c02b8 FUN_037c02b8
void FUN_037c02b8(void* dst, u32 size) { MI_CpuFill8(dst, 0, size); }
#endif

#if ARM7_FUNCTION == 5
// rom: 0x037c4318 OS_DisableInterrupts
u16 OS_DisableInterrupts(void)
{
    u16 previous = REG_IME;
    REG_IME = 0;
    return previous;
}
#endif

#if ARM7_FUNCTION == 6
// rom: 0x037c44b4 FUN_037c44b4
u16 FUN_037c44b4(void) { return data_037fc588[0]; }
#endif

#if ARM7_FUNCTION == 7
// rom: 0x037c44c4 FUN_037c44c4
u16 FUN_037c44c4(void) { return data_037fc588[1]; }
#endif

#if ARM7_FUNCTION == 8
// rom: 0x037c44d4 FUN_037c44d4
void FUN_037c44d4(void) { data_037fc588[1] = 1; }
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037c4f4c OS_IsThreadTerminated
int OS_IsThreadTerminated(u8* thread) { return *(u32*)(thread + 0x48) == 2; }
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037c57e8 FUN_037c57e8
void FUN_037c57e8(void* mutex) { OS_UnlockMutex(mutex, 0x10000000); }
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037c5bc0 FUN_037c5bc0
void FUN_037c5bc0(int id, u32 value) { ((u32*)0x02fffda0)[id] = value; }
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037c6394 OS_IsTickAvailable
u16 OS_IsTickAvailable(void) { return data_037fc82c; }
#endif

#if ARM7_FUNCTION == 13
// rom: 0x037c64bc OS_GetTickLo
u16 OS_GetTickLo(void) { return *(vu16*)0x04000100; }
#endif

#if ARM7_FUNCTION == 14
// rom: 0x037c6598 OS_IsAlarmAvailable
u16 OS_IsAlarmAvailable(void) { return data_037fc83c; }
#endif

#if ARM7_FUNCTION == 15
// rom: 0x037c65a8 OS_CreateAlarm
void OS_CreateAlarm(u32* alarm)
{
    alarm[0] = 0;
    alarm[2] = 0;
}
#endif

#if ARM7_FUNCTION == 16
// rom: 0x037c697c OS_IsVAlarmAvailable
u16 OS_IsVAlarmAvailable(void) { return data_037fc848; }
#endif

#if ARM7_FUNCTION == 17
// rom: 0x037c6a60 OS_CreateVAlarm
void OS_CreateVAlarm(u32* alarm)
{
    alarm[0] = 0;
    alarm[2] = 0;
    alarm[8] = 0;
}
#endif

#if ARM7_FUNCTION == 18
// rom: 0x037c6f24 OS_SpinWait
void OS_SpinWait(int cycles) { SVC_WaitByLoop(cycles / 4); }
#endif

#if ARM7_FUNCTION == 19
// rom: 0x037c6f3c OS_GetBootType
u16 OS_GetBootType(void) { return *(u16*)0x02fffc40; }
#endif

#if ARM7_FUNCTION == 20
// rom: 0x037c716c FUN_037c716c
u16 FUN_037c716c(void)
{
    u16 previous = REG_IME;
    REG_IME = 1;
    return previous;
}
#endif

#if ARM7_FUNCTION == 21
// rom: 0x037c87dc FUN_037c87dc
void FUN_037c87dc(int value) { FUN_037c87bc(0xc000, value); }
#endif

#if ARM7_FUNCTION == 22
// rom: 0x037c884c FUN_037c884c
void FUN_037c884c(u16 value) { *(vu16*)0x04004c02 = value; }
#endif

#if ARM7_FUNCTION == 23
// rom: 0x037c885c FUN_037c885c
u16 FUN_037c885c(void) { return *(vu16*)0x04004c02; }
#endif

#if ARM7_FUNCTION == 24
// rom: 0x037c88bc SND_Enable
void SND_Enable(void) { *(vu8*)0x04000501 |= 0x80; }
#endif

#if ARM7_FUNCTION == 25
// rom: 0x037c89e4 SND_SetMasterVolume
void SND_SetMasterVolume(int volume) { *(vu8*)0x04000500 = volume; }
#endif

#if ARM7_FUNCTION == 26
// rom: 0x037c8df8 FUN_037c8df8
u32 FUN_037c8df8(int channel) { return *(vu32*)(0x04000400 + (channel << 4)); }
#endif

#if ARM7_FUNCTION == 27
// rom: 0x037c91b4 FUN_037c91b4
void FUN_037c91b4(void) { OS_CancelAlarm(data_037fc99c); }
#endif

#if ARM7_FUNCTION == 28
// rom: 0x037c91c8 FUN_037c91c8
void FUN_037c91c8(void) { OS_SendMessage(data_037fc97c, (void*)2, 0); }
#endif

#if ARM7_FUNCTION == 29
// rom: 0x037c9ab8 FUN_037c9ab8
void FUN_037c9ab8(u8* state, int value) { *(u16*)(state + 0x1e) = CalcDecayCoeff(value); }
#endif

#if ARM7_FUNCTION == 30
// rom: 0x037c9af8 FUN_037c9af8
void FUN_037c9af8(u8* state) { state[2] = 3; }
#endif

#if ARM7_FUNCTION == 31
// rom: 0x037c9b04 FUN_037c9b04
struct ChannelFlags {
    u8 byte0, byte1, byte2;
    u8 active : 1;
};
int FUN_037c9b04(struct ChannelFlags* state) { return state->active; }
#endif

#if ARM7_FUNCTION == 32
// rom: 0x037c9ce0 FUN_037c9ce0
void FUN_037c9ce0(u8* state)
{
    if (state) {
        *(u32*)(state + 0x48) = 0;
        *(u32*)(state + 0x4c) = 0;
    }
}
#endif

#if ARM7_FUNCTION == 33
// rom: 0x037cab34 FUN_037cab34
void FUN_037cab34(u8* state, u32 start, u32 size)
{
    *(u32*)(state + 0x24) = start;
    *(u32*)(state + 0x28) = start + size;
}
#endif

#if ARM7_FUNCTION == 34
// rom: 0x037cc914 FUN_037cc914
void FUN_037cc914(u32 value)
{
    data_037fe058.pending = 1;
    data_037fe058.value = value;
}
#endif

#if ARM7_FUNCTION == 35
// rom: 0x037cd8bc FUN_037cd8bc
u32 FUN_037cd8bc(void) { return data_037fe534.word4; }
#endif
