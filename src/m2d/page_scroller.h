#pragma once
struct NNSG2dFont;
namespace ntmv { namespace m2d {
struct Page;

// Vertical window over the page bitmap (ROM 0x020be434..0x020be9e4).
struct PageScroller {
    PageScroller();
    void setOwner(void* owner);
    void setPage(Page* page);
    void resetPosition();
    int scrollByKey(int up, int down);
    int scrollBy(int dy);
    int update(unsigned char* moved);
    void render();
    int contentHeight();
    int canScroll();
    void setWallpaper(const void* w);
    const unsigned short* pageTitle();

    void* owner;                    // +0x00
    Page* page;                     // +0x04
    NNSG2dFont* const* fonts;       // +0x08
    short viewW, viewH;             // +0x0c
    unsigned short* bitmap;         // +0x10
    short bitmapW, bitmapH;         // +0x14
    const void* wallpaper;          // +0x18
    short top, bottom;              // +0x1c
    short blitTop, blitBottom;      // +0x20
    short target, anchor;           // +0x24
    unsigned char dirty;            // +0x28
};

#pragma define_section manual_scroller_ctor ".manual_scroller_ctor" pcrel32 RX
#pragma section manual_scroller_ctor begin
inline __declspec(noinline) PageScroller::PageScroller()
    : owner(0), page(0), fonts(0), viewW(0), viewH(0), bitmap(0), bitmapW(0), bitmapH(0),
      wallpaper(0), top(0), bottom(0), blitTop(0), blitBottom(0), target(0), anchor(0), dirty(0)
{
}
#pragma section manual_scroller_ctor end
} }
