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

/* The intervening word has no proven consumer and receives no review credit. */
typedef struct PaletteObjectCopyLists {
    PaletteCopyRecord beforeUnreviewedWord[3];
    unsigned int unreviewedWord;
    PaletteCopyRecord afterUnreviewedWord[24];
} PaletteObjectCopyLists;
typedef char PaletteObjectCopyLists_size_check[(sizeof(PaletteObjectCopyLists)==112)?1:-1];
PaletteObjectCopyLists data_020d49ac = {
  {
    /* Original list head: data_020d49ac */
    { 1, 0, 16, PALETTE_COPY_CONTINUE(PALETTE_BANKS_SIXTEEN) },
    { 2, 0, 16, PALETTE_COPY_CONTINUE(5) },
    { 0, 0, 23, 4 },
  },
  0x011f0003, /* original unreviewed bytes03 00 1f 01 */
  {
    /* Original list head: data_020d49bc */
    { 46, 0, 0, PALETTE_COPY_CONTINUE(12) },
    { 47, 0, 16, PALETTE_COPY_CONTINUE(12) },
    { 0, 0, 23, PALETTE_COPY_CONTINUE(1) },
    { 48, 0, 28, 4 },
    /* Original list head: data_020d49cc */
    { 44, 0, 0, PALETTE_COPY_CONTINUE(PALETTE_BANKS_SIXTEEN) },
    { 2, 0, 16, PALETTE_COPY_CONTINUE(5) },
    { 45, 0, 20, PALETTE_COPY_CONTINUE(8) },
    { 1, 12, 17, PALETTE_COPY_CONTINUE(1) },
    { 0, 0, 28, 4 },
    /* Original list head: data_020d49e0 */
    { 65, 0, 0, PALETTE_COPY_CONTINUE(PALETTE_BANKS_SIXTEEN) },
    { 66, 0, 16, PALETTE_COPY_CONTINUE(PALETTE_BANKS_SIXTEEN) },
    { 0, 0, 23, PALETTE_COPY_CONTINUE(4) },
    { 46, 6, 27, PALETTE_COPY_CONTINUE(1) },
    { 46, 22, 28, 1 },
    /* Original list head: data_020d49f4 */
    { 67, 0, 0, PALETTE_COPY_CONTINUE(PALETTE_BANKS_SIXTEEN) },
    { 66, 0, 16, PALETTE_COPY_CONTINUE(PALETTE_BANKS_SIXTEEN) },
    { 0, 0, 23, PALETTE_COPY_CONTINUE(4) },
    { 46, 6, 27, PALETTE_COPY_CONTINUE(1) },
    { 46, 22, 28, 1 },
    /* Original list head: data_020d4a08 */
    { 68, 0, 0, PALETTE_COPY_CONTINUE(PALETTE_BANKS_SIXTEEN) },
    { 66, 0, 16, PALETTE_COPY_CONTINUE(PALETTE_BANKS_SIXTEEN) },
    { 0, 0, 23, PALETTE_COPY_CONTINUE(4) },
    { 46, 6, 27, PALETTE_COPY_CONTINUE(1) },
    { 46, 22, 28, 1 },
  }
};
