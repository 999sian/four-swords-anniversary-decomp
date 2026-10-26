#pragma once
struct Screen9ListView { unsigned char pad0[0x98]; unsigned int scrollX; unsigned int scrollY; };

extern "C" void ListItem_Configure(...);
extern "C" void List_SetRowText(...);

// Configure a row and install its initial text together.
template <typename Item, typename Data>
static inline void Screen9_ConfigureRow(const Data* data, Item* items, unsigned int offset, int index, void* list)
{
    ListItem_Configure((Item*)(offset + (unsigned int)items), 0, 0, 1,
        index << 6, 0, index * 2, 32, 2, index, data->itemTab);
    List_SetRowText(list, (Item*)(offset + (unsigned int)items), data->blankRow);
}
