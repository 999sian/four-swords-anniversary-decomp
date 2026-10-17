#if ARM7_FUNCTION == 1
// rom: 0x037dde88 FUN_037dde88
void FUN_037dde88(void) {}
#endif

 #if ARM7_FUNCTION == 2
// rom: 0x037de6a8 FUN_037de6a8
unsigned char FUN_037de6a8(void) {
    while (*(volatile unsigned char *)0x04004501 & 0x80)
        ;
    return *(volatile unsigned char *)0x04004500;
}
#endif
 #if ARM7_FUNCTION == 3
// rom: 0x037de400 I2Ci_WaitAck
int I2Ci_WaitAck(void) {
    while (*(volatile unsigned char *)0x04004501 & 0x80)
        ;
    return (*(volatile unsigned char *)0x04004501 & 0x10) >> 4;
}
#endif