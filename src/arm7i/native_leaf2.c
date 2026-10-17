#include "leaf2_types.h"

#if ARM7I_FUNCTION == 101
struct ARM7iLink* ARM7i_InsertAfter(struct ARM7iLink* at,struct ARM7iLink* node) { node->next=at->next; node->prev=at; at->next->prev=node; at->next=node; return node; }
#endif

#if ARM7I_FUNCTION == 102
struct ARM7iLink* ARM7i_Unlink(struct ARM7iLink* node) { node->prev->next=node->next; node->next->prev=node->prev; node->prev=node; node->next=node; return node; }
#endif

#if ARM7I_FUNCTION == 103
u16* ARM7i_CopySixHalfwords(u16* dst,const u16* a,const u16* b) { dst[0]=a[0];dst[1]=a[1];dst[2]=a[2];dst[3]=b[0];dst[4]=b[1];dst[5]=b[2];return dst; }
#endif

#if ARM7I_FUNCTION == 104
int ARM7i_EqualTwoBytes(const u8* a,const u8* b) { return a[0]==b[0] && a[1]==b[1]; }
#endif

#if ARM7I_FUNCTION == 105
struct ARM7iHistory* ARM7i_ClearHistory(struct ARM7iHistory* h) { h->count=0;h->last=0;h->recent2=0;h->recent1=0;h->recent0=0;return h; }
#endif

#if ARM7I_FUNCTION == 106
struct ARM7iHistory* ARM7i_UpdateHistory(struct ARM7iHistory* h,u32 item,u32 last) { ++h->count; if(h->recent0==0) h->recent0=item; else if(h->recent0!=item && h->recent1!=item && h->recent2!=item) { h->recent2=h->recent1;h->recent1=h->recent0;h->recent0=item; } h->last=last;return h; }
#endif

#if ARM7I_FUNCTION == 107
u8* ARM7i_FillBytes(u8* dst,u8 value,u32 count) { while(count--) *dst++=value; return dst; }
#endif

#if ARM7I_FUNCTION == 108
u8* ARM7i_UpperBytesCount(u8* dst,const u8* src,s32 count) { s32 i;for(i=0;i<count;++i){u8 c=*src++;if(c>=97 && c<=122)c-=32;*dst++=c;}return dst; }
#endif

#if ARM7I_FUNCTION == 109
u8* ARM7i_UpperByteString(u8* dst,const u8* src) { while(*src){u8 c=*src++;if(c>=97 && c<=122)c-=32;*dst++=c;}*dst=0;return dst; }
#endif

#if ARM7I_FUNCTION == 110
u32 ARM7i_CopyBytePairsCount(u8* dst,const u8* src) { u32 n=0;while(src[0]!=0 || src[1]!=0){dst[0]=src[0];dst[1]=src[1];src+=2;dst+=2;++n;}dst[0]=0;dst[1]=0;return n; }
#endif

#if ARM7I_FUNCTION == 111
u32 ARM7i_CountBytePairs(const u8* src) { u32 n=0;while(src[0]!=0 || src[1]!=0){++n;src+=2;}return n; }
#endif

#if ARM7I_FUNCTION == 112
u32 ARM7i_ReadLittle16(const u8* src) {return (u16)(src[1]<<8)|src[0];}
#endif
