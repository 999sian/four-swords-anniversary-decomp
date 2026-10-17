#include "leaf3_types.h"

#if ARM7I_FUNCTION == 201
void ARM7i_IncrementBigEndianBytes(u8* p,s32 length) {s32 i;for(i=(s32)((u32)length-1);i>=0;--i){p[i]++;if(p[i]!=0)break;}}
#endif

#if ARM7I_FUNCTION == 202
u32 ARM7i_ReadSplitIndex(const struct ARM7iSelectorPrefix* f,const struct ARM7iSplitEntryPrefix* e) {if(f->selector==8)return e->low | ((u32)e->high<<16);return e->low;}
#endif

#if ARM7I_FUNCTION == 203
void ARM7i_WriteSplitIndex(const struct ARM7iSelectorPrefix* f,struct ARM7iSplitEntryPrefix* e,u32 v) {e->low=v;if(f->selector==8)e->high=v>>16;}
#endif

#if ARM7I_FUNCTION == 204
u8 ARM7i_TestBit(const u8* p,u32 bit) {return p[bit>>3] & (1u<<(bit&7));}
#endif

#if ARM7I_FUNCTION == 205
void ARM7i_CopyTwoBytesA(u8* dst,const u8* src) {dst[0]=src[0];dst[1]=src[1];}
#endif

#if ARM7I_FUNCTION == 206
void ARM7i_CopyTwoBytesB(u8* dst,const u8* src) {dst[0]=src[0];dst[1]=src[1];}
#endif

#if ARM7I_FUNCTION == 207
s32 ARM7i_AllSpaces(const u8* p,u32 count) {while(count--){if(*p++!=32)return 0;}return 1;}
#endif
