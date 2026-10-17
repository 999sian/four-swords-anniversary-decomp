#ifndef ARM7I_NEXT2_LEAF_TYPES_H
#define ARM7I_NEXT2_LEAF_TYPES_H
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed long s32;
struct ARM7iLink { struct ARM7iLink *next, *prev; };
struct ARM7iHistory { u32 count,last; u32 recent0,recent1,recent2; };

struct ARM7iAlignHalf2 { u8 prefix; u16 value; };
struct ARM7iAlignWord2 { u8 prefix; u32 value; };
/* Minimum caller-owned field views, not complete SDK object declarations. */
typedef char check2_pointer[(sizeof(void*)) == 4 ? 1 : -1];
typedef char check2_u8[(sizeof(u8)) == 1 ? 1 : -1];
typedef char check2_u16[(sizeof(u16)) == 2 ? 1 : -1];
typedef char check2_u32[(sizeof(u32)) == 4 ? 1 : -1];
typedef char check2_s32[(sizeof(s32)) == 4 ? 1 : -1];
typedef char check2_link_prefix[(sizeof(struct ARM7iLink)) == 8 ? 1 : -1];
typedef char check2_history_prefix[(sizeof(struct ARM7iHistory)) == 20 ? 1 : -1];
typedef char check2_halfword_alignment[((u32)&((struct ARM7iAlignHalf2*)0)->value) == 2 ? 1 : -1];
typedef char check2_word_alignment[((u32)&((struct ARM7iAlignWord2*)0)->value) == 4 ? 1 : -1];
typedef char check2_link_next[((u32)&((struct ARM7iLink*)0)->next) == 0 ? 1 : -1];
typedef char check2_link_prev[((u32)&((struct ARM7iLink*)0)->prev) == 4 ? 1 : -1];
typedef char check2_history_count[((u32)&((struct ARM7iHistory*)0)->count) == 0 ? 1 : -1];
typedef char check2_history_last[((u32)&((struct ARM7iHistory*)0)->last) == 4 ? 1 : -1];
typedef char check2_history_recent0[((u32)&((struct ARM7iHistory*)0)->recent0) == 8 ? 1 : -1];
typedef char check2_history_recent1[((u32)&((struct ARM7iHistory*)0)->recent1) == 12 ? 1 : -1];
typedef char check2_history_recent2[((u32)&((struct ARM7iHistory*)0)->recent2) == 16 ? 1 : -1];
#endif
