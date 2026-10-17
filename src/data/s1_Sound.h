#pragma once
// Slice s1: sound engine globals (0x02171e74.. region) and their wrappers.
#include "s1_Fade.h"

// Cls_0211b078 (owned by another slice: 0x020904b0..0x02090550): FadeBase + 8 bytes, size 0x20.
struct Stream : FadeBase {
    u8 pad[8];
    Stream();
    virtual ~Stream();
    virtual bool isActive();          // 0x02090550
    virtual void setVolume(int v);
    virtual void setPan(int v);
    virtual void stop();
    virtual void pause(int on);
    void setIndex(int i);             // 0x02090510: byte @+0x1e
    void release();                   // 0x02090518
};
struct Cell12 { u8 raw[12]; };        // 0x02171eb4[16], fed to 0x020bf388

extern Stream g_streams[2];           // 0x02171e74
extern Cell12 g_cells[16];            // 0x02171eb4
extern VoicePool g_voices;            // 0x02171f74

void Sound_init();                    // 0x208c528
void Sound_update();                  // 0x208c554
void Sound_pauseAll(int on);          // 0x208c5f0
void Sound_0208c630();                // 0x208c630
Voice* allocVoice();                  // 0x208c63c
void freeVoice(Voice* v);             // 0x208c650
Voice* findVoice(void* tag);          // 0x208c668
Stream* getStream(int i);             // 0x208c680
