// ntmv::m2d Page / Pane / Picture. Owner: DecompM2d.M2dPane (0x020b4e60..0x020b5ba4).
// Layout recovered from ctors/child-mgmt; keep member offsets stable for Window/TextBox subclasses.
#pragma once
#include "m2d.h"
namespace ntmv { namespace m2d {

// Layout-file section header carrying pane geometry: x@+8, y@+10, w@+12, h@+14 (s16).
// Opaque to callers; subclasses/factories reinterpret the section bytes.
struct PaneDesc;
namespace detail { struct Texture; }

// Allocator + Heap + m2d_heapAlloc/m2d_heapFree come from m2d.h.

struct Pane {
    Pane(const PaneDesc* d);
    virtual const char* getTypeName();                       // vf00 0x020b5844
    virtual void destroy(Allocator* a);                      // vf01 0x020b5654
    virtual void calcAbsPos(void* ctx, const Point* origin); // vf02 0x020b57c8
    virtual void draw(void* ctx);                            // vf03 0x020b5840

    void allocKids(Allocator* a, unsigned short n);          // 0x020b56b8
    void addChild(Pane* c);                                  // 0x020b5728
    void updatePositions(void* ctx, const Point* origin);    // 0x020b5744
    void drawTree(void* ctx);                                // 0x020b57f4
    void resetChildren();                                    // 0x020b5638

    Pane* parent;          // +4
    Pane** kids;           // +8
    short x, y;            // +12,+14  local position
    Point absPosition;     // +16,+18  absolute position
    short w, h;            // +20,+22  size
    unsigned short nkids;  // +24
    unsigned short cap;    // +26
    unsigned char flag;    // +28
};

struct Picture : Pane {
    Picture(const PaneDesc* d, const void* ctx);             // 0x020b5850
    virtual const char* getTypeName();                       // vf00 0x020b5944
    virtual void draw(void* ctx);                            // vf03 0x020b589c

    void* tex;             // +32  texel source (resource table entry)
    unsigned char pal;     // +36  palette / format index
};

struct Page {
    Page();                                                  // 0x020b4e60
    virtual void destroy(Allocator* a);                      // vf00 0x020b4e8c

    Pane* root;              // +4   root pane
    short x;                 // +8
    short height;            // +10  content height ('1nap')
    unsigned short bgColor;  // +12
    const unsigned short* title; // +16  title string
    unsigned short texCount; // +20  '1pxt' entry count
    detail::Texture** texTable;          // +24  '1pxt' texture table
    short y;                 // +28
};

}}
