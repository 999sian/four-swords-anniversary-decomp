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
#endif
