#pragma once
struct Screen9Row : ListItem {
    inline void configure(int x, int y, int enabled, int scroll, int top,
                          int row, int height, int columns, int index, const u8* config)
    {
        ListItem_Configure(this, x, y, enabled, scroll, top, row, height, columns, index, config);
    }
};
