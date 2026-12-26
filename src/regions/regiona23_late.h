// Msg_Update's idle hook, empty in this build. Included after Msg_Update so it is defined
// (and inlined) only after the caller's branch structure is built.
#ifndef REGIONA23_LATE_H
#define REGIONA23_LATE_H
inline void Msg_IdleLate(void) {}
// Idle-frame hook: takes the "no input" test, does nothing in this build.
static inline void Msg_IdleHook(int idle) {}
// Idle marker: an empty object; assigning it is a statement that emits no code.
struct MsgIdleTag {};
#endif
