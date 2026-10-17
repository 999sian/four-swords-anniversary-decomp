/* ARM7i slice A7I_44 functions, written from the ROM disassembly. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

#if ARM7I_FUNCTION == 0x02fa6a50
struct Time_6A50 {
    s32 sec;
    s32 usec;
};
struct Entry_6A50 {
    struct Entry_6A50* next;
    u8 addr[6];
    u16 pad;
    s32 count;
    struct Time_6A50 expire;
};
struct Owner_6A50 {
    u8 pad[0x118];
    struct Entry_6A50* list;
};
extern int ARM7i_02FA2074(struct Time_6A50* now);
extern void ARM7i_Free_02FA21E0(void* p);
/* Unlinks and frees every list entry whose expiry time has passed (or every entry if the time
 * cannot be read); returns nonzero if anything was removed. */
int ARM7i_02FA6A50(struct Owner_6A50* owner)
{
    int removed;
    struct Entry_6A50* prev;
    struct Entry_6A50* node;
    struct Time_6A50 now;
    struct Entry_6A50* dead;
    prev = 0;
    node = owner->list;
    removed = 0;
    while (node != 0) {
        if (ARM7i_02FA2074(&now) != 0 || node->expire.sec < now.sec
            || (node->expire.sec == now.sec && node->expire.usec < now.usec)) {
            if (prev != 0)
                prev->next = node->next;
            if (owner->list == node)
                owner->list = node->next;
            removed = 1;
            dead = node;
            node = node->next;
            ARM7i_Free_02FA21E0(dead);
        } else {
            prev = node;
            node = node->next;
        }
    }
    return removed;
}
#endif
