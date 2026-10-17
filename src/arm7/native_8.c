/* ARM7 functions rebuilt from ROM disassembly; one ARM7_FUNCTION selector per registry row. */
extern int OS_SendMessage(void* queue, void* message, int flags);

#if ARM7_FUNCTION == 1
// rom: 0x037d954c FUN_037d954c
int FUN_037d954c(void* queue)
{
    int result = 0;
    if (OS_SendMessage(queue, (void*)17, 0) != 1)
        result = 1;
    return -result;
}
#endif

#if ARM7_FUNCTION == 2
// rom: 0x037d9990 FUN_037d9990
void* FUN_037d9990(void* node, void* link)
{
    ((void**)link)[0] = node;
    ((void**)link)[1] = ((void**)node)[1];
    ((void**)((void**)node)[1])[0] = link;
    ((void**)node)[1] = link;
    return link;
}
#endif

#if ARM7_FUNCTION == 3
// rom: 0x037d9a28 FUN_037d9a28
void* FUN_037d9a28(void* node)
{
    void** next = ((void**)node)[1];
    void* result = 0;
    if (next != node) {
        void* prev = next[0];
        void* after = next[1];
        ((void**)after)[0] = prev;
        prev = next[0];
        after = next[1];
        ((void**)prev)[1] = after;
        next[1] = next;
        next[0] = next;
        result = next;
    }
    return result;
}
#endif

 
