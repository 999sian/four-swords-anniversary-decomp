#pragma once
extern "C" void ListItem_Configure(...);
struct Screen9Row {
    unsigned char data[0x68];
    inline void configure(int x, int y, int enabled, int scroll, int top,
                          int row, int height, int columns, int index, const unsigned char* config)
    {
        ListItem_Configure(this, x, y, enabled, scroll, top, row, height, columns, index, config);
    }
};
