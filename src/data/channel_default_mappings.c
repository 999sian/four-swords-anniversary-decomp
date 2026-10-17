/* Original Chan_lookupDefault / LookupPair key-to-value records.
 * LookupPair reads each nonzero key and its unsigned value, returns the first
 * matching value through r3, and terminates on the zero key. The final
 * halfword is preserved for exact ownership; it is unread and uncredited.
 */
typedef struct ChannelDefaultMapping {
    unsigned short key;
    unsigned short mapped_value;
} ChannelDefaultMapping;

typedef struct ChannelDefaultMappingTable {
    ChannelDefaultMapping records[63];
    unsigned short stop_key;
    unsigned short unconsumed_trailing_halfword;
} ChannelDefaultMappingTable;

ChannelDefaultMappingTable data_0211a10c = {
    {
        { 67, 4 },
        { 3, 8 },
        { 2, 12 },
        { 72, 16 },
        { 73, 20 },
        { 1, 24 },
        { 18, 180 },
        { 71, 176 },
        { 4, 28 },
        { 83, 32 },
        { 84, 36 },
        { 85, 40 },
        { 86, 44 },
        { 81, 52 },
        { 79, 56 },
        { 75, 60 },
        { 77, 64 },
        { 80, 52 },
        { 78, 56 },
        { 74, 60 },
        { 76, 64 },
        { 26, 68 },
        { 27, 72 },
        { 24, 76 },
        { 25, 80 },
        { 30, 84 },
        { 31, 88 },
        { 28, 92 },
        { 29, 96 },
        { 6, 100 },
        { 5, 104 },
        { 34, 108 },
        { 19, 112 },
        { 20, 116 },
        { 62, 120 },
        { 7, 124 },
        { 10, 128 },
        { 8, 132 },
        { 9, 136 },
        { 11, 140 },
        { 37, 144 },
        { 33, 148 },
        { 23, 160 },
        { 32, 152 },
        { 21, 164 },
        { 22, 164 },
        { 89, 24 },
        { 90, 24 },
        { 87, 24 },
        { 91, 24 },
        { 38, 168 },
        { 45, 172 },
        { 47, 24 },
        { 48, 24 },
        { 49, 24 },
        { 50, 24 },
        { 51, 24 },
        { 52, 24 },
        { 54, 24 },
        { 55, 24 },
        { 56, 24 },
        { 57, 24 },
        { 53, 24 },
    },
    0,
    0
};
