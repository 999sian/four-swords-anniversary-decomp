/* Stubbed semihosting / console entry points of the NitroSDK C runtime.
   ROM range 0x0200B118-0x0200B12C (one contiguous run) plus 0x0200B1C0.
   Owner: libc slice.  None of these has a body in the retail SDK build: the
   semihosting calls are compiled out, so each is the empty body the linker sees.

   0x0200B118 sys_writec        bx lr            (empty)
   0x0200B11C sys_write0        bx lr            (empty)
   0x0200B120 sys_readc         mov r0,#0; bx lr (stubbed -> always fails)
   0x0200B128 sys_exit          bx lr            (empty; target of _ExitProcess)
   0x0200B1C0 __close_console   mov r0,#0; bx lr

   0x0200B128 must NOT be defined in the same translation unit as anything that
   tail-calls it, or mwcc inlines the empty body: _ExitProcess (0x0200B10C) is a
   `ldr ip,=target; bx ip` veneer and lives outside this run. */
void func_0200b118(unsigned char* c) {
}

void func_0200b11c(unsigned char* s) {
}

int func_0200b120(void) {
    return 0;
}

void func_0200b128(void) {
}

/* 0x0200B12C __read_console: stops at CR or LF and publishes the number of bytes consumed. */
// rom: 0x0200b12c func_0200b12c (__read_console)
int func_0200b12c(void* file, unsigned char* buf, unsigned int* lenp)
{
    unsigned int i = 0;
    unsigned int length = *lenp;
    while (i < length) {
        int c = func_0200b120();
        buf[i] = c;
        if ((c & 255) == '\r' || (c & 255) == '\n') {
            *lenp = i + 1;
            break;
        }
        i++;
    }
    return 0;
}

/* 0x0200B17C __write_console: temporarily NUL-terminates the buffer for the NUL-terminated
   writer, then writes the displaced last byte on its own.  The leading `void*` is unused and
   load-bearing (args land in r1/r2). */
// rom: 0x0200b17c func_0200b17c (__write_console)
int func_0200b17c(void* file, unsigned char* buf, unsigned int* lenp)
{
    if (*lenp > 1) {
        unsigned char* end = buf + *lenp;
        unsigned char last = end[-1];
        end[-1] = 0;
        func_0200b11c(buf);
        func_0200b118(&last);
    } else {
        func_0200b118(buf);
    }
    return 0;
}

int func_0200b1c0(void) {
    return 0;
}
