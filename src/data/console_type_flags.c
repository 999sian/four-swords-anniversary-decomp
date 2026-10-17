/* func_02017f9c selects a word using the boot-information halfword at
 * 0x02fffc40 (func_020197d8). OS_GetConsoleType ORs it into 0x01800004.
 * These bit positions are established; product/model names are not. */
enum ConsoleTypeBootFlag {
    CONSOLE_BOOT_NO_FLAG = 0,
    CONSOLE_BOOT_BIT14 = 1u << 14,
    CONSOLE_BOOT_BIT15 = 1u << 15,
    CONSOLE_BOOT_BIT17 = 1u << 17,
    CONSOLE_BOOT_BIT18 = 1u << 18
};

#define gConsoleTypeFlagsByBootType data_020cd26c
/* semantic-data: boot-type flag contribution to the cached console type. */
unsigned int gConsoleTypeFlagsByBootType[5] = {
    CONSOLE_BOOT_NO_FLAG, CONSOLE_BOOT_BIT17, CONSOLE_BOOT_BIT14,
    CONSOLE_BOOT_BIT18, CONSOLE_BOOT_BIT15
};
