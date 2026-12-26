#pragma RTTI off
#include "s15_list.h"
struct Font { unsigned int pad00, pad04; unsigned char* row; };
extern "C" void* GetGlobalContext();
extern "C" void* _ZN11GameContext7getFontEv(void*);
extern "C" int func_020a5570(ListWidget*, int);

// rom: 0x020a5f14 Cls_021249a4_vf05
void ListWidget::v1()
{
    if (suppressed) {
        passes++;
        return;
    }
    if (measureOnly) {
        measureOnly = 0;
        return;
    }
    Font** fonts = (Font**)_ZN11GameContext7getFontEv(GetGlobalContext());
    originX = *(const short*)((const unsigned char*)row + 0x5c);
    Font* font = fonts[0];
    originY = originY + (lineSpacing + font->row[1]);
    lineBreak++;
}

// rom: 0x020a5f8c Cls_021249a4_vf06
void ListWidget::v2(int)
{
    if (suppressed || measureOnly) {
        return;
    }
}
// rom: 0x020a5f98 Cls_021249a4_vf07
void ListWidget::v3(int)
{
    if (suppressed || measureOnly) {
        return;
    }
}
// rom: 0x020a5fa4 Cls_021249a4_vf08
void ListWidget::v4()
{
    if (suppressed || measureOnly) {
        return;
    }
}
// rom: 0x020a5fb0 Cls_021249a4_vf09
void ListWidget::v5(int)
{
    if (suppressed || measureOnly) {
        return;
    }
}
// rom: 0x020a5fbc Cls_021249a4_vf10
void ListWidget::v6()
{
    if (suppressed || measureOnly) {
        return;
    }
}
// rom: 0x020a5fc8 Cls_021249a4_vf11
void ListWidget::v7(int)
{
    if (suppressed || measureOnly) {
        return;
    }
}

// rom: 0x020a5fd4 Cls_021249a4_vf12
void ListWidget::v8(int n)
{
    if (!suppressed) {
        if (measureOnly) {
            advance += spacing + 16;
        } else {
            func_020a5570(this, n - 1);
            originX += spacing + 16;
        }
    }
}

// rom: 0x020a602c Cls_021249a4_vf13
void ListWidget::v9(int n)
{
    if (!suppressed) {
        if (measureOnly) {
            advance += spacing + 16;
        } else {
            func_020a5570(this, n + 27);
            originX += spacing + 16;
        }
    }
}

// rom: 0x020a6084 Cls_021249a4_vf14
void ListWidget::v10(int n)
{
    if (suppressed) {
        return;
    }
    if (measureOnly) {
        advance += n;
    } else {
        originX += n;
    }
}

// rom: 0x020a60b4 Cls_021249a4_vf15
void ListWidget::v11()
{
    if (suppressed || measureOnly) {
        return;
    }
    originX = ((((const int*)row)[14] << 3) - advance) / 2;
}

// rom: 0x020a60e8 Cls_021249a4_vf16
void ListWidget::v12()
{
    if (suppressed || measureOnly) {
        return;
    }
    originX = (((const int*)row)[14] << 3) - advance;
}

// rom: 0x020a6110 Cls_021249a4_vf17
void ListWidget::v13(int)
{
    if (suppressed || measureOnly) {
        return;
    }
}

// rom: 0x020a611c Cls_021249a4_vf18
void ListWidget::v14(int v)
{
    if (!suppressed && !measureOnly) {
        style = v;
    }
}

// rom: 0x020a6134 Cls_021249a4_vf19
void ListWidget::v15(Cursor*)
{
    if (suppressed || measureOnly) {
        return;
    }
}
// rom: 0x020a6140 Cls_021249a4_vf20
void ListWidget::v16()
{
    if (suppressed || measureOnly) {
        return;
    }
}
// rom: 0x020a614c Cls_021249a4_vf21
void ListWidget::v17()
{
    if (suppressed || measureOnly) {
        return;
    }
}
