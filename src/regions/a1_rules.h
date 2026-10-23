// Shared declarations for src/regions/a1_rules.cpp (cluster 0x0209554c..0x02099f5c).
//
// Subsystem: the *link/rule* objects of the Four Swords "RULE" (link) puzzle layer; see
// docs/decomp/a1_rules.md.  Three object shapes are involved:
//
//   Node - a field node.  0x08 is a u16 type id, 0x2c/0x2e are the accumulated link
//          offsets, 0x32/0x36 are the s16 grid position, 0x8b low 2 bits are the team.
//   Ent  - a rule endpoint.  0x08/0x36 are u16, 0x28 is the owning Node*, 0x36 is a flag
//          word, 0x90 a group id, 0x8b a packed team/rotation byte.
//   Rule - one rule slot; see the field comments in the source.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

// ---- the field node ----------------------------------------------------------------------
struct Node {
    u8    pad00[4];
    Node* f04;      // +0x04  "next" when the node is on the board list
    u8    f08;      // +0x08
    u8    f09;      // +0x09
    u8    f0a;      // +0x0a
    u8    f0b;      // +0x0b
    s32   f0c;      // +0x0c
    u8    pad10[4];
    u8    f14;      // +0x14  kind (6 = locked)
    u8    f15;      // +0x15
    u8    pad16[0x14];
    u8    f2a;      // +0x2a
    u8    pad2b[1];
    u16   f2c;      // +0x2c  blocked-side flags (read with ldrh)
    s16   f2e;      // +0x2e  accumulated link y offset
    u8    pad30[2];
    s16   x;        // +0x32  grid position
    s16   f34;
    s16   y;        // +0x36
    u8    pad38[6];
    u8    f3e;
    u8    pad3f[3];
    u8    f42;
    u8    pad43[2];
    u8    f45;      // +0x45  occupied flag (Link_MayCoexist)
    u8    pad46[6];
    Node* f4c;
    u16   f50;      // +0x50  link-state flags
    u8    pad52[0x39];
    u8    f8b;      // +0x8b  bits0-1: team, bits4-6: rotation
};


// A board/level wrapper: only its +0x28 "current cell" pointer is read here.
struct Mid {
    u8    pad00[0x28];
    Node* f28;      // +0x28
};
// ---- the rule endpoint -------------------------------------------------------------------
struct Ent {
    u8    pad00[2];
    u8    f02;      // +0x02
    u8    pad03[2];
    u8    f05;      // +0x05
    u8    f06;      // +0x06
    u8    f07;      // +0x07  bit flags
    u16   f08;      // +0x08  type id
    u8    f0a;
    u8    f0b;      // +0x0b
    u8    f0c;      // +0x0c
    s8    f0d;      // +0x0d  -1 selects f02
    u8    pad0e[3];
    u8    f11;
    u8    f12;      // +0x12  kind (3 / 17 / 18 ...)
    u8    pad13[1];
    u8    f14;      // +0x14  kind
    u8    pad15[3];
    u8    f18;      // +0x18  (4 / 0x94 / 0xa0)
    u8    pad19[3];
    u8    f1c;      // +0x1c
    u8    pad1d;
    u8    f1e;      // +0x1e
    u8    pad1f[1];
    u8    f20;      // +0x20
    u8    pad21;
    u16   f22;
    u16   f24;      // +0x24  distance from the pattern table
    u8    f26;      // +0x26
    u8    pad27[1];
    Node* f28;      // +0x28  owning cell
    u8    pad2c[5];
    u8    f31;
    u8    pad32[3];
    u8    f35;      // +0x35
    u16   f36;      // +0x36  flag word
    u8    f38;
    u8    pad39[4];
    u8    f3d;      // +0x3d
    union {
        u8 f3e; // +0x3e
        struct { u8 f3eLow : 6; u8 f3eHigh : 2; };
    };
    u8    pad3f[6];
    u8    f45;      // +0x45
    u8    pad46[0x45];
    union {
        u8 f8b; // +0x8b
        struct { u8 team : 2; u8 bits2 : 2; u8 rotation : 3; u8 bit7 : 1; };
    };
    u16   f8c;      // +0x8c
    u16   f8e;      // +0x8e
    u32   f90;      // +0x90  group id
};

// ---- the rule ----------------------------------------------------------------------------
struct Rule {
    u8    f00;      // +0x00  link index
    u8    f01;      // +0x01  "dirty" flag
    u8    f02;      // +0x02
    u8    f03;      // +0x03  state (0 none, 1 remove, 2 copy)
    u8    f04;      // +0x04  sub-state
    u8    f05;      // +0x05
    u8    f06;      // +0x06  cursor into the 0x3C-entry pattern table
    u8    f07;      // +0x07  bit flags
    u8    f08;      // +0x08  wanted pattern
    u8    f09;      // +0x09  wanted payload
    u8    f0a;      // +0x0a
    u8    f0b;      // +0x0b
    u8    f0c;      // +0x0c
    u8    f0d;
    u8    pad0e;
    u8    f0f;      // +0x0f
    u8    f10;      // +0x10
    u8    f11;      // +0x11
    u8    f12;      // +0x12
    u8    pad13[1];
    u16   f14;      // +0x14  direction mask (bits 4-7), read with ldrh
    u8    pad16[4];
    s16   f1a;      // +0x1a
    u8    pad1c[4];
    u16   f20;      // +0x20
    u8    pad22[2];
    u16   f24;      // +0x24
    u16   f26;      // +0x26
    s16   f28;      // +0x28
    s16   f2a;      // +0x2a
    s16   f2c;      // +0x2c  accumulated link x offset
    s16   f2e;      // +0x2e  accumulated link y offset
    u32   f30;      // +0x30  partner token
    u8    f34[0xc14];  // +0x34  solver scratch
    u8    pad_c48[0x43];
    u8    f8b;      // +0x8b
};

// ---- the link pair (func_02099e18 / func_02099ed8) ----------------------------------------
struct Link {
    Ent*  a;         // +0x00
    Ent*  b;         // +0x04
    void* c;         // +0x08
    void* d;         // +0x0c  (its second byte is also Link_Resolve's +0x0E flag)
    Node* pa;        // +0x10  a->f28
    Node* pb;        // +0x14  b->f28
    u16   s18;       // +0x18  (read with ldrh everywhere: a mask word, not a coordinate)
    u16   s1a;       // +0x1a  NOT cleared by Link_ClearFields
    u16   s1c;       // +0x1c
    u16   s1e;       // +0x1e
    s16   s20;       // +0x20
    s16   s22;       // +0x22
    s16   dx;        // +0x24
    s16   dy;        // +0x26
    s16   ddx;       // +0x28
    s16   ddy;       // +0x2a
    s16   s2c;       // +0x2c
    s16   s2e;       // +0x2e
    s16   s30;       // +0x30
    s16   s32;       // +0x32
    s16   s34;       // +0x34
    s16   s36;       // +0x36
    u8    h38;       // +0x38
    u8    h39;       // +0x39
    u8    h3a;       // +0x3a
    u8    h3b;       // +0x3b
    u8    h3c;       // +0x3c
};

#ifndef A1_RULES_TYPES_ONLY
// ---- helpers living outside this translation unit (dsd/arm9/symbols.txt names) -----------
extern "C" void a5_sound(int id);                        // 0x02076FE0
extern "C" void func_0209a060(void* p);                  // 0x0209A060  solver scratch reset
extern "C" u8   En_table[];                              // 0x0212CEB0
extern "C" u8   g_entTick[];                             // 0x0212C5BC

// ---- this translation unit, in ROM order (C linkage: the image calls them by these names) --
extern "C" {
s32  Rule_AdvancePattern(Rule* p, Link* l);              // 0x0209554C
unsigned int func_020956ec(void);                                // 0x020956EC
s32  func_020956f4(Rule* p, Link* l);                    // 0x020956F4  Link_Resolve
s32  func_02095878(Rule* p, Link* l);                    // 0x02095878
s32  func_02095ca4(Rule* p, Link* l);                    // 0x02095CA4
s32  Link_Commit(Rule* p, Link* l);                      // 0x02096110
void Cls_0211b0cc_Build(void);                           // 0x0209625C
s32  Link_Tick(Rule* p, Link* l);                        // 0x02096CD4
unsigned int func_02096e40(void);                                // 0x02096E40
void Cls_0211b0cc_Solve(void);                           // 0x02096E48
void Cls_0211b0cc_Resolve(void);                         // 0x02098134
void Link_Check(Rule* p, Ent* a, Ent* b);                // 0x02099428
void Rule_IfLink(Rule* p, u32 idx);                      // 0x02099550
void Rule_SetLink(Rule* p, u32 idx);                     // 0x02099570
void Rule_MarkRemove(Rule* p);                           // 0x020995E4
void func_020995f8(Rule* p);                             // 0x020995F8
void func_02099620(void);                                // 0x02099620
void Rule_SetTarget(Rule* p, u32 v);                     // 0x02099630
void Link_Cancel(Rule* p);                               // 0x02099694
void Rule_AutoTarget(Rule* p, u32 unused, Mid* owner);   // 0x020996A8
void Link_ApplyDelta(Rule* p, u32 who, u32 mask, s32 d, u8 flags);  // 0x02099704
void Link_ShiftOne(Rule* p, u32 who, u32 slot, s32 d, u8 flags);    // 0x02099774
void Link_Run(Rule* p, u32 a, Ent* b);                   // 0x020997FC
s32  Link_MayCoexist(Rule* p, Ent* a, Ent* b);           // 0x02099864
void func_02099cec(Rule* p);                             // 0x02099CEC  Link_Post
void Link_Reset(Rule* p);                                // 0x02099D28
void Link_SetWant(Rule* p, u32 mask, u32 val);           // 0x02099D88
void Link_ClearFields(Link* p);                          // 0x02099DA8
void Link_Bind(Link* p, int swapped, Ent* x, Ent* y);    // 0x02099E18
void Link_Swap(Link* p);                                 // 0x02099ED8
}
#endif
