#include "../region.h"



// rom: 0x0208ffec _ZN13Utf32Encoding6decodeEPKviPi
extern "C" unsigned int _ZN13Utf32Encoding6decodeEPKviPi(void* self,const void* input,int size,int* consumed)
{

    int discarded;
    if(!consumed)consumed=&discarded;
    *consumed=0;
    if(!input || (unsigned int)size<4)return 0;
    *consumed=4;
    return *(const unsigned int*)input;
}

