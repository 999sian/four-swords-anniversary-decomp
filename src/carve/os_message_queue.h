#ifndef OS_MESSAGE_QUEUE_H
#define OS_MESSAGE_QUEUE_H
struct OSMessageQueue {
    OSThreadQueue sendWait;
    OSThreadQueue recvWait;
    void** slots;
    s32 capacity;
    s32 head;
    s32 count;
};
#endif
