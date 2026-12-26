#ifndef S16_C_SHIFT_H
#define S16_C_SHIFT_H

// Copy one of the 16-byte 0x020DEDxx shift tables by value.
template <class T> inline T LoadShiftTab(const u32* p) { return *(const T*)p; }

// Copy the input decoder's two tables, fetching the scene pointer between them.
template <class T, class S, class M> inline S* LoadInputTabs(T* c, T* d, const u32* csrc, const u32* dsrc, M* mgr)
{
    S* scene;
    *c = *(const T*)csrc;
    scene = (S*)mgr->scene;
    *d = *(const T*)dsrc;
    return scene;
}

#endif
