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

// Phases of the stage-result screen (Mode2_StageResult), counted by g_0212C4DC.
enum {
    RESULT_PHASE_FADE_OUT,
    RESULT_PHASE_LOAD,
    RESULT_PHASE_HOLD,
    RESULT_PHASE_EXIT
};
enum {
    RESULT_HOLD_FRAMES = 480,
    RESULT_SCREEN_OBJECT = 0x1f8   // offset of the Cls_0211c6e0 object in the global context
};

// The actor standing on the stage-result screen.
struct M2ResultActor {
    unsigned char pad00[0x1c];
    unsigned int flags;            // +0x1c  bits 0-1 and 30-31 are set up by the result screen
    unsigned char pad20[0x12];
    unsigned short x;              // +0x32
    unsigned char pad34[2];
    unsigned short y;              // +0x36
};

// Shadow of the main screen's display registers at 0x0212C75C, up to BG1's scroll.
struct M2DisplayShadow {
    unsigned short dispCnt;        // +0x00
    unsigned char pad02[0x12];
    unsigned short bg1Cnt;         // +0x14
    unsigned short bg1ScrollX;     // +0x16
    unsigned short bg1ScrollY;     // +0x18
};
#endif
