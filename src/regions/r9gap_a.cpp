// Band 0x020247B8-0x020249B0 of the 0x02020000-0x02030000 gap.
//
// The 0x0212E590 table is sixteen 0x90-byte records - 0x900 bytes, the size the initialiser at
// 0x02024880 hands the clearing routine.  The ROM reaches words at +0x00/+0x04/+0x08 and a byte
// at +0x0C of a record; nothing else is declared, so no offset can silently be wrong.
#include "regiona26.h"

struct Rec9A {                            // 0x90 bytes
    Rec9A* self;                          // +0x00
    Rec9A* owner;                         // +0x04
    u32    src;                           // +0x08
    u8     flagC;                         // +0x0C
    u8     padD[0x90 - 0x0D];
};
extern Rec9A g_r9a_table[16];             // 0x0212E590

// 0x0212CEB0 ("En_table" in dsd/arm9/symbols.txt).  Only these five fields are ever reached.
struct En9A {
    u8    mode;                           // +0x00
    u8    pad01[0x28 - 0x01];
    u32   f28;                            // +0x28
    u8    pad2C[0xBC - 0x2C];
    void* pBC;                            // +0xBC
    u8    padC0[0x150 - 0xC0];
    void* p150;                           // +0x150
    u8    pad154[0x1E4 - 0x154];
    void* p1E4;                           // +0x1E4
};
extern En9A g_r9a_en;                     // 0x0212CEB0
// The mode byte Mode_TableRotate switches on is a DIFFERENT global, 0x0212C7C8, not En_table;
// only the pool check caught that - both read `ldrb r0,[r0]` and the MATCH masks the word.
extern u8    g_r9a_mode;                   // 0x0212C7C8
extern u32  g_r9a_13490C;                 // 0x0213490C, unlabelled

EXTERN_C_DECL void func_02029a50(void* p, u32 n);      // 0x02029A50, clears n bytes
EXTERN_C_DECL void List_Insert(void* p);                // 0x02084180 (thumb)

// rom: 0x020247b8 Mode_TableRotate
void Mode_TableRotate(void)
{
    g_r9a_table[0].flagC = 0;
    g_r9a_table[1].flagC = 0;
    g_r9a_table[2].flagC = 0;
    g_r9a_table[3].flagC = 0;
    g_r9a_table[4].flagC = 0;
    g_r9a_table[5].flagC = 0;
    g_r9a_table[6].flagC = 0;
    g_r9a_table[7].flagC = 0;
    g_r9a_table[8].flagC = 0;
    g_r9a_table[9].flagC = 0;
    g_r9a_table[10].flagC = 0;
    g_r9a_table[11].flagC = 0;
    g_r9a_table[12].flagC = 0;
    g_r9a_table[13].flagC = 0;
    g_r9a_table[14].flagC = 0;
    u8 mode = g_r9a_mode;
    g_r9a_table[15].flagC = 0;
    switch (mode) {
    case 2: { u32 x = g_r9a_table[0].src; g_r9a_table[0].src = g_r9a_table[1].src; g_r9a_table[1].src = x; break; }
    case 3: { u32 x = g_r9a_table[0].src; g_r9a_table[0].src = g_r9a_table[1].src; g_r9a_table[1].src = g_r9a_table[2].src; g_r9a_table[2].src = x; break; }
    case 4: { u32 x = g_r9a_table[0].src; g_r9a_table[0].src = g_r9a_table[1].src; g_r9a_table[1].src = g_r9a_table[2].src; g_r9a_table[2].src = g_r9a_table[3].src; g_r9a_table[3].src = x; break; }
    default: break;
    }
}

// rom: 0x02024880 Table_Init
void Table_Init(void)
{
    Rec9A* t = g_r9a_table;
    func_02029a50(t, 0x900);
    t->self = t;
    void* a = g_r9a_en.pBC;
    t->owner = t;
    g_r9a_13490C = (u32)t;
    t->src = g_r9a_en.f28;
    if (a == 0) return;
    List_Insert(a);
    a = g_r9a_en.p150;
    if (a == 0) return;
    List_Insert(a);
    a = g_r9a_en.p1E4;
    if (a == 0) return;
    List_Insert(a);
}
