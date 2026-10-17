#ifndef TEXT_DISPLAY_DESCRIPTOR_H
#define TEXT_DISPLAY_DESCRIPTOR_H

/* Shared loader configuration, whose last read is the record pointer +0x450.
 * The loader copies each 492-byte inline-icon bank into its OAM allocator.
 * Both banks and their OAM counts are zero in the four recovered descriptors;
 * all 984 bank bytes are capacity and receive no semantic-byte credit. */
typedef struct TextDisplayIconStyle {
    unsigned int characterTileIndex; /* +0x00 ORed into OBJ attribute2 */
    unsigned int color256;           /* +0x04 only low byte selects attr0 bit13 */
    unsigned int paletteBank;        /* +0x08 shifted into OBJ attr2 bits12..15 */
} TextDisplayIconStyle;

typedef struct TextDisplayDescriptor {
    unsigned int messageBufferBytes;       /* +0x000 rounded down to 32-byte allocation */
    unsigned char mainBgGlyphColors[4][2];  /* +0x004 four copied pairs of glyph color bases */
    unsigned char mainObjGlyphColors[4][2]; /* +0x00c same for main OBJ */
    unsigned char subBgGlyphColors[4][2];   /* +0x014 same for sub BG */
    unsigned char subObjGlyphColors[4][2];  /* +0x01c same for sub OBJ */
    void* mainBgScreenBases[4];             /* +0x024 null obtains hardware BG screen base */
    void* subBgScreenBases[4];              /* +0x034 same for sub engine */
    void* mainObjOamBase;                   /* +0x044 null obtains hardware main OAM */
    void* subObjOamBase;                    /* +0x048 null obtains hardware sub OAM */
    TextDisplayIconStyle mainIconStyles[41];/* +0x04c disabled zero capacity, uncredited */
    int mainIconOamFirst;                   /* +0x238 first eight-byte OAM slot */
    int mainIconOamCount;                   /* +0x23c allocator clamps to 0..128 */
    TextDisplayIconStyle subIconStyles[41]; /* +0x240 disabled zero capacity, uncredited */
    int subIconOamFirst;                    /* +0x42c first eight-byte OAM slot */
    int subIconOamCount;                    /* +0x430 allocator clamps to 0..128 */
    unsigned int messageValues[4];         /* +0x434 four interpreter value slots */
    int extraGlyphPixels;                  /* +0x444 added to glyph advance */
    int extraLinePixels;                   /* +0x448 added to font line height */
    int displayRecordCount;                /* +0x44c explicit 52-byte record count */
    void* displayRecords;                  /* +0x450 BG or OBJ records */
} TextDisplayDescriptor;
typedef char TextDisplayIconStyle_size_check[(sizeof(TextDisplayIconStyle)==12)?1:-1];
typedef char TextDisplayDescriptor_size_check[(sizeof(TextDisplayDescriptor)==1108)?1:-1];

#define TEXT_DISPLAY_UNIT_COLORS {{1,1},{1,1},{1,1},{1,1}}
#define TEXT_DISPLAY_COLOR15_FIRST {{15,1},{1,1},{1,1},{1,1}}
#endif
