#pragma once

// Loader state words used by func_02012264: [9] is the reserved arena's start, [10] its capacity.
namespace loader {
struct LoaderState {
    unsigned int unk_0x00[9];
    unsigned int arenaStart;
    unsigned int capacity;
};
extern "C" LoaderState data_021bfae0;
inline unsigned int* ArenaStart() {
    unsigned int* start = &data_021bfae0.arenaStart;
    return start;
}
inline unsigned int* ArenaCapacity() {
    return &data_021bfae0.capacity;
}
}
