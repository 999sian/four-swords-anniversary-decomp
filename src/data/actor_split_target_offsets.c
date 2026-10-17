/* Original Actor_Split loads signed x/y bytes at index * 2.
 * Actor_SpawnRandoms initializes indices 0..7; Actor_Chase wraps with & 7.
 * Additions are stored as halfwords; no coordinate-unit claim is made. */
struct ActorSplitTargetOffset {
    signed char x;
    signed char y;
};

struct ActorSplitTargetOffset data_020d0ab2[8] = {
    {  0, -32 }, { 32, -32 }, { 32,   0 }, { 32,  32 },
    {  0,  32 }, {-32,  32 }, {-32,   0 }, {-32, -32 }
};
