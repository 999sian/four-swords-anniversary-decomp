/* ARM7i global interface-control command dispatch. */
typedef unsigned int u32;
typedef char CheckPointer[sizeof(void *) == 4 ? 1 : -1];
#pragma thumb off

#if ARM7I_FUNCTION == 0x02fa37e0
#pragma opt_dead_assignments off
typedef unsigned char u8;
typedef unsigned long long u64;
struct Timer { u32 seconds, usec; void *a, *b; void (*fn)(void*, void*); struct Timer* next; };
struct Handler { int id; void *a, *b; void (*fn)(int, void*, void*); };
struct Events {
    struct Timer* current;
    u8** owner;
    int max, count;
    struct Handler* handlers;
    struct Timer* first;
    u8 gap[16];
    int stop, modified;
};
extern struct Events data_02fd40cc;
extern u8* data_02fcbba0;
extern void* data_02fd40d0;
extern int ARM7i_AddKey_02FA34C0(int, u32, u32, u32);
extern void func_037c67bc(void*);
extern void func_037c66d8(void*, u64, void (*)(void), void*);
extern void ARM7i_02FA3C08(void);
extern int ARM7i_02FA2074(u32*);
extern int func_037c55cc(void*, int*, int);
extern void* ARM7i_Alloc_02FA2150(u32);
extern void ARM7i_Free_02FA21E0(void*);
extern void func_037c7668(const void*, void*, u32);
extern void func_037c70d4(void);
extern char* ARM7I_02FA9B88(void*, char*, int*);
#define S data_02fd40cc
#define G data_02fcbba0

void ARM7I_02FA37E0(void)
{
    u8* dev = *S.owner;
    int message;
    ARM7i_AddKey_02FA34C0(5, 0, 0, 0);
    while (!S.stop && (S.first || S.count > 0)) {
        int state = *(int*)(dev + 0xf8);
        if (S.first && !*(int*)(G + 0x228c) && S.current != S.first) {
            func_037c67bc(G + 0x2260);
            if (!*(int*)(G + 0x228c)) {
                u32 now[2];
                int sec, usec;
                ARM7i_02FA2074(now);
                struct Timer* next = S.first;
                sec = (int)(next->seconds - now[0]);
                usec = (int)(next->usec - now[1]);
                if (usec < 0) {
                    sec = (int)((u32)sec - 1);
                    usec = (int)((u32)usec + 1000000);
                }
                if (sec < 0) {
                    sec = 0;
                    usec = (int)((u32)usec + 1000000);
                }
                S.current = next;
                func_037c66d8(G + 0x2260, (((u64)usec * 33514U >> 6) / 1000) + ((u64)sec * 0x01ff6210U >> 6), ARM7i_02FA3C08, next);
            }
        }
        if (func_037c55cc(G + 0x1234, &message, 1)) {
            int i;
            switch (message) {
            case -1: S.stop = 1; break;
            case 5: S.stop = 1; break;
            case 1:
                if (state) {
                    S.modified = 0;
                    for (i = 0; i < S.count; i++) {
                        if (S.handlers[i].id == 1) {
                            S.handlers[i].fn(S.handlers[i].id, S.handlers[i].a, S.handlers[i].b);
                            if (S.modified) break;
                        }
                    }
                }
                break;
            case 2: case 11: case 12: case 13: case 14: case 15:
                *(int*)(G + 0x209c) = message;
                S.modified = 0;
                for (i = 0; i < S.count; i++) {
                    if (S.handlers[i].id == 2) {
                        S.handlers[i].fn(S.handlers[i].id, S.handlers[i].a, S.handlers[i].b);
                        if (S.modified) break;
                    }
                }
                break;
            case 3: {
                struct Timer* copy = ARM7i_Alloc_02FA2150(sizeof(*copy));
                if (copy) {
                    if (S.current) {
                        struct Timer *t;
                        u32 expired;
                        u32 removed;
                        struct Timer *next;
                        struct Timer *prev;
                        func_037c7668(S.current, copy, sizeof(*copy));
                        expired = (u32)S.current;
                        removed = 0;
                        prev = 0;
                        for (t = S.first; t; t = next) {
                            next = t->next;
                            if ((u32)t == expired) {
                                if (prev == 0) S.first = next;
                                else prev->next = next;
                                ARM7i_Free_02FA21E0(t);
                                removed++;
                            } else prev = t;
                        }
                        copy->fn(copy->a, copy->b);
                    }
                    ARM7i_Free_02FA21E0(copy);
                }
                /* Clear the current timer before releasing the alarm flag. */
                *(struct Timer* volatile*)&S.current = 0;
                *(volatile int*)(*(u8* volatile*)&data_02fcbba0 + 0x228c) = 0;
                break;
            }
            case 9: {
                int len = 0;
                char* reply = ARM7I_02FA9B88(&data_02fd40d0, (char*)G + 0x20a0, &len);
                if (reply || len == 1 || len == 2u)
                    ARM7i_Free_02FA21E0(reply);
                break;
            }
            case 4: case 7: case 8: break;
            default: func_037c70d4(); break;
            }
        }
    }
}
#pragma opt_dead_assignments reset
#endif

#if ARM7I_FUNCTION == 0x02fa9b88
struct InterfaceConfig {
    char *config, *control, *driver, *driver_parameters, *name, *bridge;
};
typedef char CheckInterfaceConfig[sizeof(struct InterfaceConfig) == 24 ? 1 : -1];
extern char *ARM7i_Alloc_02FA2150(u32 size);
extern void ARM7i_Copy_02FA2230(void *dst, const void *src, u32 size);
extern void ARM7i_Fill_02FA2288(void *dst, int value, u32 size);
extern void *ARM7i_FindName_02FA8C64(void *global, const char *name);
extern void *ARM7I_02FA8730(void *global, struct InterfaceConfig *config);
extern int ARM7i_Unlink_02FA8BF0(void *global, void *interface);
extern int ARM7i_FormatNames_02FA9B18(void *global, char *reply, u32 capacity);
extern void ARM7i_02FA3B70(void);
extern int func_037c7ca0(const char *, const char *);
extern int func_037c7ccc(const char *, const char *, u32);
extern char *func_037c7bfc(const char *, int);
extern const char data_02fcbd54[], data_02fcbd58[], data_02fcbd60[];
extern const char data_02fcbda0[], data_02fcbdb0[], data_02fcbd74[];
extern const char data_02fcbd68[], data_02fcbd80[], data_02fcbd94[];

char *ARM7I_02FA9B88(void *global, char *command, int *reply_length)
{
    char *reply = ARM7i_Alloc_02FA2150(0x800);
    int length, status;
    void *interface;
    struct InterfaceConfig config;
    char *next, *end;
    if (!reply) {
        *reply_length = 1;
        return 0;
    }
    length = 3;
    ARM7i_Copy_02FA2230(reply, data_02fcbd54, length);
    if (func_037c7ca0(command, data_02fcbd58) == 0) {
        length = 5;
        ARM7i_Copy_02FA2230(reply, data_02fcbd60, length);
    } else if (func_037c7ccc(command, data_02fcbda0, 14) == 0) {
        ARM7i_Fill_02FA2288(&config, 0, sizeof(config));
        config.name = command + 14;
        next = func_037c7bfc(config.name, '\t');
        if (next) *next++ = 0;
        if (!*config.name) {
            status = -1;
        } else {
            if (next) {
                config.config = next;
                next = func_037c7bfc(next, '\t');
                if (next) *next++ = 0;
                if (!*config.config) config.config = 0;
                if (next) {
                    config.driver = next;
                    next = func_037c7bfc(next, '\t');
                    if (next) *next++ = 0;
                    if (!*config.driver) config.driver = 0;
                    if (next) {
                        config.control = next;
                        next = func_037c7bfc(next, '\t');
                        if (next) *next++ = 0;
                        if (!*config.control) config.control = 0;
                        if (next) {
                            config.driver_parameters = next;
                            next = func_037c7bfc(next, '\t');
                            if (next) *next++ = 0;
                            if (!*config.driver_parameters) config.driver_parameters = 0;
                            if (next) {
                                config.bridge = next;
                                end = func_037c7bfc(next, '\t');
                                if (end) *end = 0;
                                if (!*config.bridge) config.bridge = 0;
                            }
                        }
                    }
                }
            }
            if (ARM7i_FindName_02FA8C64(global, config.name)) status = -1;
            else status = ARM7I_02FA8730(global, &config) ? 0 : -1;
        }
        if (status) length = -1;
    } else if (func_037c7ccc(command, data_02fcbdb0, 17) == 0) {
        interface = ARM7i_FindName_02FA8C64(global, command + 17);
        status = interface ? ARM7i_Unlink_02FA8BF0(global, interface) : -1;
        if (status) length = -1;
    } else if (func_037c7ca0(command, data_02fcbd74) == 0) {
        length = ARM7i_FormatNames_02FA9B18(global, reply, 0x800);
    } else if (func_037c7ca0(command, data_02fcbd68) == 0) {
        ARM7i_02FA3B70();
    } else {
        length = 16;
        ARM7i_Copy_02FA2230(reply, data_02fcbd80, length);
    }
    if (length < 0) {
        length = 5;
        ARM7i_Copy_02FA2230(reply, data_02fcbd94, length);
    }
    *reply_length = length;
    return reply;
}
#endif
