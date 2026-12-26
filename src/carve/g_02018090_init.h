#pragma once

// Set once R1e_BringUp has filled in the module info.
namespace bringup {
extern "C" const unsigned int g_e_02129b90;
// The initialised flag is the word just before the arena flags (0x02129b94).
extern "C" const unsigned int OSi_ArenaFlags[];
extern "C" const unsigned int data_02128b38[];
// OSi_ThreadInfo's object (0x02129938) runs on through the OS work area; the flag is in it.
// Row 1 (0x258 bytes on) starts with it.
extern "C" const unsigned int OSi_ThreadInfo[][0x258 / 4];
}
