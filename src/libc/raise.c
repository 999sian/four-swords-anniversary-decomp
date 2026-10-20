/* MSL signal/abort dispatch.  ROM range 0x02008110..0x02008264.
   Owner: libc slice.

   0x021277b0 is a bss function pointer (NULL at load time) used as an overridable
   hook, 0x021277b4 is the 7-entry `void (*)(int)` handler table indexed by signal-1
   (1 = SIG_DFL, 0 = SIG_IGN, as read by `raise`).  The fallback body 0x02008138 is
   an empty function. */
#include "msl_runtime.h"

extern void (*__signal_hook)(int, int, int); /* PAL 0x021277b0; USA 0x02127790 */
extern void (*__signal_handlers[])(int); /* PAL 0x021277b4; USA 0x02127794 */

/* The *arity* here is proven by the ROM, not guessed: 0x02008110 pushes r3 and loads the
   hook pointer into r3 (`blx r3`).  mwcc picks the first caller-saved register that is not
   needed for outgoing arguments, so r3 is only reachable with exactly three forwarded
   arguments (0 args -> r0, 1 -> r1, 2 -> r2, 3 -> r3; verified by probe).  The parameter
   *names* below are therefore placeholders. */
void ignore_handler_s(int a, int b, int c);

void __msl_runtime_constraint_violation_s(int a, int b, int c) {
    if (__signal_hook)
        __signal_hook(a, b, c);
    else
        ignore_handler_s(a, b, c);
}

void ignore_handler_s(int a, int b, int c) {
}

extern void (*__signal_hook)(int, int, int);
extern void (*__signal_handlers[])(int);
int raise(int sig) {
    void (*handler)(int);

    if (sig < 1 || sig > 7)
        return -1;

    if (!OS_TryLockMutex(&__cs[7])) {
        __cs_owner[7] = OSi_ThreadInfo.cur->id;
        __cs_count[7] = 1;
    } else if (__cs_owner[7] == OSi_ThreadInfo.cur->id) {
        __cs_count[7]++;
    } else {
        OS_LockMutex(&__cs[7]);
        __cs_owner[7] = OSi_ThreadInfo.cur->id;
        __cs_count[7] = 1;
    }

    handler = __signal_handlers[sig - 1];
    if (handler != (void (*)(int))1)
        __signal_handlers[sig - 1] = 0;

    if (--__cs_count[7] == 0)
        OS_UnlockMutex(&__cs[7]);

    if (handler == (void (*)(int))1 || (handler == 0 && sig == 1))
        return 0;
    if (handler == 0)
        exit(0);
    handler(sig);
    return 0;
}
