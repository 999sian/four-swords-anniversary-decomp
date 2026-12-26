#pragma once
// Pop for the picker's A3Stack history (the push is A3_Push in a3_class_02124b80.cpp).
// the picker node's own history stack at +0x30 (count, then the saved scroll values)
struct A3NodeStack { unsigned char pad00[0x30]; int n; int v[9]; };
static inline int A3_Pop(A3NodeStack* s) { return s->v[--s->n]; }
