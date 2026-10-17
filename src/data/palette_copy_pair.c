/* func_02029b38 selects an original list head and walks four-byte records
 * until bit7 of bankCountAndMore clears. Resource IDs pass through the
 * existing palette variant maps before GameContext::getData resolves them.
 * sourceOffset16Bytes scales by16; destinationBank and bankCount scale by32
 * in a5_2029c60. A zero encoded count means16 banks. Bits4..6 are ignored
 * by the consumer and zero in every reviewed record. Original resource0
 * with count4 selects four actor palettes using actor flags and32-byte banks. */
typedef struct PaletteCopyRecord {
    unsigned char resourceId;
    unsigned char sourceOffset16Bytes;
    unsigned char destinationBank;
    unsigned char bankCountAndMore;
} PaletteCopyRecord;
typedef char PaletteCopyRecord_size_check[(sizeof(PaletteCopyRecord)==4)?1:-1];
enum { PALETTE_BANKS_SIXTEEN = 0, PALETTE_COPY_MORE = 0x80 };
#define PALETTE_COPY_CONTINUE(bankCount) ((bankCount) | PALETTE_COPY_MORE)

PaletteCopyRecord data_020d4adc[9] = {
    /* Original list head: data_020d4adc */
    { 57, 0, 0, PALETTE_COPY_CONTINUE(PALETTE_BANKS_SIXTEEN) },
    { 1, 0, 16, PALETTE_COPY_CONTINUE(PALETTE_BANKS_SIXTEEN) },
    { 2, 0, 16, PALETTE_COPY_CONTINUE(4) },
    { 0, 0, 23, PALETTE_COPY_CONTINUE(4) },
    { 61, 10, 21, PALETTE_COPY_CONTINUE(1) },
    { 35, 0, 29, PALETTE_COPY_CONTINUE(1) },
    { 36, 0, 30, PALETTE_COPY_CONTINUE(1) },
    { 71, 0, 20, PALETTE_COPY_CONTINUE(1) },
    { 37, 0, 31, 1 },
};
