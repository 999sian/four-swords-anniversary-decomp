// rom: 0x0208ca34 _ZN9SoundData8openFileEPKc
// rom: 0x0208cad0 _ZN9SoundData8freeFileEP10FileReader
// rom: 0x0208caf4 _ZN9SoundData15loadStreamFilesEt
// rom: 0x0208cb74 _ZN9SoundData18loadStreamFilesForEt
// rom: 0x0208cb94 _ZN9SoundData10markStreamEi
// rom: 0x0208cbe8 _ZN9SoundData12unmarkStreamEi
// rom: 0x0208cc38 _ZN9SoundData11setSlotDataEiiPv
// rom: 0x0208cc60 _ZN9SoundData12freeSlotDataEii
// rom: 0x0208ccc8 _ZN9SoundData12ensureLoadedEi
// rom: 0x0208cda4 _ZN9SoundData4initEv
// rom: 0x0208cf88 _ZN9SoundData8setPauseEi
// rom: 0x0208d004 _ZN9SoundData6updateEv
// rom: 0x0208d118 _ZN9SoundData4playEj
// rom: 0x0208d260 _ZN9SoundData8startBgmEj
// rom: 0x0208d52c _ZN9SoundData4stopEj
// rom: 0x0208d5b4 _ZN9SoundData7stopAllEv
// rom: 0x0208d5d0 _ZN9SoundData4nop1Ev
// rom: 0x0208d5d4 _ZN9SoundData4nop2Ev
// rom: 0x0208d5d8 _ZN9SoundData8pauseAllEv
// rom: 0x0208d5f4 _ZN9SoundData9resumeAllEv
// rom: 0x0208d610 _ZN9SoundData7playBgmEj
// rom: 0x0208d63c _ZN9SoundData7fadeOutEji
// rom: 0x0208d6a8 _ZN9SoundData6fadeInEji
// rom: 0x0208d790 _ZN9SoundData8setParamEji
#define EXTERN_C_DECL extern "C"

#include "s2_SoundData.h"
#include "../region.h"

extern "C" void _ZN11DataManager12loadSequenceEPiS0_(...);

extern "C" void _ZN11DataManager8startSeqEii(...);

extern "C" void NNS_Snd_unknown_020bf8fc(...);

extern "C" void _ZN9SoundData15loadStreamFilesEt(...);

extern "C" void _ZN9SoundData12ensureLoadedEi(...);   // SoundData::ensureLoaded, defined below

extern "C" void OS_YieldThread(...);

extern "C" void _ZN12FileLoadTask6isDoneEv(...);
extern "C" void _Z9getStreami(...);

extern "C" void _ZN12FileLoadTask6getBufEv(...);
extern "C" void _ZN8SndVoice5closeEv(...);

extern "C" void _ZN9SoundData11setSlotDataEiiPv(...);
extern "C" void _ZN8FadeBase5resetEv(...);

extern "C" void _ZN9SoundData8freeFileEP10FileReader(...);
extern "C" void _ZN8SndVoice4openEiiiiiiiii(...);
extern "C" void getPlayerNo(...);

// Sound ids: 1..15,201..399,>500 = SDAT sequences, 400..489 = BGM sequences, 490..499 = wave streams.
#define IS_STREAM(id) ((id) >= 490 && (id) < 500)

// Keep the aligned ROM string pool and its 0x28-byte .data extent.
static char soundFileNames[40] =
    "\\knife_sound.bin\0\0\0\0"
    "\\knife_sound.sdat";



FileReader* SoundData::openFile(const char* path) {
    FileReader* f = new FileReader(path);
    EnterLock(gFileQueue.lock);
    bool wasEmpty = &gFileQueue.sentinel == gFileQueue.sentinel.next;
    f->next = gFileQueue.sentinel.prev->next;
    f->prev = gFileQueue.sentinel.prev;
    gFileQueue.sentinel.prev->next = f;
    gFileQueue.sentinel.prev = f;
    if (wasEmpty) WakeThreads(gFileQueue.wake, 1);
    LeaveLock(gFileQueue.lock);
    return f;
}

void SoundData::freeFile(FileReader* f) {
    if (f) {
        ((QNode*)f)->~QNode();   // virtual (vtable slot 0); spelled on the base so FileReader's implicit dtor is not emitted
        Main_Free(f);
    }
}

void SoundData::loadStreamFiles(u16 n) {
    for (u16 i = 0; i < 2; i++) {
        u16 idx = i + n * 2;
        StreamRec* r = &gSoundData.recs[idx];
        if (r->present) {
            if (gSlots[idx].data == 0 && gFiles[idx] == 0)
                gFiles[idx] = openFile(r->path);
        }
    }
}

void SoundData::loadStreamFilesFor(u16 id) { loadStreamFiles(id - 490); }

void SoundData::markStream(int id) {
    int i = (id - 490) * 2;
    gSlots[i].f1 = (gSlots[i + 1].f1 = 1);
}

void SoundData::unmarkStream(int id) {
    int i = (id - 490) * 2;
    gSlots[i].f1 = (gSlots[i + 1].f1 = 0);
}

void SoundData::setSlotData(int id, int ch, void* data) {
    int i = ch + id * 2;
    gSlots[i].data = data;
    gSlots[i].f0 = 1;
}

void SoundData::freeSlotData(int id, int ch) {
    int i = ch + id * 2;
    if (gSoundData.recs[i].present && gSlots[i].data) {
        if (gSlots[i].f1 == 0 && gSlots[i].f0 == 0) {
            Main_Free(gSlots[i].data);
            gSlots[i].data = 0;
        }
    }
}

// rom: 0x0208ccc8 SoundData::ensureLoaded
// FileReader derives from FileLoadTask; its isDone/getBuf are reached through the linker names.
#define FILE_DONE(f) ((u8 (*)(FileReader*))_ZN12FileLoadTask6isDoneEv)(f)
#define FILE_BUF(f)  ((void* (*)(FileReader*))_ZN12FileLoadTask6getBufEv)(f)
bool SoundData::ensureLoaded(int id)
{
    int n = id - 490;
    if (gFiles[n * 2] == 0 && gFiles[n * 2 + 1] == 0) return true;
    if (gFiles[n * 2] && !FILE_DONE(gFiles[n * 2])) return false;
    if (gFiles[n * 2 + 1] && !FILE_DONE(gFiles[n * 2 + 1])) return false;
    if (gFiles[n * 2]) setSlotData(n, 0, FILE_BUF(gFiles[n * 2]));
    if (gFiles[n * 2 + 1]) setSlotData(n, 1, FILE_BUF(gFiles[n * 2 + 1]));
    for (int k = 0; k < 2; k++) {
        freeFile(gFiles[n * 2 + k]);
        gFiles[n * 2 + k] = 0;
    }
    return true;
}

void SoundData::init() {
    gSoundData.cur = 0;
    gSoundData.counter = 0;
    gSoundData.flags = 0;
    CpuFill32(0, gSlots, sizeof(gSlots));
    CpuFill32(0, gFiles, sizeof(gFiles));
    {
    FileReader* bin = openFile(soundFileNames);
        bin->waitLoaded();
        DatalinkReader rd;
        if (rd.open(bin->getData(), bin->getSize())) {
            gSoundData.mask1 = (u8*)rd.getDataBuffer(1);
            gSoundData.mask2 = (u8*)rd.getDataBuffer(2);
            gSoundData.recs = (StreamRec*)rd.getDataBuffer(3);
            u16* t = (u16*)rd.getDataBuffer(0);
            u32 n = rd.getDataSize(0) / 2;
            for (u32 i = 0; i < n; i++) SetSoundParam(i, t[i]);
            rd.clear();
        } else {
            gSoundData.mask1 = 0;
            gSoundData.mask2 = 0;
            gSoundData.recs = 0;
        }
        freeFile(bin);
    }
    FileReader* sdat = openFile(soundFileNames + 20);
    sdat->waitLoaded();
    SoundSysInit();
    gSoundData.buf = Main_Alloc(0x8000);
    gSoundData.heap.create(gSoundData.buf, 0x8000);
    gSoundArchive.open(sdat->getData());
    gSoundData.mgr.init(&gSoundArchive, 0, 0);
    gSoundData.mgr.loadGroup(0, &gSoundData.heap);
    gSoundData.snd.setup(&gSoundData.heap);
    freeFile(sdat);
    loadStreamFiles(0);
}

void SoundData::setPause(int p) {
    for (int i = 0; i < 2; i++) {
        Player* pl = Player::get(i);
        if (pl->isValid()) {
            pl->pause(p);
            gSlots[i + (pl->id - 490) * 2].f0 = p;
        }
    }
}

void SoundData::update() {
    SoundSysUpdate();
    for (int i = 0; i < 8; i++) ensureLoaded(490 + i);
    int j, ch;
    for (ch = 1; ch >= 0; ch--) {
        if (!Player::get(ch)->isValid()) {
            for (j = 1; j < 8; j++) freeSlotData(j, ch);
        }
    }
    if (gSoundData.flags & 1) {
        if (!CheckFlag(11)) {
            SetFlagA(0, 0);
            setPause(0);
            gSoundData.flags &= 0xfe;
        }
    }
    if (gSoundData.counter) {
        gSoundData.counter--;
        if (!(gSoundData.counter & 0xff)) {
            if (IS_STREAM(gSoundData.cur)) {
                setPause(0);
                return;
            }
            Sound* s = getSound(gSoundData.cur);
            if (s) s->pause(0);
        }
    }
}

extern "C" void func_0208d260(u32 id);
void SoundData::play(u32 id) {
    int seq;
    int prio = -1;
    if (id >= 501) {
        seq = id - 301;
    } else if (id >= 400 && id <= 499) {
        func_0208d260(id);
        return;
    } else if (id >= 201) {
        seq = id - 201;
        prio = 0;
    } else {
        seq = id - 1;
        if (id == 15) {
            gSoundData.counter = 108;
            if (IS_STREAM(gSoundData.cur)) {
                setPause(1);
            } else {
                Sound* s = getSound(gSoundData.cur);
                if (s) s->pause(1);
            }
        }
    }
    if (gSoundData.mask1) {
        u8 b = gSoundData.mask1[seq / 8];
        if (b & (u8)(1 << (seq % 8))) {
            if (getSound(id)) return;
        }
    }
    Sound* s = gSoundData.snd.startSeqArc(-1, -1, prio, 0, seq);
    if (s) {
        if (s->isValid()) s->id = id;
    }
}

// rom: 0x0208d260 SoundData::startBgm
extern "C" void func_0208d260(u32 id)
{
    if (id < 490) {
        int seq = id - 400;
        bool mute = false;
        if (gSoundData.mask2 && gSoundData.cur < 490) {
            u8 b = gSoundData.mask2[seq / 8];
            if (b & (u8)(1 << (seq % 8)))
                mute = true;
        }
        ((void (*)(DataManager*, int, ExpHeap*))_ZN11DataManager12loadSequenceEPiS0_)(&gSoundData.mgr, seq, &gSoundData.heap);
        Sound* s = ((Sound* (*)(SndPlayer*, int, int))_ZN11DataManager8startSeqEii)(&gSoundData.snd, 0, seq);
        if (!s)
            return;
        if (!s->isValid())
            return;
        s->id = id;
        if (mute) {
            SetFlagA(0, 1);
            gSoundData.flags |= 1;
        }
        if (((int (*)(Sound*))getPlayerNo)(s) == 0)
            gSoundData.cur = id;
        return;
    }
    u16 n = id - 490;
    SoundData::loadStreamFiles(n);
    while (!SoundData::ensureLoaded(id))
        OS_YieldThread();
    if (!gSoundData.recs[n * 2].stereo) {
        Player* p = ((Player* (*)(int))_Z9getStreami)(0);
        ((void (*)(Player*))_ZN8SndVoice5closeEv)(p);
        ((void (*)(Player*))_ZN8FadeBase5resetEv)(p);
        u16 idx = n * 2;
        if (!((bool (*)(Player*, u8, void*, int, u32, u32, u32, u16, u32, int))_ZN8SndVoice4openEiiiiiiiii)(
                p, gSoundData.recs[idx].f, ((Slot*)gSoundData.slots)[idx].data, 1, gSoundData.recs[idx].a,
                gSoundData.recs[idx].b, gSoundData.recs[idx].c, gSoundData.recs[idx].e, gSoundData.recs[idx].d, 0x40))
            return;
        p->id = id;
        gSoundData.cur = id;
        ((Slot*)gSoundData.slots)[idx].f0 = 0;
        return;
    }
    int ok[2];
    for (u16 i = 0; i < 2; i++) {
        Player* p = ((Player* (*)(int))_Z9getStreami)(i);
        ((void (*)(Player*))_ZN8SndVoice5closeEv)(p);
        ((void (*)(Player*))_ZN8FadeBase5resetEv)(p);
        u16 idx = i + n * 2;
        StreamRec* r = &gSoundData.recs[idx];
        ok[i] = ((bool (*)(Player*, u8, void*, int, u32, u32, u32, u16, u32, int))_ZN8SndVoice4openEiiiiiiiii)(
            p, r->f, ((Slot*)gSoundData.slots)[idx].data, 1, r->a, r->b, r->c, r->e, r->d, i * 127);
        p->id = id;
        ((Slot*)gSoundData.slots)[idx].f0 = 0;
    }
    if (ok[0] && ok[1])
        gSoundData.cur = id;
}

void SoundData::stop(u32 id) {
    if (IS_STREAM(id)) {
        for (int i = 0; i < 2; i++) Player::get(i)->fadeOut(0, 0);
        gSoundData.cur = 0;
    } else {
        Sound* s = getSound(id);
        if (!s) return;
        if (s->getPlayerNo() == 0) gSoundData.cur = 0;
        s->fadeOut(0, 0);
    }
}

void SoundData::stopAll() {
    Sound_0208c630();
    gSoundData.cur = 0;
}

void SoundData::nop1() {}
void SoundData::nop2() {}

void Sound_pauseAll(int on);
void SoundData::pauseAll() {
    Sound_pauseAll(1);
    setPause(1);
}

void SoundData::resumeAll() {
    SoundSysPause(0);
    setPause(0);
}

void SoundData::playBgm(u32 id) {
    if (isBgmId(id)) fadeIn(id, 0);
    else play(id);
}

void SoundData::fadeOut(u32 id, int frames) {
    u16 f = frames << 4;
    if (IS_STREAM(id)) {
        for (int i = 0; i < 2; i++) Player::get(i)->fadeOut(f, 1);
    } else {
        Sound* s = getSound(id);
        if (s) s->fadeOut(f, 1);
    }
}

void SoundData::fadeIn(u32 id, int frames) {
    u16 f = frames << 4;
    if (IS_STREAM(id)) {
        int n = id - 490;
        int again = 1;
        for (int i = 0; i < 2; i++) {
            u16 idx = i + n * 2;
            Player* p = Player::get(i);
            if (id == p->id) {
                p->fadeTo(gSoundData.recs[idx].e, f);
                p->pause(0);
                again = 0;
            }
        }
        if (again) play(id);
    } else {
        Sound* s = getSound(id);
        if (s) {
            s->fadeTo(127, f);
            s->pause(0);
        } else {
            play(id);
        }
    }
}

void SoundData::setParam(u32 id, int v) {
    if (IS_STREAM(id)) return;
    Sound* s = getSound(id);
    if (!s) return;
    s->setParam(v);
}
