#pragma once
// hides each entry's three layers (the two of the table and the entry's own)
static inline void A3_HideLayers(TileBlock* layers, const u8 (*idx)[2])
{
    for (int n = 0; n < 3; n++) {
        layers[idx[n][0]].visible = 0;
        layers[idx[n][1]].visible = 0;
        layers[(u8)n].visible = 0;
    }
}
