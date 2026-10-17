#ifndef ARM7I_NATIVE_LEAF_TYPES_H
#define ARM7I_NATIVE_LEAF_TYPES_H
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed long s32;
struct ARM7iWords { u32 word00, word04, word08, word0c, word10; };
struct ARM7iHalfwords3 { u16 words[3]; };
struct ARM7iHalfwords9 { u16 words[9]; };
struct ARM7iAlignHalf { u8 prefix; u16 value; };
struct ARM7iAlignWord { u8 prefix; u32 value; };

/* Compile-time ARM7i field-view ABI checks; no owned storage. */
typedef char check_pointer[(sizeof(void*)) == 4 ? 1 : -1];
typedef char check_u8[(sizeof(u8)) == 1 ? 1 : -1];
typedef char check_u16[(sizeof(u16)) == 2 ? 1 : -1];
typedef char check_u32[(sizeof(u32)) == 4 ? 1 : -1];
typedef char check_s32[(sizeof(s32)) == 4 ? 1 : -1];
typedef char check_minimal_word_field_view[(sizeof(struct ARM7iWords)) == 20 ? 1 : -1];
typedef char check_halfword3_view[(sizeof(struct ARM7iHalfwords3)) == 6 ? 1 : -1];
typedef char check_halfword9_view[(sizeof(struct ARM7iHalfwords9)) == 18 ? 1 : -1];
typedef char check_halfword_alignment[((u32)&((struct ARM7iAlignHalf*)0)->value) == 2 ? 1 : -1];
typedef char check_word_alignment[((u32)&((struct ARM7iAlignWord*)0)->value) == 4 ? 1 : -1];
typedef char check_ARM7iWords_word00[((u32)&((struct ARM7iWords*)0)->word00) == 0 ? 1 : -1];
typedef char check_ARM7iWords_word04[((u32)&((struct ARM7iWords*)0)->word04) == 4 ? 1 : -1];
typedef char check_ARM7iWords_word08[((u32)&((struct ARM7iWords*)0)->word08) == 8 ? 1 : -1];
typedef char check_ARM7iWords_word0c[((u32)&((struct ARM7iWords*)0)->word0c) == 12 ? 1 : -1];
typedef char check_ARM7iWords_word10[((u32)&((struct ARM7iWords*)0)->word10) == 16 ? 1 : -1];
#endif
