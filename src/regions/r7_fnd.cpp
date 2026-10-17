// Slice R7, NNS_FND intrusive list, 0x020c1ed0-0x020c208c.  See r7_fnd.h.
#include "r7_fnd.h"

// Resets one object into a one-element chain: its own node becomes both terminators, and the
// object becomes head and tail.  The count is incremented rather than set, so this doubles as
// the recovery path for a list that was found empty.
// rom: 0x020c1ed0 NNSi_FndInitList
static void NNSi_FndInitList(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj)
{
    NNS_FND_LIST_OBJ* node = FND_NODE(list, obj);
    node->pPrev = 0;
    node->pNext = 0;
    list->pHead = obj;
    list->pTail = obj;
    list->num = list->num + 1;
}

// rom: 0x020c1efc NNS_FndAppendListObject
void NNS_FndAppendListObject(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj)
{
    if (list->pHead == 0) {
        NNSi_FndInitList(list, obj);
    } else {
        NNS_FND_LIST_OBJ* node = FND_NODE(list, obj);
        NNS_FND_LIST_OBJ* tailNode;
        node->pNext = list->pTail;
        node->pPrev = 0;
        tailNode = FND_NODE(list, list->pTail);
        tailNode->pPrev = obj;
        list->pTail = obj;
        list->num = list->num + 1;
    }
}

// rom: 0x020c1f50 NNS_FndPrependListObject
void NNS_FndPrependListObject(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj)
{
    if (list->pHead == 0) {
        NNSi_FndInitList(list, obj);
    } else {
        NNS_FND_LIST_OBJ* node = FND_NODE(list, obj);
        node->pNext = 0;
        node->pPrev = list->pHead;
        FND_NODE(list, list->pHead)->pNext = obj;
        list->pHead = obj;
        list->num = list->num + 1;
    }
}

// rom: 0x020c1fa0 NNS_FndInsertListObject
void NNS_FndInsertListObject(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj, NNS_FND_LIST_OBJ* newObj)
{
    NNS_FND_LIST_OBJ* node;
    NNS_FND_LIST_OBJ* newNode;
    NNS_FND_LIST_OBJ* next;
    NNS_FND_LIST_OBJ* nextNode;
    if (obj == 0) {
        NNS_FndAppendListObject(list, newObj);
    } else if (obj == list->pHead) {
        NNS_FndPrependListObject(list, newObj);
    } else {
        node = FND_NODE(list, obj);
        newNode = FND_NODE(list, newObj);
        next = node->pNext;
        nextNode = FND_NODE(list, next);
        newNode->pNext = next;
        newNode->pPrev = obj;
        nextNode->pPrev = newObj;
        FND_NODE(list, obj)->pNext = newObj;
        list->num = list->num + 1;
    }
}

// rom: 0x020c2004 NNS_FndRemoveListObject
void NNS_FndRemoveListObject(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj)
{
    NNS_FND_LIST_OBJ* node = FND_NODE(list, obj);
    if (node->pNext == 0) list->pHead = node->pPrev;
    else FND_NODE(list, node->pNext)->pPrev = node->pPrev;
    if (node->pPrev == 0) list->pTail = node->pNext;
    else FND_NODE(list, node->pPrev)->pNext = node->pNext;
    node->pNext = 0;
    node->pPrev = 0;
    list->num = list->num - 1;
}

// rom: 0x020c2064 NNS_FndGetNextListObject
NNS_FND_LIST_OBJ* NNS_FndGetNextListObject(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj)
{
    if (obj == 0) return list->pHead;
    return FND_NODE(list, obj)->pPrev;
}

// rom: 0x020c207c NNS_FndGetPrevListObject
NNS_FND_LIST_OBJ* NNS_FndGetPrevListObject(NNS_FND_LIST* list, NNS_FND_LIST_OBJ* obj)
{
    if (obj == 0) return list->pTail;
    return FND_NODE(list, obj)->pNext;
}
