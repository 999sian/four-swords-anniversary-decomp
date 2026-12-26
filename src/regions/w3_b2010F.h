// w3_b2010F: PXI fifo / RTC / SND(ARM9) / TP, band 0x0201a064-0x0201c1e8. SDK code (pret NitroSDK-shaped).
#ifndef W3_B2010F_H
#define W3_B2010F_H
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef int BOOL;
#define TRUE 1
#define FALSE 0
#define NULL 0

typedef enum RTCWeek { RTC_WEEK_SUNDAY = 0, RTC_WEEK_MAX = 7 } RTCWeek;
typedef struct RTCDate { u32 year; u32 month; u32 day; RTCWeek week; } RTCDate;

// RTC raw registers as the ARM7 leaves them in the system work area (0x02fffde8)
typedef struct RTCRawDate {
    u32 year : 8; u32 month : 5; u32 dummy0 : 3;
    u32 day : 6; u32 dummy1 : 2; u32 week : 3; u32 dummy2 : 5;
} RTCRawDate;
typedef struct RTCRawTime {
    u32 hour : 6; u32 afternoon : 1; u32 dummy0 : 1;
    u32 minute : 7; u32 dummy1 : 1; u32 second : 7; u32 dummy2 : 9;
} RTCRawTime;
typedef struct RTCRawStatus2 {
    u16 intr_mode : 4; u16 dummy0 : 2; u16 intr2_mode : 1; u16 test : 1; u16 dummy1 : 8;
} RTCRawStatus2;
typedef struct RTCRawAlarm {
    u32 week : 3; u32 dummy0 : 3; u32 afternoon : 1; u32 enable_week : 1;
    u32 hour : 6; u32 dummy1 : 1; u32 enable_hour : 1;
    u32 minute : 7; u32 enable_minute : 1; u32 dummy2 : 8;
} RTCRawAlarm;
typedef struct RTCTime { u32 hour; u32 minute; u32 second; } RTCTime;
typedef struct RTCAlarmParam { RTCWeek week; u32 hour; u32 minute; u32 enable; } RTCAlarmParam;
#endif
