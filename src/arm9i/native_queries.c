/* Descriptive semantics; no original SDK identity is asserted. */
#include "query_types.h"

#if FUNCTION == 201
int ARM9i_ValidateFourRanges(const struct ARM9iSixFields3 *p){if(p->b/13u)return 0;if(p->d/24u)return 0;if(p->e/60u)return 0;return p->f/61u==0;}
#endif

#if FUNCTION == 202
u32 ARM9i_FindAnyCharacterIndex(const u16 *text,const u16 *set){u32 i=0;int found=0;while(text[i]!=0){u32 j=0;while(set[j]!=0){if(text[i]==set[j]){found=1;break;}j++;}if(found)break;i++;}return i;}
#endif

#if FUNCTION == 203
u32 ARM9i_MapRequestCode(u32 code){switch(code){case 0:return 0x6000u;case 1:return 0x0u;case 2:case 8:return 0x800u;case 9:return 0x40000800u;case 3:return 0x4000u;case 4:return 0x4800u;case 10:return 0x60005000u;case 5:return 0x20001000u;case 6:return 0x60001000u;case 7:return 0x20000800u;default:return 0;}}
#endif

#if FUNCTION == 204
u64 ARM9i_FindMaskedRecord(u64 value,u64 mask){volatile struct ARM9iSharedRecordView3 *table=(volatile struct ARM9iSharedRecordView3*)0x02ffd800;u32 count=table->count;int i=0;if(count>118u)count=118;for(i=0;i<(s32)count;i++){u64 entry=table->records[i];if((value&mask)==(mask&entry)&&!(entry&0x800000000ULL))return table->records[i];}return 0;}
#endif
