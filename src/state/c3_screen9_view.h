#pragma once
struct Screen9ListView { unsigned char pad0[0x98]; unsigned int scrollX; unsigned int scrollY; };
extern "C" void ListItem_Configure(...);
extern "C" void List_SetRowText(...);
template <class Data, class Item>
static inline void Screen9_InitRow(const Data* data, Item* items, int index, void* list)
{
    unsigned int offset = index * sizeof(Item);
    ListItem_Configure((Item*)(offset + (unsigned int)items), 0, 0, 1,
        index << 6, 0, index * 2, 32, 2, index, data->itemTab);
    List_SetRowText(list, (Item*)(offset + (unsigned int)items), data->blankRow);
}
