/* Descriptive operation names; no original SDK identity is asserted.
 * Complete ordinary C leaves; selectors isolate one native owner per object. */
#include "leaf_types.h"
#if FUNCTION == 1
u32 ARM9i_MapStatus(u32 value) {
    if (value == 0) return 0;
    if (value == 2) return 2;
    if (value == 3) return 1;
    if (value == 4) return 4;
    if (value == 5) return 6;
    if (value == 7) return 8;
    if (value == 8) return 9;
    if (value == 6) return 7;
    if (value == 9) return 10;
    if (value == 10) return 11;
    if (value == 11) return 12;
    if (value == 12) return 13;
    if (value == 13) return 14;
    if (value == 14) return 3;
    return 5;
}
#elif FUNCTION == 2
void ARM9i_UnpackFields(u32 value, u32 *a, u32 *b, u32 *c, u32 *d) {
    if (a) *a = (value >> 20) & 15;
    if (b) *b = (value >> 18) & 3;
    if (c) *c = (value >> 16) & 3;
    if (d) *d = value & 65535;
}
#elif FUNCTION == 3
u32 ARM9i_ReadRegisterActive(u32 index) {
    return (*(volatile u32 *)(0x0400411c + index * 28) & 0x80000000u) >> 31;
}
#elif FUNCTION == 4
u32 ARM9i_ReadRegister40Byte(u32 offset) {
    return *(volatile u8 *)(0x04004000 + offset + 0x40);
}
#elif FUNCTION == 5
u32 ARM9i_ReadRegister44Byte(u32 offset) {
    return *(volatile u8 *)(0x04004000 + offset + 0x44);
}
#elif FUNCTION == 6
u32 ARM9i_ReadRegister4cByte(u32 offset) {
    return *(volatile u8 *)(0x04004000 + offset + 0x4c);
}
#elif FUNCTION == 7
void ARM9i_SetRegister40Low1(u32 offset, u32 value) {
    volatile u8 *reg = (volatile u8 *)(0x04004000 + offset + 0x40);
    *reg = (u8)((*reg & ~1) | value);
}
#elif FUNCTION == 8
void ARM9i_SetRegister44Low2(u32 offset, u32 value) {
    volatile u8 *reg = (volatile u8 *)(0x04004000 + offset + 0x44);
    *reg = (u8)((*reg & ~3) | value);
}
#elif FUNCTION == 9
void ARM9i_SetRegister4cLow2(u32 offset, u32 value) {
    volatile u8 *reg = (volatile u8 *)(0x04004000 + offset + 0x4c);
    *reg = (u8)((*reg & ~3) | value);
}
#elif FUNCTION == 10
void ARM9i_SetRegister40Bit7(u32 offset, int enable) {
    volatile u8 *reg = (volatile u8 *)(0x04004040 + offset);
    *reg = (u8)((*reg & ~0x80) | (enable ? 0x80 : 0));
}
#elif FUNCTION == 11
void ARM9i_SetRegister44Bit7(u32 offset, int enable) {
    volatile u8 *reg = (volatile u8 *)(0x04004044 + offset);
    *reg = (u8)((*reg & ~0x80) | (enable ? 0x80 : 0));
}
#elif FUNCTION == 12
void ARM9i_SetRegister4cBit7(u32 offset, int enable) {
    volatile u8 *reg = (volatile u8 *)(0x0400404c + offset);
    *reg = (u8)((*reg & ~0x80) | (enable ? 0x80 : 0));
}
#elif FUNCTION == 13
u32 ARM9i_ReadRegister40Low1(u32 offset) {
    return *(volatile u8 *)(0x04004000 + offset + 0x40) & 1;
}
#elif FUNCTION == 14
u32 ARM9i_ReadRegister44Low2(u32 offset) {
    return *(volatile u8 *)(0x04004000 + offset + 0x44) & 3;
}
#elif FUNCTION == 15
u32 ARM9i_ReadRegister4cLow2(u32 offset) {
    return *(volatile u8 *)(0x04004000 + offset + 0x4c) & 3;
}
#elif FUNCTION == 16
int ARM9i_StoreOneReturnZero(u32 unused, u32 *out) {
    *out = 1;
    return 0;
}
#elif FUNCTION == 17
struct ARM9iSharedFlags { u32 low : 3; u32 flag3 : 1; };
int ARM9i_IsSharedFlag3Set(void) {
    return (*(struct ARM9iSharedFlags **)0x02fffdfc)->flag3 == 1;
}
#elif FUNCTION == 18
struct ARM9iSharedByte4 { u32 word; u8 flag0 : 1; };
int ARM9i_IsSharedByte4Bit0Set(void) {
    volatile struct ARM9iSharedByte4 *shared = (volatile struct ARM9iSharedByte4 *)0x02fffd68;
    return shared->flag0 == 1;
}
#elif FUNCTION == 19
struct ARM9iWorkCounts { u8 preserved[0x1fc]; u32 a, b, c; };
#define ARM9I_ALIGN32(x) (((x) + 31) & ~31)
u32 ARM9i_ComputeWorkSize(const struct ARM9iWorkCounts *counts) {
    u32 size = 0;
    size += ARM9I_ALIGN32(counts->a);
    size += ARM9I_ALIGN32(counts->b * 32);
    size += ARM9I_ALIGN32(((counts->c * 20 + 0x5ff) & ~0x5ff) * 4);
    size += 0x260;
    return size;
}
#elif FUNCTION == 20
#pragma thumb on
u32 ARM9i_ClampToPageRemainder(u32 position, u32 length) {
    u32 remainder = 0x8000 - (position & 0x7fff);
    if (length > remainder) length = remainder;
    return length;
}
#pragma thumb off
#endif
