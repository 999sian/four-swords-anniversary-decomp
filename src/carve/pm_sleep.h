#ifndef PM_SLEEP_H
#define PM_SLEEP_H

// NitroSDK's PM library (power management), as g_0201c480.cpp has it.

// What wakes the console up: PM_GoSleepMode's `trigger`.
enum {
    PM_TRIGGER_KEY = 0x01,
    PM_TRIGGER_RTC = 0x02,
    PM_TRIGGER_COVER_OPEN = 0x04,
    PM_TRIGGER_CARD = 0x08,           // the game card is pulled out
    PM_TRIGGER_CARTRIDGE = 0x10,      // the GBA slot's
    PM_BACKLIGHT_RECOVER_TOP = 0x40,  // not triggers: backlights to turn on again
    PM_BACKLIGHT_RECOVER_BOTTOM = 0x80
};

enum { PM_LCD_ALL = 2, PM_BACKLIGHT_OFF = 0, PM_LCD_POWER_ON = 1, PM_LED_ON = 1 };

// Bits of the interrupt registers (IE, IF).
enum {
    OS_IE_TIMER0 = 0x8,
    OS_IE_SPFIFO_RECV = 0x40000,  // a message from the ARM7
    OS_IE_CARD_IREQ = 0x100000    // the card was pulled out
};

// OS_GetBootType's results for a game that isn't run from a card.
enum { OS_BOOTTYPE_DOWNLOAD_MB = 2, OS_BOOTTYPE_NAND = 3 };

enum {
    DISPCNT_DISPLAY_MODE_MAIN = 0x30000,
    DISPCNT_DISPLAY_MODE_SUB = 0x10000
};

enum {
    PM_RETRY_CYCLES = 0x51d23,  // 10 ms
    PM_WAKE_CYCLES = 0x360000   // about 105 ms
};

struct PMCallback;

// The library's work area, data_0212b920.
struct PMWork {
    unsigned short initialized;
    unsigned short pad02;
    PMCallback* postSleepCallbacks;
    unsigned int wokeUp;           // +0x08  set by the ARM7's message when sleep mode ends
    unsigned int lcdOffVCount;     // +0x0C  frame counts
    unsigned int startVCount;      // +0x10
    unsigned int unk14;
    unsigned int unk18;
    PMCallback* preSleepCallbacks; // +0x1C
};
#define sPmWork (*(PMWork*)data_0212b920)

// The SDK's names for the functions PM_GoSleepMode uses.
#define PM_GoSleepMode         func_0201d038
#define PM_GetLCDPower         func_0201d550
#define PM_GetBackLight        func_0201cf10
#define PM_SetBackLight        func_0201cde0
#define PM_ForceToPowerOff     func_0201cea0
#define PMi_SetLCDPower        Cache_Sync
#define PMi_SetLED             func_0201cd30
#define PMi_SendSleepStart     func_0201cbc0
#define PMi_ExecuteList        func_0201d650
#define PMi_WaitVBlankCount    func_0201c884
#define PMi_StopDma            func_0201cf9c
#define OS_SetIrqMask          func_02016f1c
#define OS_DisableIrqMask      func_02016f78
#define OS_IsTickAvailable     func_02018efc
#define OS_GetBootType         func_020197d8
#define OS_SpinWaitSysCycles   func_02019780
#define OS_Halt                func_02019e64
#define OS_DisableInterrupts   func_02019704
#define OS_RestoreInterrupts   R1h_EnableIrq

#endif
