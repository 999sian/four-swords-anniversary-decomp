#include "leaf_types.h"

#if ARM7I_FUNCTION == 1
u16* ARM7i_CopyThreeHalfwords(u16* dst,const u16* src) { dst[0]=src[0]; dst[1]=src[1]; dst[2]=src[2]; return dst; }
#endif

#if ARM7I_FUNCTION == 2
int ARM7i_EqualThreeHalfwords(const u16* a,const u16* b) { return a[2]==b[2] && a[1]==b[1] && a[0]==b[0]; }
#endif

#if ARM7I_FUNCTION == 3
u8* ARM7i_WriteLittle16(u8* dst,s32 value) { dst[0]=(u8)value; dst[1]=(u8)(value>>8); return dst; }
#endif

#if ARM7I_FUNCTION == 4
u8* ARM7i_WriteLittle32(u8* dst,u32 value) { dst[0]=(u8)value; dst[1]=(u8)(value>>8); dst[2]=(u8)(value>>16); dst[3]=(u8)(value>>24); return dst; }
#endif

#if ARM7I_FUNCTION == 5
int ARM7i_AddWord08(struct ARM7iWords* state,u32 delta) { state->word08+=delta; return 0; }
#endif

#if ARM7I_FUNCTION == 6
int ARM7i_Transfer10To08(struct ARM7iWords* state,u32 delta) { state->word10-=delta; state->word08+=delta; return 0; }
#endif

#if ARM7I_FUNCTION == 7
int ARM7i_Transfer08To10(struct ARM7iWords* state,u32 delta) { state->word08-=delta; state->word10+=delta; return 0; }
#endif

#if ARM7I_FUNCTION == 8
u16* ARM7i_CopyNineHalfwords(u16* dst,const u16* a,const u16* b,const u16* c) { dst[0]=a[0];dst[1]=a[1];dst[2]=a[2];dst[3]=b[0];dst[4]=b[1];dst[5]=b[2];dst[6]=c[0];dst[7]=c[1];dst[8]=c[2];return dst;}
#endif
