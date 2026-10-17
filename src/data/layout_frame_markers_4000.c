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

typedef struct LayoutFrameMarkers12 {
    LayoutFrameMarker records[12];
    unsigned short stop_key;
    unsigned short unconsumed_trailing_halfword;
} LayoutFrameMarkers12;

LayoutFrameMarkers12 data_020cd798 = {
    {
        { 33, 6, 41, 0 },
        { 34, 6, 41, 1 },
        { 35, 6, 41, 2 },
        { 41, 6, 53, 1 },
        { 1249, 6, 53, 1 },
        { 1251, 6, 53, 1 },
        { 42, 6, 53, 0 },
        { 1250, 6, 53, 0 },
        { 1252, 6, 53, 0 },
        { 379, 6, 87, 0 },
        { 380, 6, 87, 1 },
        { 381, 6, 87, 2 },
    },
    65535,
    0
};

