#ifndef OBJECT_VRAM_RESOURCE_SIZE_LISTS_H
#define OBJECT_VRAM_RESOURCE_SIZE_LISTS_H

/* Same eight-byte writable resource-size record proven in data batch six. */
typedef struct ResourceSizeCacheRecord {
    unsigned int resourceId : 24;
    unsigned int reservedFlags : 7;
    unsigned int anotherRecord : 1;
    unsigned int cachedBytes;
} ResourceSizeCacheRecord;

#define gObjectVramResourceSizeRecords data_020dd4b4
#define gObjectVramResourceSizeLists data_02117bc4
extern ResourceSizeCacheRecord gObjectVramResourceSizeRecords[135];
extern ResourceSizeCacheRecord* gObjectVramResourceSizeLists[146];

#endif
