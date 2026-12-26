/* Heap sort with an element comparator and byte-wise exchanges. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
void FUN_037c367c(void *base, u32 count, u32 size, int (*compare)(const void *, const void *)) {
    u32 root, child, bytes;
    u8 *array=base, *root_element, *last, *element, *parent, *a, *b;
    if (count<2) return;
    root=(count>>1)+1;
    root_element=array+size*(root-1);
    last=array+size*(count-1);
    for (;;) {
        if (root>1) { --root; root_element-=size; }
        else {
            bytes=size; a=last; b=root_element;
            while (bytes) { u8 x=*a, y=*b; --bytes; *b++=x; *a++=y; }
            if (--count==1) return;
            last-=size;
        }
        element=array+size*(root-1); child=root;
        while (count >= child*2) {
            child*=2; parent=element; element=array+size*(child-1);
            if (count>child && compare(element,element+size)<0) { ++child; element+=size; }
            if (compare(parent,element)>=0) break;
            bytes=size; a=element; b=parent;
            while (bytes) { u8 x=*a, y=*b; --bytes; *b++=x; *a++=y; }
        }
    }
}
