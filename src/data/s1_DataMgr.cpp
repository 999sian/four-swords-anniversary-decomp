// rom: 0x0208bce4 _ZN7ResBaseD1Ev
// rom: 0x0208bce8 _ZN7ResBaseD0Ev
// rom: 0x0208bcfc _ZN7ResBaseD2Ev
// rom: 0x0208bd00 _Z15SndArc_activateP6SndArc
// rom: 0x0208bd24 _ZN11DataManager8loadBankEPi
// rom: 0x0208bd34 _ZN11DataManager11startSeqArcEiiiii
// rom: 0x0208bda8 _ZN11DataManager8startSeqEii
// rom: 0x0208bdec _ZN11DataManagerC2Ev
// rom: 0x0208bdf8 _ZN11DataManager10setArchiveEP6SndArc
// Note: ResBase::ResBase() lives at 0x0208bcd4 (size 0x10, incl. literal); symbols.txt splits it at 0x0208bcd8 (size 8),
// so tools/data_check.py cannot address it. Verified byte-exact via codegen_matrix.rom_func(0x208bcd4, 0x10).
#include "s1_DataMgr.h"

// NNS_Snd* (inferred names) / SDK functions
struct SndArc { u8 pad[4]; u8 block[1]; };   // block at +4
extern "C" void* NNS_SndArcGetCurrent();           // 0x020c05dc
extern "C" void* NNS_SndArcSetCurrent(void* a);    // 0x020c05c4
extern "C" int SndArcPlayerSetup(unsigned heap); // 0x020c1660
extern "C" void* NNS_SndHeapCreate(void* mem, unsigned size);   // 0x020c09d8

struct SndPlayHandle : SndHandle {};   // handle type used by Voice::h (0x020c17c0 / 0x020c16f8 take it)
extern "C" int SndArcPlayerStartSeqArcEx(void* h, int player, int bank, int priority, int archive, int seq); // 0x020c17c0
extern "C" int SndArcPlayerStartSeq(void* h, int seqNo); // 0x020c16f8

// The three ResBase destructors under their Itanium names.  Defining `ResBase::~ResBase()` would
// also emit the class vtable (0x0211aad0, outside this unit), so they are spelled as C functions.
// The deleting form frees through 0x0200c748 (_ZdaPv), as in src/m2d/resource.cpp.
extern "C" void _ZdaPv(void* p);    // 0x0200c748
extern "C" void _ZN7ResBaseD1Ev(ResBase*) {}
extern "C" ResBase* _ZN7ResBaseD0Ev(ResBase* p) { _ZdaPv(p); return p; }
extern "C" void _ZN7ResBaseD2Ev(ResBase*) {}

void SndArc_activate(SndArc* arc) {
    if (NNS_SndArcGetCurrent() != arc->block) NNS_SndArcSetCurrent(arc->block);
}

int DataManager::loadBank(int* heap) { return SndArcPlayerSetup((unsigned)*heap); }

Voice* DataManager::startSeqArc(int a, int b, int c, int d, int e) {
    Voice* v = allocVoice();
    if (v) {
        if (!SndArcPlayerStartSeqArcEx(v->getHandle(), a, b, c, d, e)) { freeVoice(v); return 0; }
        v->tag = (void*)e;
    }
    return v;
}

Voice* DataManager::startSeq(int unused, int seqNo) {
    Voice* v = allocVoice();
    if (v) {
        if (!SndArcPlayerStartSeq(v->getHandle(), seqNo)) { freeVoice(v); return 0; }
        v->tag = (void*)seqNo;
    }
    return v;
}

// Only the base-object constructor exists here; a C++ constructor definition also emits C1.
extern "C" DataManager* _ZN11DataManagerC2Ev(DataManager* self) { self->archive = 0; return self; }
bool DataManager::setArchive(SndArc* a) { archive = a; return true; }


