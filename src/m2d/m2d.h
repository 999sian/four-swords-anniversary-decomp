// ntmv::m2d -- DSi digital-manual UI framework. Shared basic types.
// Class headers: pane.h (Page, Pane, Picture), uielement.h (UIElement/UIStatic/UIPanel/ObjButton).
// Field names are provisional (from ctor stores); the owning agent refines them in place.
#pragma once
namespace ntmv { namespace m2d {
// Non-trivial (user copy ctor) so mwcc passes Point by pointer to a caller stack
// copy and returns it via hidden pointer, matching the ROM ABI. Use `Point p; p.x=..`
// (brace-init `Point p={a,b}` no longer compiles).
struct Point { short x, y; Point() {} Point(const Point& o) { x = o.x; y = o.y; } };
static inline Point BlitPoint(short x, short y) { Point p; p.x = x; p.y = y; return p; }

// Shared allocator handle threaded through build/destroy (arg of Pane::destroy,
// UIElement::vf00, init fns). First word points at the real allocator object; the
// out-of-line thunks 0x020c2c34 (alloc) / 0x020c2c48 (free) do `ldr r0,[handle]; bl`.
struct Heap;
struct Allocator { Heap* heap; };
extern "C" void* m2d_heapAlloc(void* heap, unsigned long size);  // 0x020c2c34
extern "C" void  m2d_heapFree(void* heap, void* ptr);            // 0x020c2c48
}}
