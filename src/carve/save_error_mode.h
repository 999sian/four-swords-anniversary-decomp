// Main mode 11 (g_020c7da0.cpp): the screen shown when the save file can't be used.
#ifndef SAVE_ERROR_MODE_H
#define SAVE_ERROR_MODE_H

// What func_02056ee0 returns: the first word of the save state (g_0205614c.cpp)
enum SaveStatus {
    SAVE_STATUS_OK = 0,
    SAVE_STATUS_UNREADABLE = 1,     // neither the save file nor its backup is any good
    SAVE_STATUS_FATAL_3 = 3,        // a new save file is made, as for SAVE_STATUS_UNREADABLE
    SAVE_STATUS_FATAL_4 = 4         // nothing can be done: the message stays up
};

// g_0212c4dc. In the first two the player presses A, a new save file is made, and the screen fades out.
enum SaveErrorPhase {
    SAVE_ERROR_PHASE_UNREADABLE = 0,    // waits for A
    SAVE_ERROR_PHASE_RENEW = 1,         // makes the new save file
    SAVE_ERROR_PHASE_FADE_OUT = 2,
    // The same three for SAVE_STATUS_FATAL_3, which also calls arm9i_021870e0 on the dataPub archive first
    SAVE_ERROR_PHASE_FATAL_3 = 10,
    SAVE_ERROR_PHASE_FATAL_3_RENEW = 11,
    SAVE_ERROR_PHASE_FATAL_3_FADE_OUT = 12,
    SAVE_ERROR_PHASE_LEAVE = 20,        // no error: leaves at once
    SAVE_ERROR_PHASE_STOPPED = 0xff
};

#define SAVE_ERROR_MSG_STOPPED 0x7f1
#define SAVE_ERROR_MSG_RENEW   0x7f3    // the save file has to be made again
#define SAVE_ERROR_MSG_WORKING 0x7f7    // shown while the new one is made
#define SAVE_ERROR_WAIT_FRAMES 0xb4     // before A is accepted
#define SAVE_ERROR_RENEW_FRAMES 0x78    // how long SAVE_ERROR_MSG_WORKING stays...
#define SAVE_ERROR_RENEW_AT     60      // ...and with how many of them left the file is made

// Where func_020c83dc draws the A button prompt; at the hidden x it is off the screen
#define A_PROMPT_X        0xe0
#define A_PROMPT_X_HIDDEN 0x140
#define A_PROMPT_Y        0x94

#define MESSAGE_TILEMAP_SIZE  0x600
#define MESSAGE_TILEMAP_BLANK 5

#endif
