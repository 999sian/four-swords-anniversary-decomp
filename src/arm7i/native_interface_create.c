/* Allocate, configure and register an ARM7i network interface. */
#if ARM7I_FUNCTION == 0x02fa8730
#pragma thumb off
#pragma always_inline on

typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Device Device;
struct ARM7iDevice;
struct ARM7iScanDevice;

typedef struct {
    Device *first;
    u32 other;
    int wait;
} Global;

struct InterfaceConfig {
    char *config, *control, *driver, *driver_parameters, *name, *bridge;
};

typedef struct {
    u32 unused[6];
    char *control;
    u32 rest[5];
    char *params;
    u32 param0, param1, param2;
} Settings;

typedef struct {
    char *name;
    u32 reserved[5];
    void *(*open)(Device *, char *);
    u32 pad;
    int (*set)(void *, char *);
    u32 ops[13];
    char *(*getName)(void *);
} Driver;

struct Device {
    Global *global;
    Device *next;
    u32 data[2];
    u8 address[6];
    char name[100], bridge[16];
    char *path;
    Settings *cfg;
    u32 misc[16];
    void *ctx;
    u32 misc2[3];
    Driver *driver;
    u32 extra;
    void *state;
    u32 arg;
    int handle;
    u32 flags[9];
    int enabled;
    u32 other[2];
    int capable;
    u32 tail[2];
};

typedef struct {
    Device *dev;
    int (*setState)(void);
    u32 (*getState)(const u32 *);
    int (*request)(void *, int, int);
    int (*op10)(void), (*op14)(void);
    int (*op18)(int, int, int, int, int, int, int, int, int);
    void (*scan)(struct ARM7iScanDevice *, int);
    int (*op20)(void);
    int (*op24)(u8 *, void *);
    int (*op28)(struct ARM7iDevice *, int, int, int, int);
    int (*op2c)(void *);
    void (*op30)(u8 *);
    u8 *(*packet)(u8 *, u8, const void *, int, u32 *, void **);
    u32 reserved[2];
    int (*op40)(u8 *), (*op44)(u8 *), (*op48)(void);
} Hooks;

extern Driver *data_02fcbd4c[];
extern void *ARM7i_Calloc_02FA2124(u32);
extern void ARM7i_Free_02FA21E0(void *);
extern char *ARM7i_StrDup_02FA22D0(char *);
extern Settings *ARM7i_02FA3FA0(void), *ARM7i_02FA340C(char *, char *);
extern int func_037c7ca0(const char *, const char *);
extern u32 func_037c7c80(const char *);
extern void *ARM7i_02FA2314(void *, const void *, u32);
extern void *ARM7i_Create_02FA604C(Hooks *);
extern void ARM7i_SetWords140IfPresent_02FA6184(void *, void *, void *);
extern void ARM7i_SetWord104IfPresent_02FA6194(void *, u32);
extern int ARM7i_SetParam_02FA61A0(void *, u32, u32);
extern int ARM7i_Start_02FA83CC(Device *, int);
extern void ARM7i_02FA6164(void *, void *);
extern void ARM7i_02FA85F0(Device *);
extern int ARM7i_CallOp50_02FA7C00(Device *, u32 *);
extern int ARM7i_TailCall_02FA8230(void), ARM7i_TailCall_02FA8250(void);
extern int ARM7i_TailCall_02FA8244(void), ARM7i_TailCall_02FA825C(void), ARM7i_TailCall_02FA82E0(void);
extern u32 ARM7i_GetWordF8_02FA823C(const u32 *);
extern int ARM7i_02FA81B4(void *, int, int);
extern int ARM7i_02FA82A0(int, int, int, int, int, int, int, int, int);
extern void ARM7I_02FA7048(struct ARM7iScanDevice *, int);
extern int ARM7i_02FA8268(u8 *, void *);
extern int ARM7i_02FA8160(struct ARM7iDevice *, int, int, int, int);
extern int ARM7i_02FA7F04(void *);
extern u8 *ARM7i_NewPacket_02FA80C8(u8 *, u8, const void *, int, u32 *, void **);
extern void ARM7i_02FA8200(u8 *);
extern int ARM7i_02FA67D4(u8 *), ARM7i_02FA67E4(u8 *);

static inline Device *allocate(void)
{
    Device *d = ARM7i_Calloc_02FA2124(sizeof(Device));
    if (!d) return 0;
    d->enabled = 1;
    return d;
}

static inline int selectDriver(Device *d, char *name)
{
    int i;
    if (!d) return -1;
    if (!data_02fcbd4c[0]) return -1;
    if (!name) {
        d->driver = data_02fcbd4c[0];
        return 0;
    }
    for (i = 0; data_02fcbd4c[i]; i++) {
        if (!func_037c7ca0(name, data_02fcbd4c[i]->name)) {
            d->driver = data_02fcbd4c[i];
            return 0;
        }
    }
    return -1;
}

static inline int configure(Device *d, struct InterfaceConfig *c)
{
    if (selectDriver(d, c->driver) < 0) return -1;
    if (c->config) {
        d->path = ARM7i_StrDup_02FA22D0(c->config);
        d->cfg = ARM7i_02FA3FA0();
        if (!d->cfg) return -1;
        if (c->control) {
            ARM7i_Free_02FA21E0(d->cfg->control);
            d->cfg->control = ARM7i_StrDup_02FA22D0(c->control);
        }
        if (c->driver_parameters) {
            ARM7i_Free_02FA21E0(d->cfg->params);
            d->cfg->params = c->driver_parameters;
        }
    } else {
        d->cfg = ARM7i_02FA340C(c->control, c->driver_parameters);
    }
    if (!d->cfg) return -1;
    if (!c->name) return -1;
    if ((unsigned short)func_037c7c80(c->name) >= sizeof(d->name)) return -1;
    ARM7i_02FA2314(d->name, c->name, sizeof(d->name));
    if (c->bridge) {
        if ((unsigned short)func_037c7c80(c->bridge) >= sizeof(d->bridge)) return -1;
        ARM7i_02FA2314(d->bridge, c->bridge, sizeof(d->bridge));
    }
    return 0;
}

static inline int setup(Device *d)
{
    Hooks *h = ARM7i_Calloc_02FA2124(sizeof(Hooks));
    if (!h) return -1;
    h->dev = d;
    h->setState = ARM7i_TailCall_02FA8230;
    h->getState = ARM7i_GetWordF8_02FA823C;
    h->request = ARM7i_02FA81B4;
    h->op10 = ARM7i_TailCall_02FA8250;
    h->op14 = ARM7i_TailCall_02FA8244;
    h->op18 = ARM7i_02FA82A0;
    h->scan = ARM7I_02FA7048;
    h->op20 = ARM7i_TailCall_02FA825C;
    h->op24 = ARM7i_02FA8268;
    h->op28 = ARM7i_02FA8160;
    h->op2c = ARM7i_02FA7F04;
    h->packet = ARM7i_NewPacket_02FA80C8;
    h->op30 = ARM7i_02FA8200;
    h->op40 = ARM7i_02FA67D4;
    h->op44 = ARM7i_02FA67E4;
    h->op48 = ARM7i_TailCall_02FA82E0;
    d->state = ARM7i_Create_02FA604C(h);
    if (!d->state) return -1;
    return 0;
}

static inline int setParams(Device *d, char *params)
{
    return d->driver->set ? d->driver->set(d->ctx, params) : 0;
}

static inline int start(Device *d, int wait)
{
    u32 caps[4];
    char *name;
    d->ctx = d->driver->open ? d->driver->open(d, d->name) : 0;
    if (!d->ctx) return -1;
    if (setParams(d, d->cfg->params) < 0) return -1;
    name = d->driver->getName ? d->driver->getName(d->ctx) : 0;
    if (name && func_037c7ca0(name, d->name))
        ARM7i_02FA2314(d->name, name, sizeof(d->name));
    if (setup(d) < 0) return -1;
    ARM7i_SetWords140IfPresent_02FA6184(d->state, d->name, d->bridge[0] ? d->bridge : 0);
    ARM7i_SetWord104IfPresent_02FA6194(d->state, d->arg);
    if (d->cfg->param0 && ARM7i_SetParam_02FA61A0(d->state, 0, d->cfg->param0)) return -1;
    if (d->cfg->param1 && ARM7i_SetParam_02FA61A0(d->state, 1, d->cfg->param1)) return -1;
    if (d->cfg->param2 && ARM7i_SetParam_02FA61A0(d->state, 2, d->cfg->param2)) return -1;
    if (ARM7i_Start_02FA83CC(d, wait) < 0) return -1;
    ARM7i_02FA6164(d->state, d->address);
    d->handle = -1;
    if (!d->handle) return -1;
    if (!ARM7i_CallOp50_02FA7C00(d, caps) && (caps[3] & 4)) d->capable = 1;
    return 0;
}

void *ARM7I_02FA8730(void *global, struct InterfaceConfig *c)
{
    Global *g = global;
    Device *d;
    if (!g || !c) return 0;
    d = allocate();
    if (!d) return 0;
    if (configure(d, c) || start(d, g->wait)) {
        ARM7i_02FA85F0(d);
        ARM7i_Free_02FA21E0(d);
        return 0;
    }
    d->global = g;
    d->next = g->first;
    g->first = d;
    return d;
}
#pragma always_inline reset
#endif
