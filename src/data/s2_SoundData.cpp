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

// Starts the sound system: reads the game's own sound tables (knife_sound.bin), opens the sound archive
// (knife_sound.sdat) with its first group on a heap of its own, and starts loading the first stream's wave files.
void SoundData::init() {
    gSoundData.cur = 0;
    gSoundData.counter = 0;
    gSoundData.flags = 0;
    CpuFill32(0, gSlots, sizeof(gSlots));
    CpuFill32(0, gFiles, sizeof(gFiles));
    {
        FileReader* binFile = openFile(SOUND_BIN_PATH);
        binFile->waitLoaded();
        DatalinkReader bin;
        if (bin.open(binFile->getData(), binFile->getSize())) {
            gSoundData.noRetriggerMask = (u8*)bin.getDataBuffer(SOUND_BIN_NO_RETRIGGER_MASK);
            gSoundData.muteBgmMask = (u8*)bin.getDataBuffer(SOUND_BIN_MUTE_BGM_MASK);
            gSoundData.streamRecs = (StreamRec*)bin.getDataBuffer(SOUND_BIN_STREAMS);
            u16* params = (u16*)bin.getDataBuffer(SOUND_BIN_PARAMS);
            u32 paramCount = bin.getDataSize(SOUND_BIN_PARAMS) / sizeof(u16);
            for (u32 i = 0; i < paramCount; i++) SetSoundParam(i, params[i]);
            bin.clear();
        } else {
            gSoundData.noRetriggerMask = 0;
            gSoundData.muteBgmMask = 0;
            gSoundData.streamRecs = 0;
        }
        freeFile(binFile);
    }
    FileReader* sdatFile = openFile(SOUND_SDAT_PATH);
    sdatFile->waitLoaded();
    SoundSysInit();
    gSoundData.buf = Main_Alloc(SOUND_HEAP_SIZE);
    gSoundData.heap.create(gSoundData.buf, SOUND_HEAP_SIZE);
    gSoundArchive.open(sdatFile->getData());
    gSoundData.mgr.init(&gSoundArchive, 0, 0);
    gSoundData.mgr.loadGroup(0, &gSoundData.heap);
    gSoundData.snd.setup(&gSoundData.heap);
    freeFile(sdatFile);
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

// Starts background music. Ids below 490 are sequences, played on player 0; from 490 on they are wave streams,
// read from their own files (waiting for them if needed) and played on one channel or, in stereo, on two.
// rom: 0x0208d260 SoundData::startBgm
extern "C" void func_0208d260(u32 id)
{
    if (id < BGM_FIRST_STREAM) {
        int seq = id - BGM_FIRST_SEQ;
        bool muteBgm = false;
        if (gSoundData.mask2 && gSoundData.cur < BGM_FIRST_STREAM) {
            u8 bits = gSoundData.mask2[seq / 8];
            if (bits & (u8)(1 << (seq % 8)))
                muteBgm = true;
        }
        Bgm_LoadSequence(&gSoundData.mgr, seq, &gSoundData.heap);
        Sound* sound = Bgm_StartSequence(&gSoundData.snd, 0, seq);
        if (!sound)
            return;
        if (!sound->isValid())
            return;
        sound->id = id;
        if (muteBgm) {
            SetFlagA(0, 1);
            gSoundData.flags |= SOUND_FLAG_BGM_MUTED;   // SoundData::update undoes it
        }
        if (Sound_GetPlayerNo(sound) == 0)
            gSoundData.cur = id;
        return;
    }
    u16 streamNo = id - BGM_FIRST_STREAM;
    SoundData::loadStreamFiles(streamNo);
    while (!SoundData::ensureLoaded(id))
        OS_YieldThread();
    // Every stream has two records and slots, one per channel; mono uses the first.
    if (!gSoundData.recs[streamNo * 2].stereo) {
        Player* stream = Stream_Get(0);
        Stream_Close(stream);
        Stream_ResetFade(stream);
        u16 idx = streamNo * 2;
        if (!Stream_Open(stream, gSoundData.recs[idx].format, ((Slot*)gSoundData.slots)[idx].data, 1,
                gSoundData.recs[idx].loopStart, gSoundData.recs[idx].samples, gSoundData.recs[idx].sampleRate,
                gSoundData.recs[idx].volume, gSoundData.recs[idx].speed, PAN_CENTER))
            return;
        stream->id = id;
        gSoundData.cur = id;
        ((Slot*)gSoundData.slots)[idx].f0 = 0;          // playing
        return;
    }
    int opened[2];
    for (u16 channel = 0; channel < 2; channel++) {
        Player* stream = Stream_Get(channel);
        Stream_Close(stream);
        Stream_ResetFade(stream);
        u16 idx = channel + streamNo * 2;
        StreamRec* rec = &gSoundData.recs[idx];
        opened[channel] = Stream_Open(stream, rec->format, ((Slot*)gSoundData.slots)[idx].data, 1, rec->loopStart,
            rec->samples, rec->sampleRate, rec->volume, rec->speed, channel * PAN_RIGHT);
        stream->id = id;
        ((Slot*)gSoundData.slots)[idx].f0 = 0;
    }
    if (opened[0] && opened[1])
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
