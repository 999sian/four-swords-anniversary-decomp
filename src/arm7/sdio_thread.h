#ifndef ARM7_SDIO_THREAD_H
#define ARM7_SDIO_THREAD_H

typedef struct SdioThread {
    unsigned char osThread[0xa4];
    unsigned char* stack;
    unsigned int stackSize;
    unsigned int prio;
    int stop;
    unsigned char queue[0x20];
    void* arg;
    int (*func)(void*);
} SdioThread;

typedef struct SdioLink { struct SdioLink *next, *prev; } SdioLink;
typedef struct SdioContext {
    SdioLink list0;
    SdioLink list8;
    unsigned char mutex10[0x18];
    SdioLink list28;
    unsigned char lock30[0x20];
    SdioLink list50;
    unsigned char lock58[0x20];
    SdioLink list78;
    unsigned char lock80[0x20];
    int alloc0, alloc1, count0, count1, limit0, limit1;
    unsigned int enabled, timeout, retry, period, clock;
    unsigned short mode, block0, block1, reserved_d2;
    unsigned int poll;
    unsigned char flags;
    unsigned char reserved_d9[7];
    SdioThread thread;
    void* messages;
    unsigned int slots, state;
    int max_pending;
} SdioContext;

extern SdioContext* data_037ff468;
int FUN_037d9b80(SdioThread* thread, int (*func)(void*), void* arg);
int FUN_037d5c0c(void* arg);
int FUN_037d5e58(void* arg);
int FUN_037d8c84(void* arg);

#endif
