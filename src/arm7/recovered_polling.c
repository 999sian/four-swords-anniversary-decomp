/* Recovered C polling and device-control entries. */

#if ARM7_FUNCTION == 1
/* Recovered hardware register polling implementation. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
int FUN_037c345c(void) { u32 i; for (i=0;i<0x2800;++i) if (!(*(vu16 *)0x0480815e & 1)) return 0; return 1; }
#endif

#if ARM7_FUNCTION == 2
/* Recovered hardware register polling implementation. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
int FUN_037c3490(void) { u32 i; for (i=0;i<0x2800;++i) if (!(*(vu16 *)0x04808180 & 1)) return 0; return 1; }
#endif

#if ARM7_FUNCTION == 3
/* Recovered hardware register polling implementation. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef volatile u16 vu16;
typedef u32 Words;
typedef struct MessageQueue MessageQueue;
typedef struct Thread Thread;
void FUN_037c886c(int enable) { vu16 *control=(vu16 *)0x04004c04; if (enable) *control=(*control & 1) | 0x100; else *control=*control & 1; }
#endif
