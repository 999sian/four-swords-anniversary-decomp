#pragma once
// NitroSDK's string conversion (std_unicode): func_0201e4c4 and func_0201e6f8 in g_0201e4c4.cpp.
#define STD_ConvertStringSjisToUnicode func_0201e4c4
#define STD_ConvertStringUnicodeToSjis func_0201e6f8

typedef enum STDResult {
    STD_RESULT_SUCCESS = 0,
    STD_RESULT_ERROR = 1,
    STD_RESULT_INVALID_PARAM = 2,
    STD_RESULT_INVALID_CHARACTER = 3
} STDResult;

enum {
    STD_LENGTH_UNLIMITED = 0x7fffffff,
    SJIS_CHAR_BUFFER = 4,           // room a callback has for one converted character

    // Unicode's private use area holds Shift-JIS's user-defined characters: 188 per lead byte, from 0xF0 on
    UNICODE_PRIVATE_BEGIN = 0xe000,
    UNICODE_PRIVATE_END = 0xf8ff,
    SJIS_USER_LEAD_BYTE = 0xf0,
    SJIS_TRAILS_PER_LEAD = 188,
    SJIS_TRAIL_BYTE = 0x40,
    SJIS_TRAILS_BEFORE_7F = 0x3f    // trail byte 0x7F isn't used
};

// The table of all other characters covers five ranges of Unicode, one after the other: two bytes per
// character, the second 0 for single-byte ones, both 0 if Shift-JIS doesn't have it.
enum { UNICODE_RANGES = 5 };
#define sUnicodeRanges      data_020cd658
#define sUnicodeToSjisTable data_020dfbec

// The other way: ASCII is the same, the half-width katakana are in one block, and a table has the two-byte
// characters: 0xC0 per lead byte (0x81-0x9F, then 0xE0-0xFC), 0 if Unicode doesn't have it.
enum {
    UNICODE_CHAR_BUFFER = 4,        // as SJIS_CHAR_BUFFER
    SJIS_ASCII_LAST = 0x7e,
    SJIS_KATAKANA_FIRST = 0xa1,
    SJIS_KATAKANA_LAST = 0xdf,
    SJIS_KATAKANA_TO_UNICODE = 0xff61 - SJIS_KATAKANA_FIRST,
    SJIS_LEAD_FIRST = 0x81,
    SJIS_LEAD_HIGH_FIRST = 0xe0,
    SJIS_LEAD_GAP = 0x40,           // from after 0x9F to 0xE0
    SJIS_TABLE_ROW = 0xc0
};
#define sSjisToUnicodeTable data_020dfbf0
