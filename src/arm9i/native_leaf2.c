/* Descriptive semantics; no original SDK identity is asserted. */
#include "leaf2_types.h"

#if FUNCTION == 101
void ARM9i_UnpackSixFields(struct ARM9iSixFields* p,u32 v){p->a=((v>>25)&127)+1980;p->b=(v>>21)&15;p->c=(v>>16)&31;p->d=(v>>11)&31;p->e=(v>>5)&63;p->f=(v&31)<<1;}
#endif

#if FUNCTION == 102
void ARM9i_PackSixFields(u32* p,const struct ARM9iSixFields* v){*p=((v->f>>1)&31)|((v->e&63)<<5)|((v->d&31)<<11)|((v->c&31)<<16)|((v->b&15)<<21)|((v->a-1980)<<25);}
#endif

#if FUNCTION == 103
void ARM9i_WriteRegisterControl(u32 mode,u32 v){if(mode==0x80000000u)*(volatile u32*)0x04004100=v|0x80000000u;else *(volatile u32*)0x04004100=0;}
#endif

#if FUNCTION == 104
u32 ARM9i_ReadRegisterAddress54(void){u32 v=*(volatile u32*)0x04004054;return 0x03000000+(((v&0xff0)>>4)<<16);}
#endif

#if FUNCTION == 105
u32 ARM9i_ReadRegisterAddress58(void){u32 v=*(volatile u32*)0x04004058;return 0x03000000+(((v&0xff8)>>3)<<15);}
#endif

#if FUNCTION == 106
u32 ARM9i_ReadRegisterAddress5c(void){u32 v=*(volatile u32*)0x0400405c;return 0x03000000+(((v&0xff8)>>3)<<15);}
#endif
