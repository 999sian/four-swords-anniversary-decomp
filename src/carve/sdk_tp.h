// NitroSDK's touch panel library (TP), as far as g_0201a948.cpp uses it. The ARM7 samples the panel; the ARM9
// asks for that over PXI. Include after the u8/u16/u32 types.
#ifndef SDK_TP_H
#define SDK_TP_H

// Requests to the ARM7, bits 8-14 of a PXI word
enum {
    SPI_PXI_COMMAND_TP_SAMPLING = 0,
    SPI_PXI_COMMAND_TP_AUTO_ON = 1,
    SPI_PXI_COMMAND_TP_AUTO_OFF = 2,
    SPI_PXI_COMMAND_TP_AUTO_SAMPLING = 16    // not a request: the ARM7 has taken an automatic sample
};
#define SPI_PXI_RESULT_COMMAND_MASK 0x7f00u
#define SPI_PXI_END_BIT             0x01000000    // the last word of an answer

// The ARM7's answer, the low byte
enum {
    SPI_PXI_RESULT_SUCCESS = 0,
    SPI_PXI_RESULT_INVALID_PARAMETER = 2,
    SPI_PXI_RESULT_ILLEGAL_STATUS = 3,
    SPI_PXI_RESULT_EXCLUSIVE = 4
};

// What the game's callback is told
enum {
    TP_RESULT_SUCCESS = 0,
    TP_RESULT_INVALID_PARAMETER = 1,
    TP_RESULT_ILLEGAL_STATUS = 2,
    TP_RESULT_EXCLUSIVE = 3,
    TP_RESULT_PXI_BUSY = 4
};

// TPState::state
enum {
    TP_STATE_READY = 0,
    TP_STATE_AUTO_SAMPLING = 2
};

struct TPData {
    u16 x, y, touch, validity;
};

// Turns raw samples into pixels, for each axis: pixel = (raw - origin) / dotSize
struct TPCalibrateParam {
    s16 x0, y0;                 // the raw value at pixel 0, in quarters
    s16 xDotSize, yDotSize;     // raw units per pixel, 1/256 units
};

#define TP_RAW_MAX      0x1000  // samples are 12 bits
#define TP_LCD_WIDTH    0x100
#define TP_LCD_HEIGHT   0xC0

struct TPState {
    u32 initialized;
    void (*callback)(u32 command, u8 result, u8 index);
    TPData sample;              // the last single sample
    volatile u16 index;         // the newest entry of `samples`
    u16 reserved12;
    TPData* samples;            // ring buffer for automatic sampling
    volatile u16 count;         // its length
    u8 reserved1a[0x1c];
    volatile u16 state;
    volatile u16 errors;        // one bit per command
    volatile u16 busy;          // one bit per command: waiting for the ARM7
};

// The sample the ARM7 leaves in shared memory. It is only 2-byte aligned there, so it is copied as two halves.
#define TP_SHARED_SAMPLE 0x02ffffaa
struct TPSampleHalves { u16 low, high; };
struct TPPackedSample {
    u32 x:12;
    u32 y:12;
    u32 touch:1;
    u32 validity:2;
    u32 reserved:5;
};

#endif
