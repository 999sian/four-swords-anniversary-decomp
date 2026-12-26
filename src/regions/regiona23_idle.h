#pragma once

static inline void Msg_Idle(void)
{
}
#pragma once
// Idle message processing is intentionally empty in this build.
static inline void Msg_IdleStepLate(void) {}
#pragma once
// Msg_Update's idle-frame hook, empty in this build. As a template it is only instantiated at
// the end of the file, so the idle test that guards it survives the front end.
extern "C++" {
template <int N> inline void Msg_IdleHook(void) {}
}
// Idle test (no wake request pending) as an inline call, so `if (Msg_IsIdle()) {}` keeps its test.
static inline int Msg_IsIdle(void) { return (u8)(g_0217d384 & 0x7f) == 0; }
// Idle check with a wake flag; Msg_Update passes 0, so only the test is left.
static inline void Msg_IdleWake(int wake)
{
    if ((u8)(g_0217d384 & 0x7f) == 0) {
        if (wake)
            g_0212c618.dirty = 1;
    }
}
