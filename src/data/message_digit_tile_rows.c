/* Original Msg_DrawDigits copies nine rows of six unsigned tilemap words.
 * Each fixed-loop iteration loads all six halfwords, advances by 12 bytes,
 * and stores into six adjacent columns with a 32-word destination row stride.
 * Destination buffer storage and selector validity stay outside this array. */
typedef char MessageTileWordIs2Bytes[sizeof(unsigned short) == 2 ? 1 : -1];

unsigned short data_020cf868[9][6] = {
    {53, 54, 54, 54, 54, 55},
    {51, 56, 74, 12, 12, 52},
    {2101, 2102, 2102, 2102, 2102, 2103},
    {53, 54, 54, 54, 54, 55},
    {51, 57, 74, 12, 12, 52},
    {2101, 2102, 2102, 2102, 2102, 2103},
    {53, 54, 54, 54, 54, 55},
    {51, 58, 74, 12, 12, 52},
    {2101, 2102, 2102, 2102, 2102, 2103}
};
