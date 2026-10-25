extern "C" void ListItem_Configure(...);
static inline void Screen9_InitRow(const void* config, void* row, int index)
{
    ListItem_Configure(row, 0, 0, 1, index << 6, 0, index * 2, 32, 2, index, config);
}
