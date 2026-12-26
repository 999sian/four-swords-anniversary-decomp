#include "../arm7/network_config.h"
#include "native_recovered_network.h"

#define F32(p, o) (*(u32*)((u8*)(p) + (o)))
#define FPTR(p, o) (*(u8**)((u8*)(p) + (o)))

struct NetworkWork {
    int arena, heap;
    u32 priority, threadPriority;
    u8 pad[0x2298 - 0x10];
    u8 mutex[0x22c8 - 0x2298];
    u32 options, flags;
    u8* lock;
    u8* state;
    u8 pad1[0x23b4 - 0x22d8];
    u8 queue[0x20];
    u8 messages[0x40];
    u8 pad2[0x3914 - 0x2414];
    u32 started;
};

extern struct NetworkWork data_02fced30;
extern int ARM7i_TailCall_02F90620(void);
extern void func_037c5794(void* mutex);
extern void func_037c57e8(void* mutex);
extern u32 ARM7i_02F90940(void);
extern void ARM7i_02F909A4(u32 message);
extern void ARM7i_02F909E4(u32 request);
extern void ARM7i_02F90A38(u32 request);
extern void func_037c513c(u32 ticks);
extern void func_037c886c(int value);
extern int func_037d82d0(Arm7NetworkConfig config, u32 mode);
extern int func_037d8e94(u32 mode, u32 options);
extern int ARM7i_02F94368(u32 a, u32 b);
extern int ARM7i_02F941A8(u8* obj, u32 a, u32 b);
extern int ARM7i_02F9443C(int a, u32 b);
extern void ARM7i_02FAAD3C(u32* config);
extern int ARM7i_02FAD168(int index, u32 callback);

#define REGISTER_CALLBACKS(work) do {                  \
    u32 config[6];                                     \
    u8* settings = *(u8**)0x02fffdfc;                  \
    config[0] = (u32)ARM7i_02F94368;                   \
    config[1] = (u32)ARM7i_02F941A8;                   \
    config[2] = (work)->priority;                      \
    config[3] = F32(settings, 0x1e4);                  \
    config[4] = F32(settings, 0x1e8);                  \
    config[5] = F32(settings, 0x1ec);                  \
    ARM7i_02FAAD3C(config);                            \
    ARM7i_02FAD168(0, (u32)ARM7i_02F9443C);            \
} while (0)

#define SEND_RESULT(request, status) do {              \
    u16* message = (u16*)ARM7i_02F90940();             \
    if (message != 0) {                                \
        message[0] = (request);                        \
        message[1] = (status);                         \
        ARM7i_02F909A4((u32)message);                  \
    }                                                  \
} while (0)

#if ARM7I_FUNCTION == 0x02f91550
extern u32 data_037fc5ac[];
extern u32 data_02fcbad4;
extern void func_037c5518(void* queue, void* buf, u32 n);
extern void ARM7i_02F917CC(int enable);
extern u32 ARM7i_02F91834(u32 reg);
extern u32 func_037c5134(u32 thread);
extern void func_037c5088(u32 thread, u32 priority);

void ARM7I_02F91550(u8* req)
{
    struct NetworkWork* work = &data_02fced30;
    u8* lock;
    u32 flags;
    u32 thread = data_037fc5ac[1];
    u32 old;
    Arm7NetworkConfig arg;
    if (!ARM7i_TailCall_02F90620()) {
        func_037c5794(work->mutex);
        SEND_RESULT(3, 3);
        func_037c57e8(work->mutex);
        return;
    }
    lock = FPTR(req, 4);
    work->lock = lock;
    work->state = FPTR(req, 8);
    FPTR(lock, 0xc) = FPTR(req, 8);
    F32(lock, 4) = F32(req, 0xc);
    flags = F32(req, 0x10);
    work->flags = flags;
    F32(work->state, 0x30) = 0x210000b1;
    func_037c5518(work->queue, work->messages, 16);
    ARM7i_02F909E4(3);
    if (flags) {
        if (data_02fcbad4 == 1) {
            ARM7i_02F917CC(0);
            func_037c513c(1);
            data_02fcbad4 = 0;
        }
        func_037c886c(0);
        func_037c513c(5);
        if ((((int)ARM7i_02F91834(0x30) & 0x10) >> 4) == 0) {
            ARM7i_02F917CC(1);
            func_037c513c(1);
        }
    }
    old = func_037c5134(thread);
    func_037c5088(thread, work->threadPriority);
    arg.arena = work->arena;
    arg.heap = work->heap;
    arg.clock = work->priority;
    arg.receiver_priority = work->priority;
    arg.priority = work->threadPriority;
    if (func_037d82d0(arg, 3) == 1 && func_037d8e94(3, work->options) == 1) {
        REGISTER_CALLBACKS(work);
        func_037c5088(thread, old);
        work->started = 1;
        return;
    }
    func_037c5794(work->mutex);
    ARM7i_02F90A38(3);
    SEND_RESULT(3, 10);
    func_037c57e8(work->mutex);
    F32(work->lock, 4) = 0;
    work->lock = 0;
    work->state = 0;
}
#endif

#if ARM7I_FUNCTION == 0x02f93cf8
extern u8 data_02fd0d30[];
extern int ARM7i_02FACE2C(u8* handle);
extern void ARM7i_02FAAE5C(void);
extern int ARM7i_02FAB1A0(u8* handle);
extern int func_037d8f8c(void);
extern void func_037d82c4(void);

void ARM7I_02F93CF8(void)
{
    struct NetworkWork* work = &data_02fced30;
    u8* handle = FPTR(FPTR(data_02fd0d30, 0x2d4), 0x28);
    u16 status;
    Arm7NetworkConfig arg;
    if (ARM7i_02FACE2C(handle) != 0) {
        status = 9;
        goto fail;
    }
    ARM7i_02FAAE5C();
    if (ARM7i_02FAB1A0(handle) != 0) {
        status = 9;
        goto fail;
    }
    if (func_037d8f8c() != 1) {
        status = 10;
        goto fail;
    }
    func_037d82c4();
    arg.arena = work->arena;
    arg.heap = work->heap;
    arg.clock = work->priority;
    arg.receiver_priority = work->priority;
    arg.priority = work->priority;
    if (func_037d82d0(arg, 3) != 1) {
        status = 10;
        goto fail;
    }
    if (func_037d8e94(3, work->options) != 1) {
        status = 10;
        goto fail;
    }
    REGISTER_CALLBACKS(work);
    return;
fail:
    func_037c5794(work->mutex);
    ARM7i_02F90A38(1);
    SEND_RESULT(1, status);
    func_037c57e8(work->mutex);
}
#endif

#if ARM7I_FUNCTION == 0x02f93e74
extern u32 ARM7i_02F94100(u32 reg, u8 value, u8 mask);
extern u32 ARM7i_02F9416C(u32 reg);

void ARM7I_02F93E74(u8* req)
{
    struct NetworkWork* work = &data_02fced30;
    u8* lock;
    u32 mode;
    Arm7NetworkConfig arg;
    if (!ARM7i_TailCall_02F90620()) {
        func_037c5794(work->mutex);
        SEND_RESULT(19, 3);
        func_037c57e8(work->mutex);
        return;
    }
    lock = FPTR(req, 4);
    work->lock = lock;
    work->state = FPTR(req, 8);
    FPTR(lock, 0xc) = FPTR(req, 8);
    F32(lock, 4) = F32(req, 0xc);
    mode = F32(req, 0x14);
    if (mode == 0)
        work->flags = 0;
    else
        work->flags = F32(req, 0x10);
    F32(work->state, 0x30) = 0x210000b1;
    ARM7i_02F909E4(19);
    ARM7i_02F94100(0x30, 0, 2);
    func_037c886c(0);
    func_037c513c(5);
    if (mode == 1) {
        if ((((int)ARM7i_02F9416C(0x30) & 0x10) >> 4) == 1)
            ARM7i_02F94100(0x30, 0, 0x10);
        func_037c513c(1);
        ARM7i_02F94100(0x30, 0x10, 0x10);
    } else if ((((int)ARM7i_02F9416C(0x30) & 0x10) >> 4) == 0) {
        func_037c5794(work->mutex);
        ARM7i_02F90A38(19);
        SEND_RESULT(19, 7);
        func_037c57e8(work->mutex);
        F32(work->lock, 4) = 0;
        work->lock = 0;
        work->state = 0;
        return;
    }
    arg.arena = work->arena;
    arg.heap = work->heap;
    arg.clock = work->priority;
    arg.receiver_priority = work->priority;
    arg.priority = work->priority;
    if (func_037d82d0(arg, 3) == 1 && func_037d8e94(3, work->options) == 1) {
        REGISTER_CALLBACKS(work);
        return;
    }
    func_037c5794(work->mutex);
    ARM7i_02F90A38(19);
    SEND_RESULT(19, 10);
    func_037c57e8(work->mutex);
    F32(work->lock, 4) = 0;
    work->lock = 0;
    work->state = 0;
}
#endif
