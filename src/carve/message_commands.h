#pragma once
// Commands in message text: a 0x7f character, then one of these as a u16, then its operands
// (their kinds are in src/data/message_opcode_operand_kinds.c). KmsgInterp turns each one into a
// token, or into text for the MSG_INSERT ones, and ListWidget draws the tokens. The numbered ones
// have no known use: ListWidget ignores them.
enum MessageCommand {
    MSG_END = 0,
    MSG_NEWLINE = 1,
    MSG_COMMAND_2 = 2,
    MSG_COMMAND_3 = 3,
    MSG_COMMAND_4 = 4,
    MSG_COMMAND_5 = 5,
    MSG_COMMAND_6 = 6,
    MSG_COMMAND_7 = 7,
    MSG_ICON = 8,           // icon number, from 1
    MSG_INSERT_NUMBER = 9,  // index of the number
    MSG_ICON_SET2 = 10,     // icon number, drawn from icon 27 on
    MSG_SPACE = 11,         // width in pixels
    MSG_INSERT_TEXT = 12,   // index of the text
    MSG_INSERT_PLURAL = 13, // index of the number, singular text, plural text
    MSG_ALIGN_CENTER = 14,
    MSG_ALIGN_RIGHT = 15,
    MSG_COMMAND_16 = 16,
    MSG_STYLE = 17,         // text style
    MSG_SPAN_BEGIN = 18,    // text attached to the span; no newline until its end
    MSG_SPAN_END = 19,
    MSG_COMMAND_COUNT = 20
};
enum { MSG_OPERANDS_INVALID = -1 };
