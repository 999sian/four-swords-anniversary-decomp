#pragma once

enum Screen9RowIndex { Screen9Row_First = 0, Screen9Row_End = 16 };
static inline void Screen9_InitRow(Screen9RowIndex index, const ListItem* items, const u8* config)
{
    u32 off = index * sizeof(ListItem);
    ListItem_Configure((ListItem*)(off + (u32)items), 0, 0, 1,
        index << 6, 0, index * 2, 32, 2, index, config);
    List_SetRowText(g_list, (ListItem*)(off + (u32)items), data_021250c8.blankRow);
}
