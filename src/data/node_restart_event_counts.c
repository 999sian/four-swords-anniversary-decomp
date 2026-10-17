/* Original Node_Roll selects Rand32 & 3 and stores byte +0x72.
 * Gated Node_Move restart events decrement it; zero calls Node_Roll. */
unsigned char data_020cffac[4] = {3, 4, 4, 5};
