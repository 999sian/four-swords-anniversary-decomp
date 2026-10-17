#pragma once
// Slice s1 (0x0208bcc4..0x0208ca28): sound fader/voice classes.
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;

union Half { u16 u; s16 s; u8 b[2]; };   // ramp fields are cleared bytewise in reset()

// Cls_0211ab5c: abstract voice with two 8.8 ramps (volume @+8, pan @+16). Size 0x18.
struct FadeBase {
    virtual ~FadeBase();                   // vf00/vf01  (0x208becc / 0x208bed0), D2 at 0x208bee4
    virtual bool isActive() { return false; }   // vf02  (0x208bee8)
    virtual void setVolume(int v) = 0;     // vf03 (called by tick with clamped 0..127)
    virtual void setPan(int v) = 0;        // vf04
    virtual void stop() = 0;               // vf05
    virtual void pause(int on) = 0;        // vf06

    void* tag;         // +4   user tag (matched by VoicePool::find)
    Half volCount;     // +8
    Half volCur;       // +10  8.8 fixed
    Half volDelta;     // +12
    u8 volTarget;      // +14
    u8 volFlags;       // +15  bit0 running, bit1 stop at end, bit2 pause pending
    Half panCount;     // +16
    Half panCur;       // +18
    Half panDelta;     // +20
    u8 panTarget;      // +22
    u8 panFlags;       // +23  bit0 running

    FadeBase();
    void reset();                      // 0x208bef8
    u8 getVolTarget();                 // 0x208bef0
    void fadeVolume(int target, int frames);   // 0x208bf60
    void fadeOut(int frames, int stopAtEnd);   // 0x208bfe4
    void pauseFwd(int x);              // 0x208c054
    void tick();                       // 0x208c068
};

// external: Cls at 0x020bf... handle (first word: player object pointer)
struct SndPlayer { u8 pad[0x3c]; u8 no; };
struct SndHandle {
    SndPlayer* player;
    void f994(int);      // 0x020bf994
    void f9dc(int, int); // 0x020bf9dc
    void f9fc();         // 0x020bf9fc
    void f89c(int);      // 0x020bf89c
    void f8ec(int);      // 0x020bf8ec
};

// Cls_0211ab90: voice = FadeBase + handle. Size 0x1c.
struct Voice : FadeBase {
    SndHandle h;   // +0x18
    Voice();
    virtual ~Voice();
    virtual bool isActive();
    virtual void setVolume(int v);
    virtual void setPan(int v);
    virtual void stop();
    virtual void pause(int on);
    SndHandle* getHandle();     // 0x208c4d4
    int getPlayerNo();          // 0x208c4b0
    void call9fc();             // 0x208c4a0
    void call9dc(int a, int b); // 0x208c4c4
};

// 0x02171f74: 16 voices + allocation bitmask (0x1c4 bytes)
struct VoicePool {
    Voice voices[16];
    unsigned mask;      // +0x1c0
    VoicePool();
    ~VoicePool();
    void update();          // 0x208c1ec
    Voice* alloc();         // 0x208c250
    void free(Voice* v);    // 0x208c2a4
    Voice* find(void* tag); // 0x208c2e0
    void forEachPause(int x);   // 0x208c344
};
