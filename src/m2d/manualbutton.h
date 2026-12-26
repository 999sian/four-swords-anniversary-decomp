// ManualButton (: ObjButton) and PageHeaderPanel (: UIStatic).
// Owner: DecompM2d.M2dButtons.  Layouts from ctors/methods 0x020bb9f0..0x020bbfd0.
#pragma once
#include "m2d.h"
#include "uielement.h"
namespace ntmv { namespace m2d {
struct TextEnv;   // full definition lives in itemspanel.h (which includes this header)


// vtable 0x02126f30 (5 slots); only vf01 overridden. RTTI base ObjButton.
// Reused by ItemsPanel; keep this shape stable for DecompM2d.M2dItems.
class ManualButton : public ObjButton {
public:
    ManualButton();                                   // 0x020bba00
    // slot 1 (override): draw the button through the sprite renderer.
    virtual void vf01(ObjContext* ctx, Point org);    // 0x020bba88
    // 0x020bba38: place the button (pos=x/y, size=w/h) and record two cell ids.
    void init(const Point* pos, const Point* size, int id,
              int a32, int b36);
    void setKind(unsigned char kind);                 // 0x020bbb70  strb -> +40
    // ObjButton ends at 0x18 (short at +24 -> aligned 0x1c). Filler to 0x20.
    int  reserved;          // +28 (0x1c) uninitialised gap
    int  f32;               // +32 (0x20)  (= -1 in ctor)
    int  f36;               // +36 (0x24)  (= -1 in ctor)
    unsigned char kind;     // +40 (0x28)
    unsigned char highlighted; // +41 (0x29)
};
// vtable 0x02126f58 (5 slots); no method overrides. RTTI base UIStatic.
class PageHeaderPanel : public UIStatic {
public:
    PageHeaderPanel();                                // 0x020bbb78
    void setPageNumber(int page);                     // 0x020bbbfc
    // UIStatic ends at 0x1c (int id at +20, pad at +24).  PageHeaderPanel is 0x28 bytes.
    const TextEnv* textEnv;  // +28 (0x1c)
    const unsigned short* title; // +32 (0x20)  UTF-16 page title (cleared by ctor, set by setPageNumber)
    int  unused36;        // +36 (0x24)  unused; no ldr/str of +36 in any PageHeaderPanel method
};
// The header's text, which is one row of sprite tiles on the sub screen.
enum PageHeaderText {
    HEADER_TEXT_TILES_X = 32,
    HEADER_TEXT_TILES_Y = 2,
    HEADER_NUMBER_WIDTH = 18,       // pixels
    HEADER_TITLE_X = 22             // pixels, after a page number
};
enum { HEADER_NO_PAGE_NUMBER = 0xffff };
#define gPageNumberFormat data_02126f94     // L"%u"
extern "C" void _ZN4ntmv3m2d15PageHeaderPanel4initEPvS2_(
    PageHeaderPanel* self, ObjManager* manager, const TextEnv* env);

}}
