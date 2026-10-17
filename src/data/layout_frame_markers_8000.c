/* Original Layout_EmitFrames sentinel tables.
 * Four unsigned halfwords per genuine record: key compared with MapTileAt2;
 * class and subtype truncated into object bytes +8/+9; parameter split into
 * object bytes +0xa/+0xb. Class also indexes the existing class mapping.
 * The stop key is read only to terminate the scan. The following halfword
 * is retained for exact ownership but is unconsumed and receives no credit.
 */
typedef struct LayoutFrameMarker {
    unsigned short lookup_key;
    unsigned short class_source;
    unsigned short subtype_source;
    unsigned short parameter_source;
} LayoutFrameMarker;

typedef struct LayoutFrameMarkers10 {
    LayoutFrameMarker records[10];
    unsigned short stop_key;
    unsigned short unconsumed_trailing_halfword;
} LayoutFrameMarkers10;

LayoutFrameMarkers10 data_020cd744 = {
    {
        { 37, 6, 41, 0 },
        { 38, 6, 41, 1 },
        { 39, 6, 41, 2 },
        { 43, 6, 53, 1 },
        { 2654, 6, 53, 1 },
        { 44, 6, 53, 0 },
        { 2655, 6, 53, 0 },
        { 379, 6, 87, 0 },
        { 380, 6, 87, 1 },
        { 381, 6, 87, 2 },
    },
    65535,
    0
};

