// Slice R7: NitroSystem NNS_FND foundation, 0x020c1ed0-0x020c2c78.
//
// Two subsystems live in this band: the intrusive object list (0x020c1ed0-0x020c208c) and the
// heap layer (0x020c2090-0x020c2c78, built on the list).
//
// The list is an intrusive circular doubly-linked chain.  The node is NOT at the object base: it
// sits at `object + list->keyOffset`, so every accessor that walks a stored pointer has to add
// keyOffset again.  `pHead`/`pTail` therefore hold *object* pointers, and the head object doubles
// as the chain terminator -- its node's pNext/pPrev are the two null sentinels.
#pragma once

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

struct NNS_FND_LIST_OBJ {
    NNS_FND_LIST_OBJ* pNext;   // +0x00
    NNS_FND_LIST_OBJ* pPrev;   // +0x04
};

struct NNS_FND_LIST {
    NNS_FND_LIST_OBJ* pHead;   // +0x00
    NNS_FND_LIST_OBJ* pTail;   // +0x04
    u16 num;                   // +0x08
    u16 keyOffset;             // +0x0a
};

#define FND_NODE(list, obj) ((NNS_FND_LIST_OBJ*)((u8*)(obj) + (list)->keyOffset))
