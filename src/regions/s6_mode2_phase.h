#ifndef S6_MODE2_PHASE_H
#define S6_MODE2_PHASE_H
struct M2TransitionState {
    u8 count, stage, mode, variant, level, f05, f06, f07;
    u8 pad08[0x14];
    u32 score, total;
    u8 flags;
    u8 pad25[0x2a];
    u8 object;
    u8 pad50[0x1e];
    u8 phase;
};
struct M2PhaseActor { u8 pad00[0x1c]; u32 flags; };
struct M2PhaseRecord { u8 pad00[0x28]; M2PhaseActor* actor; u8 pad2c[0x68]; };
struct M2CueRow { u32 cue[4]; };
#endif
