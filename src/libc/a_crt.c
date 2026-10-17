/* MSL program start-up / termination.  dsd/arm9/delinks.txt carves this unit as
   .text 0x02005470..0x020056e8 (10 functions, i.e. it folds the old `assert.c` in) and
   .data 0x020df5dc..0x020df6f8 (`__files[3]`, then the assert format string literal).

   Function order is the ROM's: func_02005470/84 (Thumb, tail of the CRT),
   abort, exit, __exit, free, operator-delete helper, __flush_all, abs,
   __msl_assertion_failed. */
#include "msl_stdio.h"
#include "msl_runtime.h"
#include "../region.h"

extern int func_02187338(void);           /* TWL-only code outside arm9.bin */

/* MSL's exit/atexit state at 0x02127280.  In the original these are this unit's .bss, but
   that lies in the runtime area dsd models as one gap object (the image bytes there are the
   autoload payload the .bss overlays), so the unit has no .bss range and they are declared
   here.  The four words are ONE object because the ROM addresses all of them off a single
   pooled base, which mwcc only emits for a layout it can see; __atexit_funcs has its own. */
extern struct {
    void (*console_exit)(void);   /* +0x0 */
    void (*stdio_exit)(void);     /* +0x4 */
    volatile int atexit_curr_func;         /* +0x8 */
    int aborting;                 /* +0xc */
} __exit_state;                   /* 0x02127280 */
extern void (*volatile __atexit_funcs[64])(void); /* 0x02127290 */

/* Console stream buffers and procs (f_crtstub.c: __read_console/__write_console/__close_console). */
extern unsigned char stderr_buff[256]; /* 0x021274b0 */
extern unsigned char stdout_buff[256]; /* 0x021275b0 */
extern unsigned char stdin_buff[256];  /* 0x021276b0 */
extern int func_0200b12c(__file_handle file, unsigned char* buff, size_t* count, void* ref_con);
extern int func_0200b17c(__file_handle file, unsigned char* buff, size_t* count, void* ref_con);
extern int func_0200b1c0(__file_handle file);

#define CONSOLE_FILE(handle, io_mode, buffer_mode, buff, buffer_addr)                       \
    { handle, { __must_exist, io_mode, buffer_mode, __console_file, __unoriented, 0 },       \
      { __neutral, 0, 0, 0 }, 0, 0, 0, { 0 }, 0, (unsigned char*)(buffer_addr),             \
      sizeof(buff), (unsigned char*)(buffer_addr), 0, 0, 0, 0, 0,                           \
      func_0200b12c, func_0200b17c, func_0200b1c0, 0 }

FILE __files[3] = {
     CONSOLE_FILE(0, __read_only, _IOLBF, stdin_buff, REGW(0x021276b0, 0x02127690, 0x02127770)),
     CONSOLE_FILE(1, __write_only, _IOLBF, stdout_buff, REGW(0x021275b0, 0x02127590, 0x02127670)),
     CONSOLE_FILE(2, __write_only, _IONBF, stderr_buff, REGW(0x021274b0, 0x02127490, 0x02127570)),
};

#pragma thumb on
int func_02005470(void) {
    if (func_02187338())
        return 1;
    return 0;
}

void func_02005484(void) {
    for (;;) {
    }
}
#pragma thumb off

void __exit(int status);
void exit(int status);

void abort(void) {
    raise(1);
    __exit_state.aborting = 1;
    exit(1);
}

void exit(int status) {
    if (!__exit_state.aborting) {
        __destroy_global_chain();
        if (__exit_state.stdio_exit) {
            __exit_state.stdio_exit();
            __exit_state.stdio_exit = 0;
        }
    }
    __exit(status);
}

/* The count and callback entries are observed separately: snapshot the callback
   before publishing the reduced count, then invoke it outside that expression. */
// rom: 0x020054f4 __exit
void __exit(int status)
{
    if (!OS_TryLockMutex(&__cs[0])) {
        __cs_owner[0] = OSi_ThreadInfo.cur->id;
        __cs_count[0] = 1;
    } else if (__cs_owner[0] == OSi_ThreadInfo.cur->id) {
        __cs_count[0]++;
    } else {
        OS_LockMutex(&__cs[0]);
        __cs_owner[0] = OSi_ThreadInfo.cur->id;
        __cs_count[0] = 1;
    }
    while (__exit_state.atexit_curr_func > 0) {
        int index = __exit_state.atexit_curr_func - 1;
        void (*handler)(void) = __atexit_funcs[index];
        __exit_state.atexit_curr_func = index;
        handler();
    }

    if (--__cs_count[0] == 0)
        OS_UnlockMutex(&__cs[0]);
    if (__exit_state.console_exit) {
        __exit_state.console_exit();
        __exit_state.console_exit = 0;
    }
    fflush(0);
    _ExitProcess();
}

#pragma dont_inline on
void free(void* ptr) {
    OS_FreeToHeap(0, -1, ptr);
}
#pragma dont_inline off

void __dl__FPv(void* ptr) {
    if (ptr)
        free(ptr);
}

int __flush_all(void) {
    int result = 0;
    int i = 1;
    FILE* f = &__files[0];
    do {
        if (f->mode.file_kind) {
            if (fflush(f))
                result = -1;
        }
        if (i < 3)
            f = &__files[i++];
        else
            f = 0;
    } while (f);
    return result;
}

int abs(int n) {
    if (n < 0)
        n = -n;
    return n;
}

extern int printf(const char* fmt, ...);

void __msl_assertion_failed(const char* cond, const char* file, const char* func, int line) {
    printf("Assertion (%s) failed in \"%s\", function \"%s\", line %d\n\0", cond, file, func, line);
    abort();
}
