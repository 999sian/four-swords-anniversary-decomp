/* Unused scratch header, kept only to record why func_02017de0 cannot be converted:
   its real signature is `u32 func_02017de0(void)` (see G_02016440_DE0_RET above the
   plain `void` prototype in g_02016440_decls.h), but the header prototype, the asm
   label used by `bl func_02017de0` in func_02017a00, and the 100%-matched asm body
   can only be updated together, which the current tools cannot do atomically. */
