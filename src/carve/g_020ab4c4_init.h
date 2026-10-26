#ifndef G_020AB4C4_INIT_H
#define G_020AB4C4_INIT_H
struct NodeV3;
struct NodeV3Setup {
    void* primaryVptr;
    unsigned char pad04[0x2c];
    void* secondaryVptr;
    unsigned char pad34[0x9c];
    void* sharedVptr;
};
extern "C" unsigned int g_0217e2d4[];
extern "C" unsigned char data_02126414[], data_021263f4[], data_021264d4[];
extern "C" unsigned char data_0212643c[], data_0212641c[], data_021264fc[];
extern "C" unsigned char data_02124b40[], data_02124b20[], data_02124c00[];
namespace NodeInit {
extern "C" void Cls_02124b14_vf00(NodeV3*);
static inline void InitSingleton(NodeV3Setup* setup)
{
    setup->primaryVptr = REGW(data_02126414, data_021263f4, data_021264d4);
    setup->secondaryVptr = REGW(data_0212643c, data_0212641c, data_021264fc);
    setup->sharedVptr = REGW(data_02124b40, data_02124b20, data_02124c00);
}
}
#endif
