#pragma once
extern "C" void ListItem_Configure(...);
static inline void Screen9_ConfigureRow(int index, void* items, const void* config)
{
    unsigned int offset = index * 0x68;
    ListItem_Configure((void*)((unsigned int)items + offset), 0, 0, 1,
        index << 6, 0, index * 2, 32, 2, index, config);
}
