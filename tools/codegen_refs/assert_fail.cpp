// rom: 0x020056ac AssertFail   (assert helper: prints the format string at 0x020df6c0, halts)
void OS_Printf(const char* fmt, ...);
void OS_Halt(void);
void AssertFail(const char* expr, const char* file, const char* func, int line) {
    OS_Printf("Assertion (%s) failed in \"%s\", function \"%s\", line %d\n", expr, file, func, line);
    OS_Halt();
}
