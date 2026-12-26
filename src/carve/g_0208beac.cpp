#include "../region.h"


// ROM layout: FadeBase is 0x18 bytes; a Voice adds its sound-player handle.
// These declarations preserve the seven virtual slots without emitting a vtable.
union RampHalf { unsigned short value; unsigned char byte[2]; };
struct FadeStorage {
    void* vptr;
    void* tag;
    RampHalf volCount, volCur, volDelta;
    unsigned char volTarget, volFlags;
    RampHalf panCount, panCur, panDelta;
    unsigned char panTarget, panFlags;
};
struct FadeView {
    virtual void destructor0();
    virtual void destructor1();
    virtual bool isActive();
    virtual void setVolume(int);
    virtual void setPan(int);
    virtual void stop();
    virtual void pause(int);
    void* tag;
    unsigned short volCount, volCur;
    short volDelta;
    unsigned char volTarget, volFlags;
    unsigned short panCount, panCur;
    short panDelta;
    unsigned char panTarget, panFlags;
};
struct VoiceView : FadeView { void* player; };
struct PoolView { VoiceView voices[16]; unsigned int mask; };
typedef void* (*VoiceCtor)(void*);
typedef void* (*VoiceDtor)(void*);
extern "C" void NNS_Snd_unknown_020bf9fc(void*, int);
extern "C" void NNS_Snd_unknown_020bf9dc(void*,int,int);
extern "C" void NNS_Snd_unknown_020bf994(void*,int);
extern "C" void NNS_Snd_unknown_020bf89c(void*,int);
extern "C" void NNS_Snd_unknown_020bf8ec(void*,int);
extern "C" void* _ZN5VoiceC2Ev(void*);
extern "C" void* _ZN8FadeBaseD0Ev(void*);
extern "C" void _ZN8FadeBase4tickEv(void* object);
extern "C" void _ZN8FadeBase8pauseFwdEi(FadeView* self, int on);
extern "C" void call9dc(void* self, int a, int b);

extern "C" void _ZdaPv(void*);
extern "C" void a5_alloc(...);
extern "C" void func_0200c7b8(void*,unsigned int,unsigned int,VoiceCtor,VoiceDtor);
extern "C" void func_0200c868(void*,unsigned int,unsigned int,VoiceDtor);
extern "C" void* NNS_Snd_unknown_020c09d8(void*, unsigned int);
extern "C" void _ZN7ResBaseC2Ev(void*);
extern "C" void _ZN7ResBaseD2Ev(void*);
extern "C" void func_020c050c(void*, const void*);
extern "C" void _ZN8FadeBase5resetEv(void* object);
#define EXTERN_C_DECL extern "C"
extern "C" void* data_0211ab64[];
extern "C" void* data_0211ab88[];
extern "C" void* data_0211ab98[];

extern "C" {
// rom: 0x0208beac _ZN8FadeBaseC2Ev
void* _ZN8FadeBaseC2Ev(void* self)
{
    *(void***)self = data_0211ab64;
    _ZN8FadeBase5resetEv(self);
    return self;
}
// rom: 0x0208becc _ZN8FadeBaseD1Ev
void _ZN8FadeBaseD1Ev(void)
{ }
// rom: 0x0208bed0 _ZN5VoiceD1Ev
void* _ZN5VoiceD1Ev(void* self)
{
    _ZdaPv(self);
    return self;
}
// rom: 0x0208bee4 _ZN8FadeBaseD2Ev
#pragma dont_inline on
void _ZN8FadeBaseD2Ev(void*)
{ }
#pragma dont_inline reset
// rom: 0x0208bee8 _ZN8FadeBase8isActiveEv
int _ZN8FadeBase8isActiveEv(void)
{ return 0; }
// rom: 0x0208bef0 _ZN8FadeBase12getVolTargetEv
unsigned int _ZN8FadeBase12getVolTargetEv(const void* self)
{ return *(const unsigned char*)((const char*)self + 14); }
// rom: 0x0208bef8 _ZN8FadeBase5resetEv
void _ZN8FadeBase5resetEv(void* object)
{
    FadeStorage* self = (FadeStorage*)object;
    self->tag = 0;
    self->volCur.byte[1] = self->volCur.byte[0] = 0;
    self->panCur.byte[1] = self->panCur.byte[0] = 0;
    self->volCount.byte[1] = self->volCount.byte[0] = 0;
    self->volDelta.byte[1] = self->volDelta.byte[0] = 0;
    self->volFlags = 0;
    self->panCount.byte[1] = self->panCount.byte[0] = 0;
    self->panDelta.byte[1] = self->panDelta.byte[0] = 0;
    self->panFlags = 0;
    self->volCur.value = 0x7f00;
    self->volTarget = 127;
    self->panCur.value = 0x4000;
    self->panTarget = 64;
}
// rom: 0x0208bf60 _ZN8FadeBase10fadeVolumeEii
void _ZN8FadeBase10fadeVolumeEii(FadeView* self, int target, int frames)
{
    if (self->volFlags & 4) self->pause(0);
    if (frames <= 0) {
        self->setVolume(target);
        self->volFlags &= ~1;
        return;
    }
    self->volCount = frames;
    self->volDelta = ((target - self->volTarget) * 256) / frames;
    self->volTarget = target;
    self->volFlags = 1;
}
// rom: 0x0208bfe4 _ZN8FadeBase7fadeOutEii
void _ZN8FadeBase7fadeOutEii(FadeView* self, int frames, int pauseOnCompletion)
{
    // Positive-duration flags use the ROM byte at+0x17, separate from volFlags at+0x0f.
    _ZN8FadeBase10fadeVolumeEii(self, 0, frames);
    if (frames > 0)
    {
        unsigned int flags = self->panFlags;
        if (pauseOnCompletion)
            self->panFlags = flags | 4;
        else
            self->panFlags = flags | 2;
    }
    else
    {
        if (pauseOnCompletion)
            self->pause(1);
        else
            self->stop();
    }
}
// rom: 0x0208c054 _ZN8FadeBase8pauseFwdEi
void _ZN8FadeBase8pauseFwdEi(FadeView* self, int on)
{
    self->pause(on);
}
// rom: 0x0208c068 _ZN8FadeBase4tickEv
void _ZN8FadeBase4tickEv(void* object)
{
    FadeView* self=(FadeView*)object;
    if(self->volFlags&1) {
        --*(volatile unsigned short*)&self->volCount;
        if(*(volatile unsigned short*)&self->volCount==0) {
            self->volFlags&=~1;
            self->volCur=self->volTarget*256;
            if(self->volFlags&4) self->pause(1);
            if(self->volFlags&2) self->stop();
        } else self->volCur=(short)self->volCur+self->volDelta;
        int volume=(short)self->volCur>>8;
        if(volume<0) volume=0;
        else if(volume>127) volume=127;
        self->setVolume(volume);
    }
    if(!(self->panFlags&1)) return;
    --*(volatile unsigned short*)&self->panCount;
    if(*(volatile unsigned short*)&self->panCount==0) {
        self->panFlags&=~1;
        self->panCur=self->panTarget*256;
    } else self->panCur=(short)self->panCur+self->panDelta;
    int pan=(short)self->panCur>>8;
    if(pan<0)pan=0;
    else if(pan>127)pan=127;
    self->setPan(pan);
}
// rom: 0x0208c188 _ZN9VoicePoolC2Ev
void* _ZN9VoicePoolC2Ev(PoolView* self)
{
    func_0200c7b8(self, 16, 28, _ZN5VoiceC2Ev, _ZN8FadeBaseD0Ev);
    self->mask = 0;
    return self;
}
// rom: 0x0208c1c8 _ZN9VoicePoolD1Ev
void* _ZN9VoicePoolD1Ev(PoolView* self)
{
    func_0200c868(self, 16, 28, _ZN8FadeBaseD0Ev);
    return self;
}
// rom: 0x0208c1ec _ZN9VoicePool6updateEv
void _ZN9VoicePool6updateEv(PoolView* self)
{
    for (int i = 0; i < 16; ++i) {
     if (self->mask & (1u << i)) {
      FadeView* voice = (FadeView*)&self->voices[i];
      if (!voice->isActive()) self->mask &= ~(1u << i);
      else _ZN8FadeBase4tickEv(voice);
     }
    }
}
// rom: 0x0208c250 _ZN9VoicePool5allocEv
void* _ZN9VoicePool5allocEv(PoolView* self)
{
    for (int i = 0; i < 16; ++i) {
        if (!(self->mask & (1u << i))) {
            void* voice = &self->voices[i];
            self->mask |= 1u << i;
            _ZN8FadeBase5resetEv(voice);
            return voice;
        }
    }
    return 0;
}
// rom: 0x0208c2a4 _ZN9VoicePool4freeEP5Voice
void _ZN9VoicePool4freeEP5Voice(PoolView* self, void* voice)
{
    for (int i = 0; i < 16; ++i) {
        if (&self->voices[i] == voice) {
            self->mask &= ~(1u << i);
            return;
        }
    }
}
// rom: 0x0208c2e0 _ZN9VoicePool4findEPv
void* _ZN9VoicePool4findEPv(PoolView* self, void* tag)
{
    for (int i = 0; i < 16; ++i) {
         if (self->mask & (1u << i)) {
          FadeView* voice = (FadeView*)&self->voices[i];
          if (voice->isActive() && tag == voice->tag) return voice;
         }
        }
        return 0;
}
// rom: 0x0208c344 _ZN9VoicePool12forEachPauseEi
void _ZN9VoicePool12forEachPauseEi(PoolView* self, int on)
{
    for (int i = 0; i < 16; ++i) {
     if (self->mask & (1u << i)) {
      FadeView* voice = (FadeView*)&self->voices[i];
      if (voice->isActive()) _ZN8FadeBase8pauseFwdEi(voice, on);
     }
    }
}
// rom: 0x0208c3a0 _ZN11DataManagerC1Ev
void _ZN11DataManagerC1Ev(void* self)
{ *(unsigned int*)((char*)self + 0) = 0; }
// rom: 0x0208c3ac _ZN10HeapHolderD1Ev
void _ZN10HeapHolderD1Ev(void)
{ }
// rom: 0x0208c3b0 create
bool create(void* self, void* memory, unsigned int size)
{
    void* heap = NNS_Snd_unknown_020c09d8(memory, size);
    *(void**)self = heap;
    return heap != 0;
}
// rom: 0x0208c3d8 _ZN8ResBlockC2Ev
void* _ZN8ResBlockC2Ev(void* self)
{
    _ZN7ResBaseC2Ev(self);
    *(void***)self = data_0211ab88;
    return self;
}
// rom: 0x0208c3f8 _ZN8ResBlockD1Ev
void* _ZN8ResBlockD1Ev(void* self)
{
    _ZN7ResBaseD2Ev(self);
    return self;
}
// rom: 0x0208c40c _ZN8ResBlockD0Ev
void* _ZN8ResBlockD0Ev(void* self)
{
    _ZN7ResBaseD2Ev(self);
    _ZdaPv(self);
    return self;
}
// rom: 0x0208c428 initBlock
bool initBlock(void* self, const void* sdat)
{
    // Initialize the embedded NNS sound archive from its SDAT buffer.
    func_020c050c((char*)self + 4, sdat);
    return true;
}
// rom: 0x0208c43c _ZN5VoiceC2Ev
void* _ZN5VoiceC2Ev(void* self)
{
    _ZN8FadeBaseC2Ev(self);
    *(void***)self = data_0211ab98;
    return self;
}
// rom: 0x0208c45c _ZN8FadeBaseD0Ev
void* _ZN8FadeBaseD0Ev(void* self)
{
    _ZN8FadeBaseD2Ev(self);
    return self;
}
// rom: 0x0208c470 _ZN5VoiceD0Ev
void* _ZN5VoiceD0Ev(void* self)
{
    _ZN8FadeBaseD2Ev(self);
    _ZdaPv(self);
    return self;
}
// rom: 0x0208c48c _ZN5Voice8isActiveEv
int _ZN5Voice8isActiveEv(const void* self)
{ return *(const unsigned int*)((const char*)self + 24) != 0; }
// rom: 0x0208c4a0 call9fc
void call9fc(void* self, int tempoRatio)
{
    NNS_Snd_unknown_020bf9fc((char*)self + 24, tempoRatio);
}
// rom: 0x0208c4b0 getPlayerNo
int getPlayerNo(const void* self)
{
    // Voice::h is at +0x18; SndPlayer::no is the byte at +0x3c.
    const unsigned char* player = *(const unsigned char* const*)((const char*)self + 24);
    return !player ? -1 : player[0x3c];
}
// rom: 0x0208c4c4 call9dc
void call9dc(void* self, int a, int b)
{
    NNS_Snd_unknown_020bf9dc((char*)self + 24, a, b);
}
// rom: 0x0208c4d4 getHandle
unsigned int getHandle(unsigned int value)
{ return value + 0x18; }
// rom: 0x0208c4dc _ZN5Voice7call9fcEv
void _ZN5Voice7call9fcEv(void* self, int volume)
{
    NNS_Snd_unknown_020bf994((char*)self + 24, volume);
}
// rom: 0x0208c4ec _ZN5Voice6setPanEi
void _ZN5Voice6setPanEi(void* self, int pan)
{
    call9dc(self, 0xffff, pan);
}
// rom: 0x0208c504 _ZN5Voice4stopEv
void _ZN5Voice4stopEv(void* self)
{
    NNS_Snd_unknown_020bf89c((char*)self + 24, 0);
}
// rom: 0x0208c518 _ZN5Voice7call9dcEii
void _ZN5Voice7call9dcEii(void* self, int a, int b)
{
    NNS_Snd_unknown_020bf8ec((char*)self + 24, a);
}
}
