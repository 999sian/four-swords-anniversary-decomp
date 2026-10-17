/* toFullwidth indexes printableAscii[c - 32] for ASCII 32..126.
 * Ordinary glyphs use the Unicode fullwidth offset; space and the three quote
 * characters use the ROM's typographic substitutions. The final yen entry is
 * outside this consumer's range. Its original role is not established. */
enum FullwidthCodepoint {
    IDEOGRAPHIC_SPACE = 0x3000,
    LEFT_SINGLE_QUOTATION_MARK = 0x2018,
    RIGHT_SINGLE_QUOTATION_MARK = 0x2019,
    RIGHT_DOUBLE_QUOTATION_MARK = 0x201d,
    FULLWIDTH_YEN_SIGN = 0xffe5
};

typedef struct FullwidthCharacterTable {
    unsigned short printableAscii[95];
    unsigned short trailingYen;
    unsigned char zeroPadding[4];
} FullwidthCharacterTable;

#define FULLWIDTH(c) ((c) + 0xfee0)
#define gAsciiFullwidthCharacters data_020dd9d4
/* semantic-data: Unicode conversion table plus the preserved trailing extent. */
FullwidthCharacterTable gAsciiFullwidthCharacters = {
    {
        IDEOGRAPHIC_SPACE, FULLWIDTH('!'), RIGHT_DOUBLE_QUOTATION_MARK,
        FULLWIDTH('#'), FULLWIDTH('$'), FULLWIDTH('%'), FULLWIDTH('&'),
        RIGHT_SINGLE_QUOTATION_MARK,
        FULLWIDTH('('), FULLWIDTH(')'), FULLWIDTH('*'), FULLWIDTH('+'),
        FULLWIDTH(','), FULLWIDTH('-'), FULLWIDTH('.'), FULLWIDTH('/'),
        FULLWIDTH('0'), FULLWIDTH('1'), FULLWIDTH('2'), FULLWIDTH('3'),
        FULLWIDTH('4'), FULLWIDTH('5'), FULLWIDTH('6'), FULLWIDTH('7'),
        FULLWIDTH('8'), FULLWIDTH('9'), FULLWIDTH(':'), FULLWIDTH(';'),
        FULLWIDTH('<'), FULLWIDTH('='), FULLWIDTH('>'), FULLWIDTH('?'),
        FULLWIDTH('@'), FULLWIDTH('A'), FULLWIDTH('B'), FULLWIDTH('C'),
        FULLWIDTH('D'), FULLWIDTH('E'), FULLWIDTH('F'), FULLWIDTH('G'),
        FULLWIDTH('H'), FULLWIDTH('I'), FULLWIDTH('J'), FULLWIDTH('K'),
        FULLWIDTH('L'), FULLWIDTH('M'), FULLWIDTH('N'), FULLWIDTH('O'),
        FULLWIDTH('P'), FULLWIDTH('Q'), FULLWIDTH('R'), FULLWIDTH('S'),
        FULLWIDTH('T'), FULLWIDTH('U'), FULLWIDTH('V'), FULLWIDTH('W'),
        FULLWIDTH('X'), FULLWIDTH('Y'), FULLWIDTH('Z'), FULLWIDTH('['),
        FULLWIDTH('\\'), FULLWIDTH(']'), FULLWIDTH('^'), FULLWIDTH('_'),
        LEFT_SINGLE_QUOTATION_MARK, FULLWIDTH('a'), FULLWIDTH('b'), FULLWIDTH('c'),
        FULLWIDTH('d'), FULLWIDTH('e'), FULLWIDTH('f'), FULLWIDTH('g'),
        FULLWIDTH('h'), FULLWIDTH('i'), FULLWIDTH('j'), FULLWIDTH('k'),
        FULLWIDTH('l'), FULLWIDTH('m'), FULLWIDTH('n'), FULLWIDTH('o'),
        FULLWIDTH('p'), FULLWIDTH('q'), FULLWIDTH('r'), FULLWIDTH('s'),
        FULLWIDTH('t'), FULLWIDTH('u'), FULLWIDTH('v'), FULLWIDTH('w'),
        FULLWIDTH('x'), FULLWIDTH('y'), FULLWIDTH('z'), FULLWIDTH('{'),
        FULLWIDTH('|'), FULLWIDTH('}'), FULLWIDTH('~')
    },
    FULLWIDTH_YEN_SIGN,
    {0, 0, 0, 0}
};
