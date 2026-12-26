#pragma once
// Names for the NitroSDK's PMi_SetLCDPower (Cache_Sync in g_0201c480.cpp): the LCDs' power and the power LED, which
// the ARM7 controls. PM commands to it fail while another one is under way, so they're sent until one is accepted.

struct PmLcdWork {                      // data_0212b920
    unsigned char  pad00[0x0c];
    unsigned int   lcdOffVBlank;        // +0x0c  frame in which the LCDs were last switched off, at first that of the setup
    unsigned int   initVBlank;          // +0x10  frame of the library's setup
    unsigned char  pad14[4];
    unsigned int   command10Value;      // +0x18  sent with PM command 0x10 when the LCDs come on
};
#define gPmLcdWork              ((PmLcdWork*)data_0212b920)

enum PMLCDPower { PM_LCD_POWER_OFF = 0, PM_LCD_POWER_ON = 1 };
enum PMLEDStatus {
    PM_LED_NONE = 0,                    // leave it as it is
    PM_LED_ON = 1,
    PM_LED_BLINK_HIGH = 2,
    PM_LED_BLINK_LOW = 3
};

enum {
    PM_LCD_OFF_FRAMES = 7,              // the LCDs stay off for longer than this, unless forced
    PM_LCD_INIT_FRAMES = 2,
    PM_RETRY_CYCLES = 0x51d23
};

#define REG_POWCNT              (*(volatile unsigned short*)0x4000304)
enum { POWCNT_LCD_ON = 1 };
#define HW_VBLANK_COUNT         (*(volatile unsigned int*)0x2fffc3c)    // frames, counted by the ARM7

#define OS_SpinWaitSysCycles    func_02019780
#define PM_WaitVBlankCount      func_0201c884       // until the next frame
#define PM_SetLED               R1g_Lookup          // (PMLEDStatus): sends it and waits for the answer
#define PM_SetLEDAsync          R1e_SelectMode      // (PMLEDStatus, callback, arg): only sends it
#define PM_SendCommand10        func_0201cee0       // (value): does nothing while the LCDs are off
