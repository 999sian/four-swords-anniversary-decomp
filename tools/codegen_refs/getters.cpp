// rom: 0x0208bef0 GetByte14   (ldrb r0,[r0,#14]; bx lr)
// rom: 0x0208bee8 ReturnZero  (mov r0,#0; bx lr)
// rom: 0x02017fd4 InitQueue   (field stores, mov r3,#0 hoisted)
struct Obj { char pad[14]; unsigned char b; };
unsigned char GetByte14(Obj* o) { return o->b; }
int ReturnZero() { return 0; }
struct Q { int a, b, c, d, e, f, g, h; };
void InitQueue(Q* q, int e, int f) { q->b = 0; q->a = 0; q->d = 0; q->c = 0; q->e = e; q->f = f; q->g = 0; q->h = 0; }
