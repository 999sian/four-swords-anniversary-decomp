// Shared records for the R9 gap slices (0x02020000-0x02030000).
// Types only, one per address; the primitives come from regiona26.h.
#ifndef R9GAP_H
#define R9GAP_H
#include "regiona26.h"

// 0x0212C9A8.  Bytes 0..3 are set from r0/0 or compared nibble-wise, 4 and 8 as a word pair
// (the ROM's stmib) and a halfword at 0x0C.  Nothing above 0x0D is declared.
struct Rec9C {
    u8  b0;
    u8  b1;
    u8  b2;
    u8  b3;
    u32 w4;
    u32 w8;
    u16 wC;
    u8  padE[2];
};
extern Rec9C g_r9c_rec;                   // 0x0212C9A8

#endif
