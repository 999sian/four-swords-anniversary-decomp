#ifndef G_020AB4C4_INIT_H
#define G_020AB4C4_INIT_H

extern "C" unsigned char _ZTV9LayerNode[];

struct NodeV3;
extern "C" unsigned int g_0217e2d4[];
// Canonical PAL names; the regional linker models supply each address.
extern "C" unsigned char data_02124af8[], _ZTV12Cls_0212640c[];

struct NodeV3SetupBase {
    void* primaryVptr;
    unsigned char nodeFields[0x2c];
    NodeV3SetupBase() : primaryVptr(data_02124af8) {}
};
struct NodeV3SetupChild {
    void* sharedVptr;
    unsigned char nodeFields[0x2c];
};
struct NodeV3Setup : NodeV3SetupBase {
    void* secondaryVptr;             // +0x30: vf07 secondary interface
    unsigned char slotFields[0x9c];  // +0x34: four slots and their live-entry list
    NodeV3SetupChild child;          // +0xd0: embedded base node
    short value;                    // +0x100
    short timer;
    signed char selection;
    unsigned char reserved105;
    unsigned char state;
    unsigned char flag;
    NodeV3Setup()
    {
        primaryVptr = _ZTV12Cls_0212640c + 8;
        secondaryVptr = _ZTV12Cls_0212640c + 48;
        child.sharedVptr = (_ZTV9LayerNode + 8);
    }
};
typedef char NodeV3SetupBaseSize[(sizeof(NodeV3SetupBase) == 0x30) ? 1 : -1];
typedef char NodeV3SetupChildSize[(sizeof(NodeV3SetupChild) == 0x30) ? 1 : -1];
typedef char NodeV3SetupSize[(sizeof(NodeV3Setup) == 0x108) ? 1 : -1];
extern "C" NodeV3Setup data_0217e4fc;

inline void* operator new(unsigned long, void* p) { return p; }
namespace NodeInit {
extern "C" void Cls_02124b14_vf00(NodeV3*);
}
#endif
