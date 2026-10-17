/* The ExpHeap initializer installs this two-entry dispatch record.
 * Alloc/free consumers load function pointers at offsets 0 and 4.
 * The following callback pair remains raw because its consumers are unreviewed. */
typedef struct SDKAllocator SDKAllocator;
typedef struct ExpHeapAllocatorCallbacks {
    void* (*alloc)(SDKAllocator*, unsigned int);
    void (*free)(SDKAllocator*, void*);
} ExpHeapAllocatorCallbacks;

extern void* func_020c2b90(SDKAllocator*, unsigned int);
extern void func_020c2ba4(SDKAllocator*, void*);

ExpHeapAllocatorCallbacks data_020df02c = {
    func_020c2b90, func_020c2ba4
};
