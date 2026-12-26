#ifndef A22_LINK_PAIR_H
#define A22_LINK_PAIR_H

// Names for the per-frame update of the two Links one player controls (0x02093C48).
// The types are a1_rules.h's: Rule is the pair's record (the WmManager singleton), Ent a player
// record, Node a Link's object, and Link the leader (a, pa) and the partner (b, pb) for one frame.

// Rule fields a1_rules.h doesn't declare
#define RULE_IGNORED_KEYS(r)    (*(u16*)((u8*)(r) + 0x16))  // rebuilt every frame
#define RULE_FOLLOW_KEYS(r)     (*(u16*)((u8*)(r) + 0x18))  // keys held when the partner began to follow
#define RULE_STALE_KEYS(r)      (*(u16*)((u8*)(r) + 0x1a))  // held since before the switch, until released

// Rule f07
#define RULE_FLAG_FOLLOW_BEGAN  4

// Offset taken off a Link's y while the pair is updated
#define ENT_Y_OFFSET(e)         ((s8)(e)->pad3f[0])

// Node +0x34: the fraction of y
#define NODE_Y_FRACTION(n)      (*(u16*)&(n)->f34)

// Node f14 values during which the partner's Ent f14 is left alone; not identified yet
#define LINK_ACTION_3           3
#define LINK_ACTION_17          0x11
#define LINK_ACTION_18          0x12

#define Rule_UpdatePartner      func_02094044

#endif
