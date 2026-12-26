#pragma once
#include "mm5.h"
struct MM5IconNameState {
    u8 pad00[0x3c]; u32 active;
    u8 pad40[0x90]; u32 d0:2, restD0:30;
    u8 padD4[0x30]; u32 c104:2, rest104:30;
    u8 pad108[0x30]; u32 c138:2, rest138:30;
};
struct MM5IconResource { u8 pad00[0x1a8]; u32 tableOffset; };
struct MM5IconRecord {
    u8 pad00[0x14]; u8 c14;
    u8 pad15[0x18]; u8 c2d;
    u8 pad2e[4]; u8 c32;
};
struct MM5IconColors { u8 c0, c1, c2, c3; };
struct MM5IconColorBytes { u8 c[4]; };
static inline MM5IconRecord* MM5Icon_GetRecord(MM5IconResource* res, int i)
{
    u32* table = (u32*)((u8*)res + res->tableOffset);
    return (MM5IconRecord*)((u8*)res + table[i]);
}
static inline MM5IconRecord* MM5Icon_GetFileRecord(MM5IconResource* res, int file)
{
    u32* table = (u32*)((u8*)res + res->tableOffset);
    return (MM5IconRecord*)((u8*)res + table[file + 0x34]);
}
extern "C" u8 g_0212c9a8[];
extern "C" u8 data_020dc668[];
static inline void MM5Icon_ApplyColors(MM5IconRecord* rec, int index)
{
    MM5IconColors colors = *(MM5IconColors*)data_020dc668;
    rec->c14 = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->d0] | 0x80;
    if (index == 1)
        rec->c2d = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->c104] | 0x80;
    if (index == 2) {
        rec->c2d = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->c104] | 0x80;
        rec->c32 = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->c138] | 0x80;
    }
}
static inline void MM5Icon_PaintFile(MM5IconRecord* rec, int index, MM5IconColors colors)
{
    rec->c14 = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->d0] | 0x80;
    if (index == 1)
        rec->c2d = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->c104] | 0x80;
    if (index == 2) {
        rec->c2d = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->c104] | 0x80;
        rec->c32 = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->c138] | 0x80;
    }
}
static inline void MM5Icon_UpdateFile(MM5IconResource* res, int index)
{
    MM5IconRecord* rec = MM5Icon_GetFileRecord(res, index);
    MM5IconColors colors = *(MM5IconColors*)data_020dc668;
    rec->c14 = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->d0] | 0x80;
    if (index == 1)
        rec->c2d = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->c104] | 0x80;
    if (index == 2) {
        rec->c2d = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->c104] | 0x80;
        rec->c32 = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->c138] | 0x80;
    }
}
static inline void MM5Icon_UpdateLayouts(void)
{
    MM5IconResource* resource;
    int index;
    u32 tableOffset;
    MM5IconRecord* rec;
    resource = *(MM5IconResource**)REGW(0x02171e1c, 0x02171dfc, 0x02171edc);
    index = *(u8*)REGW(0x0212c7c8, 0x0212c7a8, 0x0212c888) - 2;
    if (index < 0)
        index = 0;
    tableOffset = resource->tableOffset;
    rec = (MM5IconRecord*)((u8*)resource + ((u32*)((u8*)resource + tableOffset))[0x34 + index]);
    MM5IconColors colors = *(MM5IconColors*)data_020dc668;
    rec->c14 = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->d0] | 0x80;
    if (index == 1)
        rec->c2d = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->c104] | 0x80;
    if (index == 2) {
        rec->c2d = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->c104] | 0x80;
        rec->c32 = ((u8*)&colors)[((MM5IconNameState*)g_0212c9a8)->c138] | 0x80;
    }
}
