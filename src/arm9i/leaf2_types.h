#ifndef ARM9I_NEXT2_LEAF_TYPES_H
#define ARM9I_NEXT2_LEAF_TYPES_H
typedef unsigned int u32;
/* Minimum six-word caller-owned field view, not a complete SDK object type. */
struct ARM9iSixFields { u32 a,b,c,d,e,f; };
struct ARM9iAlignWord2 { unsigned char prefix; u32 value; };
typedef char arm9i2_u32[(sizeof(u32)) == 4 ? 1 : -1];
typedef char arm9i2_pointer[(sizeof(void*)) == 4 ? 1 : -1];
typedef char arm9i2_six_fields[(sizeof(struct ARM9iSixFields)) == 24 ? 1 : -1];
typedef char arm9i2_word_alignment[((u32)&((struct ARM9iAlignWord2*)0)->value) == 4 ? 1 : -1];
typedef char arm9i2_a[((u32)&((struct ARM9iSixFields*)0)->a) == 0 ? 1 : -1];
typedef char arm9i2_b[((u32)&((struct ARM9iSixFields*)0)->b) == 4 ? 1 : -1];
typedef char arm9i2_c[((u32)&((struct ARM9iSixFields*)0)->c) == 8 ? 1 : -1];
typedef char arm9i2_d[((u32)&((struct ARM9iSixFields*)0)->d) == 12 ? 1 : -1];
typedef char arm9i2_e[((u32)&((struct ARM9iSixFields*)0)->e) == 16 ? 1 : -1];
typedef char arm9i2_f[((u32)&((struct ARM9iSixFields*)0)->f) == 20 ? 1 : -1];
#endif
