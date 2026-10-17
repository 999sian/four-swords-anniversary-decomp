/* Actor_UpdateD selects one unsigned byte with Rand32 & 7 and stores it
 * at actor+0x18 before calling Actor_UpdateI. Actor_UpdateE's flagged
 * movement branch decrements this count after duration+0x70 becomes zero;
 * a nonzero remainder selects state 13, while zero calls Actor_EnterDeath2.
 * Duplicate counts retain the original eight-selector multiplicities. */
unsigned char data_020d0a42[8] = { 3, 4, 5, 3, 4, 6, 3, 4 };
