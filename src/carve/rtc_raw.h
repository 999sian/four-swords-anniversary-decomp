#ifndef RTC_RAW_H
#define RTC_RAW_H
// RTC work area (g_02129d50) and the raw RTC data the ARM7 leaves at 0x02fffde8.
struct RtcWork {
    unsigned short init;
    unsigned short pad;
    unsigned int lock;
    void (*callback)(int result, void* arg);
    void* buffer[2];
    void* callbackArg;
    unsigned int command;
    unsigned int sequence;
    void (*interrupt)(void);
};
struct RtcRawDate { unsigned int year : 8; unsigned int month : 5; unsigned int : 3; unsigned int day : 6; unsigned int : 2; unsigned int week : 3; unsigned int : 5; };
struct RtcRawTime { unsigned int hour : 6; unsigned int afternoon : 1; unsigned int : 1; unsigned int minute : 7; unsigned int : 1; unsigned int second : 7; unsigned int : 9; };
struct RtcRawStatus2 { unsigned short intrMode : 4; unsigned short : 2; unsigned short intr2Mode : 1; unsigned short test : 1; unsigned short : 8; };
struct RtcRawAlarm { unsigned int week : 3; unsigned int : 4; unsigned int enableWeek : 1; unsigned int hour : 6; unsigned int afternoon : 1; unsigned int enableHour : 1; unsigned int minute : 7; unsigned int enableMinute : 1; unsigned int : 8; };
struct RtcRawDateTime { RtcRawDate date; RtcRawTime time; };
struct RtcOutDate { unsigned int year; unsigned int month; unsigned int day; unsigned int week; };
struct RtcOutTime { unsigned int hour; unsigned int minute; unsigned int second; };
struct RtcOutAlarm { unsigned int week; unsigned int hour; unsigned int minute; unsigned int enable; };

#define RTC_RAW_DATETIME ((RtcRawDateTime*)0x02fffde8)
#define RTC_RAW_STATUS2 ((RtcRawStatus2*)0x02fffdea)
#define RTC_RAW_ALARM ((RtcRawAlarm*)0x02fffdec)
#define rtcWork (*(RtcWork*)g_02129d50)
#endif
