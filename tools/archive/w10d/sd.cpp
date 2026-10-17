void f(const char*); static char s1[] __attribute__((aligned(4))) = "\\knife_sound.bin"; static char s2[] __attribute__((aligned(4))) = "\\knife_sound.sdat"; void g() { f(s1); f(s2); }
