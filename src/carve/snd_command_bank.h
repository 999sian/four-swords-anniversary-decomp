#ifndef SND_COMMAND_BANK_H
#define SND_COMMAND_BANK_H
// Probe: sCommandArray (NitroSDK snd_command.c static, PAL 0x0212a080) has no symbol of its own;
// view it at a fixed offset from the nearest defined symbol whose distance keeps the 0x...080 split.
struct SNDCommandBank { u8 pad[0x11000]; SNDCommand cmds[256]; };
extern SNDCommandBank data_02119080;

// The same array by its own address, for code that only flushes it from the cache.
#define SND_COMMAND_ARRAY          ((const void*)REGW(0x0212a080, 0x0212a060, 0x0212a140))
#define SND_COMMAND_ARRAY_SIZE     0x1800  // 256 commands of 0x18 bytes

// SDK names of functions that keep their historic linker names.
#define OS_DisableInterrupts       func_02019704
#define OS_RestoreInterrupts       R1h_EnableIrq
#define PXI_SendWordByFifo         _Z16R1b_WriteDispCntjjjjj
#define SND_RecvCommandReply       _Z13func_0201b0f0v
#define SND_FlushCommand           _Z13func_0201b2b0v

// Flags of SND_AllocCommand, SND_RecvCommandReply and SND_FlushCommand.
enum {
    SND_COMMAND_NOBLOCK   = 0,
    SND_COMMAND_BLOCK     = 1 << 0,  // wait for the ARM7 instead of giving up
    SND_COMMAND_IMMEDIATE = 1 << 1   // ask the ARM7 to process the list right away
};

// Command lists the ARM7 may hold at once; the ring has one slot more.
enum { SND_PXI_FIFO_MESSAGE_BUFSIZE = 8 };
#endif
