typedef unsigned int u32;
extern void FUN_037c87dc(int);
extern void FUN_037dbb70(int, int, void*, int);
extern void FUN_037dbbcc(void);
extern void FUN_037dbc40(int, int);
extern void FUN_037dbcb0(void*, int);
extern void FUN_037dbc0c(void);
extern int OS_DisableIrq(void);
extern void I2Ci_Lock(void);
extern int I2C_ReadRegister(int, int);
extern void I2Ci_Unlock(void);
extern void OS_RestoreIrq(int);

#if ARM7_FUNCTION == 7
// rom: 0x037e4a90 FUN_037e4a90
extern void OS_Sleep(int);
int FUN_037e4a90(int wait) {
    int* value = (int*)0x037e5520;
    if (wait == 1) {
        while (*value == 1)
            OS_Sleep(1);
    }
    return *value;
}
#endif
#if ARM7_FUNCTION == 6
// rom: 0x037e4b00 FUN_037e4b00
extern int OS_SendMessage(void*, void*, int);
void FUN_037e4b00(void) {
    *(u32*)0x0380ffc0 &= ~0x40;
    OS_SendMessage((void*)0x037e5558, (void*)0x80000000, 0);
}
#endif
#if ARM7_FUNCTION == 5
// rom: 0x037e4c94 FUN_037e4c94
void FUN_037e4c94(void) {
    *(u32*)0x037e48cc = 0;
}
#endif
#if ARM7_FUNCTION == 4
// rom: 0x037e4b34 FUN_037e4b34
extern int OS_DisableIrq(void);
extern void I2Ci_Lock(void);
extern int I2C_ReadRegister(int, int);
extern void I2Ci_Unlock(void);
extern void OS_RestoreIrq(int);
int FUN_037e4b34(void) {
    int irq = OS_DisableIrq();
    I2Ci_Lock();
    int value = I2C_ReadRegister(4, 16);
    I2Ci_Unlock();
    OS_RestoreIrq(irq);
    return value;
}
#endif
#if ARM7_FUNCTION == 1
// rom: 0x037e4d10 FUN_037e4d10
void FUN_037e4d10(void* arg) {
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 8, arg, 1);
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037e4de4 FUN_037e4de4
void FUN_037e4de4(void* arg) {
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 24, arg, 3);
}
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037e4e10 FUN_037e4e10
void FUN_037e4e10(void* arg) {
    FUN_037c87dc(0x8000);
    FUN_037dbbcc();
    FUN_037dbc40(6, 24);
    FUN_037dbcb0(arg, 3);
    FUN_037dbc0c();
}
#endif

#if ARM7_FUNCTION == 9
// rom: 0x037e4e48 FUN_037e4e48
void FUN_037e4e48(void* arg) {
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 88, arg, 3);
}
#endif

#if ARM7_FUNCTION == 10
// rom: 0x037e4e74 FUN_037e4e74
void FUN_037e4e74(void* arg) {
    FUN_037c87dc(0x8000);
    FUN_037dbbcc();
    FUN_037dbc40(6, 88);
    FUN_037dbcb0(arg, 3);
    FUN_037dbc0c();
}
#endif

#if ARM7_FUNCTION == 11
// rom: 0x037e4d3c FUN_037e4d3c
void FUN_037e4d3c(void* arg) {
    FUN_037c87dc(0x8000);
    FUN_037dbb70(0x86, 72, (char*)arg + 1, 1);
    FUN_037dbb70(0x86, 40, arg, 1);
}
#endif

#if ARM7_FUNCTION == 12
// rom: 0x037e4d84 FUN_037e4d84
void FUN_037e4d84(void* arg) {
    FUN_037c87dc(0x8000);
    FUN_037dbbcc();
    FUN_037dbc40(6, 72);
    FUN_037dbcb0((char*)arg + 1, 1);
    FUN_037dbc0c();
    FUN_037dbbcc();
    FUN_037dbc40(6, 40);
    FUN_037dbcb0(arg, 1);
    FUN_037dbc0c();
}
#endif

