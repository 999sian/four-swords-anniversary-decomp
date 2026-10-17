/* ARM7i accessors, callback wrappers and empty stubs, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned int u32; typedef signed int s32;
struct ARM7iTable4DC { u8 header[0x4dc]; u32 entries[1]; };
struct ARM7iCallbackOps { u8 header[0x24]; int (*call)(int, int); };
struct ARM7iCallbackOwner { u8 header[0xd4]; int argument; u8 gap[0xe4 - 0xd8]; const struct ARM7iCallbackOps* ops; };

#if ARM7I_FUNCTION == 0x02f899f8
u8 ARM7i_QuarterAdjust_02F899F8(s32 value) { s32 result = value >> 2; if (!(value & 2)) result += 0x19; return (u8)result; }
#endif

#if ARM7I_FUNCTION == 0x02f89d24
void ARM7i_Nop_02F89D24(void) { }
#endif

#if ARM7I_FUNCTION == 0x02f8b624
u8 ARM7i_QuarterAdjust_02F8B624(s32 value) { s32 result = value >> 2; if (!(value & 2)) result += 0x19; return (u8)result; }
#endif

#if ARM7I_FUNCTION == 0x02f90ac8
void ARM7i_Nop_02F90AC8(void) { }
#endif

#if ARM7I_FUNCTION == 0x02f94f5c
int ARM7i_ReturnZero_02F94F5C(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f94f80
int ARM7i_ReturnZero_02F94F80(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f94f88
int ARM7i_ReturnZero_02F94F88(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f951bc
int ARM7i_ReturnZero_02F951BC(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f951c4
int ARM7i_ReturnZero_02F951C4(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f952c8
int ARM7i_ReturnZero_02F952C8(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f952d0
int ARM7i_ReturnZero_02F952D0(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f952d8
int ARM7i_ReturnZero_02F952D8(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f952e0
int ARM7i_ReturnZero_02F952E0(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f952e8
int ARM7i_ReturnZero_02F952E8(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f952f0
int ARM7i_ReturnZero_02F952F0(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f952f8
int ARM7i_ReturnZero_02F952F8(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f95300
int ARM7i_ReturnZero_02F95300(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f95308
int ARM7i_ReturnZero_02F95308(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f95310
int ARM7i_ReturnZero_02F95310(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f95318
int ARM7i_ReturnZero_02F95318(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f95320
int ARM7i_ReturnZero_02F95320(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f95328
int ARM7i_ReturnZero_02F95328(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02f97880
void ARM7i_ClearWord_02F97880(u32* word) { *word = 0; }
#endif

#if ARM7I_FUNCTION == 0x02f994f4
int ARM7i_ReturnThree_02F994F4(void) { return 3; }
#endif

#if ARM7I_FUNCTION == 0x02fa23a0
void ARM7i_Nop_02FA23A0(void) { }
#endif

#if ARM7I_FUNCTION == 0x02fa2f44
int ARM7i_ReturnZero_02FA2F44(void) { return 0; }
#endif

#if ARM7I_FUNCTION == 0x02fa330c
void ARM7i_Nop_02FA330C(void) { }
#endif

#if ARM7I_FUNCTION == 0x02fa436c
void ARM7i_Nop_02FA436C(void) { }
#endif

#if ARM7I_FUNCTION == 0x02fa6154
void ARM7i_Nop_02FA6154(void) { }
#endif

#if ARM7I_FUNCTION == 0x02fa6158
void ARM7i_SetWord134IfPresent_02FA6158(u32* object, u32 value) { if (object) object[0x134 / 4] = value; }
#endif

#if ARM7I_FUNCTION == 0x02fa6184
void ARM7i_SetWords140IfPresent_02FA6184(u32* object, u32 first, u32 second) { if (object) { object[0x140 / 4] = first; object[0x144 / 4] = second; } }
#endif

#if ARM7I_FUNCTION == 0x02fa6194
void ARM7i_SetWord104IfPresent_02FA6194(u32* object, u32 value) { if (object) object[0x104 / 4] = value; }
#endif

#if ARM7I_FUNCTION == 0x02fa6d88
void ARM7i_Nop_02FA6D88(void) { }
#endif

#if ARM7I_FUNCTION == 0x02fa823c
u32 ARM7i_GetWordF8_02FA823C(const u32* object) { return object[0xf8 / 4]; }
#endif

#if ARM7I_FUNCTION == 0x02fa85c4
int ARM7i_CallOps24_02FA85C4(const struct ARM7iCallbackOwner* owner, int value) {
    int (*call)(int, int) = owner->ops->call;
    if (call == 0) return -1;
    return call(owner->argument, value);
}
#endif

#if ARM7I_FUNCTION == 0x02fa8e8c
int ARM7i_CallOps24_02FA8E8C(const struct ARM7iCallbackOwner* owner, int value) {
    int (*call)(int, int) = owner->ops->call;
    if (call == 0) return -1;
    return call(owner->argument, value);
}
#endif

#if ARM7I_FUNCTION == 0x02faad08
u32 ARM7i_GetWord14_02FAAD08(const u32* object) { return object[0x14 / 4]; }
#endif

#if ARM7I_FUNCTION == 0x02faad10
u32 ARM7i_GetWord0C_02FAAD10(const u32* object) { return object[0xc / 4]; }
#endif

#if ARM7I_FUNCTION == 0x02fac250
void ARM7i_SetByte1EE_02FAC250(u8* object, u8 value) { object[0x1ee] = value; }
#endif

#if ARM7I_FUNCTION == 0x02fac7ec
void ARM7i_Nop_02FAC7EC(void) { }
#endif

#if ARM7I_FUNCTION == 0x02fac7f0
void ARM7i_Nop_02FAC7F0(void) { }
#endif

#if ARM7I_FUNCTION == 0x02fac7f4
void ARM7i_Nop_02FAC7F4(void) { }
#endif

#if ARM7I_FUNCTION == 0x02fadce8
u32 ARM7i_GetTable4DC_02FADCE8(const struct ARM7iTable4DC* object, s32 index) { return object->entries[index]; }
#endif

#if ARM7I_FUNCTION == 0x02fadf80
void ARM7i_SetWord44_02FADF80(u32* object, u32 value) { object[0x44 / 4] = value; }
#endif

#if ARM7I_FUNCTION == 0x02faf0a4
u8 ARM7i_GetByte26_02FAF0A4(const u8* object) { return object[0x26]; }
#endif

#if ARM7I_FUNCTION == 0x02fafb5c
u32 ARM7i_GetWordE6C_02FAFB5C(const u32* object) { return object[0xe6c / 4]; }
#endif

#if ARM7I_FUNCTION == 0x02fafb64
void ARM7i_SetWord1148_02FAFB64(u8* object, u32 value) { *(u32*)(object + 0x1148) = value; }
#endif

#if ARM7I_FUNCTION == 0x02fb0298
void ARM7i_Nop_02FB0298(void) { }
#endif

#if ARM7I_FUNCTION == 0x02fb1e8c
void ARM7i_SetWord04_02FB1E8C(u32* object, u32 value) { object[0x4 / 4] = value; }
#endif

#if ARM7I_FUNCTION == 0x02fb96c4
u32 ARM7i_GetWord14_02FB96C4(const u32* object) { return object[0x14 / 4]; }
#endif

#if ARM7I_FUNCTION == 0x02fbac38
void ARM7i_SetLowByteClearHigh_02FBAC38(u8* pair, u8 value) { pair[1] = 0; pair[0] = value; }
#endif

#if ARM7I_FUNCTION == 0x02fbc844
void ARM7i_Nop_02FBC844(void) { }
#endif

#if ARM7I_FUNCTION == 0x02fbe904
void ARM7i_IgnoreFormat_02FBE904(const char* format, ...) { }
#endif

#if ARM7I_FUNCTION == 0x02fc3848
void ARM7i_Nop_02FC3848(void) { }
#endif

#if ARM7I_FUNCTION == 0x02fcc410
void ARM7i_Nop_02FCC410(void) { }
#endif

#if ARM7I_FUNCTION == 0x0304177c
u32 ARM7i_GetWord10_0304177C(const u32* object) { return object[0x10 / 4]; }
#endif

#if ARM7I_FUNCTION == 0x03041784
u32 ARM7i_GetWord08_03041784(const u32* object) { return object[0x8 / 4]; }
#endif

#if ARM7I_FUNCTION == 0x0304178c
s32 ARM7i_WordDifference10Minus14_0304178C(const s32* object) { return object[0x10 / 4] - object[0x14 / 4]; }
#endif
