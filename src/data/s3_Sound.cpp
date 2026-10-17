// rom: 0x0208d7c8 _Z10Sound_Stopjii
// rom: 0x0208d830 _Z15Sound_GetVolumej
// rom: 0x0208d8a4 _Z15Sound_IsPlayingj
// rom: 0x0208d92c _Z18Sound_GetBgmVolumev
// rom: 0x0208d944 _Z13Sound_StopBgmii
// rom: 0x0208d968 _Z18Sound_ResetVolumesv
// rom: 0x0208d9a8 _Z11Sound_Resetv
// rom: 0x0208d9b4 _Z12Sound_Reset2v
#define EXTERN_C_DECL extern "C"

#include "s1_Sound.h"
#include "../region.h"
// Prefix of SoundData (full layout in s2_SoundData.h); this unit only reads cur.
struct SoundCueSelection {
    unsigned char flags, playerState, counter, alignment;
    unsigned short cur;
};
extern SoundCueSelection gSoundData;

// Capture the integer ABI result before the original 16-bit accumulation.
extern "C" unsigned int _ZN8FadeBase12getVolTargetEv(FadeBase*);

struct SoundData { static void stopAll(); };
extern "C" void NNS_Snd_unknown_020bf230(int);
extern "C" void NNS_Snd_unknown_020bf23c(int);
extern "C" void NNS_Snd_unknown_020bf7c8(int, unsigned char);

void Sound_Stop(unsigned id, int, int fade) {
    if (id >= 490 && id < 500) {
        for (int i = 0; i < 2; i++) getStream(i)->fadeVolume(fade, 0);
    } else {
        Voice* e = findVoice((void*)(unsigned long)id);
        if (e) e->fadeVolume(fade, 0);
    }
}

// rom: 0x0208d830 _Z15Sound_GetVolumej
unsigned short Sound_GetVolume(unsigned id)
{
    unsigned short volume = 0;
    if (id >= 490 && id < 500) {
        for (int i = 0; i < 2; ++i)
            volume += (unsigned short)_ZN8FadeBase12getVolTargetEv(getStream(i));
        volume /= 2;
    } else {
        Voice* voice = findVoice((void*)id);
        if (voice) volume = _ZN8FadeBase12getVolTargetEv(voice);
    }
    return volume;
}

bool Sound_IsPlaying(unsigned id) {
    if (id >= 490 && id < 500) {
        Stream* p = getStream(0);
        return p->isActive() && id == (unsigned long)p->tag;
    }
    Voice* e = findVoice((void*)(unsigned long)id);
    return e && e->isActive();
}

// rom: 0x0208d92c _Z18Sound_GetBgmVolumev
unsigned short Sound_GetBgmVolume()
{
    return Sound_GetVolume(gSoundData.cur);
}
// rom: 0x0208d944 _Z13Sound_StopBgmii
void Sound_StopBgm(int a, int b)
{
    Sound_Stop(gSoundData.cur, a, b);
}

void Sound_ResetVolumes() {
    SoundData::stopAll();
    Sound_update();
    int v = 127;
    NNS_Snd_unknown_020bf230(v);
    int z = 0;
    NNS_Snd_unknown_020bf7c8(z, v);
    NNS_Snd_unknown_020bf7c8(1, v);
    NNS_Snd_unknown_020bf23c(z);
}
void Sound_Reset() { Sound_ResetVolumes(); }
void Sound_Reset2() { Sound_pauseAll(0); }
