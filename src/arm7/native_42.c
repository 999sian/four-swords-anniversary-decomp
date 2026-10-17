/* ARM7 native C, slice A7_42 (0x037c3528..0x037c3dd0). */
extern int FUN_037c3580(void);
extern void FUN_037c358c(void);
extern void FUN_037c3598(void* a, void* b, void* c);
extern void FUN_037c35cc(void* a, void* b, void* c);
extern void FUN_037c3608(void* a, void* b, void* c);
extern void FUN_037c3638(void* a, void* b);
extern void FUN_037c3670(void* a, void* b, void* c, void* d, void* e);
extern void FUN_02fcc420(void);

#if ARM7_FUNCTION == 1
// rom: 0x037c360c FUN_037c360c
void FUN_037c360c(void) { FUN_02fcc420(); }
#endif

#if ARM7_FUNCTION == 2
#pragma thumb on
// rom: 0x037c355c LtdThunk_02fcc430
void LtdThunk_02fcc430(void* a, void* b, void* c)
{
    if (FUN_037c3580() == 0)
        FUN_037c358c();
    FUN_037c3598(a, b, c);
}
#pragma thumb off
#endif

#if ARM7_FUNCTION == 3
#pragma thumb on
// rom: 0x037c35a8 LtdThunk_02fcc434
void LtdThunk_02fcc434(void* a, void* b, void* c)
{
    if (FUN_037c3580() == 0)
        FUN_037c358c();
    FUN_037c35cc(a, b, c);
}
#pragma thumb off
#endif

#if ARM7_FUNCTION == 4
#pragma thumb on
// rom: 0x037c35d8 LtdThunk_02fcc420
void LtdThunk_02fcc420(void* a, void* b, void* c)
{
    if (FUN_037c3580() == 0)
        FUN_037c358c();
    if (a != 0 && c != 0 && b != 0)
        FUN_037c3608(a, b, c);
}
#pragma thumb off
#endif

#if ARM7_FUNCTION == 5
#pragma thumb on
// rom: 0x037c3618 LtdThunk_02fcc51c
void LtdThunk_02fcc51c(void* a, void* b)
{
    if (FUN_037c3580() == 0)
        FUN_037c358c();
    FUN_037c3638(a, b);
}
#pragma thumb off
#endif

#if ARM7_FUNCTION == 6
#pragma thumb on
// rom: 0x037c3644 LtdThunk_02fcc5d0
void LtdThunk_02fcc5d0(void* a, void* b, void* c, void* d, void* e)
{
    if (FUN_037c3580() == 0)
        FUN_037c358c();
    FUN_037c3670(a, b, c, d, e);
}
#pragma thumb off
#endif
