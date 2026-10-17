// rom: 0x0208c528 _Z10Sound_initv
// rom: 0x0208c554 _Z12Sound_updatev
// rom: 0x0208c5f0 _Z14Sound_pauseAlli
// rom: 0x0208c630 _Z14Sound_0208c630v
// rom: 0x0208c63c _Z10allocVoicev
// rom: 0x0208c650 _Z9freeVoiceP5Voice
// rom: 0x0208c668 _Z9findVoicePv
// rom: 0x0208c680 _Z9getStreami
#include "s1_Sound.h"
#include "../region.h"

extern "C" void func_020bf184();   // sound system init
extern "C" void func_020bf200();
extern "C" int  func_020bf2b4();
extern "C" void func_020bf388(int i, Cell12* c);
extern "C" void func_020bf25c();
// The stream array uses a regional linker alias; the voice pool is RAM-backed.

#define g_voices (*(VoicePool*)REGW(0x02171f74, 0x02171f54, 0x02172034))

extern "C" void _ZN8SndVoice7setTypeEh(void* self, u8 type);
extern "C" void _ZN8SndVoice5closeEv(void* self);
extern "C" int _ZN8SndVoice6isOpenEv(void* self);

extern "C" void _ZN9VoicePool6updateEv(void* self);
extern "C" void _ZN8FadeBase4tickEv(void* self);
extern "C" void _ZN9VoicePool12forEachPauseEi(void* self, int on);
extern "C" void _ZN8FadeBase8pauseFwdEi(void* self, int on);
void Sound_init()
{
    func_020bf184();
    _ZN8SndVoice7setTypeEh(&g_streams[0], 0);
    // Keep the second instance as its own pool literal.
    _ZN8SndVoice7setTypeEh((Stream*)REGW(0x02171e94, 0x02171e74, 0x02171f54), 1);
}

void Sound_update()
{
    _ZN9VoicePool6updateEv(&g_voices);
    for (int i = 0; i < 2; ++i)
        _ZN8FadeBase4tickEv(&g_streams[i]);
    func_020bf200();
    for (int i = 0; i < 2; ++i) {
        Stream* stream = &g_streams[i];
        if (!_ZN8SndVoice6isOpenEv(stream))
            _ZN8SndVoice5closeEv(stream);
    }
    if (!func_020bf2b4())
        return;
    Cell12* cells = (Cell12*)REGW(0x02171eb4, 0x02171e94, 0x02171f74);
    for (int i = 0; i < 16; ++i)
        func_020bf388(i, &cells[i]);
}

void Sound_pauseAll(int on)
{
    _ZN9VoicePool12forEachPauseEi(&g_voices, on);
    for (int i = 0; i < 2; ++i)
        _ZN8FadeBase8pauseFwdEi(&g_streams[i], on);
}

// Preserve the existing wrapper code generation.
#define g_streams ((Stream*)REGW(0x02171e74, 0x02171e54, 0x02171f34))

void Sound_0208c630() { func_020bf25c(); }
Voice* allocVoice() { return g_voices.alloc(); }
void freeVoice(Voice* v) { g_voices.free(v); }
Voice* findVoice(void* tag) { return g_voices.find(tag); }
Stream* getStream(int i) { return &g_streams[i]; }
