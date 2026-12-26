// rom: 0x020b7080 m2d_AlphaStateInit
// rom: 0x020b70c0 m2d_AlphaStatePick
// rom: 0x020b70e4 _ZN4ntmv3m2d16ResourceAccessorD1Ev
// rom: 0x020b70e8 _ZN4ntmv3m2d16ResourceAccessorD0Ev
// rom: 0x020b70fc _ZN4ntmv3m2d16ResourceAccessorD2Ev
// rom: 0x020b7110 m2d_FourCCToString
// rom: 0x020b713c m2d_ShortToString
// rom: 0x020b7154 Path_Join3
// rom: 0x020b71ac Path_Join4
// rom: 0x020b7248 registerArchive
// rom: 0x020b7268 find
// rom: 0x020b728c findSub
// rom: 0x020b72e0 setSub
// rom: 0x020b72ec exists
// rom: 0x020b7348 _ZN4ntmv3m2d19ArcResourceAccessorD1Ev
// rom: 0x020b735c _ZN4ntmv3m2d19ArcResourceAccessorD0Ev
//
// Original resource range 0x020b7080-0x020b7378 (dsd/arm9/delinks.txt). Native constructors in
// resource.h are emitted with the ManualViewer factory in named input sections. Their vtable
// symbols bind to the existing ROM tables; this unit owns no replacement vtable data.
// The existing destructor entry points retain their ABI names and array-delete target.
// m2d_GetFavoriteColor / m2d_LoadBLZFile (0x020b7b00) live in src/regions/w7_m2d_gap_x.cpp.
#define EXTERN_C_DECL extern "C"

#include "resource.h"
#include "draw_context.h"

using namespace ntmv::m2d;

// ---- ROM symbols outside this unit, under the names the image defines them by ----
extern "C" {
int  STD_TSNPrintf(char* dst, unsigned int size, const char* fmt, ...);   // 0x0201dc94
int  STD_CopyLString(char* dst, const char* src, int n);                 // 0x0201d804
const void* FS_ImageFromPath(const char* path);                          // 0x020c2b38
void _ZdaPv(void* p);                                                    // 0x0200c748
extern const char data_02126bf0[]; // "%s/%s/%s"
extern const char data_02126bfc[]; // "%s/%s/%s/%s"
ResourceAccessor* _ZN4ntmv3m2d16ResourceAccessorD2Ev(ResourceAccessor* p);
}

namespace ntmv { namespace m2d {

// Draw state: +24 points to the three font objects, selected by size.
void m2d_AlphaStateInit(AlphaState* s)
{
    s->surface.bounds.x = 0;
    s->surface.bounds.y = 0;
    s->surface.bounds.w = 0;
    s->surface.bounds.h = 0;
    s->surface.clip.x0 = 0;
    s->surface.clip.y0 = 0;
    s->surface.clip.x1 = 0;
    s->surface.clip.y1 = 0;
    s->surface.pixels = 0;
    s->surface.stride = 0;
    s->surface.height = 0;
    s->fonts = 0;
    s->page = 0;
    s->flag = 0;
}

NNSG2dFont* m2d_AlphaStatePick(const AlphaState* s, unsigned int key)
{
    unsigned int index = 1;
    if (key < 16)
        index = 2;
    else if (key > 16)
        index = 0;
    return s->fonts[index];
}

}}

// ResourceAccessor::~ResourceAccessor() [complete], [deleting], [base]; ResourceAccessor::ResourceAccessor()
extern "C" ResourceAccessor* _ZN4ntmv3m2d16ResourceAccessorD1Ev(ResourceAccessor* p) { return p; }
extern "C" ResourceAccessor* _ZN4ntmv3m2d16ResourceAccessorD0Ev(ResourceAccessor* p) { _ZdaPv(p); return p; }
extern "C" ResourceAccessor* _ZN4ntmv3m2d16ResourceAccessorD2Ev(ResourceAccessor* p) { return p; }

namespace ntmv { namespace m2d {

void m2d_FourCCToString(char* out, unsigned int fourcc) {
    out[0] = fourcc >> 24;
    out[1] = fourcc >> 16;
    out[2] = fourcc >> 8;
    out[3] = fourcc;
    out[4] = 0;
}

void m2d_ShortToString(char* out, int v) {
    out[0] = v >> 8;
    out[1] = v;
    out[2] = 0;
}

const void* Path_Join3(char* dst, int size, const char* dir, unsigned int fourcc, const char* name) {
    char cc[5];
    m2d_FourCCToString(cc, fourcc);
    STD_TSNPrintf(dst, size, data_02126bf0, dir, cc, name);
    return FS_ImageFromPath(dst);
}

const void* Path_Join4(char* dst, int size, const char* dir, unsigned int fourcc, unsigned short sub, const char* name) {
    char cc[5];
    char sc[3];
    m2d_FourCCToString(cc, fourcc);
    m2d_ShortToString(sc, sub);
    STD_TSNPrintf(dst, size, data_02126bfc, dir, cc, sc, name);
    return FS_ImageFromPath(dst);
}

}}


namespace ntmv { namespace m2d {

bool ArcResourceAccessor::registerArchive(const char* d) {
    registered = true;
    STD_CopyLString(dir, d, 127);
    return true;
}

const void* ArcResourceAccessor::find(unsigned int fourcc, const char* name) {
    return Path_Join3(path, 127, dir, fourcc, name);
}

const void* ArcResourceAccessor::findSub(unsigned int fourcc, const char* name) {
    if (sub)
        return Path_Join4(path, 127, dir, fourcc, sub, name);
    return Path_Join3(path, 127, dir, fourcc, name);
}

void ArcResourceAccessor::setSub(unsigned short s) {
    sub = s;
}

bool ArcResourceAccessor::exists(unsigned int fourcc, unsigned short s, const char* name) {
    const void* r;
    if (s)
        r = Path_Join4(path, 127, dir, fourcc, s, name);
    else
        r = Path_Join3(path, 127, dir, fourcc, name);
    return r != 0;
}

}}

// ArcResourceAccessor::~ArcResourceAccessor() [complete], [deleting]
extern "C" ArcResourceAccessor* _ZN4ntmv3m2d19ArcResourceAccessorD1Ev(ArcResourceAccessor* p) {
    _ZN4ntmv3m2d16ResourceAccessorD2Ev(p);
    return p;
}
extern "C" ArcResourceAccessor* _ZN4ntmv3m2d19ArcResourceAccessorD0Ev(ArcResourceAccessor* p) {
    _ZN4ntmv3m2d16ResourceAccessorD2Ev(p);
    _ZdaPv(p);
    return p;
}
