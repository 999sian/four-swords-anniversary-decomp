#pragma once

struct Vf07Out { void* a; void* b; int c; };

class NodeOutputProvider {
public:
    virtual int vf07(Vf07Out* out, int index);
};

class LayerNode {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05(unsigned int* cur);
    virtual void vf06(unsigned int* cur);

    int kind;
    void* lay;
    void* child[7];
    int vramSize;
    signed char childCount;
};

struct PageHistory {
    int count;
    int values[8];
};

// Class and member names are provisional decompilation names.
// The provider subobject begins at +0x30; the complete page node is 0x6c bytes.
class Cls_02124b80 : public LayerNode, public NodeOutputProvider {
public:
    void vf00();
    void vf01();
    void vf02();
    void vf03();
    void vf04();
    void vf05(unsigned int* cur);
    void vf06(unsigned int* cur);
    int vf07(Vf07Out* out, int index);

    LayerNode* f34;
    LayerNode* f38;
    LayerNode* f3c;
    signed char f40;
    unsigned char f41, f42, f43;
    signed char f44;
    unsigned char f45;
    PageHistory history;
};

typedef char SceneLayerNodeSizeCheck[(sizeof(LayerNode) == 0x30) ? 1 : -1];
typedef char ScenePageNodeSizeCheck[(sizeof(Cls_02124b80) == 0x6c) ? 1 : -1];
typedef char ScenePageHistoryOffsetCheck[((unsigned int)&(((Cls_02124b80*)0)->history) == 0x48) ? 1 : -1];
typedef char ScenePageChildrenOffsetCheck[((unsigned int)&(((Cls_02124b80*)0)->f34) == 0x34) ? 1 : -1];
