#ifndef ARM9I_NEXT3_QUERY_TYPES_H
#define ARM9I_NEXT3_QUERY_TYPES_H
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
/* Minimum original memory views, not complete SDK objects or new storage. */
struct ARM9iSixFields3 { u32 a,b,c,d,e,f; };
struct ARM9iSharedRecordView3 { u8 count; u8 preserved[79]; u64 records[118]; };
struct ARM9iAlignHalf3 {u8 p;u16 v;};
struct ARM9iAlignWord3 {u8 p;u32 v;};
struct ARM9iAlignWide3 {u8 p;u64 v;};
typedef char arm9i3_u8[(sizeof(u8)) == 1 ? 1 : -1];
typedef char arm9i3_u16[(sizeof(u16)) == 2 ? 1 : -1];
typedef char arm9i3_u32[(sizeof(u32)) == 4 ? 1 : -1];
typedef char arm9i3_s32[(sizeof(s32)) == 4 ? 1 : -1];
typedef char arm9i3_u64[(sizeof(u64)) == 8 ? 1 : -1];
typedef char arm9i3_pointer[(sizeof(void*)) == 4 ? 1 : -1];
typedef char arm9i3_six[(sizeof(struct ARM9iSixFields3)) == 24 ? 1 : -1];
typedef char arm9i3_table[(sizeof(struct ARM9iSharedRecordView3)) == 1024 ? 1 : -1];
typedef char arm9i3_count[((u32)&((struct ARM9iSharedRecordView3*)0)->count) == 0 ? 1 : -1];
typedef char arm9i3_records[((u32)&((struct ARM9iSharedRecordView3*)0)->records) == 80 ? 1 : -1];
typedef char arm9i3_stride[(sizeof(((struct ARM9iSharedRecordView3*)0)->records[0])) == 8 ? 1 : -1];
typedef char arm9i3_half_align[((u32)&((struct ARM9iAlignHalf3*)0)->v) == 2 ? 1 : -1];
typedef char arm9i3_word_align[((u32)&((struct ARM9iAlignWord3*)0)->v) == 4 ? 1 : -1];
typedef char arm9i3_wide_align[((u32)&((struct ARM9iAlignWide3*)0)->v) == 4 ? 1 : -1];
typedef char arm9i3_a[((u32)&((struct ARM9iSixFields3*)0)->a) == 0 ? 1 : -1];
typedef char arm9i3_b[((u32)&((struct ARM9iSixFields3*)0)->b) == 4 ? 1 : -1];
typedef char arm9i3_c[((u32)&((struct ARM9iSixFields3*)0)->c) == 8 ? 1 : -1];
typedef char arm9i3_d[((u32)&((struct ARM9iSixFields3*)0)->d) == 12 ? 1 : -1];
typedef char arm9i3_e[((u32)&((struct ARM9iSixFields3*)0)->e) == 16 ? 1 : -1];
typedef char arm9i3_f[((u32)&((struct ARM9iSixFields3*)0)->f) == 20 ? 1 : -1];
#endif
