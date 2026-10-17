// Pool storage grows backward; the object pointer table reserves four bytes per entry.
struct PoolItem {
    const void* type;
    const void* data;
    unsigned int size;
};
struct PoolObject;
typedef void (*PoolCleanup)(PoolObject*);
struct PoolObject { const PoolCleanup* methods; };
struct PoolView {
    unsigned char pad[0x14];
    char* data;
    unsigned int capacity;
    unsigned int used;
    PoolObject** objects;
    int objectCount;
};
#include "../region.h"

extern "C" void* memcpy(void*,const void*,unsigned int);
extern "C" void* memset(void*,int,unsigned int);

// rom: 0x0208f29c _ZN4Pool7setFlagEv
extern "C" void _ZN4Pool7setFlagEv(void* self)
{ *(unsigned char*)((char*)self + 56) = 1; }

// rom: 0x0208f2a8 copyText
extern "C" int copyText(PoolView* pool,PoolItem* output,const PoolItem* input)
{

    unsigned int size=input->size;
    unsigned int padded=(size+3)&~3u;
    unsigned int available=pool->capacity-pool->used;
    unsigned int space=available-pool->objectCount*4;
    char* end=pool->data+available;
    output->type=0;output->data=0;output->size=0;
    if(padded>space)return 0;
    char* destination=end-padded;
    pool->used+=padded;
    memcpy(destination,input->data,size);
    output->type=input->type;output->data=destination;output->size=input->size;
    return 1;
}

// rom: 0x0208f32c reset
extern "C" void reset(PoolView* pool)
{

    if(!pool->data)return;
    for(int i=0;i<pool->objectCount;++i) {
        PoolObject* object=pool->objects[i];
        PoolCleanup cleanup=object->methods[0];
        cleanup(object);
    }
    memset(pool->data,0,pool->capacity);
    pool->used=0;pool->objectCount=0;
}

