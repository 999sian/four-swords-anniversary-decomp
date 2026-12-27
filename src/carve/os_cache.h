#pragma once

struct OSCacheNode {
    OSCacheNode* next;
    unsigned long index;
    unsigned char* data;
};
struct OSCache {
    unsigned long shift;
    OSCacheNode* head;
    OSCacheNode* free;
    OSCacheNode* pending;
    int cachedCount;
    int freeCount;
    unsigned long capacity;
};

extern "C" void func_02016788(OSCache* cache, unsigned long head, unsigned long bits);
