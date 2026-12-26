// ntmv::m2d resource access (owner: M2dRes). ResourceAccessor / ArcResourceAccessor and the
// detail::TexelPicker family (pixel readers over NTTF texture data).
#pragma once
#include "m2d.h"
namespace ntmv { namespace m2d {

// ---- resource path building -------------------------------------------------------------------
// 4CC/2CC -> NUL terminated string helpers (0x020b7110 / 0x020b713c).
void m2d_FourCCToString(char* out, unsigned int fourcc);   // 0x020b7110
void m2d_ShortToString(char* out, int v);                  // 0x020b713c
// "<dir>/<fourcc>/<name>" -> resolved image pointer (0x020b7154)
const void* Path_Join3(char* dst, int size, const char* dir, unsigned int fourcc, const char* name);
// "<dir>/<fourcc>/<sub>/<name>" (0x020b71ac)
const void* Path_Join4(char* dst, int size, const char* dir, unsigned int fourcc, unsigned short sub, const char* name);

class ResourceAccessor {
public:
    ResourceAccessor();                 // 0x020b7100
    virtual ~ResourceAccessor();        // vf00 0x020b70e4, vf01 (deleting) 0x020b70e8
    virtual const void* find(unsigned int fourcc, const char* name) = 0;
    virtual const void* findSub(unsigned int fourcc, const char* name) = 0;
    virtual void setSub(unsigned short sub) = 0;
    virtual bool exists(unsigned int fourcc, unsigned short sub, const char* name) = 0;
};
struct Page;

class ArcResourceAccessor : public ResourceAccessor {
public:
    ArcResourceAccessor();              // 0x020b7218
    virtual ~ArcResourceAccessor();     // vf00 0x020b7348, vf01 0x020b735c
    virtual const void* find(unsigned int fourcc, const char* name);                 // vf02 0x020b7268
    virtual const void* findSub(unsigned int fourcc, const char* name);              // vf03 0x020b728c
    virtual void setSub(unsigned short sub);                                         // vf04 0x020b72e0
    virtual bool exists(unsigned int fourcc, unsigned short sub, const char* name);  // vf05 0x020b72ec
    bool registerArchive(const char* dir);                                           // 0x020b7248
    char dir[127];          // +4   archive root ("M2M:/arc")
    char path[127];         // +0x83 scratch path
    unsigned short sub;     // +0x102
    bool registered;        // +0x104
};

#pragma define_section manual_resource_ctor ".manual_resource_ctor" pcrel32 RX
#pragma section manual_resource_ctor begin
inline __declspec(noinline) ResourceAccessor::ResourceAccessor() {}
#pragma section manual_resource_ctor end

#pragma define_section manual_arc_ctor ".manual_arc_ctor" pcrel32 RX
#pragma section manual_arc_ctor begin
inline __declspec(noinline) ArcResourceAccessor::ArcResourceAccessor()
    : sub(0), registered(false)
{
}
#pragma section manual_arc_ctor end

namespace detail {

struct Texture;   // NTTF texture image (see docs/decomp/m2d_res.md); pickers take a Texture* const* const* (pane->tex handle: *src -> slot, **src -> header)

// Pixel source over a texture; the base returns 0 (transparent) for unknown formats.
class TexelPicker {
public:
    TexelPicker() : pixels(0), palette(0), w(0), h(0), stride(0), transp0(false) {}
    virtual unsigned short pick(const Point* p);    // vf00 0x020b7570
    const unsigned char* pixels;    // +4
    const unsigned short* palette;  // +8
    short w, h;                     // +12,+14
    int stride;                     // +16 bytes per row
    bool transp0;                   // +20 palette index 0 transparent
};

class DirectTexelPicker : public TexelPicker {
public:
    DirectTexelPicker(Texture* const* const* tex);         // 0x020b7578
    virtual unsigned short pick(const Point* p);    // 0x020b75d0
};

class Palette256TexelPicker : public TexelPicker {
public:
    Palette256TexelPicker(Texture* const* const* tex);     // 0x020b75f0
    virtual unsigned short pick(const Point* p);    // 0x020b766c
};

struct Texture {
    unsigned short w, h;        // +0,+2
    unsigned char format;       // +4  4 = 8-bit indexed, 7 = direct 16-bit
    unsigned char transp0;      // +5  format 4: palette index 0 transparent
    unsigned short ncolors;     // +6  format 4
    unsigned char pad[8];       // +8
    // +16: palette[ncolors] (fmt 4) then w*h u8 indices, or w*h u16 (fmt 7)
};

// storage is null or holds a live base picker; selected formats replace it in-place.
TexelPicker* CreateTexelPicker(void* storage, Texture* const* const* tex);   // 0x020b7528

} // namespace detail
}}

extern "C" bool Page_load(ntmv::m2d::Page*, ntmv::m2d::Allocator*, const void*,
                           ntmv::m2d::ResourceAccessor*);

struct ManualLanguageList {
    unsigned short count;
    const unsigned short* langs;
};
extern "C" int func_020bf09c(ManualLanguageList*, const char*, ntmv::m2d::ResourceAccessor*);
