#include "region.h"
typedef unsigned char u8;

struct Ent5;
extern "C" int func_0207c1fc(void* table, int key);
void Ent5_BehaviourDispatch(int behaviour, int arg, Ent5* ent);
extern "C" u8 data_02117a68[];

// rom: 0x0207bff8 func_0207bff8
extern "C" void func_0207bff8(u8* self, Ent5* ent, int arg)
{
    Ent5_BehaviourDispatch(self[3], arg, ent);
}

// rom: 0x0207c014 func_0207c014
extern "C" void func_0207c014(void* unused, u8* ent, int arg)
{
    Ent5_BehaviourDispatch(func_0207c1fc(data_02117a68, ent[0xa]), arg, (Ent5*)ent);
}
