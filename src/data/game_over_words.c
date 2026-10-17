/* NitroMain's regional language producer and GameContext::getLanguage
 * select columns0..8. buildEnts reads 16-halfword rows until a zero
 * character, then maps each character through the selected glyph bank.
 * Unread zero capacity after each terminator receives no semantic credit. */
#define GAME_OVER_WORD { 'G', 'A', 'M', 'E', 'O', 'V', 'E', 'R', 0 }
#define FIN_DE_LA_PARTIE_WORD { 'F', 'I', 'N', 'D', 'E', 'L', 'A', 'P', 'A', 'R', 'T', 'I', 'E', 0 }
#define FIN_DE_LA_PARTIDA_WORD { 'F', 'I', 'N', 'D', 'E', 'L', 'A', 'P', 'A', 'R', 'T', 'I', 'D', 'A', 0 }
unsigned short data_020ddd8c[9][16] = {
    GAME_OVER_WORD, GAME_OVER_WORD, GAME_OVER_WORD,
    GAME_OVER_WORD, GAME_OVER_WORD, FIN_DE_LA_PARTIE_WORD,
    FIN_DE_LA_PARTIDA_WORD, FIN_DE_LA_PARTIDA_WORD, GAME_OVER_WORD
};
