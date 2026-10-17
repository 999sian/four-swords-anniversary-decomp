/* Original Pad_BitMask copies all 32 bytes, selects (input & 0xe0) >> 5,
 * and shifts the selected word by input & 31, with 32-bit truncation. */
unsigned int data_020d42b4[8] = {1, 3, 7, 15, 31, 63, 127, 255};
