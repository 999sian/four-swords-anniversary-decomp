#ifndef ARM7I_NEXT4_LEAF_TYPES_H
#define ARM7I_NEXT4_LEAF_TYPES_H
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef char check4_pointer[sizeof(void*)==4?1:-1];
typedef char check4_u8[sizeof(u8)==1?1:-1];
typedef char check4_u32[sizeof(u32)==4?1:-1];
typedef char check4_s32[sizeof(s32)==4?1:-1];
#endif
