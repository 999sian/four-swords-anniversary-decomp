struct A { int x; virtual ~A() {} void set(const char* p); };
extern "C" void _ZN1A3setEPKc(...);
extern "C" void* _ZTV1A[4];
extern "C" asm void _ZN1AC2EPKc(void)
{
    stmfd sp!, {r3, r4, r5, lr}
    ldr r3, =_ZTV1A+8
    bl _ZN1A3setEPKc
    ldmia sp!, {r3, r4, r5, pc}
}
void A::set(const char* p) { x = *p; }
