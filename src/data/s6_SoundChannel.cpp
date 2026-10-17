// rom: 0x020904b0 _ZN8SndVoiceC2Ev
// rom: 0x020904e0 _ZN8SndVoiceD1Ev
// rom: 0x020904f4 _ZN8SndVoiceD0Ev
// rom: 0x02090510 _ZN8SndVoice7setTypeEh
// rom: 0x02090518 _ZN8SndVoice5closeEv
// rom: 0x02090550 _ZN8SndVoice6isOpenEv
// rom: 0x02090578 _ZN8SndVoice4openEiiiiiiiii
// rom: 0x02090634 _ZN8SndVoice9setVolumeEt
// rom: 0x02090674 _ZN8SndVoice6setArgEi
// rom: 0x020906a4 _ZN8SndVoice4stopEv
// rom: 0x020906cc _ZN8SndVoice7setMuteEi
#include "s6_SoundChannel.h"

extern "C" SndVoiceBase* _ZN8FadeBaseC2Ev(SndVoiceBase*);  // SndVoiceBase ctor 0x0208beac
extern "C" SndVoiceBase* _ZN8FadeBaseD2Ev(SndVoiceBase*);  // SndVoiceBase dtor body 0x0208bee4
extern "C" void _ZdaPv(void*);            // operator delete 0x0200c748
extern "C" char _ZTV8SndVoice[];     // emitted below by the key function isOpen

// Typed C2/D1/D0 functions retain the constructor/destructor ABI and native
// return-this behavior without additional constructor/destructor copies.
// isOpen remains the key function that emits the original SndVoice vtable.
// rom: 0x020904b0 _ZN8SndVoiceC2Ev
extern "C" SndVoice* _ZN8SndVoiceC2Ev(SndVoice* self)
{
    _ZN8FadeBaseC2Ev(self);
    *(void**)self = _ZTV8SndVoice + 8;
    self->chan = 0;
    self->type = 0;
    self->muted = 0;
    return self;
}

// rom: 0x020904e0 _ZN8SndVoiceD1Ev
extern "C" SndVoice* _ZN8SndVoiceD1Ev(SndVoice* self)
{
    _ZN8FadeBaseD2Ev(self);
    return self;
}

// rom: 0x020904f4 _ZN8SndVoiceD0Ev
extern "C" SndVoice* _ZN8SndVoiceD0Ev(SndVoice* self)
{
    _ZN8FadeBaseD2Ev(self);
    _ZdaPv(self);
    return self;
}

void SndVoice::setType(unsigned char t) { type = t; }

void SndVoice::close() {
    if (!chan) return;
    SndStopChannel(chan);
    SndReleaseChannel(chan);
    SndFreeChannel(chan);
    chan = 0;
    muted = 0;
}

bool SndVoice::isOpen() {
    bool r = false;
    if (chan && SndIsChannelActive(chan)) r = true;
    return r;
}

int SndVoice::open(int format, int data, int loop, int p0, int p1, int p2, int p3, int p4, int p5) {
    int ok = 0;
    close();
    chan = SndAllocChannel(type);
    if (chan) {
        ok = SndSetupChannel(chan, format, data, loop, p0, p1, p2, p3, p4, p5);
        if (ok) {
            unsigned short v = p3;
            volume = v;
            vol8 = v;
            pos88 = vol8 << 8;
            pan8 = p5;
            pan88 = pan8 << 8;
        }
    }
    return ok;
}

void SndVoice::setVolume(unsigned short v) {
    if (!isOpen()) return;
    if (!muted) SndSetChannelVol(chan, v);
    volume = v;
}

void SndVoice::setArg(int v) {
    if (!isOpen()) return;
    SndSetChannelArg(chan, v);
}

void SndVoice::stop() {
    if (!isOpen()) return;
    SndStopChannel(chan);
}

void SndVoice::setMute(int m) {
    if (!isOpen()) return;
    int v = 0;
    if (m == 0) v = volume;
    SndSetChannelVol(chan, v);
    muted = m;
}
