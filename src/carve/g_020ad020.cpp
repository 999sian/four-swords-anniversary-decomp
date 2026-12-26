struct LayerRecord { unsigned char payload[0x58]; };
struct SceneLayerOwner {
 unsigned char prefix[0x43c];
 LayerRecord layers[96];
 unsigned char layerCount;
 unsigned char selection;
};
#define EXTERN_C_DECL extern "C"

#include "region.h"
#include "scene_canvas.h"
#include "scene_node.h"


extern "C" void _Z15Main_AllocAlignji(...);

extern "C" void func_020ac428(...);

extern "C" void func_020ac594(...);

extern "C" void func_020ac64c(...);

extern "C" void func_020ac6b0(...);

extern "C" void func_020ac7dc(...);

extern "C" void NNSi_G2dInitPlttRefs(...);

extern "C" void NNSi_G2dInitPlttRefs2(...);

extern "C" void _Z21Subtask_ClearSlotUsedv(...);

extern "C" void _Z17Subtask_AllocSlotPi(...);
extern "C" void func_02012f54(...);

extern "C" void NNSi_G2dGetAnimSequenceByIdx(...);
extern "C" void GX_SetBankForSubBG(...);

extern "C" void NNS_G2dInitCellAnimation(...);
extern "C" void GX_SetBankForSubBGExtPltt(...);

extern "C" void func_020a3778(...);
extern "C" void* func_02013198(void);

extern "C" void MI_CpuFill8(void*, int, unsigned int);
extern "C" void GetGlobalContext(...);
extern "C" void func_02015b10(...);

extern "C" void func_020acbf4(void*, unsigned char);
extern "C" void Node_ClearChild(...);
extern "C" void* func_0201323c(void);
extern "C" void Mem_Copy1(const void*, void*, unsigned int);

extern "C" void func_020ad020(SceneLayerOwner* self);
extern "C" void Cls_02124b38__vptr_user4(unsigned char* receiver);
extern "C" void func_020ad528(void* self);
extern "C" void func_020ad668(SceneLayerOwner* self, unsigned char** cursor);
extern "C" void func_020ad6bc(SceneLayerOwner* self, unsigned char** cursor);
// rom: 0x020ad020 func_020ad020
extern "C" void func_020ad020(SceneLayerOwner* self)
{
    self->layerCount = 0;
    MI_CpuFill8(self->layers, 0, sizeof(self->layers));
    for (unsigned int i = 0; i < 96; ++i) func_020acbf4(&self->layers[i], (unsigned char)i);
}

inline void* operator new(unsigned long, void* p) { return p; }

// rom: 0x020ad070 Cls_02124b38__vptr_user4
extern "C" unsigned char data_020de964[];
extern "C" unsigned char g_0217e684[], data_0217e604[], g_sub[], g_0217a2b8[], g_0217a258[], g_objB[], g_claim[], g_subTail[];
// Scene 7's enter (slot 0 of its vtable, data_021250ac): builds the two page singletons on first use,
// loads the sub screen's backgrounds and sprites, fills the sprite entries and opens the first page.
extern "C" void Cls_02124b38__vptr_user4(unsigned char* receiver)
{
    // Asset ids for the loaders. ASSET_VARIANT is bit 31, which they split off; NO_ASSET skips a part.
    enum { NO_ASSET = -1, ASSET_VARIANT = 0x80000000 };
    enum { POINTER_ENTRIES = 3, SPRITE_ENTRIES = 51, CURSOR_ENTRIES = 4, FIRST_CURSOR_ENTRY = POINTER_ENTRIES + SPRITE_ENTRIES };
    struct ScreenData { unsigned int pad00[2]; unsigned int size; };
    // One background's files, each followed by the data unpacked from it.
    struct BgAssets {
        void* paletteFile;
        void* palette;
        void* characterFile;
        void* character;
        void* screenFile;
        ScreenData* screen;
        unsigned int pad18[2];
    };
    struct SubScreen {                  // g_sub
        unsigned char pad00[0x7c];
        BgAssets bg[4];
    };
    struct SpriteAssets {               // starts like SceneCanvasRef
        unsigned char pad00[0x1c];
        void* cellData;
        unsigned char pad20[4];
        void* animBank;
    };
    struct Entry {
        unsigned char pad00[2];
        unsigned char cursor;           // 1-4 on the cursor entries
        unsigned char pad03[0x45];
        unsigned short sequence;
        unsigned short pad4A;
        int slot;
        unsigned int unk50;
        void* animation;
    };
    struct Scene {
        unsigned char node[0x430];      // starts with a LayerNode
        void* unk430;
        void* pageA;                    // LayerNode
        void* pageB;                    // Cls_02124b80
        Entry entries[96];
        unsigned char entryCount;
        unsigned char selection;
        unsigned char pendingScreen;
        unsigned char pad253F;
        SubScreen* sub;
        void* buffer200;
        SpriteAssets sprites;
        unsigned char pad2570[0x3c];
        BgAssets bgA[4];
        BgAssets bgB[4];
        void* bg1ScreenCopy;
        void* bg2ScreenCopy;
        void* buffer8000;
    };

    Scene* scene;
    unsigned char sequences[SPRITE_ENTRIES + 1];
    unsigned int pairs;
    unsigned char* dst;
    unsigned char* src;
    SubScreen* sub;
    unsigned int flags;
    int entryIndex;
    int pointer;
    int sprite;
    unsigned int cursor;
    SceneCanvasRef* canvas;

    scene = (Scene*)receiver;
    // Copy the 51 sequence numbers.
    src = data_020de964;
    dst = sequences;
    for (pairs = 25; pairs != 0; pairs--) {
        unsigned char second = src[1];
        unsigned char first = src[0];
        dst[1] = second;
        dst[0] = first;
        dst += 2;
        src += 2;
    }
    *dst = *src;

    // Both singleton slots are fixed, word-aligned, non-null BSS in every region.
    // Limit MWCC's placement-new null-check suppression to those two slots.
    flags = *(unsigned int*)(data_0217e604 + 0x14);
    if (!(flags & 1)) {
#pragma push
#pragma use_simple_stdpnew on
        new ((void*)(data_0217e604 + 0x18)) LayerNode;
#pragma pop
        *(unsigned int*)(data_0217e604 + 0x14) = flags | 1;
    }
    flags = *(unsigned int*)data_0217e604;
    if (!(flags & 1)) {
#pragma push
#pragma use_simple_stdpnew on
        new ((void*)g_0217e684) Cls_02124b80;
#pragma pop
        *(unsigned int*)data_0217e604 = flags | 1;
    }

    ((LayerNode*)scene)->LayerNode::vf00();
    scene->pendingScreen = 0;
    scene->buffer200 = ((void* (*)(unsigned int, int))_Z15Main_AllocAlignji)(0x200, 4);
    scene->buffer8000 = ((void* (*)(unsigned int, int))_Z15Main_AllocAlignji)(0x8000, 0x20);
    func_020ad020((SceneLayerOwner*)scene);
    MI_CpuFill8(g_0217a2b8, 0, 0x80);   // g_sub's bg[4]
    MI_CpuFill8(scene->bgA, 0, 0x80);
    MI_CpuFill8(scene->bgB, 0, 0x80);
    func_020ad528(scene);

    // Backgrounds: (assets, layer, characters, palette, screen, flags) and (assets, layer, screen).
    sub = (SubScreen*)g_sub;
    scene->sub = sub;
    func_020ac428(&scene->sub->bg[1], 1, 0x12, 0x13, NO_ASSET, 0);
    func_020ac594(&scene->bgB[1], 1, ASSET_VARIANT | 0, 0x2000, 0);
    func_020ac428(&scene->sub->bg[2], 2, NO_ASSET, NO_ASSET, NO_ASSET, 0);
    func_020ac64c(&scene->sub->bg[1], 1, 0x21);
    func_020ac64c(&scene->sub->bg[2], 2, 0x22);
    scene->bg1ScreenCopy = ((void* (*)(unsigned int, int))_Z15Main_AllocAlignji)(sub->bg[1].screen->size, 4);
    scene->bg2ScreenCopy = ((void* (*)(unsigned int, int))_Z15Main_AllocAlignji)(sub->bg[2].screen->size, 4);
    func_020ac64c(&scene->bgA[1], 1, ASSET_VARIANT | 5);
    func_020ac64c(&scene->bgA[2], 2, 0x29);

    // Sprites. 0x4001000 is the sub screen's DISPCNT: 2D character mapping, then only BG0, BG3 and OBJ on.
    *(unsigned int*)0x4001000 = *(unsigned int*)0x4001000 & 0xffcfffef;
    func_020ac6b0((void*)SceneCanvas(), ASSET_VARIANT | 2, NO_ASSET, 0x1f, 0x1f4);
    func_020ac7dc((void*)SceneCanvas(), 0x1d, 0x1e);
    func_020ac6b0(&scene->sprites, 0x17, 0x2000, NO_ASSET, 0);
    func_020ac7dc(&scene->sprites, 0x1b, 0x1c);
    *(unsigned int*)0x4001000 = (*(unsigned int*)0x4001000 & ~0x1f00) | 0x1900;
    NNSi_G2dInitPlttRefs((void*)(0x28 + (unsigned int)SceneCanvas()));
    NNSi_G2dInitPlttRefs2((void*)(0x4c + (unsigned int)SceneCanvas()));
    canvas = SceneCanvas();
    _Z21Subtask_ClearSlotUsedv();

    entryIndex = 0;
    for (pointer = 0; pointer < POINTER_ENTRIES; pointer++) {
        Entry* entry = &scene->entries[(unsigned char)entryIndex];
        entry->sequence = 0;
        entry->unk50 = 0x1000;
        entry->animation = ((void* (*)(int*))_Z17Subtask_AllocSlotPi)(&entry->slot);
        NNS_G2dInitCellAnimation(entry->animation,
            ((void* (*)(void*, unsigned int))NNSi_G2dGetAnimSequenceByIdx)(scene->sprites.animBank, entry->sequence),
            scene->sprites.cellData);
        entryIndex++;
        (*(volatile unsigned char*)&scene->entryCount)++;
    }

    for (sprite = 0; sprite < SPRITE_ENTRIES; sprite++) {
        Entry* entry = &scene->entries[(unsigned char)entryIndex];
        entry->sequence = sequences[sprite];
        entry->unk50 = 0x1000;
        entry->animation = ((void* (*)(int*))_Z17Subtask_AllocSlotPi)(&entry->slot);
        NNS_G2dInitCellAnimation(entry->animation,
            ((void* (*)(void*, unsigned int))NNSi_G2dGetAnimSequenceByIdx)(canvas->animBank, entry->sequence),
            canvas->cellData);
        entryIndex++;
        (*(volatile unsigned char*)&scene->entryCount)++;
    }

    for (cursor = 0; cursor < CURSOR_ENTRIES; cursor++) {
        // scene->entries[cursor + FIRST_CURSOR_ENTRY].cursor
        *(unsigned char*)((unsigned char)(cursor + FIRST_CURSOR_ENTRY) * 0x58 + (unsigned int)scene + 0x43e) = (unsigned char)cursor + 1;
        scene->entryCount++;
    }

    *(unsigned int*)(g_objB + 0x808) = 0x40000;
    func_020a3778(0xde);
    {
        unsigned char* ctx = (unsigned char*)((void* (*)(void))GetGlobalContext)();
        *(unsigned int*)(ctx + 0x10) = 0;
        *(unsigned int*)(ctx + 0x14) = 0;
    }
    // Reset both pages (their vtable's slot 0), unless g_subTail+0xd0 is set and +0xd1 is 2, 3 or 4.
    scene->pageA = (void*)REGW(0x217e61c, 0x217e5fc, 0x217e6dc);
    scene->pageB = (void*)g_0217e684;
    if (g_subTail[0xd0] == 0 ||
        ((signed char)g_subTail[0xd1] != 3 && (signed char)g_subTail[0xd1] != 2 && (signed char)g_subTail[0xd1] != 4)) {
        void* page = scene->pageA;
        ((void (*)(void*))**(void***)page)(page);
        page = scene->pageB;
        ((void (*)(void*))**(void***)page)(page);
    }
    ((void (*)(void*, void*))Node_ClearChild)((void*)scene, scene->pageB);
    scene->unk430 = (void*)(scene->node + 0x2d);
    *(unsigned int*)g_claim = 0;
}
static inline void SetBgPriority(unsigned int addr, int priority)
{
    *(volatile unsigned short*)addr = (*(volatile unsigned short*)addr & ~3) | priority;
}
extern "C" unsigned int g_0217d23c[];
#pragma opt_propagation off
// rom: 0x020ad528 func_020ad528
extern "C" void func_020ad528(void* self)
{
    int bg0Base;
    func_02012f54(0);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubBGExtPltt(0x80);
    volatile unsigned short* bg0 = (volatile unsigned short*)0x0400100e;
    bg0Base = 0x90;
    volatile unsigned short* bg1 = (volatile unsigned short*)0x0400100c;
    volatile unsigned short* bg2 = (volatile unsigned short*)0x0400100a;
    volatile unsigned short* bg3 = (volatile unsigned short*)0x04001008;
    *bg0 = (*bg0 & 0x43) | bg0Base | 0x1000;
    *bg1 = (*bg1 & 0x43) | 0x5100;
    *bg2 = (*bg2 & 0x43) | 0x5300;
    *bg3 = (*bg3 & 0x43) | 0x10c | 0x1400;

    func_02015b10(0, (unsigned char*)func_02013198() + 0x600, 0x200);
    func_02015b10(0, (unsigned char*)func_02013198() + 0x800, 0x800);
    func_02015b10(0, (unsigned char*)func_0201323c() + 0x600, 0x200);
    func_02015b10(0, (unsigned char*)func_0201323c() + 0x800, 0x800);

    SetBgPriority(0x04001008, 0);
    SetBgPriority(0x0400100a, 1);
    SetBgPriority(0x0400100c, 2);
    *bg0 = (*bg0 & ~3) | 3;
    g_0217d23c[0x3f] = 4;
    g_0217d23c[0x40] = 8;
    g_0217d23c[0x41] = 10;
    g_0217d23c[0x42] = 6;
}

// rom: 0x020ad668 func_020ad668
extern "C" void func_020ad668(SceneLayerOwner* self, unsigned char** cursor)
{
    ((LayerNode*)self)->LayerNode::vf05((unsigned int*)cursor);
    Mem_Copy1(&self->layerCount, *cursor, 1);
    ++*cursor;
    Mem_Copy1(&self->selection, *cursor, 1);
    ++*cursor;
}

// rom: 0x020ad6bc func_020ad6bc
extern "C" void func_020ad6bc(SceneLayerOwner* self, unsigned char** cursor)
{
    ((LayerNode*)self)->LayerNode::vf06((unsigned int*)cursor);
    Mem_Copy1(*cursor, &self->layerCount, 1);
    ++*cursor;
    Mem_Copy1(*cursor, &self->selection, 1);
    ++*cursor;
}

