#pragma once
struct ModeState { unsigned char pad0[5]; unsigned char flags; unsigned char pad6[0x4b]; unsigned char active; };
struct ScreenState { unsigned char pad0[0x10]; unsigned char unk_10; unsigned char pad11[0x33]; unsigned char unk_44; };
struct Mode2Tick { unsigned short count, timer; unsigned char pad4[0xd]; unsigned char paused, finished, flag13, flag14; };
struct Mode2Screen { unsigned char mode; unsigned char pad1[0xb]; unsigned char flagc; };
