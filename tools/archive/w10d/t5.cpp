extern "C" void* _ZTV12FileLoadTask[4];
extern "C" asm void f(void)
{
    ldr r3, =_ZTV12FileLoadTask+8
    bx lr
}
