// rom: 0x020b7028 GetKind   (2-bit bitfield switch, jump table)
// rom: 0x020a08f0 SetMode   (switch 0..3 all to same body)
// rom: 0x020502f8 FixDiv    (signed div helper, (a<<8)/b as s16)
// rom: 0x020acd74 RatioOf   (signed div helper, asr #12 divisor)
int Fallback(struct Kind*);
struct Kind { char pad[0x44]; unsigned char mode : 2; };
int GetKind(Kind* k) {
    switch (k->mode) {
    case 0: default: return Fallback(k);
    case 1: return 0;
    case 2: return 1;
    case 3: return 2;
    }
}
struct Inner { char pad[13]; unsigned char m; };
struct Owner { char pad[0x38]; Inner* in; };
void SetMode(Owner* o, int mode) {
    switch (mode) {
    case 0: case 1: case 2: case 3: o->in->m = (unsigned char)mode;
    }
}
short FixDiv(int a, int b) {
    if (b == 0) return 0;
    return (short)((a << 8) / b);
}
struct Scale { char pad[0x28]; int den; int num; };
int RatioOf(Scale* s) {
    int d = s->den;
    if (d == 0) return 0x1000;
    return s->num / (d >> 12);
}
