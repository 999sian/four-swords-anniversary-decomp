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
asm void SoundData::startBgm(u32 id)
{
    stmfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, lr}
    sub sp, sp, #0x20
    ldr r1, =0x1ea
    mov r10, r0
    cmp r10, r1
    ldr r4, =REGW(0x02176238, 0x02176218, 0x021762f8)
    bhs _L208d34c
    ldr r0, [r4, #0x18]
    sub r5, r10, #0x190
    cmp r0, #0
    mov r6, #0
    beq _L208d2c8
    ldrh r2, [r4, #4]
    cmp r2, r1
    bhs _L208d2c8
    mov r3, r5, lsr #0x1f
    mov r1, r5, asr #2
    rsb r2, r3, r5, lsl #29
    add r1, r5, r1, lsr #29
    add r2, r3, r2, ror #29
    mov r3, #1
    mov r2, r3, lsl r2
    ldrb r1, [r0, r1, asr #3]
    and r0, r2, #0xff
    tst r1, r0
    movne r6, r3
_L208d2c8:
    ldr r0, =REGW(0x02176244, 0x02176224, 0x02176304)
    ldr r2, =REGW(0x02176240, 0x02176220, 0x02176300)
    mov r1, r5
    bl _ZN11DataManager12loadSequenceEPiS0_
    mov r7, #0
    ldr r0, =REGW(0x02176239, 0x02176219, 0x021762f9)
    mov r1, r7
    mov r2, r5
    bl _ZN11DataManager8startSeqEii
    movs r5, r0
    addeq sp, sp, #0x20
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    ldr r1, [r0]
    ldr r1, [r1, #8]
    blx r1
    cmp r0, #0
    addeq sp, sp, #0x20
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    str r10, [r5, #4]
    cmp r6, #0
    beq _L208d334
    mov r0, r7
    mov r1, #1
    bl NNS_Snd_unknown_020bf8fc
    ldrb r0, [r4]
    orr r0, r0, #1
    strb r0, [r4]
_L208d334:
    mov r0, r5
    bl getPlayerNo
    cmp r0, #0
    add sp, sp, #0x20
    streqh r10, [r4, #4]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L208d34c:
    sub r0, r1, #0x3d4
    add r0, r10, r0
    mov r0, r0, lsl #0x10
    mov r5, r0, lsr #0x10
    mov r0, r5
    bl _ZN9SoundData15loadStreamFilesEt
    mov r0, r10
    bl _ZN9SoundData12ensureLoadedEi
    cmp r0, #0
    bne _L208d388
_L208d374:
    bl OS_YieldThread
    mov r0, r10
    bl _ZN9SoundData12ensureLoadedEi
    cmp r0, #0
    beq _L208d374
_L208d388:
    ldr r0, [r4, #0x1c]
    mov sb, r5, lsl #1
    mov r7, #0x30
    mla r0, sb, r7, r0
    ldrb r0, [r0, #0x12]
    cmp r0, #0
    bne _L208d444
    mov r0, #0
    bl _Z9getStreami
    mov r5, r0
    bl _ZN8SndVoice5closeEv
    mov r0, r5
    bl _ZN8FadeBase5resetEv
    mov r0, sb, lsl #0x10
    mov r6, r0, lsr #0x10
    mul r3, r6, r7
    ldr r2, [r4, #0x1c]
    mov r1, #0x40
    ldr r0, [r2, r3]
    add r8, r2, r3
    str r0, [sp]
    ldr r2, [r8, #4]
    ldr r7, =REGW(0x021762b8, 0x02176298, 0x02176378)
    str r2, [sp, #4]
    ldr r2, [r8, #8]
    mov r0, r5
    str r2, [sp, #8]
    ldrh r2, [r8, #0x10]
    mov r3, #1
    str r2, [sp, #0xc]
    ldr r2, [r8, #0xc]
    str r2, [sp, #0x10]
    str r1, [sp, #0x14]
    ldrb r1, [r8, #0x13]
    ldr r2, [r7, r6, lsl #3]
    bl _ZN8SndVoice4openEiiiiiiiii
    cmp r0, #0
    addeq sp, sp, #0x20
    ldmeqfd sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
    str r10, [r5, #4]
    strh r10, [r4, #4]
    add r1, r7, r6, lsl #3
    ldr r0, [r1, #4]
    add sp, sp, #0x20
    bic r0, r0, #0xff
    str r0, [r1, #4]
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
_L208d444:
    ldr r5, =REGW(0x021762b8, 0x02176298, 0x02176378)
    mov r7, #0
    add r11, sp, #0x18
_L208d450:
    mov r0, r7
    bl _Z9getStreami
    mov r6, r0
    bl _ZN8SndVoice5closeEv
    mov r0, r6
    bl _ZN8FadeBase5resetEv
    add r0, r7, sb
    mov r0, r0, lsl #0x10
    mov r8, r0, lsr #0x10
    mov r0, #0x30
    mul r0, r8, r0
    ldr r2, [r4, #0x1c]
    add r1, r2, r0
    ldr r0, [r2, r0]
    rsb r2, r7, r7, lsl #7
    str r0, [sp]
    ldr r3, [r1, #4]
    mov r0, r6
    str r3, [sp, #4]
    ldr ip, [r1, #8]
    mov r3, #1
    str ip, [sp, #8]
    ldrh ip, [r1, #0x10]
    str ip, [sp, #0xc]
    ldr ip, [r1, #0xc]
    str ip, [sp, #0x10]
    str r2, [sp, #0x14]
    ldrb r1, [r1, #0x13]
    ldr r2, [r5, r8, lsl #3]
    bl _ZN8SndVoice4openEiiiiiiiii
    str r0, [r11, r7, lsl #2]
    add r0, r7, #1
    mov r0, r0, lsl #0x10
    mov r7, r0, lsr #0x10
    str r10, [r6, #4]
    add r2, r5, r8, lsl #3
    ldr r1, [r2, #4]
    cmp r7, #2
    bic r1, r1, #0xff
    str r1, [r2, #4]
    blo _L208d450
    ldr r1, [sp, #0x18]
    ldr r0, =REGW(0x02176238, 0x02176218, 0x021762f8)
    cmp r1, #0
    ldrne r1, [sp, #0x1c]
    cmpne r1, #0
    strneh r10, [r0, #4]
    add sp, sp, #0x20
    ldmia sp!, {r3, r4, r5, r6, r7, r8, sb, r10, r11, pc}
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
