/* En_speedIndex cycles direction pairs with index & 6 and reads both
 * coordinates using signed byte loads. Each pair is passed to L_02083d18
 * as a displacement used to probe an actor position. */
typedef struct ActorDirectionProbe { signed char dx; signed char dy; } ActorDirectionProbe;
#define gActorDirectionProbes En_speedTable
ActorDirectionProbe gActorDirectionProbes[4] = {
    { 0, -16 }, { 16, 0 }, { 0, 16 }, { -16, 0 },
};
