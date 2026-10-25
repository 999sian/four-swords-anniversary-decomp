#pragma once
// Placement new without throw(): mwcc emits no null check on the result.
inline void* operator new(unsigned long, void* p) { return p; }
