#ifndef S6_MODE2_PHASE_H
#define S6_MODE2_PHASE_H
struct M2TransitionState {
    unsigned char count, stage, mode, variant, level, f05, f06, f07;
    unsigned char pad08[0x14];
    unsigned int score, total;
    unsigned char flags;
    unsigned char pad25[0x2a];
    unsigned char object;
    unsigned char pad50[0x1e];
    unsigned char phase;
};
struct M2PhaseActor { unsigned char pad00[0x1c]; unsigned int flags; };
struct M2PhaseRecord { unsigned char pad00[0x28]; M2PhaseActor* actor; unsigned char pad2c[0x68]; };
struct M2CueRow { unsigned int cue[4]; };
#endif
