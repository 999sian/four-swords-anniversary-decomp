// ntmv::m2d application loader TU: the NSCR file wrapper, the OBJ-manager (sprite) helpers, the
// BG/skin setup, the ManualViewer wiring and the allocation/release helpers.
// Carved unit 0x020bbf20..0x020bce14 (dsd/arm9/delinks.txt), in ROM order.  The path strings live in
// ROM data outside this unit, so they are named by their dsd symbols; constructors reached by
// placement new resolve through their single ROM copy (C1 aliases in dsd/arm9/lcf_aliases.txt).
// See docs/STRING_XREFS.md ("Resource/UI loader").
// rom: 0x020bbf20 m2d_LoadNSCR
// rom: 0x020bbf54 _ZN4ntmv3m2d10ObjManagerC1Ev
// rom: 0x020bbfd0 m2d_LoadSkinBg
// rom: 0x020bc0e4 m2d_LoadSkinObj
// rom: 0x020bc170 m2d_LoadSkinUpperObj
// rom: 0x020bc1fc m2d_DeleteHook
// rom: 0x020bc200 ObjManager_AllocId
// rom: 0x020bc260 ObjManager_Get
// rom: 0x020bc280 ObjManager_SetScale
// rom: 0x020bc2a8 ObjManager_SetFrame
// rom: 0x020bc2d0 ObjManager_SetPos
// rom: 0x020bc36c m2d_SkinUpdate
// rom: 0x020bc390 m2d_GetBlendSize
// rom: 0x020bc39c m2d_WaitVBlank
// rom: 0x020bc3a8 m2d_SetMasterBrightness
// rom: 0x020bc3d4 m2d_SetBlendWindow
// rom: 0x020bc3fc m2d_SetBackdrop
// rom: 0x020bc43c func_020bc43c
// rom: 0x020bc51c m2d_ImageFromPath
// rom: 0x020bc528 func_020bc528
// rom: 0x020bc574 m2d_TocBgOffset
// rom: 0x020bc588 func_020bc588
// rom: 0x020bc6c4 func_020bc6c4
// rom: 0x020bc78c m2d_DeleteHookObj
// rom: 0x020bc7b8 m2d_DeletePage
// rom: 0x020bc7ec m2d_DeleteTocData
// rom: 0x020bc818 m2d_DeleteTocPanel
// rom: 0x020bc84c m2d_AppStart
// rom: 0x020bc8bc m2d_InitContext
// rom: 0x020bc99c m2d_AppInit
// rom: 0x020bcd34 m2d_NewTocPanel
// rom: 0x020bcd60 m2d_NewPage
// rom: 0x020bcd8c m2d_NewScrollIndicator
// rom: 0x020bcdb8 m2d_NewPageHeader
// rom: 0x020bcde4 m2d_NewObjManager
#define EXTERN_C_DECL extern "C"

#include "manual.h"
#include "surface.h"   // placement operator new (mwcc null-checks the placement form)

extern "C" void initVideo(void);

extern "C" const char data_02127110[];

extern "C" int parse_NARC_FNT_FAT_FIMG(void* narc, const char* name, void* data);

extern "C" const char data_02127114[];

extern "C" void _ZN4ntmv3m2d19ArcResourceAccessor15registerArchiveEPKc(void* acc, const char* name);

extern "C" const char data_02127120[];

extern "C" const char data_0212712c[];

extern "C" void _ZN4ntmv3m2d12ManualViewer11setPalettesEPKPKv(void* v, int palettes);

extern "C" const char s_path_sound_data_sdat[];

extern "C" const void* _ZN4ntmv3m2d17m2d_ImageFromPathEPKc(const char* path);

extern "C" void m2d_SoundInit(void* s, const void* sdat);

extern "C" void setOwner(void* w, void* owner);

extern "C" const char data_02127150[];

extern "C" void setWallpaper(void* w, const void* img);

extern "C" void func_020c34d0(void);

extern "C" void* _ZN4ntmv3m2d17m2d_NewObjManagerEPNS0_9AllocatorE(ntmv::m2d::Allocator* a);

extern "C" void _ZN4ntmv3m2d15m2d_LoadSkinObjEPNS0_10ObjManagerEPv(void* m, void* owner);

extern "C" void _ZN4ntmv3m2d20m2d_LoadSkinUpperObjEPNS0_10ObjManagerEPv(void* m, void* owner);

extern "C" void _ZN4ntmv3m2d14m2d_LoadSkinBgEv(void);

extern "C" void* _ZN4ntmv3m2d17m2d_NewPageHeaderEPNS0_9AllocatorE(ntmv::m2d::Allocator* a);

extern "C" void _ZN4ntmv3m2d15PageHeaderPanel4initEPvS2_(void* h, void* m, void* p);

extern "C" void* _ZN4ntmv3m2d22m2d_NewScrollIndicatorEPNS0_9AllocatorE(ntmv::m2d::Allocator* a);

extern "C" const unsigned short data_020deff8[];

extern "C" void _ZN4ntmv3m2d15ScrollIndicator4initEPNS0_9AllocatorEPNS0_10ObjManagerEPNS0_5PointEssPKt(void* s, ntmv::m2d::Allocator* a, void* m, const short* pt, int x, int y, const unsigned short* t);

extern "C" void* _ZN4ntmv3m2d12m2d_newPanelEPNS0_9AllocatorE(ntmv::m2d::Allocator* a);

extern "C" void OS_Init_veneer(void);
extern "C" void _ZN4ntmv3m2d7UIPanel4initEPNS0_9AllocatorEPPNS0_9UIElementEiPKNS0_5PointES9_(void* p, ntmv::m2d::Allocator* a, void** elems, int n, const short* pos, const short* size);

extern "C" void func_02012c3c(void);
extern "C" void loadManualForLanguage(void* v, int lang);

extern "C" int func_0218a870(void);
extern "C" const char data_0212716c[];

extern "C" void unloadPage(void* v);
extern "C" void func_0218a860(int a);
extern "C" void* _ZN4ntmv3m2d11m2d_NewPageEPNS0_9AllocatorE(ntmv::m2d::Allocator* a);

extern "C" void _ZN4ntmv3m2d18m2d_DeleteTocPanelEPNS0_9AllocatorEPNS0_14ManualTocPanelE(...);
extern "C" int func_02012e20(int a);
extern "C" void Page_load(void* page, ntmv::m2d::Allocator* a, void* data, void* acc);

extern "C" void _ZN4ntmv3m2d17m2d_DeleteTocDataEPNS0_9AllocatorEPNS0_7TocDataE(...);
extern "C" void func_02012c40(void);
extern "C" void* _ZN4ntmv3m2d15m2d_NewTocPanelEPNS0_9AllocatorE(ntmv::m2d::Allocator* a);

extern "C" void _ZN4ntmv3m2d14m2d_DeletePageEPNS0_9AllocatorEPNS0_4PageE(...);
extern "C" void func_02012fd8(int a);
extern "C" void func_020ba0d0(void* toc, ntmv::m2d::Allocator* a, void* m, void* p, int s, void** arr, void* snd);

extern "C" void func_020bec6c(void* p);
extern "C" void _ZN4ntmv3m2d17m2d_DeleteHookObjEPNS0_9AllocatorEPv(...);
extern "C" void func_02012e68(void);
extern "C" const unsigned short data_020deffc[];

extern "C" void func_020be470(void* p);
extern "C" void _ZN4ntmv3m2d16ResourceAccessorD2Ev(void* r);
extern "C" void func_020be9f0(void* p);
extern "C" void _ZN4ntmv3m2d15m2d_SetBackdropEt(unsigned short c);

extern "C" void func_020bea60(void* p);
extern "C" void func_020be4b8(void* p);
extern "C" void func_020beaa4(void* p);
extern "C" void loadManual(void* v);

extern "C" unsigned int data_020dfb80;
extern "C" void _ZN4ntmv3m2d19ArcResourceAccessorC2Ev(void* p);
extern "C" void func_020bec7c(void* p);
extern "C" void clearVideoMemory(void* p);
extern "C" void _ZN4ntmv3m2d14m2d_WaitVBlankEv(void);

using namespace ntmv::m2d;

// ---- ROM symbols outside this unit, under the names the image defines them by ----
extern "C" {
void* memset(void* dst, int val, unsigned int size);                         // 0x02005de0
int   STD_TSNPrintf(char* dst, unsigned int size, const char* fmt, ...);     // 0x0201dc94
const void* FS_ImageFromPath(const char* path);                              // 0x020c2b38
int   NNS_G2dGetUnpackedScreenData(const void* p, void** out);               // 0x020c3028
unsigned char m2d_GetFavoriteColor();                                        // 0x020b7b00
void* m2d_LoadBLZFile(const char* path, Heap* heap, unsigned int align, unsigned int* outSize);  // 0x020b7b1c
void* NNS_FndAllocFromAllocator(Heap* h, unsigned size);                     // 0x020c2c34
void  NNS_FndFreeToAllocator(Heap* h, void* p);                              // 0x020c2c48
// NNS_G2D object/cell plumbing
void  NNSi_G2dOamManagerReserveRanges(void* mgr, int first, int count, int upper);   // 0x020c35a4
void  NNS_G2d_unknown_020c4c18(int index, const void* scr, const void* chr, const void* pal, int a, int b);
void  NNSi_G2dInitPlttRefs(void* bank);                                      // 0x020c3b44
void  NNSi_G2dInitPlttRefs2(void* anim);                                     // 0x020c3b68
void  NNS_G2dLoadImageCore(const void* data, int a, int index, void* bank);  // 0x020c3b94
void  NNS_G2dLoadPaletteCore(const void* data, int a, int index, void* anim);  // 0x020c3dac
const void* NNSi_G2dGetAnimSequenceByIdx(const void* anr, int index);        // 0x020c2e00
void  NNS_G2dInitCellAnimation(void* obj, const void* cell, const void* cellBank);  // 0x020c4010
void  NNS_G2dTickCellAnimation(void* obj, int scale);                        // 0x020c4064
void  NNS_G2dSetCellAnimationCurrentFrame(void* obj, int frame);             // 0x020c4084
void  NNS_G2dApplyOamManagerToHW(void* oam);                                 // 0x020c37c8
void  NNS_G2dResetOamManagerBuffer(void* oam);                               // 0x020c39c4
unsigned NNSi_G2dMakeCellToOams(void* oams, int max, const void* cell, const void* mtx, const void* pos, int a, int b);  // 0x020c40a4
unsigned NNS_G2dGetOamManagerOamCapacity(void* oam);                         // 0x020c3b04
void  NNS_G2dEntryOamManagerOam(void* oam, void* oams, unsigned n);          // 0x020c36fc
// GX / OS
void  OS_WaitVBlankIntr();                                                   // 0x020197b8
void  GXx_SetMasterBrightness_(int addr, int value);                         // 0x02012f70
void  G2x_SetBlendAlpha_(volatile unsigned int* reg, int a, int b, int c, int d);  // 0x020130d0
void  GX_LoadBGPltt(const void* src, unsigned int offset, unsigned int size);   // 0x02013580
void  GXS_LoadBGPltt(const void* src, unsigned int offset, unsigned int size);  // 0x02013618
// this unit's C-linkage entry points
void  m2d_InitContext(void* ctx, const char* name);                          // 0x020bc8bc
void  m2d_AppInit(ManualViewer* v, void* a1, int a2, int palettes, unsigned short lang);  // 0x020bc99c
// path strings
extern const char s_path_M2U_change_color_NCLR[];   // "M2U:/data/obj/change_color_%02u.NCLR"
extern const char data_02126fc4[];                  // "M2U:/data/obj/nlv_skin_bg.NCGR"
extern const char data_02126fe4[];                  // "M2U:/data/obj/nlv_skin_bg_03.NSCR"
extern const char data_02127008[];                  // "M2U:/data/obj/nlv_skin_bg_02.NSCR"
extern const char data_0212702c[];                  // "M2U:/data/obj/nlv_skin_bg_00.NSCR"
extern const char data_02127050[];                  // "M2U:/data/obj/nlv_skin.NCER"
extern const char data_0212706c[];                  // "M2U:/data/obj/nlv_skin.NANR"
extern const char data_02127088[];                  // "M2U:/data/obj/nlv_skin.NCGR"
extern const char data_021270a4[];                  // "M2U:/data/obj/nlv_skin_up_obj.NCER"
extern const char data_021270c8[];                  // "M2U:/data/obj/nlv_skin_up_obj.NANR"
extern const char data_021270ec[];                  // "M2U:/data/obj/nlv_skin_up_obj.NCGR"
}
extern "C" void _ZN4ntmv3m2d14ObjManager_GetEPNS0_10ObjManagerEi(...);

namespace ntmv { namespace m2d {

// The "load file -> feed the SDK parser" wrappers of the preceding unit (manualbutton.cpp).
void* LoadNCER(void** out, const char* name);   // 0x020bbe50
void* LoadNANR(void** out, const char* name);   // 0x020bbe84
void* LoadNCGR(void** out, const char* name);   // 0x020bbeb8
void* LoadNCLR(void** out, const char* name);   // 0x020bbeec
void  m2d_TocData_free(TocData* t, Allocator* a);   // 0x020b8c10 (uicontrols.cpp)

// -------------------------------------------------------------------------------------------------
// OBJ manager: a 0x3034-byte object holding the NCER/NANR pair, the OAM state and the per-entry
// cell-animation slots (0x58 bytes each, max 128).
struct Obj {
    unsigned char raw[0x30];
    void* cellAnim;                     // +0x30
    unsigned char raw2[0x58 - 0x34];
};

struct ObjManager {
    ObjManager();                       // 0x020bbf54
    void* owner;                        // +0x0000 back pointer (the ManualViewer)
    const void* ncerFile;               // +0x0004
    const void* nanrFile;               // +0x0008
    void* ncerData;                     // +0x000c cell bank
    void* nanrData;                     // +0x0010 cell animation bank
    Obj   objs[128];                    // +0x0014 (0x2c00)
    int   count;                        // +0x2c14
    unsigned char oam[0x1c];            // +0x2c18 OAM manager state
    unsigned char cells[0x400];         // +0x2c34 cell transfer state
};

// 0x020bbf20: resolve an NSCR image and parse it into `out`; returns the file pointer or 0.
const void* m2d_LoadNSCR(void** out, const char* path)
{
    const void* p = FS_ImageFromPath(path);
    if (p && NNS_G2dGetUnpackedScreenData(p, out))
        return p;
    return 0;
}

// ObjManager::ObjManager(): zero the header, the slot table, the OAM state and the cell-transfer
// state.  A C++ constructor definition would also emit the base-object copy, which the ROM does
// not keep, so the complete-object symbol is defined directly (as DatalinkReader.cpp does).  The
// OAM state is cleared four bytes per pass from a byte held in a register; with opt_propagation
// off that byte stays in r4 across the first memset, as in the ROM.
#pragma opt_propagation off
// rom: 0x020bbf54 _ZN4ntmv3m2d10ObjManagerC1Ev
extern "C" ObjManager* _ZN4ntmv3m2d10ObjManagerC1Ev(ObjManager* m)
{
    m->owner = 0;
    m->ncerFile = 0;
    m->nanrFile = 0;
    m->ncerData = 0;
    m->nanrData = 0;
    m->count = 0;
    memset(m->objs, 0, sizeof(m->objs));
    unsigned char zero = 0;
    unsigned int n = 7;
    unsigned char* p = m->oam;
    do {
        p[0] = zero;
        p[1] = zero;
        p[2] = zero;
        p[3] = zero;
        p += 4;
    } while (--n);
    memset(m->cells, 0, sizeof(m->cells));
    return m;
}
#pragma opt_propagation reset

// 0x020bbfd0: build the NLV background (favourite-colour palette + NCGR + the three NSCR screens).
void m2d_LoadSkinBg()
{
    char path[64];
    void* pal = 0;
    void* chr;
    void* scr3;
    void* scr2;
    void* scr0;
    unsigned char anim[0x14];

    STD_TSNPrintf(path, 64, s_path_M2U_change_color_NCLR, m2d_GetFavoriteColor());
    LoadNCLR(&pal, path);
    NNSi_G2dInitPlttRefs2(anim);
    NNS_G2dLoadPaletteCore(pal, 0, 1, anim);
    NNS_G2dLoadPaletteCore(pal, 0, 2, anim);
    LoadNCGR(&chr, data_02126fc4);
    m2d_LoadNSCR(&scr3, data_02126fe4);
    NNS_G2d_unknown_020c4c18(0, scr3, chr, pal, 0, 0);
    m2d_LoadNSCR(&scr2, data_02127008);
    NNS_G2d_unknown_020c4c18(1, scr2, 0, 0, 0, 0);
    m2d_LoadNSCR(&scr0, data_0212702c);
    NNS_G2d_unknown_020c4c18(2, scr0, 0, 0, 0, 0);
}

// 0x020bc0e4: load the lower NLV skin OBJ set (NCER + NANR + NCGR).
void m2d_LoadSkinObj(ObjManager* m, void* owner)
{
    void* chr;
    unsigned char bank[0x24];

    m->owner = owner;
    NNSi_G2dOamManagerReserveRanges((char*)m + 0x2c18, 0, 0x80, 0);
    m->ncerFile = LoadNCER(&m->ncerData, data_02127050);
    m->nanrFile = LoadNANR(&m->nanrData, data_0212706c);
    LoadNCGR(&chr, data_02127088);
    NNSi_G2dInitPlttRefs(bank);
    NNS_G2dLoadImageCore(chr, 0, 1, bank);
}

// 0x020bc170: same for the upper screen's OBJ set.
void m2d_LoadSkinUpperObj(ObjManager* m, void* owner)
{
    void* chr;
    unsigned char bank[0x24];

    m->owner = owner;
    NNSi_G2dOamManagerReserveRanges((char*)m + 0x2c18, 0, 0x80, 1);
    m->ncerFile = LoadNCER(&m->ncerData, data_021270a4);
    m->nanrFile = LoadNANR(&m->nanrData, data_021270c8);
    LoadNCGR(&chr, data_021270ec);
    NNSi_G2dInitPlttRefs(bank);
    NNS_G2dLoadImageCore(chr, 0, 2, bank);
}

// 0x020bc1fc: empty object-release hook called by the delete helpers below.
void m2d_DeleteHook(void* obj, Allocator* a) {}

// 0x020bc200: allocate the next OBJ slot for cell-animation entry `index`; -1 when full/absent.
int ObjManager_AllocId(ObjManager* m, int index)
{
    int id = -1;
    if (m->count + 1 < 128) {
        Obj* slot = &m->objs[m->count];
        const void* cell = NNSi_G2dGetAnimSequenceByIdx(m->nanrData, index);
        if (cell != 0) {
            NNS_G2dInitCellAnimation(slot, cell, m->ncerData);
            id = m->count;
            m->count = id + 1;
        }
    }
    return id;
}

// 0x020bc260: pointer to slot `index`, or 0 when the slot has not been allocated.
Obj* ObjManager_Get(ObjManager* m, int index)
{
    if (index < m->count)
        return &m->objs[index];
    return 0;
}

// 0x020bc280: scale slot `id` (0x1000 = 1.0); false when the slot is not live.
int ObjManager_SetScale(ObjManager* m, int id, int scale)
{
    Obj* o = ObjManager_Get(m, id);
    if (o == 0)
        return 0;
    NNS_G2dTickCellAnimation(o, scale);
    return 1;
}

// 0x020bc2a8: select the cell-animation frame for slot `id` (0 idle, 1 pressed, 2 disabled).
int ObjManager_SetFrame(ObjManager* m, int id, int frame)
{
    Obj* o = ObjManager_Get(m, id);
    if (o == 0)
        return 0;
    NNS_G2dSetCellAnimationCurrentFrame(o, frame);
    return 1;
}

// 0x020bc2d0: place slot `id` at (fx, fy) (fx12) and queue its OAM entries; false when the slot is
// not live or the OAM manager is full.
// rom: 0x020bc2d0 _ZN4ntmv3m2d17ObjManager_SetPosEPNS0_10ObjManagerEiii
int ObjManager_SetPos(ObjManager* m, int id, int fx, int fy)
{
    int pos[2];
    unsigned n;
    void* cell;
    Obj* o = ObjManager_Get(m, id);
    if (o != 0 && (cell = o->cellAnim) != 0) {
        pos[0] = fx;
        pos[1] = fy;
        n = NNSi_G2dMakeCellToOams(m->cells, 0x80, cell, 0, pos, 0, 0);
        if (n < NNS_G2dGetOamManagerOamCapacity(m->oam)) {
            NNS_G2dEntryOamManagerOam(m->oam, m->cells, n);
            return 1;
        }
    }
    return 0;
}

// -------------------------------------------------------------------------------------------------
// Screen / blend setup helpers.

// 0x020bc36c: apply the OBJ manager's OAM + cell-transfer state to the G2D engine.
void m2d_SkinUpdate(ObjManager* m)
{
    NNS_G2dApplyOamManagerToHW(m->oam);
    NNS_G2dResetOamManagerBuffer((char*)m + 0x2c18);
}

// 0x020bc390: 16 x 16 packed as two 16-bit halves.
int m2d_GetBlendSize()
{
    return 0x00100010;
}

// 0x020bc39c: tail call thunk for VBlank wait.
void m2d_WaitVBlank()
{
    OS_WaitVBlankIntr();
}

// 0x020bc3a8: master brightness for both LCD engines.
void m2d_SetMasterBrightness(int value)
{
    GXx_SetMasterBrightness_(0x0400006c, value);
    GXx_SetMasterBrightness_(0x0400106c, value);
}

// 0x020bc3d4: enable the blend/window registers used by the manual viewer.
void m2d_SetBlendWindow()
{
    G2x_SetBlendAlpha_((volatile unsigned int*)0x04000050, 1, 0x3e, 6, 10);
}

// 0x020bc3fc: upload the backdrop colour to both palette RAMs.
void m2d_SetBackdrop(unsigned short color)
{
    unsigned short c;
    c = color;
    GX_LoadBGPltt(&c, 0, 2);
    GXS_LoadBGPltt(&c, 0, 2);
}

}}

// Wrapping BG strip: `size` rows (a power of two) of `stride` cells at `base`; rows the scroll
// window [f1c, f20) newly exposes are handed to `load` in runs that never cross a 256-row page.
struct ScrollRing { unsigned char pad[0x10]; unsigned short* base; short stride; short size; unsigned char pad18[4]; short f1c; short f1e; short f20; short f22; };
struct ScrollSpan { short a, b; };

// rom: 0x020bc43c func_020bc43c
extern "C" void func_020bc43c(ScrollRing* s, const ScrollSpan* d, void (*load)(void*, unsigned int, unsigned int))
{
    int a = s->f1c;
    short b = s->f20;
    short c = s->f22;
    short lo, hi;
    int mask; int pos; int cnt; int n;
    if (b <= a) {
        hi = a + d->b;
        lo = b + d->b;
        if (c <= lo) lo = c;
        if (lo <= (short)(a + d->a)) lo = a + d->a;
    } else {
        lo = a + d->a;
        hi = b + d->a;
    }
    cnt = (short)(hi - lo);
    mask = s->size - 1;
    pos = lo & mask;
    while (cnt > 0) {
        n = 0x100 - (pos & 0xff);
        if (cnt <= n) n = cnt;
        load(s->base + pos * s->stride, (pos & 0xff) << 9, n << 9);
        cnt -= n;
        pos = (pos + n) & mask;
    }
}

namespace ntmv { namespace m2d {

// 0x020bc51c: tail call thunk for the image cache lookup.
const void* m2d_ImageFromPath(const char* path)
{
    return FS_ImageFromPath(path);
}

}}

// rom: 0x20bc528 func_020bc528
static inline int LangLo(unsigned int v)
{
    int r = -1;
    if (v <= 3)
        r = v;
    return r;
}
static inline int LangHi(unsigned int v)
{
    if (v > 3 && v <= 7)
        return v - 4;
    return -1;
}
extern "C" int func_020bc528(void)
{
    unsigned int v = data_020dfb80;
    if ((unsigned int)LangLo(v) <= 3)
        return 1;
    return (unsigned int)LangHi(v) <= 3;
}

namespace ntmv { namespace m2d {

// 0x020bc574: vertical offset of the table-of-contents background.
int m2d_TocBgOffset(const ManualTocPanel* t)
{
    int offset = 0x94;
    if (((const unsigned char*)t)[0xad] != 0)
        offset = 0;
    return offset;
}

}}

// rom: 0x20bc588 func_020bc588
#define U32AT(v, o) (*(unsigned int*)((v) + (o)))
#define U16AT(v, o) (*(unsigned short*)((v) + (o)))
extern "C" unsigned char* func_020bc588(unsigned char* v)
{
    int i;
    U32AT(v, 0x10) = 0;
    U32AT(v, 0x14) = 0;
    v[0x80] = 0;
    v[0xec] = 0;
    func_020bec6c(v + 0xfc);
    U32AT(v, 0x340) = 0;
    U32AT(v, 0x344) = 0;
    U32AT(v, 0x348) = 0;
    U32AT(v, 0x354) = 0;
    U32AT(v, 0x358) = 0;
    U32AT(v, 0x35c) = 0;
    U32AT(v, 0x360) = 0;
    func_020be470(v + 0x40370);
    U32AT(v, 0x4039c) = 0;
    U16AT(v, 0x403a0) = 0;
    U16AT(v, 0x403a2) = 0;
    U16AT(v, 0x403a4) = 0;
    func_020bea60(v + 0x403a6);
    _ZN4ntmv3m2d19ArcResourceAccessorC2Ev(v + 0x403f8);
    _ZN4ntmv3m2d19ArcResourceAccessorC2Ev(v + 0x40500);
    U32AT(v, 0x40608) = 0;
    U16AT(v, 0x4060c) = 0;
    U16AT(v, 0x4060e) = 0;
    U16AT(v, 0x40610) = 0;
    U16AT(v, 0x40612) = 0;
    U16AT(v, 0x40614) = 0;
    U16AT(v, 0x4061c) = 0;
    U16AT(v, 0x4061e) = 0;
    v[0x40620] = 0;
    v[0x40621] = 0;
    v[0x40622] = 0;
    v[0x40623] = 0;
    v[0x40624] = 0;
    for (i = 0; i < 3; i++)
        ((unsigned int*)(v + 0xf0))[i] = 0;
    for (i = 0; i < 2; i++)
        ((unsigned int*)(v + 0x34c))[i] = 0;
    for (i = 0; i < 2; i++)
        ((unsigned int*)(v + 0x364))[i] = 0;
    return v;
}
#undef U32AT
#undef U16AT

// rom: 0x20bc6c4 func_020bc6c4
namespace ntmv { namespace m2d {
void m2d_DeleteHookObj(Allocator* a, void* obj);
void m2d_DeletePage(Allocator* a, Page* p);
void m2d_DeleteTocData(Allocator* a, TocData* t);
void m2d_DeleteTocPanel(Allocator* a, ManualTocPanel* t);
}}
extern "C" unsigned char* func_020bc6c4(unsigned char* v)
{
    Allocator al;
    int i;
    unloadPage(v);
    al.heap = (Heap*)v;
    for (i = 0; i < 2; i++)
        m2d_DeleteTocPanel(&al, ((ManualTocPanel**)(v + 0x34c))[i]);
    m2d_DeleteTocData(&al, *(TocData**)(v + 0x348));
    m2d_DeletePage(&al, *(Page**)(v + 0x35c));
    m2d_DeleteHookObj(&al, *(void**)(v + 0x344));
    m2d_DeleteHookObj(&al, *(void**)(v + 0x340));
    if (*(void**)(v + 0x14) != 0)
        NNS_FndFreeToAllocator((Heap*)v, *(void**)(v + 0x14));
    if (*(void**)(v + 0x10) != 0)
        NNS_FndFreeToAllocator((Heap*)v, *(void**)(v + 0x10));
    _ZN4ntmv3m2d16ResourceAccessorD2Ev(v + 0x40500);
    _ZN4ntmv3m2d16ResourceAccessorD2Ev(v + 0x403f8);
    func_020be4b8(v + 0x40370);
    func_020bec7c(v + 0xfc);
    return v;
}

namespace ntmv { namespace m2d {

// -------------------------------------------------------------------------------------------------
// Object release helpers: run the class hook, then hand the block back to the heap.

// 0x020bc78c
void m2d_DeleteHookObj(Allocator* a, void* obj)
{
    if (obj == 0)
        return;
    m2d_DeleteHook(obj, a);
    NNS_FndFreeToAllocator(a->heap, obj);
}

// 0x020bc7b8: Page (virtual slot 0 = destroy).
void m2d_DeletePage(Allocator* a, Page* p)
{
    if (p == 0)
        return;
    p->destroy(a);
    NNS_FndFreeToAllocator(a->heap, p);
}

// 0x020bc7ec: TocData.
void m2d_DeleteTocData(Allocator* a, TocData* t)
{
    if (t == 0)
        return;
    m2d_TocData_free(t, a);
    NNS_FndFreeToAllocator(a->heap, t);
}

// 0x020bc818: ManualTocPanel (virtual slot 0 = destroy).
void m2d_DeleteTocPanel(Allocator* a, ManualTocPanel* t)
{
    if (t == 0)
        return;
    t->vf00(a);
    NNS_FndFreeToAllocator(a->heap, t);
}

// 0x020bc84c: application start: decompress the two BLZ payloads, then run the m2d setup.
void m2d_AppStart(void* ctx, const char* a1, const char* a2, const char* a3, int a4, unsigned short a5)
{
    m2d_InitContext(ctx, a1);
    ((void**)ctx)[4] = m2d_LoadBLZFile(a2, (Heap*)ctx, 4, 0);
    ((void**)ctx)[5] = m2d_LoadBLZFile(a3, (Heap*)ctx, 0x20, 0);
    m2d_AppInit((ManualViewer*)ctx, ((void**)ctx)[4], (((int)((void**)ctx)[5]) + 31) & ~31, a4, a5);
}

}}

// rom: 0x20bc8bc m2d_InitContext
extern "C" void m2d_InitContext(void* ctx, const char* name)
{
    unsigned char* v = (unsigned char*)ctx;
    ((unsigned int*)ctx)[0] = ((const unsigned int*)name)[0];
    ((unsigned int*)ctx)[1] = ((const unsigned int*)name)[1];
    ((unsigned int*)ctx)[2] = ((const unsigned int*)name)[2];
    ((unsigned int*)ctx)[3] = ((const unsigned int*)name)[3];
    OS_Init_veneer();
    func_02012c3c();
    v[0x40624] = func_0218a870() != 0;
    if (v[0x40624] == 0)
        func_0218a860(1);
    v[0x40623] = func_02012e20(1) != 0;
    func_02012c40();
    if (func_020bc528() == 0) {
        func_02012fd8(3);
        v[0x40622] = 1;
    }
    func_02012e68();
    *(volatile unsigned int*)0x04001000 &= ~0x10000;
    func_020be9f0(v + 0x403a0);
    func_020beaa4(v + 0x403a6);
    func_02012e20(1);
    clearVideoMemory(v);
}

// rom: 0x20bc99c m2d_AppInit
struct AppResAcc {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void* get(unsigned int type, const char* name);
};
#define VW(o)  (*(void**)(b + (o)))
#define VH(o)  (*(unsigned short*)(b + (o)))
extern "C" void m2d_AppInit(ManualViewer* v, void* a1, int a2, int palettes, unsigned short lang)
{
    unsigned char* b = (unsigned char*)v;
    ntmv::m2d::Allocator alc;
    void* arr[3];
    void* elems1[2];
    ntmv::m2d::Allocator alc2;
    void* elems2[2];
    short p0[2];
    short p1[2];
    short p2[2];
    short p5[2];
    short p3[2];
    short p4[2];
    void* data;
    void** list;
    ntmv::m2d::Allocator* pa2;
    int i;

    struct NarcMountFlags {
        unsigned char pad00[0x80];
        unsigned char narc1Loaded; // +0x80
        unsigned char pad81[0x6B];
        unsigned char narc2Loaded; // +0xEC
    };
    initVideo();
    ((NarcMountFlags*)b)->narc1Loaded = parse_NARC_FNT_FAT_FIMG(b + 0x18, data_02127110, a1) != 0;
    _ZN4ntmv3m2d19ArcResourceAccessor15registerArchiveEPKc(b + 0x40500, data_02127114);
    _ZN4ntmv3m2d19ArcResourceAccessor15registerArchiveEPKc(b + 0x403f8, data_02127120);
    ((NarcMountFlags*)b)->narc2Loaded = parse_NARC_FNT_FAT_FIMG(b + 0x84, data_0212712c, (void*)a2) != 0;
    _ZN4ntmv3m2d12ManualViewer11setPalettesEPKPKv(b, palettes);
    m2d_SoundInit(b + 0xfc, _ZN4ntmv3m2d17m2d_ImageFromPathEPKc(s_path_sound_data_sdat));
    alc.heap = (ntmv::m2d::Heap*)b;
    setOwner(b + 0x40370, b);
    setWallpaper(b + 0x40370, _ZN4ntmv3m2d17m2d_ImageFromPathEPKc(data_02127150));
    VW(0x40380) = b + 0x370;
    VH(0x40384) = 0x100;
    VH(0x40386) = 0x200;
    VH(0x4037c) = 0x100;
    VH(0x4037e) = 0x142;
    func_020c34d0();
    VW(0x340) = _ZN4ntmv3m2d17m2d_NewObjManagerEPNS0_9AllocatorE(&alc);
    _ZN4ntmv3m2d15m2d_LoadSkinObjEPNS0_10ObjManagerEPv(VW(0x340), b);
    VW(0x344) = _ZN4ntmv3m2d17m2d_NewObjManagerEPNS0_9AllocatorE(&alc);
    _ZN4ntmv3m2d20m2d_LoadSkinUpperObjEPNS0_10ObjManagerEPv(VW(0x344), b);
    _ZN4ntmv3m2d14m2d_LoadSkinBgEv();
    VW(0x354) = _ZN4ntmv3m2d17m2d_NewPageHeaderEPNS0_9AllocatorE(&alc);
    _ZN4ntmv3m2d15PageHeaderPanel4initEPvS2_(VW(0x354), VW(0x344), b + 0xf0);
    VW(0x364) = _ZN4ntmv3m2d22m2d_NewScrollIndicatorEPNS0_9AllocatorE(&alc);
    p0[0] = 0xf9;
    p0[1] = 0x69;
    _ZN4ntmv3m2d15ScrollIndicator4initEPNS0_9AllocatorEPNS0_10ObjManagerEPNS0_5PointEssPKt(VW(0x364), &alc, VW(0x344), p0, 0xae, 0xae, data_020deff8);
    elems1[0] = VW(0x354);
    elems1[1] = VW(0x364);
    VW(0x34c) = _ZN4ntmv3m2d12m2d_newPanelEPNS0_9AllocatorE(&alc);
    p2[0] = 0x100;
    p2[1] = 0xc0;
    p1[0] = 0;
    p1[1] = 0;
    _ZN4ntmv3m2d7UIPanel4initEPNS0_9AllocatorEPPNS0_9UIElementEiPKNS0_5PointES9_(VW(0x34c), &alc, elems1, 2, p1, p2);
    loadManualForLanguage(b, lang);
    data = ((AppResAcc*)(b + 0x403f8))->get(0x6e747067, data_0212716c);
    alc2.heap = (ntmv::m2d::Heap*)b;
    pa2 = &alc2;
    VW(0x35c) = _ZN4ntmv3m2d11m2d_NewPageEPNS0_9AllocatorE(pa2);
    Page_load(VW(0x35c), pa2, data, b + 0x403f8);
    list = *(void***)((unsigned char*)((void**)VW(0x35c))[1] + 8);
    for (i = 0; i < 3; i++)
        arr[i] = *(void**)((unsigned char*)list[i] + 0x20);
    VW(0x358) = _ZN4ntmv3m2d15m2d_NewTocPanelEPNS0_9AllocatorE(pa2);
    func_020ba0d0(VW(0x358), pa2, VW(0x340), b + 0xf0, *(short*)((unsigned char*)list[1] + 0x14), arr, b + 0xfc);
    VW(0x360) = *(void**)((unsigned char*)VW(0x358) + 0x94);
    VW(0x368) = _ZN4ntmv3m2d22m2d_NewScrollIndicatorEPNS0_9AllocatorE(&alc);
    p5[0] = 0xf9;
    p5[1] = -13;
    _ZN4ntmv3m2d15ScrollIndicator4initEPNS0_9AllocatorEPNS0_10ObjManagerEPNS0_5PointEssPKt(VW(0x368), &alc, VW(0x340), p5, 0x142, 0xae, data_020deffc);
    elems2[0] = VW(0x358);
    elems2[1] = VW(0x368);
    VW(0x350) = _ZN4ntmv3m2d12m2d_newPanelEPNS0_9AllocatorE(&alc);
    p4[0] = 0x100;
    p4[1] = 0xc0;
    p3[0] = 0;
    p3[1] = 0;
    _ZN4ntmv3m2d7UIPanel4initEPNS0_9AllocatorEPPNS0_9UIElementEiPKNS0_5PointES9_(VW(0x350), &alc, elems2, 2, p3, p4);
    _ZN4ntmv3m2d15m2d_SetBackdropEt(0x7fff);
    loadManual(b);
    _ZN4ntmv3m2d14m2d_WaitVBlankEv();
}
#undef VW
#undef VH

namespace ntmv { namespace m2d {

// -------------------------------------------------------------------------------------------------
// Placement allocation helpers: grab a heap block and run the class constructor in it.

// 0x020bcd34
ManualTocPanel* m2d_NewTocPanel(Allocator* a)
{
    void* p = NNS_FndAllocFromAllocator(a->heap, 0xb0);
    return p ? new (p) ManualTocPanel : 0;
}

// 0x020bcd60
Page* m2d_NewPage(Allocator* a)
{
    void* p = NNS_FndAllocFromAllocator(a->heap, 0x20);
    return p ? new (p) Page : 0;
}

// 0x020bcd8c
ScrollIndicator* m2d_NewScrollIndicator(Allocator* a)
{
    void* p = NNS_FndAllocFromAllocator(a->heap, 0x24);
    return p ? new (p) ScrollIndicator : 0;
}

// 0x020bcdb8
PageHeaderPanel* m2d_NewPageHeader(Allocator* a)
{
    void* p = NNS_FndAllocFromAllocator(a->heap, 0x24);
    return p ? new (p) PageHeaderPanel : 0;
}

// 0x020bcde4
ObjManager* m2d_NewObjManager(Allocator* a)
{
    void* p = NNS_FndAllocFromAllocator(a->heap, 0x3034);
    return p ? new (p) ObjManager : 0;
}

}}
