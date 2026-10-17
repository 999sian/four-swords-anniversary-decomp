/* Nitro/OS runtime declarations shared by the MSL C runtime translation units.
   Owner: libc slice.  Addresses are the ROM's (documented, not linked).

   The recursive per-mutex lock used by `exit`, `printf` and `raise` keeps its
   owner/count in two parallel int arrays indexed by the OSMutex index:
       __cs[i]        OSMutex at 0x021273d8 + i*0x18   (i = 0 exit, 3 printf, 7 raise)
       __cs_owner[i]  int    at 0x02127390 + i*4
       __cs_count[i]  int    at 0x021273b4 + i*4       (9 entries each: 0x24 apart)
   The ROM's stores confirm the index: `str rX,[rY,#0xc]` in printf (i=3) and
   `str rX,[rY,#0x1c]` in raise (i=7). */
#ifndef MSL_RUNTIME_H
#define MSL_RUNTIME_H

typedef struct OSMutex { char pad[0x18]; } OSMutex;
typedef struct { char pad[0x6c]; int id; } OSThread;

extern int OS_TryLockMutex(OSMutex* m);  /* 0x02018298 */
extern void OS_LockMutex(OSMutex* m);    /* 0x020181f0 */
extern void OS_UnlockMutex(OSMutex* m);  /* 0x02018240 */
extern void OS_FreeToHeap(int arena, int heap, void* ptr); /* 0x02018b68 */

extern OSMutex __cs[];      /* 0x021273d8 */
extern int __cs_owner[];    /* 0x02127390 */
extern int __cs_count[];    /* 0x021273b4 */

extern struct { void* pad; OSThread* cur; } OSi_ThreadInfo; /* 0x02129938 */

extern int raise(int sig);                /* 0x0200813c */
extern void exit(int status);             /* 0x020054b0 */

/* Soft-float / kernel helpers this slice calls *implicitly* (mwcc inserts the call;
   there is nothing to declare, but the addresses belong in the map).  They live in the
   soft-float block 0x0200cafc..0x0200de04, which is NOT part of the libc slice:
     0x0200d1e0  __muldf3        double multiply      (used by `x *= 2^54` in frexp)
     0x0200d900  __aeabi_uldivmod / 64-bit modulo     (used by `val % 10` in __ull2dec)
     0x0200d90c  __aeabi_uldivmod / 64-bit quotient   (used by `val /= 10` in __ull2dec)
   Runtime entry points used by name (see the externs above):
     0x0200b10c  _ExitProcess             trampoline to the empty stub at 0x0200b128
     0x0200c500  __destroy_global_chain
     0x0200b128  sys_exit stub (src/libc/f_crtstub.c)  */
extern void __destroy_global_chain(void); /* 0x0200c500 */
extern void _ExitProcess(void);           /* 0x0200b10c */

#endif
