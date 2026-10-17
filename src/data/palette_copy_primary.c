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

PaletteCopyRecord data_020d4860[47] = {
    /* Original list head: data_020d4860 */
    { 37, 0, 28, 2 },
    /* Original list head: data_020d4864 */
    { 62, 0, 16, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d4868 */
    { 39, 0, 28, 2 },
    /* Original list head: data_020d486c */
    { 118, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d4870 */
    { 103, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d4874 */
    { 119, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d4878 */
    { 139, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d487c */
    { 102, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d4880 */
    { 115, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d4884 */
    { 117, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d4888 */
    { 98, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d488c */
    { 2, 0, 16, 5 },
    /* Original list head: data_020d4890 */
    { 140, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d4894 */
    { 141, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d4898 */
    { 101, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d489c */
    { 100, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d48a0 */
    { 113, 8, 8, 1 },
    /* Original list head: data_020d48a4 */
    { 113, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d48a8 */
    { 104, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d48ac */
    { 35, 0, 28, 2 },
    /* Original list head: data_020d48b0 */
    { 38, 0, 28, 2 },
    /* Original list head: data_020d48b4 */
    { 116, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d48b8 */
    { 53, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d48bc */
    { 97, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d48c0 */
    { 2, 0, 0, 5 },
    /* Original list head: data_020d48c4 */
    { 12, 0, 22, 1 },
    /* Original list head: data_020d48c8 */
    { 46, 0, 27, 3 },
    /* Original list head: data_020d48cc */
    { 30, 0, 31, 1 },
    /* Original list head: data_020d48d0 */
    { 0, 0, 23, 4 },
    /* Original list head: data_020d48d4 */
    { 34, 0, 31, 1 },
    /* Original list head: data_020d48d8 */
    { 99, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d48dc */
    { 96, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d48e0 */
    { 6, 0, 4, 1 },
    /* Original list head: data_020d48e4 */
    { 40, 0, 28, 2 },
    /* Original list head: data_020d48e8 */
    { 114, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d48ec */
    { 132, 0, 0, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d48f0 */
    { 36, 0, 28, 2 },
    /* Original list head: data_020d48f4 */
    { 114, 0, 0, PALETTE_COPY_CONTINUE(PALETTE_BANKS_SIXTEEN) },
    { 64, 0, 16, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d48fc */
    { 51, 0, 0, PALETTE_COPY_CONTINUE(PALETTE_BANKS_SIXTEEN) },
    { 50, 0, 16, PALETTE_BANKS_SIXTEEN },
    /* Original list head: data_020d4904 */
    { 56, 0, 0, PALETTE_COPY_CONTINUE(4) },
    { 55, 0, 4, 1 },
    /* Original list head: data_020d490c */
    { 1, 0, 0, PALETTE_COPY_CONTINUE(4) },
    { 1, 0, 16, 4 },
    /* Original list head: data_020d4914 */
    { 1, 0, 0, PALETTE_COPY_CONTINUE(4) },
    { 49, 0, 4, 2 },
};
