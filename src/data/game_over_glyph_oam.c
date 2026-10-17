/* sizeValid(column) selects bank1 only for columns5,6,7; bank0 otherwise.
 * buildEnts searches codepoint words at a 12-byte stride until a zero key.
 * runEnts adds characterTileIndex to OBJ tile0x180 and ORs fixed attribute
 * bits with its animated X/Y coordinates to write OAM attr0/attr1.
 * Unused zero records and a terminator's unread fields receive no credit. */
typedef struct GameOverGlyphOam {
    unsigned int codepoint;
    unsigned int characterTileIndex;
    unsigned int fixedAttribute01;
} GameOverGlyphOam;
typedef char GameOverGlyphOam_size_check[(sizeof(GameOverGlyphOam) == 12) ? 1 : -1];
enum {
    GAME_OVER_OAM_SIZE_CODE_1 = 1u << 30,
    GAME_OVER_OAM_SIZE_CODE_2 = 2u << 30,
    GAME_OVER_OAM_SHAPE_VERTICAL = 2u << 14
};
GameOverGlyphOam data_020ddecc[2][16] = {
    {
        { 'G', 0, GAME_OVER_OAM_SIZE_CODE_2 },
        { 'A', 16, GAME_OVER_OAM_SIZE_CODE_2 },
        { 'M', 32, GAME_OVER_OAM_SIZE_CODE_2 },
        { 'E', 48, GAME_OVER_OAM_SIZE_CODE_2 },
        { 'O', 64, GAME_OVER_OAM_SIZE_CODE_2 },
        { 'V', 80, GAME_OVER_OAM_SIZE_CODE_2 },
        { 'R', 96, GAME_OVER_OAM_SIZE_CODE_2 },
        { 0, 0, 0 }
    },
    {
        { 'F', 0, GAME_OVER_OAM_SIZE_CODE_2 | GAME_OVER_OAM_SHAPE_VERTICAL },
        { 'I', 8, GAME_OVER_OAM_SIZE_CODE_1 | GAME_OVER_OAM_SHAPE_VERTICAL },
        { 'N', 12, GAME_OVER_OAM_SIZE_CODE_2 | GAME_OVER_OAM_SHAPE_VERTICAL },
        { 'D', 20, GAME_OVER_OAM_SIZE_CODE_2 },
        { 'E', 36, GAME_OVER_OAM_SIZE_CODE_2 | GAME_OVER_OAM_SHAPE_VERTICAL },
        { 'L', 100, GAME_OVER_OAM_SIZE_CODE_2 | GAME_OVER_OAM_SHAPE_VERTICAL },
        { 'A', 52, GAME_OVER_OAM_SIZE_CODE_2 },
        { 'P', 44, GAME_OVER_OAM_SIZE_CODE_2 | GAME_OVER_OAM_SHAPE_VERTICAL },
        { 'R', 68, GAME_OVER_OAM_SIZE_CODE_2 },
        { 'T', 84, GAME_OVER_OAM_SIZE_CODE_2 },
        { 0, 0, 0 }
    }
};
