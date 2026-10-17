/* CodeWarrior C++ runtime helpers that sit between the hand-written C library and
   the soft-float kernels.  dsd/arm9/delinks.txt carves this unit as .text
   0x0200C4A8-0x0200C574.  Owner: libc slice.

   0x0200C4A8 __end_catch                (p[0],p[2]) dispatch, 0x28
   0x0200C4D0 __call_static_initializers  walk the table at 0x020DF56C, 0x30
   0x0200C500 __destroy_global_chain      pops and runs the dtor records at 0x021277D0, 0x44
   0x0200C544 dthandler                   veneer to abort, 0x0C
   0x0200C550 duhandler                   veneer to terminate, 0x0C
   0x0200C55C terminate                   calls the handler at 0x020DFAA0, 0x18 */
extern void abort(void);
extern void func_0200c55c(void);

extern void (*__terminate_handler)(void); /* 0x020DFAA0, points at dthandler */

typedef struct DestructorChain {
    struct DestructorChain* next;
    void (*destructor)(void* object, int flag);
    void* object;
} DestructorChain;

extern DestructorChain* __global_destructor_chain; /* 0x021277D0 */

void func_0200c4a8(void** p) {
    if (p[0] != 0 && p[2] != 0)
        ((void (*)(void*, int))p[2])(p[0], -1);
}

typedef void (*fnptr)(void);
extern fnptr data_020df56c[];

void func_0200c4d0(void) {
    fnptr* p = data_020df56c;
    while (p != 0 && *p != 0) {
        (*p)();
        p++;
    }
}

void __destroy_global_chain(void) {
    DestructorChain* r = __global_destructor_chain;
    while (r) {
        __global_destructor_chain = r->next;
        r->destructor(r->object, -1);
        r = __global_destructor_chain;
    }
}

void func_0200c544(void) {
    abort();
}

// rom: 0x0200c550 func_0200c550
void func_0200c550(void)
{
    func_0200c55c();
}

void func_0200c55c(void) {
    __terminate_handler();
}
