#pragma thumb on

extern "C" {
struct Actor;
// Asm4 returns the actor unchanged in r0 and its visibility flag in r1.
unsigned long long func_02085858(Actor* actor);
void func_02076f6c(Actor* actor, unsigned sound);

// rom: 0x02085f98 L_02085f98
void L_02085f98(Actor* actor, unsigned sound) {
    unsigned long long result = func_02085858(actor);
    if ((unsigned)(result >> 32)) {
        func_02076f6c((Actor*)(unsigned)result, sound);
    }
}
}
