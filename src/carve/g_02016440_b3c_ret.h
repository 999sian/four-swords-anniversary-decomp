// OS_SelectThread (func_02017b3c) returns the first runnable thread; g_02016440_decls.h still
// declares it `void`. Including this first turns that stale prototype (and the definition spelled
// with it) into the real one.
#define func_02017b3c(...) func_02017b3c_legacy(void); extern "C" OSThread* func_02017b3c(void)
