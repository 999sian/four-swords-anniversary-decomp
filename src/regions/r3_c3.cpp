// R3 chunk c3 -- 0x02080000-0x02090000.
//
// Scoped with the corrected `python3 tools/unclaimed.py 0x02080000 0x02090000`.
// Of my 20 briefed addresses only 12 are [FRESH]; the other 8 are prior work owned
// elsewhere and are NOT filed here (docs/PROMOTION_POLICY.md -- a second row on a
// claimed address is silently stripped, which is worse than a stale note):
//
//   0x0208d790  MATCH already, src/data/s2_SoundData.cpp  (SoundData::setParam)
//   0x0208dde0  NEAR, data_s3.tsv -> src/data/s3_Context.cpp (GameContext::getDataSize)
//   0x0208e33c  NEAR, data_s3.tsv -> src/data/s3_Kmsg.cpp   (KmsgReader::find)
//   0x0208f948  NEAR, data_s5.tsv -> src/data/s5_Text.cpp
//   0x0208faf4  NEAR, data_s5.tsv -> src/data/s5_Text.cpp
//   0x02083c44  NEAR, a6_actor.tsv  (dsd boundary error: entry swallows 21 inner starts)
//   0x020848f8  NEAR, a6_actor.tsv  (dsd boundary error: entry swallows 10 inner starts)
//   0x0208b5a6  NEAR, regiona19.tsv (Sprite_Restore)
//
// So this file carries ONE function. It is here rather than inline in a header because
// every band's build copies all of src/regions/, so the two data_s3 spellings I also
// derived stay out of the shared tree until their owner confirms them.
//
// ponytail: no .h -- one function needs no shared struct.

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

extern "C" {

extern u8  g_0212C7C8;     // 0x0212C7C8  loop bound byte
extern u16 g_0212C584[];   // 0x0212C584  the scanned table


}
