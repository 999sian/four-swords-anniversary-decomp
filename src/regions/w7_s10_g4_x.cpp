#include "s10.h"

extern "C" {
extern u8 s10g4_02115d38[];
extern u8 s10g4_0212c4f4[];
extern u8 s10g4_0212c584[];
extern u8 s10g4_0212c5bc[];
extern u8 s10g4_0212cebf[];
void func_0205031c(void* a, void* b);
void func_0206b768(void* p);
void func_02025d9c(void* p, int b);
void Ent_PlaySfx(int a);
}
// rom: 0x0206b730 func_0206b730
extern "C" void func_0206b730(void* p)
{
    func_0206b768(p);
    F(u8, p, 0x17) = F(u8, p, 0x17) - 1;
    if (F(u8, p, 0x17) != 0)
        return;
    func_02025d9c((void *)F(u32, p, 0x4c), 0xa0);
    func_0204be88(p);
}
