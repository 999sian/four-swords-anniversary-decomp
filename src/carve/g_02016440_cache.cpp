#include "../regions/r1e.h"
#include "os_cache.h"

extern "C" u32 func_02015528(u32);
extern "C" u32 data_02129880;

// rom: 0x02016788 func_02016788
extern "C" void func_02016788(OSCache* cache, unsigned long head, unsigned long bits)
{
    u32 irq = func_02019704();
    OSCacheNode** tail = &cache->pending;
    while (*tail) {
        u32 pos = (*tail)->index - head;
        if (pos < 32 && (bits & (1u << pos))) bits &= ~(1u << pos);
        tail = &(*tail)->next;
    }

    int needed = (int)func_02015528(bits) - cache->freeCount;
    if (needed > 0) {
        OSCacheNode** link = &cache->head;
        int n = cache->cachedCount;
        while (*link) {
            if (--n < needed) {
                OSCacheNode** last = &cache->free;
                while (*last) last = &(*last)->next;
                *last = *link;
                *link = 0;
                cache->cachedCount -= needed;
                cache->freeCount += needed;
                break;
            }
            link = &(*link)->next;
        }
    }

    while (cache->free && bits) {
        OSCacheNode* node = cache->free;
        u32 pos = 32 - e_clz(~bits & (bits - 1));
        cache->free = node->next;
        node->index = head + pos;
        node->next = 0;
        *tail = node;
        tail = &node->next;
        --cache->freeCount;
        --cache->capacity;
        bits &= ~(1u << pos);
    }

    R1h_EnableIrq(irq);
    if (bits) {
        if (!data_02129880) data_02129880 = 1;
    }
}

