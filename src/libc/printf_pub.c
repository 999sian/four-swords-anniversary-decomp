/* MSL narrow stdio printf front-ends.  ROM range 0x02007ee8..0x02008110
   (file put-callback, string put-callback, printf, vsnprintf, sprintf).
   Owner: libc slice.  The engine (`__pformatter`, 0x02007638) lives in b_printf.c.
   Symbol names are the ones dsd/arm9/symbols.txt gives the rest of the image. */
#include "msl_stdio.h"
#include "msl_runtime.h"

typedef char* va_list;
#define va_start(ap, last) ((ap) = (char*)(((unsigned int)&(last) & ~3u) + sizeof(last)))
#define va_end(ap) ((void)0)

/* The format engine __pformatter (0x02007638), unprototyped: printf passes a fifth argument
   (the literal 0 flags word), vsnprintf passes four. */
extern int func_02007638();
extern int __fwrite(const void* ptr, size_t memb_size, size_t num_memb, FILE* file); /* 0x02005798 */
extern FILE data_020df628; /* stdout, &__files[1] */

/* write-callback that appends a run of narrow characters to a FILE */
void* __FileWrite(void* ref, const unsigned char* buf, size_t n) {
    return __fwrite(buf, 1, n, (FILE*)ref) == n ? ref : 0;
}

/* Output state handed to the engine as `ref`.  The ROM keeps a leading zeroed
   `mode` word and passes &state.buf, so the callback still sees {buf,cap,len}. */
typedef struct {
    size_t mode;
    char* buf;
    size_t cap;
    size_t len;
} __out_state;

/* write-callback that appends to a bounded char buffer: {buf, capacity, length} */
int __StringWrite(void* ref, const unsigned char* buf, size_t n) {
    __mem_state* st = (__mem_state*)ref;
    if (st->len + n > st->cap)
        n = st->cap - st->len;
    memcpy((char*)st->buf + st->len, buf, n);
    st->len += n;
    return 1;
}

/* The ROM stores the literal 0 into [sp] (0x02008014) before the va_start sequence and
   carries `add sp,#4` on both exits: that slot is the engine's fifth (flags) argument, not
   a dead local.  Passing it reproduces the 296-byte body. */
int printf(const char* format, ...) {
    va_list arg;
    int result = -1;

    /* Orientation check: a stream already at or past unknown refuses the write. */
    if (fwide(&data_020df628, -1) >= 0)
        return result;

    if (!OS_TryLockMutex(&__cs[3])) {
        __cs_owner[3] = OSi_ThreadInfo.cur->id;
        __cs_count[3] = 1;
    } else if (__cs_owner[3] == OSi_ThreadInfo.cur->id) {
        __cs_count[3]++;
    } else {
        OS_LockMutex(&__cs[3]);
        __cs_owner[3] = OSi_ThreadInfo.cur->id;
        __cs_count[3] = 1;
    }

    va_start(arg, format);
    result = func_02007638((void*)__FileWrite, &data_020df628, format, arg, 0);
    va_end(arg);

    if (--__cs_count[3] == 0)
        OS_UnlockMutex(&__cs[3]);
    return result;
}

int vsnprintf(char* s, size_t n, const char* format, va_list arg) {
    __out_state st;
    int result;

    st.buf = s;
    st.cap = n;
    st.len = 0;
    st.mode = 0;
    result = func_02007638((void*)__StringWrite, &st.buf, format, arg);
    if (s == 0)
        return result;
    if (result < n)
        s[result] = 0;
    else if (n != 0)
        *(s + n - 1) = 0;
    return result;
}

int sprintf(char* s, const char* format, ...) {
    va_list arg;
    va_start(arg, format);
    return vsnprintf(s, (size_t)-1, format, arg);
}
