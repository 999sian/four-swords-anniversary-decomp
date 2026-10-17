#ifndef ARM7I_NEXT3_LEAF_TYPES_H
#define ARM7I_NEXT3_LEAF_TYPES_H
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16;
typedef unsigned long u32; typedef signed long s32;
/* Minimum caller-owned field views, not complete SDK object declarations. */
struct ARM7iSelectorPrefix { u8 reserved[40]; u32 selector; };
struct ARM7iSplitEntryPrefix { u8 reserved[20]; u16 high; u8 reserved22[4]; u16 low; };
struct ARM7iAlignHalf3 { u8 prefix; u16 value; };
struct ARM7iAlignWord3 { u8 prefix; u32 value; };
typedef char check3_pointer[(sizeof(void*)) == 4 ? 1 : -1];
typedef char check3_u8[(sizeof(u8)) == 1 ? 1 : -1];
typedef char check3_s8[(sizeof(s8)) == 1 ? 1 : -1];
typedef char check3_u16[(sizeof(u16)) == 2 ? 1 : -1];
typedef char check3_u32[(sizeof(u32)) == 4 ? 1 : -1];
typedef char check3_s32[(sizeof(s32)) == 4 ? 1 : -1];
typedef char check3_selector_prefix[(sizeof(struct ARM7iSelectorPrefix)) == 44 ? 1 : -1];
typedef char check3_entry_prefix[(sizeof(struct ARM7iSplitEntryPrefix)) == 28 ? 1 : -1];
typedef char check3_halfword_alignment[((u32)&((struct ARM7iAlignHalf3*)0)->value) == 2 ? 1 : -1];
typedef char check3_word_alignment[((u32)&((struct ARM7iAlignWord3*)0)->value) == 4 ? 1 : -1];
typedef char check3_selector[((u32)&((struct ARM7iSelectorPrefix*)0)->selector) == 40 ? 1 : -1];
typedef char check3_entry_high[((u32)&((struct ARM7iSplitEntryPrefix*)0)->high) == 20 ? 1 : -1];
typedef char check3_entry_low[((u32)&((struct ARM7iSplitEntryPrefix*)0)->low) == 26 ? 1 : -1];
#endif
