#include "leaf4_types.h"

#if ARM7I_FUNCTION == 301
s32 ARM7i_ContainsMask(u32 bits,u32 mask){return (bits&mask)!=0;}
#endif

#if ARM7I_FUNCTION == 302
void ARM7i_ExpandByteString(u8* dst,const u8* src){while(*src){dst[1]=0;dst[0]=*src++;dst+=2;}dst[0]=0;dst[1]=0;}
#endif
