#pragma once
struct ModeState { unsigned char pad0[5]; unsigned char flags; unsigned char pad6[0x4b]; unsigned char active; };
struct ScreenState { unsigned char pad0[0x10]; unsigned char unk_10; unsigned char pad11[0x33]; unsigned char unk_44; };
