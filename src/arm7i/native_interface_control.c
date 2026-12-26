/* ARM7i global interface-control command dispatch. */
typedef unsigned int u32;
typedef char CheckPointer[sizeof(void *) == 4 ? 1 : -1];
#pragma thumb off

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
