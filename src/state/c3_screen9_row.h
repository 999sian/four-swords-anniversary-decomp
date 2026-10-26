#pragma once

extern "C" void ListItem_Configure(...);
extern "C" void List_SetRowText(...);
enum Screen9RowIndex { Screen9Row_First = 0, Screen9Row_End = 16 };
template<class Item>
static inline void Screen9_InitRow(Screen9RowIndex index, const Item* items, const unsigned char* config, void* list, const char* blank)
{
    unsigned int off = index * sizeof(Item);
    ListItem_Configure((Item*)(off + (unsigned int)items), 0, 0, 1,
        index << 6, 0, index * 2, 32, 2, index, config);
    List_SetRowText(list, (Item*)(off + (unsigned int)items), blank);
}
