// UIElement family: UIElement, UIStatic, UIPanel, ObjButton, ScrollButton, ScrollIndicator
// (owner: DecompM2d.M2dUI, ROM 0x020b7c50..0x020b8f0c). Offsets from ctors; siblings derive from these.
#pragma once
#include "m2d.h"
namespace ntmv { namespace m2d {

// ---- OBJ-manager glue (Heap/Allocator come from m2d.h) ----
struct ObjManager;                                  // OAM sprite manager (0x020bc260 indexes 0x58-byte slots)
struct ObjContext { ObjManager* mgr; };             // arg of vf01 (first word = ObjManager*)

void* Heap_alloc(Heap* h, unsigned size);           // 0x020c2c34
void Heap_free(Heap* h, void* p);                   // 0x020c2c48
int ObjManager_AllocId(ObjManager* m, int index);   // 0x020bc200 (index -> obj id)
int ObjManager_SetScale(ObjManager* m, int id, int scale);          // 0x020bc280 (0x1000 = 1.0)
int ObjManager_SetFrame(ObjManager* m, int id, int frame);          // 0x020bc2a8 (0 idle, 1 pressed, 2 disabled)
int ObjManager_SetPos(ObjManager* m, int id, int fx, int fy);       // 0x020bc2d0 (fx12 coordinates)

class UIElement {
public:
    UIElement();                                    // C1 0x020b7c50
    UIElement(Point pos, Point size);   // 0x020b7c80 -- by value; sole caller is m2d_newElement
    virtual void vf00(Allocator* a);                // 0x020b7cd0 destroy (empty)
    virtual void vf01(ObjContext* ctx, Point org);  // 0x020b7cd4 abs = org + pos (unless hidden)
    virtual void setPos(Point p);                   // 0x020b7e48
    virtual void setSize(Point p);                  // 0x020b7e5c
    virtual void setVisible(int visible);           // 0x020b7e70  hidden = (visible == 0)

    // ay is computed first but ax is stored first: that is the order mwcc emits (see getOrigin).
    void applyOrigin(Point org) { short ny = org.y + y, nx = org.x + x; ax = nx; ay = ny; }
    Point getOrigin() const;                        // 0x020b7ef8 (ax - w/2, ay - h/2)
    int isOnScreen();                               // 0x020b7d08
    int updateAbs(Point org);                       // 0x020b7d74 abs = org + pos; returns isOnScreen()
    bool contains(Point p);                         // 0x020b7db4
    void updatePressed(Point p);                    // 0x020b7e94 pressed = contains(p)

    short x, y;      // +4,+6   position relative to parent (centre)
    short w, h;      // +8,+10  size
    short ax, ay;    // +12,+14 absolute centre
    union {
        unsigned char all;
        struct { unsigned char hidden : 1; unsigned char disabled : 1; unsigned char pressed : 1; } b;
    } flags;         // +16
};

// Internal linkage preserves separate copies for the two ROM hit-test bodies.
static int m2d_hitTest(UIElement** elems, int n, Point* p) {
    for (short i = 0; i < n; i++)
        if (elems[i]->contains(*p)) return i;
    return -1;
}

class UIStatic : public UIElement {
public:
    UIStatic();                                     // C1 0x020b7f28, C2 0x020b7f50
    virtual void vf01(ObjContext* ctx, Point org);  // 0x020b7fa0 abs pos, then sprite position
    void init(Point* pos, Point* size, int id);  // 0x020b7f78
    void setFrame(ObjManager* m, int frame);        // 0x020b7fec
    void resetScale(ObjManager* m);                 // 0x020b8004
    int id;          // +20 (=-1) OBJ id
    int pad24;       // +24 (allocated size is 28)
};

class UIPanel : public UIElement {
public:
    UIPanel();                                      // C1 0x020b8020, C2 0x020b804c
    virtual void vf00(Allocator* a);                // 0x020b8138 destroy children + array
    virtual void vf01(ObjContext* ctx, Point org);  // 0x020b81dc
    void init(Allocator* a, UIElement** kids, int n, const Point* pos, const Point* size); // 0x020b8078
    UIElement** children;   // +20
    short count;            // +24
};

class ObjButton : public UIElement {
public:
    ObjButton();                                    // C1 0x020b826c, C2 0x020b829c
    virtual void vf01(ObjContext* ctx, Point org);  // 0x020b82f4
    void init(Point* pos, Point* size, int id);  // 0x020b82cc
    void tick();                                    // 0x020b8384 press timer countdown
    int id;          // +20 (=-1)
    unsigned short pressTimer;// +24 (=0, ticks down)
};

class ScrollButton : public UIPanel {
public:
    ScrollButton();                                 // 0x020b8408
    void init(Allocator* a, ObjManager* m, Point* pos, short visible);          // 0x020b8440 (ROM reads the 5th arg with ldrsh)
    int handleInput(short* result, const struct ScrollInput* in);                     // 0x020b8554
    void setArrowsPressed(bool a, bool b);          // 0x020b86b8
    void setOffset(int offset);                     // 0x020b86f4
    void tickButtons();                             // 0x020b8760
    short focused;   // +26 (-1)
    short total;     // +28
    short visible;   // +30
    short offset;    // +32
};

class ScrollIndicator : public UIPanel {
public:
    ScrollIndicator();                              // 0x020b8784
    void init(Allocator* a, ObjManager* m, Point* pos, short height, short visible, const unsigned short* ids); // 0x020b87b4 (ROM reads the 5th/6th args with ldrsh)
    void layout(int height);                        // 0x020b88dc
    void setOffset(int offset);                     // 0x020b895c
    void refresh(ObjManager* m);                    // 0x020b8964
    short total;     // +26
    short visible;   // +28
    short offset;    // +30
    short pad[2];    // +32,+34 both set to 8 by init
};

}}

// placement allocation from a Heap (global scope required)
inline void* operator new(unsigned long size, ntmv::m2d::Heap* h) { return ntmv::m2d::Heap_alloc(h, size); }
