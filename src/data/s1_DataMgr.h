#pragma once
// Slice s1 (0x0208bcc4..0x0208ca28): DataManager-side sound wrappers (NNS_SndArc* users).
#include "s1_Fade.h"

// Cls_0211aad0 (vtable 0x0211aad8): abstract resource base. ctor 0x208bcd4, D1 0x208bce4, D0 0x208bce8, D2 0x208bcfc.
struct ResBase {
    ResBase();
    virtual ~ResBase();
};

// Cls_0211ab80 (vtable 0x0211ab88, static instance 0x02176264)
struct ArcBlock { void init(); };            // 0x020c050c: NNS_SndArc block init (this = &ResBlock::blk)
struct ResBlock : ResBase {
    ArcBlock blk;   // +4
    ResBlock();
    virtual ~ResBlock();
    bool initBlock();   // 0x208c428
};

// static object at 0x02176240 (first word = pointer from NNS_SndHeap create)
struct HeapHolder {
    void* heap;    // +0
    HeapHolder();
    ~HeapHolder();
    bool create(void* mem, unsigned size);   // 0x208c3b0 (0x020c09d8 = NNS_SndHeapCreate)
};

// 0x208bd00: makes `arc` (its embedded +4 block) the current NNS_SndArc.
struct SndArc;
void SndArc_activate(SndArc* arc);

// class with `archive` at +0 (loadGroup/loadSequence owned by coordinator, tools/codegen_refs/data_manager.cpp)
struct DataManager {
    SndArc* archive;
    DataManager();
    bool setArchive(SndArc* a);                                         // 0x208bdf8
    int loadBank(int* bankNo);                                          // 0x208bd24
    Voice* startSeqArc(int playerNo, int bankNo, int prio, int arcNo, int seqNo);  // 0x208bd34
    Voice* startSeq(int unused, int seqNo);                             // 0x208bda8
};

// pool + global access, defined in s1_Sound.cpp
Voice* allocVoice();          // 0x208c63c
void freeVoice(Voice* v);     // 0x208c650
