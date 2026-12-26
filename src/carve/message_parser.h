#pragma once
// The message-text parser (g_020a2380.cpp): splits a text into runs of plain characters and commands
// (message_commands.h), and passes each to a ParserProvider. KmsgInterp is the provider for messages.
//
// MsgParser's flags:
//   active  set by MSG_END: the text is over
//   error   an unknown or broken command
//   busy    inside MsgParser_Parse
//   stop    MsgParser_Stop was called
//   nested  between MSG_SPAN_BEGIN and MSG_SPAN_END

enum { MSG_COMMAND_MARK = 0x7f };   // the character before a command

// Names for what the game's symbols only know by address.
#define MsgParser_Parse             func_020a2430    // (parser, text, provider)
#define MsgParser_Stop              func_020a25f8
#define MsgParser_Reset             func_020a260c
#define MsgParser_ParseCommand      func_020a2634    // (parser, provider)

#define Cursor_Set                  _ZN6Cursor3setEP8EncodingPKci    // (cursor, encoding, text, bytes)
#define Cursor_Peek                 _ZN6Cursor4peekEPi               // (cursor, out: the character's bytes)
