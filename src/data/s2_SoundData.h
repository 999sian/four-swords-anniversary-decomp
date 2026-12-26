#pragma once
// Game-side sound manager (0x0208ca28..0x0208d7c8): plays SDAT sequences (ids <490), streams (ids 490..499, two
// mono streams = stereo pair, one Player each) and loads per-stream wave files listed in knife_sound.bin.
// Cross-slice types (Sound, Player, DataManager, SndPlayer, ...) are only declared here, see docs/decomp/data_s2.md.
#include "DatalinkReader.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;

// The game's allocations go straight to the main heap (s3_File.cpp): `new` and the frees in this unit call these.
void* Main_Alloc(u32 size);   // 0x0208e148
void  Main_Free(void* p);     // 0x0208e188

// Intrusive circular-list node (vtable, next, prev); base of FileReader.
struct QNode {
    virtual ~QNode();
    QNode* next; // +4
    QNode* prev; // +8
};

// Async file read request (0xa0 bytes, ctor 0x0208c6b4); queued to the loader thread by SoundData::openFile.
struct FileReader : QNode {
    FileReader(const char* path);
    static void* operator new(unsigned long size) { return Main_Alloc(size); }
    void waitLoaded(); // 0x0208c784: spin on isLoaded() with taskYield() (0x0208ca28, s1_Yield.cpp)
    void* getData();   // 0x0208c76c  (+0x54)
    u32 getSize();     // 0x0208c774  (+0x58)
    bool isLoaded();   // 0x0208c77c  (+0x9c)
    u8 pad[0xa0 - 0xc];
};

struct FileQueue { // bss 0x02172138
    u8 pad0[0x10];
    QNode sentinel; // +0x10 (circular list head node)
    u8 wake[0xc];   // +0x1c thread queue woken when the list becomes non-empty
    u8 lock[4];     // +0x28
};
extern FileQueue gFileQueue;
void EnterLock(void* lock);        // 0x020181f0
void LeaveLock(void* lock);        // 0x02018240
void WakeThreads(void* q, int n);  // 0x02019f3c
void Yield();                      // 0x02017b84
void CpuFill32(u32 value, void* dst, u32 size); // 0x02015b10
void SetSoundParam(int idx, u32 value);          // 0x020bf800 (u16 table from knife_sound.bin entry 0)
void SetFlagA(int a, int b);       // 0x020bf8fc
int  CheckFlag(int n);             // 0x020bf97c
void Sound_0208c630();             // 0x0208c630: ldr ip,=0x020bf25c; bx ip (s1_Sound.cpp)

// Playing sound object (NNS handle wrapper, pool at 0x02171f74). Player (stream, 2 objects at 0x02171e74) derives.
struct Sound {
    virtual ~Sound();
    virtual bool isValid();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void vPause(int p);   // vtable +0x18
    u32 id;                       // +4
    void pause(int p);                  // 0x0208c054: calls vPause
    void fadeTo(int vol, int frames);   // 0x0208bf60: ramp volume to vol over frames (frames<=0: immediate)
    void fadeOut(int frames, int stop); // 0x0208bfe4: fadeTo(0, frames), then (stop) stop the sound
    void reset();                       // 0x0208bef8
    int  getPlayerNo();                 // 0x0208c4b0: -1 if no handle else handle+0x3c
    void setParam(int v);               // 0x0208c4a0
};
struct Player : Sound {
    static Player* get(int i);          // 0x0208c680
    void stop();                        // 0x02090518
    bool start(u8 a, void* data, int b, u32 c, u32 d, u32 e, u16 f, u32 g, int pan); // 0x02090578
};
Sound* getSound(int id);                // 0x0208c668

struct ExpHeap { // NNS_FndExpHeap handle
    u32 h;
    bool create(void* buf, u32 size); // 0x0208c3b0
};
struct SndPlayer { // 1-byte stateless wrapper over NNS_SndArcPlayer*
    void setup(ExpHeap* heap);                                                      // 0x0208bd24
    Sound* startSeqArc(int playerNo, int bankNo, int prio, int seqArcNo, int index); // 0x0208bd34
    Sound* startSeq(int unused, int index);                                     // 0x0208bda8
};
struct DataManager {
    void* archive;
    void init(void* arc, int a, int b);      // 0x0208bdf8
    void loadGroup(int no, ExpHeap* heap);       // 0x0208be04
    void loadSequence(int no, ExpHeap* heap);    // 0x0208be58
};
struct SoundArchive {
    bool open(void* sdat);                   // 0x0208c428
    u8 body[0x10];
};
void SoundSysUpdate();                       // 0x0208c554
void SoundSysInit();                         // 0x0208c528
void SoundSysPause(int p);                   // 0x0208c5f0
bool isBgmId(u32 id);                        // 0x0208d8a4 (other slice)

struct StreamRec { // 0x30 bytes each, two per stream id (index = 2*(id-490)+channel); table = knife_sound.bin entry 3
    // The arguments of NNS_SndWaveOutStart. The one-letter names are the old ones.
    union { u32 a; u32 loopStart; };   // +0x00 in samples
    union { u32 b; u32 samples; };     // +0x04
    union { u32 c; u32 sampleRate; };  // +0x08
    union { u32 d; u32 speed; };       // +0x0c
    union { u16 e; u16 volume; };      // +0x10      default volume
    u8 stereo;      // +0x12
    union { u8 f; u8 format; };        // +0x13
    u8 present;     // +0x14      wave file exists
    char path[27];  // +0x15
};
struct Slot { // 8 bytes per (id,channel): loaded wave data + state
    void* data;
    int f0 : 8; // 1 = data loaded/paused, 0 = playing
    int f1 : 8;
};

struct SoundData { // bss 0x02176238
    u8 flags;        // +0   bit0: BGM stream muted, waiting for CheckFlag(11)
    SndPlayer snd;   // +1
    u8 counter;      // +2   frames left of the sound-15 (jingle) pause
    u16 cur;         // +4   currently playing BGM id
    ExpHeap heap;    // +8
    DataManager mgr; // +0xc
    void* buf;       // +0x10 0x8000 heap memory
    union { u8* mask1; u8* noRetriggerMask; };  // +0x14 bit per seq (id-1 etc.): do not retrigger while playing
    union { u8* mask2; u8* muteBgmMask; };      // +0x18 bit per BGM (id-400): mute other BGM
    union { StreamRec* recs; StreamRec* streamRecs; }; // +0x1c
    u8 unk[0x20];
    FileReader* files[16]; // +0x40 pending wave-file reads, [2*(id-490)+ch]
    Slot slots[16];        // +0x80

    static FileReader* openFile(const char* path);
    static void freeFile(FileReader* f);
    static void loadStreamFiles(u16 n);
    static void loadStreamFilesFor(u16 id);
    static void markStream(int id);
    static void unmarkStream(int id);
    static void setSlotData(int id, int ch, void* data);
    static void freeSlotData(int id, int ch);
    static bool ensureLoaded(int id);
    static void init();
    static void setPause(int p);
    static void update();
    static void play(u32 id);
    static void startBgm(u32 id);
    static void stop(u32 id);
    static void stopAll();
    static void nop1();
    static void nop2();
    static void pauseAll();
    static void resumeAll();
    static void playBgm(u32 id);
    static void fadeOut(u32 id, int frames);
    static void fadeIn(u32 id, int frames);
    static void setParam(u32 id, int v);
};
enum {
    BGM_FIRST_SEQ = 400,             // up to here + 89: SDAT sequences
    BGM_FIRST_STREAM = 490,          // up to here + 9: wave streams
    SOUND_FLAG_BGM_MUTED = 1,        // SoundData::flags
    PAN_CENTER = 0x40,
    PAN_RIGHT = 127,
    SOUND_HEAP_SIZE = 0x8000
};

// The entries of knife_sound.bin
enum {
    SOUND_BIN_PARAMS = 0,            // u16 per index, for SetSoundParam
    SOUND_BIN_NO_RETRIGGER_MASK = 1, // SoundData::noRetriggerMask
    SOUND_BIN_MUTE_BGM_MASK = 2,     // SoundData::muteBgmMask
    SOUND_BIN_STREAMS = 3            // SoundData::streamRecs
};

// The two names in soundFileNames
#define SOUND_BIN_PATH  soundFileNames
#define SOUND_SDAT_PATH (soundFileNames + 20)

// Typed calls to functions the .cpp only declares by linker name.
#define Bgm_LoadSequence  ((void (*)(DataManager*, int, ExpHeap*))_ZN11DataManager12loadSequenceEPiS0_)
#define Bgm_StartSequence ((Sound* (*)(SndPlayer*, int, int))_ZN11DataManager8startSeqEii)
#define Sound_GetPlayerNo ((int (*)(Sound*))getPlayerNo)
#define Stream_Get        ((Player* (*)(int))_Z9getStreami)
#define Stream_Close      ((void (*)(Player*))_ZN8SndVoice5closeEv)
#define Stream_ResetFade  ((void (*)(Player*))_ZN8FadeBase5resetEv)
// (stream, format, data, loop, loopStart, samples, sampleRate, volume, speed, pan)
#define Stream_Open       ((bool (*)(Player*, u8, void*, int, u32, u32, u32, u16, u32, int))_ZN8SndVoice4openEiiiiiiiii)

extern SoundData gSoundData;         // 0x02176238
extern FileReader* gFiles[16];       // 0x02176278 pending wave-file reads, [2*(id-490)+ch]
extern Slot gSlots[16];              // 0x021762b8
extern SoundArchive gSoundArchive;   // 0x02176338
