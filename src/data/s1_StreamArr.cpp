// Carved unit 0x0208c690-0x0208c6b4: the static array destructor the compiler emitted for the
// two-element SndVoice array at 0x02171e74 (stride 0x20).  The array's constructor call and the
// __register_global_object of this destructor live in the owning file's static initialiser at
// 0x020df27c, outside this unit, so the source cannot be the `SndVoice g[2];` definition that
// generated it (that would also emit .init/.ctor/.bss); it is the destructor alone.
#include "../region.h"
extern "C" void func_0200c868(void*, unsigned, unsigned, void (*)(void*));     // __destroy_arr(block, count, size, dtor)
extern "C" void _ZN8SndVoiceD1Ev(void*);  // 0x020904e0

// rom: 0x0208c690 __arraydtor_29
// (the compiler named it __arraydtor$29; mwcc rejects '$' in a spelled identifier)
extern "C" void __arraydtor_29(void)
{
    func_0200c868((void*)REGW(0x02171e74, 0x02171e54, 0x02171f34),
                  2, 0x20, _ZN8SndVoiceD1Ev);
}
