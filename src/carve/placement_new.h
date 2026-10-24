#pragma once
inline void* operator new(unsigned long, void* p) throw() { return p; }   // placement new
