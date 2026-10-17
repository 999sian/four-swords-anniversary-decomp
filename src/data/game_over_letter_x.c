/* buildEnts selects a language-column row at a 64-byte stride and reads
 * one initial screen X per nonzero character in game_over_words.c. It
 * shifts X left12 into each animated letter's position; runEnts converts
 * it back into the OAM X field. Unread zero capacity receives no credit. */
#define GAME_OVER_LETTER_X { 20, 47, 73, 103, 135, 161, 187, 211 }
int data_020de1dc[9][16] = {
    GAME_OVER_LETTER_X, GAME_OVER_LETTER_X, GAME_OVER_LETTER_X,
    GAME_OVER_LETTER_X, GAME_OVER_LETTER_X,
    { 13, 29, 38, 61, 78, 101, 116, 144, 158, 178, 197, 217, 226 },
    { 3, 19, 28, 51, 68, 91, 106, 134, 148, 168, 187, 207, 216, 233 },
    { 3, 19, 28, 51, 68, 91, 106, 134, 148, 168, 187, 207, 216, 233 },
    GAME_OVER_LETTER_X
};
