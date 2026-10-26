#pragma once
struct Screen9ListView { unsigned char pad0[0x98]; unsigned int scrollX; unsigned int scrollY; };
static inline void Screen9_InitRow(const Screen9Data* data, ListItem* items, int index)
{
    unsigned int offset = index * sizeof(ListItem);
    ListItem_Configure((ListItem*)(offset + (unsigned int)items), 0, 0, 1,
        index << 6, 0, index * 2, 32, 2, index, data->itemTab);
    List_SetRowText(g_list, (ListItem*)(offset + (unsigned int)items), data->blankRow);
}
